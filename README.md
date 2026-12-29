# CHIP-8

A C++ CHIP-8 interpreter and emulator built with SDL2. Implements all 35 standard opcodes, 60 Hz delay and sound timers, 440 Hz square-wave audio synthesis, and a CLI ROM selector.

## Showcase

| Pong | Space Invaders | Tetris |
| :---: | :---: | :---: |
| ![Pong](docs/images/pong.gif) | ![Space Invaders](docs/images/space_invaders.gif) | ![Tetris](docs/images/tetris.gif) |

## Architecture & Memory Map

* **Memory (`4096 bytes`):**
    * `0x000` – `0x1FF`: Interpreter space & built-in 4×5 hexadecimal font sprites (`0x050` – `0x09F`).
    * `0x200` – `0xFFF`: Program ROM and working data space.
* **Registers:** 16 8-bit general-purpose registers (`V0`–`VF`, `VF` serves as carry/collision flag), 16-bit index register (`I`), and 16-bit Program Counter (`PC`).
* **Stack:** 16-level call stack with an 8-bit Stack Pointer (`SP`).
* **Display:** `64 × 32` monochrome framebuffer using XOR sprite rendering (`DXYN`) with pixel collision detection.
* **Timers:** Delay (`DT`) and Sound (`ST`) timers decrementing at `60 Hz`.

## Timing & Audio Specifications

| Execution Timing (`600 Hz` CPU / `60 Hz` Timers) | Audio Synthesis (`440 Hz` PCM S16 Square Wave) |
| :---: | :---: |
| ![Timing Diagram](docs/plots/timing_diagram.png) | ![Audio Waveform](docs/plots/audio_waveform.png) |

* **Execution Loop:** 10 CPU fetch-decode-execute cycles per `16.67 ms` frame (`~600 Hz` effective clock), synchronized with `60 Hz` timer updates.
* **Audio Output:** SDL2 audio callback generates a `440 Hz` square wave (`44100 Hz` sample rate, `AUDIO_S16SYS`, amplitude `±2000`) while `ST > 0`.

## Keypad Mapping

| CHIP-8 Keypad | Host Keyboard |
| :---: | :---: |
| `1` `2` `3` `C` | `1` `2` `3` `4` |
| `4` `5` `6` `D` | `Q` `W` `E` `R` |
| `7` `8` `9` `E` | `A` `S` `D` `F` |
| `A` `0` `B` `F` | `Z` `X` `C` `V` |

## Build & Run

### Dependencies
* CMake `3.29+`
* C++20 compiler (GCC / MinGW / Clang / MSVC)
* Git (`SDL2 2.30.8` is fetched and linked statically via `FetchContent`)

### Compilation
```bash
git clone https://github.com/sma1lo/CHIP-8
cd CHIP-8
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### Execution
```bash
./CHIP-8
./CHIP-8 path/to/rom.ch8
```

## Documentation

* [Cowgod's Chip-8 Technical Reference v1.0](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM#0.0)
