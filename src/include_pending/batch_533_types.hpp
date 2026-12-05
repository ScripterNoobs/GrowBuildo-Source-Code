// Batch gt-0534 (index 533): layouts used by the client Lua scripting code at
// 0x14092ea40..0x140938f87.  Pending header, merged by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// libstdc++ std::__cxx11::basic_string<char> (GCC ABI): ptr, size, SSO union.
struct B533String {
    char* ptr;                 // +0x00
    std::uint64_t size;        // +0x08
    union {
        std::uint64_t cap;     // +0x10 (heap)
        char buf[16];          // +0x10 (SSO)
    };
};
static_assert(offsetof(B533String, ptr) == 0x0);
static_assert(offsetof(B533String, size) == 0x8);
static_assert(offsetof(B533String, cap) == 0x10);
static_assert(sizeof(B533String) == 0x20);

// libstdc++ _Rb_tree_node_base followed by the value; key at +0x20.
struct B533RbNode {
    std::uint32_t color;       // +0x00
    std::uint8_t unknown_04[4];
    B533RbNode* parent;        // +0x08
    B533RbNode* left;          // +0x10
    B533RbNode* right;         // +0x18
};
static_assert(offsetof(B533RbNode, parent) == 0x8);
static_assert(offsetof(B533RbNode, left) == 0x10);
static_assert(offsetof(B533RbNode, right) == 0x18);

// libstdc++ _Rb_tree: comparator (empty, 8 bytes) then _Rb_tree_header.
struct B533RbTree {
    std::uint8_t unknown_00[8];
    B533RbNode header;          // +0x08 (header.parent = root at +0x10, left = leftmost at +0x18)
    std::uint64_t node_count;   // +0x28
};
static_assert(offsetof(B533RbTree, header) == 0x8);
static_assert(offsetof(B533RbTree, node_count) == 0x28);

// libstdc++ std::function<...> (GCC ABI).
struct B533Function {
    std::uint64_t storage[2];   // +0x00 _Any_data
    void (*manager)(void* dest, void* src, int op);  // +0x10
    void* invoker;              // +0x18
};
static_assert(offsetof(B533Function, manager) == 0x10);
static_assert(offsetof(B533Function, invoker) == 0x18);
static_assert(sizeof(B533Function) == 0x20);

// Heap-stored lambda of PackageRuntime::Implementation::BindBlockScope
// (allocated with operator new(0x38)): a std::function followed by 24 bytes.
struct B533BindBlockScopeLambda {
    B533Function fn;            // +0x00
    std::uint64_t data_20[3];   // +0x20
};
static_assert(offsetof(B533BindBlockScopeLambda, data_20) == 0x20);
static_assert(sizeof(B533BindBlockScopeLambda) == 0x38);

// pair<_Rb_tree_node_base*, _Rb_tree_node_base*> returned by hidden pointer.
struct B533InsertPos {
    B533RbNode* first;
    B533RbNode* second;
};
static_assert(sizeof(B533InsertPos) == 0x10);

}  // namespace gt::lua_bridge
