#include <SDL.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <string>

#include "chip8.hpp"
#include "glyphs.hpp"

// CHIP-8 keypad → SDL scancode mapping
// Keypad:     Keyboard:
// 1 2 3 C     1 2 3 4
// 4 5 6 D     Q W E R
// 7 8 9 E     A S D F
// A 0 B F     Z X C V

static constexpr int COLS = 64;
static constexpr int ROWS = 32;
static constexpr int CELL = 12;
static constexpr int MARGIN = 24;
static constexpr int SCREEN_W = COLS * CELL;
static constexpr int SCREEN_H = ROWS * CELL;
static constexpr int KEY = 56;
static constexpr int KEY_GAP = 8;
static constexpr int PANEL_X = MARGIN + SCREEN_W + MARGIN;
static constexpr int PANEL_W = 4 * KEY + 3 * KEY_GAP;
static constexpr int BAR_Y = MARGIN + SCREEN_H + 18;
static constexpr int WIN_W = PANEL_X + PANEL_W + MARGIN;
static constexpr int WIN_H = BAR_Y + 10 + MARGIN;

static constexpr int DEFAULT_CYCLES_PER_FRAME = 10;
static constexpr float PHOSPHOR_DECAY = 0.62f;
static constexpr float UNLIT_DOT = 0.045f;

struct Rgb {
  u8 r, g, b;
};

static constexpr Rgb BACKGROUND{0x10, 0x12, 0x14};
static constexpr Rgb GLASS{0x07, 0x09, 0x0A};
static constexpr Rgb PHOSPHOR{0xDC, 0xE7, 0xEC};
static constexpr Rgb KEYCAP{0x20, 0x25, 0x28};
static constexpr Rgb LEGEND{0x9A, 0xA4, 0xA9};
static constexpr Rgb DIM{0x5A, 0x63, 0x68};
static constexpr Rgb LED_ON{0xFF, 0x3B, 0x30};
static constexpr Rgb LED_OFF{0x3A, 0x14, 0x12};

// The COSMAC VIP keypad, row by row, and the keyboard key mapped to each
static constexpr std::array<int, 16> PAD = {0x1, 0x2, 0x3, 0xC, 0x4, 0x5,
                                            0x6, 0xD, 0x7, 0x8, 0x9, 0xE,
                                            0xA, 0x0, 0xB, 0xF};
static constexpr const char* PAD_KEYS = "1234QWERASDFZXCV";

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

static Rgb mix(Rgb a, Rgb b, float t) {
  auto lerp = [t](u8 x, u8 y) {
    return static_cast<u8>(x + (static_cast<int>(y) - x) * t);
  };
  return {lerp(a.r, b.r), lerp(a.g, b.g), lerp(a.b, b.b)};
}

static void setColor(SDL_Renderer* r, Rgb c) {
  SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
}

static void fill(SDL_Renderer* r, int x, int y, int w, int h, Rgb c) {
  setColor(r, c);
  SDL_Rect rect{x, y, w, h};
  SDL_RenderFillRect(r, &rect);
}

static const u8* glyph(const Chip8& chip8, char ch) {
  ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  if (ch >= '0' && ch <= '9') return &chip8.memory[0x050 + (ch - '0') * 5];
  if (ch >= 'A' && ch <= 'F') return &chip8.memory[0x050 + (ch - 'A' + 10) * 5];
  for (const Glyph& g : GLYPHS) {
    if (g.ch == ch) return g.rows.data();
  }
  return nullptr;
}

static int textWidth(const std::string& s, int scale) {
  return s.empty() ? 0 : static_cast<int>(s.size()) * 5 * scale - scale;
}

static void drawText(SDL_Renderer* r, const Chip8& chip8, int x, int y,
                     int scale, const std::string& s, Rgb color) {
  setColor(r, color);
  for (char ch : s) {
    if (const u8* rows = glyph(chip8, ch)) {
      for (int row = 0; row < 5; row++) {
        for (int bit = 0; bit < 4; bit++) {
          if (rows[row] & (0x80 >> bit)) {
            SDL_Rect px{x + bit * scale, y + row * scale, scale, scale};
            SDL_RenderFillRect(r, &px);
          }
        }
      }
    }
    x += 5 * scale;
  }
}

