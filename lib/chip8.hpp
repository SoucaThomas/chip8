#pragma once

#include <array>

#include "commons.hpp"

class Chip8 {
 public:
  Chip8();
  void loadROM(const char* path);
  void cycle();
  void tickTimers();

  void setKey(int i, u8 v) { keys[i] = v; }
  u8 getSoundTimer() const { return soundTimer; }

  std::array<u8, 64 * 32> display{};
  bool drawFlag = false;
  bool legacyShift = true;

 private:
  //   Registers
 public:
  std::array<u8, 4096> memory{};

 private:
  std::array<u8, 16> V{};
  u16 I = 0;
  u16 PC = 0x200;

  //   Stack
  std::array<u16, 16> stack{};
  u8 SP = 0;

  //   Timers
  u8 delayTimer = 0;
  u8 soundTimer = 0;

  //   Input
  std::array<u8, 16> keys{};

  void executeOpcode(u16 opcode);

 public:
  //   For testing
  u16 _pc() const { return PC; }
  void _setPC(u16 v) { PC = v; }
  u16 _sp() const { return SP; }
  std::array<u16, 16> _stack() { return stack; }
  u8 _v(int i) const { return V[i]; }
  void _setV(int i, u8 val) { V[i] = val; }
  u16 _i() const { return I; }
  void _setI(u16 v) { I = v; }
  u8 _delayTimer() const { return delayTimer; }
  void _setDelayTimer(u8 v) { delayTimer = v; }
  u8 _soundTimer() const { return soundTimer; }
  void _setSoundTimer(u8 v) { soundTimer = v; }
  void _setKey(int i, u8 v) { keys[i] = v; }
  u8 _key(int i) const { return keys[i]; }
};
