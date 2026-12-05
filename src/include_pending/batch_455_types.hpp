// batch_455_types.hpp - helper layouts for batch gt-0456 (index 455).
//
// Only generic library layouts that the batch manipulates inline are given
// here; game objects are reached through GB_FIELD with observed offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar::b455 {

// libstdc++ std::function<...> object layout (32 bytes): _Any_data storage,
// _M_manager, _M_invoker.
struct StdFunctionRep {
    void* storage[2];  // +0x00
    void* manager;     // +0x10  bool(*)(_Any_data& dst, const _Any_data& src, int op)
    void* invoker;     // +0x18
};
static_assert(offsetof(StdFunctionRep, manager) == 0x10);
static_assert(offsetof(StdFunctionRep, invoker) == 0x18);
static_assert(sizeof(StdFunctionRep) == 0x20);

using FnManager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::__cxx11::basic_string<char> layout (32 bytes).
struct StdStringRep {
    char* ptr;           // +0x00
    std::uint64_t size;  // +0x08
    union {
        char buf[16];             // +0x10 (SSO)
        std::uint64_t capacity;   // +0x10
    };
};
static_assert(offsetof(StdStringRep, size) == 0x08);
static_assert(offsetof(StdStringRep, buf) == 0x10);
static_assert(sizeof(StdStringRep) == 0x20);

// _Rb_tree_node_base (value storage begins at +0x20).
struct RbNodeBase {
    std::int32_t color;     // +0x00
    std::uint8_t unknown_4[4];
    RbNodeBase* parent;     // +0x08
    RbNodeBase* left;       // +0x10
    RbNodeBase* right;      // +0x18
};
static_assert(offsetof(RbNodeBase, parent) == 0x08);
static_assert(offsetof(RbNodeBase, left) == 0x10);
static_assert(offsetof(RbNodeBase, right) == 0x18);
static_assert(sizeof(RbNodeBase) == 0x20);

// std::map / _Rb_tree object with an empty comparator at +0: header at +8,
// node count at +0x28.
struct RbTree {
    std::uint8_t unknown_0[8];  // empty std::less + padding
    RbNodeBase header;          // +0x08 (parent = root, left = leftmost, right = rightmost)
    std::uint64_t count;        // +0x28
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);
static_assert(sizeof(RbTree) == 0x30);

}  // namespace gt::avatar::b455
