// gt/types_pilot.hpp - layouts observed by the pilot conversions.
// Owner: src/gt/pilot/pilot.cpp.  Fields are named by offset until a
// subsystem owner identifies them; never redefine these elsewhere - include.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt {

// Object reached through +0x1940 of its owner (read by 0x14021bfb0/..d0/..f0,
// 0x1401be710/..30).  Only the scalar block at +0xcc8..+0xcdb is observed.
struct PilotStatBlock {
    std::uint8_t unknown_0[0xcc8];
    std::int32_t value_cc8;  // 0x1401be710
    std::int32_t value_ccc;  // 0x1401be730
    std::int32_t value_cd0;  // 0x14021bfb0
    std::int32_t value_cd4;  // 0x14021bfd0
    float value_cd8;         // 0x14021bff0
};
static_assert(offsetof(PilotStatBlock, value_cc8) == 0xcc8);
static_assert(offsetof(PilotStatBlock, value_cd0) == 0xcd0);
static_assert(offsetof(PilotStatBlock, value_cd8) == 0xcd8);

struct PilotStatOwner {
    std::uint8_t unknown_0[0x1940];
    PilotStatBlock* stats;  // +0x1940, may be null
};
static_assert(offsetof(PilotStatOwner, stats) == 0x1940);

// Small record whose u32 at +0xc is read/written through a pointer at +0x38
// of its holder (0x14073e890 / 0x14073e8a0).
struct PilotCounterRecord {
    std::uint8_t unknown_0[0xc];
    std::uint32_t value_c;
};
static_assert(offsetof(PilotCounterRecord, value_c) == 0xc);

struct PilotCounterHolder {
    std::uint8_t unknown_0[0x38];
    PilotCounterRecord* record;  // +0x38, never null-checked by the original
};
static_assert(offsetof(PilotCounterHolder, record) == 0x38);

}  // namespace gt
