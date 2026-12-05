// Batch pr-0377 (work/batches.json index 376): Proton SDK
// shared/Renderer/RenderBatcher.cpp.
//   0x1405e2cc0  RenderBatcher::Flush(FLUSH_SETUP_RENDER_UNSETUP) - constprop
//                clone without the mode argument. The rt* GL wrappers are
//                inlined: when the GLES-emulation flag (byte behind refptr
//                0x140d098c0) is set they only update the cached GL state block
//                (refptr 0x140d04970) and rtDrawArrays draws only when
//                0x1405e0f60() && 0x1405e1e60() succeed. Surface::Bind
//                (0x1405d5eb0) and ApplyBlendingMode (0x1405d43e0) are calls;
//                RemoveBlendingMode is inlined. deque::pop_front / clear are
//                inlined libstdc++ code, written out by hand.
// Checked against rebuild-asm/text/chunks/1405dc8e0.asm (0x1405e2cc0..0x1405e3151).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_376_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glEnableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glDisableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glVertexPointer(int size, unsigned int type, int stride,
                                                     const void* pointer);
__declspec(dllimport) void __stdcall glTexCoordPointer(int size, unsigned int type, int stride,
                                                       const void* pointer);
__declspec(dllimport) void __stdcall glColorPointer(int size, unsigned int type, int stride,
                                                    const void* pointer);
__declspec(dllimport) void __stdcall glColor4f(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glDrawArrays(unsigned int mode, int first, int count);
__declspec(dllimport) void __stdcall glBlendFunc(unsigned int sfactor, unsigned int dfactor);

std::uint32_t sub_1405e0f60();                       // ShaderPipeline_Init
std::uint32_t sub_1405e1e60();                       // RTShader_ApplyState
void sub_1405d5eb0(void* surf);                      // Surface::Bind()
void sub_1405d43e0(void* surf, std::uint32_t rgba);  // Surface::ApplyBlendingMode(rgba)
void sub_140af1ff0(void* p, std::uint64_t size);     // operator delete(void*, size_t)
}

