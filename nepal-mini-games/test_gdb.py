#!/usr/bin/env python3
"""mGBA GDB smoke tests and screenshots for Nepal Game Box.

Usage: python test_gdb.py [screenshot-directory]
Requires mGBA and arm-none-eabi-nm on PATH (or set MGBA).
"""
import os
import shutil
import socket
import struct
import subprocess
import sys
import time
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROM = os.path.join(HERE, "nepal-mini-games.gba")
ELF = os.path.join(HERE, "nepal-mini-games.elf")
MGBA = os.environ.get("MGBA", r"C:\Program Files\mGBA\mGBA.exe")
VRAM_A, VRAM_B, PALETTE = 0x06000000, 0x0600A000, 0x05000000
KEY_A, KEY_B, KEY_SELECT = 1, 2, 4
ST_TITLE, ST_MENU, ST_MAP, ST_GAME = 0, 1, 2, 3

class Gdb:
    def __init__(self):
        self.s = socket.create_connection(("127.0.0.1", 2345), timeout=15)
        self.s.settimeout(15)
        self.buf = b""
    def recv_packet(self, timeout=15):
        deadline = time.time() + timeout
        while True:
            while b"$" not in self.buf:
                if time.time() > deadline: raise TimeoutError("GDB packet timeout")
                self.buf += self.s.recv(4096)
            i = self.buf.index(b"$"); j = self.buf.find(b"#", i)
            while j < 0 or len(self.buf) < j + 3:
                if time.time() > deadline: raise TimeoutError("short GDB packet")
                self.buf += self.s.recv(4096); j = self.buf.find(b"#", i)
            payload = self.buf[i+1:j]; self.buf = self.buf[j+3:]
            self.s.sendall(b"+"); return payload
    def send_raw(self, data):
        self.s.sendall(b"$"+data+b"#"+("%02x"%(sum(data)&255)).encode())
        while not self.buf: self.buf += self.s.recv(4096)
        ack, self.buf = self.buf[:1], self.buf[1:]
        if ack == b"-": raise RuntimeError("GDB NAK")
    def cmd(self, text): self.send_raw(text.encode()); return self.recv_packet()
    def cont(self): self.send_raw(b"c")
    def cont_stop(self, timeout=10): self.send_raw(b"c"); return self.recv_packet(timeout)
    def interrupt(self): self.s.sendall(b"\x03"); return self.recv_packet()
    def read(self, addr, n):
        out=bytearray()
        while n:
            take=min(0x100,n); r=self.cmd("m%x,%x"%(addr,take))
            out.extend(bytes.fromhex(r.decode())); addr+=take; n-=take
        return bytes(out)
    def write(self, addr, data):
        for i in range(0,len(data),0x100):
            c=data[i:i+0x100]; r=self.cmd("M%x,%x:%s"%(addr+i,len(c),c.hex()))
            if r!=b"OK": raise RuntimeError("GDB write failed")
    def u32(self, addr): return struct.unpack("<I",self.read(addr,4))[0]
    def set_u32(self, addr, val): self.write(addr,struct.pack("<I",val&0xFFFFFFFF))
    def reg(self,n): return struct.unpack("<I",bytes.fromhex(self.cmd("p%x"%n).decode()))[0]
    def set_reg(self,n,val): self.cmd("P%x=%s"%(n,struct.pack("<I",val&0xFFFFFFFF).hex()))
    def call(self, addr, *args):
        hook=SYMS["test_idle_hook"]
        self.cmd("Z0,%x,2"%(hook&0xFFFFFFFF))
        if self.reg(0xF)!=hook: self.cont_stop()
        ret=self.reg(0xE)
        for i,a in enumerate(args[:4]): self.set_reg(i,a)
        self.set_reg(0xE,hook); self.set_reg(0xF,addr)
        self.cont_stop()
        self.cmd("z0,%x,2"%(hook&0xFFFFFFFF))
        self.set_reg(0xE,ret); self.set_reg(0xF,hook)


def load_symbols():
    nm=shutil.which("arm-none-eabi-nm")
    if not nm: raise RuntimeError("arm-none-eabi-nm not found on PATH")
    result=subprocess.check_output([nm,ELF],text=True)
    out={}
    for line in result.splitlines():
        p=line.split()
        if len(p)==3: out[p[2]]=int(p[0],16)
    return out

def png(path, rgb):
    def chunk(t,d): return struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d)&0xffffffff)
    raw=b"".join(b"\0"+rgb[y*240*3:(y+1)*240*3] for y in range(160))
    data=b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",240,160,8,2,0,0,0))+chunk(b"IDAT",zlib.compress(raw,6))+chunk(b"IEND",b"")
    with open(path,"wb") as f:f.write(data)

