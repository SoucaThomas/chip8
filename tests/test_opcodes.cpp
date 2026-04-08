// #define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
// #include "doctest.h"
// #include "chip8.hpp"

int main() { return 0; }

// // Helper: create a fresh Chip8 instance with initialize() already called
// static Chip8 make_chip8() {
//     Chip8 c;
//     c.initialize();
//     return c;
// }

// // Helper: write a 2-byte opcode into memory at the given address
// static void write_opcode(Chip8& c, uint16_t addr, uint16_t opcode) {
//     c.memory[addr]     = (opcode >> 8) & 0xFF;
//     c.memory[addr + 1] = opcode & 0xFF;
// }

// //
// ============================================================================
// // 00E0 — CLS
// //
// ============================================================================
// TEST_CASE("00E0 — CLS: clears the display") {
//     // Set a few pixels in display[] to non-zero
//     // Write 0x00E0 at pc, call emulate_cycle()
//     // Assert: every element of display[] is 0
//     // Assert: draw_flag is true
// }

// //
// ============================================================================
// // 00EE — RET
// //
// ============================================================================
// TEST_CASE("00EE — RET: returns from subroutine") {
//     // Push a return address onto the stack, set sp = 1
//     // Write 0x00EE at pc, call emulate_cycle()
//     // Assert: pc == the pushed return address
//     // Assert: sp decremented by 1
// }

// //
// ============================================================================
// // 1nnn — JP addr
// //
// ============================================================================
// TEST_CASE("1nnn — JP: jumps to address nnn") {
//     // Write 0x1ABC at pc
//     // Call emulate_cycle()
//     // Assert: pc == 0xABC
// }

// //
// ============================================================================
// // 2nnn — CALL addr
// //
// ============================================================================
// TEST_CASE("2nnn — CALL: calls subroutine at nnn") {
//     // Record original pc, write 0x2ABC at pc
//     // Call emulate_cycle()
//     // Assert: stack[0] == original pc + 2 (the return address)
//     // Assert: sp == 1
//     // Assert: pc == 0xABC
// }

// //
// ============================================================================
// // 3xkk — SE Vx, byte
// //
// ============================================================================
// TEST_CASE("3xkk — SE: skip if Vx == kk") {
//     // Subcase "equal": set V[x] = kk, assert pc advanced by 4 (skipped)
//     // Subcase "not equal": set V[x] != kk, assert pc advanced by 2 (not
//     skipped)
// }

// //
// ============================================================================
// // 4xkk — SNE Vx, byte
// //
// ============================================================================
// TEST_CASE("4xkk — SNE: skip if Vx != kk") {
//     // Subcase "not equal": set V[x] != kk, assert pc advanced by 4 (skipped)
//     // Subcase "equal": set V[x] = kk, assert pc advanced by 2 (not skipped)
// }

// //
// ============================================================================
// // 5xy0 — SE Vx, Vy
// //
// ============================================================================
// TEST_CASE("5xy0 — SE: skip if Vx == Vy") {
//     // Subcase "equal": set V[x] = V[y], assert pc advanced by 4
//     // Subcase "not equal": set V[x] != V[y], assert pc advanced by 2
// }

// //
// ============================================================================
// // 6xkk — LD Vx, byte
// //
// ============================================================================
// TEST_CASE("6xkk — LD: set Vx = kk") {
//     // Write 0x6A42 at pc (set V[0xA] = 0x42)
//     // Call emulate_cycle()
//     // Assert: V[0xA] == 0x42
// }

// //
// ============================================================================
// // 7xkk — ADD Vx, byte
// //
// ============================================================================
// TEST_CASE("7xkk — ADD: set Vx = Vx + kk") {
//     // Set V[x] to some value, write 7xkk opcode
//     // Call emulate_cycle()
//     // Assert: V[x] == original + kk (mod 256)
//     // Assert: VF is NOT affected (unlike 8xy4)
// }

