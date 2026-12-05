// Batch gt-0448 (index 447): 0x140762840 .. 0x140762e0c, world / tiles / rendering.
// std::vector<DrawRecord34>::_M_realloc_append, two draw-record push lambdas and
// a parameter randomiser that pulls values from a std::function<float(float,float)>.
// Translated from rebuild-asm/text/chunks/140757f60.asm (lines 8549..8960),
// cross-checked with Hex-Rays.
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_447_types.hpp"

extern "C" {
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
void sub_140762840(gt::world::b447::DrawRecordVector* v, const gt::world::b447::DrawRecord34* x);
}

namespace gt::world {

using b447::DrawLambdaCaptures;
using b447::DrawRecord34;
using b447::DrawRecordVector;
using b447::FloatFloatFunction;
using b447::RandomizedParams18;

namespace {
// cvttss2si (out-of-range -> integer indefinite), as in the original.
inline std::int32_t cvtt32(float f) { return _mm_cvttss_si32(_mm_set_ss(f)); }
inline std::int64_t cvtt64(float f) { return _mm_cvttss_si64(_mm_set_ss(f)); }

inline void push_record(DrawRecordVector* v, const DrawRecord34* rec) {
    DrawRecord34* end = v->end;
    if (end == v->cap) {
        sub_140762840(v, rec);
    } else {
        std::memcpy(end, rec, sizeof(DrawRecord34));
        v->end = end + 1;
    }
}
}  // namespace

// std::vector<DrawRecord34>::_M_realloc_append(const DrawRecord34&)
void DrawRecordVector_ReallocAppend(DrawRecordVector* v, const DrawRecord34* x) {
    char* old_begin = reinterpret_cast<char*>(v->begin);
    std::int64_t old_bytes = reinterpret_cast<char*>(v->end) - old_begin;
    std::uint64_t count = static_cast<std::uint64_t>(old_bytes >> 2) * 0x4ec4ec4ec4ec4ec5ull;
    const std::uint64_t kMax = 0x276276276276276ull;
    if (count == kMax) sub_140b99a30(GB_GP(const char, 0x140ca509c));  // "vector::_M_realloc_append"
    std::uint64_t grow = count != 0 ? count : 1;
    std::uint64_t len = grow + count;
    if (len > kMax) len = kMax;
    std::uint64_t alloc_bytes = len * 0x34;
    char* nb = static_cast<char*>(sub_140af2030(alloc_bytes));
    std::memcpy(nb + old_bytes, x, sizeof(DrawRecord34));
    if (old_bytes != 0) std::memcpy(nb, old_begin, static_cast<std::uint64_t>(old_bytes));
    char* new_end = nb + old_bytes + 0x34;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - old_begin));
    v->begin = reinterpret_cast<DrawRecord34*>(nb);
    v->end = reinterpret_cast<DrawRecord34*>(new_end);
    v->cap = reinterpret_cast<DrawRecord34*>(nb + alloc_bytes);
}

// Lambda: push a record with type 2, w/h from the source scale.
void DrawLambda_PushRecord(const DrawLambdaCaptures* c, std::uint32_t a2, std::uint32_t a3,
                           std::uint32_t a4, float px, float py, std::uint32_t a7) {
    DrawRecord34 rec;
    rec.value_00 = a2;
    rec.value_04 = a3;
    rec.value_08 = a4;
    rec.value_1c = 2;
    rec.value_24 = 0;
    const float ox = *c->origin_x;
    const b447::DrawScaleSource* s = c->src;
    const float sx = s->scale_x_ac;
    const float sy = s->scale_y_b0;
    float x = ox + (px - ox) * sx;
    const float oy = *c->origin_y;
    float y0 = oy + (py - oy) * sy;
    x = x + *c->offset_x * sx;
    float y = (*c->offset_y + s->offset_94) * sy + y0;
    const float z = *c->zoom;
    x = x - *c->view_x;
    const float w = sx * z;
    const float h = sy * z;
    x = x * z;
    const float fx = static_cast<float>(cvtt32(x));
    y = y - *c->view_y;
    y = y * z;
    const float fy = static_cast<float>(cvtt32(y));
    rec.value_20 = a7;
    rec.x_0c = fx;
    rec.y_10 = fy;
    rec.w_14 = w;
    rec.h_18 = h;
    const float zz = z * 0.0f;
    rec.value_28 = zz;
    rec.value_2c = zz;
    rec.byte_30 = *c->flag;
    push_record(c->out, &rec);
}

