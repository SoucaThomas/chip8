#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "chip8.hpp"
#include "doctest.h"

// Helper: create a fresh Chip8 instance
static Chip8 make_chip8() {
  Chip8 c;
  return c;
}

// Helper: write a 2-byte opcode into memory at the given address
static void write_opcode(Chip8& c, uint16_t addr, uint16_t opcode) {
  c.memory[addr] = (opcode >> 8) & 0xFF;
  c.memory[addr + 1] = opcode & 0xFF;
}

// ============================================================================
// 00E0 — CLS
// ============================================================================
TEST_CASE("00E0 - CLS: clears the display") {
  Chip8 c = make_chip8();

  c.display[10] = 1;
  c.display[400] = 1;

  write_opcode(c, 0x200, 0x00E0);
  c.cycle();

  for (size_t i = 0; i < c.display.size(); i++) {
    CHECK(c.display[i] == 0);
  }
  CHECK(c.drawFlag == true);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 00EE — RET
// ============================================================================
TEST_CASE("00EE - RET: returns from subroutine") {
  Chip8 c = make_chip8();

  // Call subroutine at 0x400, then return
  write_opcode(c, 0x200, 0x2400);  // CALL 0x400
  c.cycle();
  CHECK(c._pc() == 0x400);
  CHECK(c._sp() == 1);

  write_opcode(c, 0x400, 0x00EE);  // RET
  c.cycle();
  CHECK(c._pc() == 0x202);
  CHECK(c._sp() == 0);
}

// ============================================================================
// 1NNN — JMP
// ============================================================================
TEST_CASE("1NNN - JMP: pc set to NNN") {
  Chip8 c = make_chip8();

  write_opcode(c, 0x200, 0x1042);
  c.cycle();

  CHECK(c._pc() == 0x042);
}

// ============================================================================
// 2NNN — CALL
// ============================================================================
TEST_CASE("2NNN - CALL: pushes PC and jumps to NNN") {
  Chip8 c = make_chip8();

  write_opcode(c, 0x200, 0x2400);
  c.cycle();

  CHECK(c._pc() == 0x400);
  CHECK(c._sp() == 1);
  CHECK(c._stack()[0] == 0x202);  // return address (after the CALL instruction)
}

// ============================================================================
// 3XNN — SE VX, NN (skip if equal)
// ============================================================================
TEST_CASE("3XNN - skip when VX == NN") {
  Chip8 c = make_chip8();

  c._setV(0x5, 0x42);
  write_opcode(c, 0x200, 0x3542);  // SE V5, 0x42
  c.cycle();

  CHECK(c._pc() == 0x204);  // skipped: 0x200 + 2 (cycle) + 2 (skip)
}

TEST_CASE("3XNN - no skip when VX != NN") {
  Chip8 c = make_chip8();

  c._setV(0x5, 0x10);
  write_opcode(c, 0x200, 0x3542);  // SE V5, 0x42
  c.cycle();

  CHECK(c._pc() == 0x202);  // no skip
}

// ============================================================================
// 4XNN — SNE VX, NN (skip if not equal)
// ============================================================================
TEST_CASE("4XNN - skip when VX != NN") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x10);
  write_opcode(c, 0x200, 0x4342);  // SNE V3, 0x42
  c.cycle();

  CHECK(c._pc() == 0x204);  // skipped
}

TEST_CASE("4XNN - no skip when VX == NN") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x42);
  write_opcode(c, 0x200, 0x4342);  // SNE V3, 0x42
  c.cycle();

  CHECK(c._pc() == 0x202);  // no skip
}

// ============================================================================
// 5XY0 — SE VX, VY (skip if VX == VY)
// ============================================================================
TEST_CASE("5XY0 - skip when VX == VY") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x42);
  c._setV(0x5, 0x42);
  write_opcode(c, 0x200, 0x5350);
  c.cycle();

  CHECK(c._pc() == 0x204);
}

TEST_CASE("5XY0 - no skip when VX != VY") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x42);
  c._setV(0x5, 0x10);
  write_opcode(c, 0x200, 0x5350);
  c.cycle();

  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 6XNN — LD VX, NN
