// Batch pr-0363 (index 362), Proton SDK shared/util/GLESUtils.cpp.
//
// Converted here (checked against rebuild-asm/text/chunks/1405c51a0.asm):
//  * 0x1405c51a0  GenerateFillRect(rgba, x, y, w, h). SetupOrtho() is inlined
//                 as "if (NeedsOrthoSet byte at refptr 0x140d09950) call
//                 0x1405c4ab0". The rt* GL wrappers are inlined: when the
//                 GLES-emulation flag (byte behind refptr 0x140d098c0) is set,
//                 the wrapper updates the cached GL state block (refptr
//                 0x140d04970) instead of calling OpenGL; rtDrawArrays in that
//                 mode only draws when 0x1405e0f60() && 0x1405e1e60().
//                 ceil() is the inline SSE2 sequence (|v| < 2^23: truncate,
//                 +1 when v > trunc, copy the sign of v).
//  * 0x1405c56b0  DrawFilledRect(rtRectf&, color)
//  * 0x1405c5ae0  DrawRect(x, y, width, height, color, lineWidth)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_362_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glEnableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glDisableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glVertexPointer(int size, unsigned int type, int stride,
                                                     const void* pointer);
__declspec(dllimport) void __stdcall glColor4f(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glDrawArrays(unsigned int mode, int first, int count);

void sub_1405c4ab0();                    // SetupOrtho() body (after the NeedsOrthoSet test)
char* sub_140008d50();                   // GetBaseApp()
bool sub_1405e0f60();
bool sub_1405e1e60();
void sub_1405c51a0(std::uint32_t rgba, float x, float y, float w, float h);  // GenerateFillRect
}

