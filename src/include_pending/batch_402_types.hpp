// Types for batch gt-0403 (index 402). Pending; owner: this batch.
// Native asset core (0x198 bytes, see src/gt/world/gt-0320.cpp) is accessed
// by observed offsets (GB_FIELD); no new shared struct is introduced.
//   core +0x020  std::function<void(handle&&, int&&)> release callback
//                (+0x30 _M_manager, +0x38 _M_invoker)
//   core +0x0b8  committed snapshot (0x78 bytes; map of groups, header at
//                +0x40, leftmost +0x50, count at +0x60)
//   core +0x0c0  pending snapshot {+0x00 u64 (must be 0), +0x08 id,
//                +0x18 32-byte key}
//   core +0x0c8  map<string, entry*> (header +0x28, leftmost +0x38)
//   core +0x160  2 x u64 live totals, +0x170 2 x u64 failed-release totals,
//   core +0x180  u64 failed-release count (saturating), +0x191 busy,
//   core +0x192  reentrancy fault flag
//   entry +0x020 std::string key, +0x0a0 handle, +0x0b8 2 x u64 sizes,
//   entry +0x0d0 u64, +0x0d8 u8, +0x0da u8
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b402 {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u64 = std::uint64_t;

// std::function invoker of the core release callback (args by rvalue ref).
using ReleaseInvoker = void (*)(void* functor, u64* handle, std::int32_t* status);

}  // namespace gt::testharness::b402