// ============================================================================
TEST_CASE("6XNN - sets VX to NN") {
  Chip8 c = make_chip8();

  write_opcode(c, 0x200, 0x6A42);  // LD VA, 0x42
  c.cycle();

  CHECK(c._v(0xA) == 0x42);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 7XNN — ADD VX, NN
// ============================================================================
TEST_CASE("7XNN - adds NN to VX") {
  Chip8 c = make_chip8();

  c._setV(0x2, 0x10);
  write_opcode(c, 0x200, 0x7205);  // ADD V2, 0x05
  c.cycle();

  CHECK(c._v(0x2) == 0x15);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("7XNN - wraps on overflow without setting VF") {
  Chip8 c = make_chip8();

  c._setV(0x2, 0xFF);
  c._setV(0xF, 0x00);
  write_opcode(c, 0x200, 0x7202);  // ADD V2, 0x02
  c.cycle();

  CHECK(c._v(0x2) == 0x01);  // 0xFF + 2 wraps to 1
  CHECK(c._v(0xF) == 0x00);  // VF unchanged
}

// ============================================================================
// 8XY0 — LD VX, VY
// ============================================================================
TEST_CASE("8XY0 - sets VX to VY") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x42);
  write_opcode(c, 0x200, 0x8530);  // LD V5, V3
  c.cycle();

  CHECK(c._v(0x5) == 0x42);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 8XY1 — OR VX, VY
// ============================================================================
TEST_CASE("8XY1 - VX = VX | VY") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x0F);
  c._setV(0x2, 0xF0);
  write_opcode(c, 0x200, 0x8121);
  c.cycle();

  CHECK(c._v(0x1) == 0xFF);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 8XY2 — AND VX, VY
// ============================================================================
TEST_CASE("8XY2 - VX = VX & VY") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x0F);
  c._setV(0x2, 0xFF);
  write_opcode(c, 0x200, 0x8122);
  c.cycle();

  CHECK(c._v(0x1) == 0x0F);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 8XY3 — XOR VX, VY
// ============================================================================
TEST_CASE("8XY3 - VX = VX ^ VY") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0xFF);
  c._setV(0x2, 0x0F);
  write_opcode(c, 0x200, 0x8123);
  c.cycle();

  CHECK(c._v(0x1) == 0xF0);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// 8XY4 — ADD VX, VY (with carry)
// ============================================================================
TEST_CASE("8XY4 - add without overflow") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x10);
  c._setV(0x2, 0x20);
  write_opcode(c, 0x200, 0x8124);
  c.cycle();

  CHECK(c._v(0x1) == 0x30);
  CHECK(c._v(0xF) == 0);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("8XY4 - add with overflow sets VF") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0xFF);
  c._setV(0x2, 0x02);
  write_opcode(c, 0x200, 0x8124);
  c.cycle();

  CHECK(c._v(0x1) == 0x01);
  CHECK(c._v(0xF) == 1);
}

// ============================================================================
// 8XY5 — SUB VX, VY
// ============================================================================
TEST_CASE("8XY5 - sub without borrow") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x30);
  c._setV(0x2, 0x10);
  write_opcode(c, 0x200, 0x8125);
  c.cycle();

  CHECK(c._v(0x1) == 0x20);
  CHECK(c._v(0xF) == 1);  // no borrow
  CHECK(c._pc() == 0x202);
}

TEST_CASE("8XY5 - sub with borrow") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x10);
  c._setV(0x2, 0x30);
  write_opcode(c, 0x200, 0x8125);
  c.cycle();

  CHECK(c._v(0x1) == 0xE0);  // underflow wraps
  CHECK(c._v(0xF) == 0);     // borrow
}

// ============================================================================
// 8XY7 — SUBN VX, VY (VX = VY - VX)
// ============================================================================
TEST_CASE("8XY7 - subn without borrow") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x10);
  c._setV(0x2, 0x30);
  write_opcode(c, 0x200, 0x8127);
  c.cycle();

  CHECK(c._v(0x1) == 0x20);
  CHECK(c._v(0xF) == 1);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("8XY7 - subn with borrow") {
  Chip8 c = make_chip8();

  c._setV(0x1, 0x30);
  c._setV(0x2, 0x10);
  write_opcode(c, 0x200, 0x8127);
  c.cycle();

  CHECK(c._v(0x1) == 0xE0);
  CHECK(c._v(0xF) == 0);
}

