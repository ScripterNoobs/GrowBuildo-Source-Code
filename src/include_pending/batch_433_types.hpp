// Types for batch gt-0434 (index 433): gt::lua::ClientLuaHost helpers and the
// red-black tree / deque routines next to it (0x140709ba0..0x14071287f).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// libstdc++ std::function<...> (0x20 bytes): _Any_data, _M_manager, _M_invoker.
struct StdFunction433 {
    void* functor[2];   // +0x00
    void* manager;      // +0x10  bool(*)(_Any_data&, const _Any_data&, _Manager_operation)
    void* invoker;      // +0x18
};
static_assert(offsetof(StdFunction433, manager) == 0x10);
static_assert(offsetof(StdFunction433, invoker) == 0x18);
static_assert(sizeof(StdFunction433) == 0x20);

// std::vector<T> (begin, end, end_of_storage).
struct Vec433 {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(sizeof(Vec433) == 0x18);

// std::_Rb_tree_node_base
struct RbNode433 {
    std::int32_t color;     // +0x00
    std::uint8_t unknown_04[4];
    RbNode433* parent;      // +0x08
    RbNode433* left;        // +0x10
    RbNode433* right;       // +0x18
};
static_assert(offsetof(RbNode433, left) == 0x10);
static_assert(offsetof(RbNode433, right) == 0x18);

// std::_Rb_tree<...> with an empty comparator: header at +0x08, node count +0x28.
struct RbTree433 {
    std::uint8_t unknown_00[8];  // comparator
    RbNode433 header;            // +0x08 (root = header.parent at +0x10,
                                 //        leftmost +0x18, rightmost +0x20)
    std::uint64_t count;         // +0x28
};
static_assert(offsetof(RbTree433, header) == 0x08);
static_assert(offsetof(RbTree433, count) == 0x28);

// std::pair<_Base_ptr, _Base_ptr>
struct RbPosPair433 {
    RbNode433* first;
    RbNode433* second;
};
static_assert(sizeof(RbPosPair433) == 0x10);

// std::pair<iterator, bool>
struct RbInsertResult433 {
    RbNode433* node;        // +0x00
    bool inserted;          // +0x08
};
static_assert(offsetof(RbInsertResult433, inserted) == 0x08);

// std::_Deque_base<T>::_Deque_impl with 0x200-byte node buffers.
struct DequeIter433 {
    void* cur;
    void* first;
    void* last;
    void** node;
};
struct Deque433 {
    void** map;             // +0x00
    std::uint64_t map_size; // +0x08
    DequeIter433 start;     // +0x10
    DequeIter433 finish;    // +0x30
};
static_assert(offsetof(Deque433, start) == 0x10);
static_assert(offsetof(Deque433, finish) == 0x30);
static_assert(sizeof(Deque433) == 0x50);

}  // namespace gt::lua_bridge
