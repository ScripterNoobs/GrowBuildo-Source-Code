// Batch pr-0362 (index 361): proton-sdk-engine 0x1405c2b90..0x1405c4ed0.
//
// Proton SDK shared/util/RenderUtils.cpp, GLESUtils.cpp and ResourceUtils.cpp
// functions as built (LTO) into Growbuildo.exe.  The rt* GL wrappers are
// inlined: when the GLES-emulation flag (byte behind refptr 0x140d098c0) is
// set, the wrapper only updates the cached GL state block (refptr
// 0x140d04970), otherwise it calls the OpenGL import; the flag is re-read
// after every GL call exactly like the original.  g_screenSizeX/Y are read
// through their refptrs 0x140d099a0 / 0x140d099b0, GetPrimaryGLX/Y through
// 0x140d049f0 / 0x140d04a00.  All bodies were translated from the
// disassembly (out/cache/text.dis); float constants are read from their
// original .rdata locations.
//
// 0x1405c2b90 (BaseApp::OnMessage) is not converted here, see the manifest.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_361_types.hpp"

extern "C" {
void sub_140ad2260(void* str, std::uint64_t n);                 // string::reserve
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                         // string::_M_mutate
void sub_140acf650(void* str) noexcept;                         // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                 // string::_M_assign
bool sub_140621c50();                                           // IsDesktop
void sub_140088ca0(void* sig, void* arg);                       // Variant on-changed signal
void sub_140622750(void* variant) noexcept;                     // Variant::~Variant
void* sub_140008d50();                                          // GetBaseApp
void sub_14008d190(void* sig, void* arg);                       // signal<void(VariantList*)>
void sub_1405c0910(float aspect);                               // GenerateSetPerspectiveFOV (constprop)
void sub_140089660(void* sig);                                  // signal<void()>
void sub_1405e18c0(float degrees);                              // rtRotatef(deg,0,0,1) emulation
void sub_1405e17e0();                                           // rtPushMatrix emulation
void sub_1405e1850();                                           // rtLoadIdentity emulation
void sub_1405e3160();                                           // g_globalBatcher.Flush()
void sub_1405c0880();                                           // RotateGLIfNeeded
void sub_1405e0e40(float* product, const float* a, const float* b);  // matmul
bool sub_1405e0f60();
bool sub_1405e1e60();
void sub_1405c4ab0();                                           // SetupOrtho (body)
}