// ============================================================================
// 8XY6 — SHR VX (shift right)
// ============================================================================
TEST_CASE("8XY6 - shift right, bit 0 was 1") {
  Chip8 c = make_chip8();
  c.legacyShift = false;

  c._setV(0x1, 0x07);  // 0b00000111
  write_opcode(c, 0x200, 0x8106);
  c.cycle();

  CHECK(c._v(0x1) == 0x03);
  CHECK(c._v(0xF) == 1);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("8XY6 - shift right, bit 0 was 0") {
  Chip8 c = make_chip8();
  c.legacyShift = false;

  c._setV(0x1, 0x04);  // 0b00000100
  write_opcode(c, 0x200, 0x8106);
  c.cycle();

  CHECK(c._v(0x1) == 0x02);
  CHECK(c._v(0xF) == 0);
}

TEST_CASE("8XY6 - legacy mode copies VY first") {
  Chip8 c = make_chip8();
  c.legacyShift = true;

  c._setV(0x1, 0x00);
  c._setV(0x2, 0x07);
  write_opcode(c, 0x200, 0x8126);
  c.cycle();

  CHECK(c._v(0x1) == 0x03);
  CHECK(c._v(0xF) == 1);
}

// ============================================================================
// 8XYE — SHL VX (shift left)
// ============================================================================
TEST_CASE("8XYE - shift left, bit 7 was 1") {
  Chip8 c = make_chip8();
  c.legacyShift = false;

  c._setV(0x1, 0x81);  // 0b10000001
  write_opcode(c, 0x200, 0x810E);
  c.cycle();

  CHECK(c._v(0x1) == 0x02);
  CHECK(c._v(0xF) == 1);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("8XYE - shift left, bit 7 was 0") {
  Chip8 c = make_chip8();
  c.legacyShift = false;

  c._setV(0x1, 0x01);
  write_opcode(c, 0x200, 0x810E);
  c.cycle();

  CHECK(c._v(0x1) == 0x02);
  CHECK(c._v(0xF) == 0);
}

// ============================================================================
// 9XY0 — SNE VX, VY (skip if VX != VY)
// ============================================================================
TEST_CASE("9XY0 - skip when VX != VY") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x42);
  c._setV(0x5, 0x10);
  write_opcode(c, 0x200, 0x9350);
  c.cycle();

  CHECK(c._pc() == 0x204);
}

TEST_CASE("9XY0 - no skip when VX == VY") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x42);
  c._setV(0x5, 0x42);
  write_opcode(c, 0x200, 0x9350);
  c.cycle();

  CHECK(c._pc() == 0x202);
}

