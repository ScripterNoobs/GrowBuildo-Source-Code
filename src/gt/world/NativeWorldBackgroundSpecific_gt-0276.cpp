// Batch gt-0276 (index 275), part 2: NativeWorldBackgroundSpecific
// (RTTI: NativeWorldBackgroundSpecific::NativeWorldBackgroundSpecific(
// NativeWorldBackgroundSpecific::Services)::{lambda...}) - render routine,
// surface cache, constructor - plus the WorldWinterNative reference-file
// check and the seasonal-weather verification state machine that drives it.
// Translated from the machine code (out/cache/text.dis); Hex-Rays used as a
// reading aid only.  Floating-point expressions keep the original operand
// order of every addss/subss/mulss.
//
// Speculative devirtualisation in the original ("if (vfn == X) { inlined X }
// else vfn(p)") is translated as the plain virtual call: same behaviour.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

namespace {
struct V2f {
    float x;
    float y;
};
}  // namespace

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                // __throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // __throw_out_of_range_fmt
[[noreturn]] void sub_140b998c0();                                // __throw_bad_cast
[[noreturn]] void sub_140b99a30(const char* what);                // __throw_length_error
void sub_140abd5c0(void* e, const char* what);                    // runtime_error(const char*)
void sub_140abd840(void* e);                                      // ~runtime_error
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // string::_M_replace
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                   // string::reserve
void sub_140ad2390(void* str, const char* s, std::uint64_t n);    // string::_M_append
std::uint64_t sub_140a3aed0(void* str, char c, std::uint64_t pos);  // string::rfind(char)
void sub_140ad1790(void* str, std::uint64_t n, char c);           // string::resize
void sub_1400883a0(void* str, const char* s, std::uint64_t n);    // string::_M_construct<true>
void sub_140ad1160(void* str, const char* s);                     // string::assign(const char*)
void sub_14008a470(void* vec, const void* str);                   // vector<string>::_M_realloc_append
void sub_1400776c0(void* vec);                                    // vector<string>::~vector
void* sub_140aed5e0(void* is, void* str, int delim);              // std::getline
void sub_140a369e0(void* ct);                                     // ctype<char>::_M_widen_init
void sub_140ae8be0(void* ios, std::uint32_t state);               // basic_ios::clear
void sub_140ab24b0(void* fb);                                     // basic_filebuf::basic_filebuf
void* sub_140ab0a60(void* fb, const char* name, std::uint32_t mode);  // basic_filebuf::open
void* sub_140ab0eb0(void* fb);                                    // basic_filebuf::close
void sub_140aa7310(void* f);                                      // __basic_file<char>::~__basic_file
void sub_140ab2890(void* fb);                                     // basic_filebuf::~basic_filebuf
void sub_140abe600(void* is);                                     // basic_ifstream::~basic_ifstream
void sub_140ae79c0(void* ios);                                    // ios_base::ios_base
void sub_140ae7a60(void* ios);                                    // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                          // basic_ios::init
void sub_140ace280(void* loc);                                    // locale::~locale
// CRT imports
char* getenv(const char* name);
int memcmp(const void* a, const void* b, std::uint64_t n);
__declspec(dllimport) void __cdecl SDL_LockAudioDevice(std::uint32_t dev);
__declspec(dllimport) void __cdecl SDL_UnlockAudioDevice(std::uint32_t dev);

// original code
V2f sub_1407a65a0(void* camera, V2f pos);
void* sub_140008d50();
std::int32_t sub_1405bf190();
void sub_140305160(const char* fmt, ...);
std::uint64_t sub_14077cc00(void* counters, std::uint32_t id);
void sub_1400032c0(void* world);
void sub_140757530(void* state);
void sub_14023abe0(void* p, std::uint32_t v);
void sub_1401dd540(void* world, void* state, std::uint32_t flag);
std::uint8_t sub_1401d9140(void* world);
void sub_1401d91f0(void* world);
char* sub_14030d300();
void sub_140077860(void* app);
void sub_1400eebb0(void* p, std::int32_t a, std::int32_t b);
void sub_140158530(void* router, std::uint32_t v);
void sub_140158850(void* router, std::uint32_t v);
std::uint8_t sub_1401d0920(void* world);
std::uint8_t sub_1401d09d0(void* world);
std::uint8_t sub_1403f6e80(void* bg);
void sub_14008d190(void* owner, void* entries);
void sub_140622750(void* entry);
void sub_140038760(void* fixture);
void sub_1400370c0(void* fixture);
void sub_140282960(void* map, void* hint, const std::int32_t* key, void* value);
void sub_1403f2490(void* vec, const std::int32_t* v);
void sub_1403633e0(void* node);
void sub_1402c4190(void* fns);
void sub_1403f1b40(void* services);
void sub_1403f68b0(void* p);
void sub_1401d9050(void* p);
// std::function managers / invokers referenced by the constructor
void sub_1403fce80();
void sub_1403fea30();
void sub_1403fcec0();
void sub_1403fceb0();
void sub_1403fcf00();
void sub_1403feb10();
void sub_1403fcf70();
void sub_1403fcf40();
void sub_1403fcfa0();
void sub_1403febe0();
void sub_1403fcfd0();
void sub_140406590();
void sub_1403fd000();
void sub_140403270();
void sub_1403fd060();
void sub_1403fed60();
void sub_1403fd0c0();
void sub_1403fd090();
void sub_1403fd120();
void sub_1403fd0f0();
void sub_1403fd160();
void sub_1403fd150();
void sub_1403fd1b0();
void sub_1403fd1a0();
void sub_1403fd1e0();
void sub_1403fe010();
void sub_1403fd220();
void sub_1403fe080();
void sub_1403fd260();
void sub_140406600();
void sub_1403fd2e0();
void sub_1403fd290();
void sub_1403fd340();
void sub_140400d10();
void sub_1403fd370();
void sub_1403fe0f0();
void sub_1403fd3b0();
void sub_1403fe160();
void sub_1403fd400();
void sub_1403fd3f0();
void sub_1403fd430();
void sub_140406ba0();
void sub_1403fd470();
void sub_140406670();
void sub_1403fd8b0();
void sub_1403ffd30();
void sub_1403fd8f0();
void sub_1403ffd40();
void sub_1403fd940();
void sub_1403fd930();
void sub_1403fd970();
void sub_1403fe5c0();
void sub_1403fd9b0();
void sub_1403fe6c0();
void sub_1403fd9f0();
void sub_1403fe730();
void sub_1403fda30();
void sub_1403ff130();
void sub_1403fda70();
void sub_1403fe830();
void sub_1403fdab0();
void sub_1403fe8a0();
void sub_1403fdaf0();
void sub_1403feca0();
void sub_1403fdb30();
void sub_1403ffa90();
void sub_1403fdb70();
void sub_1403fe910();
void sub_1403fd4a0();
void sub_1404066e0();
void sub_1403fd4d0();
void sub_140406750();
void sub_1403fd500();
void sub_1403fe1d0();
void sub_1403fd570();
void sub_1403fd540();
void sub_1403fd5a0();
void sub_1403fe240();
void sub_1403fd5e0();
void sub_1403fe2f0();
void sub_1403fd620();
void sub_1403fe360();
void sub_1403fd660();
void sub_1403fe3d0();
void sub_1403fd6b0();
void sub_1403fd6a0();
void sub_1403fd720();
void sub_1403ff360();
void sub_1403fd750();
void sub_1403ff7a0();
void sub_1403fd780();
void sub_1403fe440();
void sub_1403fd7c0();
void sub_1403ff990();
void sub_1403fd800();
void sub_1403ffb90();
void sub_1403fd840();
void sub_1403fe4d0();
void sub_1403fd880();
void sub_1404067c0();
}

