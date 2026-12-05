// Types for batch gt-0409 (index 408). Pending; owner: this batch.
//
// Native HUD model (test/verification harness UI layer). The model is reached
// through a holder (`model** holder`) and accessed by observed offsets
// (GB_FIELD); no shared struct is introduced for it:
//   model +0x000  shared_ptr<font owner> (+0x000 ptr, +0x008 control block)
//   model +0x028  std::map<u64, ...> header (+0x30 root)
//   model +0x058  u8 busy (reentrancy guard, "HUD model is not reentrant")
//   model +0x080  std::map<u64, HudElement> header (+0x88 root,
//                 +0x90 leftmost, +0xa0 node count); node 0x1c0 bytes:
//                 +0x20 u64 key, +0x28/+0x30/+0x38 u64, +0x40 std::string
//                 name, +0x60 ... (destroyed by 0x1403d7940),
//                 +0x80 std::string alias, +0x184 u8 flag, +0x1b8 shared
//                 control block
//   model +0x0a8  std::map<std::string, ...> header at +0x0b0 (value +0x40)
//   model +0x0e8  std::deque of 0x60-byte records
//   model +0x128  std::set<u64> header at +0x130 (+0x138 root, +0x150 count;
//                 node 0x28 bytes)
//   model +0x1e8  u64, +0x278 std::string focus name (+0x280 length),
//   model +0x2b1  u8, +0x2c0 u64 revision, +0x2c8 / +0x2d0 / +0x2d8 u64 ids
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b408 {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

// libstdc++ (__cxx11) std::string layout, manipulated by hand so the calls
// match the original (construction through 0x1400883a0).
struct GStr {
    char* p;
    u64 len;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(offsetof(GStr, p) == 0x00);
static_assert(offsetof(GStr, len) == 0x08);
static_assert(offsetof(GStr, buf) == 0x10);
static_assert(sizeof(GStr) == 0x20);

// HUD event passed to 0x140670220 / 0x140670b20 (0x60 bytes on the stack).
struct HudEvent {
    GStr target;   // element name
    GStr kind;     // "press" / "click" / "release"
    u64 id;        // element key
    u64 value_48;  // element node +0x38
    u64 value_50;
    u64 value_58;
};
static_assert(offsetof(HudEvent, kind) == 0x20);
static_assert(offsetof(HudEvent, id) == 0x40);
static_assert(offsetof(HudEvent, value_48) == 0x48);
static_assert(offsetof(HudEvent, value_50) == 0x50);
static_assert(offsetof(HudEvent, value_58) == 0x58);
static_assert(sizeof(HudEvent) == 0x60);

}  // namespace gt::testharness::b408
