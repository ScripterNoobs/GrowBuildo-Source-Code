// batch pr-0375 (index 374): Proton ShaderPipeline matrix-stack layout
// (upstream shared/Renderer/ShaderPipeline.cpp: g_sp.matrix[], g_sp.curMatrix).
// g_sp lives at 0x140dec480; code reaches it through the pointer at 0x140d04970.
#pragma once
#include <cstddef>
#include <cstdint>

namespace proton {

struct SPMat16_374 {
    float m[16];
};
static_assert(sizeof(SPMat16_374) == 0x40);

// stride 0x804 (imul r8,r8,0x804); stack[] 64-byte entries, depth after 32 entries.
struct SPMatrixStack_374 {
    SPMat16_374 stack[32];            // +0x000
    std::int32_t depth;               // +0x800
};
static_assert(offsetof(SPMatrixStack_374, depth) == 0x800);
static_assert(sizeof(SPMatrixStack_374) == 0x804);

struct SPState_374 {
    std::uint8_t unknown_0[4];        // +0x0000
    SPMatrixStack_374 matrix[2];      // +0x0004
    std::int32_t curMatrix;           // +0x100c
};
static_assert(offsetof(SPState_374, matrix) == 0x4);
static_assert(offsetof(SPState_374, curMatrix) == 0x100c);

}  // namespace proton