// //
// ============================================================================
// // 8xy0 — LD Vx, Vy
// //
// ============================================================================
// TEST_CASE("8xy0 — LD: set Vx = Vy") {
//     // Set V[y] = 0x37, write 0x8xy0
//     // Assert: V[x] == 0x37 after cycle
// }

// //
// ============================================================================
// // 8xy1 — OR Vx, Vy
// //
// ============================================================================
// TEST_CASE("8xy1 — OR: set Vx = Vx | Vy") {
//     // Set V[x] = 0x0F, V[y] = 0xF0
//     // Assert: V[x] == 0xFF after cycle
//     // Note: also test whether VF is reset (depends on quirk mode)
// }

// //
// ============================================================================
// // 8xy2 — AND Vx, Vy
// //
// ============================================================================
// TEST_CASE("8xy2 — AND: set Vx = Vx & Vy") {
//     // Set V[x] = 0x0F, V[y] = 0xF0
//     // Assert: V[x] == 0x00 after cycle
// }

// //
// ============================================================================
// // 8xy3 — XOR Vx, Vy
// //
// ============================================================================
// TEST_CASE("8xy3 — XOR: set Vx = Vx ^ Vy") {
//     // Set V[x] = 0xAA, V[y] = 0x55
//     // Assert: V[x] == 0xFF after cycle
// }

// //
// ============================================================================
// // 8xy4 — ADD Vx, Vy (with carry)
// //
// ============================================================================
// TEST_CASE("8xy4 — ADD: set Vx = Vx + Vy, VF = carry") {
//     // Subcase "no overflow": V[x]=0x01, V[y]=0x02 → V[x]=0x03, VF=0
//     // Subcase "overflow":    V[x]=0xFF, V[y]=0x01 → V[x]=0x00, VF=1
//     // Subcase "x == 0xF":    test that VF holds the carry, not the sum's low
//     byte
// }

// //
// ============================================================================
// // 8xy5 — SUB Vx, Vy (with borrow)
// //
// ============================================================================
// TEST_CASE("8xy5 — SUB: set Vx = Vx - Vy, VF = NOT borrow") {
//     // Subcase "no borrow": V[x]=5, V[y]=3 → V[x]=2, VF=1
//     // Subcase "borrow":    V[x]=3, V[y]=5 → V[x]=254, VF=0
//     // Subcase "equal":     V[x]=5, V[y]=5 → V[x]=0, VF=1
// }

// //
// ============================================================================
// // 8xy6 — SHR Vx
// //
// ============================================================================
// TEST_CASE("8xy6 — SHR: shift Vx right, VF = old LSB") {
//     // Subcase "LSB is 1": V[x]=0x03 → V[x]=0x01, VF=1
//     // Subcase "LSB is 0": V[x]=0x04 → V[x]=0x02, VF=0
// }

// //
// ============================================================================
// // 8xy7 — SUBN Vx, Vy
// //
// ============================================================================
// TEST_CASE("8xy7 — SUBN: set Vx = Vy - Vx, VF = NOT borrow") {
//     // Subcase "no borrow": V[y]=5, V[x]=3 → V[x]=2, VF=1
//     // Subcase "borrow":    V[y]=3, V[x]=5 → V[x]=254, VF=0
// }

// //
// ============================================================================
// // 8xyE — SHL Vx
// //
// ============================================================================
// TEST_CASE("8xyE — SHL: shift Vx left, VF = old MSB") {
//     // Subcase "MSB is 1": V[x]=0x80 → V[x]=0x00, VF=1
//     // Subcase "MSB is 0": V[x]=0x01 → V[x]=0x02, VF=0
// }

// //
// ============================================================================
// // 9xy0 — SNE Vx, Vy
// //
// ============================================================================
// TEST_CASE("9xy0 — SNE: skip if Vx != Vy") {
//     // Subcase "not equal": V[x] != V[y] → pc advances by 4
//     // Subcase "equal": V[x] == V[y] → pc advances by 2
// }

