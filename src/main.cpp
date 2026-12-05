#include <SDL.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>
#include "core/Chip8.hpp"
#include "platform/Platform.hpp"

#ifdef _WIN32

#include <windows.h>

#endif

namespace fs = std::filesystem;

std::string selectRomFromFolder(const std::string &folderPath) {
    std::vector<fs::path> roms;

    if (fs::exists(folderPath) && fs::is_directory(folderPath)) {
        for (const auto &entry: fs::directory_iterator(folderPath)) {
            if (entry.is_regular_file()) {
                roms.push_back(entry.path());
            }
        }
    }

    if (roms.empty()) {
        std::cout << "ROM folder is empty or not found. Loading default ROM...\n";
        return "../src/roms/TETRIS";
    }

    std::sort(roms.begin(), roms.end());

    std::cout << "=== Select a CHIP-8 ROM ===\n";
    for (size_t i = 0; i < roms.size(); ++i) {
        std::cout << i + 1 << ". " << roms[i].filename().string() << "\n";
    }

    size_t choice = 0;
    while (choice < 1 || choice > roms.size()) {
        std::cout << "\nEnter number (1-" << roms.size() << "): ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
    }

    return roms[choice - 1].string();
}

int main(int argc, char *argv[]) {
    std::string defaultFolder = fs::exists("roms") ? "roms" : "../src/roms";
    std::string romPath = (argc > 1) ? std::string(argv[1]) : selectRomFromFolder(defaultFolder);

#ifdef _WIN32
    FreeConsole();
#endif

    std::string windowTitle = "CHIP-8 - " + fs::path(romPath).filename().string();
    Platform platform(windowTitle.c_str(), 640, 320);

    Chip8 emu;
    emu.reset();
    emu.loadROM(romPath.c_str());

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
