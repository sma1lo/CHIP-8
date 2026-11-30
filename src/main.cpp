#include <SDL.h>
#include "core/Chip8.hpp"
#include "platform/Platform.hpp"

int main(int argc, char* argv[]) {
    Platform platform("CHIP-Box", 640, 320);
    Chip8 emu;
    emu.reset();
    emu.loadROM("../src/roms/Space Invaders [David Winter] (alt).ch8");

    while (platform.processInput(emu.keypad)) {
        for (int i = 0; i < 10; ++i) {
            emu.cycle();
        }
        emu.tickTimers();
        platform.updateAudio(emu.soundTimer > 0);

        platform.update(emu.display, 64, 32);
        SDL_Delay(16);
    }

    return 0;
}