// ============================================================================
// CXNN — RND VX, NN
// ============================================================================
TEST_CASE("CXNN - result is masked by NN") {
  Chip8 c = make_chip8();

  write_opcode(c, 0x200, 0xC10F);  // RND V1, 0x0F
  c.cycle();

  CHECK((c._v(0x1) & 0xF0) == 0);  // upper nibble must be 0
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// ANNN — LD I, NNN
// ============================================================================
TEST_CASE("ANNN - sets I to NNN") {
  Chip8 c = make_chip8();

  write_opcode(c, 0x200, 0xA123);  // LD I, 0x123
  c.cycle();

  CHECK(c._i() == 0x123);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// DXYN — DRW VX, VY, N
// ============================================================================
TEST_CASE("DXYN - draws a 1-row sprite") {
  Chip8 c = make_chip8();

  // Sprite: 0b10100000 = 0xA0 at memory[0x300]
  c.memory[0x300] = 0xA0;
  c._setI(0x300);
  c._setV(0x0, 0);  // x = 0
  c._setV(0x1, 0);  // y = 0

  write_opcode(c, 0x200, 0xD011);  // DRW V0, V1, 1
  c.cycle();

  CHECK(c.display[0] == 1);
  CHECK(c.display[1] == 0);
  CHECK(c.display[2] == 1);
  CHECK(c.display[3] == 0);
  CHECK(c.display[4] == 0);
  CHECK(c._v(0xF) == 0);
  CHECK(c.drawFlag == true);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("DXYN - XOR sets VF on collision") {
  Chip8 c = make_chip8();

  // Pre-set a pixel that the sprite will overlap
  c.display[0] = 1;

  c.memory[0x300] = 0x80;  // 0b10000000
  c._setI(0x300);
  c._setV(0x0, 0);
  c._setV(0x1, 0);

  write_opcode(c, 0x200, 0xD011);  // DRW V0, V1, 1
  c.cycle();

  CHECK(c.display[0] == 0);  // XOR: 1 ^ 1 = 0
  CHECK(c._v(0xF) == 1);     // collision detected
}

TEST_CASE("DXYN - draws multi-row sprite") {
  Chip8 c = make_chip8();

  c.memory[0x300] = 0xFF;  // row 0: all 8 pixels
  c.memory[0x301] = 0x81;  // row 1: first and last pixel
  c._setI(0x300);
  c._setV(0x0, 2);  // x = 2
  c._setV(0x1, 3);  // y = 3

  write_opcode(c, 0x200, 0xD012);  // DRW V0, V1, 2
  c.cycle();

  // Row 0 at y=3: pixels at x=2..9
  for (int col = 0; col < 8; col++) {
    CHECK(c.display[3 * 64 + 2 + col] == 1);
  }
  // Row 1 at y=4: pixels at x=2 and x=9
  CHECK(c.display[4 * 64 + 2] == 1);
  CHECK(c.display[4 * 64 + 3] == 0);
  CHECK(c.display[4 * 64 + 9] == 1);

  CHECK(c._v(0xF) == 0);
}

TEST_CASE("DXYN - wraps starting coordinates") {
  Chip8 c = make_chip8();

  c.memory[0x300] = 0x80;  // single pixel top-left of sprite
  c._setI(0x300);
  c._setV(0x0, 65);  // 65 & 63 = 1
  c._setV(0x1, 33);  // 33 & 31 = 1

  write_opcode(c, 0x200, 0xD011);  // DRW V0, V1, 1
  c.cycle();

  CHECK(c.display[1 * 64 + 1] == 1);
}

TEST_CASE("DXYN - clips sprite at right edge") {
  Chip8 c = make_chip8();

  c.memory[0x300] = 0xFF;  // 8 pixels wide
  c._setI(0x300);
  c._setV(0x0, 60);  // x = 60, only 4 pixels fit
  c._setV(0x1, 0);

  write_opcode(c, 0x200, 0xD011);
  c.cycle();

  CHECK(c.display[60] == 1);
  CHECK(c.display[61] == 1);
  CHECK(c.display[62] == 1);
  CHECK(c.display[63] == 1);
  // Should not wrap to next row
  CHECK(c.display[64] == 0);
}

TEST_CASE("DXYN - clips sprite at bottom edge") {
  Chip8 c = make_chip8();

  c.memory[0x300] = 0x80;
  c.memory[0x301] = 0x80;
  c.memory[0x302] = 0x80;
  c._setI(0x300);
  c._setV(0x0, 0);
  c._setV(0x1, 31);  // y = 31, only 1 row fits

  write_opcode(c, 0x200, 0xD013);  // DRW V0, V1, 3
  c.cycle();

  CHECK(c.display[31 * 64] == 1);
  // Rows beyond y=31 should not be drawn (no out-of-bounds)
}

// ============================================================================
// EX9E — SKP VX (skip if key pressed)
// ============================================================================
TEST_CASE("EX9E - skip when key VX is pressed") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x5);
  c._setKey(0x5, 1);
  write_opcode(c, 0x200, 0xE39E);
  c.cycle();

  CHECK(c._pc() == 0x204);
}

TEST_CASE("EX9E - no skip when key VX is not pressed") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x5);
  c._setKey(0x5, 0);
  write_opcode(c, 0x200, 0xE39E);
  c.cycle();

  CHECK(c._pc() == 0x202);
}

// ============================================================================
// EXA1 — SKNP VX (skip if key not pressed)
// ============================================================================
TEST_CASE("EXA1 - skip when key VX is not pressed") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x5);
  c._setKey(0x5, 0);
  write_opcode(c, 0x200, 0xE3A1);
  c.cycle();

  CHECK(c._pc() == 0x204);
}

TEST_CASE("EXA1 - no skip when key VX is pressed") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x5);
  c._setKey(0x5, 1);
  write_opcode(c, 0x200, 0xE3A1);
  c.cycle();

  CHECK(c._pc() == 0x202);
}

