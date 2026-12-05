// batch pr-0368 (index 367): ShaderPipeline variant slot layout.
#pragma once
#include <cstddef>
#include <cstdint>

namespace proton {

// One per shader variant, array at (*0x140d04970) + 0x10c8, stride 0x28
// (lea rax,[rbx+rbx*4]; lea rbx,[rbp+rax*8]). Filled by sub_1405d9e00.
struct ShaderPipelineVariant {
    std::uint32_t program;            // +0x00
    std::int32_t loc_uProj;           // +0x04
    std::int32_t loc_uMV;             // +0x08
    std::int32_t loc_uColor;          // +0x0c
    std::int32_t loc_uClipPlane;      // +0x10
    std::int32_t loc_uNormalMat;      // +0x14
    std::int32_t loc_uLightPosEye;    // +0x18
    std::int32_t loc_uLightAmbient;   // +0x1c
    std::int32_t loc_uLightDiffuse;   // +0x20
    std::int32_t loc_uColorMaterial;  // +0x24
};
static_assert(sizeof(ShaderPipelineVariant) == 0x28);
static_assert(offsetof(ShaderPipelineVariant, program) == 0x00);
static_assert(offsetof(ShaderPipelineVariant, loc_uProj) == 0x04);
static_assert(offsetof(ShaderPipelineVariant, loc_uColorMaterial) == 0x24);

}  // namespace proton
