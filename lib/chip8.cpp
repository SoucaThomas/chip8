#include "chip8.hpp"

#include <cstdint>
#include <cstdlib>
#include <ctime>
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

    case 0x5000: {  // $5XY0 - skip if VX == VY
      if (V[X] == V[Y]) {
        PC += 2;
      }
    } break;

    case 0x6000: {  // $6XNN - set VX to NN
      V[X] = NN;
    } break;

    case 0x7000: {  // $7XNN - add NN to VX (no carry flag)
      V[X] += NN;
    } break;

    case 0x8000: {
      switch (N) {
        case 0x0: {  // $8XY0 - set VX to VY
          V[X] = V[Y];
        } break;

        case 0x1: {  // $8XY1 - Binary OR VX = VX | VY, VY is not affected
          V[X] |= V[Y];
        } break;

        case 0x2: {  // $8XY2 - Binary AND VX = VX & VY, VY is not affected
          V[X] &= V[Y];
        } break;

        case 0x3: {  // $8XY3 - Logical XOR VX = VX ^ VY, VY is not affected
          V[X] ^= V[Y];
        } break;

        case 0x4: {  // $8XY3 - Add VX = VX + VY, VY is not affected ( carry is
                     // set if overflow )
          if (u16(V[X] + V[Y]) > UINT8_MAX) {
            V[0xF] = 1;
          } else {
            V[0xF] = 0;
          }

          V[X] = V[X] + V[Y];
        } break;

        case 0x5: {  // $8XY5 - Sub VX = VX - VY
          if (V[X] >= V[Y]) {
            V[0xF] = 1;
          } else {
            V[0xF] = 0;
          }

          V[X] = V[X] - V[Y];
        } break;

        case 0x7: {  // $8XY7 - Sub VX = VY - VX
          if (V[Y] >= V[X]) {
            V[0xF] = 1;
          } else {
            V[0xF] = 0;
          }

          V[X] = V[Y] - V[X];
        } break;

        case 0x6: {  // $8XY6 - Shift Right
          //* Configurable
          //* https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#8xy6-and-8xye-shift
          if (legacyShift) {
            V[X] = V[Y];
          }

          u16 shifted = V[X] & 0x1;
          V[X] >>= 0x1;
          V[0xF] = shifted;
        } break;

        case 0xE: {  // $8XYE — Shift Left
          if (legacyShift) {
            V[X] = V[Y];
          }

          u16 shifted = (V[X] >> 7) & 0x1;
          V[X] <<= 0x1;
          V[0xF] = shifted;
        } break;
      }
    } break;

    case 0x9000: {  // $9XY0 - skip if VX != VY
      if (V[X] != V[Y]) {
        PC += 2;
      }
    } break;

    case 0xA000: {  // $ANNN - set index to NNN
      I = NNN;
    } break;

    case 0xC000: {  // $CXNN - random
      srand(time(nullptr));
      u16 random = std::rand() % NN;

      V[X] = random & NN;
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

    case 0xE000: {
      switch (NN) {
        case 0x9E: {  // EX9E - skip if key VX is pressed
          if (keys[V[X] & 0xF]) {
            PC += 2;
          }
        } break;

        case 0xA1: {  // EXA1 - skip if key VX is not pressed
          if (!keys[V[X] & 0xF]) {
            PC += 2;
          }
        } break;
      }
    } break;

    case 0xF000: {
      switch (NN) {
        case 0x07: {  // FX07 - set VX to delay timer
          V[X] = delayTimer;
        } break;

        case 0x15: {  // FX15 - set delay timer to VX
          delayTimer = V[X];
        } break;

        case 0x18: {  // FX18 - set sound timer to VX
          soundTimer = V[X];
        } break;

        case 0x1E: {  // FX1E - add VX to I
          I += V[X];
          if (I > 0x0FFF) {
            V[0xF] = 1;
          }
        } break;

        case 0x0A: {  // FX0A - wait for key press
          bool keyPressed = false;
          for (int k = 0; k < 16; k++) {
            if (keys[k]) {
              V[X] = k;
              keyPressed = true;
              break;
            }
          }
          if (!keyPressed) {
            PC -= 2;  // repeat this instruction
          }
        } break;

        case 0x29: {  // FX29 - set I to font character address
          I = 0x050 + (V[X] & 0x0F) * 5;
        } break;

        case 0x33: {  // FX33 - BCD conversion
          memory[I] = V[X] / 100;
          memory[I + 1] = (V[X] / 10) % 10;
          memory[I + 2] = V[X] % 10;
        } break;

        case 0x55: {  // FX55 - store V0..VX to memory at I
          for (int r = 0; r <= X; r++) {
            memory[I + r] = V[r];
          }
        } break;

        case 0x65: {  // FX65 - load V0..VX from memory at I
          for (int r = 0; r <= X; r++) {
            V[r] = memory[I + r];
          }
        } break;
      }
    } break;

    default: {
      printf("0x%04x NOT IMPLEMENTED\n", opcode);
    } break;
  }
}