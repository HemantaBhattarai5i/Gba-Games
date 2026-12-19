@ GBA crt0: header branch stub, stack setup, .data copy, .bss clear
    .arm

    @ 4-byte branch + padding so the cartridge header occupies 0x00..0xBF.
    @ The BIOS jumps to 0x08000000; the rest of the header (logo, title,
    @ checksum) is written afterwards by fix_gba.py.
    .section .header, "ax"
    .global _hdr
_hdr:
    b   _start
    .space 0xBC

    .section .init, "ax"
    .global _start
_start:
    @ set IRQ stack, then switch to system mode and set user stack
    msr     cpsr_c, #0xD2
    ldr     sp, =0x03007FA0
    msr     cpsr_c, #0xDF
    ldr     sp, =0x03007F00

    @ copy .data from ROM (LMA) to IWRAM
    ldr     r0, =__data_lma
    ldr     r1, =__data_start
    ldr     r2, =__data_end
1:  cmp     r1, r2
    ldrlo   r3, [r0], #4
    strlo   r3, [r1], #4
    blo     1b

    @ clear .bss
    mov     r0, #0
    ldr     r1, =__bss_start
    ldr     r2, =__bss_end
1:  cmp     r1, r2
    strlo   r0, [r1], #4
    blo     1b

    bl      main
hang:
    b       hang
