#!/usr/bin/env bash
# Build Nepal Game Box for Game Boy Advance.
set -e
cd "$(dirname "$0")"

if [ -n "$1" ]; then PATH="$1:$PATH"; export PATH; fi
command -v arm-none-eabi-gcc >/dev/null || { echo "arm-none-eabi-gcc not found" >&2; exit 1; }
command -v arm-none-eabi-objcopy >/dev/null || { echo "arm-none-eabi-objcopy not found" >&2; exit 1; }
PY=python3
command -v "$PY" >/dev/null || PY=python

arm-none-eabi-gcc -mcpu=arm7tdmi -marm -O2 -Wall -Wextra -ffreestanding -fno-builtin -c crt0.s -o crt0.o
arm-none-eabi-gcc -mcpu=arm7tdmi -marm -O2 -Wall -Wextra -ffreestanding -fno-builtin -c main.c -o main.o
arm-none-eabi-gcc -mcpu=arm7tdmi -marm -nostdlib -nostartfiles -T gba.ld crt0.o main.o -lgcc -Wl,-Map,nepal-mini-games.map -o nepal-mini-games.elf
arm-none-eabi-objcopy -O binary nepal-mini-games.elf nepal-mini-games_raw.bin
$PY -I fix_gba.py nepal-mini-games_raw.bin nepal-mini-games.gba NEPALGAME NPGM ZJ
echo "Built nepal-mini-games.gba"
