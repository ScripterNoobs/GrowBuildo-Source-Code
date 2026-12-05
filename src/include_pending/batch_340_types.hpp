// Batch 340 (gt-0341) pending types and inline helpers.
//
// Layouts used by the LUA_INSTANCE test-harness lambdas at
// 0x14054c790..0x140556af6 (instance barrier files, native enter/click
// diagnostics, auto-walk toward the nearest marker, failure teardown) and the
// std::vector of 0x198-byte marker records they keep.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>

namespace gt::b340 {

// std::__cxx11::string layout.
struct RawString {
    char* ptr;          // +0x00
    std::uint64_t len;  // +0x08
    union {
        std::uint64_t cap;
        char buf[16];
    };                  // +0x10
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// 0x198-byte record held in std::vector at owner+0xb40 (copied by
// 0x140551770 / 0x140550380, scanned by 0x140550070).  Stride proven by the
// /0x198 size computation and the 0x198 increments.
struct MarkerRecord {
    std::uint64_t head_00[2];     // +0x000
    std::uint64_t value_10;       // +0x010
    RawString str_18;             // +0x018
    RawString str_38;             // +0x038
    RawString str_58;             // +0x058
    RawString str_78;             // +0x078
    RawString str_98;             // +0x098
    RawString str_b8;             // +0x0b8
    RawString str_d8;             // +0x0d8
    std::uint8_t pod_f8[0x30];    // +0x0f8
    double x_128;                 // +0x128 (nearest-x comparison in 0x140550070)
    std::uint8_t pod_130[0x30];   // +0x130
    RawString str_160;            // +0x160
    std::uint64_t value_180;      // +0x180
    void* sp_ptr_188;             // +0x188 shared_ptr element pointer
    void* sp_ctrl_190;            // +0x190 shared_ptr control block
};
static_assert(offsetof(MarkerRecord, value_10) == 0x10);
static_assert(offsetof(MarkerRecord, str_18) == 0x18);
static_assert(offsetof(MarkerRecord, str_d8) == 0xd8);
static_assert(offsetof(MarkerRecord, pod_f8) == 0xf8);
static_assert(offsetof(MarkerRecord, x_128) == 0x128);
static_assert(offsetof(MarkerRecord, str_160) == 0x160);
static_assert(offsetof(MarkerRecord, value_180) == 0x180);
static_assert(offsetof(MarkerRecord, sp_ptr_188) == 0x188);
static_assert(offsetof(MarkerRecord, sp_ctrl_190) == 0x190);
static_assert(sizeof(MarkerRecord) == 0x198);

struct MarkerVector {
    MarkerRecord* begin;  // +0x00
    MarkerRecord* end;    // +0x08
    MarkerRecord* cap;    // +0x10
};
static_assert(sizeof(MarkerVector) == 0x18);

// Local of 0x14054de50 at rsp+0x120: filled by 0x140674890; the object at
// +0x38 is built by 0x1403d12d0 and destroyed by 0x1403d7940.
struct NativeClickInfo {
    std::uint64_t value_00;          // +0x000
    std::uint64_t current_rev_08;    // +0x008
    std::uint64_t value_10;          // +0x010
    RawString str_18;                // +0x018
    std::uint8_t obj_38[0x168];      // +0x038 (enabled byte at +0x15d)
};
static_assert(offsetof(NativeClickInfo, current_rev_08) == 0x08);
static_assert(offsetof(NativeClickInfo, str_18) == 0x18);
static_assert(offsetof(NativeClickInfo, obj_38) == 0x38);

// LUA_INSTANCE context global at 0x140deff90: +0x00 role (const char*),
// +0x40 stage (const char*), +0x100 std::set<std::string> of barrier names
// (header at 0x140df0098).
inline constexpr std::uint64_t kCtxVa = 0x140deff90;

}  // namespace gt::b340
