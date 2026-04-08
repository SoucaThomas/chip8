#include "chip8.hpp"
#include <SDL.h>
#include <iostream>

// CHIP-8 keypad layout → SDL key mapping:
//
// CHIP-8 keypad:    Keyboard mapping:
// 1 2 3 C           1 2 3 4
// 4 5 6 D           Q W E R
// 7 8 9 E           A S D F
// A 0 B F           Z X C V

int main(int argc, char* argv[]) {
    // --- Argument parsing ---
    // Expect one argument: the path to a CHIP-8 ROM file
    // Print usage and exit if missing

    // --- Initialize the CHIP-8 ---
    // Create a Chip8 instance
    // Call initialize() to reset all state and load the fontset
    // Call load_rom(argv[1]) — exit with error message if it fails

    // --- SDL initialization ---
    // SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)
    // Create a window: title "CHIP-8", size = 64*scale x 32*scale (scale ~10-20)
    // Create an SDL_Renderer with SDL_RENDERER_ACCELERATED
    // Create an SDL_Texture with SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 64x32
    // Handle errors: print SDL_GetError() and exit

    // --- Timing setup ---
    // Target ~540 Hz for CPU cycles (roughly 9 cycles per frame at 60 FPS)
    // Target 60 Hz for timer ticks and display refresh
    // Store last_cycle_time and last_timer_time using SDL_GetPerformanceCounter()

    // --- Main loop ---
    // bool running = true;
    // while (running) {

        // --- Input handling ---
        // SDL_Event event;
        // while (SDL_PollEvent(&event)) {
        //     Handle SDL_QUIT → running = false
        //
        //     Handle SDL_KEYDOWN and SDL_KEYUP:
        //       Map SDL scancodes to CHIP-8 key indices (0x0–0xF)
        //       Set chip8.keypad[key] = 1 on KEYDOWN, 0 on KEYUP
        //
        //     Optional: ESC key → running = false
        //     Optional: pause/reset hotkeys
        // }

        // --- CPU cycles ---
        // Run multiple CPU cycles per frame to hit ~540 Hz:
        // for (int i = 0; i < CYCLES_PER_FRAME; i++) {
        //     chip8.emulate_cycle();
        // }

        // --- Timer tick ---
        // Call chip8.tick_timers() once per frame (60 Hz)
        // If sound_timer > 0, play audio (or just print a beep placeholder)

        // --- Rendering ---
        // if (chip8.draw_flag) {
        //     Update the SDL texture with chip8.display[] data:
        //       SDL_UpdateTexture(texture, nullptr, chip8.display.data(), 64 * sizeof(uint32_t))
        //     Clear the renderer
        //     Copy the texture to the renderer (SDL_RenderCopy — stretches 64x32 to window size)
        //     SDL_RenderPresent()
        //     chip8.draw_flag = false;
        // }

        // --- Frame delay ---
        // SDL_Delay() or use precise timing to cap at ~60 FPS
        // A simple approach: SDL_Delay(16) for ~60 FPS
    // }

    // --- Cleanup ---
    // SDL_DestroyTexture()
    // SDL_DestroyRenderer()
    // SDL_DestroyWindow()
    // SDL_Quit()

    return 0;
}
