// batch_305_types.hpp - layouts used by batch gt-0306 (work/batches.json index
// 305): gt::VerifyCustomStoreNative() helpers (custom store chrome drawing,
// framebuffer probes, std::function managers of its lambdas).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString (owner)

namespace gt::store::b305 {

using gt::inventory::CxxString;

// Parameter block of the chrome painter 0x14047b340 (built on the stack by
// 0x14047c870 and 0x14047d6f0; 0xe0 bytes, two std::string members at the
// end).  Field names follow the painter's use: +0x08..+0x27 are four doubles
// (x, y, w, h; w/h <= 0 skips drawing), +0x70 is the corner radius, +0x80 /
// +0x84 are packed colours whose low byte is alpha (+0x80 low byte 0 skips
// drawing).
struct ChromeParams {
    std::uint64_t value_00;   // +0x00
    double rect[4];           // +0x08 x, y, w, h
    std::uint8_t value_28[0x40];  // +0x28 (zeroed by both builders)
    std::uint64_t value_68;   // +0x68
    double radius;            // +0x70
    std::uint64_t value_78;   // +0x78
    std::uint32_t color_top;     // +0x80
    std::uint32_t color_bottom;  // +0x84
    std::uint64_t value_88;   // +0x88
    std::uint64_t value_90;   // +0x90
    std::uint64_t value_98;   // +0x98
    CxxString str_a0;         // +0xa0
    CxxString str_c0;         // +0xc0
};
static_assert(offsetof(ChromeParams, rect) == 0x08);
static_assert(offsetof(ChromeParams, value_28) == 0x28);
static_assert(offsetof(ChromeParams, value_68) == 0x68);
static_assert(offsetof(ChromeParams, radius) == 0x70);
static_assert(offsetof(ChromeParams, value_78) == 0x78);
static_assert(offsetof(ChromeParams, color_top) == 0x80);
static_assert(offsetof(ChromeParams, color_bottom) == 0x84);
static_assert(offsetof(ChromeParams, value_88) == 0x88);
static_assert(offsetof(ChromeParams, value_98) == 0x98);
static_assert(offsetof(ChromeParams, str_a0) == 0xa0);
static_assert(offsetof(ChromeParams, str_c0) == 0xc0);
static_assert(sizeof(ChromeParams) == 0xe0);

// std::vector<unsigned char> (begin, end, end_of_storage).
struct ByteVector {
    std::uint8_t* begin;   // +0x00
    std::uint8_t* end;     // +0x08
    std::uint8_t* cap;     // +0x10
};
static_assert(offsetof(ByteVector, end) == 0x08);
static_assert(offsetof(ByteVector, cap) == 0x10);
static_assert(sizeof(ByteVector) == 0x18);

// Two doubles returned through a hidden result pointer by 0x140483af0.
struct Vec2d {
    double a;  // +0x00
    double b;  // +0x08
};
static_assert(sizeof(Vec2d) == 0x10);

// 9-byte result of the std::function invoker 0x1404837e0 (stride unknown).
struct Result9 {
    std::uint8_t b0;       // +0x00
    std::uint8_t b1;       // +0x01
    std::uint8_t b2;       // +0x02
    std::uint8_t unknown_3[1];
    std::uint32_t d4;      // +0x04
    std::uint8_t b8;       // +0x08
};
static_assert(offsetof(Result9, b1) == 0x01);
static_assert(offsetof(Result9, b2) == 0x02);
static_assert(offsetof(Result9, d4) == 0x04);
static_assert(offsetof(Result9, b8) == 0x08);

// Element of the vector returned by 0x1408f3a30 (stride 0xe0: two strings at
// +0xa0 / +0xc0 destroyed per element).
struct Entry0e0 {
    std::int32_t kind;            // +0x00
    std::uint8_t unknown_4[0x7c];
    std::uint8_t value_80;        // +0x80
    std::uint8_t unknown_81[0x17];
    std::int32_t value_98;        // +0x98
    std::uint8_t unknown_9c[4];
    CxxString str_a0;             // +0xa0
    CxxString str_c0;             // +0xc0
};
static_assert(offsetof(Entry0e0, value_80) == 0x80);
static_assert(offsetof(Entry0e0, value_98) == 0x98);
static_assert(offsetof(Entry0e0, str_a0) == 0xa0);
static_assert(offsetof(Entry0e0, str_c0) == 0xc0);
static_assert(sizeof(Entry0e0) == 0xe0);

struct Entry0e0Vector {
    Entry0e0* begin;
    Entry0e0* end;
    Entry0e0* cap;
};
static_assert(sizeof(Entry0e0Vector) == 0x18);

}  // namespace gt::store::b305
