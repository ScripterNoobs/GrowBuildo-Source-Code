// Types for batch gt-0408 (index 407). Pending; owner: this batch.
//
// HUD model (test/verification harness). The model object is reached through
// a holder (`model** holder`) and accessed by observed offsets (GB_FIELD):
//   model +0x010  std::shared_ptr<backend> (+0x10 pointer, +0x18 control block);
//                 the pointer is passed to the release helpers 0x1406474b0 /
//                 0x140645fe0
//   model +0x028  std::map<u64, HudEntry> header (+0x30 root, +0x38 leftmost,
//                 +0x48 node count); node 0x1a8 bytes: +0x20 u64 key,
//                 +0x28 value (HudEntry, see below), +0x130 u64 backend handle
//   model +0x050  u64 clock
//   model +0x058  u8 busy (reentrancy guard)
//   model +0x070  u64 event queue capacity
//   model +0x080  std::map<u64, ...> header (+0x88 root, +0xa0 count),
//                 node 0x1c0 bytes (std::string at +0x40, object at +0x60)
//   model +0x0d8  std::deque<HudEvent> (+0xd8 map, +0xe0 map size,
//                 +0xe8 start iterator, +0x108 finish iterator)
//   model +0x130  std::set<u64> header (+0x138 root, +0x150 count), node 0x28
//   model +0x2c0  i64 UI revision
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b407 {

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

// Queued HUD event, element of the model's std::deque (480-byte nodes hold 5).
struct HudEvent {
    RawStr name;   // +0x00
    RawStr kind;   // +0x20 ("click", "overflow", "restored", "release", ...)
    u64 key;       // +0x40
    u64 value_48;  // +0x48
    u64 value_50;  // +0x50
    u64 value_58;  // +0x58
};
static_assert(offsetof(HudEvent, kind) == 0x20);
static_assert(offsetof(HudEvent, key) == 0x40);
static_assert(offsetof(HudEvent, value_48) == 0x48);
static_assert(offsetof(HudEvent, value_58) == 0x58);
static_assert(sizeof(HudEvent) == 0x60);

// std::deque<HudEvent>::iterator.
struct HudEventIter {
    HudEvent* cur;
    HudEvent* first;
    HudEvent* last;
    HudEvent** node;
};
static_assert(sizeof(HudEventIter) == 0x20);

// std::shared_ptr representation.
struct RawSharedPtr {
    void* ptr;
    u8* ctrl;
};
static_assert(sizeof(RawSharedPtr) == 0x10);

// std::vector representation.
struct RawVector {
    u8* begin;
    u8* end;
    u8* cap;
};
static_assert(sizeof(RawVector) == 0x18);

}  // namespace gt::testharness::b407
