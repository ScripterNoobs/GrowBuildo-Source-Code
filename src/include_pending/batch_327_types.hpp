// batch_327_types.hpp - layouts used by src_pending/gt/testharness/gt-0328.cpp
// (batch index 327, gt-0328, 0x140502250 .. 0x140502af0).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::testharness::b327 {

// Stack fixture of the "ordinary opening" store harness case, constructed by
// sub_1400083d0 and destroyed by sub_1400087d0 (0x140502250 keeps it at
// rsp+0x150; the frame leaves 0x3e0 bytes for it, the real size is unproven).
// The string "OrdinaryOpeningFixture" sits next to the case's strings in
// .rdata; the name is not otherwise confirmed.
struct alignas(16) Fixture1400083d0 {
    std::uint8_t unknown_000[0x10];
    gt::enet::RawStdFunction fn_10;     // +0x10 std::function, replaced by the case
    std::uint8_t unknown_030[0x80];
    gt::enet::RawStdFunction fn_b0;     // +0xb0 std::function, replaced by the case
    std::uint8_t unknown_0d0[0xa0];
    void* entity_170;                   // +0x170 root entity (fallback / "is open" test)
    void* entity_178;                   // +0x178 preferred root entity
    std::uint8_t unknown_180[0x190];
    std::uint64_t vec_begin_310;        // +0x310 vector begin (catalogue entries)
    std::uint64_t vec_end_318;          // +0x318 vector end
    std::uint8_t unknown_320[0xa0];
    std::uint8_t flag_3c0;              // +0x3c0
    std::uint8_t unknown_3c1[0x1f];
};
static_assert(offsetof(Fixture1400083d0, fn_10) == 0x10);
static_assert(offsetof(Fixture1400083d0, fn_b0) == 0xb0);
static_assert(offsetof(Fixture1400083d0, entity_170) == 0x170);
static_assert(offsetof(Fixture1400083d0, entity_178) == 0x178);
static_assert(offsetof(Fixture1400083d0, vec_begin_310) == 0x310);
static_assert(offsetof(Fixture1400083d0, vec_end_318) == 0x318);
static_assert(offsetof(Fixture1400083d0, flag_3c0) == 0x3c0);

// Two packed floats (movlps store).
struct Vec2f {
    float x;  // +0x0
    float y;  // +0x4
};
static_assert(sizeof(Vec2f) == 0x8);

// std::vector of 0x70-byte records (three std::string at +0x08/+0x28/+0x48).
struct RawVec70 {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};
static_assert(offsetof(RawVec70, cap) == 0x10);
static_assert(sizeof(RawVec70) == 0x18);

}  // namespace gt::testharness::b327
