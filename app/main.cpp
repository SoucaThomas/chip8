#include <SDL.h>

#include <cstdlib>
#include <iostream>

#include "chip8.hpp"

// CHIP-8 keypad → SDL scancode mapping
// Keypad:     Keyboard:
// 1 2 3 C     1 2 3 4
// 4 5 6 D     Q W E R
// 7 8 9 E     A S D F
// A 0 B F     Z X C V

static constexpr int SCALE = 15;
static constexpr int CYCLES_PER_FRAME = 10;

static int scancodeToKey(SDL_Scancode sc) {
  switch (sc) {
    case SDL_SCANCODE_1:
      return 0x1;
    case SDL_SCANCODE_2:
      return 0x2;
    case SDL_SCANCODE_3:
      return 0x3;
    case SDL_SCANCODE_4:
      return 0xC;
    case SDL_SCANCODE_Q:
      return 0x4;
    case SDL_SCANCODE_W:
      return 0x5;
    case SDL_SCANCODE_E:
      return 0x6;
    case SDL_SCANCODE_R:
      return 0xD;
    case SDL_SCANCODE_A:
      return 0x7;
    case SDL_SCANCODE_S:
      return 0x8;
    case SDL_SCANCODE_D:
      return 0x9;
    case SDL_SCANCODE_F:
      return 0xE;
    case SDL_SCANCODE_Z:
      return 0xA;
    case SDL_SCANCODE_X:
      return 0x0;
    case SDL_SCANCODE_C:
      return 0xB;
    case SDL_SCANCODE_V:
      return 0xF;
    default:
      return -1;
  }
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <rom>\n";
    return 1;
  }

  Chip8 chip8;
  chip8.loadROM(argv[1]);

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
    return 1;
  }

  SDL_Window* window =
      SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       64 * SCALE, 32 * SCALE, SDL_WINDOW_SHOWN);
  if (!window) {
    std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << "\n";
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                           SDL_TEXTUREACCESS_STREAMING, 64, 32);
  if (!texture) {
    std::cerr << "SDL_CreateTexture failed: " << SDL_GetError() << "\n";
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  uint32_t pixels[64 * 32];
  bool running = true;

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
        case SDL_QUIT:
          running = false;
          break;
        case SDL_KEYDOWN:
        case SDL_KEYUP: {
          if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
            running = false;
            break;
          }
          int key = scancodeToKey(event.key.keysym.scancode);
          if (key >= 0) {
            chip8.setKey(key, event.type == SDL_KEYDOWN ? 1 : 0);
          }
        } break;
      }
    }

    for (int i = 0; i < CYCLES_PER_FRAME; i++) {
      chip8.cycle();
    }

    chip8.tickTimers();

    if (chip8.drawFlag) {
      for (int i = 0; i < 64 * 32; i++) {
        pixels[i] = chip8.display[i] ? 0xFFFFFFFF : 0xFF000000;
      }
      SDL_UpdateTexture(texture, nullptr, pixels, 64 * sizeof(uint32_t));
      SDL_RenderClear(renderer);
      SDL_RenderCopy(renderer, texture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
      chip8.drawFlag = false;
    }

    SDL_Delay(16);  // ~60 FPS
  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
