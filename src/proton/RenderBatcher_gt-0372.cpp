// Batch gt-0372 (index 371): Proton SDK shared/Renderer/RenderBatcher.cpp.
//   0x1405df550  RenderBatcher::RenderBatcher()
//   0x1405df650  RenderBatcher::BlitEx(Surface*, rtRectf dst, rtRectf src, unsigned rgba)
// RTTI: vtable 0x140bf0998 ("13RenderBatcher"), reached through the .refptr at
// 0x140d07e40 exactly like the original (mov rax,[refptr]; add rax,0x10).
// The std::vector<BatchVert> / std::deque<RenderBatchEvent> member code is
// inlined in the original; it is translated by hand here because the
// out-of-line libstdc++ helpers it would otherwise need (e.g.
// std::__throw_length_error by name) are bound by VA instead.
#include <bit>
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_371_types.hpp"

extern "C" {
std::uint8_t* sub_140008d50();                       // GetBaseApp()
void* sub_140af2030(std::uint64_t size);             // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);     // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);   // std::__throw_length_error
void* sub_1400b4220(std::uint64_t n);                // deque _M_allocate_map(n): new(n*8)
void* memmove(void* dst, const void* src, std::size_t n);
}

namespace proton {

using b371::BatchVert;
using b371::Rectf;
using b371::RenderBatchEvent;
using b371::RenderBatcher;

// 0x1405df550  RenderBatcher::RenderBatcher()
void RenderBatcher_RenderBatcher(RenderBatcher* self) {
    self->vptr = GB_G(std::uint8_t*, 0x140d07e40) + 0x10;
    // m_pSurf (+0x08) is left untouched by the original constructor.
    self->verts_begin = nullptr;  // vector<BatchVert> m_verts
    self->verts_end = nullptr;
    self->verts_cap = nullptr;
    self->ev_map = nullptr;  // deque<RenderBatchEvent> m_batchEvents: zeroed impl
    self->ev_map_size = 8;
    self->ev_start = {nullptr, nullptr, nullptr, nullptr};
    self->ev_finish = {nullptr, nullptr, nullptr, nullptr};
    // _M_initialize_map(0): map of 8 slots, one node at slot (8 - 1) / 2 == 3
    RenderBatchEvent** map = static_cast<RenderBatchEvent**>(sub_140af2030(0x40));
    self->ev_map = map;
    RenderBatchEvent** nstart = map + 3;
    try {
        RenderBatchEvent* node = static_cast<RenderBatchEvent*>(sub_140af2030(0x200));
        *nstart = node;
        self->ev_start.node = nstart;
        self->ev_start.first = node;
        self->ev_start.last = node + 32;
        self->ev_finish.node = nstart;
        self->ev_finish.cur = node;  // placed to mirror the original store order
        self->ev_finish.first = node;
        self->ev_finish.last = node + 32;
        self->ev_start.cur = node;
    } catch (...) {
        // _M_create_nodes / _M_initialize_map catch blocks: no nodes to free;
        // deallocate the map, clear it and rethrow. The enclosing landing pad
        // then destroys the still-empty vector (no effect).
        sub_140af1ff0(self->ev_map, self->ev_map_size * 8);
        self->ev_map = nullptr;
        self->ev_map_size = 0;
        throw;
    }
}

// std::deque<RenderBatchEvent>::size()
static inline std::int64_t DequeSize(const RenderBatcher* self) {
    const std::int64_t nodes = (reinterpret_cast<std::intptr_t>(self->ev_finish.node) -
                                reinterpret_cast<std::intptr_t>(self->ev_start.node)) >> 3;
    return 32 * (nodes - 1 + (self->ev_finish.node == nullptr ? 1 : 0)) +
           ((reinterpret_cast<std::intptr_t>(self->ev_finish.cur) -
             reinterpret_cast<std::intptr_t>(self->ev_finish.first)) >> 4) +
           ((reinterpret_cast<std::intptr_t>(self->ev_start.last) -
             reinterpret_cast<std::intptr_t>(self->ev_start.cur)) >> 4);
}

// std::deque<RenderBatchEvent>::push_back({pSurf, 6, TYPE_2D_BLIT}) with the
// inlined _M_push_back_aux / _M_reserve_map_at_back / _M_reallocate_map(1, false).
static inline void DequePushBack(RenderBatcher* self, std::int64_t size, void* surf) {
    if (self->ev_finish.cur != self->ev_finish.last - 1) {
        self->ev_finish.cur->surf = surf;
        self->ev_finish.cur->vertCount = 6;
        self->ev_finish.cur->type = 0;
        ++self->ev_finish.cur;
        return;
    }
    if (size == 0x7ffffffffffffffll)
        sub_140b99a30(GB_GP(const char, 0x140c8df40));  // "cannot create std::deque larger than max_size()"

    RenderBatchEvent** finishNode = self->ev_finish.node;
    const std::uint64_t mapSize = self->ev_map_size;
    if (mapSize - static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(finishNode) -
                                               reinterpret_cast<std::intptr_t>(self->ev_map)) >> 3) <= 1) {
        // _M_reallocate_map(1, false)
        RenderBatchEvent** startNode = self->ev_start.node;
        const std::int64_t nodeBytes =
            reinterpret_cast<std::intptr_t>(finishNode) - reinterpret_cast<std::intptr_t>(startNode);
        const std::uint64_t newNumNodes = static_cast<std::uint64_t>(nodeBytes >> 3) + 2;
        const std::int64_t copyBytes = nodeBytes + 8;
        RenderBatchEvent** newStart;
        if (mapSize > 2 * newNumNodes) {
            newStart = self->ev_map + ((mapSize - newNumNodes) >> 1);
            // std::copy or std::copy_backward of the node pointers; both target newStart.
            if (copyBytes > 8)
                memmove(newStart, startNode, static_cast<std::size_t>(copyBytes));
            else if (copyBytes == 8)
                *newStart = *startNode;
        } else {
            const std::uint64_t newMapSize = mapSize + (mapSize != 0 ? mapSize : 1) + 2;
            RenderBatchEvent** newMap = static_cast<RenderBatchEvent**>(sub_1400b4220(newMapSize));
            newStart = newMap + ((newMapSize - newNumNodes) >> 1);
            RenderBatchEvent** from = self->ev_start.node;
            const std::int64_t n = reinterpret_cast<std::intptr_t>(self->ev_finish.node) + 8 -
                                   reinterpret_cast<std::intptr_t>(from);
            if (n > 8)
                memmove(newStart, from, static_cast<std::size_t>(n));
            else if (n == 8)
                *newStart = *from;
            sub_140af1ff0(self->ev_map, self->ev_map_size * 8);
            self->ev_map = newMap;
            self->ev_map_size = newMapSize;
        }
        self->ev_start.node = newStart;
        finishNode = reinterpret_cast<RenderBatchEvent**>(reinterpret_cast<std::uint8_t*>(newStart) + nodeBytes);
        RenderBatchEvent* first = *newStart;
        self->ev_start.first = first;
        self->ev_start.last = first + 32;
    }
    RenderBatchEvent* node = static_cast<RenderBatchEvent*>(sub_140af2030(0x200));
    finishNode[1] = node;
    RenderBatchEvent* cur = self->ev_finish.cur;
    cur->surf = surf;
    cur->vertCount = 6;
    cur->type = 0;
    self->ev_finish.node = finishNode + 1;
    self->ev_finish.first = node;
    self->ev_finish.last = node + 32;
    self->ev_finish.cur = node;
}

