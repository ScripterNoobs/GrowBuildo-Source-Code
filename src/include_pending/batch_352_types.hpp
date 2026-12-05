// Pending types for batch gt-0353 (index 352). Merge into include/gt/ by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>  // gt::enet::RawString (std::__cxx11::string raw view)

namespace gt::b352 {

using gt::enet::RawString;

// Element of the std::vector at Record +0xc0. Stride 0x88 proven by the copy
// loop in 0x140597550; destroyed by 0x140b72fec (disposes +0x60,+0x40,+0x20,+0x00).
struct Entry88 {
    RawString s_00;              // +0x00
    RawString s_20;              // +0x20
    RawString s_40;              // +0x40
    RawString s_60;              // +0x60
    std::uint8_t flag_80;        // +0x80
    std::uint8_t unknown_81[7];
};
static_assert(offsetof(Entry88, s_00) == 0x00);
static_assert(offsetof(Entry88, s_20) == 0x20);
static_assert(offsetof(Entry88, s_40) == 0x40);
static_assert(offsetof(Entry88, s_60) == 0x60);
static_assert(offsetof(Entry88, flag_80) == 0x80);
static_assert(sizeof(Entry88) == 0x88);

// Record copy-constructed by 0x140597550 (copy constructor).
struct Record {
    std::uint64_t head_00[2];    // +0x00 (16 bytes copied with movdqu)
    RawString s_10;              // +0x10
    RawString s_30;              // +0x30
    std::uint8_t flag_50;        // +0x50
    std::uint8_t unknown_51[7];
    RawString s_58;              // +0x58
    RawString s_78;              // +0x78
    RawString s_98;              // +0x98
    std::uint64_t value_b8;      // +0xb8
    Entry88* vec_begin_c0;       // +0xc0  std::vector<Entry88>
    Entry88* vec_end_c8;         // +0xc8
    Entry88* vec_cap_d0;         // +0xd0
};
static_assert(offsetof(Record, head_00) == 0x00);
static_assert(offsetof(Record, s_10) == 0x10);
static_assert(offsetof(Record, s_30) == 0x30);
static_assert(offsetof(Record, flag_50) == 0x50);
static_assert(offsetof(Record, s_58) == 0x58);
static_assert(offsetof(Record, s_78) == 0x78);
static_assert(offsetof(Record, s_98) == 0x98);
static_assert(offsetof(Record, value_b8) == 0xb8);
static_assert(offsetof(Record, vec_begin_c0) == 0xc0);
static_assert(offsetof(Record, vec_end_c8) == 0xc8);
static_assert(offsetof(Record, vec_cap_d0) == 0xd0);

// std::vector<std::string> (libstdc++): begin / end / end_of_storage.
struct StringVector {
    RawString* begin_00;         // +0x00
    RawString* end_08;           // +0x08
    RawString* cap_10;           // +0x10
};
static_assert(offsetof(StringVector, end_08) == 0x08);
static_assert(offsetof(StringVector, cap_10) == 0x10);

// boost::detail::function::function_buffer as written by the managers
// (out.members.type: type pointer at +0, const/volatile flags at +8/+9).
struct BoostFunctionBuffer {
    const void* ptr_00;          // +0x00 obj_ptr / type.type
    std::uint8_t const_08;       // +0x08
    std::uint8_t volatile_09;    // +0x09
    std::uint8_t unknown_0a[6];
};
static_assert(offsetof(BoostFunctionBuffer, const_08) == 0x08);
static_assert(offsetof(BoostFunctionBuffer, volatile_09) == 0x09);

}  // namespace gt::b352
