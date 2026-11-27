#include "Chip8.hpp"
#include <cstring>
#include <fstream>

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
            }
            break;
        case 0x1000:
            pc = nnn;
            break;

        case 0x3000:
            if (V[x] == nn) {
                pc += 2;
            }
            break;

        case 0x6000:
            V[x] = nn;
            break;

        case 0x7000:
            V[x] += nn;
            break;

        case 0xA000:
            I = nnn;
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