// std::vector<BatchVert>::resize(size() + 6)  (inlined _M_default_append(6))
static inline void VertsGrow6(RenderBatcher* self) {
    BatchVert* end = self->verts_end;
    if (static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(self->verts_cap) -
                                   reinterpret_cast<std::uint8_t*>(end)) > 0xb4) {
        __builtin_memset(static_cast<void*>(end), 0, 6 * sizeof(BatchVert));
        self->verts_end = end + 6;
        return;
    }
    BatchVert* begin = self->verts_begin;
    const std::uint64_t oldBytes = static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(end) -
                                                              reinterpret_cast<std::uint8_t*>(begin));
    const std::uint64_t size = oldBytes / sizeof(BatchVert);
    const std::uint64_t maxSize = 0x38e38e38e38e38eull;
    if (size - 0x38e38e38e38e389ull <= 5)
        sub_140b99a30(GB_GP(const char, 0x140c8df70));  // "vector::_M_default_append"
    std::uint64_t len = size + (size >= 6 ? size : 6);
    if (len > maxSize) len = maxSize;
    const std::uint64_t newBytes = len * sizeof(BatchVert);
    BatchVert* nb = static_cast<BatchVert*>(sub_140af2030(newBytes));
    __builtin_memset(reinterpret_cast<std::uint8_t*>(nb) + oldBytes, 0, 6 * sizeof(BatchVert));
    BatchVert* d = nb;
    for (BatchVert* p = begin; p != end; ++p, ++d) *d = *p;
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(self->verts_cap) -
                                                         reinterpret_cast<std::uint8_t*>(begin)));
    self->verts_begin = nb;
    self->verts_end = reinterpret_cast<BatchVert*>(reinterpret_cast<std::uint8_t*>(nb) + oldBytes) + 6;
    self->verts_cap = reinterpret_cast<BatchVert*>(reinterpret_cast<std::uint8_t*>(nb) + newBytes);
}

// ceil() as the original inlines it (SSE2 sequence: |x| < 2^23 -> truncate,
// add 1.0 when !(x <= trunc), then OR the sign bit of x back in).
static inline float CeilInline(float x) {
    const std::uint32_t xb = std::bit_cast<std::uint32_t>(x);
    const float ax = std::bit_cast<float>(xb & 0x7fffffffu);
    if (8388608.0f > ax) {
        float t = static_cast<float>(static_cast<std::int32_t>(x));
        const float add = !(x <= t) ? 1.0f : 0.0f;
        t = t + add;
        return std::bit_cast<float>(std::bit_cast<std::uint32_t>(t) | (xb & 0x80000000u));
    }
    return x;
}

