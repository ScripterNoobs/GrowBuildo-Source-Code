// Batch gt-0414 (index 413): layouts used by src_pending/gt/enet/gt-0414.cpp.
// All std::string layouts follow the GCC 16 __cxx11 libstdc++ ABI.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::enet::b413 {

// std::__cxx11::basic_string<char> (SSO, 0x20 bytes)
struct Str {
    char* p;             // +0x00 _M_p
    std::uint64_t n;     // +0x08 _M_string_length
    union {
        std::uint64_t cap;   // +0x10 _M_allocated_capacity
        char buf[16];        // +0x10 _M_local_buf
    };
};
static_assert(sizeof(Str) == 0x20);
static_assert(offsetof(Str, n) == 0x08);
static_assert(offsetof(Str, cap) == 0x10);

// Record moved by 0x140693650: four strings and a 0x18-byte trivially
// copied block (16 bytes at +0x40 + qword at +0x50). Game meaning unknown.
struct Rec413 {
    Str s_00;                    // +0x00
    Str s_20;                    // +0x20
    std::uint8_t raw_40[16];     // +0x40 (copied as one 16-byte block)
    std::uint64_t value_50;      // +0x50
    Str s_58;                    // +0x58
    Str s_78;                    // +0x78
};
static_assert(offsetof(Rec413, s_20) == 0x20);
static_assert(offsetof(Rec413, raw_40) == 0x40);
static_assert(offsetof(Rec413, value_50) == 0x50);
static_assert(offsetof(Rec413, s_58) == 0x58);
static_assert(offsetof(Rec413, s_78) == 0x78);

}  // namespace gt::enet::b413
