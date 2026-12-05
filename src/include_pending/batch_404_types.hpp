// Types for batch gt-0405 (index 404). Pending; owner: this batch.
//
// Native sprite model (test/verification harness presentation layer). The
// model object is reached through a holder (`model** holder`); it is accessed
// by observed offsets (GB_FIELD), no shared struct is introduced:
//   model +0x000  backend pointer (passed to the sprite release helpers
//                 0x1406474b0 / 0x140645fe0)
//   model +0x010  std::function predicate (+0x20 _M_manager, +0x28 _M_invoker)
//   model +0x048  std::map<u64, SpriteEntry> header (+0x50 root,
//                 +0x58 leftmost, +0x60 rightmost, +0x68 node count)
//   model +0x070  u64 runtime scope, +0x078 u64, +0x080 u64 clock
//   model +0x088  u8 busy (reentrancy guard), +0x089 u8 reentered fault flag
//   sprite node (0x1f0 bytes): +0x10 left, +0x18 right, +0x20 u64 key,
//                 +0x30 u64 scope, +0x50 std::string name, +0x70 i32 kind,
//                 +0x88 std::string, +0x130 u64 backend handle,
//                 +0x138 / +0x158 / +0x1b8 std::string
//
// Presentation value (variant, 0x38 bytes): +0x00 storage (std::string or
// std::map<std::string, Value> for objects, header at +0x08), +0x30 u8 index
// (1 = bool, 2 = int64, 3 = double, 4 = string, 6 = object). Map nodes keep
// the key std::string at +0x20 and the value at +0x40.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b404 {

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
static_assert(offsetof(RawStr, ptr) == 0x00);
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, cap) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// {length, pointer} field-name entry used by the presentation field checks.
struct FieldName {
    u64 len;
    const char* ptr;
};
static_assert(offsetof(FieldName, ptr) == 0x08);
static_assert(sizeof(FieldName) == 0x10);

struct FieldNameList {
    const FieldName* items;
    u64 count;
};
static_assert(sizeof(FieldNameList) == 0x10);

// Result of the clip_rect parser (0x14065fe40).
struct ClipRect {
    u8 enabled;
    u8 unknown_01[7];
    double x;
    double y;
    double width;
    double height;
};
static_assert(offsetof(ClipRect, x) == 0x08);
static_assert(offsetof(ClipRect, y) == 0x10);
static_assert(offsetof(ClipRect, width) == 0x18);
static_assert(offsetof(ClipRect, height) == 0x20);

}  // namespace gt::testharness::b404