// Lambda: push a record with explicit size factors, type and extra values.
void DrawLambda_PushRecordEx(const DrawLambdaCaptures* c, std::uint32_t a2, std::uint32_t a3,
                             std::uint32_t a4, float px, float py, float fw, float fh,
                             std::uint32_t a9, std::uint32_t a10, std::uint32_t a11, float a12,
                             float a13) {
    DrawRecord34 rec;
    rec.value_00 = a2;
    rec.value_04 = a3;
    rec.value_08 = a4;
    const float ox = *c->origin_x;
    const b447::DrawScaleSource* s = c->src;
    const float sx = s->scale_x_ac;
    const float sy = s->scale_y_b0;
    float x = ox + (px - ox) * sx;
    const float oy = *c->origin_y;
    float y0 = oy + (py - oy) * sy;
    x = x + *c->offset_x * sx;
    float w = sx * fw;
    float y = (*c->offset_y + s->offset_94) * sy;
    float h = sy * fh;
    y = y + y0;
    const float z = *c->zoom;
    x = x - *c->view_x;
    w = w * z;
    h = h * z;
    x = x * z;
    const float fx = static_cast<float>(cvtt32(x));
    y = y - *c->view_y;
    y = y * z;
    const float fy = static_cast<float>(cvtt32(y));
    rec.value_1c = a9;
    rec.value_20 = a10;
    rec.x_0c = fx;
    rec.y_10 = fy;
    rec.w_14 = w;
    rec.h_18 = h;
    rec.value_24 = a11;
    rec.byte_30 = *c->flag;
    rec.value_28 = a13 * z;
    rec.value_2c = z * a12;
    push_record(c->out, &rec);
}

namespace {
inline float call_fn(FloatFloatFunction* fn, const float* a, const float* b) {
    if (fn->manager == nullptr) sub_140b99cb0();
    return fn->invoker(fn, a, b);
}
}  // namespace

// Fill RandomizedParams18 from five draws of rng(lo, hi); the packed colour is
// also left in eax (zero-extended) like the original.
std::uint64_t RandomizeParams(RandomizedParams18* p, float x, float y, float z,
                              FloatFloatFunction* rng) {
    float lo = 0.1f, hi = 1.0f;
    p->scale_0c = call_fn(rng, &lo, &hi);
    float lo2 = 0.0f, hi2 = 1.0f;
    float r = call_fn(rng, &lo2, &hi2);
    float lo3 = 0.0f, hi3 = y / p->scale_0c;
    p->flag_10 = 0.5f > r;  // comiss + seta: false on NaN
    float r3 = call_fn(rng, &lo3, &hi3);
    const float zh = z * 0.5f;
    const float sc = p->scale_0c;
    float lo4 = 0.0f, hi4 = zh / sc;
    p->value_00 = x / sc + r3;
    p->value_04 = call_fn(rng, &lo4, &hi4);
    float lo5 = -0.05f, hi5 = -1.0f;
    p->value_08 = call_fn(rng, &lo5, &hi5);
    const float s = p->scale_0c;
    std::uint32_t c = static_cast<std::uint32_t>(cvtt64(13.0f * s));
    c = (c + 0xf2u) << 8;
    std::uint32_t g = static_cast<std::uint32_t>(cvtt64(40.0f * s));
    c = (c + g + 0xd7u) << 8;
    std::uint32_t b = static_cast<std::uint32_t>(cvtt64(s * 159.0f));
    c = (c + b) << 8;
    c = c + 0x60ffu;
    p->color_14 = c;
    return c;
}

}  // namespace gt::world

GB_HOOK(0x140762840, gt::world::DrawRecordVector_ReallocAppend)
GB_HOOK(0x140762940, gt::world::DrawLambda_PushRecord)
GB_HOOK(0x140762ab0, gt::world::DrawLambda_PushRecordEx)
GB_HOOK(0x140762c50, gt::world::RandomizeParams)