namespace gt::world {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline u32 Bits(float f) {
    u32 b;
    std::memcpy(&b, &f, 4);
    return b;
}
inline float FromBits(u32 b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}

inline void Dispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::function at obj+off: call the invoker, throwing bad_function_call
// when empty.
inline void* CallFn0(char* obj, std::uintptr_t off) {
    if (F<u64>(obj, off + 0x10) == 0) sub_140b99cb0();
    return F<void* (*)(void*)>(obj, off + 0x18)(obj + off);
}

// One background draw command (0x31 bytes used) handed to the draw sink
// std::function at +0xc0.
struct Cmd {
    alignas(16) unsigned char b[0x40];
};
inline void Put32(Cmd& c, std::uintptr_t off, u32 v) { std::memcpy(c.b + off, &v, 4); }
inline void PutF(Cmd& c, std::uintptr_t off, float v) { std::memcpy(c.b + off, &v, 4); }
inline void Put64(Cmd& c, std::uintptr_t off, u64 v) { std::memcpy(c.b + off, &v, 8); }
inline void Put8(Cmd& c, std::uintptr_t off, u8 v) { c.b[off] = v; }
inline void PutRect(Cmd& c, float x, float y, float w, float h) {
    PutF(c, 0x0c, x);
    PutF(c, 0x10, y);
    PutF(c, 0x14, w);
    PutF(c, 0x18, h);
}
inline void Emit(char* self, Cmd& c) {
    if (F<u64>(self, 0xd0) == 0) sub_140b99cb0();
    F<void* (*)(void*, void*)>(self, 0xd8)(self + 0xc0, c.b);
}

// cvttss2si/cvtsi2ss floor that keeps the sign bit of the input (as emitted
// by the original for |v| < 2^23).
inline float FloorKeepSign(float v) {
    float t = static_cast<float>(static_cast<i32>(v));
    float one = (!(t <= v)) ? 1.0f : 0.0f;  // cmpnless t, v & 1.0
    t = t - one;
    return FromBits(Bits(t) | (Bits(v) & 0x80000000u));
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403f4b40: background render pass.  self+0x180 = scene state, a2 = camera
// offset (2 floats), dt in xmm2.
void RenderBackground(char* self, const float* offset, float dt) {
    const char* st = F<const char*>(self, 0x180);
    float tile;   // xmm8 at the bottom stage
    Cmd c;
    float w, h, x, y;
    if (F<u8>(st, 0) != 0) {
        float z = F<float>(st, 0x8c);
        float yy = F<float>(st, 0x88);
        if (z > -20.0f) yy = yy + ((z + 20.0f) * -0.5f);
        if (F<u64>(self, 0x50) == 0) sub_140b99cb0();
        void* cam = F<void* (*)(void*)>(self, 0x58)(self + 0x40);
        V2f r = sub_1407a65a0(cam, V2f{F<float>(st, 0x84), yy});
        if (F<u64>(self, 0x50) == 0) sub_140b99cb0();
        char* vp = static_cast<char*>(F<void* (*)(void*)>(self, 0x58)(self + 0x40));
        x = r.x;
        y = r.y;
        float r94 = F<float>(st, 0x94);
        w = F<float>(vp, 8);
        h = F<float>(vp, 0xc);
        float w48 = 48.0f * w;
        // cmd 1: kind 8/0
        Put64(c, 0x1c, 0xffffffff00000005ull);
        Put64(c, 0x00, 8);
        Put32(c, 0x08, 0);
        Put64(c, 0x28, 0);
        Put8(c, 0x30, 1);
        PutF(c, 0x24, FromBits(Bits(r94) ^ 0x80000000u));
        PutRect(c, x - w48, ((28.0f + r94) * h) + y, w, h);
        Emit(self, c);
        // cmd 2: kind 8/1
        float b98 = 28.0f + F<float>(st, 0x98);
        float a = w48 + x;
        float r94b = F<float>(st, 0x94);
        Put64(c, 0x1c, 0xffffffff00000005ull);
        Put64(c, 0x00, 0x100000008ull);
        b98 = b98 * h;
        Put8(c, 0x30, 1);
        Put32(c, 0x08, 0);
        Put64(c, 0x28, 0);
        PutF(c, 0x24, r94b);
        PutRect(c, a, b98 + y, w, h);
        Emit(self, c);
        // cmd 3: kind 7
        Put64(c, 0x1c, 0xffffffff00000001ull);
        Put64(c, 0x00, 7);
        Put32(c, 0x08, 0);
        Put64(c, 0x24, 0);
        Put32(c, 0x2c, 0);
        Put8(c, 0x30, 0);
        PutRect(c, x, y, w, h);
        Emit(self, c);
        // cmd 4: kind 9/2
        float m10 = -10.0f * w;
        float m13 = -13.0f * h;
        float m32 = -32.0f * w;
        float z8c = F<float>(st, 0x8c);
        Put64(c, 0x1c, 0xffffffff00000007ull);
        Put64(c, 0x00, 0x200000009ull);
        Put8(c, 0x30, 1);
        Put32(c, 0x08, 0);
        m13 = m13 + y;
        m10 = m10 + x;
        PutF(c, 0x24, z8c);
        PutF(c, 0x28, m32);
        PutRect(c, m10, m13, w, h);
        PutF(c, 0x2c, -48.0f * h);
        Emit(self, c);
        // cmd 5: kind 9/3
        float p40 = 40.0f * w;
        float z8c2 = F<float>(st, 0x8c);
        Put64(c, 0x1c, 0xffffffff00000004ull);
        Put64(c, 0x00, 0x300000009ull);
        Put32(c, 0x08, 0);
        Put8(c, 0x30, 1);
        Put32(c, 0x24, Bits(z8c2) ^ 0x80000000u);
        Put32(c, 0x28, Bits(m32) ^ 0x80000000u);
        p40 = p40 + x;
        PutRect(c, p40, m13, w, h);
        PutF(c, 0x2c, -52.0f * h);
        Emit(self, c);
        // cmd 6: kind 10/1
        float w20 = w * 20.0f;
        float ya4 = F<float>(st, 0xa4) - 100.0f;
        Put64(c, 0x1c, 0xffffffff00000001ull);
        Put64(c, 0x00, 0x10000000aull);
        Put32(c, 0x08, 0);
        ya4 = ya4 * h;
        Put32(c, 0x2c, 0);
        w20 = w20 + x;
        Put8(c, 0x30, 1);
        Put64(c, 0x24, 0);
        ya4 = ya4 + y;
        PutRect(c, w20, ya4, w, h);
        Emit(self, c);
    } else {
        float m = F<float>(st, 0x68);
        float m6c = F<float>(st, 0x6c);
        m = (m > m6c) ? m : m6c;   // maxss
        if (F<u64>(self, 0x50) == 0) sub_140b99cb0();
        void* cam = F<void* (*)(void*)>(self, 0x58)(self + 0x40);
        float yy = F<float>(st, 0x5c) - m;
        V2f r = sub_1407a65a0(cam, V2f{F<float>(st, 0x58), yy});
        if (F<u64>(self, 0x50) == 0) sub_140b99cb0();
        char* vp = static_cast<char*>(F<void* (*)(void*)>(self, 0x58)(self + 0x40));
        x = r.x;
        y = r.y;
        float a68 = 28.0f + F<float>(st, 0x68);
        w = F<float>(vp, 8);
        h = F<float>(vp, 0xc);
        float w48 = 48.0f * w;
        // cmd 1
        Put64(c, 0x1c, 0xffffffff00000005ull);
        Put64(c, 0x00, 8);
        Put32(c, 0x08, 0);
        a68 = a68 * h;
        Put8(c, 0x30, 1);
        Put64(c, 0x24, 0);
        Put32(c, 0x2c, 0);
        a68 = a68 + y;
        PutRect(c, x - w48, a68, w, h);
        Emit(self, c);
        // cmd 2
        float a6c = 28.0f + F<float>(st, 0x6c);
        float a = w48 + x;
        Put64(c, 0x1c, 0xffffffff00000005ull);
        Put64(c, 0x00, 0x100000008ull);
        a6c = a6c * h;
        Put32(c, 0x08, 0);
        Put64(c, 0x24, 0);
        Put32(c, 0x2c, 0);
        Put8(c, 0x30, 1);
        a6c = a6c + y;
        PutRect(c, a, a6c, w, h);
        Emit(self, c);
        // cmd 3
        Put64(c, 0x1c, 0xffffffff00000001ull);
        Put64(c, 0x00, 7);
        Put32(c, 0x08, 0);
        Put64(c, 0x24, 0);
        Put32(c, 0x2c, 0);
        Put8(c, 0x30, 0);
        PutRect(c, x, y, w, h);
        Emit(self, c);
        // cmd 4: kind 9/0
        float m68 = -68.0f * w;
        float m93 = -93.0f * h;
        float s60 = F<float>(st, 0x60);
        Put64(c, 0x1c, 0xffffffff00000003ull);
        Put64(c, 0x00, 9);
        Put8(c, 0x30, 1);
        Put32(c, 0x08, 0);
        float ax = w + x;
        m93 = m93 + y;
        PutF(c, 0x24, s60);
        PutF(c, 0x28, m68);
        ax = ax + w;
        PutRect(c, ax, m93, w, h);
        PutF(c, 0x2c, 39.0f * h);
        Emit(self, c);
        // cmd 5: kind 9/1
        float p64 = 64.0f * w;
        float ww = w + w;
        float s60b = F<float>(st, 0x60);
        Put64(c, 0x1c, 0xffffffff00000000ull);
        Put64(c, 0x00, 0x100000009ull);
        Put32(c, 0x08, 0);
        Put8(c, 0x30, 1);
        PutF(c, 0x24, s60b);
        PutF(c, 0x28, p64);
        PutRect(c, x - ww, m93, w, h);
        PutF(c, 0x2c, 40.0f * h);
        Emit(self, c);
        // cmd 6: kind 10/0
        float y78 = F<float>(st, 0x78) - 100.0f;
        float w20 = w * 20.0f;
        Put64(c, 0x1c, 0xffffffff00000001ull);
        Put64(c, 0x00, 0xa);
        Put32(c, 0x08, 0);
        y78 = y78 * h;
        Put8(c, 0x30, 1);
        Put64(c, 0x24, 0);
        Put32(c, 0x2c, 0);
        w20 = w20 + x;
        y78 = y78 + y;
        PutRect(c, w20, y78, w, h);
        Emit(self, c);
    }

    // common part
    if (F<u64>(self, 0x130) == 0) sub_140b99cb0();
    F<void* (*)(void*)>(self, 0x138)(self + 0x120);
    if (F<u64>(self, 0x50) == 0) sub_140b99cb0();
    char* vp = static_cast<char*>(F<void* (*)(void*)>(self, 0x58)(self + 0x40));
    float q = 2.0f / F<float>(vp, 8);
    float rate = dt * 250.0f;
    float v = (1.0f < q) ? 1.0f : q;
    float n = v * rate;
    bool loop = false;
    u32 count = 0;
    float scale = 0.0f;
    if (!(n != n)) {
        u8 mode = F<u8>(st, 0);
        if (n >= 2147483648.0f) {
            scale = (mode != 0) ? 0.3f : 0.5f;
            count = 0x7fffffff;
            loop = true;
        } else if (!(-2147483648.0f >= n)) {
            i32 cnt = static_cast<i32>(n);
            if (mode != 0) {
                scale = 0.3f;
                if (cnt > 0) {
                    count = static_cast<u32>(cnt);
                    loop = true;
                }
            } else {
                scale = 0.5f;
                if (cnt > 0) {
                    count = static_cast<u32>(cnt);
                    loop = true;
                }
            }
        }
    }
    if (loop) {
        u64 total = count;
        for (u64 i = 0;;) {
            const char* base = F<const char*>(st, 0x40);
            u64 nelem = static_cast<u64>(static_cast<i64>(F<const char*>(st, 0x48) - base) >> 2) *
                        0xcccccccccccccccdull;
            if (i >= nelem)
                sub_140b99ad0(GB_GP(const char, 0x140c43978), i, nelem);
            const char* e = base + i * 20;
            float sx = F<float>(st, 0x10);
            float sy = F<float>(st, 0x14);
            float ex = F<float>(e, 0) - offset[0];
            float ey = F<float>(e, 4) - offset[1];
            Put32(c, 0x08, 3);
            Put64(c, 0x00, 0x0000000f0000000bull);
            Put64(c, 0x1c, 0xffffffff00000001ull);
            Put64(c, 0x28, 0);
            Put8(c, 0x30, 1);
            Put32(c, 0x24, F<u32>(e, 0x10));
            PutRect(c, ex * sx, ey * sy, scale * sx, scale * sy);
            if (F<u64>(self, 0xd0) == 0) sub_140b99cb0();
            ++i;
            F<void* (*)(void*, void*)>(self, 0xd8)(self + 0xc0, c.b);
            if (total == i) break;
        }
    }

    // bottom stage: repeated strip
    tile = F<float>(st, 8);
    float k;
    float step;
    float neg;
    float start;
    u32 kind;
    if (F<u8>(st, 0) != 0) {
        k = 0.0009765625f * tile;
        float r34 = F<float>(st, 0x34);
        start = -0.6f * offset[0];
        start = start * F<float>(st, 0x10);
        step = 1024.0f * k;
        neg = FromBits(Bits(k) ^ 0x80000000u);
        r34 = r34 * k;
        start = start - r34;
        if (8388608.0f > FromBits(Bits(start) & 0x7fffffffu)) start = FloorKeepSign(start);
        kind = 4;
    } else {
        k = 0.001953125f * tile;
        float r3c = F<float>(st, 0x3c);
        start = -0.6f * offset[0];
        start = start * F<float>(st, 0x10);
        step = 512.0f * k;
        neg = -20.0f * k;
        r3c = r3c * k;
        start = start - r3c;
        if (8388608.0f > FromBits(Bits(start) & 0x7fffffffu)) start = FloorKeepSign(start);
        kind = 6;
    }
    float cur;
    float probe = start;
    do {
        cur = probe;
        probe = probe + step;
    } while (0.0f > probe);
    if (!(tile >= cur)) return;
    do {
        Put32(c, 0x00, kind);
        Put64(c, 0x1c, 0xffffffff00000000ull);
        Put64(c, 0x04, 0);
        Put64(c, 0x24, 0);
        Put32(c, 0x2c, 0);
        Put8(c, 0x30, 0);
        PutRect(c, cur, neg, k, k);
        if (F<u64>(self, 0xd0) == 0) sub_140b99cb0();
        F<void* (*)(void*, void*)>(self, 0xd8)(self + 0xc0, c.b);
        cur = cur + step;
    } while (tile >= cur);
}

}  // namespace gt::world

GB_HOOK(0x1403f4b40, gt::world::RenderBackground)

namespace gt::world {

// ---------------------------------------------------------------------------
// 0x1403faf30: (re)builds the cached background surface helper at +0xb30 for
// the current item database (+0xac8) and SDK surface (+0x60 std::function).
namespace {
[[noreturn]] void ThrowRuntime(const char* what) {
    void* e = sub_140af2120(0x10);
    struct EG {
        void* e;
        bool armed = true;
        ~EG() {
            if (armed) sub_140af2410(e);
        }
    } eg{e};
    sub_140abd5c0(e, what);
    eg.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}
}  // namespace

void* EnsureBackgroundSurfaceCache(char* self) {
    void* surf = nullptr;
    if (F<u64>(self, 0x70) == 0 || (surf = F<void* (*)(void*)>(self, 0x78)(self + 0x60)) == nullptr)
        ThrowRuntime(GB_GP(const char, 0x140c43a30));
    char* db = F<char*>(self, 0xac8);
    if (db == nullptr) ThrowRuntime(GB_GP(const char, 0x140c43a78));
    char* cur = F<char*>(self, 0xb30);
    if (cur != nullptr) {
        if (db == F<char*>(self, 0xb38) && F<u64>(self, 0xb40) == F<u64>(db, 8) &&
            F<void*>(self, 0xb48) == surf)
            return cur;
        char* v = F<char*>(cur, 0xe8);
        F<char*>(self, 0xb30) = nullptr;
        if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(F<char*>(cur, 0xf8) - v));
        sub_1402c4190(cur + 8);
        sub_140af1ff0(cur, 0x100);
    }
    for (char* n = F<char*>(self, 0xb78); n != nullptr;) {
        sub_1403633e0(F<void*>(n, 0x18));
        char* next = F<char*>(n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
    db = F<char*>(self, 0xac8);
    F<char*>(self, 0xb80) = self + 0xb70;
    F<char*>(self, 0xb88) = self + 0xb70;
    F<char*>(self, 0xb38) = db;
    F<u64>(self, 0xb40) = F<u64>(db, 8);
    // seven lambdas (the 3rd..6th capture `this`), moved into the cache object
    RawStdFunction t[7];
    static constexpr std::uint64_t kTmpMgr[7] = {0x140c44cf8, 0x140c44d00, 0x140c44d08, 0x140c44d10,
                                                 0x140c44d18, 0x140c44d20, 0x140c44d28};
    void* const kTmpInv[7] = {reinterpret_cast<void*>(&sub_1403ff360), reinterpret_cast<void*>(&sub_1403ff7a0),
                              reinterpret_cast<void*>(&sub_1403fe440), reinterpret_cast<void*>(&sub_1403ff990),
                              reinterpret_cast<void*>(&sub_1403ffb90), reinterpret_cast<void*>(&sub_1403fe4d0),
                              reinterpret_cast<void*>(&sub_1404067c0)};
    for (int i = 0; i < 7; ++i) {
        t[i].storage[0] = (i >= 2 && i <= 5) ? reinterpret_cast<u64>(self) : 0;
        t[i].storage[1] = 0;
        t[i].manager = GB_G(gt::enet::StdFunctionManager, kTmpMgr[i]);
        t[i].invoker = kTmpInv[i];
    }
    F<u64>(self, 0xb78) = 0;
    F<void*>(self, 0xb48) = surf;
    F<u64>(self, 0xb90) = 0;
    char* obj;
    {
        struct TG {
            RawStdFunction* t;
            bool armed = true;
            ~TG() {
                if (armed) sub_1402c4190(t);
            }
        } tg{t};
        obj = static_cast<char*>(sub_140af2030(0x100));
        tg.armed = false;
    }
    static constexpr std::uint64_t kHeapMgr[7][2] = {
        {0x140d05840, 0x140d05850}, {0x140d05820, 0x140d05830}, {0x140d06420, 0x140d06430},
        {0x140d06350, 0x140d06360}, {0x140d063c0, 0x140d063d0}, {0x140d062d0, 0x140d062e0},
        {0x140d06040, 0x140d06050}};
    F<char*>(obj, 0) = db;
    for (int i = 0; i < 7; ++i) {
        char* f = obj + 8 + 0x20 * i;
        std::memcpy(f, t[i].storage, 16);
        F<void*>(f, 0x10) = GB_G(void*, kHeapMgr[i][0]);
        F<void*>(f, 0x18) = GB_G(void*, kHeapMgr[i][1]);
        t[i].manager = nullptr;
        t[i].invoker = nullptr;
    }
    std::memset(obj + 0xe8, 0, 16);
    F<u64>(obj, 0xf8) = 0;
    char* old = F<char*>(self, 0xb30);
    F<char*>(self, 0xb30) = obj;
    auto destroy = [](RawStdFunction* f) {
        if (f->manager != nullptr) f->manager(f, f, 3);
    };
    if (old != nullptr) {
        char* v = F<char*>(old, 0xe8);
        if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(F<char*>(old, 0xf8) - v));
        sub_1402c4190(old + 8);
        sub_140af1ff0(old, 0x100);
        destroy(&t[6]);
        destroy(&t[5]);
    }
    destroy(&t[4]);
    destroy(&t[3]);
    destroy(&t[2]);
    destroy(&t[1]);
    destroy(&t[0]);
    return F<void*>(self, 0xb30);
}

// ---------------------------------------------------------------------------
// 0x1403f6e80: WorldWinterNative self-check.  Reads
// "<source dir>/analysis/drop-winter-resource-original.txt" (inlined
// std::ifstream), collects the lines after "MODE <nn>" (nn from the scene
// mode byte) up to "END" and compares them with the vector<string> at
// +0x608.  Returns 1 when equal.
namespace {
struct StrVec {
    RawString* b;
    RawString* e;
    RawString* c;
};
}  // namespace

u32 WinterReferenceCheck(char* self) {
    RawString path;
    path.p = path.buf;
    u64 n = 0x49;
    char* p = sub_140ad2550(&path, &n, 0);
    path.p = p;
    path.cap = n;
    static constexpr char kSrc[] = "/Users/sebia/Growtopia/growtopia-client-reverse/src/WorldWinterNative.cpp";
    static_assert(sizeof(kSrc) == 0x4a);
    std::memcpy(p, kSrc, 0x49);
    p[n] = 0;
    path.n = n;
    struct PG {
        RawString* s;
        bool armed = true;
        ~PG() {
            if (armed) sub_140acf650(s);
        }
    } pg{&path};
    sub_140ad1790(&path, sub_140a3aed0(&path, '/', ~0ull), 0);
    sub_140ad1790(&path, sub_140a3aed0(&path, '/', ~0ull) + 1, 0);

    u64 plen = path.n;
    RawString full;
    full.p = full.buf;
    full.buf[0] = 0;
    full.n = 0;
    const char* pp = path.p;
    alignas(16) char ifs[0x1f0];   // std::ifstream: istream +0, filebuf +0x10, ios +0xe0
    char* ios = ifs + 0xe0;
    u64 vtt1;
    u64 vtt2;
    {
        struct FG {
            RawString* s;
            bool armed = true;
            ~FG() {
                if (armed) sub_140acf650(s);
            }
        } fg{&full};
        sub_140ad2260(&full, plen + 0x2a);
        if (0x7ffffffffffffffeull - full.n < plen) sub_140b99a30(GB_GP(const char, 0x140c4395a));
        sub_140ad2390(&full, pp, plen);
        if (full.n + 0x800000000000002bull <= 0x29) sub_140b99a30(GB_GP(const char, 0x140c4395a));
        sub_140ad2390(&full, GB_GP(const char, 0x140c439c8), 0x2a);

        sub_140ae79c0(ios);
        F<u16>(ios, 0xe0) = 0;
        std::memset(ios + 0xe8, 0, 0x20);
        F<u64>(ios, 0) = GB_G(u64, 0x140d092a0) + 0x10;
        u64* vtt = GB_G(u64*, 0x140d07de0);
        vtt1 = vtt[1];
        vtt2 = vtt[2];
        F<u64>(ios, 0xd8) = 0;
        F<u64>(ifs, 0) = vtt1;
        F<u64>(ifs, F<i64>(reinterpret_cast<void*>(vtt1), -0x18)) = vtt2;
        F<u64>(ifs, 8) = 0;
        {
            struct IG {
                char* ios;
                bool armed = true;
                ~IG() {
                    if (armed) {
                        F<u64>(ios, 0) = GB_G(u64, 0x140d092a0) + 0x10;
                        sub_140ae7a60(ios);
                    }
                }
            } ig{ios};
            sub_140ae89c0(ifs + F<i64>(reinterpret_cast<void*>(vtt1), -0x18), nullptr);
            u64 ifv = GB_G(u64, 0x140d08ee0);
            F<u64>(ifs, 0) = ifv + 0x18;
            F<u64>(ios, 0) = ifv + 0x40;
            sub_140ab24b0(ifs + 0x10);
            {
                struct BG {
                    char* ifs;
                    u64 v1, v2;
                    bool armed = true;
                    ~BG() {
                        if (armed) {
                            sub_140ab2890(ifs + 0x10);
                            F<u64>(ifs, 0) = v1;
                            F<u64>(ifs, F<i64>(reinterpret_cast<void*>(v1), -0x18)) = v2;
                            F<u64>(ifs, 8) = 0;
                        }
                    }
                } bg{ifs, vtt1, vtt2};
                sub_140ae89c0(ios, ifs + 0x10);
                void* ok = sub_140ab0a60(ifs + 0x10, full.p, 8);
                char* ib = ifs + F<i64>(reinterpret_cast<void*>(F<u64>(ifs, 0)), -0x18);
                if (ok != nullptr)
                    sub_140ae8be0(ib, 0);
                else
                    sub_140ae8be0(ib, F<u32>(ib, 0x20) | 4);
                bg.armed = false;
            }
            ig.armed = false;
        }
    }

    u32 result = 0;
    if ((F<u8>(ios, 0x20) & 5) == 0) {
        RawString line;
        line.buf[0] = 0;
        line.p = line.buf;
        line.n = 0;
        StrVec vec{nullptr, nullptr, nullptr};
        struct LG {
            StrVec* v;
            RawString* line;
            char* ifs;
            bool armed = true;
            ~LG() {
                if (armed) {
                    sub_1400776c0(v);
                    sub_140acf650(line);
                    sub_140abe600(ifs);
                }
            }
        } lg{&vec, &line, ifs};
        bool in_section = false;
        for (;;) {
            char* ct = F<char*>(ifs, F<i64>(reinterpret_cast<void*>(F<u64>(ifs, 0)), -0x18) + 0xf0);
            if (ct == nullptr) sub_140b998c0();
            char delim;
            if (F<u8>(ct, 0x38) != 0) {
                delim = F<char>(ct, 0x43);
            } else {
                sub_140a369e0(ct);
                delim = GB_VCALL(char(void*, int), ct, 0x30)(ct, 10);
            }
            char* r = static_cast<char*>(
                sub_140aed5e0(ifs, &line, static_cast<int>(static_cast<signed char>(delim))));
            if ((F<u8>(r, F<i64>(reinterpret_cast<void*>(F<u64>(r, 0)), -0x18) + 0x20) & 5) != 0) break;

            u32 mode = F<u8>(F<char*>(self, 0x180), 0);
            RawString num;
            num.p = num.buf;
            num.buf[0] = 0;
            num.n = 0;
            RawString tmp;
            bool eq;
            {
                struct NG {
                    RawString* s;
                    bool armed = true;
                    ~NG() {
                        if (armed) sub_140acf650(s);
                    }
                } ng{&num};
                sub_140ad2260(&num, 2);
                // std::__detail::__to_chars_10 digit table copied to the stack;
                // the original reads it at index 0x18 + 2*mode (mode < 89).
                alignas(16) char digits[0x220];
                std::memset(digits, 0, sizeof(digits));
                std::memcpy(digits, GB_GP(const char, 0x140c44ac0), 0xc9);
                std::memcpy(num.p, digits + 0x18 + 2 * mode, 2);
                num.p[2] = 0;
                num.n = 2;
                RawString* m = static_cast<RawString*>(
                    sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140c439f3), 5));
                tmp.p = tmp.buf;
                char* mp = m->p;
                u64 mn = m->n;
                if (mp == m->buf) {
                    u32 cnt = static_cast<u32>(mn + 1) & 0x3f;
                    for (u32 i = 0; i < cnt; ++i) tmp.buf[i] = m->buf[i];
                    mp = tmp.buf;
                } else {
                    tmp.p = mp;
                    tmp.cap = m->cap;
                }
                tmp.n = mn;
                eq = false;
                m->p = m->buf;
                m->buf[0] = 0;
                m->n = 0;
                if (mn == line.n) {
                    eq = true;
                    if (mn != 0) eq = memcmp(line.p, mp, mn) == 0;
                }
                if (mp != tmp.buf) sub_140af1ff0(mp, tmp.cap + 1);
                ng.armed = false;
                if (num.p != num.buf) sub_140af1ff0(num.p, num.cap + 1);
            }
            if (eq) {
                in_section = eq;
            } else if (in_section) {
                u64 ln = line.n;
                if (ln == 3 && F<u16>(line.p, 0) == 0x4e45 && F<u8>(line.p, 2) == 0x44) break;  // "END"
                if (vec.e == vec.c) {
                    sub_14008a470(&vec, &line);
                } else {
                    vec.e->p = vec.e->buf;
                    sub_1400883a0(vec.e, line.p, ln);
                    ++vec.e;
                }
            }
        }
        lg.armed = false;
        RawString* ob = F<RawString*>(self, 0x608);
        u64 my = static_cast<u64>(reinterpret_cast<char*>(vec.e) - reinterpret_cast<char*>(vec.b));
        u64 their = static_cast<u64>(F<char*>(self, 0x610) - reinterpret_cast<char*>(ob));
        result = 0;
        if (my == their) {
            result = 1;
            RawString* bb = ob;
            for (RawString* a = vec.b; a != vec.e; ++a, ++bb) {
                u64 ln = a->n;
                if (ln != bb->n || (ln != 0 && memcmp(a->p, bb->p, ln) != 0)) {
                    result = 0;
                    break;
                }
            }
        }
        for (RawString* s = vec.b; s != vec.e; ++s)
            if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
        if (vec.b != nullptr)
            sub_140af1ff0(vec.b, static_cast<u64>(reinterpret_cast<char*>(vec.c) - reinterpret_cast<char*>(vec.b)));
        if (line.p != line.buf) sub_140af1ff0(line.p, line.cap + 1);
    }
    // ~basic_ifstream (inlined)
    u64 ifv = GB_G(u64, 0x140d08ee0);
    F<u64>(ifs, 0) = ifv + 0x18;
    F<u64>(ios, 0) = ifv + 0x40;
    F<u64>(ifs, 0x10) = GB_G(u64, 0x140d08e90) + 0x10;
    try {
        sub_140ab0eb0(ifs + 0x10);
    } catch (...) {
    }
    sub_140aa7310(ifs + 0x58);
    F<u64>(ifs, 0x10) = GB_G(u64, 0x140d08f30) + 0x10;
    sub_140ace280(ifs + 0x48);
    F<u64>(ifs, 0) = vtt1;
    F<u64>(ifs, F<i64>(reinterpret_cast<void*>(vtt1), -0x18)) = vtt2;
    F<u64>(ifs, 8) = 0;
    F<u64>(ios, 0) = GB_G(u64, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
    pg.armed = false;
    if (path.p != path.buf) sub_140af1ff0(path.p, path.cap + 1);
    return result;
}

}  // namespace gt::world

