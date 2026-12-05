// Batch 462 (gt-0463) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b462 {

// Draw request built on the stack by 0x1407a6670 / 0x1407a6a30 / 0x1407a6de0
// and passed by pointer to the camera's sprite std::function (+0x20).
struct CameraSpriteDraw {
    std::uint64_t ctx;        // +0x00
    std::int32_t a;           // +0x08
    std::int32_t b;           // +0x0c
    float x;                  // +0x10 quantised screen x
    float y;                  // +0x14 quantised screen y
    float w;                  // +0x18 scale.x * camera[+0x08]
    float h;                  // +0x1c scale.y * camera[+0x0c]
    std::uint32_t value_20;   // +0x20
    std::uint32_t value_24;   // +0x24
    std::uint32_t value_28;   // +0x28 (raw bits, copied with movss)
    float value_2c;           // +0x2c
    float value_30;           // +0x30
    std::uint32_t value_34;   // +0x34
    std::uint32_t value_38;   // +0x38
    std::uint32_t pad_3c;     // +0x3c never written by the original
};
static_assert(offsetof(CameraSpriteDraw, a) == 0x08);
static_assert(offsetof(CameraSpriteDraw, x) == 0x10);
static_assert(offsetof(CameraSpriteDraw, h) == 0x1c);
static_assert(offsetof(CameraSpriteDraw, value_20) == 0x20);
static_assert(offsetof(CameraSpriteDraw, value_28) == 0x28);
static_assert(offsetof(CameraSpriteDraw, value_2c) == 0x2c);
static_assert(offsetof(CameraSpriteDraw, value_34) == 0x34);
static_assert(offsetof(CameraSpriteDraw, value_38) == 0x38);

// Result of _Rb_tree::_M_get_insert_hint_unique_pos (pair<node*, node*>).
struct InsertPos {
    char* first;   // +0x00
    char* second;  // +0x08
};
static_assert(sizeof(InsertPos) == 0x10);

}  // namespace gt::world::b462
