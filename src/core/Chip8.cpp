#include "Chip8.hpp"
#include <cstring>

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
}

void Chip8::cycle() {
    uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];
    pc += 2;
}