GB_HOOK(0x1403faf30, gt::world::EnsureBackgroundSurfaceCache)
GB_HOOK(0x1403f6e80, gt::world::WinterReferenceCheck)

namespace gt::world {

// ---------------------------------------------------------------------------
// 0x1403fb510: GT_VERIFY seasonal-weather / reconnect-audio verification
// state machine (state in the globals 0x140def2e8 / 0x140def2ec).  self is
// the app object.  Returns 1 (pass), 0 (keep running) or -1 (fail).
namespace {
inline i32& VState() { return GB_G(i32, 0x140def2e8); }
inline i32& VTime() { return GB_G(i32, 0x140def2ec); }
inline void Fail(const char* reason_addr_owner, i32 phase) {
    sub_140305160(GB_GP(const char, 0x140c43b68), phase, reason_addr_owner);
}
inline bool SnowReady(char* self) {
    char* bg = F<char*>(self, 0x2bc0);
    if (bg == nullptr) return false;
    if (sub_1403f6e80(bg) == 0) return false;
    bg = F<char*>(self, 0x2bc0);
    if (bg == nullptr) return false;
    char* st = F<char*>(bg, 0x180);
    return F<u64>(st, 0x48) - F<u64>(st, 0x40) == 0x1388;
}
}  // namespace

i32 VerifySeasonalWeather(char* self) {
    char* app = static_cast<char*>(sub_140008d50());
    i32 now = (sub_1405bf190() != 0) ? F<i32>(app, 0x1d4) : F<i32>(app, 0x1cc);
    char* router = self + 0xdc00;
    char* env = getenv(GB_GP(const char, 0x140c43a9d));   // GT_VERIFY_RECONNECT_AUDIO
    char* wstate = self + 0xec30;
    i32 st = VState();
    char* world = self + 0x2220;
    char* counters = self + 0x4058;

    if (env != nullptr) {
        if (st == 0) {
            // reconnect-audio partition over the modes {0, 9, 12, 13}
            const i32* mode = GB_GP(const i32, 0x140c44890);
            sub_1400032c0(world);
            sub_140757530(wstate);
            F<u8>(self, 0xedbc) = 1;
            F<u64>(self, 0xec68) = 0x3c00000064ull;
            sub_14023abe0(self + 0xec98, 0x1770);
            do {
                i32 m = *mode;
                F<u16>(self, 0xed3c) = static_cast<u16>(m);
                sub_1401dd540(world, wstate, 0);
                if (getenv(GB_GP(const char, 0x140c43a9d)) != nullptr) {
                    u32 cur = F<u16>(self, 0xed3c);
                    if (static_cast<u16>(cur) == 0) cur = F<u16>(self, 0xed38);
                    if (static_cast<u32>(m) != cur || sub_1401d9140(world) == 0) {
                        Fail(GB_GP(const char, 0x140c43b40), VState());
                        return -1;
                    }
                    sub_1401d91f0(world);
                    char* snd = sub_14030d300();
                    GB_VCALL(void(void*, u32), snd, 0xe8)(snd, 0);
                    sub_140077860(self);
                    if (F<u8>(sub_14030d300(), 0x68) == 0) {
                        Fail(GB_GP(const char, 0x140c43b40), VState());
                        return -1;
                    }
                    sub_140305160(GB_GP(const char, 0x140c43ab8), m);
                }
                ++mode;
            } while (mode != GB_GP(const i32, 0x140c448a0));
            sub_1400032c0(world);
            sub_140757530(wstate);
            F<i32>(self, 0xe08) = 0;
            sub_140305160(GB_GP(const char, 0x140c43b90));
            return 1;
        }
    } else if (st == 0) {
        sub_1400032c0(world);
        sub_140757530(wstate);
        F<u8>(self, 0xedbc) = 1;
        F<u64>(self, 0xec68) = 0x3c00000064ull;
        sub_14023abe0(self + 0xec98, 0x1770);
        F<i32>(self, 0xe08) = 6;
        F<u16>(self, 0xed38) = 0;
        F<u16>(self, 0xed3c) = 0;
        sub_1400eebb0(self + 0xe90, 100, 60);
        sub_1401dd540(world, wstate, 0);
        sub_140158530(router, 9);
        i32 s = VState();
        if (F<u16>(self, 0xed3c) == 9 && sub_1401d0920(world) != 0) {
            VTime() = now;
            VState() = s + 1;
            return st;
        }
        Fail(GB_GP(const char, 0x140c43c38), s);
        return -1;
    }

    if (st == 1) {
        if (static_cast<u32>(now - VTime()) <= 0x18f) return 0;
        bool ok = sub_1401d0920(world) != 0;
        if (ok) {
            u64 a = sub_14077cc00(counters, 0x36);
            ok = sub_14077cc00(counters, 0x38) + a != 0;
        }
        char* w = nullptr;
        if (ok) {
            w = F<char*>(self, 0x2bb8);
            ok = w != nullptr && !(0.0f >= F<float>(w, 0x20));
        }
        if (!ok) {
            Fail(GB_GP(const char, 0x140c43c70), 1);
            return -1;
        }
        float density = F<float>(w, 0x20);
        sub_140158530(router, 9);
        w = F<char*>(self, 0x2bb8);
        if (w == nullptr || !(density == F<float>(w, 0x20))) {
            Fail(GB_GP(const char, 0x140c43c98), VState());
            return -1;
        }
        sub_140158530(router, 0x10009);
        if (F<u16>(self, 0xed3c) != 9) {
            Fail(GB_GP(const char, 0x140c43cbd), VState());
            return -1;
        }
        w = F<char*>(self, 0x2bb8);
        if (w == nullptr || !(density == F<float>(w, 0x20))) {
            Fail(GB_GP(const char, 0x140c43cbd), VState());
            return -1;
        }
        // eight 0x48-byte resource entries handed to two app owners
        alignas(16) char arr[0x240];
        for (int i = 0; i < 8; ++i) {
            char* e = arr + 0x48 * i;
            F<u32>(e, 0) = 0;
            F<char*>(e, 0x20) = e + 0x30;
            F<u64>(e, 0x28) = 0;
            F<u8>(e, 0x30) = 0;
            F<u64>(e, 0x40) = 0;
        }
        i32 r;
        {
            struct AG {
                char* arr;
                bool armed = true;
                ~AG() {
                    if (armed)
                        for (char* e = arr + 0x240; e != arr;) {
                            e -= 0x48;
                            sub_140622750(e);
                        }
                }
            } ag{arr};
            sub_14008d190(F<void*>(sub_140008d50(), 0xa0), arr);
            sub_14008d190(F<void*>(sub_140008d50(), 0xb8), arr);
            sub_140158530(router, 0);
            if (F<u16>(self, 0xed3c) != 0 || sub_1401d0920(world) != 0) {
                Fail(GB_GP(const char, 0x140c43ce0), VState());
                r = -1;
            } else {
                sub_140158530(router, 9);
                bool fresh = sub_1401d0920(world) != 0;
                if (fresh) {
                    char* w2 = F<char*>(self, 0x2bb8);
                    fresh = (w2 == nullptr) || (0.0f == F<float>(w2, 0x20));
                }
                if (!fresh) {
                    Fail(GB_GP(const char, 0x140c43d09), VState());
                    r = -1;
                } else {
                    sub_140158530(router, 12);
                    if (sub_1401d09d0(world) == 0 || !SnowReady(self)) {
                        Fail(GB_GP(const char, 0x140c43d28), VState());
                        r = -1;
                    } else {
                        VState() += 1;
                        r = 0;
                        VTime() = now;
                    }
                }
            }
            ag.armed = false;
        }
        for (char* e = arr + 0x240; e != arr;) {
            e -= 0x48;
            sub_140622750(e);
        }
        return r;
    }

    if (st == 2) {
        if (static_cast<u32>(now - VTime()) <= 0x18f) return 0;
        sub_140158530(router, 12);
        if (sub_1401d09d0(world) == 0 || !SnowReady(self)) {
            Fail(GB_GP(const char, 0x140c43d58), VState());
            return -1;
        }
        F<i32>(self, 0x3c6c) = 0;
        sub_140158850(router, 0x42);
        sub_140158850(router, 0x43);
        if (sub_14077cc00(counters, 0x41) != 0) {
            Fail(GB_GP(const char, 0x140c43d80), VState());
            return -1;
        }
        alignas(16) char fix[0x350];   // weather fixture (ctor 0x140038760)
        sub_140038760(fix);
        i32 r;
        {
            struct XG {
                char* f;
                bool armed = true;
                ~XG() {
                    if (armed) sub_1400370c0(f);
                }
            } xg{fix};
            F<i32>(fix, 0x20) = 7;
            std::memcpy(fix + 0x28, GB_GP(const char, 0x140c44d30), 16);
            sub_140ad1160(fix + 0x38, GB_GP(const char, 0x140c43db4));   // "WeatherFixture"
            i32 key = 7;
            char* header = self + 0xed78;
            char* node = F<char*>(self, 0xed80);
            char* hint = header;
            while (node != nullptr) {
                char* left = F<char*>(node, 0x10);
                char* right = F<char*>(node, 0x18);
                if (F<i32>(node, 0x20) <= 6) {
                    node = right;
                } else {
                    hint = node;
                    node = left;
                }
            }
            if (hint == header || F<i32>(hint, 0x20) > 7) sub_140282960(self + 0xed70, hint, &key, fix);
            key = 7;
            i32* end = F<i32*>(self, 0xeda8);
            if (end == F<i32*>(self, 0xedb0)) {
                sub_1403f2490(self + 0xeda0, &key);
            } else {
                *end = 7;
                F<i32*>(self, 0xeda8) = end + 1;
            }
            sub_140158530(router, 13);
            if (sub_1401d09d0(world) == 0 || !SnowReady(self)) {
                Fail(GB_GP(const char, 0x140c43dc8), VState());
                r = -1;
            } else {
                VState() += 1;
                r = 0;
                VTime() = now;
            }
            xg.armed = false;
        }
        sub_1400370c0(fix);
        return r;
    }

    if (st != 3) return -1;
    if (static_cast<u32>(now - VTime()) <= 0x31f) return 0;
    u64 particles = sub_14077cc00(counters, 0x41);
    u32 sounds = F<u32>(self, 0x3c6c);
    if (particles != 11 || sounds != 2) {
        sub_140305160(GB_GP(const char, 0x140c43df8), particles, sounds);
        Fail(GB_GP(const char, 0x140c43e28), VState());
        return -1;
    }
    if (sub_1401d09d0(world) == 0 || sub_14077cc00(counters, 0xd) == 0) {
        Fail(GB_GP(const char, 0x140c43e80), 3);
        return -1;
    }
    sub_140158530(router, 0);
    if (sub_1401d09d0(world) != 0) {
        Fail(GB_GP(const char, 0x140c43ec0), VState());
        return -1;
    }
    sub_1400032c0(world);
    sub_140757530(wstate);
    sub_140158530(router, 9);
    bool bad = F<u16>(self, 0xed3c) != 0 || sub_1401d0920(world) != 0 || sub_1401d09d0(world) != 0;
    if (!bad) {
        u64 a = sub_14077cc00(counters, 0x36);
        bad = sub_14077cc00(counters, 0x38) + a != 0;
        if (!bad) bad = sub_14077cc00(counters, 0xd) != 0;
    }
    if (bad) {
        Fail(GB_GP(const char, 0x140c43fcf), VState());
        return -1;
    }
    F<i32>(self, 0xe08) = 0;
    sub_140305160(GB_GP(const char, 0x140c43ee8));
    return 1;
}

}  // namespace gt::world

