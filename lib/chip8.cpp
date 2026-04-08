#include "chip8.hpp"

#include <fstream>
#include <ios>
#include <stdexcept>

#include "commons.hpp"

static constexpr std::array<uint8_t, 80> FONT = {
    0xF0, 0x90, 0x90, 0x90, 0xF0,  // 0
    0x20, 0x60, 0x20, 0x20, 0x70,  // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0,  // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0,  // 3
    0x90, 0x90, 0xF0, 0x10, 0x10,  // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0,  // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0,  // 6
    0xF0, 0x10, 0x20, 0x40, 0x40,  // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0,  // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0,  // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90,  // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0,  // B
    0xF0, 0x80, 0x80, 0x80, 0xF0,  // C
    0xE0, 0x90, 0x90, 0x90, 0xE0,  // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0,  // E
    0xF0, 0x80, 0xF0, 0x80, 0x80   // F
};

Chip8::Chip8() {
  for (int i = 0; i < 80; i++) {
    memory[0x050 + i] = FONT[i];
  }
}

void Chip8::loadROM(const char* path) {
  std::ifstream file(path, std::ios_base::binary | std::ios_base::ate);
  if (!file) throw std::runtime_error("Failed to open ROM!");

  std::streamsize size = file.tellg();
  file.seekg(0, std::ios::beg);
  file.read(reinterpret_cast<char*>(&memory[0x200]), size);
}

void Chip8::cycle() {
  u16 opcode = (memory[PC] << 8) | memory[PC + 1];
  PC += 2;

  executeOpcode(opcode);
}

void Chip8::tickTimers() {
  if (delayTimer > 0) delayTimer--;
  if (soundTimer > 0) soundTimer--;
}

void Chip8::executeOpcode(u16 opcode) {
  u16 op = opcode & 0xF000;

  u8 X = (opcode & 0x0F00) >> 8;
  u8 Y = (opcode & 0x00F0) >> 4;
  u8 N = opcode & 0x000F;
  u8 NN = opcode & 0x00FF;
  u16 NNN = opcode & 0x0FFF;

  switch (op) {
    case 0x0000: {
      switch (opcode) {
        case 0x00E0:  // CLS - clear screen
          for (u8& pixel : display) {
            pixel = 0;
          }
          drawFlag = true;
          break;

        case 0x00EE:  // RET - return from subroutine
          SP--;
          PC = stack[SP];
          break;
      }
    } break;

    case 0x1000: {  // JMP - $1NNN jump to NNN
      PC = NNN;
    } break;

    case 0x2000: {  // Subroutines - $2NNN save PC to stack then go to NNN
      stack[SP] = PC;
      SP++;

      PC = NNN;
    } break;

    case 0x3000: {  // $3XNN - skip if VX == NN
      if (V[X] == NN) {
        PC += 2;
      }
    } break;

    case 0x4000: {  // $4XNN - skip if VX != NN
      if (V[X] != NN) {
        PC += 2;
      }
    } break;

    case 0x6000: {  // $6XNN - set VX to NN
      V[X] = NN;
    } break;

    case 0x7000: {  // $7XNN - add NN to VX (no carry flag)
      V[X] += NN;
    } break;

    case 0xA000: {  // $ANNN - set index to NNN
      I = NNN;
    } break;

    case 0xD000: {  // $DXYN - draw n pixels from sprite
      u8 xPos = V[X] & 63;
      u8 yPos = V[Y] & 31;
      V[0xF] = 0;

      for (u8 row = 0; row < N; row++) {
        if (yPos + row >= 32) break;
        u8 spriteByte = memory[I + row];
        for (u8 col = 0; col < 8; col++) {
          if (xPos + col >= 64) break;
          if (spriteByte & (0x80 >> col)) {
            u16 idx = (yPos + row) * 64 + (xPos + col);
            if (display[idx] == 1) {
              V[0xF] = 1;
            }
            display[idx] ^= 1;
          }
        }
      }
      drawFlag = true;
    } break;
  }
}