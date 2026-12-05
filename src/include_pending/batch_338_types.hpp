// Batch 338 (gt-0339) local layouts and helpers.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b338 {

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);

// Packed float pair returned/passed in a GPR (8-byte POD).
struct V2 {
    float x;
    float y;
};
static_assert(sizeof(V2) == 8);

// Lua verification world-menu action record (std::vector element, stride
// 0x198, observed in 0x140541540 / 0x1405418d0 / 0x140542900):
//   +0x00..+0x17 three qwords, strings at +0x18 (id) +0x38 (kind, "button")
//   +0x58 (menu, "world_menu.actions") +0x78 (label) +0x98 ("plain")
//   +0xb8 ("left") +0xd8, +0xf8..+0x127 raw, doubles +0x128..+0x148,
//   dwords +0x150 +0x154 +0x158, bytes +0x15c..+0x15f, string +0x160,
//   qwords +0x180 +0x188, shared_ptr control block +0x190.
constexpr std::uint64_t kActionRecordSize = 0x198;

// Proton Variant: type +0x00, value +0x10, signal holder +0x40.
constexpr std::uint64_t kVariantValue = 0x10;
constexpr std::uint64_t kVariantSig = 0x40;

}  // namespace gt::testharness::b338
