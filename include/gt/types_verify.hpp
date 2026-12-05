// gt/types_verify.hpp - layouts observed by the test/verification harness
// conversions.  Owner: src/gt/verify/gt-0018.cpp.  Never redefine these
// elsewhere - include this header.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt {

// Login config record built by 0x14011c7d0 (hidden-pointer return) from the
// connection form at App+0xdaf8 and consumed by 0x14012d5c0 ("config struct"
// in gb-analysis-scratch/network-layer.md).  0x14011c7d0 initialises: +0 bool
// from widget "tankid_checkbox", +0x08 from widget "name", +0x28 from widget
// "tankid_name", +0x48 from form+0xb0, +0xc8 "00", +0x140 "0".
// Size proven by the stack frames of 0x14005f470 (two adjacent copies,
// 0x188 apart).  Moved with the inline std::string move constructor.
struct LoginConfig {
    std::uint8_t tankid_checkbox;     // +0x000 (copied together with +0x001 as a word)
    std::uint8_t unknown_1;           // +0x001
    std::uint8_t unknown_2[6];        // +0x002
    std::string name;                 // +0x008
    std::string tankid_name;          // +0x028
    std::string string_48;            // +0x048
    std::string string_68;            // +0x068
    std::string string_88;            // +0x088
    std::string string_a8;            // +0x0a8
    std::string string_c8;            // +0x0c8 ("00" initially)
    std::string string_e8;            // +0x0e8
    std::string string_108;           // +0x108
    std::uint64_t value_128;          // +0x128
    std::uint64_t value_130[2];       // +0x130 (16 bytes copied from .rdata)
    std::string string_140;           // +0x140 ("0" initially)
    std::int32_t value_160;           // +0x160
    std::string string_168;           // +0x168
};
static_assert(offsetof(LoginConfig, name) == 0x08);
static_assert(offsetof(LoginConfig, tankid_name) == 0x28);
static_assert(offsetof(LoginConfig, string_48) == 0x48);
static_assert(offsetof(LoginConfig, string_108) == 0x108);
static_assert(offsetof(LoginConfig, value_128) == 0x128);
static_assert(offsetof(LoginConfig, value_130) == 0x130);
static_assert(offsetof(LoginConfig, string_140) == 0x140);
static_assert(offsetof(LoginConfig, value_160) == 0x160);
static_assert(offsetof(LoginConfig, string_168) == 0x168);
static_assert(sizeof(LoginConfig) == 0x188);

}  // namespace gt
