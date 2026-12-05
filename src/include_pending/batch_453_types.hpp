// batch_453 (gt-0454) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar {

// Captured `this` of the stable_sort comparator used by gt-0454
// (std::__merge_adaptive / std::__merge_without_buffer instantiation).
// Holds a std::vector of 0x118-byte records at +0x08 (begin) / +0x10 (end).
struct ItemSortOwner453 {
    std::uint8_t unknown_0[8];
    char* items_begin;  // +0x08
    char* items_end;    // +0x10
};
static_assert(offsetof(ItemSortOwner453, items_begin) == 0x08);
static_assert(offsetof(ItemSortOwner453, items_end) == 0x10);

}  // namespace gt::avatar
