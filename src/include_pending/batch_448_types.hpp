// Batch 448 (gt-0449) layouts. Pending; no owning subsystem header yet.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b448 {

// Point source read by 0x140769240 (and 0x1407a98f0 / 0x1407a9970):
// either a direct float[2] pointer or a buffer + byte offset read through
// 0x1407a7e70 (x at offset, y at offset + 4).
struct PointSource {
    float* direct;          // +0x00
    void* buffer;           // +0x08
    std::uint32_t offset;   // +0x10
};
static_assert(offsetof(PointSource, direct) == 0x00);
static_assert(offsetof(PointSource, buffer) == 0x08);
static_assert(offsetof(PointSource, offset) == 0x10);

using FnManager = bool (*)(void* dest, const void* src, int op);

// libstdc++ std::function layout
struct FnRaw {
    void* data[2];          // +0x00 _Any_data
    FnManager manager;      // +0x10
    void* invoker;          // +0x18
};
static_assert(offsetof(FnRaw, manager) == 0x10);
static_assert(offsetof(FnRaw, invoker) == 0x18);

}  // namespace gt::world::b448
