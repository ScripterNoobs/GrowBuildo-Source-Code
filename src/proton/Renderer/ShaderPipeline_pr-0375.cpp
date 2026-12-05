// batch pr-0375 (index 374) - Proton ShaderPipeline matrix stack
// (upstream shared/Renderer/ShaderPipeline.cpp): SP_PushMatrix, SP_LoadIdentity,
// and an LTO constprop clone of SP_Rotatef with axis (0,0,1).
// Asm checked for all three (Hex-Rays used the target of the 0x140d04970
// pointer directly; the binary loads the pointer).
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_374_types.hpp"

extern "C" {
void sub_1409e1690(float x, float* s, float* c);                 // sincosf
void sub_1405e0e40(float* out, const float* lhs, const float* rhs);  // MatMul
}

namespace proton {

static inline SPState_374* SP_State_374() {
    return GB_G(SPState_374*, 0x140d04970);
}

// 0x1405e17e0
void SP_PushMatrix() {
    SPState_374* const sp = SP_State_374();
    SPMatrixStack_374& s = sp->matrix[sp->curMatrix];
    const std::int32_t depth = s.depth;
    if (depth > 30) return;
    s.depth = depth + 1;  // stored before the copy (asm order)
    float* dst = s.stack[depth + 1].m;
    const float* src = s.stack[depth].m;
    _mm_storeu_ps(dst + 0, _mm_loadu_ps(src + 0));
    _mm_storeu_ps(dst + 4, _mm_loadu_ps(src + 4));
    _mm_storeu_ps(dst + 8, _mm_loadu_ps(src + 8));
    _mm_storeu_ps(dst + 12, _mm_loadu_ps(src + 12));
}

// 0x1405e1850
void SP_LoadIdentity() {
    SPState_374* const sp = SP_State_374();
    SPMatrixStack_374& s = sp->matrix[sp->curMatrix];
    float* m = s.stack[s.depth].m;
    // m[1..14] = 0 (three 16-byte stores + one 8-byte store), then the diagonal.
    const __m128 z = _mm_setzero_ps();
    _mm_storeu_ps(m + 1, z);
    _mm_storeu_ps(m + 5, z);
    _mm_storeu_ps(m + 9, z);
    *reinterpret_cast<std::uint64_t*>(m + 13) = 0;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

// 0x1405e18c0: SP_Rotatef(degrees, 0, 0, 1) constprop clone.
void SP_Rotatef_Z(float degrees) {
    float s, c;
    sub_1409e1690(degrees * 3.14159274f / 180.0f, &s, &c);
    const float ic = 1.0f - c;
    const float a = ic * 0.0f;  // x*x*ic etc. with x = y = 0
    const float b = 0.0f * s;   // y*s / x*s with x = y = 0

    SPMat16_374 r;
    r.m[0] = c + a;
    r.m[1] = s + a;
    r.m[2] = a - b;
    r.m[3] = 0.0f;
    r.m[4] = a - s;
    r.m[5] = c + a;
    r.m[6] = a + b;
    r.m[7] = 0.0f;
    r.m[8] = a + b;
    r.m[9] = a - b;
    r.m[10] = c + ic;
    r.m[11] = 0.0f;
    r.m[12] = 0.0f;
    r.m[13] = 0.0f;
    r.m[14] = 0.0f;
    r.m[15] = 1.0f;

    SPState_374* const sp = SP_State_374();
    SPMatrixStack_374& st = sp->matrix[sp->curMatrix];
    float* cur = st.stack[st.depth].m;
    sub_1405e0e40(cur, cur, r.m);
}

}  // namespace proton

GB_HOOK(0x1405e17e0, proton::SP_PushMatrix)
GB_HOOK(0x1405e1850, proton::SP_LoadIdentity)
GB_HOOK(0x1405e18c0, proton::SP_Rotatef_Z)