// //
// ============================================================================
// // Annn — LD I, addr
// //
// ============================================================================
// TEST_CASE("Annn — LD I: set I = nnn") {
//     // Write 0xA123 at pc
//     // Assert: I == 0x123 after cycle
// }

// //
// ============================================================================
// // Bnnn — JP V0, addr
// //
// ============================================================================
// TEST_CASE("Bnnn — JP V0: jump to nnn + V0") {
//     // Set V[0] = 0x05, write 0xB100
//     // Assert: pc == 0x105 after cycle
// }

// //
// ============================================================================
// // Cxkk — RND Vx, byte
// //
// ============================================================================
// TEST_CASE("Cxkk — RND: set Vx = random & kk") {
//     // Write 0xCx00 (mask = 0x00)
//     // Assert: V[x] == 0 (any random & 0 == 0)
//     //
//     // Write 0xCxFF (mask = 0xFF) and run multiple times
//     // Assert: result is in range [0, 255] (basic sanity check)
//     // Optionally: run many times and assert not all results are the same
// }

// //
// ============================================================================
// // Dxyn — DRW Vx, Vy, n
// //
// ============================================================================
// TEST_CASE("Dxyn — DRW: draw sprite") {
//     // Subcase "draw without collision":
//     //   Clear display, store a 1-byte sprite (e.g. 0x80 = one pixel) at
//     memory[I]
//     //   Set V[x]=0, V[y]=0, execute Dxy1
//     //   Assert: display[0] is set (non-zero)
//     //   Assert: VF == 0 (no collision)
//     //   Assert: draw_flag == true
//     //
//     // Subcase "draw with collision (XOR erases pixel)":
//     //   Draw the same sprite twice at the same position
//     //   Assert: display[0] is 0 (toggled back off)
//     //   Assert: VF == 1 (collision detected)
//     //
//     // Subcase "wrapping / clipping":
//     //   Set V[x] = 63, V[y] = 31 (bottom-right corner)
//     //   Draw a sprite and verify it clips at screen edges (or wraps,
//     depending on your choice)
// }

// //
// ============================================================================
// // Ex9E — SKP Vx
// //
// ============================================================================
// TEST_CASE("Ex9E — SKP: skip if key Vx is pressed") {
//     // Subcase "key pressed": set keypad[V[x]] = 1 → pc advances by 4
//     // Subcase "key not pressed": set keypad[V[x]] = 0 → pc advances by 2
// }

// //
// ============================================================================
// // ExA1 — SKNP Vx
// //
// ============================================================================
// TEST_CASE("ExA1 — SKNP: skip if key Vx is NOT pressed") {
//     // Subcase "key not pressed": set keypad[V[x]] = 0 → pc advances by 4
//     // Subcase "key pressed": set keypad[V[x]] = 1 → pc advances by 2
// }

// //
// ============================================================================
// // Fx07 — LD Vx, DT
// //
// ============================================================================
// TEST_CASE("Fx07 — LD Vx, DT: set Vx = delay timer") {
//     // Set delay_timer = 0x2A
//     // Assert: V[x] == 0x2A after cycle
// }

// //
// ============================================================================
// // Fx0A — LD Vx, K (wait for key)
// //
// ============================================================================
// TEST_CASE("Fx0A — LD Vx, K: wait for key press") {
//     // Subcase "no key pressed":
//     //   Clear keypad, execute cycle
//     //   Assert: pc has NOT advanced (instruction re-executes)
//     //
//     // Subcase "key pressed":
//     //   Set keypad[5] = 1, execute cycle
//     //   Assert: V[x] == 5
//     //   Assert: pc has advanced past this instruction
// }

