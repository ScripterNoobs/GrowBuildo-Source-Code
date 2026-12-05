// batch_548_types.hpp - pending layout for gt-0549 (store item list builder).
// StoreItemTemp: the 0xe0-byte temporary that 0x1409bc300 builds on its stack
// (rsp+0x20) for every store entry.  It is initialised by sub_1409b93a0,
// copied into the list by sub_1409b94e0 and destroyed by sub_14063ae30.
// Only the fields the converted code touches are named; the size is the
// observed stack extent (rsp+0x20 .. rsp+0x100), not a proven sizeof.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::store {

struct StoreItemTemp {
    std::uint32_t value_00;          // +0x00  (always 10 here)
    std::uint8_t  unknown_04[4];
    std::uint8_t  string_08[0x20];   // +0x08  std::__cxx11::string (internal item key)
    std::uint8_t  string_28[0x20];   // +0x28  std::__cxx11::string (display title)
    std::uint64_t value_48;          // +0x48
    std::uint8_t  string_50[0x20];   // +0x50  std::__cxx11::string (description)
    std::uint8_t  string_70[0x20];   // +0x70  std::__cxx11::string (rttex path)
    std::uint64_t value_90;          // +0x90
    std::uint8_t  vector_98[0x18];   // +0x98  vector-like, assigned by sub_1409bb330(begin, end)
    std::uint8_t  flag_b0;           // +0xb0
    std::uint8_t  unknown_b1[7];
    std::uint8_t  string_b8[0x20];   // +0xb8  std::__cxx11::string
    std::uint64_t value_d8;          // +0xd8
};
static_assert(offsetof(StoreItemTemp, value_00) == 0x00);
static_assert(offsetof(StoreItemTemp, string_08) == 0x08);
static_assert(offsetof(StoreItemTemp, string_28) == 0x28);
static_assert(offsetof(StoreItemTemp, value_48) == 0x48);
static_assert(offsetof(StoreItemTemp, string_50) == 0x50);
static_assert(offsetof(StoreItemTemp, string_70) == 0x70);
static_assert(offsetof(StoreItemTemp, value_90) == 0x90);
static_assert(offsetof(StoreItemTemp, vector_98) == 0x98);
static_assert(offsetof(StoreItemTemp, flag_b0) == 0xb0);
static_assert(offsetof(StoreItemTemp, string_b8) == 0xb8);
static_assert(offsetof(StoreItemTemp, value_d8) == 0xd8);

} // namespace gt::store
