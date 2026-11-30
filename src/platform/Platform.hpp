#pragma once

#include <SDL.h>
#include <cstdint>

class Platform {
public:
    Platform(const char* title, int windowWidth, int windowHeight);
    ~Platform();

    bool processInput(uint8_t* keypad);
    void update(const uint8_t* display, int width, int height);
    void updateAudio(bool playSound);

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_AudioDeviceID audioDevice = 0;
};