// ============================================================================
// FX07 — LD VX, DT (set VX to delay timer)
// ============================================================================
TEST_CASE("FX07 - sets VX to delay timer") {
  Chip8 c = make_chip8();

  c._setDelayTimer(42);
  write_opcode(c, 0x200, 0xF507);
  c.cycle();

  CHECK(c._v(0x5) == 42);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// FX15 — LD DT, VX (set delay timer to VX)
// ============================================================================
TEST_CASE("FX15 - sets delay timer to VX") {
  Chip8 c = make_chip8();

  c._setV(0x5, 99);
  write_opcode(c, 0x200, 0xF515);
  c.cycle();

  CHECK(c._delayTimer() == 99);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// FX18 — LD ST, VX (set sound timer to VX)
// ============================================================================
TEST_CASE("FX18 - sets sound timer to VX") {
  Chip8 c = make_chip8();

  c._setV(0x5, 50);
  write_opcode(c, 0x200, 0xF518);
  c.cycle();

  CHECK(c._soundTimer() == 50);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// FX1E — ADD I, VX
// ============================================================================
TEST_CASE("FX1E - adds VX to I") {
  Chip8 c = make_chip8();

  c._setI(0x100);
  c._setV(0x3, 0x20);
  write_opcode(c, 0x200, 0xF31E);
  c.cycle();

  CHECK(c._i() == 0x120);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("FX1E - sets VF on overflow past 0xFFF") {
  Chip8 c = make_chip8();

  c._setI(0x0FF0);
  c._setV(0x3, 0x20);
  write_opcode(c, 0x200, 0xF31E);
  c.cycle();

  CHECK(c._i() == 0x1010);
  CHECK(c._v(0xF) == 1);
}

// ============================================================================
// FX0A — LD VX, K (wait for key press)
// ============================================================================
TEST_CASE("FX0A - waits when no key pressed") {
  Chip8 c = make_chip8();

  write_opcode(c, 0x200, 0xF50A);
  c.cycle();

  CHECK(c._pc() == 0x200);  // PC should not advance
}

TEST_CASE("FX0A - stores key and advances when key pressed") {
  Chip8 c = make_chip8();

  c._setKey(0xA, 1);
  write_opcode(c, 0x200, 0xF50A);
  c.cycle();

  CHECK(c._v(0x5) == 0xA);
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// FX29 — LD F, VX (font character)
// ============================================================================
TEST_CASE("FX29 - sets I to font address for character in VX") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0x0);
  write_opcode(c, 0x200, 0xF329);
  c.cycle();
  CHECK(c._i() == 0x050);

  c._setV(0x3, 0xA);
  write_opcode(c, 0x202, 0xF329);
  c.cycle();
  CHECK(c._i() == 0x050 + 0xA * 5);
}

TEST_CASE("FX29 - uses only lower nibble of VX") {
  Chip8 c = make_chip8();

  c._setV(0x3, 0xF2);  // lower nibble is 2
  write_opcode(c, 0x200, 0xF329);
  c.cycle();
  CHECK(c._i() == 0x050 + 2 * 5);
}

// ============================================================================
// FX33 — BCD
// ============================================================================
TEST_CASE("FX33 - stores BCD of VX at I") {
  Chip8 c = make_chip8();

  c._setI(0x300);
  c._setV(0x5, 156);
  write_opcode(c, 0x200, 0xF533);
  c.cycle();

  CHECK(c.memory[0x300] == 1);
  CHECK(c.memory[0x301] == 5);
  CHECK(c.memory[0x302] == 6);
  CHECK(c._pc() == 0x202);
}

TEST_CASE("FX33 - BCD of 255") {
  Chip8 c = make_chip8();

  c._setI(0x300);
  c._setV(0x5, 255);
  write_opcode(c, 0x200, 0xF533);
  c.cycle();

  CHECK(c.memory[0x300] == 2);
  CHECK(c.memory[0x301] == 5);
  CHECK(c.memory[0x302] == 5);
}

TEST_CASE("FX33 - BCD of 0") {
  Chip8 c = make_chip8();

  c._setI(0x300);
  c._setV(0x5, 0);
  write_opcode(c, 0x200, 0xF533);
  c.cycle();

  CHECK(c.memory[0x300] == 0);
  CHECK(c.memory[0x301] == 0);
  CHECK(c.memory[0x302] == 0);
}

// ============================================================================
// FX55 — LD [I], V0..VX (store registers)
// ============================================================================
TEST_CASE("FX55 - stores V0..VX to memory at I") {
  Chip8 c = make_chip8();

  c._setI(0x300);
  c._setV(0x0, 0xAA);
  c._setV(0x1, 0xBB);
  c._setV(0x2, 0xCC);
  write_opcode(c, 0x200, 0xF255);
  c.cycle();

  CHECK(c.memory[0x300] == 0xAA);
  CHECK(c.memory[0x301] == 0xBB);
  CHECK(c.memory[0x302] == 0xCC);
  CHECK(c._i() == 0x300);  // I unchanged (modern behavior)
  CHECK(c._pc() == 0x202);
}

// ============================================================================
// FX65 — LD V0..VX, [I] (load registers)
// ============================================================================
TEST_CASE("FX65 - loads V0..VX from memory at I") {
  Chip8 c = make_chip8();

  c._setI(0x300);
  c.memory[0x300] = 0x11;
  c.memory[0x301] = 0x22;
  c.memory[0x302] = 0x33;
  write_opcode(c, 0x200, 0xF265);
  c.cycle();

  CHECK(c._v(0x0) == 0x11);
  CHECK(c._v(0x1) == 0x22);
  CHECK(c._v(0x2) == 0x33);
  CHECK(c._i() == 0x300);  // I unchanged (modern behavior)
  CHECK(c._pc() == 0x202);
}