GB_HOOK(0x1403fb510, gt::world::VerifySeasonalWeather)

namespace gt::world {

// ---------------------------------------------------------------------------
// 0x1403f7ba0: NativeWorldBackgroundSpecific::NativeWorldBackgroundSpecific(
// Services&&).  Moves the eight service std::functions, zero-initialises the
// members, wires the member std::functions to the constructor lambdas,
// creates the 0x1d8-byte renderer owner (vtable 0x140c44698) holding a copy
// of a twelve-function service block and installs it at +0xb60.
// Returns the value stored at +0xba4 (two 1.0f), as the original does.
namespace {

using Fn = RawStdFunction;
using Mgr = gt::enet::StdFunctionManager;

inline Fn* FN(char* self, std::uintptr_t off) { return reinterpret_cast<Fn*>(self + off); }
inline Mgr M(void (*f)()) { return reinterpret_cast<Mgr>(f); }
inline void* I(void (*f)()) { return reinterpret_cast<void*>(f); }

inline void MoveFn(Fn* dst, Fn* src) {
    void* inv = src->invoker;
    dst->storage[0] = 0;
    dst->storage[1] = 0;
    dst->manager = nullptr;
    dst->invoker = inv;
    Mgr m = src->manager;
    if (m != nullptr) {
        u64 s0 = src->storage[0];
        u64 s1 = src->storage[1];
        dst->manager = m;
        src->manager = nullptr;
        src->invoker = nullptr;
        dst->storage[0] = s0;
        dst->storage[1] = s1;
    }
}

// f = lambda (std::function(lambda).swap(f), then destroy the temporary).
// skip_if: manager whose destroy is known to be a no-op (not called).
inline void AssignLambda(Fn* f, u64 s0, Mgr mgr, void* inv, void* skip_if = nullptr) {
    Fn tmp;
    tmp.storage[0] = f->storage[0];
    tmp.storage[1] = f->storage[1];
    tmp.manager = f->manager;
    tmp.invoker = f->invoker;
    f->storage[0] = s0;
    f->storage[1] = 0;
    f->manager = mgr;
    f->invoker = inv;
    if (tmp.manager != nullptr &&
        (skip_if == nullptr || reinterpret_cast<void*>(tmp.manager) != skip_if))
        tmp.manager(&tmp, &tmp, 3);
}

// dst = src (copy: clone into a temporary, swap, destroy the old target).
inline void CopyAssign(Fn* dst, Fn* src) {
    Fn tmp;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    Mgr nm = nullptr;
    void* ni = nullptr;
    {
        struct TG {
            Fn* t;
            bool armed = true;
            ~TG() {
                if (armed && t->manager != nullptr) t->manager(t, t, 3);
            }
        } tg{&tmp};
        if (src->manager != nullptr) {
            src->manager(&tmp, src, 2);
            nm = src->manager;
            ni = src->invoker;
        }
        tg.armed = false;
    }
    u64 o0 = dst->storage[0];
    u64 o1 = dst->storage[1];
    dst->storage[0] = tmp.storage[0];
    dst->storage[1] = tmp.storage[1];
    Mgr om = dst->manager;
    void* oi = dst->invoker;
    tmp.storage[0] = o0;
    tmp.storage[1] = o1;
    tmp.manager = om;
    tmp.invoker = oi;
    dst->manager = nm;
    dst->invoker = ni;
    if (om != nullptr) om(&tmp, &tmp, 3);
}

struct Services12 {    // std::function block handed to the renderer owner
    char* owner;       // +0x00 (= ctor this + 0x100)
    Fn f[12];          // +0x08
};
static_assert(sizeof(Services12) == 0x188);

inline void FnDestroy(char* base, std::uintptr_t off) {
    Mgr m = F<Mgr>(base, off + 0x10);
    if (m != nullptr) m(base + off, base + off, 3);
}

}  // namespace

u64 BackgroundSpecificCtor(char* self, char* services) {
    for (int i = 0; i < 8; ++i) MoveFn(FN(self, 0x20 * i), reinterpret_cast<Fn*>(services + 0x20 * i));
    std::memset(self + 0x100, 0, 0x970);
    F<char*>(self, 0x2e0) = self + 0x100;
    F<u32>(self, 0xa70) = 0xb100000;
    F<u64>(self, 0xa78) = 0;
    F<u32>(self, 0xa80) = 1;

    // unwinding cleanup of the partially constructed object
    struct CG {
        char* s;
        int stage = 1;
        ~CG() {
            if (stage == 0) return;
            if (stage == 2) {
                char* p = F<char*>(s, 0xb98);
                if (p != nullptr) GB_VCALL(void(void*), p, 0x8)(p);
                sub_1403633e0(F<void*>(s, 0xb78));
                char* q = F<char*>(s, 0xb60);
                if (q != nullptr) GB_VCALL(void(void*), q, 0x8)(q);
                char* r = F<char*>(s, 0xb30);
                if (r != nullptr) {
                    char* v = F<char*>(r, 0xe8);
                    if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(F<char*>(r, 0xf8) - v));
                    for (std::uintptr_t off = 0xc8;; off -= 0x20) {
                        FnDestroy(r, off);
                        if (off == 0x8) break;
                    }
                    sub_140af1ff0(r, 0x100);
                }
            }
            void* b = F<void*>(s, 0xa78);
            if (b != nullptr) sub_140af1ff0(b, 8);
            sub_1403f68b0(s + 0x100);
            sub_1401d9050(s);
        }
    } cg{self};

