// Pending types for batch gt-0460 (index 459). Merge into include/gt/ by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::batch459 {

// 16-byte float rectangle returned through a hidden result pointer by
// 0x1407e3b80 (x0, y0, x1, y1), consumed by 0x14079c6f0 / 0x14079ca10.
struct Rect4f {
    float x0;  // +0x00
    float y0;  // +0x04
    float x1;  // +0x08
    float y1;  // +0x0c
};
static_assert(offsetof(Rect4f, x0) == 0x0);
static_assert(offsetof(Rect4f, y0) == 0x4);
static_assert(offsetof(Rect4f, x1) == 0x8);
static_assert(offsetof(Rect4f, y1) == 0xc);
static_assert(sizeof(Rect4f) == 0x10);

// libstdc++ _Sp_counted_base: vtable (slot 2 = _M_dispose, slot 3 = _M_destroy),
// use count, weak count.
struct SpCounted {
    void** vtable;            // +0x00
    std::int32_t use_count;   // +0x08
    std::int32_t weak_count;  // +0x0c
};
static_assert(offsetof(SpCounted, use_count) == 0x8);
static_assert(offsetof(SpCounted, weak_count) == 0xc);

// std::shared_ptr<T> (pointer, control block).
struct RawSharedPtr {
    void* ptr;         // +0x00
    SpCounted* count;  // +0x08
};
static_assert(sizeof(RawSharedPtr) == 0x10);

// _Rb_tree_node<std::pair<const int, std::shared_ptr<T>>> (node size 0x38,
// operator new(0x38) in 0x14079e130).
struct IntSpMapNode {
    std::int32_t color;     // +0x00
    std::uint8_t unknown_04[4];
    IntSpMapNode* parent;   // +0x08
    IntSpMapNode* left;     // +0x10
    IntSpMapNode* right;    // +0x18
    std::int32_t key;       // +0x20
    std::uint8_t unknown_24[4];
    RawSharedPtr value;     // +0x28
};
static_assert(offsetof(IntSpMapNode, parent) == 0x08);
static_assert(offsetof(IntSpMapNode, left) == 0x10);
static_assert(offsetof(IntSpMapNode, right) == 0x18);
static_assert(offsetof(IntSpMapNode, key) == 0x20);
static_assert(offsetof(IntSpMapNode, value) == 0x28);
static_assert(sizeof(IntSpMapNode) == 0x38);

// std::map<int, std::shared_ptr<T>> (_Rb_tree: empty compare, header node
// base at +0x08, node count at +0x28).
struct IntSpMap {
    std::uint8_t unknown_00[8];     // std::less<int>
    std::int32_t header_color;      // +0x08 header (_Rb_tree_node_base)
    std::uint8_t unknown_0c[4];
    IntSpMapNode* root;             // +0x10 header._M_parent
    IntSpMapNode* leftmost;         // +0x18 header._M_left
    IntSpMapNode* rightmost;        // +0x20 header._M_right
    std::uint64_t count;            // +0x28
};
static_assert(offsetof(IntSpMap, header_color) == 0x08);
static_assert(offsetof(IntSpMap, root) == 0x10);
static_assert(offsetof(IntSpMap, leftmost) == 0x18);
static_assert(offsetof(IntSpMap, rightmost) == 0x20);
static_assert(offsetof(IntSpMap, count) == 0x28);
static_assert(sizeof(IntSpMap) == 0x30);

// Owner of 0x14079e460: the map at +0x00, std::vector<std::shared_ptr<T>> at +0x30.
struct IntSpRegistry {
    IntSpMap map;            // +0x00
    RawSharedPtr* begin;     // +0x30
    RawSharedPtr* end;       // +0x38
    RawSharedPtr* cap;       // +0x40
};
static_assert(offsetof(IntSpRegistry, begin) == 0x30);
static_assert(offsetof(IntSpRegistry, end) == 0x38);
static_assert(offsetof(IntSpRegistry, cap) == 0x40);

// std::vector<std::uint64_t> raw view (begin/end/cap).
struct RawVecU64 {
    std::uint64_t* begin;
    std::uint64_t* end;
    std::uint64_t* cap;
};
static_assert(sizeof(RawVecU64) == 0x18);

}  // namespace gt::batch459
