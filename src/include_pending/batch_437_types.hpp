// Types for batch gt-0438 (index 437).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b437 {

// 16-byte {length, data} element (string_view-like) used by the costume
// field lists and the costume anchor table (+0 length, +8 data).
struct LenPtr {
    std::uint64_t len;   // +0x00
    const char* ptr;     // +0x08
};
static_assert(offsetof(LenPtr, len) == 0x00);
static_assert(offsetof(LenPtr, ptr) == 0x08);
static_assert(sizeof(LenPtr) == 0x10);

// {data, count} span of LenPtr (second argument of 0x140729580).
struct LenPtrSpan {
    LenPtr* data;          // +0x00
    std::uint64_t count;   // +0x08
};
static_assert(offsetof(LenPtrSpan, count) == 0x08);

// 16-byte value copied by value in 0x140729540 (movdqu).
struct Opaque16 {
    std::uint64_t q[2];
};
static_assert(sizeof(Opaque16) == 0x10);

}  // namespace gt::b437