    F<char*>(self, 0xa88) = static_cast<char*>(sub_140008d50()) + 0xb0;
    F<char*>(self, 0xa90) = static_cast<char*>(sub_140008d50()) + 0x98;
    F<char*>(self, 0xb80) = self + 0xb70;
    F<char*>(self, 0xb88) = self + 0xb70;
    F<u64>(self, 0xad8) = 0;
    F<u64>(self, 0xb00) = 0;
    F<u64>(self, 0xb28) = 0;
    F<u64>(self, 0xb30) = 0;
    F<u64>(self, 0xb48) = 0;
    F<u64>(self, 0xb60) = 0;
    F<u32>(self, 0xb70) = 0;
    F<u64>(self, 0xb78) = 0;
    F<u64>(self, 0xb90) = 0;
    F<u64>(self, 0xb98) = 0;
    F<u32>(self, 0xba0) = 0x17;
    F<u64>(self, 0xba4) = 0;
    static constexpr std::uint16_t kZero16[] = {0xa98, 0xaa8, 0xab8, 0xac8, 0xaf0, 0xb08, 0xb18, 0xb38, 0xb50};
    for (std::uint16_t off : kZero16) std::memset(self + off, 0, 16);
    std::memcpy(self + 0xae0, GB_GP(const char, 0x140c44b90), 16);   // {0, 0, 1.0f, 1.0f}
    cg.stage = 2;