// 0x1405df650  RenderBatcher::BlitEx(Surface* pSurf, rtRectf dst, rtRectf src, unsigned int rgba)
void RenderBatcher_BlitEx(RenderBatcher* self, void* pSurf, const Rectf* pDst, const Rectf* pSrc,
                          std::uint32_t rgba) {
    Rectf dst = *pDst;
    const Rectf src = *pSrc;

    if (0.0f > dst.bottom) return;
    // GetOrthoRenderSizeYf(): float reached through the .refptr at 0x140d09990
    if (dst.top > *GB_G(float*, 0x140d09990)) return;
    const std::uint32_t alpha = rgba & 0xffu;
    if (alpha == 0) return;

    if (sub_140008d50()[0x9f0] != 0) {  // GetBaseApp()->GetDisableSubPixelBlits()
        dst.bottom = CeilInline(dst.bottom);
        dst.right = CeilInline(dst.right);
        dst.top = CeilInline(dst.top);
        dst.left = CeilInline(dst.left);
    }

    const std::int64_t evCount = DequeSize(self);
    if (evCount != 0) {
        RenderBatchEvent* back = (self->ev_finish.cur == self->ev_finish.first)
                                     ? self->ev_finish.node[-1] + 31
                                     : self->ev_finish.cur - 1;
        if (back->surf == pSurf) {
            back->vertCount += 6;
        } else {
            DequePushBack(self, evCount, pSurf);
        }
    } else {
        DequePushBack(self, evCount, pSurf);
    }

    std::uint8_t r = static_cast<std::uint8_t>(rgba >> 8);
    std::uint8_t g = static_cast<std::uint8_t>(rgba >> 16);
    std::uint8_t b = static_cast<std::uint8_t>(rgba >> 24);
    if (b371::SurfBlendingMode(pSurf) == 2) {  // BLENDING_PREMULTIPLIED_ALPHA
        const float alphaPercent = static_cast<float>(static_cast<std::int32_t>(alpha)) / 255.0f;
        r = static_cast<std::uint8_t>(static_cast<std::int32_t>(
            static_cast<float>(static_cast<std::int32_t>(r)) * alphaPercent));
        g = static_cast<std::uint8_t>(static_cast<std::int32_t>(
            static_cast<float>(static_cast<std::int32_t>(g)) * alphaPercent));
        b = static_cast<std::uint8_t>(static_cast<std::int32_t>(
            static_cast<float>(static_cast<std::int32_t>(b)) * alphaPercent));
    }
    const std::uint8_t a = static_cast<std::uint8_t>(rgba);

    // IsLoaded(): texture id != NO_TEXTURE_LOADED || !m_textureLoaded.empty()
    if (b371::SurfGlTextureId(pSurf) == 2000000000 && b371::SurfTextureLoadedSize(pSurf) == 0) return;

    self->m_pSurf = pSurf;
    VertsGrow6(self);
    BatchVert* v = self->verts_end - 6;

    v[0].pos[0] = dst.left;
    v[0].pos[1] = dst.top;
    v[0].pos[2] = 0.0f;
    v[1].pos[0] = dst.right;
    v[1].pos[1] = dst.top;
    v[1].pos[2] = 0.0f;
    v[2].pos[0] = dst.right;
    v[2].pos[1] = dst.bottom;
    v[2].pos[2] = 0.0f;
    v[5].pos[0] = dst.left;
    v[5].pos[1] = dst.bottom;
    v[5].pos[2] = 0.0f;

    const int idx[4] = {0, 1, 2, 5};
    for (int i : idx) {
        v[i].color[0] = r;
        v[i].color[1] = g;
        v[i].color[2] = b;
        v[i].color[3] = a;
    }

    void* surf = self->m_pSurf;
    const float originalWidth = static_cast<float>(b371::SurfWidth(surf));
    const float originalHeight = static_cast<float>(b371::SurfHeight(surf));
    const float texW = originalWidth / static_cast<float>(b371::SurfTexWidth(surf));
    const float texH = originalHeight / static_cast<float>(b371::SurfTexHeight(surf));

    const float u0 = (src.left / originalWidth) * texW;
    const float vTop = ((originalHeight - src.top) / originalHeight) * texH + (1.0f - texH);
    const float u1 = (src.right / originalWidth) * texW;
    const float vBottom = 1.0f - texH * (src.bottom / originalHeight);

    v[0].uv[0] = u0;
    v[0].uv[1] = vTop;
    v[1].uv[0] = u1;
    v[1].uv[1] = vTop;
    v[2].uv[0] = u1;
    v[2].uv[1] = vBottom;
    v[5].uv[0] = u0;
    v[5].uv[1] = vBottom;

    v[3] = v[0];
    v[4] = v[2];
}

}  // namespace proton

GB_HOOK(0x1405df550, proton::RenderBatcher_RenderBatcher)
GB_HOOK(0x1405df650, proton::RenderBatcher_BlitEx)