def capture(g, outdir, name):
    g.call(SYMS["test_render"])
    page=g.u32(SYMS["g_page"])
    vram=g.read(VRAM_A if page else VRAM_B,240*160)
    pal=g.read(PALETTE,512)
    colors=[]
    for i in range(256):
        c=pal[2*i]|(pal[2*i+1]<<8)
        colors.append(bytes(((c&31)*255//31,((c>>5)&31)*255//31,((c>>10)&31)*255//31)))
    rgb=bytearray(240*160*3)
    for i,v in enumerate(vram):rgb[i*3:i*3+3]=colors[v]
    png(os.path.join(outdir,name),rgb)

def main():
    global SYMS
    SYMS=load_symbols()
    if not os.path.exists(MGBA): raise SystemExit("mGBA not found; set MGBA to its path")
    outdir=sys.argv[1] if len(sys.argv)>1 else os.path.join(HERE,"shots")
    os.makedirs(outdir,exist_ok=True)
    proc=subprocess.Popen([MGBA,"-C","audioSync=0","-g",ROM],cwd=HERE,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    try:
        g=None
        for _ in range(100):
            try:g=Gdb();break
            except OSError:time.sleep(.1)
        if not g:raise RuntimeError("mGBA GDB server did not start")
        try:g.interrupt()
        except Exception:pass
        g.cont();time.sleep(.6);g.interrupt()
        assert g.u32(SYMS["g_state"])==ST_TITLE
        capture(g,outdir,"01_title.png")
        g.call(SYMS["test_step"],KEY_A)
        assert g.u32(SYMS["g_state"])==ST_MENU
        capture(g,outdir,"02_menu.png")
        g.call(SYMS["test_step"],KEY_SELECT)
        assert g.u32(SYMS["g_state"])==ST_MAP
        capture(g,outdir,"03_nepal_map.png")
        g.call(SYMS["test_step"],KEY_B)
        assert g.u32(SYMS["g_state"])==ST_MENU

        # capture all six game screens
        for mode in range(6):
            g.call(SYMS["test_begin"],mode)
            capture(g,outdir,"%02d_game_%d.png"%(4+mode,mode+1))
        print("PASS rendered title, menu, map, and all 6 games")

        # Rock-paper-scissors: five throws, round/match progression.
        g.call(SYMS["test_begin"],0)
        for _ in range(5):
            g.call(SYMS["test_step"],KEY_A)
            assert 0<=g.u32(SYMS["g_ai_choice"])<3
            g.call(SYMS["test_step"],KEY_A)
        assert g.u32(SYMS["g_done"])==1 and g.u32(SYMS["g_round"])==5
        print("PASS RPS AI choices and five-round match")

        # Quiz: answer all five, including a correct first answer.
        g.call(SYMS["test_begin"],1)
        for i,answer in enumerate((0,1,2,0,1)):
            g.set_u32(SYMS["g_choice"],answer)
            g.call(SYMS["test_step"],KEY_A)
            g.call(SYMS["test_step"],KEY_A)
        assert g.u32(SYMS["g_done"])==1 and g.u32(SYMS["g_player_score"])==5
        print("PASS five-question Nepal quiz and AI scoring")

        # Nepal map: first target is Everest (index 4).
        g.call(SYMS["test_begin"],5)
        g.set_u32(SYMS["g_map_choice"],4)
        g.call(SYMS["test_step"],KEY_A)
        assert g.u32(SYMS["g_player_score"])==1
        print("PASS Nepal map landmark selection")

        # Everest and wildlife turn actions advance their AI-controlled rounds.
        g.call(SYMS["test_begin"],2); g.call(SYMS["test_step"],KEY_A)
        assert g.u32(SYMS["g_round"])==1
        g.call(SYMS["test_begin"],3); g.call(SYMS["test_step"],KEY_A)
        assert g.u32(SYMS["g_round"])==1
        g.call(SYMS["test_begin"],4)
        g.set_u32(SYMS["g_car_x"]+4*4,6)
        g.set_u32(SYMS["g_car_dir"]+4*4,1)
        g.call(SYMS["test_step"],0x40)  # D-pad up
        assert g.u32(SYMS["g_player_y"])==5 and g.u32(SYMS["g_done"])==0
        print("PASS Everest weather, wildlife encounter, and traffic movement")
        g.s.close()
        print("ALL NEPAL GAME BOX TESTS PASSED")
    finally:
        try:proc.terminate()
        except Exception:pass

if __name__=="__main__":main()
