#include "Platform.hpp"

void audioCallback(void* userdata, uint8_t* stream, int len) {
    static uint32_t sampleIndex = 0;
    int16_t* buffer = reinterpret_cast<int16_t*>(stream);
    int samples = len / 2;

    const int sampleRate = 44100;
    const int toneFreq = 440;
    const int period = sampleRate / toneFreq;
    const int16_t volume = 2000;

    for (int i = 0; i < samples; ++i) {
        buffer[i] = ((sampleIndex++ / (period / 2)) % 2) ? volume : -volume;
    }
}

Platform::Platform(const char* title, int windowWidth, int windowHeight) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

    window = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            windowWidth,
            windowHeight,
            SDL_WINDOW_SHOWN
    );

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_AudioSpec desired{};
    desired.freq = 44100;
    desired.format = AUDIO_S16SYS;
    desired.channels = 1;
    desired.samples = 512;
    desired.callback = audioCallback;

    audioDevice = SDL_OpenAudioDevice(nullptr, 0, &desired, nullptr, 0);
}

Platform::~Platform() {
    if (audioDevice != 0) {
        SDL_CloseAudioDevice(audioDevice);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Platform::processInput(uint8_t* keypad) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            return false;
        }
    }

    const SDL_Scancode keymap[] = {
            SDL_SCANCODE_X,
            SDL_SCANCODE_1,
            SDL_SCANCODE_2,
            SDL_SCANCODE_3,
            SDL_SCANCODE_Q,
            SDL_SCANCODE_W,
            SDL_SCANCODE_E,
            SDL_SCANCODE_A,
            SDL_SCANCODE_S,
            SDL_SCANCODE_D,
            SDL_SCANCODE_Z,
            SDL_SCANCODE_C,
            SDL_SCANCODE_4,
            SDL_SCANCODE_R,
            SDL_SCANCODE_F,
            SDL_SCANCODE_V
    };

    const uint8_t* keys = SDL_GetKeyboardState(nullptr);
    for (int i = 0; i < 16; ++i) {
        keypad[i] = keys[keymap[i]] ? 1 : 0;
    }

    return true;
}

void Platform::update(const uint8_t* display, int width, int height) {
    int winW, winH;
    SDL_GetWindowSize(window, &winW, &winH);
    int scaleX = winW / width;
    int scaleY = winH / height;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (display[y * width + x]) {
                SDL_Rect rect = { x * scaleX, y * scaleY, scaleX, scaleY };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

void Platform::updateAudio(bool playSound) {
    if (audioDevice != 0) {
        SDL_PauseAudioDevice(audioDevice, playSound ? 0 : 1);
    }
}
