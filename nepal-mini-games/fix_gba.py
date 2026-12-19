#!/usr/bin/env python3
"""Patch a raw GBA binary with a valid cartridge header.

Takes the output of `objcopy -O binary` (which already contains the 4-byte
`b _start` branch at 0x000000 from crt0.s's .header section) and writes the
Nintendo logo, title, game/maker codes and the header complement checksum.
The result boots on real hardware as well as emulators.

Usage:
  python fix_gba.py <raw.bin> <out.gba> [title] [gamecode] [makercode]

The Nintendo logo bytes are built in, so no external gbafix source is needed.
"""
import sys

# 156-byte Nintendo logo required by the GBA BIOS boot check.
LOGO = bytes.fromhex(
    "24ffae51699aa2213d84820a84e409ad11248b98c0817f21a352be199309ce"
    "2010464a4af82731ec58c7e83382e3cebf85f4df94ce4b09c194568ac01372a7"
    "fc9f844d73a3ca9a615897a327fc039876231dc7610304ae56bf38840040a70e"
    "fdff52fe036f9530f197fbc08560d68025a963be03014e38e2f9a234ffbb3e03"
    "44780090cb88113a9465c07c6387f03cafd625e48b380aac7221d4f807"
)
assert len(LOGO) == 156


def main():
    if len(sys.argv) < 3:
        raise SystemExit(
            "usage: fix_gba.py <raw.bin> <out.gba> [title] [gamecode] [makercode]")
    src, dst = sys.argv[1], sys.argv[2]
    title = (sys.argv[3] if len(sys.argv) > 3 else "FLAPPYBIRD").encode("ascii")[:12]
    gamecode = (sys.argv[4] if len(sys.argv) > 4 else "AFBP").encode("ascii")[:4]
    makercode = (sys.argv[5] if len(sys.argv) > 5 else "ZJ").encode("ascii")[:2]

    data = bytearray(open(src, "rb").read())
    if len(data) < 0xC0:
        raise SystemExit("rom too small")

    # keep the branch instruction written by crt0 (.header section)
    data[0x04:0xA0] = LOGO
    data[0xA0:0xAC] = title.ljust(12, b"\0")      # title (12 chars)
    data[0xAC:0xB0] = gamecode.ljust(4, b"\0")    # game code
    data[0xB0:0xB2] = makercode.ljust(2, b"\0")   # maker code
    data[0xB2] = 0x96                             # fixed value
    data[0xB3] = 0x00                             # main unit code
    data[0xB4] = 0x00                             # device type: ROM only
    data[0xBC] = 0x00                             # software version

    # header complement checksum: sum(0xA0..0xBD) + 0x19 == 0 (mod 256)
    chk = 0
    for i in range(0xA0, 0xBD):
        chk -= data[i]
    chk -= 0x19
    data[0xBD] = chk & 0xFF

    while len(data) % 4:
        data.append(0)

    open(dst, "wb").write(bytes(data))
    print("wrote %s (%d bytes), header checksum 0x%02X" % (dst, len(data), data[0xBD]))


if __name__ == "__main__":
    main()
