// Batch gt-0346 (work/batches.json index 345): 0x14056ce60 .. 0x14056d345.
// Keyboard state snapshot: reads SDL_GetKeyboardState(nullptr) and the
// object at App(sub_140008d50)+0x9b8 (12 button records of stride 0x28 with a
// byte at +2, floats at +4/+8). Translated from out/cache/text.dis; Hex-Rays
// used as a hint (it renders the maxsd clamps as fmax).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_345_types.hpp"

extern "C" {
const std::uint8_t* SDL_GetKeyboardState(int* numkeys);  // import thunk 0x1409c3a28
void* sub_140008d50();                                   // App instance getter
}

namespace gt::chat {

namespace {
inline std::uint8_t* InputObject9b8() {
    return *reinterpret_cast<std::uint8_t**>(static_cast<std::uint8_t*>(sub_140008d50()) + 0x9b8);
}
// maxsd x, 0.0 : returns x when x > 0.0, otherwise 0.0.
inline double MaxsdZero(double x) { return x > 0.0 ? x : 0.0; }
}  // namespace

// 0x14056ce60. Hidden result pointer in rcx; width/height in xmm1/xmm2,
// enabled flag in r9b (stored raw), optional 12-byte mask on the stack.
KeyboardState* BuildKeyboardState(KeyboardState* out, float width, float height,
                                  std::uint8_t enabled, const std::uint8_t* mask) {
    std::uint64_t* q = reinterpret_cast<std::uint64_t*>(out);
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    if (enabled == 0) return out;
    out->valid = 1;

    const std::uint8_t* keys = SDL_GetKeyboardState(nullptr);
    std::uint8_t* pad = InputObject9b8();

    std::uint8_t v;
    if (keys[44] != 0) {
        v = enabled;
    } else if (mask != nullptr) {
        v = 0;
        for (int i = 0; i < 12; ++i) {
            std::uint8_t b = InputObject9b8()[2 + 0x28 * i];
            if (i == 11) {
                v = (b == 0) ? b : static_cast<std::uint8_t>(mask[11] ^ 1);
                break;
            }
            if (b != 0 && mask[i] == 0) {
                v = b;
                break;
            }
        }
    } else {
        v = 0;
        for (int i = 0; i < 12; ++i) {
            v = InputObject9b8()[2 + 0x28 * i];
            if (v != 0) break;
        }
    }
    out->space = v;

    out->left = keys[80] != 0 ? enabled : static_cast<std::uint8_t>(keys[4] != 0);
    out->right = keys[79] != 0 ? enabled : static_cast<std::uint8_t>(keys[7] != 0);
    out->up = keys[82] != 0 ? enabled : static_cast<std::uint8_t>(keys[26] != 0);
    out->down = keys[81] != 0 ? enabled : static_cast<std::uint8_t>(keys[22] != 0);
    out->enter = keys[40] != 0 ? enabled : static_cast<std::uint8_t>(keys[88] != 0);
    out->escape = keys[41] != 0;

    double rx = static_cast<double>(*reinterpret_cast<float*>(pad + 4)) / static_cast<double>(width);
    float fy = *reinterpret_cast<float*>(pad + 8);
    if (1.0 > rx)
        rx = MaxsdZero(rx);
    else
        rx = 1.0;
    out->ratio_x = rx;
    double ry = static_cast<double>(fy) / static_cast<double>(height);
    double r = 1.0;
    if (1.0 > ry) r = MaxsdZero(ry);
    out->ratio_y = r;
    return out;
}

}  // namespace gt::chat

GB_HOOK(0x14056ce60, gt::chat::BuildKeyboardState)
