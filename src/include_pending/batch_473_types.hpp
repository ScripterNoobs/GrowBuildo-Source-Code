// batch_473_types.hpp - layouts observed by batch gt-0474 (index 473).
// Pending header; the importer merges it into include/gt/.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::chat::b473 {

// Element of the text-update std::deque (48 bytes, 10 per 0x1e0 node) that
// 0x1407e2460 renders and 0x1407e3600 releases.
struct TextUpdateItem {
    gt::enet::RawString text;     // +0x00 std::string
    std::int32_t kind;            // +0x20 (== 1 sets the "has kind 1" flag)
    std::uint32_t min_word;       // +0x24 folded with unsigned min into owner +0x78
    std::uint32_t max_word;       // +0x28 folded with unsigned max into owner +0x7c;
                                  //       compared with binding #9 when popping
    std::uint32_t unknown_2c;     // +0x2c
};
static_assert(offsetof(TextUpdateItem, kind) == 0x20);
static_assert(offsetof(TextUpdateItem, min_word) == 0x24);
static_assert(offsetof(TextUpdateItem, max_word) == 0x28);
static_assert(sizeof(TextUpdateItem) == 0x30);

// libstdc++ std::_Rb_tree node of a std::map<int, T*> (lower_bound walk in
// 0x1407e2460 / 0x1407e3bb0 / 0x1407e3f70; header at owner +0x78, root +0x80).
struct IntPtrMapNode {
    std::uint32_t color;          // +0x00
    std::uint32_t pad_04;         // +0x04
    IntPtrMapNode* parent;        // +0x08
    IntPtrMapNode* left;          // +0x10
    IntPtrMapNode* right;         // +0x18
    std::int32_t key;             // +0x20
    std::uint32_t pad_24;         // +0x24
    std::uint8_t* value;          // +0x28
};
static_assert(offsetof(IntPtrMapNode, left) == 0x10);
static_assert(offsetof(IntPtrMapNode, right) == 0x18);
static_assert(offsetof(IntPtrMapNode, key) == 0x20);
static_assert(offsetof(IntPtrMapNode, value) == 0x28);

}  // namespace gt::chat::b473
