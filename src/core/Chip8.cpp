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
}

void Chip8::cycle() {
    uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];
    pc += 2;
}

const unsigned int START_ADDRESS = 0x200;
void Chip8::loadROM(char const* filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if(file.is_open()){
        std::streampos size = file.tellg();
        char* buffer = new char[size];

        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();

        for(long i = 0; i < size; i++){
            memory[START_ADDRESS + i] = buffer[i];
        }
        delete[] buffer;
    }
}
