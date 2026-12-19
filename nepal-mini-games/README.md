# Nepal Game Box

A six-game Nepal-themed homebrew collection for Game Boy Advance. Compete against simple computer opponents, make smart choices, and explore a stylized map of Nepal with landmark pins.

**Made by Hemanta Bhattarai** · [github.com/HemantaBhattarai5i](https://github.com/HemantaBhattarai5i)

![Nepal Game Box menu](shots/02_menu.png)

| Nepal map | Rock-Paper-Scissors | Everest Trek |
| --- | --- | --- |
| ![Map](shots/03_nepal_map.png) | ![RPS](shots/04_game_1.png) | ![Trek](shots/06_game_3.png) |

## Download and play

Open [`nepal-mini-games.gba`](nepal-mini-games.gba) in mGBA, My Boy!, VBA-M, or another GBA emulator. Compatible flashcarts can also be used.

### Controls

| Button | Action |
| --- | --- |
| D-pad | Navigate menus, select answers, move on the road/map |
| A | Confirm, throw, answer, or take an action |
| B | Return to the game menu |
| Start | Return to the game menu |
| Select | Open the large Nepal map from the game menu |

## Six mini-games

1. **Rock Paper Scissors** — five rounds against an adaptive, beatable AI. Use Left/Right to choose a hand and A to throw.
2. **Nepal Quiz Duel** — answer five questions about Nepal and compete with the quiz AI.
3. **Everest Trek** — climb, rest, or check the forecast. Computer-controlled weather changes the risk each turn; manage stamina to reach the summit.
4. **Chitwan Ranger** — safely observe rhinos, tigers, and elephants. Choose how to respond to the animal's changing behavior and compare your field report with the AI ranger.
5. **Kathmandu Traffic Dash** — move through shifting AI traffic and reach Durbar Square without a collision.
6. **Nepal Map Challenge** — move a pin to the requested place and race the map AI for points.

The Nepal map is shown on the title/menu screens and has a larger explorer view with pins for Kathmandu, Pokhara, Chitwan, Lumbini, Everest, and Janakpur. It is a simplified game illustration, not a navigational or official administrative map.

## Build

Requires Python 3 and an ARM GCC toolchain (`arm-none-eabi-gcc` and `arm-none-eabi-objcopy`):

```sh
./build.sh
# Or specify the toolchain's bin directory:
./build.sh /path/to/arm-none-eabi/bin
```

The script builds the bare-metal C source and writes a valid GBA cartridge header. No libgba or external assets are required.

## Project files

- `nepal-mini-games.gba` — playable ROM.
- `main.c` — game logic, rendering, map illustration, AI, controls, and sound.
- `gba.h`, `crt0.s`, `gba.ld` — GBA hardware definitions, startup code, and linker script.
- `fix_gba.py`, `build.sh` — cartridge header patcher and build script.
- `shots/` — emulator screenshots of the menu and games.

## Credits and disclaimer

Made by **Hemanta Bhattarai** · [GitHub](https://github.com/HemantaBhattarai5i)

This is an independent homebrew game and is not affiliated with Nintendo or any government or tourism organization. The map and mini-games are for entertainment and general learning.
