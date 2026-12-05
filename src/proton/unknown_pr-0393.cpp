// Batch pr-0393 (batch index 392): Proton math helpers (ClanLib CL_Vec2f / CL_Mat4f,
// upstream file not identifiable after LTO).
//
//   0x140616260  CL_Vec2f length:  sqrt(x*x + y*y)
//   0x1406162c0  CL_Mat4f in-place multiply (this = this * other, SSE rows)
//   0x1406163e0  CL_Mat4f rotation about the z axis (hidden result pointer)
//   0x1406164c0  4x4 transform of a CL_Vec3f with perspective divide
//
// Translated from the disassembly (rebuild-asm chunk 14060bdd0.asm, lines 9028..9267);
// Hex-Rays used as a hint only (mis-rendered stack arguments for 0x1406164c0).
// Floating-point operation order and the memory read/write order (the output may
// alias the input) follow the binary exactly.
#include <cstdint>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_392_types.hpp"

extern "C" {
void sub_1409e1690(float x, float* s, float* c);   // sincosf
}

namespace proton {

// 0x140616260: sqrtss(x*x + y*y)  (mulss y,y; mulss x,x; addss x,y)
float Vec2Length_140616260(float x, float y) {
    float yy = y * y;
    float xx = x * x;
    return __builtin_sqrtf(xx + yy);
}

// 0x1406162c0: rows of *self are replaced by linear combinations of the old rows,
// coefficients taken from other (row-major 4x4).
void Mat4Multiply_1406162c0(Mat4Raw392* self, const Mat4Raw392* other) {
    __m128 b = _mm_loadu_ps(&self->m[4]);    // xmm7
    __m128 a = _mm_loadu_ps(&self->m[0]);    // xmm6
    const float* o = other->m;
    __m128 c = _mm_loadu_ps(&self->m[8]);    // xmm5
    __m128 d = _mm_loadu_ps(&self->m[12]);   // xmm4

    __m128 r0 = _mm_mul_ps(_mm_set1_ps(o[0]), a);
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_set1_ps(o[1]), b));
    __m128 r1 = _mm_mul_ps(_mm_set1_ps(o[5]), b);
    __m128 r2 = _mm_mul_ps(_mm_set1_ps(o[9]), b);
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_set1_ps(o[2]), c));
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_set1_ps(o[3]), d));
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_set1_ps(o[4]), a));
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_set1_ps(o[6]), c));
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_set1_ps(o[7]), d));
    r2 = _mm_add_ps(r2, _mm_mul_ps(_mm_set1_ps(o[8]), a));
    r2 = _mm_add_ps(r2, _mm_mul_ps(_mm_set1_ps(o[10]), c));
    r2 = _mm_add_ps(r2, _mm_mul_ps(_mm_set1_ps(o[11]), d));
    __m128 r3 = _mm_mul_ps(_mm_set1_ps(o[13]), b);
    r3 = _mm_add_ps(r3, _mm_mul_ps(a, _mm_set1_ps(o[12])));
    r3 = _mm_add_ps(r3, _mm_mul_ps(c, _mm_set1_ps(o[14])));
    float o15 = o[15];
    _mm_storeu_ps(&self->m[0], r0);
    _mm_storeu_ps(&self->m[4], r1);
    r3 = _mm_add_ps(r3, _mm_mul_ps(d, _mm_set1_ps(o15)));
    _mm_storeu_ps(&self->m[8], r2);
    _mm_storeu_ps(&self->m[12], r3);
}

// 0x1406163e0: rotation matrix around (0,0,1) by *angle (radians).
Mat4Raw392* Mat4RotateZ_1406163e0(Mat4Raw392* out, const float* angle) {
    for (int i = 0; i < 16; ++i) out->m[i] = 0.0f;
    float s, c;
    sub_1409e1690(*angle, &s, &c);
    const float one = GB_G(float, 0x140c917c0);
    out->m[15] = one;
    float t = one - c;
    float t0 = t * 0.0f;
    float q = 0.0f * s;
    out->m[10] = c + t;
    float c0 = c + t0;
    out->m[5] = c0;
    out->m[4] = t0 - s;
    float s0 = s + t0;
    float m2 = t0 - q;
    out->m[0] = c0;
    out->m[1] = s0;
    out->m[2] = m2;
    float m6 = t0 + q;
    out->m[6] = m6;
    out->m[8] = m6;
    out->m[9] = m2;
    return out;
}

// 0x1406164c0: out = M * (v,1) with M passed as 16 floats (row-major columns
// m0..m15), then divided by w when w != 0 (NaN counts as != 0).
Vec3Raw392* Mat4TransformVec3_1406164c0(Vec3Raw392* out, float m0, float m1, float m2, float m3,
                                        float m4, float m5, float m6, float m7, float m8,
                                        float m9, float m10, float m11, float m12, float m13,
                                        float m14, float m15, const float* v) {
    float* o = &out->x;
    o[0] = 0.0f;
    o[1] = 0.0f;
    float vx1 = v[0];
    float a = m0 * vx1;
    float vy = v[1];
    float x = (((m4 * vy) + a) + m8 * 0.0f) + m12;
    o[0] = x;
    float vx2 = v[0];
    float y = (((vy * m5) + (m1 * vx2)) + m9 * 0.0f) + m13;
    o[1] = y;
    float vy3 = v[1];
    float z = (((m2 * vx2) + (m6 * vy3)) + m10 * 0.0f) + m14;
    float wp = (vx2 * m3) + (vy3 * m7);
    o[2] = z;
    float w = (wp + (m11 * v[2])) + m15;
    if (w != 0.0f) {
        float zw = z / w;
        float xw = x / w;
        float yw = y / w;
        o[2] = zw;
        o[0] = xw;
        o[1] = yw;
    }
    return out;
}

}  // namespace proton

GB_HOOK(0x140616260, proton::Vec2Length_140616260)
GB_HOOK(0x1406162c0, proton::Mat4Multiply_1406162c0)
GB_HOOK(0x1406163e0, proton::Mat4RotateZ_1406163e0)
GB_HOOK(0x1406164c0, proton::Mat4TransformVec3_1406164c0)
