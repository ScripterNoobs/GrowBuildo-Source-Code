// gt/types_inventory.hpp - layouts observed by the inventory / verification
// harness conversions.  Owner: src/gt/inventory/gt-0017.cpp.  Never redefine
// these elsewhere - include this header.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::inventory {

// layout: std::__cxx11::basic_string<char> (GCC 16 ABI), manipulated through
// the ORIGINAL out-of-line members (reserve 0x140ad2260, _M_append
// 0x140ad2390, _M_create 0x140ad2550, _M_dispose 0x140acf650) exactly as the
// original inline code does.
struct CxxString {
    char* ptr;               // +0x00
    std::uint64_t length;    // +0x08
    union {
        char buf[16];        // +0x10 (local buffer)
        std::uint64_t capacity;
    };
};
static_assert(offsetof(CxxString, length) == 0x08);
static_assert(offsetof(CxxString, buf) == 0x10);
static_assert(sizeof(CxxString) == 0x20);

// Two packed floats (8 bytes); returned through a hidden result pointer by
// 0x1405faaa0 / 0x1405fa930 / 0x1402ade20 / 0x14028aa20 / 0x1405c0e40.
struct Vec2f {
    float x;  // +0
    float y;  // +4
};
static_assert(offsetof(Vec2f, y) == 4);
static_assert(sizeof(Vec2f) == 8);

// Closure passed to 0x1400557c0 by 0x140055920 ({App*, &now}).
struct PauseVerifyCtx {
    void* app;                // +0x00
    std::uint32_t* now;       // +0x08
};
static_assert(offsetof(PauseVerifyCtx, now) == 0x08);
static_assert(sizeof(PauseVerifyCtx) == 0x10);

}  // namespace gt::inventory
