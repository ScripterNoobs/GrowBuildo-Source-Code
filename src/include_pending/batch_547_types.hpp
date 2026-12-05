// batch_547_types.hpp - pending layouts for batch gt-0548 (index 547).
// Importer: merge into include/gt/types_inventory.hpp.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt::inventory {

// 24-byte trivially copyable element of StoreButtonEntry::records_98.
// Copied with memmove / one 16+8 byte move by 0x1409bb330 (vector::assign
// from an initializer list in .rdata, e.g. 0x140ce9210). Contents unknown.
struct StoreButtonRecord18 {
    std::uint8_t raw[0x18];
};
static_assert(sizeof(StoreButtonRecord18) == 0x18);  // proven: stride 0x18

// std::vector<StoreButtonRecord18> as three raw pointers.
struct StoreButtonRecord18Vec {
    StoreButtonRecord18* begin;
    StoreButtonRecord18* end;
    StoreButtonRecord18* cap;
};
static_assert(offsetof(StoreButtonRecord18Vec, end) == 0x08);
static_assert(offsetof(StoreButtonRecord18Vec, cap) == 0x10);

// Element built on the stack by 0x1409bc300 (constructed by 0x1409b93a0,
// whose default texture is "interface/large/store_buttons.rttex"), appended
// with 0x1409b94e0 (vector::push_back(&&)) and destroyed by 0x14063ae30.
// Stride 0xe0 proven by push_back (224 * n allocation, max 0x92492492492492).
struct StoreButtonEntry {
    std::int32_t value_00;              // 10 after construction
    std::uint8_t unknown_04[4];         // never written by ctor / moves
    std::string string_08;              // +0x08
    std::string string_28;              // +0x28
    std::uint64_t value_48;             // +0x48
    std::string string_50;              // +0x50
    std::string texture_70;             // +0x70 "interface/large/store_buttons.rttex"
    std::uint64_t value_90;             // +0x90 (e.g. 0x300000001 in 0x1409bc300)
    StoreButtonRecord18Vec records_98;  // +0x98
    bool flag_b0;                       // +0xb0 (1 after construction)
    std::uint8_t unknown_b1[7];
    std::string string_b8;              // +0xb8
    std::uint64_t value_d8;             // +0xd8
};
static_assert(offsetof(StoreButtonEntry, value_00) == 0x00);
static_assert(offsetof(StoreButtonEntry, string_08) == 0x08);
static_assert(offsetof(StoreButtonEntry, string_28) == 0x28);
static_assert(offsetof(StoreButtonEntry, value_48) == 0x48);
static_assert(offsetof(StoreButtonEntry, string_50) == 0x50);
static_assert(offsetof(StoreButtonEntry, texture_70) == 0x70);
static_assert(offsetof(StoreButtonEntry, value_90) == 0x90);
static_assert(offsetof(StoreButtonEntry, records_98) == 0x98);
static_assert(offsetof(StoreButtonEntry, flag_b0) == 0xb0);
static_assert(offsetof(StoreButtonEntry, string_b8) == 0xb8);
static_assert(offsetof(StoreButtonEntry, value_d8) == 0xd8);
static_assert(sizeof(StoreButtonEntry) == 0xe0);  // proven: vector stride

// std::vector<StoreButtonEntry> as three raw pointers.
struct StoreButtonEntryVec {
    StoreButtonEntry* begin;
    StoreButtonEntry* end;
    StoreButtonEntry* cap;
};
static_assert(offsetof(StoreButtonEntryVec, end) == 0x08);
static_assert(offsetof(StoreButtonEntryVec, cap) == 0x10);

}  // namespace gt::inventory