namespace proton {

namespace {

// layout: cached GL state block behind refptr 0x140d04970 (byte offsets below)
inline std::uint8_t* GlState() { return GB_G(std::uint8_t*, 0x140d04970); }
inline bool GlesFlag() { return *GB_G(std::uint8_t*, 0x140d098c0) != 0; }

template <typename T>
inline T& At(std::uint8_t* base, std::size_t off) {
    return *reinterpret_cast<T*>(base + off);
}

inline std::uint32_t Bits(float v) {
    std::uint32_t b;
    std::memcpy(&b, &v, sizeof b);
    return b;
}
inline float FromBits(std::uint32_t b) {
    float v;
    std::memcpy(&v, &b, sizeof v);
    return v;
}

// Inline SSE2 ceilf as emitted in the original (constants 0x140c8cc9c = 2^23,
// 0x140c8cc10 = 0x7fffffff, 0x140c8cc78 = 1.0f).
inline float CeilSse(float v) {
    std::uint32_t bv = Bits(v);
    float av = FromBits(bv & 0x7fffffffu);
    if (!(8388608.0f > av))  // ucomiss + ja: NaN and |v| >= 2^23 keep v
        return v;
    float t = static_cast<float>(static_cast<std::int32_t>(v));  // cvttss2si/cvtsi2ss
    t = t + ((v > t) ? 1.0f : 0.0f);                              // cmpnless/andps/addss
    return FromBits(Bits(t) | (bv & 0x80000000u));               // orps sign of v
}

constexpr float kFixedToFloat = 1.52587890625e-05f;  // 0x140c8cc98 (1/65536)

}  // namespace

// 0x1405c51a0
void GenerateFillRect(std::uint32_t rgba, float x, float y, float w, float h)
{
    // SetupOrtho()
    if (*GB_G(std::uint8_t*, 0x140d09950) != 0)
        sub_1405c4ab0();

    // rtDisable(GL_TEXTURE_2D)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1080) = 0;
    else
        glDisable(0xde1);

    if (sub_140008d50()[0x9f0] != 0) {  // GetBaseApp()->GetDisableSubPixelBlits()
        x = CeilSse(x);
        y = CeilSse(y);
        w = CeilSse(w);
        h = CeilSse(h);
    }

    float vertices[12] = {
        x,     y,     0.0f,
        x + w, y,     0.0f,
        x + w, y + h, 0.0f,
        x,     y + h, 0.0f,
    };

    // rtEnableClientState(GL_VERTEX_ARRAY)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1020) = 1;
    else
        glEnableClientState(0x8074);
    // rtVertexPointer(3, GL_FLOAT, 0, vertices)
    if (GlesFlag()) {
        std::uint8_t* st = GlState();
        At<std::int32_t>(st, 0x1024) = 3;
        At<std::uint64_t>(st, 0x1028) = 0x1406;
        At<float*>(st, 0x1030) = vertices;
    } else {
        glVertexPointer(3, 0x1406, 0, vertices);
    }

    const std::int32_t c0 = static_cast<std::int32_t>(rgba & 0xff00u);          // (rgba>>8 &0xff)*256
    const std::int32_t c1 = static_cast<std::int32_t>((rgba >> 8) & 0xff00u);   // (rgba>>16&0xff)*256
    const std::int32_t c2 = static_cast<std::int32_t>((rgba >> 24) << 8);       // (rgba>>24&0xff)*256
    const std::int32_t c3 = static_cast<std::int32_t>((rgba & 0xffu) << 8);     // (rgba&0xff)*256

    glEnable(0xbe2);  // GL_BLEND
    // rtDisable(GL_TEXTURE_2D)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1080) = 0;
    else
        glDisable(0xde1);
    // rtEnable(GL_ALPHA_TEST): nothing cached
    if (!GlesFlag())
        glEnable(0xbc0);
    // rtColor4x(c0, c1, c2, c3)
    if (GlesFlag()) {
        float* col = &At<float>(GlState(), 0x1010);
        col[0] = static_cast<float>(c0) * kFixedToFloat;
        col[1] = static_cast<float>(c1) * kFixedToFloat;
        col[2] = static_cast<float>(c2) * kFixedToFloat;
        col[3] = static_cast<float>(c3) * kFixedToFloat;
    } else {
        glColor4f(static_cast<float>(c0) * kFixedToFloat, static_cast<float>(c1) * kFixedToFloat,
                  static_cast<float>(c2) * kFixedToFloat, static_cast<float>(c3) * kFixedToFloat);
    }
    // rtDisableClientState(GL_TEXTURE_COORD_ARRAY)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1038) = 0;
    else
        glDisableClientState(0x8078);
    // rtDrawArrays(GL_TRIANGLE_FAN, 0, 4)
    if (GlesFlag()) {
        if (sub_1405e0f60() && sub_1405e1e60())
            glDrawArrays(6, 0, 4);
    } else {
        glDrawArrays(6, 0, 4);
    }
    // rtColor4x(1<<16, 1<<16, 1<<16, 1<<16)
    if (GlesFlag()) {
        float* col = &At<float>(GlState(), 0x1010);
        col[0] = 1.0f;
        col[1] = 1.0f;
        col[2] = 1.0f;
        col[3] = 1.0f;
    } else {
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }
    glDisable(0xbe2);  // GL_BLEND
    // rtEnable(GL_TEXTURE_2D)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1080) = 1;
    else
        glEnable(0xde1);
    // rtDisable(GL_ALPHA_TEST): nothing cached
    if (!GlesFlag())
        glDisable(0xbc0);
    // rtEnableClientState(GL_TEXTURE_COORD_ARRAY)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1038) = 1;
    else
        glEnableClientState(0x8078);
}

// 0x1405c56b0  DrawFilledRect(rtRectf &r, uint32 color)
// layout: rtRectf {float left +0, top +4, right +8, bottom +0xc}
void DrawFilledRect_rtRectf(const float* r, std::uint32_t color)
{
    sub_1405c51a0(color, r[0], r[1], r[2] - r[0], r[3] - r[1]);
}

// 0x1405c5ae0  DrawRect(float x, float y, float width, float height, uint32 color, float lineWidth)
void DrawRect(float x, float y, float width, float height, std::uint32_t color, float lineWidth)
{
    sub_1405c51a0(color, x, y, width, lineWidth);                                          // top bar
    sub_1405c51a0(color, x, (y + height) - lineWidth, width, lineWidth);                   // bottom bar
    sub_1405c51a0(color, x, y + lineWidth, lineWidth, height - (lineWidth + lineWidth));   // left side
    sub_1405c51a0(color, (x + width) - lineWidth, y + lineWidth, lineWidth,
                  height - (lineWidth + lineWidth));                                       // right side
}

}  // namespace proton

GB_HOOK(0x1405c51a0, proton::GenerateFillRect)
GB_HOOK(0x1405c56b0, proton::DrawFilledRect_rtRectf)
GB_HOOK(0x1405c5ae0, proton::DrawRect)
