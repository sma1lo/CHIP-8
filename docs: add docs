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

## Instruction Set (35 Opcodes)

| Opcode | Mnemonic | Description |
| :--- | :--- | :--- |
| `00E0` | `CLS` | Clear the display. |
| `00EE` | `RET` | Return from a subroutine. |
| `0NNN` | `SYS addr` | Jump to a machine code routine at `NNN` (ignored by modern interpreters). |
| `1NNN` | `JP addr` | Jump to address `NNN`. |
| `2NNN` | `CALL addr` | Call subroutine at `NNN`. |
| `3XNN` | `SE Vx, byte` | Skip next instruction if `Vx == NN`. |
| `4XNN` | `SNE Vx, byte` | Skip next instruction if `Vx != NN`. |
| `5XY0` | `SE Vx, Vy` | Skip next instruction if `Vx == Vy`. |
| `6XNN` | `LD Vx, byte` | Set `Vx = NN`. |
| `7XNN` | `ADD Vx, byte` | Set `Vx = Vx + NN`. |
| `8XY0` | `LD Vx, Vy` | Set `Vx = Vy`. |
| `8XY1` | `OR Vx, Vy` | Set `Vx = Vx OR Vy`. |
| `8XY2` | `AND Vx, Vy` | Set `Vx = Vx AND Vy`. |
| `8XY3` | `XOR Vx, Vy` | Set `Vx = Vx XOR Vy`. |
| `8XY4` | `ADD Vx, Vy` | Set `Vx = Vx + Vy`, set `VF = carry`. |
| `8XY5` | `SUB Vx, Vy` | Set `Vx = Vx - Vy`, set `VF = NOT borrow`. |
| `8XY6` | `SHR Vx` | Set `Vx = Vx SHR 1`, store LSB in `VF`. |
| `8XY7` | `SUBN Vx, Vy` | Set `Vx = Vy - Vx`, set `VF = NOT borrow`. |
| `8XYE` | `SHL Vx` | Set `Vx = Vx SHL 1`, store MSB in `VF`. |
| `9XY0` | `SNE Vx, Vy` | Skip next instruction if `Vx != Vy`. |
| `ANNN` | `LD I, addr` | Set `I = NNN`. |
| `BNNN` | `JP V0, addr` | Jump to location `NNN + V0`. |
| `CXNN` | `RND Vx, byte` | Set `Vx = random byte AND NN`. |
| `DXYN` | `DRW Vx, Vy, n` | Display `N`-byte sprite at `(Vx, Vy)` from memory `I`, set `VF = collision`. |
| `EX9E` | `SKP Vx` | Skip next instruction if key with value `Vx` is pressed. |
| `EXA1` | `SKNP Vx` | Skip next instruction if key with value `Vx` is not pressed. |
| `FX07` | `LD Vx, DT` | Set `Vx = delay timer value`. |
| `FX0A` | `LD Vx, K` | Wait for a key press, store key value in `Vx`. |
| `FX15` | `LD DT, Vx` | Set delay timer = `Vx`. |
| `FX18` | `LD ST, Vx` | Set sound timer = `Vx`. |
| `FX1E` | `ADD I, Vx` | Set `I = I + Vx`. |
| `FX29` | `LD F, Vx` | Set `I` = location of sprite for digit `Vx`. |
| `FX33` | `LD B, Vx` | Store BCD representation of `Vx` in memory `I`, `I+1`, and `I+2`. |
| `FX55` | `LD [I], Vx` | Store registers `V0` through `Vx` in memory starting at `I`. |
| `FX65` | `LD Vx, [I]` | Read registers `V0` through `Vx` from memory starting at `I`. |

## Documentation

* [Cowgod's Chip-8 Technical Reference v1.0](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM#0.0)
