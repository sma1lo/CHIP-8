#include "Chip8.hpp"
#include <cstring>
#include <fstream>
#include <cstdlib>

void Chip8::reset() {
    pc = 0x200;
    I = 0;
    sp = 0;
    delayTimer = 0;
    soundTimer = 0;

    V.fill(0);
    std::memset(memory, 0, sizeof(memory));
    std::memset(stack, 0, sizeof(stack));
    std::memset(display, 0, sizeof(display));
    std::memset(keypad, 0, sizeof(keypad));

    const unsigned int FONTSET_SIZE = 80;

    uint8_t fontset[FONTSET_SIZE] = {
            0xF0, 0x90, 0x90, 0x90, 0xF0,
            0x20, 0x60, 0x20, 0x20, 0x70,
            0xF0, 0x10, 0xF0, 0x80, 0xF0,
            0xF0, 0x10, 0xF0, 0x10, 0xF0,
            0x90, 0x90, 0xF0, 0x10, 0x10,
            0xF0, 0x80, 0xF0, 0x10, 0xF0,
            0xF0, 0x80, 0xF0, 0x90, 0xF0,
            0xF0, 0x10, 0x20, 0x40, 0x40,
            0xF0, 0x90, 0xF0, 0x90, 0xF0,
            0xF0, 0x90, 0xF0, 0x10, 0xF0,
            0xF0, 0x90, 0xF0, 0x90, 0x90,
            0xE0, 0x90, 0xE0, 0x90, 0xE0,
            0xF0, 0x80, 0x80, 0x80, 0xF0,
            0xE0, 0x90, 0x90, 0x90, 0xE0,
            0xF0, 0x80, 0xF0, 0x80, 0xF0,
            0xF0, 0x80, 0xF0, 0x80, 0x80
    };

    for (int i = 0; i < 80; ++i) {
        memory[0x050 + i] = fontset[i];
    }
}

void Chip8::cycle() {
    uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];
    pc += 2;

    uint16_t nnn = opcode & 0x0FFF;
    uint8_t nn = opcode & 0x00FF;
    uint8_t n = opcode & 0x000F;
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    switch (opcode & 0xF000) {
        case 0x0000:
            if (opcode == 0x00E0) {
                std::memset(display, 0, sizeof(display));
            } else if (opcode == 0x00EE) {
                sp--;
                pc = stack[sp];
            }
            break;

        case 0x1000:
            pc = nnn;
            break;

        case 0x2000:
            stack[sp] = pc;
            sp++;
            pc = nnn;
            break;

        case 0x3000:
            if (V[x] == nn) {
                pc += 2;
            }
            break;

        case 0x4000:
            if (V[x] != nn) {
                pc += 2;
            }
            break;

        case 0x5000:
            if (V[x] == V[y]) {
                pc += 2;
            }
            break;

        case 0x6000:
            V[x] = nn;
            break;

        case 0x7000:
            V[x] += nn;
            break;

        case 0x8000:
            switch (n) {
                case 0x0: V[x] = V[y]; break;
                case 0x1: V[x] |= V[y]; break;
                case 0x2: V[x] &= V[y]; break;
                case 0x3: V[x] ^= V[y]; break;
                case 0x4: {
                    uint16_t sum = V[x] + V[y];
                    V[0xF] = (sum > 255) ? 1 : 0;
                    V[x] = sum & 0xFF;
                    break;
                }
                case 0x5: {
                    uint8_t flag = (V[x] >= V[y]) ? 1 : 0;
                    V[x] -= V[y];
                    V[0xF] = flag;
                    break;
                }
                case 0x6: {
                    uint8_t flag = V[x] & 0x1;
                    V[x] >>= 1;
                    V[0xF] = flag;
                    break;
                }
                case 0x7: {
                    uint8_t flag = (V[y] >= V[x]) ? 1 : 0;
                    V[x] = V[y] - V[x];
                    V[0xF] = flag;
                    break;
                }
                case 0xE: {
                    uint8_t flag = (V[x] & 0x80) >> 7;
                    V[x] <<= 1;
                    V[0xF] = flag;
                    break;
                }
            }
            break;

        case 0x9000:
            if (V[x] != V[y]) {
                pc += 2;
            }
            break;

        case 0xA000:
            I = nnn;
            break;

        case 0xB000:
            pc = nnn + V[0];
            break;

        case 0xC000:
            V[x] = (std::rand() % 256) & nn;
            break;

        case 0xD000: {
            V[0xF] = 0;

            for (int row = 0; row < n; ++row) {
                uint8_t spriteByte = memory[I + row];
                for (int col = 0; col < 8; ++col) {
                    if ((spriteByte & (0x80 >> col)) != 0) {
                        int px = (V[x] + col) % 64;
                        int py = (V[y] + row) % 32;
                        int index = py * 64 + px;

                        if (display[index] == 1) {
                            V[0xF] = 1;
                        }
                        display[index] ^= 1;
                    }
                }
            }
            break;
        }

        case 0xE000:
            if (nn == 0x9E) {
                if (keypad[V[x]] != 0) pc += 2;
            } else if (nn == 0xA1) {
                if (keypad[V[x]] == 0) pc += 2;
            }
            break;

        case 0xF000:
            switch (nn) {
                case 0x07: V[x] = delayTimer; break;
                case 0x0A: {
                    bool pressed = false;
                    for (int i = 0; i < 16; ++i) {
                        if (keypad[i] != 0) {
                            V[x] = i;
                            pressed = true;
                            break;
                        }
                    }
                    if (!pressed) pc -= 2;
                    break;
                }
                case 0x15: delayTimer = V[x]; break;
                case 0x18: soundTimer = V[x]; break;
                case 0x1E: I += V[x]; break;
                case 0x29: I = 0x050 + (V[x] * 5); break;
                case 0x33:
                    memory[I]     = V[x] / 100;
                    memory[I + 1] = (V[x] / 10) % 10;
                    memory[I + 2] = V[x] % 10;
                    break;
                case 0x55:
                    for (int i = 0; i <= x; ++i) memory[I + i] = V[i];
                    break;
                case 0x65:
                    for (int i = 0; i <= x; ++i) V[i] = memory[I + i];
                    break;
            }
            break;
    }
}

const unsigned int START_ADDRESS = 0x200;

void Chip8::loadROM(char const *filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (file.is_open()) {
        std::streampos size = file.tellg();
        char *buffer = new char[size];

        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();

        for (long i = 0; i < size; i++) {
            memory[START_ADDRESS + i] = buffer[i];
        }
        delete[] buffer;
    }
}

void Chip8::tickTimers() {
    if (delayTimer > 0)
    {
        --delayTimer;
    }
    if (soundTimer > 0)
    {
        --soundTimer;
    }
}
