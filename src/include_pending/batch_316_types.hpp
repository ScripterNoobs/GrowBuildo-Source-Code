// Batch 316 (gt-0317) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::world::b316 {

using gt::enet::RawString;

// std::vector<std::uint32_t> (begin/end/cap), 5th argument of 0x1404c0070.
struct VecU32 {
    std::uint32_t* begin;  // +0x00
    std::uint32_t* end;    // +0x08
    std::uint32_t* cap;    // +0x10
};
static_assert(offsetof(VecU32, begin) == 0x00);
static_assert(offsetof(VecU32, end) == 0x08);
static_assert(offsetof(VecU32, cap) == 0x10);

// Object destroyed by 0x1404c1210 (four std::string members).
struct Strings4 {
    std::uint8_t unknown_0[0x18];
    RawString s18;  // +0x18
    std::uint8_t unknown_38[8];
    RawString s40;  // +0x40
    RawString s60;  // +0x60
    RawString s80;  // +0x80
};
static_assert(offsetof(Strings4, s18) == 0x18);
static_assert(offsetof(Strings4, s40) == 0x40);
static_assert(offsetof(Strings4, s60) == 0x60);
static_assert(offsetof(Strings4, s80) == 0x80);

// Element (stride 0x108) of the vector destroyed by 0x1404c12a0.
struct Rec108 {
    std::uint8_t unknown_0[0x28];
    RawString s28;  // +0x28
    std::uint8_t unknown_48[0x18];
    RawString s60;  // +0x60
    std::uint8_t unknown_80[8];
    RawString s88;  // +0x88
    RawString sa8;  // +0xa8
    RawString sc8;  // +0xc8
    std::uint8_t unknown_e8[0x20];
};
static_assert(offsetof(Rec108, s28) == 0x28);
static_assert(offsetof(Rec108, s60) == 0x60);
static_assert(offsetof(Rec108, s88) == 0x88);
static_assert(offsetof(Rec108, sa8) == 0xa8);
static_assert(offsetof(Rec108, sc8) == 0xc8);
static_assert(sizeof(Rec108) == 0x108);

struct VecRec108 {
    Rec108* begin;  // +0x00
    Rec108* end;    // +0x08
    Rec108* cap;    // +0x10
};
static_assert(offsetof(VecRec108, end) == 0x08);
static_assert(offsetof(VecRec108, cap) == 0x10);

}  // namespace gt::world::b316
