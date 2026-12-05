// Batch gt-0526 (index 525): batch-local layouts (pending; importer merges).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString
#include <gt/types_options.hpp>    // gt::RbNodeBase

namespace gt::b525 {

// layout: std::function (GCC): +0x00 functor storage, +0x10 _M_manager
// (dst, src, op; op 3 == __destroy_functor), +0x18 _M_invoker.
using FnManager = bool (*)(void* dst, const void* src, int op) noexcept;
using FnInvokeBool = bool (*)(const void* functor);
struct StdFunction {
    void* storage[2];      // +0x00
    FnManager manager;     // +0x10
    void* invoker;         // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// layout: node of the std::map<std::uint64_t, Scope> at scope-registry +0x758
// (allocation size 0x70 proven by operator new(0x70) in 0x1408fde90).
struct ScopeNode {
    gt::RbNodeBase base;           // +0x00
    std::uint64_t key;             // +0x20 scope id
    std::uint64_t parent;          // +0x28 parent scope id (0 = root)
    StdFunction alive;             // +0x30 std::function<bool()>
    std::uint8_t flag_50;          // +0x50
    std::uint8_t unknown_51[7];
    std::uint64_t first_child_58;  // +0x58
    std::uint64_t prev_sibling_60; // +0x60
    std::uint64_t next_sibling_68; // +0x68
};
static_assert(offsetof(ScopeNode, key) == 0x20);
static_assert(offsetof(ScopeNode, parent) == 0x28);
static_assert(offsetof(ScopeNode, alive) == 0x30);
static_assert(offsetof(ScopeNode, flag_50) == 0x50);
static_assert(offsetof(ScopeNode, first_child_58) == 0x58);
static_assert(offsetof(ScopeNode, prev_sibling_60) == 0x60);
static_assert(offsetof(ScopeNode, next_sibling_68) == 0x68);
static_assert(sizeof(ScopeNode) == 0x70);

// layout: button record pushed into the store purchase-dialog layout's
// std::vector at +0x1c0 by 0x1408fe580 (vector push_back 0x1408f8270).
struct StoreButton {
    gt::inventory::CxxString name;   // +0x00 action name ("cancel", "OnStoreBuyConfirm", ...)
    gt::inventory::CxxString label;  // +0x20 caption
    double x;                        // +0x40
    double y;                        // +0x48
    double w;                        // +0x50
    double h;                        // +0x58
    double value_60;                 // +0x60 (copied from popup +0x130.. +0x148)
    std::uint8_t flag_68;            // +0x68
    std::uint8_t flag_69;            // +0x69
    std::uint8_t flag_6a;            // +0x6a
    std::uint8_t unknown_6b;         // +0x6b
    std::int32_t value_6c;           // +0x6c
};
static_assert(offsetof(StoreButton, label) == 0x20);
static_assert(offsetof(StoreButton, x) == 0x40);
static_assert(offsetof(StoreButton, w) == 0x50);
static_assert(offsetof(StoreButton, value_60) == 0x60);
static_assert(offsetof(StoreButton, flag_68) == 0x68);
static_assert(offsetof(StoreButton, flag_6a) == 0x6a);
static_assert(offsetof(StoreButton, value_6c) == 0x6c);
static_assert(sizeof(StoreButton) == 0x70);

}  // namespace gt::b525
