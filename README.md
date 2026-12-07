# chip8

A CHIP-8 emulator in C++17 with SDL2.

![Flight Runner running in the emulator](docs/screenshot.png)

The UI borrows from the COSMAC VIP, the 1977 kit computer CHIP-8 was written
for. The VIP drew to a black-and-white TV, so the screen is a grid of white
phosphor dots that fade out over a few frames instead of switching off at once.
The fade also hides most of the flicker CHIP-8 games are known for.

Next to the screen is the VIP's 4×4 hex keypad. Keys light up while they're
held, and each one shows the keyboard key it's mapped to. Under it are the live
registers (V0 to VF, I, PC, SP and both timers). The red Q light in the corner
comes on while the sound timer runs, like the VIP's Q LED did. All the text is
drawn in the CHIP-8 font, and the hex digits are read from the emulator's own
memory at 0x050.

## Building

You need CMake 3.20+, a C++17 compiler and SDL2 (`brew install sdl2` on macOS).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Running

```bash
./build/app/chip8 "roms/Flight Runner.ch8" --cycles 15
```

| Option | Default | |
|---|---|---|
| `--cycles N` | 10 | Instructions run per frame (60 frames a second). Games often expect between 7 and 30. |
| `--shot FRAME FILE.bmp` | | Saves the window on that frame and exits. |

### Controls

The keypad maps onto the left side of the keyboard:

```
CHIP-8      Keyboard
1 2 3 C     1 2 3 4
4 5 6 D     Q W E R
7 8 9 E     A S D F
A 0 B F     Z X C V
```

F12 saves a screenshot to `chip8-N.bmp` and Esc quits.

## Tests

The opcode tests use [doctest](https://github.com/doctest/doctest):

```bash
cmake --build build --target run_tests
```

## Known gaps

- `BNNN` (jump to NNN + V0) isn't implemented yet, so games that use it break.
- `FX55` and `FX65` leave I unchanged (the later SCHIP behaviour). Most games
  written in Octo expect the original VIP behaviour, where I moves past the
  stored registers.
- There's no sound yet. The Q light shows when a beep would play.

## ROMs

- `IBM Logo.ch8` is the usual first test ROM.
- `Flight Runner.ch8` is by TodPunk, from John Earnest's
  [CHIP-8 Archive](https://github.com/JohnEarnest/chip8Archive), which is
  released under CC0.
