// batch_356_types.hpp - layouts observed by batch gt-0357 (index 356).
#pragma once
#include <cstddef>
#include <cstdint>
#include <gt/types_enet.hpp>

namespace gt::dialogs {

using gt::enet::RawString;

// 0x88-byte element of the std::vector assigned by 0x1405ac9a0: four
// std::string members followed by one byte (copied with movzx/mov).
// Stride 0x88 proven by the element loops.
struct Rec88 {
    RawString s0;            // +0x00
    RawString s20;           // +0x20
    RawString s40;           // +0x40
    RawString s60;           // +0x60
    std::uint8_t flag_80;    // +0x80
    std::uint8_t unknown_81[7];
};
static_assert(offsetof(Rec88, s0) == 0x00);
static_assert(offsetof(Rec88, s20) == 0x20);
static_assert(offsetof(Rec88, s40) == 0x40);
static_assert(offsetof(Rec88, s60) == 0x60);
static_assert(offsetof(Rec88, flag_80) == 0x80);
static_assert(sizeof(Rec88) == 0x88);

// std::vector<T> viewed as raw begin/end/capacity pointers.
template <class T>
struct RawVector {
    T* begin;   // +0x00
    T* end;     // +0x08
    T* cap;     // +0x10
};
static_assert(sizeof(RawVector<char>) == 0x18);

}  // namespace gt::dialogs
