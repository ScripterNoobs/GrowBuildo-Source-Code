// batch_326_types.hpp - layouts used by src_pending/gt/dialogs/gt-0327.cpp
// (batch index 326, gt-0327, 0x1404f78c0 .. 0x140501240).
//
// Only local helper layouts; game objects are reached through GB_FIELD with
// the observed offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::dialogs::b326 {

// Two packed floats returned through a hidden result pointer by the entity
// position/size getters (sub_1405fa930, sub_1405faf30, sub_1402ade20).
struct Vec2f {
    float x;  // +0x0
    float y;  // +0x4
};
static_assert(offsetof(Vec2f, x) == 0x0);
static_assert(offsetof(Vec2f, y) == 0x4);
static_assert(sizeof(Vec2f) == 0x8);

}  // namespace gt::dialogs::b326
