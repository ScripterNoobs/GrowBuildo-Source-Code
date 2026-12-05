// batch_301_types.hpp - layouts used by src_pending/gt/app/gt-0302.cpp
// (batch index 301, gt-0302, 0x14045a4b0 .. 0x1404645e0).
//
// Only local helper layouts; every game object is still reached through
// GB_FIELD with the observed offset.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::app::b301 {

// libstdc++ __cxx11::basic_string<char> (GCC ABI): data pointer, length,
// SSO buffer / capacity.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawStr) == 0x20);
static_assert(offsetof(RawStr, len) == 0x8);
static_assert(offsetof(RawStr, cap) == 0x10);

// std::vector<std::string>: begin, end, end_of_storage.
struct RawStrVec {
    RawStr* begin;
    RawStr* end;
    RawStr* cap;
};
static_assert(sizeof(RawStrVec) == 0x18);

// 20-byte value of the std::map<uint32_t, Rec20> at object +0x91f0
// (node: key at +0x20, value at +0x24..+0x37); returned by sret.
struct Rec20 {
    std::uint32_t w[5];
};
static_assert(sizeof(Rec20) == 0x14);

}  // namespace gt::app::b301