static std::string hex(unsigned value, int digits) {
  char buf[8];
  std::snprintf(buf, sizeof buf, "%0*X", digits, value);
  return buf;
}

static void drawScreen(SDL_Renderer* r,
                       const std::array<float, COLS * ROWS>& glow) {
  fill(r, MARGIN - 6, MARGIN - 6, SCREEN_W + 12, SCREEN_H + 12, GLASS);
  for (int y = 0; y < ROWS; y++) {
    for (int x = 0; x < COLS; x++) {
      float level = std::max(glow[y * COLS + x], UNLIT_DOT);
      fill(r, MARGIN + x * CELL, MARGIN + y * CELL, CELL - 1, CELL - 1,
           mix(GLASS, PHOSPHOR, level));
    }
  }
}

static void drawKeypad(SDL_Renderer* r, const Chip8& chip8) {
  for (int k = 0; k < 16; k++) {
    int x = PANEL_X + (k % 4) * (KEY + KEY_GAP);
    int y = MARGIN + (k / 4) * (KEY + KEY_GAP);
    bool down = chip8._key(PAD[k]) != 0;

    fill(r, x, y, KEY, KEY, down ? PHOSPHOR : KEYCAP);

    std::string digit = hex(PAD[k], 1);
    drawText(r, chip8, x + (KEY - textWidth(digit, 5)) / 2, y + 12, 5, digit,
             down ? GLASS : LEGEND);
    drawText(r, chip8, x + KEY - 14, y + KEY - 15, 2,
             std::string(1, PAD_KEYS[k]), down ? KEYCAP : DIM);
  }
}

static void drawRegisters(SDL_Renderer* r, const Chip8& chip8) {
  const int top = MARGIN + 4 * KEY + 3 * KEY_GAP + 22;
  const int line = 15;
  auto row = [&](int col, int index, const std::string& label,
                 const std::string& value) {
    int x = PANEL_X + col * 86;
    int y = top + index * line;
    drawText(r, chip8, x, y, 2, label, DIM);
    drawText(r, chip8, x + 30, y, 2, value, LEGEND);
  };

  for (int i = 0; i < 16; i++) {
    row(i / 8, i % 8, "V" + hex(i, 1), hex(chip8._v(i), 2));
  }
  row(2, 0, "I", hex(chip8._i(), 3));
  row(2, 1, "PC", hex(chip8._pc(), 3));
  row(2, 2, "SP", hex(chip8._sp(), 1));
  row(2, 3, "DT", hex(chip8._delayTimer(), 2));
  row(2, 4, "ST", hex(chip8._soundTimer(), 2));
}

static void drawStatusBar(SDL_Renderer* r, const Chip8& chip8,
                          const std::string& title) {
  fill(r, MARGIN, BAR_Y, 10, 10, chip8._soundTimer() > 0 ? LED_ON : LED_OFF);
  drawText(r, chip8, MARGIN + 18, BAR_Y, 2, "Q", DIM);
  drawText(r, chip8, MARGIN + 44, BAR_Y, 2, title, LEGEND);

  const std::string hints = "F12 SHOT   ESC QUIT";
  drawText(r, chip8, MARGIN + SCREEN_W - textWidth(hints, 2), BAR_Y, 2, hints,
           DIM);
}

static bool saveScreenshot(SDL_Renderer* r, const std::string& path) {
  int w = 0, h = 0;
  SDL_GetRendererOutputSize(r, &w, &h);
  SDL_Surface* surface =
      SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
  if (!surface) return false;
  bool ok = SDL_RenderReadPixels(r, nullptr, SDL_PIXELFORMAT_ARGB8888,
                                 surface->pixels, surface->pitch) == 0 &&
            SDL_SaveBMP(surface, path.c_str()) == 0;
  SDL_FreeSurface(surface);
  return ok;
}

