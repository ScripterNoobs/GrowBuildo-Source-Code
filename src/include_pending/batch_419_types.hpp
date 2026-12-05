// Types for batch gt-0420 (index 419). Pending; owner: this batch.
//
// Dialog model (test/verification harness, "dialog model is not reentrant").
// The model is reached through a holder (`u8** holder`, *holder = model) and
// accessed by observed offsets (GB_FIELD):
//   model +0x068  std::map<u64, DialogDefaultsValue> header (+0x70 root,
//                 +0x78 leftmost, +0x80 rightmost, +0x88 node count)
//   model +0x098  std::map<u64, dialog> header (+0xa0 root); node +0x20 key,
//                 +0x38/+0x40 std::string name (ptr/len)
//   model +0x128  u64 next dialog-defaults handle
//   model +0x140  u8 busy (reentrancy guard)
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b419 {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

// libstdc++ __cxx11::basic_string<char> representation.
struct RawStr {
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// Dialog defaults record (0x90 bytes, proven by the node layout 0x50..0xe0
// and the 0x90-byte zero fill of the built-in defaults).
struct DialogDefaults {
    u16 w00;               // +0x00
    u8 unknown_02[6];
    RawStr s08;            // +0x08 built-in default "bounce"
    RawStr s28;            // +0x28 built-in default "ease_in"
    u64 v48;               // +0x48 two u32: built-in 1000 (+0x48), 500 (+0x4c)
    u8 flags50[8];         // +0x50 eight bool fields
    u8 v58;                // +0x58
    u8 unknown_59[3];
    u8 block5c[0x20];      // +0x5c copied as two 16-byte blocks
    i32 v7c;               // +0x7c
    u8 v80;                // +0x80
    u8 unknown_81[7];
    double border_width;   // +0x88 must be finite and 0..12
};
static_assert(offsetof(DialogDefaults, s08) == 0x08);
static_assert(offsetof(DialogDefaults, s28) == 0x28);
static_assert(offsetof(DialogDefaults, v48) == 0x48);
static_assert(offsetof(DialogDefaults, flags50) == 0x50);
static_assert(offsetof(DialogDefaults, v58) == 0x58);
static_assert(offsetof(DialogDefaults, block5c) == 0x5c);
static_assert(offsetof(DialogDefaults, v7c) == 0x7c);
static_assert(offsetof(DialogDefaults, v80) == 0x80);
static_assert(offsetof(DialogDefaults, border_width) == 0x88);
static_assert(sizeof(DialogDefaults) == 0x90);

// Mapped value of the defaults map (node +0x28 .. +0xe0).
struct DialogDefaultsValue {
    RawStr scope;          // +0x00 (node +0x28)
    i64 scope_id;          // +0x20 (node +0x48)
    DialogDefaults d;      // +0x28 (node +0x50)
};
static_assert(offsetof(DialogDefaultsValue, scope_id) == 0x20);
static_assert(offsetof(DialogDefaultsValue, d) == 0x28);
static_assert(sizeof(DialogDefaultsValue) == 0xb8);

// _Rb_tree node of the defaults map (operator new(0xe0)).
struct DialogDefaultsNode {
    u32 color;             // +0x00
    u8 unknown_04[4];
    DialogDefaultsNode* parent;  // +0x08
    DialogDefaultsNode* left;    // +0x10
    DialogDefaultsNode* right;   // +0x18
    u64 key;               // +0x20
    DialogDefaultsValue v; // +0x28
};
static_assert(offsetof(DialogDefaultsNode, left) == 0x10);
static_assert(offsetof(DialogDefaultsNode, right) == 0x18);
static_assert(offsetof(DialogDefaultsNode, key) == 0x20);
static_assert(offsetof(DialogDefaultsNode, v) == 0x28);
static_assert(sizeof(DialogDefaultsNode) == 0xe0);

// Countdown primitive (fields read by the countdown formatter 0x1406b5e50).
struct CountdownPrimitive {
    RawStr kind;           // +0x000 "countdown"
    RawStr format;         // +0x020 optional format, "{seconds}" placeholder
    u8 unknown_040[0x110];
    i32 enabled;           // +0x150
    u8 unknown_154[0xc];
    RawStr done_text;      // +0x160 returned when the remaining time is 0
    RawStr disabled_text;  // +0x180 returned when +0x150 == 0
};
static_assert(offsetof(CountdownPrimitive, format) == 0x20);
static_assert(offsetof(CountdownPrimitive, enabled) == 0x150);
static_assert(offsetof(CountdownPrimitive, done_text) == 0x160);
static_assert(offsetof(CountdownPrimitive, disabled_text) == 0x180);

// Object destroyed by 0x1406b5de0: two strings and a std::function.
struct StrStrFunc {
    u8 unknown_00[0x10];
    RawStr s10;            // +0x10
    RawStr s30;            // +0x30
    u8 fn_storage[0x10];   // +0x50 std::function _Any_data
    void (*fn_manager)(void* dst, void* src, int op);  // +0x60
    void* fn_invoker;      // +0x68
};
static_assert(offsetof(StrStrFunc, s10) == 0x10);
static_assert(offsetof(StrStrFunc, s30) == 0x30);
static_assert(offsetof(StrStrFunc, fn_storage) == 0x50);
static_assert(offsetof(StrStrFunc, fn_manager) == 0x60);

}  // namespace gt::testharness::b419