namespace proton {

using b376::RenderBatchEvent;
using b376::RenderBatcher;

namespace {

inline std::uint8_t* GlState() { return GB_G(std::uint8_t*, 0x140d04970); }

template <typename T>
inline T& At(std::uint8_t* base, std::size_t off) {
    return *reinterpret_cast<T*>(base + off);
}

// rtColor4f(1,1,1,1) in GLES-emulation mode: store the current colour.
inline void StoreWhite(std::uint8_t* st) {
    float* c = reinterpret_cast<float*>(st + 0x1010);
    c[0] = 1.0f;
    c[1] = 1.0f;
    c[2] = 1.0f;
    c[3] = 1.0f;
}

constexpr std::uint64_t kFloatStride36 = 0x2400001406ull;  // {GL_FLOAT, stride 36}
constexpr std::uint64_t kUByteStride36 = 0x2400001401ull;  // {GL_UNSIGNED_BYTE, stride 36}

}  // namespace

// 0x1405e2cc0
void RenderBatcher_Flush(RenderBatcher* self) {
    if (self->ev_finish.cur == self->ev_start.cur) return;  // m_batchEvents.empty()

    if (self->verts_end == self->verts_begin) {
        // m_batchEvents.clear()
        const b376::DequeIter start = self->ev_start;
        RenderBatchEvent** const stop = self->ev_finish.node + 1;
        for (RenderBatchEvent** n = start.node + 1; n < stop; ++n) sub_140af1ff0(*n, 0x200);
        self->ev_finish = start;
        return;
    }

    const std::uint8_t* gles = GB_G(std::uint8_t*, 0x140d098c0);

    glEnable(0xbe2);  // GL_BLEND
    // rtVertexPointer / rtTexCoordPointer / rtColorPointer / rtEnableClientState /
    // rtColor4x: each wrapper re-tests the flag; once it is set every remaining
    // step only updates the cached state block.
    int real = 0;  // number of steps executed through real OpenGL
    if (*gles == 0) {
        glVertexPointer(3, 0x1406, 0x24, self->verts_begin);
        real = 1;
        if (*gles == 0) {
            glTexCoordPointer(2, 0x1406, 0x24, reinterpret_cast<std::uint8_t*>(self->verts_begin) + 0xc);
            real = 2;
            if (*gles == 0) {
                glColorPointer(4, 0x1401, 0x24, reinterpret_cast<std::uint8_t*>(self->verts_begin) + 0x20);
                real = 3;
                if (*gles == 0) {
                    glEnableClientState(0x8076);  // GL_COLOR_ARRAY
                    real = 4;
                    if (*gles == 0) {
                        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                        real = 5;
                    }
                }
            }
        }
    }
    if (real < 5) {
        std::uint8_t* st = GlState();
        std::uint8_t* vb = reinterpret_cast<std::uint8_t*>(self->verts_begin);
        if (real <= 0) {
            At<std::int32_t>(st, 0x1024) = 3;
            At<std::uint64_t>(st, 0x1028) = kFloatStride36;
            At<void*>(st, 0x1030) = vb;
        }
        if (real <= 1) {
            At<void*>(st, 0x1048) = vb + 0xc;
            At<std::int32_t>(st, 0x103c) = 2;
            At<std::uint64_t>(st, 0x1040) = kFloatStride36;
        }
        if (real <= 2) {
            At<void*>(st, 0x1060) = vb + 0x20;
            At<std::int32_t>(st, 0x1054) = 4;
            At<std::uint64_t>(st, 0x1058) = kUByteStride36;
        }
        if (real <= 3) At<std::uint8_t>(st, 0x1050) = 1;
        StoreWhite(st);
    }

    {
        std::int32_t curPrim = 0;
        while (self->ev_start.cur != self->ev_finish.cur) {
            // event = m_batchEvents.front(); m_batchEvents.pop_front();
            RenderBatchEvent* cur = self->ev_start.cur;
            std::uint8_t* const surf = cur->surf;
            const std::int32_t count = cur->vertCount;
            if (cur == self->ev_start.last - 1) {
                sub_140af1ff0(self->ev_start.first, 0x200);
                RenderBatchEvent** node = self->ev_start.node + 1;
                RenderBatchEvent* first = *node;
                self->ev_start.node = node;
                self->ev_start.first = first;
                self->ev_start.last = first + 32;
                cur = first;
            } else {
                cur = cur + 1;
            }
            self->ev_start.cur = cur;

            if (surf == nullptr) {
                if (*gles == 0 || (static_cast<std::uint8_t>(sub_1405e0f60()) != 0 &&
                                   static_cast<std::uint8_t>(sub_1405e1e60()) != 0)) {
                    const std::int32_t first = curPrim;
                    curPrim += count;
                    glDrawArrays(4, first, count);  // GL_TRIANGLES
                    continue;
                }
                curPrim += count;
                continue;
            }

            sub_1405d5eb0(surf);
            const std::uint8_t* c = reinterpret_cast<const std::uint8_t*>(self->verts_begin) +
                                    static_cast<std::int64_t>(curPrim) * 36 + 0x20;
            const std::uint32_t color = (static_cast<std::uint32_t>(c[0]) << 8) +
                                        (static_cast<std::uint32_t>(c[1]) << 16) +
                                        static_cast<std::uint32_t>(c[3]) +
                                        (static_cast<std::uint32_t>(c[2]) << 24);
            sub_1405d43e0(surf, color);
            if (*gles == 0 || (static_cast<std::uint8_t>(sub_1405e0f60()) != 0 &&
                               static_cast<std::uint8_t>(sub_1405e1e60()) != 0)) {
                glDrawArrays(4, curPrim, count);
            }
            // inlined Surface::RemoveBlendingMode(color)
            if (surf[b376::kSurface_flag_2c] != 0 || color != 0xffffffffu ||
                At<std::int32_t>(surf, b376::kSurface_BlendingMode) != 0) {
                if (*gles != 0) {
                    StoreWhite(GlState());
                } else {
                    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                }
                glDisable(0xbe2);
                if (At<std::int32_t>(surf, b376::kSurface_BlendingMode) != 0)
                    glBlendFunc(0x302, 0x303);  // GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA
            }
            curPrim += count;
        }
    }

    glDisable(0xbe2);
    if (*gles != 0) {
        std::uint8_t* st = GlState();
        At<std::uint8_t>(st, 0x1050) = 0;
        StoreWhite(st);
    } else {
        glDisableClientState(0x8076);
        if (*gles != 0) {
            StoreWhite(GlState());
        } else {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    // m_verts.clear()
    if (self->verts_begin != self->verts_end) self->verts_end = self->verts_begin;
}

}  // namespace proton

GB_HOOK(0x1405e2cc0, proton::RenderBatcher_Flush)
