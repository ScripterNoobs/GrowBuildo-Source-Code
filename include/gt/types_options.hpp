// Shared layouts for the options / settings / save.dat subsystem.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt {

// Red-black tree header as embedded in a GCC std::map/std::set
// (_Rb_tree_impl: header node followed by node_count).
struct RbTreeHeader {
    std::int32_t color;     // +0x00
    std::uint8_t unknown_04[4];
    void* parent;           // +0x08  (root)
    void* left;             // +0x10  (leftmost)
    void* right;            // +0x18  (rightmost)
    std::uint64_t node_count;  // +0x20
};
static_assert(offsetof(RbTreeHeader, color) == 0x00);
static_assert(offsetof(RbTreeHeader, parent) == 0x08);
static_assert(offsetof(RbTreeHeader, left) == 0x10);
static_assert(offsetof(RbTreeHeader, right) == 0x18);
static_assert(offsetof(RbTreeHeader, node_count) == 0x20);
static_assert(sizeof(RbTreeHeader) == 0x28);

// Element of a std::vector with stride 0x118 (0x14009c180 =
// vector<Record118>::_M_default_append).  0xe8 bytes of trivially
// copyable data followed by an embedded std::map/std::set at +0xf0.
struct Record118 {
    std::uint8_t pod_000[0xe8];   // copied bytewise on move
    std::uint8_t unknown_0e8[8];  // padding, not copied
    RbTreeHeader tree_0f0;        // +0xf0
};
static_assert(offsetof(Record118, pod_000) == 0x00);
static_assert(offsetof(Record118, tree_0f0) == 0xf0);
static_assert(sizeof(Record118) == 0x118);  // proven: vector stride 0x118

// std::vector<T> as three raw pointers (begin, end, end_of_storage).
template <class T>
struct RawVector {
    T* begin;           // +0x00
    T* end;             // +0x08
    T* end_of_storage;  // +0x10
};
static_assert(offsetof(RawVector<char>, end) == 0x08);
static_assert(offsetof(RawVector<char>, end_of_storage) == 0x10);

}  // namespace gt

namespace gt {

// _Rb_tree_node_base (GCC): the value of an _Rb_tree_node starts at +0x20.
struct RbNodeBase {
    std::int32_t color;         // +0x00
    std::uint8_t unknown_04[4];
    RbNodeBase* parent;         // +0x08
    RbNodeBase* left;           // +0x10
    RbNodeBase* right;          // +0x18
};
static_assert(offsetof(RbNodeBase, parent) == 0x08);
static_assert(offsetof(RbNodeBase, left) == 0x10);
static_assert(offsetof(RbNodeBase, right) == 0x18);

// std::map / std::set object: empty comparator (8 bytes) followed by the
// _Rb_tree header + node_count (gt-0035).
struct RbTree {
    std::uint8_t unknown_00[8];  // std::less<> (empty, padded)
    RbTreeHeader header;         // +0x08 (root +0x10, leftmost +0x18, rightmost +0x20)
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, header.node_count) == 0x28);

}  // namespace gt
