// gt/types_enet.hpp - layouts observed by the "ENet / packet handling" batches.
// Owner: src/gt/enet/gt-0006.cpp.  Append-only; never redefine elsewhere.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::enet {

// std::__cxx11::basic_string<char> (GCC libstdc++ layout) viewed as raw
// storage, so that the original out-of-line members can be called on it.
struct RawString {
    char* p;               // +0x00
    std::uint64_t n;       // +0x08
    union {
        char buf[16];      // +0x10 SSO buffer
        std::uint64_t cap; // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(RawString, p) == 0x0);
static_assert(offsetof(RawString, n) == 0x8);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// std::function<...> (libstdc++): _Any_data, _M_manager, _M_invoker.
// Manager op 3 == __destroy_functor.
using StdFunctionManager = bool (*)(void* dest, const void* src, int op);
struct RawStdFunction {
    std::uint64_t storage[2];     // +0x00 _Any_data
    StdFunctionManager manager;   // +0x10
    void* invoker;                // +0x18
};
static_assert(offsetof(RawStdFunction, manager) == 0x10);
static_assert(offsetof(RawStdFunction, invoker) == 0x18);
static_assert(sizeof(RawStdFunction) == 0x20);

// boost::detail::sp_counted_base: vtable, use_count, weak_count.
struct SpCountedBase {
    void** vtable;               // +0x00 (slot 1 = deleting dtor, slot 3 = destroy)
    std::int32_t use_count;      // +0x08
    std::int32_t weak_count;     // +0x0c
};
static_assert(offsetof(SpCountedBase, weak_count) == 0xc);

// boost::signals2 tracked-object variant element (24 bytes): which_ at +0
// (negative = backup index), alternatives 0/1 are weak_ptr (count at +0x10),
// alternative 2 is foreign_void_weak_ptr (impl pointer at +0x8).
struct SlotTrackedVariant {
    std::int32_t which;          // +0x00
    std::uint8_t unknown_4[4];
    void* foreign_impl;          // +0x08 (alternative 2)
    SpCountedBase* weak_count_p; // +0x10 (alternatives 0/1)
};
static_assert(offsetof(SlotTrackedVariant, foreign_impl) == 0x8);
static_assert(offsetof(SlotTrackedVariant, weak_count_p) == 0x10);
static_assert(sizeof(SlotTrackedVariant) == 0x18);

// boost::signals2::slot<...>: slot_base::_tracked_objects (vector) followed by
// a boost::function (vtable pointer with bit 0 = trivial, functor storage).
struct Signals2Slot {
    SlotTrackedVariant* tracked_begin;  // +0x00
    SlotTrackedVariant* tracked_end;    // +0x08
    SlotTrackedVariant* tracked_cap;    // +0x10
    std::uintptr_t function_vtable;     // +0x18 boost::function vtable (| 1 = trivial)
    std::uint8_t function_storage[24];  // +0x20
};
static_assert(offsetof(Signals2Slot, function_vtable) == 0x18);
static_assert(offsetof(Signals2Slot, function_storage) == 0x20);

}  // namespace gt::enet
