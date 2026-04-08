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
