// batch_376_types.hpp - layouts for batch pr-0377 (work/batches.json index 376).
//
// RTShader (custom GLSL shader object; strings "RTShader: link failed: %s",
// "RTShader: relink after the GL context rebuild failed, ..."). Instances are
// registered in the function-local static std::vector<RTShader*> at
// 0x140dedd80 (guard 0x140dedd98, reached through refptrs 0x140d093b0 /
// 0x140d04860).
//
// GL state block (GLES fixed-function emulation, object 0x140dec480 reached
// through the refptr at 0x140d04970) - only byte offsets are used here:
//   +0x0001 u8   "GL2 unavailable"
//   +0x0004 float[..][16]  modelview stack, depth (int) at +0x804
//   +0x0808 float[..][16]  projection stack, depth (int) at +0x1008
//   +0x1010 float[4]  current color (rtColor4f)
//   +0x1024 vertex array      {int size; uint type; int stride; void* ptr}
//   +0x1038 u8 texcoord array enabled, +0x103c texcoord array {size,type,stride,ptr}
//   +0x1050 u8 color array enabled,    +0x1054 color array {size,type,stride,ptr}
//   +0x1068 u8 normal array enabled,   +0x1070 normal array {type,stride,ptr}
//   +0x1080 u8 texture enabled, +0x1081 u8 clip plane enabled, +0x1084 float[4] clip plane
//   +0x1094 u8 lighting enabled, +0x1095 u8 light0 enabled, +0x1096 u8 color material
//   +0x1098 float[4] light position (eye), +0x10a8 ambient, +0x10b8 diffuse
//   +0x10c8 ShaderVariant[16] (40 bytes each)
//   +0x1348 u32 current program, +0x1368 RTShader* active custom shader
#pragma once
#include <cstddef>
#include <cstdint>

namespace b376 {

// One uniform slot of an RTShader (stride 0x48, 16 slots at +0x68).
struct RTShaderUniform {
    char name[0x30];
    std::int32_t location;  // +0x30
    std::int32_t type;      // +0x34  (1 == single float)
    float value[4];         // +0x38
};
static_assert(offsetof(RTShaderUniform, location) == 0x30, "loc");
static_assert(offsetof(RTShaderUniform, type) == 0x34, "type");
static_assert(offsetof(RTShaderUniform, value) == 0x38, "value");
static_assert(sizeof(RTShaderUniform) == 0x48, "uniform stride");

struct RTShader {
    std::uint32_t program;        // +0x00
    std::int32_t loc_uProj;       // +0x04
    std::int32_t loc_uMV;         // +0x08
    std::int32_t loc_uColor;      // +0x0c
    std::uint8_t unknown_10[0x18];
    char* vertexSrc;              // +0x28 std::string data
    std::uint64_t vertexSrcLen;   // +0x30
    std::uint8_t unknown_38[0x10];
    char* fragmentSrc;            // +0x48 std::string data
    std::uint64_t fragmentSrcLen; // +0x50
    std::uint8_t unknown_58[0x10];
    RTShaderUniform uniforms[16]; // +0x68
    std::int32_t uniformCount;    // +0x4e8
};
static_assert(offsetof(RTShader, vertexSrc) == 0x28, "vs");
static_assert(offsetof(RTShader, vertexSrcLen) == 0x30, "vs len");
static_assert(offsetof(RTShader, fragmentSrc) == 0x48, "fs");
static_assert(offsetof(RTShader, fragmentSrcLen) == 0x50, "fs len");
static_assert(offsetof(RTShader, uniforms) == 0x68, "uniforms");
static_assert(offsetof(RTShader, uniformCount) == 0x4e8, "count");

// libstdc++ std::vector<RTShader*>
struct RTShaderVec {
    RTShader** begin;
    RTShader** end;
    RTShader** cap;
};
static_assert(sizeof(RTShaderVec) == 0x18, "vector");

// Per-variant compiled program in the GL state block (+0x10c8 + variant*40).
struct ShaderVariant {
    std::uint32_t program;          // +0x00
    std::int32_t loc_uProj;         // +0x04
    std::int32_t loc_uMV;           // +0x08
    std::int32_t loc_uColor;        // +0x0c
    std::int32_t loc_uClipPlane;    // +0x10
    std::int32_t loc_uNormalMat;    // +0x14
    std::int32_t loc_uLightPosEye;  // +0x18
    std::int32_t loc_uLightAmbient; // +0x1c
    std::int32_t loc_uLightDiffuse; // +0x20
    std::int32_t loc_uColorMaterial;// +0x24
};
static_assert(sizeof(ShaderVariant) == 40, "variant stride");
static_assert(offsetof(ShaderVariant, loc_uColorMaterial) == 0x24, "colmat");

// Proton RenderBatcher pieces (shared/Renderer/RenderBatcher.h).
struct BatchVert {
    float pos[3];
    float uv[2];
    float normal[3];
    std::uint8_t color[4];
};
static_assert(sizeof(BatchVert) == 36, "BatchVert");
static_assert(offsetof(BatchVert, color) == 0x20, "color");

struct RenderBatchEvent {
    std::uint8_t* surf;      // Surface*
    std::int32_t vertCount;
    std::int32_t type;
};
static_assert(sizeof(RenderBatchEvent) == 16, "event");

struct DequeIter {
    RenderBatchEvent* cur;
    RenderBatchEvent* first;
    RenderBatchEvent* last;
    RenderBatchEvent** node;
};

struct RenderBatcher {
    void* vptr;
    void* m_pSurf;
    BatchVert* verts_begin;   // +0x10
    BatchVert* verts_end;     // +0x18
    BatchVert* verts_cap;     // +0x20
    RenderBatchEvent** ev_map;// +0x28
    std::uint64_t ev_map_size;// +0x30
    DequeIter ev_start;       // +0x38
    DequeIter ev_finish;      // +0x58
};
static_assert(offsetof(RenderBatcher, verts_begin) == 0x10, "verts");
static_assert(offsetof(RenderBatcher, ev_start) == 0x38, "start");
static_assert(offsetof(RenderBatcher, ev_finish) == 0x58, "finish");

// Surface fields read by the inlined RemoveBlendingMode.
constexpr std::size_t kSurface_flag_2c = 0x2c;       // u8
constexpr std::size_t kSurface_BlendingMode = 0x34;  // int

}  // namespace b376