    const u64 me = reinterpret_cast<u64>(self);
    AssignLambda(FN(self, 0x100), 0, M(sub_1403fce80), I(sub_1403fea30));
    AssignLambda(FN(self, 0x120), me, M(sub_1403fcec0), I(sub_1403fceb0));
    AssignLambda(FN(self, 0x140), me, M(sub_1403fcf00), I(sub_1403feb10));
    AssignLambda(FN(self, 0x2a0), 0, M(sub_1403fcf70), I(sub_1403fcf40));
    AssignLambda(FN(self, 0x2c0), 0, M(sub_1403fcfa0), I(sub_1403febe0));
    AssignLambda(FN(self, 0x280), 0, M(sub_1403fcfd0), I(sub_140406590));
    AssignLambda(FN(self, 0x2e8), 0, M(sub_1403fd000), I(sub_140403270), GB_G(void*, 0x140d05ae0));
    AssignLambda(FN(self, 0x308), 0, M(sub_1403fd060), I(sub_1403fed60));
    AssignLambda(FN(self, 0x3c8), 0, M(sub_1403fd0c0), I(sub_1403fd090));
    AssignLambda(FN(self, 0x3e8), 0, M(sub_1403fd120), I(sub_1403fd0f0));
    AssignLambda(FN(self, 0x508), me, M(sub_1403fd160), I(sub_1403fd150));
    AssignLambda(FN(self, 0x528), 0, M(sub_1403fd1b0), I(sub_1403fd1a0));
    AssignLambda(FN(self, 0x548), me, M(sub_1403fd1e0), I(sub_1403fe010));
    CopyAssign(FN(self, 0x568), FN(self, 0x2a0));
    AssignLambda(FN(self, 0x588), me, M(sub_1403fd220), I(sub_1403fe080));
    AssignLambda(FN(self, 0x5c8), 0, M(sub_1403fd260), I(sub_140406600));
    CopyAssign(FN(self, 0x5a8), FN(self, 0x5c8));
    CopyAssign(FN(self, 0x5e8), FN(self, 0x2c0));
    AssignLambda(FN(self, 0x608), 0, M(sub_1403fd2e0), I(sub_1403fd290));
    AssignLambda(FN(self, 0x628), 0, M(sub_1403fd340), I(sub_140400d10), GB_G(void*, 0x140d05ee0));
    AssignLambda(FN(self, 0x770), me, M(sub_1403fd370), I(sub_1403fe0f0));
    AssignLambda(FN(self, 0x7b0), me, M(sub_1403fd3b0), I(sub_1403fe160), GB_G(void*, 0x140d059d0));
    AssignLambda(FN(self, 0x7f0), 0, M(sub_1403fd400), I(sub_1403fd3f0));
    CopyAssign(FN(self, 0x810), FN(self, 0x548));
    AssignLambda(FN(self, 0x830), me, M(sub_1403fd430), I(sub_140406ba0), GB_G(void*, 0x140d059b0));
    AssignLambda(FN(self, 0x6b0), 0, M(sub_1403fd470), I(sub_140406670));
    CopyAssign(FN(self, 0x690), FN(self, 0x3c8));
    AssignLambda(FN(self, 0x890), me, M(sub_1403fd8b0), I(sub_1403ffd30));
    AssignLambda(FN(self, 0x8b0), me, M(sub_1403fd8f0), I(sub_1403ffd40), GB_G(void*, 0x140d059c0));
    AssignLambda(FN(self, 0x8d0), 0, M(sub_1403fd940), I(sub_1403fd930));
    AssignLambda(FN(self, 0x8f0), me, M(sub_1403fd970), I(sub_1403fe5c0), GB_G(void*, 0x140d058f0));
    AssignLambda(FN(self, 0x910), me, M(sub_1403fd9b0), I(sub_1403fe6c0));
    AssignLambda(FN(self, 0x930), me, M(sub_1403fd9f0), I(sub_1403fe730));
    AssignLambda(FN(self, 0x950), me, M(sub_1403fda30), I(sub_1403ff130));
    AssignLambda(FN(self, 0x990), me, M(sub_1403fda70), I(sub_1403fe830));
    AssignLambda(FN(self, 0x9d0), me, M(sub_1403fdab0), I(sub_1403fe8a0));
    AssignLambda(FN(self, 0x9f0), me, M(sub_1403fdaf0), I(sub_1403feca0));
    AssignLambda(FN(self, 0xa10), me, M(sub_1403fdb30), I(sub_1403ffa90));
    AssignLambda(FN(self, 0xa30), me, M(sub_1403fdb70), I(sub_1403fe910));
    CopyAssign(FN(self, 0xa50), FN(self, 0x950));

