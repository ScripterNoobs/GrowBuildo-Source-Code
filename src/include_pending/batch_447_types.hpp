// Batch 447 (gt-0448) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b447 {

// 52-byte (0x34) draw record pushed into a std::vector by the
// world/tiles rendering lambdas 0x140762940 / 0x140762ab0
// (element stride 0x34 from the vector arithmetic in 0x140762840).
struct DrawRecord34 {
    std::uint32_t value_00;         // +0x00
    std::uint32_t value_04;         // +0x04
    std::uint32_t value_08;         // +0x08
    float x_0c;                     // +0x0c (truncated to int, back to float)
    float y_10;                     // +0x10 (truncated to int, back to float)
    float w_14;                     // +0x14
    float h_18;                     // +0x18
    std::uint32_t value_1c;         // +0x1c
    std::uint32_t value_20;         // +0x20
    std::uint32_t value_24;         // +0x24
    float value_28;                 // +0x28
    float value_2c;                 // +0x2c
    std::uint8_t byte_30;           // +0x30
    std::uint8_t unknown_31[3];     // copied as a dword (stack garbage in the original)
};
static_assert(offsetof(DrawRecord34, value_04) == 0x04);
static_assert(offsetof(DrawRecord34, value_08) == 0x08);
static_assert(offsetof(DrawRecord34, x_0c) == 0x0c);
static_assert(offsetof(DrawRecord34, y_10) == 0x10);
static_assert(offsetof(DrawRecord34, w_14) == 0x14);
static_assert(offsetof(DrawRecord34, h_18) == 0x18);
static_assert(offsetof(DrawRecord34, value_1c) == 0x1c);
static_assert(offsetof(DrawRecord34, value_20) == 0x20);
static_assert(offsetof(DrawRecord34, value_24) == 0x24);
static_assert(offsetof(DrawRecord34, value_28) == 0x28);
static_assert(offsetof(DrawRecord34, value_2c) == 0x2c);
static_assert(offsetof(DrawRecord34, byte_30) == 0x30);
static_assert(sizeof(DrawRecord34) == 0x34);

// Raw libstdc++ std::vector<DrawRecord34>.
struct DrawRecordVector {
    DrawRecord34* begin;            // +0x00
    DrawRecord34* end;              // +0x08
    DrawRecord34* cap;              // +0x10
};
static_assert(offsetof(DrawRecordVector, end) == 0x08);
static_assert(offsetof(DrawRecordVector, cap) == 0x10);

// Object whose scale floats the lambdas read (+0x94, +0xac, +0xb0).
struct DrawScaleSource {
    std::uint8_t unknown_0[0x94];
    float offset_94;                // +0x94
    std::uint8_t unknown_98[0x14];
    float scale_x_ac;               // +0xac
    float scale_y_b0;               // +0xb0
};
static_assert(offsetof(DrawScaleSource, offset_94) == 0x94);
static_assert(offsetof(DrawScaleSource, scale_x_ac) == 0xac);
static_assert(offsetof(DrawScaleSource, scale_y_b0) == 0xb0);

// Lambda capture block (all captures by reference) of 0x140762940/0x140762ab0.
struct DrawLambdaCaptures {
    const float* origin_x;          // +0x00
    const DrawScaleSource* src;     // +0x08
    const float* origin_y;          // +0x10
    const float* offset_x;          // +0x18
    const float* offset_y;          // +0x20
    DrawRecordVector* out;          // +0x28
    const float* view_x;            // +0x30
    const float* zoom;              // +0x38
    const float* view_y;            // +0x40
    const std::uint8_t* flag;       // +0x48
};
static_assert(offsetof(DrawLambdaCaptures, src) == 0x08);
static_assert(offsetof(DrawLambdaCaptures, origin_y) == 0x10);
static_assert(offsetof(DrawLambdaCaptures, offset_x) == 0x18);
static_assert(offsetof(DrawLambdaCaptures, offset_y) == 0x20);
static_assert(offsetof(DrawLambdaCaptures, out) == 0x28);
static_assert(offsetof(DrawLambdaCaptures, view_x) == 0x30);
static_assert(offsetof(DrawLambdaCaptures, zoom) == 0x38);
static_assert(offsetof(DrawLambdaCaptures, view_y) == 0x40);
static_assert(offsetof(DrawLambdaCaptures, flag) == 0x48);

// Raw libstdc++ std::function<float(float, float)>.
struct FloatFloatFunction {
    std::uint8_t any_data[16];      // +0x00 _Any_data
    void* manager;                  // +0x10
    float (*invoker)(const void* functor, const float* a, const float* b);  // +0x18
};
static_assert(offsetof(FloatFloatFunction, manager) == 0x10);
static_assert(offsetof(FloatFloatFunction, invoker) == 0x18);

// Object filled by 0x140762c50.
struct RandomizedParams18 {
    float value_00;                 // +0x00
    float value_04;                 // +0x04
    float value_08;                 // +0x08
    float scale_0c;                 // +0x0c
    std::uint8_t flag_10;           // +0x10
    std::uint8_t unknown_11[3];
    std::uint32_t color_14;         // +0x14
};
static_assert(offsetof(RandomizedParams18, value_04) == 0x04);
static_assert(offsetof(RandomizedParams18, value_08) == 0x08);
static_assert(offsetof(RandomizedParams18, scale_0c) == 0x0c);
static_assert(offsetof(RandomizedParams18, flag_10) == 0x10);
static_assert(offsetof(RandomizedParams18, color_14) == 0x14);

}  // namespace gt::world::b447