extern "C" {
__declspec(dllimport) void __stdcall glPushMatrix(void);
__declspec(dllimport) void __stdcall glTranslatef(float x, float y, float z);
__declspec(dllimport) void __stdcall glRotatef(float angle, float x, float y, float z);
__declspec(dllimport) void __stdcall glMatrixMode(unsigned int mode);
__declspec(dllimport) void __stdcall glLoadIdentity(void);
__declspec(dllimport) void __stdcall glScalef(float x, float y, float z);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glEnableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glDisableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glCullFace(unsigned int mode);
__declspec(dllimport) void __stdcall glOrtho(double l, double r, double b, double t, double n,
                                             double f);
__declspec(dllimport) void __stdcall glDepthMask(unsigned char flag);
__declspec(dllimport) void __stdcall glLineWidth(float width);
__declspec(dllimport) void __stdcall glHint(unsigned int target, unsigned int mode);
__declspec(dllimport) void __stdcall glVertexPointer(int size, unsigned int type, int stride,
                                                     const void* pointer);
__declspec(dllimport) void __stdcall glColor4f(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glDrawArrays(unsigned int mode, int first, int count);
}

namespace proton {

using batch361::At361;
using batch361::CxxString;
using batch361::GlState361;
using batch361::GlesFlagPtr361;
using batch361::ProtonVariant361;
using batch361::ProtonVariantList361;
using batch361::Vec2f;

namespace {

inline int& ScreenX() { return *GB_G(int*, 0x140d099a0); }        // g_screenSizeX
inline int& ScreenY() { return *GB_G(int*, 0x140d099b0); }        // g_screenSizeY
inline float ConstF(std::uint64_t va) { return GB_G(float, va); }
inline float ConstOne() { return GB_G(float, 0x140c8cc78); }      // 1.0f

// Address of the current matrix of the current mode in the GLES state block.
inline float* EmuCurMatrix(std::uint8_t* s) {
    std::int64_t base = static_cast<std::int64_t>(At361<std::int32_t>(s, 0x100c)) * 0x804;
    std::int64_t top = At361<std::int32_t>(s, base + 0x804);
    return reinterpret_cast<float*>(s + base + (top << 6) + 4);
}

}  // namespace

// 0x1405c3a10: std::string StripColorCodes(const std::string text)
// (text passed by hidden reference, result through rcx).
CxxString* StripColorCodes(CxxString* out, const CxxString* text) {
    out->buf[0] = 0;
    out->length = 0;
    out->ptr = out->buf;
    struct Guard {
        CxxString* s;
        bool armed;
        ~Guard() {
            if (armed) sub_140acf650(s);
        }
    } guard{out, true};
    sub_140ad2260(out, text->length);
    std::uint64_t n = text->length;
    if (static_cast<std::int32_t>(n) > 0) {
        std::int32_t i = 0;
        for (;;) {
            char c = text->ptr[static_cast<std::int64_t>(i)];
            if (c == '`') {
                std::int32_t j = i + 1;
                i += 2;
                if (text->ptr[static_cast<std::int64_t>(j)] != 0) {
                    if (i >= static_cast<std::int32_t>(n)) break;
                    continue;
                }
                i = j;
                if (i < static_cast<std::int32_t>(n)) continue;
                break;
            }
            // final += c  (inline push_back)
            char* p = out->ptr;
            std::uint64_t len = out->length;
            std::uint64_t cap = (out->buf == p) ? 15 : out->capacity;
            if (cap < len + 1) {
                sub_140ad25d0(out, len, 0, nullptr, 1);
                p = out->ptr;
            }
            p[len] = c;
            i += 1;
            out->ptr[len + 1] = 0;
            out->length = len + 1;
            n = text->length;
            if (i >= static_cast<std::int32_t>(n)) break;
        }
    }
    guard.armed = false;
    return out;
}

// 0x1405c3b10: int GetDevicePixelsPerInchDiagonal() - the LTO-built decision
// tree of the size guesses (static cache at 0x140df0824), followed literally.
std::int32_t GetDevicePixelsPerInchDiagonal() {
    std::int32_t& cache = GB_G(std::int32_t, 0x140df0824);
    if (cache != 0) return cache;
    int* px = GB_G(int*, 0x140d099a0);
    int* py = GB_G(int*, 0x140d099b0);
    const std::int32_t x = *px;
    const std::int32_t y = *py;
    std::int32_t t;

    if (x == 0x280) goto L3c10;
    if (x == 0x3c0) goto L3c40;
    if (x == 0x470) goto L3cf0;
    if (x == 0x400) goto L3d10;
    if (x != 0x300) goto L3cca;
    if (y != 0x400) goto L3cca;
    cache = 0x84;
L3b85:
    if (x != 0x500) goto L3d7f;
L3ba0:
    if (y == 0x2d0) goto L3d00;
    if (y != 0x320) goto L3bc0;
L3bb2:
    cache = 0xd8;
L3bc0:
    if (cache != 0) return cache;
    cache = 0xa3;
    if (sub_140621c50()) return 0xa3;
    if (static_cast<float>(x) < ConstF(0x140c8cc50)) return 0xa3;   // 1920.0f
L3bfc:
    cache = 0x1bd;
    return 0x1bd;
L3c10:
    if (y == 0x3c0) goto L3d00;
    if (y == 0x470) goto L3d00;
L3c26:
    if (y != 0x1e0) goto L3bc0;
L3c2d:
    cache = 0xeb;
    goto L3bc0;
L3c40:
    if (y == 0x280) goto L3d00;
L3c4b:
    if (y != 0x1e0) goto L3d3f;
    cache = 0xeb;
    if (x == 0x400) goto L3bc0;
    if (x == 0x258) goto L3bc0;
    if (x != 0x780) goto L3dbc;
L3c90:
    if (*py != 0x438) goto L3bc0;
    if (sub_140621c50()) goto L3bc0;
    goto L3bfc;
L3cca:
    if (x != 0x800) goto L3e05;
    if (y != 0x600) goto L3c26;
    cache = 0x108;
    goto L3bc0;
L3cf0:
    if (y != 0x280) goto L3d60;
L3d00:
    cache = 0x146;
    goto L3bc0;
L3d10:
    if (y == 0x300) goto L3d70;
    if (y == 0x1e0) goto L3c2d;
    if (y != 0x258) goto L3bc0;
L3d30:
    cache = 0xa9;
    goto L3bc0;
L3d3f:
    if (x != 0x258) goto L3e37;
    if (y != 0x400) goto L3bc0;
    goto L3d30;
L3d60:
    if (y != 0x400) goto L3c4b;
    goto L3bc0;
L3d70:
    cache = 0x84;
    goto L3bc0;
L3d7f:
    if (x != 0x702) goto L3d97;
L3d87:
    if (y != 0x438) goto L3bc0;
    goto L3bfc;
L3d97:
    if (x == 0x704) goto L3d87;
    if (x != 0x438) goto L3dd9;
    if (((static_cast<std::uint32_t>(*py) - 0x702u) & 0xfffffffdu) == 0) goto L3bfc;
    goto L3bc0;
L3dbc:
    if (x == 0x4b0) goto L3bc0;
    if (x == 0x450) goto L3bc0;
    goto L3b85;
L3dd9:
    if (x != 0xa00) goto L3e90;
    if (*py != 0x5a0) goto L3bc0;
L3df1:
    cache = 0x226;
    return 0x226;
L3e05:
    if (x == 0x140) goto L3c26;
    if (x != 0x1e0) goto L3ec4;
    if (y != 0x140) goto L3c26;
    cache = 0xa3;
    goto L3bc0;
L3e37:
    if (x != 0x780) goto L3e62;
    if (y != 0x4b0) goto L3e55;
L3e46:
    cache = 0x111;
    goto L3c90;
L3e55:
    if (y != 0x450) goto L3c90;
    goto L3e46;
L3e62:
    if (x == 0x4b0) goto L3e76;
    if (x != 0x450) goto L3d7f;
L3e76:
    if (y != 0x780) goto L3bc0;
    cache = 0x111;
    goto L3bc0;
L3e90:
    if (x != 0x5a0) goto L3ee7;
    t = *py;
    if (t == 0xa00) goto L3df1;
    if (t != 0x958) goto L3bc0;
L3eb0:
    cache = 0x258;
    return 0x258;
L3ec4:
    if (x != 0x500) goto L3f0e;
    if (y == 0x320) goto L3bb2;
    if (y == 0x1e0) goto L3c2d;
    goto L3ba0;
L3ee7:
    if (x != 0x958) goto L3efd;
    if (*py != 0x5a0) goto L3bc0;
    goto L3eb0;
L3efd:
    if (x == 0x780) goto L3c90;
    goto L3bc0;
L3f0e:
    if (x != 0x320) goto L3f26;
    if (y != 0x500) goto L3c2d;
    goto L3bb2;
L3f26:
    if (x != 0x356) goto L3c4b;
    cache = (y == 0x1e0) ? 0xeb : 0x109;
    goto L3bc0;
}

// 0x1405c3f50: CL_Vec2f GetScreenSize()
Vec2f* GetScreenSize(Vec2f* result) {
    int y = ScreenY();
    int x = ScreenX();
    result->x = static_cast<float>(x);
    result->y = static_cast<float>(y);
    return result;
}

// 0x1405c3f80: bool IsLargeScreen()
bool IsLargeScreen() {
    if (ScreenX() > 0x1e0) return true;
    return ScreenY() > 0x1e0;
}

// 0x1405c3fb0: void SetIsUsingNativeUI(bool bNew)
void SetIsUsingNativeUI(bool bNew) {
    std::uint8_t& g = GB_G(std::uint8_t, 0x140df07e0);  // g_usingNativeUI
    std::uint8_t nb = static_cast<std::uint8_t>(bNew);
    if (g == nb) return;
    g = nb;

    // VariantList v((uint32)bNew);  -- temporary Variant(uint32)
    ProtonVariant361 tmp;
    tmp.type = 5;  // VARIANT_UINT32
    tmp.str.ptr = tmp.str.buf;
    tmp.str.buf[0] = 0;
    tmp.str.length = 0;
    tmp.sig_on_changed = nullptr;
    std::uint32_t val = nb;
    std::memcpy(tmp.var, &val, 4);
    bool tmp_alive = true;
    struct TmpGuard {
        ProtonVariant361* v;
        bool* alive;
        ~TmpGuard() {
            if (*alive) sub_140622750(v);
        }
    } tmp_guard{&tmp, &tmp_alive};

    ProtonVariantList361 list;
    for (int i = 0; i < 8; ++i) {
        ProtonVariant361& v = list.v[i];
        if (i != 0) v.type = 0;
        v.str.ptr = v.str.buf;
        v.str.buf[0] = 0;
        v.str.length = 0;
        v.sig_on_changed = nullptr;
    }
    struct ListGuard {
        ProtonVariantList361* l;
        ~ListGuard() {
            for (int i = 8; i > 0;) sub_140622750(&l->v[--i]);
        }
    } list_guard{&list};

    // m_variant[0] = v  (inline Variant::operator=)
    ProtonVariant361& v0 = list.v[0];
    v0.type = 5;
    std::memcpy(&v0.pvoid, reinterpret_cast<const std::uint8_t*>(&tmp) + 8, sizeof(v0.pvoid));
    std::memcpy(v0.var, tmp.var, 16);
    sub_140ad2440(&v0.str, &tmp.str);
    if (v0.sig_on_changed != nullptr)
        sub_140088ca0(At361<void*>(v0.sig_on_changed, 8), &v0);
    tmp_alive = false;
    sub_140622750(&tmp);

    // GetBaseApp()->m_sig_native_input_state_changed(&v);
    void* app = sub_140008d50();
    sub_14008d190(At361<void*>(app, 0x1a8), &list);
}

// 0x1405c42f0: SetupScreenInfo(x, y, orientation = 0) (constprop) with the
// inlined RecomputeAspectRatioStuff variant and BaseApp::OnScreenSizeChange.
void SetupScreenInfo_constprop(std::int32_t x, std::int32_t y) {
    float fx = static_cast<float>(x);
    *GB_G(int*, 0x140d099a0) = x;
    *GB_G(int*, 0x140d099b0) = y;
    *GB_G(std::int32_t*, 0x140d09960) = 0;  // g_orientation
    float& ratio = GB_G(float, 0x140df0a80);  // g_forceAspectRatio

    if (fx == 0.0f || 0.0f == ratio) {
        GB_G(std::uint64_t, 0x140df07d8) = 0;
        GB_G(std::uint64_t, 0x140df07d0) = 0x3f8000003f800000ull;
    } else {
        float px = static_cast<float>(*GB_G(int*, 0x140d049f0));
        float py = static_cast<float>(*GB_G(int*, 0x140d04a00));
        float fy = static_cast<float>(y);
        float r = fx / fy;
        float base = px / py;
        r = r / base;
        float one = ConstOne();
        ratio = r;
        if (!(r >= one)) {
            GB_G(std::int32_t, 0x140df07dc) = 0;
            GB_G(float, 0x140df07d4) = one;
            float t3 = (fx * r) / fx;
            float t2 = (px - r * px) * ConstF(0x140c8cc00);  // 0.5f
            GB_G(float, 0x140df07d8) = t2;
            GB_G(float, 0x140df07d0) = t3;
        } else {
            GB_G(float, 0x140df07d0) = one;
            GB_G(std::int32_t, 0x140df07d8) = 0;
            GB_G(float, 0x140df07d4) = (fy / r) / fy;
            GB_G(float, 0x140df07dc) = (py - py / r) * ConstF(0x140c8cc00);
        }
    }
    if (*GB_G(std::uint8_t*, 0x140d09940) == 0) return;  // IsBaseAppInitted()
    void* app = sub_140008d50();
    auto fn = GB_VCALL(void(void*), app, 0x50);         // OnScreenSizeChange
    if (fn != GB_FNP(void(void*), 0x1405c0d20)) {
        fn(app);
        return;
    }
    sub_1405c0910(static_cast<float>(*GB_G(int*, 0x140d099a0)) /
                  static_cast<float>(*GB_G(int*, 0x140d099b0)));
    sub_140089660(At361<void*>(app, 0x148));            // m_sig_onScreenSizeChanged()
}

// 0x1405c44d0: uint32 ColorCombineMix(uint32 c1, uint32 c2, float progress)
std::uint32_t ColorCombineMix(std::uint32_t c1, std::uint32_t c2, float progress) {
    float f1b1 = static_cast<float>(static_cast<std::int32_t>((c1 >> 8) & 0xff));
    float f1b2 = static_cast<float>(static_cast<std::int32_t>((c1 >> 16) & 0xff));
    float f1b0 = static_cast<float>(static_cast<std::int32_t>(c1 & 0xff));
    float f1b3 = static_cast<float>(static_cast<std::int32_t>(c1 >> 24));
    std::int32_t b3 = static_cast<std::int32_t>(
        (static_cast<float>(static_cast<std::int32_t>(c2 >> 24)) - f1b3) * progress + f1b3);
    std::int32_t b0 = static_cast<std::int32_t>(
        (static_cast<float>(static_cast<std::int32_t>(c2 & 0xff)) - f1b0) * progress + f1b0);
    std::int32_t b1 = static_cast<std::int32_t>(
        (static_cast<float>(static_cast<std::int32_t>((c2 >> 8) & 0xff)) - f1b1) * progress +
        f1b1);
    std::int32_t b2 = static_cast<std::int32_t>(
        (static_cast<float>(static_cast<std::int32_t>((c2 >> 16) & 0xff)) - f1b2) * progress +
        f1b2);
    std::uint32_t r = static_cast<std::uint32_t>(b3) << 24;
    r += static_cast<std::uint32_t>(b0);
    r += static_cast<std::uint32_t>(b1) << 8;
    r += static_cast<std::uint32_t>(b2) << 16;
    return r;
}

// 0x1405c4590: uint32 ColorCombine(uint32 c1, uint32 c2, float alphaMod)
std::uint32_t ColorCombine(std::uint32_t c1, std::uint32_t c2, float alphaMod) {
    std::int32_t b0, b1, b2, b3;
    if (c2 != 0xffffffffu) {
        b1 = static_cast<std::int32_t>((c1 >> 8) & 0xff) -
             static_cast<std::int32_t>(((c2 >> 8) & 0xff) ^ 0xff);
        b2 = static_cast<std::int32_t>((c1 >> 16) & 0xff) -
             static_cast<std::int32_t>((~(c2 >> 16)) & 0xff);
        b0 = static_cast<std::int32_t>(c1 & 0xff) - static_cast<std::int32_t>((~c2) & 0xff);
        b3 = static_cast<std::int32_t>(c1 >> 24) + static_cast<std::int32_t>(c2 >> 24) - 0xff;
        if (b0 < 0) b0 = 0;
        if (b1 < 0) b1 = 0;
        if (b2 < 0) b2 = 0;
        if (b3 < 0) b3 = 0;
    } else {
        if (alphaMod == ConstOne()) return c1;
        b2 = static_cast<std::int32_t>((c1 >> 16) & 0xff);
        b3 = static_cast<std::int32_t>(c1 >> 24);
        b1 = static_cast<std::int32_t>((c1 >> 8) & 0xff);
        b0 = static_cast<std::int32_t>(c1 & 0xff);
    }
    std::uint32_t r = (static_cast<std::uint32_t>(b1) << 8) + (static_cast<std::uint32_t>(b2) << 16);
    r += static_cast<std::uint32_t>(b3) << 24;
    std::int32_t a = static_cast<std::int32_t>(static_cast<float>(b0) * alphaMod);
    return r + static_cast<std::uint8_t>(a);
}

// 0x1405c4660: ColorCombine(c1, c2) with alphaMod == 1 folded (constprop).
std::uint32_t ColorCombine_noalpha(std::uint32_t c1, std::uint32_t c2) {
    if (c2 == 0xffffffffu) return c1;
    std::int32_t b1 = static_cast<std::int32_t>((c1 >> 8) & 0xff) -
                      static_cast<std::int32_t>(((c2 >> 8) & 0xff) ^ 0xff);
    std::int32_t b2 = static_cast<std::int32_t>((c1 >> 16) & 0xff) -
                      static_cast<std::int32_t>((~(c2 >> 16)) & 0xff);
    std::int32_t b0 = static_cast<std::int32_t>(c1 & 0xff) - static_cast<std::int32_t>((~c2) & 0xff);
    std::int32_t b3 = static_cast<std::int32_t>(c1 >> 24) + static_cast<std::int32_t>(c2 >> 24) - 0xff;
    if (b1 < 0) b1 = 0;
    std::uint32_t r = static_cast<std::uint32_t>(b1) << 8;
    if (b2 < 0) b2 = 0;
    r += static_cast<std::uint32_t>(b2) << 16;
    if (b3 < 0) b3 = 0;
    r += static_cast<std::uint32_t>(b3) << 24;
    if (b0 < 0) b0 = 0;
    std::int32_t a = static_cast<std::int32_t>(static_cast<float>(b0));
    return static_cast<std::uint8_t>(a) + r;
}

// 0x1405c4700: ColorCombine(c, 0xffffffff, alphaMod) (constprop): scales the
// low (alpha) byte.
std::uint32_t ColorCombine_white(std::uint32_t c, float alphaMod) {
    if (alphaMod == ConstOne()) return c;
    std::int32_t a = static_cast<std::int32_t>(
        static_cast<float>(static_cast<std::int32_t>(c & 0xff)) * alphaMod);
    return static_cast<std::uint8_t>(a) + (c & 0xffffff00u);
}

// 0x1405c4730: float iPhoneMapY(float y)
float iPhoneMapY(float y) {
    std::int32_t v = static_cast<std::int32_t>(static_cast<float>(ScreenY()) * y);
    return static_cast<float>(v) / ConstF(0x140c8cc74);  // 320.0f
}

// 0x1405c4760: float iPhoneMapX(float x)
float iPhoneMapX(float x) {
    std::int32_t v = static_cast<std::int32_t>(static_cast<float>(ScreenX()) * x);
    return static_cast<float>(v) / ConstF(0x140c8cc70);  // 480.0f
}

// 0x1405c4790: CL_Vec2f iPhoneMap(2, 10) (constprop)
Vec2f* iPhoneMap_2_10(Vec2f* result) {
    int y = ScreenY();
    int x = ScreenX();
    const float* mul = GB_GP(float, 0x140c8cc60);  // {2.0, 10.0}
    const float* div = GB_GP(float, 0x140c8cc70);  // {480.0, 320.0}
    float lx = (static_cast<float>(x) * mul[0]) / div[0];
    float ly = (static_cast<float>(y) * mul[1]) / div[1];
    result->x = static_cast<float>(static_cast<std::int32_t>(lx));
    result->y = static_cast<float>(static_cast<std::int32_t>(ly));
    return result;
}

// 0x1405c47e0: float iPadMapY(float y)
float iPadMapY(float y) {
    std::int32_t v = static_cast<std::int32_t>(static_cast<float>(ScreenY()) * y);
    return static_cast<float>(v) / ConstF(0x140c8cc80);  // 768.0f
}

// 0x1405c4810: float iPadMapX(float x)
float iPadMapX(float x) {
    std::int32_t v = static_cast<std::int32_t>(static_cast<float>(ScreenX()) * x);
    return static_cast<float>(v) * ConstF(0x140c8cc84);  // 1/1024
}

// 0x1405c4840: CL_Vec2f iPadMap(float x, float y)
Vec2f* iPadMap(Vec2f* result, float x, float y) {
    float fx = (static_cast<float>(ScreenX()) * x) * ConstF(0x140c8cc84);
    float fy = (static_cast<float>(ScreenY()) * y) / ConstF(0x140c8cc80);
    result->x = static_cast<float>(static_cast<std::int32_t>(fx));
    result->y = static_cast<float>(static_cast<std::int32_t>(fy));
    return result;
}

// 0x1405c4890: 16-byte struct copy (rtRectf / CL_Rectf copy), returns dst.
void* Copy16(void* dst, const void* src) {
    std::memcpy(dst, src, 16);
    return dst;
}

namespace {

// Inlined rtTranslatef(x, y, 0) of the GLES emulation (current = current * T),
// per-lane operation order as in the original SSE sequence.
void EmuTranslate(std::uint8_t* s, float x, float y) {
    float* m = EmuCurMatrix(s);
    const float z = 0.0f;
    const float w = 1.0f;
    float n[16];
    for (int k = 0; k < 4; ++k) {
        float c0 = m[k], c1 = m[4 + k], c2 = m[8 + k], c3 = m[12 + k];
        n[k] = ((c0 + c1 * 0.0f) + c2 * 0.0f) + c3 * 0.0f;
        n[4 + k] = ((c1 + c0 * 0.0f) + c2 * 0.0f) + c3 * 0.0f;
        n[8 + k] = ((c1 * 0.0f + c0 * 0.0f) + c2) + c3 * 0.0f;
        n[12 + k] = c3 * w + ((c1 * y + c0 * x) + c2 * z);
    }
    std::memcpy(m, n, sizeof(n));
}

}  // namespace

// 0x1405c48a0: void PushRotationMatrix(float rotationDegrees, CL_Vec2f vRotatePt)
void PushRotationMatrix(float degrees, const Vec2f* pt) {
    std::uint8_t* flag = GlesFlagPtr361();
    if (*flag != 0) {
        // rtPushMatrix (emulation, inlined)
        std::uint8_t* s = GlState361();
        std::int64_t base = static_cast<std::int64_t>(At361<std::int32_t>(s, 0x100c)) * 0x804;
        std::int32_t top = At361<std::int32_t>(s, base + 0x804);
        if (top <= 30) {
            At361<std::int32_t>(s, base + 0x804) = top + 1;
            std::memcpy(s + base + (static_cast<std::int64_t>(top + 1) << 6) + 4,
                        s + base + (static_cast<std::int64_t>(top) << 6) + 4, 64);
        }
        EmuTranslate(s, pt->x, pt->y);
        sub_1405e18c0(degrees);
        return;
    }
    glPushMatrix();
    float x = pt->x;
    float y = pt->y;
    if (*flag != 0) {
        EmuTranslate(GlState361(), x, y);
        sub_1405e18c0(degrees);
        return;
    }
    glTranslatef(x, y, 0.0f);
    if (*flag != 0) {
        sub_1405e18c0(degrees);
        return;
    }
    glRotatef(degrees, 0.0f, 0.0f, ConstOne());
}

namespace {

void EmuMulCur(const float* m) {
    std::uint8_t* s = GlState361();
    float* cur = EmuCurMatrix(s);
    sub_1405e0e40(cur, cur, m);
}

// Inlined rtScalef(sx, sy, 1).
void EmuScale(float sx, float sy) {
    float one = ConstOne();
    float m[16] = {};
    m[0] = sx;
    m[5] = sy;
    m[10] = one;
    m[15] = one;
    EmuMulCur(m);
}

// Inlined rtOrthof(0, fx, fy, 0, -1, 1).
void EmuOrtho(float fx, float fy) {
    float two = ConstF(0x140c8cc60);  // 2.0f
    float m[16] = {};
    m[0] = two / fx;
    float t = 0.0f - fy;
    m[5] = two / t;
    m[10] = -1.0f;
    m[12] = -(fx + 0.0f) / fx;
    m[13] = -(fy + 0.0f) / t;
    m[14] = -0.0f;
    m[15] = 1.0f;
    EmuMulCur(m);
}

// Inlined rtLoadIdentity().
void EmuLoadIdentityInline() {
    std::uint8_t* s = GlState361();
    float* m = EmuCurMatrix(s);
    float one = ConstOne();
    for (int i = 1; i < 16; ++i) m[i] = 0.0f;
    m[15] = one;
    m[10] = one;
    m[5] = one;
    m[0] = one;
}

}  // namespace

// 0x1405c4ab0: SetupOrtho() body (the NeedsOrthoSet() test is in 0x1405c4eb0)
void SetupOrtho_body() {
    sub_1405e3160();  // g_globalBatcher.Flush()
    std::uint8_t* flag = GlesFlagPtr361();
    float sx, sy, fx, fy;
    int x;
    if (*flag == 0) {
        glMatrixMode(0x1701);  // GL_PROJECTION
        if (*flag != 0) goto L4ae4;
        glPushMatrix();
        if (*flag != 0) goto L4ae9;
        glLoadIdentity();
        goto L4aee;
    }
    At361<std::int32_t>(GlState361(), 0x100c) = 1;
L4ae4:
    sub_1405e17e0();
L4ae9:
    sub_1405e1850();
L4aee:
    sx = GB_G(float, 0x140df07d0);  // g_forceAspectSquishModifer
    sy = GB_G(float, 0x140df07d4);
    if (*flag == 0) {
        glScalef(sx, sy, ConstOne());
        if (*flag != 0) goto L4b79;
        glEnable(0xde1);  // GL_TEXTURE_2D
        if (*flag != 0) goto L4b80;
        glEnableClientState(0x8074);  // GL_VERTEX_ARRAY
        if (*flag != 0) goto L4b87;
        glEnableClientState(0x8078);  // GL_TEXTURE_COORD_ARRAY
        if (*flag != 0) goto L4b8e;
        glDisableClientState(0x8076);  // GL_COLOR_ARRAY
        if (*flag != 0) goto L4b95;
        glDisableClientState(0x8075);  // GL_NORMAL_ARRAY
        goto L4b9c;
    }
    EmuScale(sx, sy);
L4b79:
    At361<std::uint8_t>(GlState361(), 0x1080) = 1;
L4b80:
    At361<std::uint8_t>(GlState361(), 0x1020) = 1;
L4b87:
    At361<std::uint8_t>(GlState361(), 0x1038) = 1;
L4b8e:
    At361<std::uint8_t>(GlState361(), 0x1050) = 0;
L4b95:
    At361<std::uint8_t>(GlState361(), 0x1068) = 0;
L4b9c:
    sub_1405c0880();  // RotateGLIfNeeded()
    glCullFace(0x404);  // GL_FRONT
    x = *GB_G(int*, 0x140d099a0);
    fx = static_cast<float>(x);
    *GB_G(float*, 0x140d09980) = fx;  // g_renderOrthoRenderSizeX
    fy = static_cast<float>(*GB_G(int*, 0x140d099b0));
    *GB_G(float*, 0x140d09990) = fy;  // g_renderOrthoRenderSizeY
    if (*flag == 0) {
        glOrtho(0.0, static_cast<double>(fx), static_cast<double>(fy), 0.0,
                GB_G(double, 0x140c8cc90), GB_G(double, 0x140c8cc88));  // -1, 1
        if (*flag != 0) goto L4ca8;
        glMatrixMode(0x1700);  // GL_MODELVIEW
        if (*flag != 0) goto L4cb2;
        glPushMatrix();
        if (*flag != 0) goto L4cb7;
        glLoadIdentity();
        goto L4d10;
    }
    EmuOrtho(fx, fy);
L4ca8:
    At361<std::int32_t>(GlState361(), 0x100c) = 0;
L4cb2:
    sub_1405e17e0();
L4cb7:
    EmuLoadIdentityInline();
L4d10:
    glDisable(0xb71);  // GL_DEPTH_TEST
    glDepthMask(0);
    *GB_G(std::uint8_t*, 0x140d09950) = 0;  // SetOrthoModeFlag()
}

// 0x1405c4eb0: void SetupOrtho()
void SetupOrtho() {
    if (*GB_G(std::uint8_t*, 0x140d09950) == 0) return;  // !NeedsOrthoSet()
    sub_1405c4ab0();
}

// 0x1405c4ed0: void DrawLine(uint32 color, float x1, float y1, float x2, float y2,
//                            float lineWidth)
void DrawLine(std::uint32_t color, float x1, float y1, float x2, float y2, float lineWidth) {
    float verts[6];
    float col[4];
    std::uint8_t* flag;
    if (*GB_G(std::uint8_t*, 0x140d09950) != 0) sub_1405c4ab0();  // SetupOrtho()
    flag = GlesFlagPtr361();
    if (*flag == 0) {
        glDisable(0xde1);  // GL_TEXTURE_2D
        if (*flag != 0) goto L4f2f;
        glEnableClientState(0x8074);
        if (*flag != 0) goto L4f36;
        glDisableClientState(0x8078);
        goto L4f3d;
    }
    At361<std::uint8_t>(GlState361(), 0x1080) = 0;
L4f2f:
    At361<std::uint8_t>(GlState361(), 0x1020) = 1;
L4f36:
    At361<std::uint8_t>(GlState361(), 0x1038) = 0;
L4f3d:
    verts[0] = x1;
    verts[1] = y1;
    verts[2] = 0.0f;
    verts[3] = x2;
    verts[4] = y2;
    verts[5] = 0.0f;
    glLineWidth(lineWidth);
    glEnable(0xb20);  // GL_LINE_SMOOTH
    if (*flag != 0) goto L5110;
    glHint(0xc52, 0x1102);  // GL_LINE_SMOOTH_HINT, GL_NICEST
    if (*flag != 0) goto L5110;
    glVertexPointer(3, 0x1406, 0, verts);
    goto L4fa7;
L5110:
    At361<std::int32_t>(GlState361(), 0x1024) = 3;
    At361<std::int64_t>(GlState361(), 0x1028) = 0x1406;
    At361<float*>(GlState361(), 0x1030) = verts;
L4fa7:
    glEnable(0xbe2);  // GL_BLEND
    {
        float k = ConstF(0x140c8cc98);  // 1/65536 (rtColor4x)
        col[0] = static_cast<float>(static_cast<std::int32_t>(color & 0xff00u)) * k;
        col[1] = static_cast<float>(static_cast<std::int32_t>((color >> 8) & 0xff00u)) * k;
        col[2] = static_cast<float>(static_cast<std::int32_t>((color >> 24) << 8)) * k;
        col[3] = static_cast<float>(static_cast<std::int32_t>((color & 0xffu) << 8)) * k;
    }
    if (*flag == 0) {
        glColor4f(col[0], col[1], col[2], col[3]);
        if (*flag == 0) goto L50a3;
    } else {
        std::memcpy(GlState361() + 0x1010, col, 16);
    }
    if (sub_1405e0f60() && sub_1405e1e60()) goto L50a3;
    if (*flag == 0) goto L50bf;
L502d:
    {
        float one = ConstOne();
        float* c = reinterpret_cast<float*>(GlState361() + 0x1010);
        c[0] = one;
        c[1] = one;
        c[2] = one;
        c[3] = one;
    }
    glDisable(0xbe2);
    if (*flag == 0) goto L50e6;
L5057:
    At361<std::uint8_t>(GlState361(), 0x1080) = 1;
L5065:
    At361<std::uint8_t>(GlState361(), 0x1038) = 1;
    return;
L50a3:
    glDrawArrays(1, 0, 2);  // GL_LINES
    if (*flag != 0) goto L502d;
L50bf:
    {
        float one = ConstOne();
        glColor4f(one, one, one, one);
    }
    glDisable(0xbe2);
    if (*flag != 0) goto L5057;
L50e6:
    glEnable(0xde1);
    if (*flag != 0) goto L5065;
    glEnableClientState(0x8078);
}

}  // namespace proton

GB_HOOK(0x1405c3a10, proton::StripColorCodes)
GB_HOOK(0x1405c3b10, proton::GetDevicePixelsPerInchDiagonal)
GB_HOOK(0x1405c3f50, proton::GetScreenSize)
GB_HOOK(0x1405c3f80, proton::IsLargeScreen)
GB_HOOK(0x1405c3fb0, proton::SetIsUsingNativeUI)
GB_HOOK(0x1405c42f0, proton::SetupScreenInfo_constprop)
GB_HOOK(0x1405c44d0, proton::ColorCombineMix)
GB_HOOK(0x1405c4590, proton::ColorCombine)
GB_HOOK(0x1405c4660, proton::ColorCombine_noalpha)
GB_HOOK(0x1405c4700, proton::ColorCombine_white)
GB_HOOK(0x1405c4730, proton::iPhoneMapY)
GB_HOOK(0x1405c4760, proton::iPhoneMapX)
GB_HOOK(0x1405c4790, proton::iPhoneMap_2_10)
GB_HOOK(0x1405c47e0, proton::iPadMapY)
GB_HOOK(0x1405c4810, proton::iPadMapX)
GB_HOOK(0x1405c4840, proton::iPadMap)
GB_HOOK(0x1405c4890, proton::Copy16)
GB_HOOK(0x1405c48a0, proton::PushRotationMatrix)
GB_HOOK(0x1405c4ab0, proton::SetupOrtho_body)
GB_HOOK(0x1405c4eb0, proton::SetupOrtho)
GB_HOOK(0x1405c4ed0, proton::DrawLine)
