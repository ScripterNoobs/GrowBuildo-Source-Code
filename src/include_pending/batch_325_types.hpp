// Types for batch gt-0326 (index 325): LuaImagePixelFixture native-texture test case.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b325 {

// Raw GCC __cxx11 std::string object (pointer, length, capacity/local buffer).
struct RawStr {
    char* p;                 // +0x00
    std::uint64_t len;       // +0x08
    union {
        std::uint64_t cap;   // +0x10
        char buf[16];
    };
};
static_assert(offsetof(RawStr, len) == 0x8);
static_assert(offsetof(RawStr, cap) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// std::shared_ptr<T> object (pointer + control block).
struct RawSp {
    void* ptr;   // +0x00
    void* ctrl;  // +0x08
};

// 0xa8-byte parameter block built on the stack (0x130 in the frame) and
// destroyed by sub_14029b150; filled in field by field by the test case.
struct alignas(16) DialogArgs {
    void* sp_ptr;                 // +0x00  copy of fixture+0x00 shared_ptr
    void* sp_ctrl;                // +0x08
    std::uint64_t q_10;           // +0x10  = 0
    std::uint64_t q_18;           // +0x18  = -1, then model+0x130
    std::uint64_t q_20[16];       // +0x20 .. +0x9f: zero, except +0xa0 = -1
    std::uint64_t q_a0;           // +0xa0  = -1
};
static_assert(offsetof(DialogArgs, q_10) == 0x10);
static_assert(offsetof(DialogArgs, q_18) == 0x18);
static_assert(offsetof(DialogArgs, q_a0) == 0xa0);

// Object produced by sub_1404f37d0 from a DialogArgs (also destroyed by sub_14029b150).
struct alignas(16) DialogArgsCopy {
    std::uint8_t unknown_0[0xa8];
};

// Result of sub_1404ea290 (destroyed by sub_140290fc0, inlined in the normal path).
struct EaResult {
    RawStr name;            // +0x00
    RawStr* v_begin;        // +0x20  std::vector<std::string>
    RawStr* v_end;          // +0x28
    RawStr* v_cap;          // +0x30
    std::uint8_t* w_begin;  // +0x38  vector (element type unknown)
    std::uint8_t* w_end;    // +0x40
    std::uint8_t* w_cap;    // +0x48
};
static_assert(offsetof(EaResult, v_begin) == 0x20);
static_assert(offsetof(EaResult, w_begin) == 0x38);
static_assert(offsetof(EaResult, w_cap) == 0x48);

}  // namespace gt::testharness::b325
