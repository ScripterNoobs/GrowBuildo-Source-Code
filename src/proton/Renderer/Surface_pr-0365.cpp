// Batch pr-0365 (index 364), Proton SDK shared/Renderer/Surface.cpp.
// Checked against rebuild-asm/text/chunks/1405d0ce0.asm (objdump of out/base.exe).
//
//  * 0x1405d4300  Surface::Surface()   (SetDefaults inlined; trackable shared_ptr)
//  * 0x1405d43e0  Surface::ApplyBlendingMode(uint32 rgba) (rtColor4x inlined:
//                 GLES-emulation flag (refptr 0x140d098c0) -> cached colour at
//                 state block (refptr 0x140d04970)+0x1010, else glColor4f)
//  * 0x1405d4650  Surface::BlitScaledWithRotatePoint (GetAlignmentOffset,
//                 rtRectf::Scale inlined per alignment; RenderBatcher::BlitEx or
//                 the virtual BlitEx (slot 4))
//  * 0x1405d4b90  Surface::SetSmoothing(bool)
//  * 0x1405d4c60  Surface::LoadFileFromMemory (LoadRTTexture + PreMultiplyAlpha
//                 inlined; SoftSurface locals; the 4444 premultiply loop is
//                 auto-vectorised in the binary, translated as the scalar loop)
//  * 0x1405d57c0  Surface::LoadFile(string, bool) (FileInstance inlined;
//                 SurfaceAnim::LoadFileFromMemory devirtualised)
//  * 0x1405d5dc0  Surface::ReloadImage()
//  * 0x1405d5eb0  Surface::Bind()
//  * 0x1405d5f60  Surface::BlitEx(rtRectf dst, rtRectf src, rgba, rotation, vRotatePt)
//  * 0x1405d6610  Surface::BlitEx clone: src (0,0,2,2), rgba PURE_WHITE, rotation 0
//  * 0x1405d6b40  Surface::Blit(x, y, rgba, rotation, vRotatePt)
//  * 0x1405d6fe0  Surface::OnLoadSurfaces() (InitRenderTarget inlined)
//  * 0x1405d73e0  Surface::SetSmoothing(m_bSmoothing) (re-apply)
//  * 0x1405d73f0  Surface::SetSmoothing(false) clone (Bind inlined)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_364_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glBlendFunc(unsigned int s, unsigned int d);
__declspec(dllimport) void __stdcall glColor4f(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glBindTexture(unsigned int target, unsigned int texture);
__declspec(dllimport) void __stdcall glTexParameteri(unsigned int target, unsigned int pname, int param);
__declspec(dllimport) void __stdcall glGenTextures(int n, unsigned int* textures);
__declspec(dllimport) void __stdcall glTexImage2D(unsigned int target, int level, int internalformat, int width,
                                                  int height, int border, unsigned int format, unsigned int type,
                                                  const void* pixels);
__declspec(dllimport) void __stdcall glVertexPointer(int size, unsigned int type, int stride, const void* p);
__declspec(dllimport) void __stdcall glTexCoordPointer(int size, unsigned int type, int stride, const void* p);
__declspec(dllimport) void __stdcall glDrawArrays(unsigned int mode, int first, int count);
__declspec(dllimport) void __stdcall glPopMatrix();
__declspec(dllimport) void __stdcall glGetIntegerv(unsigned int pname, int* params);

void* sub_140af2000(std::uint64_t size);                  // operator new[]
void sub_140af1fd0(void* p);                              // operator delete[]
char* sub_140ad2550(void* s, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void sub_1405cdc40(void* self);                           // Surface::SetupSignalsForUnloadingAndLoadingTextures
void sub_1405cdb00(void* self);                           // Surface::SetTextureStates
void sub_1405ce0d0(void* self, std::int32_t w, std::int32_t h);  // Surface::InitBlankSurface
std::uint8_t sub_1405dd240(void* soft, const void* mem);  // SoftSurface::LoadFileFromMemory (clone)
void sub_1405dd160(void* soft);                           // SoftSurface::FlipY
void sub_1405dc860(void* soft);                           // SoftSurface::Kill
void sub_1405c0d60(const char* fmt, ...);                 // LogError
void* sub_1405c0e40(void* out, const void* size, std::int32_t alignment);  // GetAlignmentOffset
void sub_1405df650(void* batcher, void* surf, const void* dst, const void* src, std::uint32_t rgba);  // RenderBatcher::BlitEx
void sub_1405c4ab0();                                     // SetupOrtho
void sub_1405e3160();                                     // g_globalBatcher.Flush
void sub_1405c48a0(float rotation, const void* pt);       // PushRotationMatrix
std::uint8_t sub_1405e0f60();
std::uint8_t sub_1405e1e60();
void sub_1405cf1f0(void* fi, const char* name, std::uint64_t len, std::uint8_t addBasePath);  // FileInstance ctor
std::uint8_t sub_1405d4c60(void* self, void* mem, std::int32_t size);
std::uint8_t sub_1405d57c0(void* self, gt::enet::RawString* fName, std::uint8_t addBasePath);
void sub_1405d43e0(void* self, std::uint32_t rgba);
void sub_1405d4b90(void* self, std::uint8_t smoothing);
void sub_1405d5dc0(void* self);
void sub_1405d5eb0(void* self);
}

using GlGenFb = void (*)(int, unsigned int*);
using GlBindFb = void (*)(unsigned int, unsigned int);
using GlFbTex2D = void (*)(unsigned int, unsigned int, unsigned int, unsigned int, int);
using GlCheckFb = unsigned int (*)(unsigned int);

namespace proton {

using namespace proton::b364;

namespace {

constexpr std::int32_t kNoTexture = 2000000000;

inline bool GlesFlag() { return *GB_G(std::uint8_t*, 0x140d098c0) != 0; }
inline char* GlState() { return GB_G(char*, 0x140d04970); }

inline float FBits(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
inline std::uint32_t UBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

// Inlined ceilf (SSE2 sequence): |x| < 2^23 -> trunc, +1 if x > trunc, sign of x kept.
inline float CeilF(float x) {
    if (FBits(0x4b000000u) > FBits(UBits(x) & 0x7fffffffu)) {
        float t = static_cast<float>(static_cast<std::int32_t>(x));
        float add = !(x <= t) ? 1.0f : 0.0f;
        t = t + add;
        return FBits(UBits(t) | (UBits(x) & 0x80000000u));
    }
    return x;
}

// rtVertexPointer/rtTexCoordPointer/rtDrawArrays as inlined in the blits.
void DrawQuad(const void* verts, const void* tex) {
    if (GlesFlag()) {
        char* st = GlState();
        F<std::int32_t>(st, 0x1024) = 3;
        F<std::uint64_t>(st, 0x1028) = 0x1406;
        F<const void*>(st, 0x1030) = verts;
        goto tex_cached;
    }
    glVertexPointer(3, 0x1406, 0, verts);
    if (GlesFlag()) {
    tex_cached:
        char* st = GlState();
        F<std::int32_t>(st, 0x103c) = 2;
        F<std::uint64_t>(st, 0x1040) = 0x1406;
        F<const void*>(st, 0x1048) = tex;
        goto check;
    }
    glTexCoordPointer(2, 0x1406, 0, tex);
    if (GlesFlag()) {
    check:
        if (sub_1405e0f60() == 0 || sub_1405e1e60() == 0) return;
    }
    glDrawArrays(6, 0, 4);
}

// RemoveBlendingMode body (condition handled by the callers).
void RemoveBlend(void* self) {
    if (GlesFlag()) {
        float* c = &F<float>(GlState(), 0x1010);
        c[0] = c[1] = c[2] = c[3] = 1.0f;
    } else {
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }
    glDisable(0xbe2);
    if (F<std::int32_t>(self, 0x34) != 0) glBlendFunc(0x302, 0x303);
}

// PopRotationMatrix
void PopRotation() {
    if (GlesFlag()) {
        char* st = GlState();
        char* m = st + static_cast<std::int64_t>(F<std::int32_t>(st, 0x100c)) * 0x804;
        std::int32_t d = F<std::int32_t>(m, 0x804);
        if (d > 0) F<std::int32_t>(m, 0x804) = d - 1;
    } else {
        glPopMatrix();
    }
}

// Static vertex/texcoord arrays of Surface::BlitEx.
inline float* BlitVerts() { return GB_GP(float, 0x140df0ae0); }
inline float* BlitTex() { return GB_GP(float, 0x140df0ac0); }

void FillBlitArrays(void* self, float L, float T, float R, float B, float sL, float sT, float sR, float sB) {
    float* v = BlitVerts();
    float ow = static_cast<float>(F<std::int32_t>(self, 0x24));
    float tw = static_cast<float>(F<std::int32_t>(self, 0x1c));
    float oh = static_cast<float>(F<std::int32_t>(self, 0x28));
    v[7] = B;
    v[10] = B;
    v[4] = T;
    v[2] = 0.0f;
    v[5] = 0.0f;
    v[8] = 0.0f;
    v[11] = 0.0f;
    v[0] = L;
    v[1] = T;
    v[3] = R;
    v[6] = R;
    v[9] = L;
    float texW = ow / tw;
    float th = static_cast<float>(F<std::int32_t>(self, 0x20));
    float xL = (sL / ow) * texW;
    float texH = oh / th;
    float yTop = ((oh - sT) / oh) * texH + (1.0f - texH);
    float xR = (sR / ow) * texW;
    float yBot = 1.0f - (sB / oh) * texH;
    float* t = BlitTex();
    t[0] = xL;
    t[1] = yTop;
    t[2] = xR;
    t[3] = yTop;
    t[4] = xR;
    t[5] = yBot;
    t[6] = xL;
    t[7] = yBot;
}

// SoftSurface local (constructor inlined).
struct alignas(16) SoftLocal {
    unsigned char b[0x460];
};
void SoftInit(SoftLocal& s, std::uintptr_t vt) {
    F<std::uint64_t>(s.b, 0x18) = 0;
    F<std::int32_t>(s.b, 0x8) = 0;
    F<std::uintptr_t>(s.b, 0) = vt;
    F<std::int32_t>(s.b, 0x434) = 0;
    F<std::uint64_t>(s.b, 0x44c) = 0;
    F<std::uint64_t>(s.b, 0xc) = 0;
    F<std::uint64_t>(s.b, 0x440) = 0x100000000ull;
    F<std::uint16_t>(s.b, 0x448) = 0;
    F<std::uint8_t>(s.b, 0x44a) = 0;
}
void SoftDestroyCall(SoftLocal& s, std::uintptr_t vt) {
    F<std::uintptr_t>(s.b, 0) = vt;
    sub_1405dc860(s.b);
}
void SoftDestroyInline(SoftLocal& s, std::uintptr_t vt) {
    F<std::uintptr_t>(s.b, 0) = vt;
    void* px = F<void*>(s.b, 0x18);
    if (px != nullptr) {
        if (*GB_G(std::uint8_t*, 0x140d09940) != 0) {
            char* app = sub_140008d50();
            F<std::int32_t>(app, 0x84c) -= F<std::int32_t>(s.b, 0x440);
            px = F<void*>(s.b, 0x18);
            if (px == nullptr) return;
        }
        sub_140af1fd0(px);
    }
}

using InitFromSoftFn = std::uint8_t (*)(void*, void*, std::uint8_t, std::int32_t);

}  // namespace

void Surface_ctor(void* self)
{
    F<std::uint64_t>(self, 0x8) = 0;
    F<std::uint64_t>(self, 0x10) = 0;
    char* cnt;
    {
        OnUnwind g{[&] {
            if (void* pn = F<void*>(self, 0x10)) sub_140001a90(pn);
        }};
        try {
            cnt = static_cast<char*>(sub_140af2030(0x18));
        } catch (...) {
            throw;
        }
        g.disarm();
    }
    F<std::uint64_t>(cnt, 0x10) = 0;
    F<std::uint64_t>(cnt, 0x8) = 0x100000001ull;
    F<char*>(self, 0x10) = cnt;
    F<std::uint8_t>(self, 0x58) = 0;
    F<std::uintptr_t>(cnt, 0) = GB_G(std::uintptr_t, 0x140d08500) + 0x10;
    F<void*>(self, 0) = GB_GP(void, 0x140c8d440);
    F<char*>(self, 0x48) = At(self, 0x58);
    F<std::uint64_t>(self, 0x50) = 0;
    std::uint8_t smooth = *GB_G(std::uint8_t*, 0x140d098e0);
    F<std::int32_t>(self, 0x44) = 0;
    F<std::int32_t>(self, 0x18) = kNoTexture;
    F<std::uint8_t>(self, 0x70) = smooth;
    F<std::uint64_t>(self, 0x30) = 0;
    F<std::uint64_t>(self, 0x38) = 0;
    F<std::uint8_t>(self, 0x40) = 1;
    F<std::int32_t>(self, 0x6c) = 0;
    F<std::uint8_t>(self, 0x68) = 0;
    F<std::uint8_t>(self, 0x71) = 1;
    F<std::uint64_t>(self, 0x1c) = 0;
    F<std::uint64_t>(self, 0x24) = 0;
}

void Surface_ApplyBlendingMode(void* self, std::uint32_t rgba)
{
    if (F<std::uint8_t>(self, 0x2c) == 0 && rgba == 0xffffffffu && F<std::int32_t>(self, 0x34) == 0) return;
    glEnable(0xbe2);
    std::uint32_t mode = static_cast<std::uint32_t>(F<std::int32_t>(self, 0x34));
    if (mode > 4) return;
    float scale = GB_G(float, 0x140c8d668);
    std::int32_t l0, l1, l2, l3;
    switch (mode) {
    case 0:
        break;
    case 1:
        glBlendFunc(0x302, 1);
        break;
    case 2:
        glBlendFunc(1, 0x303);
        break;
    case 3:
        glBlendFunc(0x306, 0);
        break;
    case 4:
        glBlendFunc(0x306, 0x303);
        break;
    }
    if (mode == 2) {
        std::uint32_t a = rgba & 0xff;
        l0 = static_cast<std::int32_t>(((rgba >> 8) & 0xff) * a);
        l1 = static_cast<std::int32_t>(((rgba >> 16) & 0xff) * a);
        l2 = static_cast<std::int32_t>((rgba >> 24) * a);
        l3 = static_cast<std::int32_t>(a << 8);
    } else {
        l0 = static_cast<std::int32_t>(rgba & 0xff00);
        l1 = static_cast<std::int32_t>((rgba >> 8) & 0xff00);
        l2 = static_cast<std::int32_t>((rgba >> 24) << 8);
        l3 = static_cast<std::int32_t>(static_cast<std::uint16_t>(rgba << 8));
    }
    float c0 = scale * static_cast<float>(l0);
    float c1 = scale * static_cast<float>(l1);
    float c2 = scale * static_cast<float>(l2);
    float c3 = scale * static_cast<float>(l3);
    if (GlesFlag()) {
        float* c = &F<float>(GlState(), 0x1010);
        c[0] = c0;
        c[1] = c1;
        c[2] = c2;
        c[3] = c3;
    } else {
        glColor4f(c0, c1, c2, c3);
    }
}

void Surface_BlitScaledWithRotatePoint(void* self, float x, float y, const float* vScale, std::int32_t alignment,
                                       std::uint32_t rgba, float rotation, const float* vRotatePt, void* batcher)
{
    float h = static_cast<float>(F<std::int32_t>(self, 0x28));
    float w = static_cast<float>(F<std::int32_t>(self, 0x24));
    float size[2] = {w, h};
    float off[2];
    sub_1405c0e40(off, size, alignment);
    float vy = y - off[1];
    float vx = x - off[0];
    float L = vx + 0.0f;
    float R = vx + w;
    float T = 0.0f + vy;
    float B = vy + h;
    float sx = (vScale[0] - 1.0f) * (R - L);
    float sy = (vScale[1] - 1.0f) * (B - T);
    float d[4] = {L, T, R, B};
    switch (static_cast<std::uint32_t>(alignment)) {
    case 0:
        d[2] = sx + R;
        d[3] = sy + B;
        break;
    case 1:
        sx = sx * 0.5f;
        sy = sy * 0.5f;
        d[0] = L - sx;
        d[2] = sx + R;
        d[1] = T - sy;
        d[3] = sy + B;
        break;
    case 2:
        sx = sx * 0.5f;
        d[0] = L - sx;
        d[2] = sx + R;
        d[1] = T - sy;
        break;
    case 3:
        d[0] = L - sx;
        d[3] = sy + B;
        break;
    case 4:
        d[2] = sx + R;
        d[1] = T - sy;
        break;
    case 5:
        sx = sx * 0.5f;
        d[3] = sy + B;
        d[0] = L - sx;
        d[2] = sx + R;
        break;
    case 6:
        sy = sy * 0.5f;
        d[2] = R + sx;
        d[1] = T - sy;
        d[3] = sy + B;
        break;
    case 7:
        d[0] = L - sx;
        d[1] = T - sy;
        break;
    case 8:
        sy = sy * 0.5f;
        d[0] = L - sx;
        d[1] = T - sy;
        d[3] = sy + B;
        break;
    default:
        sub_1405c0d60(GB_GP(const char, 0x140c8cf0c));  // "Unknown alignment"
        break;
    }
    float src[4] = {0.0f, 0.0f, w, h};
    if (batcher != nullptr) {
        sub_1405df650(batcher, self, d, src, rgba);
    } else {
        float rot[2];
        std::memcpy(rot, vRotatePt, 8);
        GB_VCALL(void(void*, const float*, const float*, std::uint32_t, float, const float*), self, 0x20)(
            self, d, src, rgba, rotation, rot);
    }
}

void Surface_SetSmoothing(void* self, std::uint8_t smoothing)
{
    if (F<std::int32_t>(self, 0x18) != kNoTexture || F<std::uint64_t>(self, 0x50) != 0) {
        sub_1405d5eb0(self);
        int f = smoothing != 0 ? 0x2601 : 0x2600;
        glTexParameteri(0xde1, 0x2800, f);
        glTexParameteri(0xde1, 0x2801, f);
    }
    F<std::uint8_t>(self, 0x70) = smoothing;
}

std::uint8_t Surface_LoadFileFromMemory(void* self, std::uint8_t* mem)
{
    GB_VCALL(void(void*), self, 0x38)(self);  // Kill()
    if (mem == nullptr) return 0;
    if (F<std::int32_t>(self, 0x1c) == 0) {
        if (F<std::int32_t>(self, 0x6c) == 0) F<std::int32_t>(self, 0x6c) = 2;
        sub_1405cdc40(self);
    }

    const std::uint64_t pngSig = 0x0a1a0a0d474e5089ull;
    std::uintptr_t softVt = GB_G(std::uintptr_t, 0x140d07e10) + 0x10;
    std::uint8_t ret;
    if (F<std::uint16_t>(mem, 0) == 0xd8ff || F<std::uint64_t>(mem, 0) == pngSig) {
        SoftLocal s;
        SoftInit(s, softVt);
        OnUnwind g{[&] { SoftDestroyCall(s, softVt); }};
        if (sub_1405dd240(s.b, mem) == 0) {
            sub_140305160(GB_GP(const char, 0x140c8cf44));  // "(Failed to load jpg or png)"
            g.disarm();
            SoftDestroyCall(s, softVt);
            return 0;
        }
        if (F<std::uint64_t>(mem, 0) == pngSig && F<std::int32_t>(s.b, 8) != 0) sub_1405dd160(s.b);
        ret = GB_VCALL(std::uint8_t(void*, void*, std::uint8_t, std::int32_t), self, 0x30)(self, s.b, 1, 0);
        g.disarm();
        SoftDestroyInline(s, softVt);
        if (ret == 0) return ret;
    } else if (F<std::uint8_t>(mem, 0) == 'B' && F<std::uint8_t>(mem, 1) == 'M') {
        SoftLocal s;
        SoftInit(s, softVt);
        OnUnwind g{[&] { SoftDestroyCall(s, softVt); }};
        if (sub_1405dd240(s.b, mem) == 0) {
            sub_140305160(GB_GP(const char, 0x140c8cf60));  // "(Failed to load bmp)"
            ret = 0;
        } else {
            if (F<std::int32_t>(s.b, 8) != 0) sub_1405dd160(s.b);
            ret = GB_VCALL(std::uint8_t(void*, void*, std::uint8_t, std::int32_t), self, 0x30)(self, s.b, 1, 0);
        }
        g.disarm();
        SoftDestroyCall(s, softVt);
        return ret;
    } else if (std::strncmp(reinterpret_cast<const char*>(mem), GB_GP(const char, 0x140c8cf75), 6) == 0) {
        // LoadRTTexture
        F<std::int32_t>(self, 0x1c) = F<std::int32_t>(mem, 0xc);
        F<std::int32_t>(self, 0x20) = F<std::int32_t>(mem, 0x8);
        F<std::int32_t>(self, 0x24) = F<std::int32_t>(mem, 0x18);
        F<std::uint8_t>(self, 0x2c) = F<std::uint8_t>(mem, 0x1c) != 0;
        F<std::int32_t>(self, 0x28) = F<std::int32_t>(mem, 0x14);
        std::int32_t mips = F<std::int32_t>(mem, 0x20);
        F<std::int32_t>(self, 0x38) = mips;
        std::int32_t format = F<std::int32_t>(mem, 0x10);
        if (F<std::uint8_t>(self, 0x68) != 0) {
            if (mips == 1) {
                F<std::int32_t>(self, 0x38) = 8;
                glTexParameteri(0xde1, 0x8191, 1);
            } else {
                glTexParameteri(0xde1, 0x8191, 0);
            }
        }
        std::int32_t memUsed = 0;
        if (F<std::int32_t>(mem, 0x20) > 0) {
            std::uint8_t* hdr = mem + 0x64;
            for (std::int32_t level = 0;;) {
                std::int64_t dataSize = F<std::int32_t>(hdr, 8);
                std::uint8_t* data = hdr + 0x18;
                std::uint8_t* px = static_cast<std::uint8_t*>(sub_140af2000(static_cast<std::uint64_t>(dataSize)));
                std::memcpy(px, data, static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(dataSize))));
                std::int32_t width = F<std::int32_t>(hdr, 4);
                std::int32_t height = F<std::int32_t>(hdr, 0);
                if (level == 0 && F<std::int32_t>(self, 0x30) != 2) {
                    glGenTextures(1, &F<unsigned int>(self, 0x18));
                    glBindTexture(0xde1, F<unsigned int>(self, 0x18));
                }
                bool freePx = true;
                if (format == 20000000) {  // RT_FORMAT_EMBEDDED_FILE
                    if (F<std::uint16_t>(px, 0) == 0xd8ff) {
                        SoftLocal s;
                        SoftInit(s, softVt);
                        OnUnwind g{[&] { SoftDestroyCall(s, softVt); }};
                        if (sub_1405dd240(s.b, px) == 0) {
                            sub_140305160(GB_GP(const char, 0x140c8cf80));  // "(Failed to load image inside of rttex)"
                            g.disarm();
                            SoftDestroyCall(s, softVt);
                            return 0;
                        }
                        sub_140af1fd0(px);
                        if (GB_VCALL(std::uint8_t(void*, void*, std::uint8_t, std::int32_t), self, 0x30)(self, s.b, 0,
                                                                                                         level) == 0) {
                            sub_140305160(GB_GP(const char, 0x140c8cfa7));  // "Failed to init from surface?"
                            g.disarm();
                            SoftDestroyCall(s, softVt);
                            return 0;
                        }
                        g.disarm();
                        SoftDestroyInline(s, softVt);
                        freePx = false;
                    } else {
                        glTexImage2D(0xde1, level, 0x8051, width, height, 0, 0x1907, 0x1401, px);
                    }
                } else if (static_cast<std::uint32_t>(F<std::int32_t>(mem, 0x10) - 0x8c00) <= 3) {
                    // compressed PVR texture: nothing uploaded in GL mode
                } else {
                    unsigned int colorType;
                    int internal;
                    if (F<std::uint8_t>(self, 0x2c) == 0) {
                        colorType = 0x1907;
                        internal = 0x8051;
                    } else {
                        bool premul;
                        if (F<std::int32_t>(self, 0x30) == 1) {
                            F<std::int32_t>(self, 0x34) = 2;
                            premul = true;
                        } else {
                            premul = F<std::int32_t>(self, 0x34) == 2;
                        }
                        if (premul) {
                            if (format == 0x8033) {
                                if (width > 0 && height > 0) {
                                    std::uint16_t* row = reinterpret_cast<std::uint16_t*>(px);
                                    for (std::int32_t r = 0; r != width; ++r) {
                                        for (std::uint32_t i = 0; i < static_cast<std::uint32_t>(height); ++i) {
                                            std::uint32_t p = row[i];
                                            std::uint32_t a = p & 0xf;
                                            std::uint32_t v = ((((p >> 12) * a) >> 4) << 12) | a |
                                                              (((((p >> 4) & 0xf) * a) >> 4) << 4) |
                                                              (((((p >> 8) & 0xf) * a) >> 4) << 8);
                                            row[i] = static_cast<std::uint16_t>(v);
                                        }
                                        row = reinterpret_cast<std::uint16_t*>(
                                            reinterpret_cast<std::uint8_t*>(row) +
                                            (2ull * static_cast<std::uint32_t>(height - 1) + 2));
                                    }
                                }
                            } else if (format == 0x1401) {
                                if (width > 0 && height > 0) {
                                    for (std::int32_t r = 0; r != width; ++r) {
                                        std::uint8_t* p = px;
                                        std::uint8_t* end = px + 4ull * static_cast<std::uint32_t>(height);
                                        do {
                                            std::uint32_t a = p[3];
                                            p[0] = static_cast<std::uint8_t>(p[0] * a / 0xffu);
                                            p[1] = static_cast<std::uint8_t>(p[1] * a / 0xffu);
                                            p[2] = static_cast<std::uint8_t>(p[2] * a / 0xffu);
                                            p += 4;
                                        } while (p != end);
                                    }
                                }
                            } else {
                                sub_1405c0d60(GB_GP(const char, 0x140c8cfc8));  // "Don't know how to premultiply this alpha"
                            }
                        }
                        colorType = 0x1908;
                        internal = 0x8058;
                    }
                    glTexImage2D(0xde1, level, internal, width, height, 0, colorType,
                                 static_cast<unsigned int>(format), px);
                }
                hdr = data + F<std::int32_t>(hdr, 8);
                if (freePx) sub_140af1fd0(px);
                memUsed += static_cast<std::int32_t>(dataSize);
                ++level;
                if (level >= F<std::int32_t>(mem, 0x20)) break;
            }
        }
        if (F<std::int32_t>(self, 0x30) != 2) {
            F<std::int32_t>(self, 0x44) = memUsed;
            char* app = sub_140008d50();
            F<std::int32_t>(app, 0x850) += F<std::int32_t>(self, 0x44);
        }
        sub_1405cdb00(self);
    } else {
        sub_1405c0d60(GB_GP(const char, 0x140c8cff1));  // "Surface: Unknown file type"
        return 0;
    }

    if (F<std::int32_t>(self, 0x18) == kNoTexture && F<std::int32_t>(self, 0x30) != 2) {
        sub_1405c0d60(GB_GP(const char, 0x140c8d010), F<char*>(self, 0x48));
        return 0;
    }
    sub_1405d4b90(self, F<std::uint8_t>(self, 0x70));
    return 1;
}

std::uint8_t Surface_LoadFile(void* self, RawString* fName, std::uint8_t addBasePath)
{
    if (fName->n == 0) {
        GB_VCALL(void(void*, void*, std::uint64_t, std::uint32_t), self, 0x38)(self, fName, 0, addBasePath);
        return 1;
    }
    F<std::uint8_t>(self, 0x71) = addBasePath;
    alignas(16) unsigned char fi[0x10];
    sub_1405cf1f0(fi, fName->p, fName->n, addBasePath);
    std::uint8_t* bytes = F<std::uint8_t*>(fi, 0);
    std::uint8_t r;
    if (bytes == nullptr) {
        sub_140305160(GB_GP(const char, 0x140c8d05b), fName->p);  // "Couldn't load surface %s"
        r = 0;
    } else {
        OnUnwind g{[&] {
            extern void sub_140b80cc0_wrap(void*);
        }};
        g.disarm();
        sub_140ad2440(At(self, 0x48), fName);
        F<std::int32_t>(self, 0x6c) = 1;
        std::int32_t size = F<std::int32_t>(fi, 8);
        void* fn = F<void*>(F<char*>(self, 0), 0x10);
        if (fn == GB_GP(void, 0x1405d8e10)) {
            r = sub_1405d4c60(self, F<void*>(fi, 0), size);
            if (r != 0) {
                F<float>(self, 0x7c) = static_cast<float>(F<std::int32_t>(self, 0x24));
                F<float>(self, 0x80) = static_cast<float>(F<std::int32_t>(self, 0x28));
            }
        } else {
            r = reinterpret_cast<std::uint8_t (*)(void*, void*, std::int32_t)>(fn)(self, F<void*>(fi, 0), size);
        }
    }
    if (void* p = F<void*>(fi, 0)) sub_140af1fd0(p);
    return r;
}

void Surface_ReloadImage(void* self)
{
    std::uint64_t len = F<std::uint64_t>(self, 0x50);
    std::uint8_t flag = F<std::uint8_t>(self, 0x71);
    const char* src = F<char*>(self, 0x48);
    RawString tmp;
    tmp.p = tmp.buf;
    std::uint64_t cap = len;
    char* dst = tmp.buf;
    if (len > 0xf) {
        dst = sub_140ad2550(&tmp, &cap, 0);
        tmp.p = dst;
        tmp.cap = cap;
        len = cap;
    }
    if (len == 0)
        dst[0] = src[0];
    else if (len + 1 != 0)
        std::memcpy(dst, src, len + 1);
    tmp.n = len;
    {
        OnUnwind g{[&] { sub_140acf650(&tmp); }};
        sub_1405d57c0(self, &tmp, flag);
        g.disarm();
    }
    StrFree(&tmp);
}

void Surface_Bind(void* self)
{
    if (F<std::int32_t>(self, 0x30) == 2) return;
    if (F<std::int32_t>(self, 0x18) == kNoTexture && F<std::uint64_t>(self, 0x50) != 0) {
        void* fn = F<void*>(F<char*>(self, 0), 0x40);
        if (fn == GB_GP(void, 0x1405d8ee0)) {
            std::uint64_t a = F<std::uint64_t>(self, 0x74);
            std::uint64_t b = F<std::uint64_t>(self, 0x7c);
            sub_1405d5dc0(self);
            F<std::uint64_t>(self, 0x74) = a;
            F<std::uint64_t>(self, 0x7c) = b;
        } else {
            reinterpret_cast<void (*)(void*)>(fn)(self);
        }
    }
    glBindTexture(0xde1, static_cast<unsigned int>(F<std::int32_t>(self, 0x18)));
}

void Surface_BlitEx(void* self, const float* dst, const float* src, std::uint32_t rgba, float rotation,
                    const float* vRotatePt)
{
    float dL = dst[0], dT = dst[1], dR = dst[2], dB = dst[3];
    float sL = src[0], sT = src[1], sR = src[2], sB = src[3];
    if (F<std::int32_t>(self, 0x18) == kNoTexture && F<std::uint64_t>(self, 0x50) == 0) return;
    if (0.0f > dB) return;
    if (dT > *GB_G(float*, 0x140d09990)) return;
    if (static_cast<std::uint8_t>(rgba) == 0) return;

    float L, T, R, B;
    if (F<std::uint8_t>(sub_140008d50(), 0x9f0) != 0) {
        L = CeilF(dL) + 0.0f;
        T = CeilF(dT) + 0.0f;
        B = CeilF(dB);
        R = CeilF(dR);
    } else {
        L = dL;
        T = dT;
        B = dB;
        R = dR;
    }
    if (*GB_G(std::uint8_t*, 0x140d09950) != 0) sub_1405c4ab0();
    sub_1405e3160();
    sub_1405d5eb0(self);
    if (rotation != 0.0f) {
        float rp[2];
        std::memcpy(rp, vRotatePt, 8);
        sub_1405c48a0(rotation, rp);
        sub_1405d43e0(self, rgba);
        float rx = vRotatePt[0], ry = vRotatePt[1];
        R = R - rx;
        B = B - ry;
        L = L - rx;
        T = T - ry;
    } else {
        sub_1405d43e0(self, rgba);
    }
    FillBlitArrays(self, L, T, R, B, sL, sT, sR, sB);
    DrawQuad(BlitVerts(), BlitTex());
    if (rgba != 0xffffffffu || F<std::uint8_t>(self, 0x2c) != 0 || F<std::int32_t>(self, 0x34) != 0) RemoveBlend(self);
    if (rotation != 0.0f) PopRotation();
}

void Surface_BlitEx_white(void* self, const float* dst)
{
    float dL = dst[0], dT = dst[1], dR = dst[2], dB = dst[3];
    if (F<std::int32_t>(self, 0x18) == kNoTexture && F<std::uint64_t>(self, 0x50) == 0) return;
    if (0.0f > dB) return;
    if (dT > *GB_G(float*, 0x140d09990)) return;

    float L, T, R, B;
    if (F<std::uint8_t>(sub_140008d50(), 0x9f0) != 0) {
        L = CeilF(dL) + 0.0f;
        T = CeilF(dT) + 0.0f;
        B = CeilF(dB);
        R = CeilF(dR);
    } else {
        L = dL;
        T = dT;
        B = dB;
        R = dR;
    }
    if (*GB_G(std::uint8_t*, 0x140d09950) != 0) sub_1405c4ab0();
    sub_1405e3160();
    sub_1405d5eb0(self);
    sub_1405d43e0(self, 0xffffffffu);
    FillBlitArrays(self, L, T, R, B, 0.0f, 0.0f, GB_G(float, 0x140c8d690), GB_G(float, 0x140c8d690));
    DrawQuad(BlitVerts(), BlitTex());
    if (F<std::uint8_t>(self, 0x2c) != 0 || F<std::int32_t>(self, 0x34) != 0) RemoveBlend(self);
}

void Surface_Blit(void* self, float x, float y, std::uint32_t rgba, float rotation, const float* vRotatePt)
{
    if (F<std::int32_t>(self, 0x18) == kNoTexture && F<std::uint64_t>(self, 0x50) == 0) return;
    if (F<std::uint8_t>(sub_140008d50(), 0x9f0) != 0) {
        x = CeilF(x);
        y = CeilF(y);
    }
    std::uint8_t ortho = *GB_G(std::uint8_t*, 0x140d09950);
    if (rotation != 0.0f) {
        x = x - vRotatePt[0];
        y = y - vRotatePt[1];
        if (ortho != 0) sub_1405c4ab0();
        sub_1405e3160();
        sub_1405d5eb0(self);
        float rp[2];
        std::memcpy(rp, vRotatePt, 8);
        sub_1405c48a0(rotation, rp);
    } else {
        if (ortho != 0) sub_1405c4ab0();
        sub_1405e3160();
        sub_1405d5eb0(self);
    }
    sub_1405d43e0(self, rgba);

    float ow = static_cast<float>(F<std::int32_t>(self, 0x24));
    float oh = static_cast<float>(F<std::int32_t>(self, 0x28));
    alignas(16) float v[12];
    alignas(16) float t[8];
    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    v[3] = ow + x;
    v[4] = y;
    v[5] = 0.0f;
    v[6] = ow + x;
    v[7] = oh + y;
    v[8] = 0.0f;
    v[9] = x;
    v[10] = oh + y;
    v[11] = 0.0f;
    float texW = ow / static_cast<float>(F<std::int32_t>(self, 0x1c));
    float texH = oh / static_cast<float>(F<std::int32_t>(self, 0x20));
    t[0] = 0.0f;
    t[1] = 1.0f;
    t[2] = texW;
    t[3] = 1.0f;
    t[4] = texW;
    t[5] = 1.0f - texH;
    t[6] = 0.0f;
    t[7] = 1.0f - texH;
    DrawQuad(v, t);
    if (F<std::uint8_t>(self, 0x2c) != 0 || rgba != 0xffffffffu || F<std::int32_t>(self, 0x34) != 0) RemoveBlend(self);
    if (rotation != 0.0f) PopRotation();
}

void Surface_OnLoadSurfaces(void* self)
{
    if (F<std::int32_t>(self, 0x18) != kNoTexture) return;
    std::int32_t method = F<std::int32_t>(self, 0x6c);
    if (method == 3) {
        std::int32_t w = F<std::int32_t>(self, 0x24);
        if (w == 0) return;
        std::int32_t h = F<std::int32_t>(self, 0x28);
        void* fn = F<void*>(F<char*>(self, 0), 0x28);
        if (fn == GB_GP(void, 0x1405d95b0)) {
            sub_1405ce0d0(self, w, h);
            F<float>(self, 0x7c) = static_cast<float>(F<std::int32_t>(self, 0x24));
            F<float>(self, 0x80) = static_cast<float>(F<std::int32_t>(self, 0x28));
        } else {
            reinterpret_cast<void (*)(void*, std::int32_t, std::int32_t)>(fn)(self, w, h);
        }
        return;
    }
    if (method == 4) {
        std::int32_t w = F<std::int32_t>(self, 0x24);
        if (w == 0) return;
        if (!GlesFlag()) {
            sub_1405c0d60(GB_GP(const char, 0x140c8d0b0));  // render targets require the shader pipeline
            return;
        }
        std::int32_t h = F<std::int32_t>(self, 0x28);
        GB_VCALL(void(void*), self, 0x38)(self);  // Kill()
        std::int32_t texW = F<std::int32_t>(self, 0x1c);
        F<std::uint64_t>(self, 0x24) = 0;
        F<std::int32_t>(self, 0x6c) = 4;
        if (texW == 0) sub_1405cdc40(self);
        F<std::int32_t>(self, 0x1c) = w;
        F<std::int32_t>(self, 0x20) = h;
        F<std::int32_t>(self, 0x24) = w;
        F<std::int32_t>(self, 0x28) = h;
        if (F<std::int32_t>(self, 0x30) != 2) {
            glGenTextures(1, &F<unsigned int>(self, 0x18));
            glBindTexture(0xde1, F<unsigned int>(self, 0x18));
        }
        glTexImage2D(0xde1, 0, 0x1908, w, h, 0, 0x1908, 0x1401, nullptr);
        glTexParameteri(0xde1, 0x2801, 0x2601);
        glTexParameteri(0xde1, 0x2800, 0x2601);
        glTexParameteri(0xde1, 0x2802, 0x812f);
        glTexParameteri(0xde1, 0x2803, 0x812f);
        F<std::uint8_t>(self, 0x2c) = 1;
        F<std::int32_t>(self, 0x38) = 1;
        F<std::int32_t>(self, 0x44) = (h * w) << 2;
        char* app = sub_140008d50();
        F<std::int32_t>(app, 0x850) += F<std::int32_t>(self, 0x44);
        unsigned int tex = F<unsigned int>(self, 0x18);
        if (sub_1405e0f60() != 0) {
            int prev = 0;
            glGetIntegerv(0x8ca6, &prev);
            unsigned int fbo = 0;
            GB_G(GlGenFb, 0x140df0ab8)(1, &fbo);
            GB_G(GlBindFb, 0x140df0ab0)(0x8d40, fbo);
            GB_G(GlFbTex2D, 0x140df0aa8)(0x8d40, 0x8ce0,
                                                                                                   0xde1, tex, 0);
            unsigned int status = GB_G(GlCheckFb, 0x140df0aa0)(0x8d40);
            GB_G(GlBindFb, 0x140df0ab0)(0x8d40, static_cast<unsigned int>(prev));
            if (status == 0x8cd5) {
                F<unsigned int>(self, 0x3c) = fbo;
                if (fbo != 0) return;
                GB_VCALL(void(void*), self, 0x38)(self);
                return;
            }
            sub_1405c0d60(GB_GP(const char, 0x140c8d130), status, w, h);
            (*GB_G(GlGenFb*, 0x140d04940))(1, &fbo);
        }
        F<unsigned int>(self, 0x3c) = 0;
        GB_VCALL(void(void*), self, 0x38)(self);
        return;
    }
    if (method == 1) {
        void* fn = F<void*>(F<char*>(self, 0), 0x40);
        if (fn == GB_GP(void, 0x1405d8ee0)) {
            std::uint64_t a = F<std::uint64_t>(self, 0x74);
            std::uint64_t b = F<std::uint64_t>(self, 0x7c);
            sub_1405d5dc0(self);
            F<std::uint64_t>(self, 0x74) = a;
            F<std::uint64_t>(self, 0x7c) = b;
        } else {
            reinterpret_cast<void (*)(void*)>(fn)(self);
        }
    }
}

void Surface_ReapplySmoothing(void* self)
{
    sub_1405d4b90(self, F<std::uint8_t>(self, 0x70));
}

void Surface_SetSmoothingOff(void* self)
{
    std::int32_t id = F<std::int32_t>(self, 0x18);
    if (id == kNoTexture) {
        if (F<std::uint64_t>(self, 0x50) == 0) {
            F<std::uint8_t>(self, 0x70) = 0;
            return;
        }
        if (F<std::int32_t>(self, 0x30) != 2) {
            void* fn = F<void*>(F<char*>(self, 0), 0x40);
            if (fn == GB_GP(void, 0x1405d8ee0)) {
                std::uint64_t b = F<std::uint64_t>(self, 0x7c);
                std::uint64_t a = F<std::uint64_t>(self, 0x74);
                sub_1405d5dc0(self);
                id = F<std::int32_t>(self, 0x18);
                F<std::uint64_t>(self, 0x7c) = b;
                F<std::uint64_t>(self, 0x74) = a;
            } else {
                reinterpret_cast<void (*)(void*)>(fn)(self);
                id = F<std::int32_t>(self, 0x18);
            }
            glBindTexture(0xde1, static_cast<unsigned int>(id));
        }
    } else if (F<std::int32_t>(self, 0x30) != 2) {
        glBindTexture(0xde1, static_cast<unsigned int>(id));
    }
    glTexParameteri(0xde1, 0x2800, 0x2600);
    glTexParameteri(0xde1, 0x2801, 0x2600);
    F<std::uint8_t>(self, 0x70) = 0;
}

}  // namespace proton

GB_HOOK(0x1405d4300, proton::Surface_ctor)
GB_HOOK(0x1405d43e0, proton::Surface_ApplyBlendingMode)
GB_HOOK(0x1405d4650, proton::Surface_BlitScaledWithRotatePoint)
GB_HOOK(0x1405d4b90, proton::Surface_SetSmoothing)
GB_HOOK(0x1405d4c60, proton::Surface_LoadFileFromMemory)
GB_HOOK(0x1405d57c0, proton::Surface_LoadFile)
GB_HOOK(0x1405d5dc0, proton::Surface_ReloadImage)
GB_HOOK(0x1405d5eb0, proton::Surface_Bind)
GB_HOOK(0x1405d5f60, proton::Surface_BlitEx)
GB_HOOK(0x1405d6610, proton::Surface_BlitEx_white)
GB_HOOK(0x1405d6b40, proton::Surface_Blit)
GB_HOOK(0x1405d6fe0, proton::Surface_OnLoadSurfaces)
GB_HOOK(0x1405d73e0, proton::Surface_ReapplySmoothing)
GB_HOOK(0x1405d73f0, proton::Surface_SetSmoothingOff)
