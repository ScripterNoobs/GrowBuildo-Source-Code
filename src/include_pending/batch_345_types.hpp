// Batch 345 (gt-0346) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::chat {

// Result written by 0x14056ce60 (32 bytes, zeroed with two 16-byte stores).
// Byte flags come from the SDL keyboard state array (SDL scancodes) and the
// object at App(+0x9b8); the doubles are clamped [0,1] ratios.
struct KeyboardState {
    std::uint8_t valid;        // +0x00  set to 1 when enabled
    std::uint8_t space;        // +0x01  SDL_SCANCODE_SPACE (44) / +0x9b8 button bytes
    std::uint8_t left;         // +0x02  SDL_SCANCODE_LEFT (80) or A (4)
    std::uint8_t right;        // +0x03  SDL_SCANCODE_RIGHT (79) or D (7)
    std::uint8_t up;           // +0x04  SDL_SCANCODE_UP (82) or W (26)
    std::uint8_t down;         // +0x05  SDL_SCANCODE_DOWN (81) or S (22)
    std::uint8_t enter;        // +0x06  SDL_SCANCODE_RETURN (40) or KP_ENTER (88)
    std::uint8_t escape;       // +0x07  SDL_SCANCODE_ESCAPE (41)
    double ratio_x;            // +0x08
    double ratio_y;            // +0x10
    std::uint8_t unknown_18[8];
};
static_assert(offsetof(KeyboardState, valid) == 0x0);
static_assert(offsetof(KeyboardState, space) == 0x1);
static_assert(offsetof(KeyboardState, escape) == 0x7);
static_assert(offsetof(KeyboardState, ratio_x) == 0x8);
static_assert(offsetof(KeyboardState, ratio_y) == 0x10);
static_assert(sizeof(KeyboardState) == 0x20);

}  // namespace gt::chat
