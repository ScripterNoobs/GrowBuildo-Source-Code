// Types used by batch gt-0464 (index 463), pending merge into include/gt/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world {

// libstdc++ std::function<...> raw layout (0x20 bytes) as built on the stack
// by 0x1407a9ab0: _Any_data storage +0x00, _M_manager +0x10, _M_invoker +0x18.
struct B463StdFunction {
    void* storage[2];
    void* manager;  // +0x10, null when empty
    void* invoker;  // +0x18
};
static_assert(offsetof(B463StdFunction, manager) == 0x10);
static_assert(offsetof(B463StdFunction, invoker) == 0x18);
static_assert(sizeof(B463StdFunction) == 0x20);

}  // namespace gt::world

namespace gt::avatar {

// "Pet launch point" reference read by 0x1407a98f0 / 0x1407a9970 / 0x1407a9dc0:
// either a direct pointer to two u32 words, or an emitter + field offset.
struct PetLaunchPointRef {
    std::uint32_t* storage;  // +0x00
    char* emitter;           // +0x08, preferred when non-null
    std::uint32_t field;     // +0x10, emitter field offset
};
static_assert(offsetof(PetLaunchPointRef, storage) == 0x0);
static_assert(offsetof(PetLaunchPointRef, emitter) == 0x8);
static_assert(offsetof(PetLaunchPointRef, field) == 0x10);

}  // namespace gt::avatar