static std::string romTitle(const char* path) {
  std::string name = path;
  if (auto slash = name.find_last_of("/\\"); slash != std::string::npos) {
    name = name.substr(slash + 1);
  }
  if (auto dot = name.find_last_of('.'); dot != std::string::npos) {
    name = name.substr(0, dot);
  }
  for (char& ch : name) {
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  }
  return name;
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0]
              << " <rom> [--cycles N] [--shot FRAME FILE.bmp]\n";
    return 1;
  }

  int cyclesPerFrame = DEFAULT_CYCLES_PER_FRAME;
  long shotFrame = -1;
  std::string shotPath;
  for (int i = 2; i < argc; i++) {
    if (std::strcmp(argv[i], "--cycles") == 0 && i + 1 < argc) {
      cyclesPerFrame = std::max(1, std::atoi(argv[++i]));
    } else if (std::strcmp(argv[i], "--shot") == 0 && i + 2 < argc) {
      shotFrame = std::atol(argv[++i]);
      shotPath = argv[++i];
    }
  }

  Chip8 chip8;
  try {
    chip8.loadROM(argv[1]);
  } catch (const std::exception& e) {
    std::cerr << e.what() << " (" << argv[1] << ")\n";
    return 1;
  }

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
    return 1;
  }

  const std::string title = romTitle(argv[1]);
  SDL_Window* window = SDL_CreateWindow(
      ("CHIP-8 - " + title).c_str(), SDL_WINDOWPOS_CENTERED,
      SDL_WINDOWPOS_CENTERED, WIN_W, WIN_H,
      SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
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

  int outW = 0, outH = 0;
  SDL_GetRendererOutputSize(renderer, &outW, &outH);
  SDL_RenderSetScale(renderer, static_cast<float>(outW) / WIN_W,
                     static_cast<float>(outH) / WIN_H);

  std::array<float, COLS * ROWS> glow{};
  int shotCount = 0;
  long frame = 0;
  bool running = true;

  while (running) {
    bool takeShot = false;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
        case SDL_QUIT:
          running = false;
          break;
        case SDL_KEYDOWN:
        case SDL_KEYUP: {
          SDL_Scancode sc = event.key.keysym.scancode;
          if (sc == SDL_SCANCODE_ESCAPE) {
            running = false;
            break;
          }
          if (sc == SDL_SCANCODE_F12 && event.type == SDL_KEYDOWN) {
            takeShot = true;
            break;
          }
          int key = scancodeToKey(sc);
          if (key >= 0) {
            chip8.setKey(key, event.type == SDL_KEYDOWN ? 1 : 0);
          }
        } break;
      }
    }

    for (int i = 0; i < cyclesPerFrame; i++) {
      chip8.cycle();
    }
    chip8.tickTimers();
    chip8.drawFlag = false;

    for (int i = 0; i < COLS * ROWS; i++) {
      glow[i] = chip8.display[i] ? 1.0f : glow[i] * PHOSPHOR_DECAY;
    }

    setColor(renderer, BACKGROUND);
    SDL_RenderClear(renderer);
    drawScreen(renderer, glow);
    drawKeypad(renderer, chip8);
    drawRegisters(renderer, chip8);
    drawStatusBar(renderer, chip8, title);

    if (takeShot) {
      std::string path = "chip8-" + std::to_string(++shotCount) + ".bmp";
      if (saveScreenshot(renderer, path)) std::cout << "saved " << path << "\n";
    }
    if (frame == shotFrame) {
      if (!saveScreenshot(renderer, shotPath)) {
        std::cerr << "screenshot failed: " << SDL_GetError() << "\n";
      }
      running = false;
    }

    SDL_RenderPresent(renderer);
    frame++;
    SDL_Delay(16);  // ~60 FPS
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
