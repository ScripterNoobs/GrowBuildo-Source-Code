// Batch 344 (gt-0345) pending types and helpers.
//
// The LUA_BOSS self-test diagnostics in 0x140563ec0..0x14056ce57 keep their
// state in a block whose address is stored in the global pointer at
// 0x140d04a90 (role string data at +0x10, stage string data at +0x50, the
// held SDL key at +0x40c, timestamps at +0x2f0..+0x318, ...).  The block is
// reached through that pointer only; offsets are used with GB_FIELD.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>

namespace gt::b344 {

// std::__cxx11::string layout.
struct RawString {
    char* ptr;          // +0x00
    std::uint64_t len;  // +0x08
    union {
        std::uint64_t cap;
        char buf[16];
    };                  // +0x10
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// Diagnostic state block (pointer stored at 0x140d04a90).
inline std::uint8_t* DiagState() { return GB_G(std::uint8_t*, 0x140d04a90); }

}  // namespace gt::b344
