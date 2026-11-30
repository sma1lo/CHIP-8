#pragma once

#include <cstdint>
#include <array>

class Chip8 {

public:
    uint16_t pc = 0x200;
    uint16_t I = 0;
    std::array<uint8_t, 16> V{};
    uint8_t memory[4096]{};
    uint16_t stack[16]{};
    uint8_t sp = 0;
    uint8_t delayTimer = 0;
    uint8_t soundTimer = 0;
    uint8_t display[64 * 32]{};
    uint8_t keypad[16]{};

    void reset();
    void cycle();
    void loadROM(const char *filename);
    void tickTimers();
};
