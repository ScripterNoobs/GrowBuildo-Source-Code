// Batch 323 (gt-0324): local layouts used by the VerifyClientLuaHUDNative
// harness helpers and the HUD/dialog lookups in
//   src_pending/gt/testharness/VerifyClientLuaHUDNative_gt-0324.cpp
// These are libstdc++ (GCC __cxx11 ABI) shapes as observed on the stack of
// the original functions; no owning include/gt header defines them yet.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b323 {

// std::__cxx11::basic_string<char> (32 bytes, 15-char SSO buffer).
struct RawStr {
    char* p;            // +0x00
    std::uint64_t len;  // +0x08
    union {
        std::uint64_t cap;  // +0x10 heap capacity
        char buf[16];       // +0x10 local buffer
    };
};
static_assert(sizeof(RawStr) == 0x20);
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, cap) == 0x10);

// Record filled by sub_140679d40 (pops one queued HUD input/SDK record for a
// key): two words followed by a std::string (stack slot rsp+0x50 in callers).
struct HudQueueRecord {
    std::uint64_t value_0;  // +0x00 compared with an owner/entity id
    std::uint64_t value_8;  // +0x08 compared with 0x11
    RawStr text;            // +0x10
};
static_assert(sizeof(HudQueueRecord) == 0x30);
static_assert(offsetof(HudQueueRecord, value_8) == 0x08);
static_assert(offsetof(HudQueueRecord, text) == 0x10);

// Element of the 2-entry initializer used by 0x1404e87b0 / 0x1404e9590
// (0x40-byte stride, destroyed in reverse order).
struct HudGestureSpec {
    RawStr name;               // +0x00 "walk" / "burst"
    std::int32_t* ids_begin;   // +0x20 std::vector<int>
    std::int32_t* ids_end;     // +0x28
    std::int32_t* ids_cap;     // +0x30
    std::uint32_t value_38;    // +0x38 100 / 50
    std::uint32_t value_3c;    // +0x3c 1 / 0
};
static_assert(sizeof(HudGestureSpec) == 0x40);
static_assert(offsetof(HudGestureSpec, ids_begin) == 0x20);
static_assert(offsetof(HudGestureSpec, value_38) == 0x38);

struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 8);

// Locally stored functor of the boost::function managers 0x1404e8ff0..
// 0x1404e9370: a pointer plus a std::_Sp_counted_base* (use count at +8).
struct SharedFunctor {
    void* ptr;    // +0x00
    char* ctrl;   // +0x08 control block, use count dword at +0x08
};
static_assert(sizeof(SharedFunctor) == 0x10);

// boost::detail::function::function_buffer as written by the managers.
struct FunctionBuffer {
    const void* type;            // +0x00 obj_ptr / type_info*
    std::uint16_t cv_qualified;  // +0x08 const/volatile flags (written as one word)
};
static_assert(offsetof(FunctionBuffer, cv_qualified) == 0x08);

// std::vector<T> with 8-byte elements.
struct RawVec8 {
    std::uint64_t* begin;  // +0x00
    std::uint64_t* end;    // +0x08
    std::uint64_t* cap;    // +0x10
};
static_assert(sizeof(RawVec8) == 0x18);

}  // namespace gt::b323
