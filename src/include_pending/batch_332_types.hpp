// Types used by batch gt-0333 (index 332), pre-conversion pass.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar::b332 {

// std::_Any_data (16 bytes of local functor storage of a std::function).
struct AnyData {
    void* w0;
    void* w1;
};
static_assert(offsetof(AnyData, w1) == 0x8);
static_assert(sizeof(AnyData) == 0x10);

// std::function<...> object: _Any_data + _M_manager + _M_invoker.
struct StdFunction {
    AnyData functor;
    void* manager;  // +0x10
    void* invoker;  // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// Heap functor of the 7-argument forwarding lambda (invoker 0x140527e30):
// [0] wrapped std::function*, [1] counter bumped for id 0x22, [2] counter for id 0x23.
struct ForwardFunctor {
    StdFunction* target;
    std::int32_t* counter_22;
    std::int32_t* counter_23;
};
static_assert(offsetof(ForwardFunctor, counter_22) == 0x8);
static_assert(offsetof(ForwardFunctor, counter_23) == 0x10);

// Result written by the invoker at 0x140527a30 through the hidden result
// pointer (only bytes 0..5 are written).
struct TileInfo6 {
    std::uint32_t value_0;
    std::uint8_t byte_4;
    std::uint8_t byte_5;
};
static_assert(offsetof(TileInfo6, byte_4) == 0x4);
static_assert(offsetof(TileInfo6, byte_5) == 0x5);

}  // namespace gt::avatar::b332