    // service block for the renderer owner
    Services12 s;
    std::memset(&s, 0, sizeof(s));
    s.owner = self + 0x100;
    {
        struct SG {
            Services12* s;
            bool armed = true;
            ~SG() {
                if (armed) sub_1403f1b40(s);
            }
        } sg{&s};
        CopyAssign(&s.f[0], FN(self, 0x308));
        CopyAssign(&s.f[1], FN(self, 0x2a0));
        CopyAssign(&s.f[2], FN(self, 0x2c0));
        AssignLambda(&s.f[3], 0, M(sub_1403fd4a0), I(sub_1404066e0));
        AssignLambda(&s.f[4], 0, M(sub_1403fd4d0), I(sub_140406750));
        AssignLambda(&s.f[5], me, M(sub_1403fd500), I(sub_1403fe1d0), GB_G(void*, 0x140d05af0));
        AssignLambda(&s.f[6], 0, M(sub_1403fd570), I(sub_1403fd540));
        AssignLambda(&s.f[7], me, M(sub_1403fd5a0), I(sub_1403fe240), GB_G(void*, 0x140d05970));
        AssignLambda(&s.f[8], me, M(sub_1403fd5e0), I(sub_1403fe2f0), GB_G(void*, 0x140d058a0));
        AssignLambda(&s.f[9], me, M(sub_1403fd620), I(sub_1403fe360));
        AssignLambda(&s.f[10], me, M(sub_1403fd660), I(sub_1403fe3d0));
        AssignLambda(&s.f[11], me, M(sub_1403fd6b0), I(sub_1403fd6a0));

        char* h = static_cast<char*>(sub_140af2030(0x1d8));
        Services12 s2;
        s2.owner = s.owner;
        for (int i = 0; i < 12; ++i) MoveFn(&s2.f[i], &s.f[i]);
        F<void*>(h, 0) = GB_GP(void, 0x140c44698);
        F<char*>(h, 8) = s2.owner;
        for (int i = 0; i < 12; ++i) MoveFn(reinterpret_cast<Fn*>(h + 0x10 + 0x20 * i), &s2.f[i]);
        F<u32>(h, 0x198) = 0;
        F<u64>(h, 0x1a0) = 0;
        F<char*>(h, 0x1a8) = h + 0x198;
        F<char*>(h, 0x1b0) = h + 0x198;
        F<u64>(h, 0x1b8) = 0;
        F<u32>(h, 0x1c0) = 0xb200000;
        F<u64>(h, 0x1c8) = 0;
        F<u64>(h, 0x1d0) = 0;
        sub_1403f1b40(&s2);
        char* old = F<char*>(self, 0xb60);
        F<char*>(self, 0xb60) = h;
        if (old != nullptr) {
            GB_VCALL(void(void*), old, 0x8)(old);
            h = F<char*>(self, 0xb60);
        }
        F<char*>(self, 0x648) = h;
        sg.armed = false;
    }
    sub_1403f1b40(&s);
    cg.stage = 0;
    F<u64>(self, 0xba4) = 0x3f8000003f800000ull;
    return 0x3f8000003f800000ull;
}

}  // namespace gt::world

GB_HOOK(0x1403f7ba0, gt::world::BackgroundSpecificCtor)
