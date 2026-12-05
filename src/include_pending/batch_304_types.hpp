// Layouts first observed in batch gt-0305 (index 304), 0x140470710..0x14047a300.
// Pending: owned here until merged into include/gt/types_world.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b304 {

// GCC __cxx11 std::string storage (32 bytes, SSO buffer at +0x10).
struct SsoString {
    char* data;             // +0x00
    std::uint64_t length;   // +0x08
    union {
        char local[16];     // +0x10
        std::uint64_t capacity;
    };
};
static_assert(offsetof(SsoString, data) == 0x00);
static_assert(offsetof(SsoString, length) == 0x08);
static_assert(offsetof(SsoString, local) == 0x10);
static_assert(sizeof(SsoString) == 0x20);

// Text label element (stride 0xe0 in the vectors walked by 0x140479bc0,
// copy-constructed by 0x140477380, drawn by 0x140477fa0 / 0x140478400).
struct TextLabel {
    std::int32_t kind_0;            // +0x00 (6 = text box in 0x140479bc0)
    std::uint8_t unknown_4[4];
    double x_8;                     // +0x08
    double y_10;                    // +0x10
    double w_18;                    // +0x18
    double h_20;                    // +0x20
    std::uint8_t block_28[0x40];    // +0x28 .. +0x68 copied verbatim
    std::uint8_t flag_68;           // +0x68
    std::uint8_t unknown_69[7];
    std::uint8_t block_70[0x10];    // +0x70
    std::uint32_t color_80;         // +0x80 RGBA as stored (byte +0x80 = alpha for shadows)
    std::uint8_t unknown_84[4];
    std::uint64_t value_88;         // +0x88
    std::uint64_t value_90;         // +0x90
    std::int32_t mode_98;           // +0x98
    std::uint8_t unknown_9c[4];
    SsoString text_a0;              // +0xa0
    SsoString text_c0;              // +0xc0
};
static_assert(offsetof(TextLabel, kind_0) == 0x00);
static_assert(offsetof(TextLabel, x_8) == 0x08);
static_assert(offsetof(TextLabel, y_10) == 0x10);
static_assert(offsetof(TextLabel, w_18) == 0x18);
static_assert(offsetof(TextLabel, h_20) == 0x20);
static_assert(offsetof(TextLabel, block_28) == 0x28);
static_assert(offsetof(TextLabel, flag_68) == 0x68);
static_assert(offsetof(TextLabel, block_70) == 0x70);
static_assert(offsetof(TextLabel, color_80) == 0x80);
static_assert(offsetof(TextLabel, value_88) == 0x88);
static_assert(offsetof(TextLabel, value_90) == 0x90);
static_assert(offsetof(TextLabel, mode_98) == 0x98);
static_assert(offsetof(TextLabel, text_a0) == 0xa0);
static_assert(offsetof(TextLabel, text_c0) == 0xc0);
static_assert(sizeof(TextLabel) == 0xe0);

// std::deque<T> with 512-byte nodes (libstdc++ _Deque_impl_data).
struct DequeImpl {
    void** map;            // +0x00
    std::uint64_t map_size;// +0x08
    void* start_cur;       // +0x10
    void* start_first;     // +0x18
    void* start_last;      // +0x20
    void** start_node;     // +0x28
    void* finish_cur;      // +0x30
    void* finish_first;    // +0x38
    void* finish_last;     // +0x40
    void** finish_node;    // +0x48
};
static_assert(offsetof(DequeImpl, map) == 0x00);
static_assert(offsetof(DequeImpl, map_size) == 0x08);
static_assert(offsetof(DequeImpl, start_cur) == 0x10);
static_assert(offsetof(DequeImpl, start_first) == 0x18);
static_assert(offsetof(DequeImpl, start_last) == 0x20);
static_assert(offsetof(DequeImpl, start_node) == 0x28);
static_assert(offsetof(DequeImpl, finish_cur) == 0x30);
static_assert(offsetof(DequeImpl, finish_first) == 0x38);
static_assert(offsetof(DequeImpl, finish_last) == 0x40);
static_assert(offsetof(DequeImpl, finish_node) == 0x48);
static_assert(sizeof(DequeImpl) == 0x50);

// Polymorphic vertex/glyph buffer (vtable 0x140c60850 in the derived form,
// 0x140bf0998+0x10 in the base form): vector at +0x10, deque at +0x28.
struct GlyphBuffer {
    void* vptr;                    // +0x00
    std::uint8_t unknown_8[8];
    std::uint8_t* vec_begin_10;    // +0x10 (float data: 9 floats per vertex)
    std::uint8_t* vec_end_18;      // +0x18
    std::uint8_t* vec_cap_20;      // +0x20
    DequeImpl deque_28;            // +0x28
};
static_assert(offsetof(GlyphBuffer, vec_begin_10) == 0x10);
static_assert(offsetof(GlyphBuffer, vec_end_18) == 0x18);
static_assert(offsetof(GlyphBuffer, vec_cap_20) == 0x20);
static_assert(offsetof(GlyphBuffer, deque_28) == 0x28);
static_assert(sizeof(GlyphBuffer) == 0x78);  // operator delete(p, 0x78)

// Axis-aligned rectangle in doubles (x, y, w, h).
struct RectD {
    double x, y, w, h;
};
static_assert(sizeof(RectD) == 0x20);

// Float measurement rect written by 0x1405c79c0 (x0, y0, x1, y1).
struct RectF {
    float x0, y0, x1, y1;
};
static_assert(sizeof(RectF) == 0x10);

}  // namespace gt::b304
