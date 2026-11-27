#include <iostream>
#include "core/Chip8.hpp"

int main() {
    Chip8 emu;
    emu.reset();
    emu.loadROM("../src/roms/IBM Logo.ch8");

    for (int i = 0; i < 25; ++i) {
        emu.cycle();
    }

    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 64; ++x) {
            std::cout << (emu.display[y * 64 + x] ? '#' : ' ');
        }
        std::cout << '\n';
    }
    return 0;
}
