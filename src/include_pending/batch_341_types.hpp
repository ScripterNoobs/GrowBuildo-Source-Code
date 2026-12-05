// Batch 341 (gt-0342) pending types.
//
// Stack layouts observed in 0x140556b00 .. 0x140558638.  std::string reuses
// gt::enet::RawString (include/gt/types_enet.hpp).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::world::b341 {

using gt::enet::RawString;

// std::vector<std::uint64_t> (libstdc++): begin / end / end_of_storage.
struct U64Vector {
    std::uint64_t* begin;  // +0x00
    std::uint64_t* end;    // +0x08
    std::uint64_t* cap;    // +0x10
};
static_assert(offsetof(U64Vector, end) == 0x08);
static_assert(offsetof(U64Vector, cap) == 0x10);
static_assert(sizeof(U64Vector) == 0x18);

// 0x50-byte block copied from (**closure[2]) + 0x198 onto the stack.
struct ViewSnapshot50 {
    std::uint8_t active;       // +0x00
    std::uint8_t unknown_01[7];
    std::uint64_t view_id;     // +0x08 compared with world +0x10e30 (u32)
    double d10;                // +0x10
    double d18;                // +0x18
    double d20;                // +0x20 (scale)
    std::uint8_t unknown_28[0x28];
};
static_assert(offsetof(ViewSnapshot50, view_id) == 0x08);
static_assert(offsetof(ViewSnapshot50, d10) == 0x10);
static_assert(offsetof(ViewSnapshot50, d18) == 0x18);
static_assert(offsetof(ViewSnapshot50, d20) == 0x20);
static_assert(sizeof(ViewSnapshot50) == 0x50);

// Stack box passed to sub_1407a65a0: four floats followed by a zero qword.
struct FloatBox18 {
    float f[4];               // +0x00 (d10, d18, d20, d20) as float
    std::uint64_t zero_10;    // +0x10
};
static_assert(offsetof(FloatBox18, zero_10) == 0x10);

}  // namespace gt::world::b341
