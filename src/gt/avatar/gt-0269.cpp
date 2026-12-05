// Batch gt-0269 (index 268, 0x1403dd430 .. 0x1403dd4f8).
//
//   0x1403dd430  measures text with the font object at (sub_140008d50(self))+0x2c0:
//                publishes that pointer and the constant 3 in two globals
//                (0x140dec460 / 0x140dec458, reached through the .refptr slots
//                0x140d04f40 / 0x140d04df0), lets an optional override callback
//                (global 0x140dec450, user arg 0x140dec448) replace the pointer,
//                then calls 0x1405c79c0(font, &rect, text[0], text[1], scale) and
//                writes rect width/height to *out_w / *out_h. Returns out_h.
//   0x1403dd4f0  tail call 0x1405c20c0(arg2).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140008d50(void* self);
void sub_1405c79c0(void* font, float* rect_out, std::uint64_t s0, std::uint64_t s1, float scale);
std::uint64_t sub_1405c20c0(void* p);
}

namespace gt::avatar {

using OverrideFn = void* (*)(int, void*, int, void*);

float* sub_1403dd430(void* self, const std::uint64_t* text, const float* scale, float* out_w,
                     float* out_h) {
  const float s = *scale;
  void* font = static_cast<char*>(sub_140008d50(self)) + 0x2c0;
  *GB_G(void**, 0x140d04f40) = font;                  // -> 0x140dec460
  *GB_G(std::int32_t*, 0x140d04df0) = 3;              // -> 0x140dec458
  OverrideFn fn = *GB_G(OverrideFn*, 0x140d04f50);    // -> 0x140dec450
  if (fn != nullptr) {
    void* r = fn(0, font, 3, *GB_G(void**, 0x140d04ea0));  // user arg 0x140dec448
    if (r != nullptr) font = r;
  }
  float rect[4];
  sub_1405c79c0(font, rect, text[0], text[1], s);
  float h = rect[3] - rect[1];
  float w = rect[2] - rect[0];
  *out_w = w;
  *out_h = h;
  return out_h;
}

std::uint64_t sub_1403dd4f0(void* /*self*/, void* p) { return sub_1405c20c0(p); }

}  // namespace gt::avatar

GB_HOOK(0x1403dd430, gt::avatar::sub_1403dd430)
GB_HOOK(0x1403dd4f0, gt::avatar::sub_1403dd4f0)
