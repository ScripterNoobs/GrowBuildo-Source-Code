// Batch gt-0330 (work/batches.json index 329): layouts used by
// src_pending/gt/testharness/gt-0330.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b329 {

// 12-byte value returned through a hidden result pointer by the
// std::function invoker at 0x1405116b0.
struct Result0c {
    std::uint8_t byte_0;
    std::uint8_t byte_1;
    std::uint8_t byte_2;
    std::uint8_t unknown_3[1];
    std::int32_t dword_4;
    std::uint8_t byte_8;
    std::uint8_t unknown_9[3];
};
static_assert(offsetof(Result0c, byte_0) == 0x0);
static_assert(offsetof(Result0c, byte_1) == 0x1);
static_assert(offsetof(Result0c, byte_2) == 0x2);
static_assert(offsetof(Result0c, dword_4) == 0x4);
static_assert(offsetof(Result0c, byte_8) == 0x8);

// GCC __cxx11 std::string layout (pointer, length, 16-byte SSO buffer).
struct RawString329 {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(offsetof(RawString329, ptr) == 0x0);
static_assert(offsetof(RawString329, len) == 0x8);
static_assert(offsetof(RawString329, buf) == 0x10);
static_assert(sizeof(RawString329) == 0x20);

// std::vector<T> with sizeof(T) == 0x220 (begin, end, end_of_storage).
struct RawVec220 {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(offsetof(RawVec220, begin) == 0x0);
static_assert(offsetof(RawVec220, end) == 0x8);
static_assert(offsetof(RawVec220, cap) == 0x10);

}  // namespace gt::testharness::b329
