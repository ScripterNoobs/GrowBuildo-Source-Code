// batch_476_types.hpp - layouts observed by batch gt-0477 (index 476).
// Pending header; the importer merges it into include/gt/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar::b476 {

// std::map<std::uint64_t, T*> node (libstdc++ _Rb_tree_node) as observed in
// the pet battle storage map at owner +0x1488 (header) / +0x1490 (root).
struct U64PtrMapNode {
    std::uint32_t color;          // +0x00
    std::uint32_t pad_04;         // +0x04
    U64PtrMapNode* parent;        // +0x08
    U64PtrMapNode* left;          // +0x10
    U64PtrMapNode* right;         // +0x18
    std::uint64_t key;            // +0x20
    void* value;                  // +0x28
};
static_assert(offsetof(U64PtrMapNode, left) == 0x10);
static_assert(offsetof(U64PtrMapNode, right) == 0x18);
static_assert(offsetof(U64PtrMapNode, key) == 0x20);
static_assert(offsetof(U64PtrMapNode, value) == 0x28);

}  // namespace gt::avatar::b476
