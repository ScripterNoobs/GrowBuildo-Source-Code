// batch_328_types.hpp - layouts used by src_pending/gt/testharness/gt-0329.cpp
// (batch index 328, gt-0329, 0x140502cc0 .. 0x14050c0b0).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b328 {

// Stack fixture constructed by sub_140005810 and destroyed by sub_140298a90
// (0x140502cc0 keeps it at rsp+0x170; the frame leaves 0x4f8 bytes for it,
// the real size is unproven).
struct alignas(16) Fixture140005810 {
    std::uint8_t unknown_000[0x1f8];
    std::uint64_t* ptr_1f8;             // +0x1f8 (tested: non-null and *ptr != 0)
    std::uint8_t unknown_200[0x38];
    std::uint8_t flag_238;              // +0x238
    std::uint8_t unknown_239[0x4f8 - 0x239];
};
static_assert(offsetof(Fixture140005810, ptr_1f8) == 0x1f8);
static_assert(offsetof(Fixture140005810, flag_238) == 0x238);

// 0x28-byte stack object passed to sub_14029f8f0 (rsp+0x140 in 0x140502cc0):
// qword +0x00 zeroed, +0x08..+0x27 zeroed and destroyed by sub_140082e60(+0x08).
struct Obj29f8f0 {
    std::uint64_t q_00;                 // +0x00
    std::uint64_t tail_08[4];           // +0x08 (sub_140082e60 destroys this part)
};
static_assert(offsetof(Obj29f8f0, tail_08) == 0x8);
static_assert(sizeof(Obj29f8f0) == 0x28);

// Two packed floats (out parameter of sub_1405fa930 / sub_1405faf30 /
// sub_1405faaa0, movlps store in 0x140502cc0).
struct Vec2f {
    float x;  // +0x0
    float y;  // +0x4
};
static_assert(sizeof(Vec2f) == 0x8);

// Closure (by-reference captures) of the lambda at 0x140503bc0.
struct Closure140503bc0 {
    char* owner;                // +0x00 harness object: +0x30 entity, +0x38 sub-object, +0x570 counter
    std::uint64_t* out_8;       // +0x08 receives sub_1404f3370's result
    void* arg_10;               // +0x10 forwarded to sub_1404f3370
};
static_assert(offsetof(Closure140503bc0, out_8) == 0x8);
static_assert(offsetof(Closure140503bc0, arg_10) == 0x10);

// std::vector<std::uint64_t>-like triple returned by sub_1404f29b0.
struct RawVecQ {
    std::uint64_t* begin;  // +0x00
    std::uint64_t* end;    // +0x08
    std::uint64_t* cap;    // +0x10
};
static_assert(sizeof(RawVecQ) == 0x18);

}  // namespace gt::testharness::b328