// //
// ============================================================================
// // Fx15 — LD DT, Vx
// //
// ============================================================================
// TEST_CASE("Fx15 — LD DT: set delay timer = Vx") {
//     // Set V[x] = 0x1F
//     // Assert: delay_timer == 0x1F after cycle
// }

// //
// ============================================================================
// // Fx18 — LD ST, Vx
// //
// ============================================================================
// TEST_CASE("Fx18 — LD ST: set sound timer = Vx") {
//     // Set V[x] = 0x0A
//     // Assert: sound_timer == 0x0A after cycle
// }

// //
// ============================================================================
// // Fx1E — ADD I, Vx
// //
// ============================================================================
// TEST_CASE("Fx1E — ADD I: set I = I + Vx") {
//     // Set I = 0x100, V[x] = 0x20
//     // Assert: I == 0x120 after cycle
//     // Optional: test overflow past 0xFFF if emulating VF side effect
// }

// //
// ============================================================================
// // Fx29 — LD F, Vx (font sprite address)
// //
// ============================================================================
// TEST_CASE("Fx29 — LD F: set I to font sprite location for digit Vx") {
//     // Set V[x] = 0 → I should point to font sprite for '0' (address 0x000)
//     // Set V[x] = 1 → I should be 5 (0x005)
//     // Set V[x] = 0xF → I should be 75 (0x04B)
//     // Verify the memory at I matches the expected font sprite bytes
// }

// //
// ============================================================================
// // Fx33 — LD B, Vx (BCD)
// //
// ============================================================================
// TEST_CASE("Fx33 — BCD: store BCD of Vx at I, I+1, I+2") {
//     // Set V[x] = 255, I = 0x300
//     // Assert: memory[0x300] == 2, memory[0x301] == 5, memory[0x302] == 5
//     //
//     // Set V[x] = 0
//     // Assert: memory[I..I+2] == {0, 0, 0}
//     //
//     // Set V[x] = 123
//     // Assert: memory[I..I+2] == {1, 2, 3}
// }

// //
// ============================================================================
// // Fx55 — LD [I], Vx (register dump)
// //
// ============================================================================
// TEST_CASE("Fx55 — LD [I]: store V0..Vx to memory at I") {
//     // Set V[0]=0xAA, V[1]=0xBB, V[2]=0xCC, I = 0x400
//     // Execute with x=2
//     // Assert: memory[0x400]=0xAA, memory[0x401]=0xBB, memory[0x402]=0xCC
//     // Assert: memory[0x403] is unchanged (only V0..Vx, not beyond)
//     // If emulating original quirk: assert I == 0x403 after execution
// }

// //
// ============================================================================
// // Fx65 — LD Vx, [I] (register load)
// //
// ============================================================================
// TEST_CASE("Fx65 — LD Vx: load V0..Vx from memory at I") {
//     // Set memory[0x400]=0x11, memory[0x401]=0x22, memory[0x402]=0x33, I =
//     0x400
//     // Execute with x=2
//     // Assert: V[0]=0x11, V[1]=0x22, V[2]=0x33
//     // Assert: V[3] is unchanged
//     // If emulating original quirk: assert I == 0x403
// }

// //
// ============================================================================
// // Timer tests
// //
// ============================================================================
// TEST_CASE("tick_timers decrements delay and sound timers") {
//     // Set delay_timer = 5, sound_timer = 3
//     // Call tick_timers()
//     // Assert: delay_timer == 4, sound_timer == 2
//     //
//     // Set delay_timer = 0, sound_timer = 0
//     // Call tick_timers()
//     // Assert: both remain 0 (never go negative)
// }

// //
// ============================================================================
// // Initialization tests
// //
// ============================================================================
// TEST_CASE("initialize resets state and loads fontset") {
//     // Call initialize()
//     // Assert: pc == 0x200
//     // Assert: sp == 0, I == 0
//     // Assert: all V registers are 0
//     // Assert: display is cleared
//     // Assert: memory[0x00..0x4F] matches FONTSET
// }
