#include <iostream>
#include "core/Chip8.hpp"

int main() {
    Chip8 emu;
    emu.reset();
    emu.cycle();
    return 0;
}
