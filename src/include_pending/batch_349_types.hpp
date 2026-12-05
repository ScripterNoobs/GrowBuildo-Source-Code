// batch 349 (gt-0350) types - native Lua dialog rendering (0x140584610, 0x140585030).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::dialogs::b349 {

// Closure of the image-release lambda at 0x140585030: {owner, weak ctrl, record index}.
struct DialogRecordClosure {
    std::uint8_t* owner;  // +0x00 dialog render component (records vector at +0x200, stride 0xb0)
    std::uint8_t* ctrl;   // +0x08 weak_ptr control block
    std::uint64_t index;  // +0x10
};
static_assert(offsetof(DialogRecordClosure, owner) == 0x00);
static_assert(offsetof(DialogRecordClosure, ctrl) == 0x08);
static_assert(offsetof(DialogRecordClosure, index) == 0x10);

// Context block handed to the item renderer 0x140582870 (built on the stack at rsp+0xd0).
struct DialogDrawContext {
    void* self;          // +0x00 component
    void* layout;        // +0x08 component+0xf8
    double* scale;       // +0x10
    float* opacity;      // +0x18
    std::uint32_t* dt;   // +0x20 tick delta (tick - component+0x218)
    void* origin2;       // +0x28 vec2 from 0x1405fa930
    void* pos;           // +0x30 vec2 position
    std::uint64_t* tick; // +0x38
};
static_assert(offsetof(DialogDrawContext, tick) == 0x38);
static_assert(sizeof(DialogDrawContext) == 0x40);

}  // namespace gt::dialogs::b349
