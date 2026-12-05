// batch pr-0373 (index 372) - Proton engine: 4x4 float matrix product
// out = lhs * rhs (column-major, SSE packed; glm-style mat4 operator*).
// Upstream file not identifiable (LTO inlined), name kept generic.
// Each output column c = lhs[0]*rhs[c].x + lhs[1]*rhs[c].y + lhs[2]*rhs[c].z
// + lhs[3]*rhs[c].w, with the original's add order per column (asm checked).
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_372_types.hpp"

namespace proton {

// rcx = out (16-byte columns, unaligned movups), rdx = lhs, r8 = rhs.
void sub_1405e0e40(float* out, const float* lhs, const float* rhs) {
    const __m128 l0 = _mm_loadu_ps(lhs + 0);
    const __m128 l1 = _mm_loadu_ps(lhs + 4);
    const __m128 l2 = _mm_loadu_ps(lhs + 8);
    const __m128 l3 = _mm_loadu_ps(lhs + 12);

    // column 0: ((x*l0 + y*l1) + z*l2) + w*l3
    __m128 r = _mm_loadu_ps(rhs + 0);
    __m128 c0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r, r, 0x00), l0),
                           _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), l1));
    c0 = _mm_add_ps(c0, _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), l2));
    c0 = _mm_add_ps(c0, _mm_mul_ps(_mm_shuffle_ps(r, r, 0xff), l3));

    // column 1: ((y*l1 + x*l0) + z*l2) + w*l3
    r = _mm_loadu_ps(rhs + 4);
    __m128 c1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), l1),
                           _mm_mul_ps(_mm_shuffle_ps(r, r, 0x00), l0));
    c1 = _mm_add_ps(c1, _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), l2));
    c1 = _mm_add_ps(c1, _mm_mul_ps(_mm_shuffle_ps(r, r, 0xff), l3));

    // column 2: ((y*l1 + x*l0) + z*l2) + w*l3
    r = _mm_loadu_ps(rhs + 8);
    __m128 c2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), l1),
                           _mm_mul_ps(_mm_shuffle_ps(r, r, 0x00), l0));
    c2 = _mm_add_ps(c2, _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), l2));
    c2 = _mm_add_ps(c2, _mm_mul_ps(_mm_shuffle_ps(r, r, 0xff), l3));

    // rhs column 3 is loaded before the first three stores (aliasing order).
    r = _mm_loadu_ps(rhs + 12);
    _mm_storeu_ps(out + 0, c0);
    _mm_storeu_ps(out + 4, c1);
    _mm_storeu_ps(out + 8, c2);

    // column 3: w*l3 + ((l1*y + l0*x) + l2*z)
    __m128 c3 = _mm_add_ps(_mm_mul_ps(l1, _mm_shuffle_ps(r, r, 0x55)),
                           _mm_mul_ps(l0, _mm_shuffle_ps(r, r, 0x00)));
    c3 = _mm_add_ps(c3, _mm_mul_ps(l2, _mm_shuffle_ps(r, r, 0xaa)));
    c3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r, r, 0xff), l3), c3);
    _mm_storeu_ps(out + 12, c3);
}

}  // namespace proton

GB_HOOK(0x1405e0e40, proton::sub_1405e0e40)
