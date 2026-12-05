// Types used by batch gt-0485 (index 484), pending merge into include/gt/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::adventure {

// libstdc++ std::function<...> raw layout (0x20 bytes).
struct PbStdFunction {
    std::uint8_t storage[0x10];
    void* manager;  // +0x10, null when empty
    void* invoker;  // +0x18
};
static_assert(offsetof(PbStdFunction, manager) == 0x10);
static_assert(offsetof(PbStdFunction, invoker) == 0x18);
static_assert(sizeof(PbStdFunction) == 0x20);

// Two packed floats returned in rax.
struct PbVec2f {
    float x;
    float y;
};
static_assert(sizeof(PbVec2f) == 8);

// Four floats returned through a hidden result pointer.
struct PbRect4f {
    float v[4];
};
static_assert(sizeof(PbRect4f) == 16);

}  // namespace gt::adventure
