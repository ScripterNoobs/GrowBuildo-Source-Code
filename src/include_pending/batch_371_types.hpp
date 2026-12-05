// batch_371_types.hpp - layouts for batch gt-0372 (index 371).
// The batch is Proton SDK code (shared/Renderer/RenderBatcher.cpp and
// shared/Renderer/SurfaceAnim.cpp); RTTI of the vtable at 0x140bf0998 is
// "13RenderBatcher".
//
// Surface fields used here (observed offsets, see also batch 363 notes):
//   +0x18 m_glTextureID (NO_TEXTURE_LOADED == 2000000000)
//   +0x1c m_texWidth  (raw texture width)   +0x20 m_texHeight
//   +0x24 m_originalWidth (GetWidth)        +0x28 m_originalHeight (GetHeight)
//   +0x34 m_blendingMode (2 == BLENDING_PREMULTIPLIED_ALPHA)
//   +0x50 m_textureLoaded.size()
// SurfaceAnim: +0x7c m_frameWidth (float), +0x80 m_frameHeight (float)
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>

namespace b371 {

// CL_Vec2f (8 bytes; has a user copy ctor in the original, so it is passed by
// pointer to a caller-made copy).
struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 8, "Vec2f");

// rtRectf / CL_Rectf: left, top, right, bottom (16 bytes, passed by pointer).
struct Rectf {
    float left;
    float top;
    float right;
    float bottom;
};
static_assert(sizeof(Rectf) == 16, "Rectf");

// BatchVert: CL_Vec3f vPos, CL_Vec2f vUv, CL_Vec3f vNormal, glColorBytes color.
struct BatchVert {
    float pos[3];
    float uv[2];
    float normal[3];
    std::uint8_t color[4];
};
static_assert(sizeof(BatchVert) == 36, "BatchVert stride (vector growth uses /36)");
static_assert(offsetof(BatchVert, uv) == 0x0c, "uv");
static_assert(offsetof(BatchVert, normal) == 0x14, "normal");
static_assert(offsetof(BatchVert, color) == 0x20, "color");

// RenderBatchEvent { Surface* m_pSurf; int m_vertCount; eType m_type; }
struct RenderBatchEvent {
    void* surf;
    std::int32_t vertCount;
    std::int32_t type;
};
static_assert(sizeof(RenderBatchEvent) == 16, "RenderBatchEvent (deque node = 512 bytes / 32)");

// libstdc++ std::deque iterator {cur, first, last, node}
struct DequeIter {
    RenderBatchEvent* cur;
    RenderBatchEvent* first;
    RenderBatchEvent* last;
    RenderBatchEvent** node;
};
static_assert(sizeof(DequeIter) == 0x20, "DequeIter");

// class RenderBatcher: vptr; Surface* m_pSurf; vector<BatchVert> m_verts;
// deque<RenderBatchEvent> m_batchEvents (libstdc++ layouts written out, the
// container code is inlined in the original and translated by hand).
struct RenderBatcher {
    void* vptr;
    void* m_pSurf;
    BatchVert* verts_begin;
    BatchVert* verts_end;
    BatchVert* verts_cap;
    RenderBatchEvent** ev_map;
    std::uint64_t ev_map_size;
    DequeIter ev_start;
    DequeIter ev_finish;
};
static_assert(offsetof(RenderBatcher, m_pSurf) == 0x08, "m_pSurf");
static_assert(offsetof(RenderBatcher, verts_begin) == 0x10, "m_verts");
static_assert(offsetof(RenderBatcher, verts_end) == 0x18, "m_verts end");
static_assert(offsetof(RenderBatcher, verts_cap) == 0x20, "m_verts cap");
static_assert(offsetof(RenderBatcher, ev_map) == 0x28, "deque map");
static_assert(offsetof(RenderBatcher, ev_map_size) == 0x30, "deque map size");
static_assert(offsetof(RenderBatcher, ev_start) == 0x38, "deque start");
static_assert(offsetof(RenderBatcher, ev_finish) == 0x58, "deque finish");
static_assert(sizeof(RenderBatcher) == 0x78, "RenderBatcher");

// Surface / SurfaceAnim field accessors (opaque objects owned by original code).
inline std::int32_t& SurfGlTextureId(void* s) { return GB_FIELD(std::int32_t, s, 0x18); }
inline std::int32_t& SurfTexWidth(void* s) { return GB_FIELD(std::int32_t, s, 0x1c); }
inline std::int32_t& SurfTexHeight(void* s) { return GB_FIELD(std::int32_t, s, 0x20); }
inline std::int32_t& SurfWidth(void* s) { return GB_FIELD(std::int32_t, s, 0x24); }
inline std::int32_t& SurfHeight(void* s) { return GB_FIELD(std::int32_t, s, 0x28); }
inline std::int32_t& SurfBlendingMode(void* s) { return GB_FIELD(std::int32_t, s, 0x34); }
inline std::uint64_t& SurfTextureLoadedSize(void* s) { return GB_FIELD(std::uint64_t, s, 0x50); }
inline float& AnimFrameWidth(void* s) { return GB_FIELD(float, s, 0x7c); }
inline float& AnimFrameHeight(void* s) { return GB_FIELD(float, s, 0x80); }

}  // namespace b371
