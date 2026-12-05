// Batch gt-0275 (world / tiles / rendering): NativeWinterBackground.
// RTTI evidence: the boost::function managers 0x1403f2350 / 0x1403f23d0 name
//   NativeWinterBackground::NativeWinterBackground(bool, gt::ParticleSystem&,
//     std::function<std::array<int,2>()> const&, std::function<gt::WorldCamera const&()> const&,
//     std::function<int()> const&, std::function<float()> const&)::{lambda(VariantList*)#1/#2}
// and 0x1403f1800 (manager of the invoker 0x1403f1e70) names
//   `anonymous namespace'::smart(std::string const&)::{lambda(std::string const&)#1}.
// Translated from text/chunks/1403e93e0.asm (lines 7447..~9400) and objdump
// of the original; Hex-Rays was used as a hint only (it lost the float
// arguments of 0x1403f3720 / 0x1403f4120 / 0x1405d4650 / 0x1405e01a0 /
// 0x14077bdc0 / 0x1405c51a0 and the tail call of 0x1403f4120).
//
// Object layout used here (offsets from the NativeWinterBackground object,
// "self"; std::function = 0x20 bytes: _Any_data, +0x10 manager, +0x18 invoker):
//   +0x000 std::function<int()>                  frame time in ms
//   +0x040 std::function<WorldCamera const&()>   camera (floats [0],[1],[2],[6],[7])
//   +0x060 random generator (passed to 0x14075f4c0 / 0x140872260 / 0x140872410)
//   +0x080 std::function<float(float,float)>     random float in range
//   +0x0a0 std::function<int()>                  random int
//   +0x0c0 std::function<void(DrawCmd const&)>   draw sprite
//   +0x0e0 std::function<void(uint32 const&)>    clear / fill colour
//   +0x120 std::function<void()>
//   +0x140 std::function<int()>
//   +0x160 std::function<void(float,float,int)>  spawn particle
//   +0x180 WinterState*                          (layout below)
//   +0x188 SurfaceAnim[7] (0x88 bytes each)       indices 0..6
//   +0x540 SurfaceAnim* (new[4], 0x220 bytes)    indices 7..10
//   +0x548 SurfaceAnim*                          index > 10 (game/particles.rttex)
//   +0x550 .. +0x5fc audio state (0x5e0 handle, 0x5f8 state, 0x5fc flag)
//   +0x600 float volume, +0x608 std::vector<std::string> commands
//   +0x620 bool, +0x628 std::function<float()>
// SurfaceAnim (Proton): +0x00 vtable, +0x18 texture id (2000000000 = none),
// +0x24 width, +0x28 height, +0x34 int, +0x50 pointer, +0x74/+0x78 frames x/y,
// +0x7c/+0x80 frame width/height (float).
#include <cstddef>
#include <cstdint>
#include <cstring>

// std::__throw_length_error is not mapped to a runtime symbol; bind the
// inline libstdc++ string code to the original instance (0x140b99a30).  Must
// precede the first declaration in <bits/functexcept.h>.
namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <new>
#include <string>
#include <bit>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {
namespace {

// Draw command handed to the std::function at self+0xc0 (built on the stack
// by 0x1403f4120, consumed by the lambda 0x1403f1eb0).
struct WinterDrawCmd {
    std::uint32_t index;     // +0x00 surface index (0..6 inline, 7..10 array, >10 particles)
    std::uint32_t value_4;   // +0x04
    std::uint32_t value_8;   // +0x08
    float x;                 // +0x0c
    float y;                 // +0x10
    float scale_x;           // +0x14 (passed by pointer as a pair)
    float scale_y;           // +0x18
    std::uint32_t value_1c;  // +0x1c
    std::uint32_t color;     // +0x20
    float value_24;          // +0x24
    float offset_x;          // +0x28
    float offset_y;          // +0x2c
    std::uint8_t extended;   // +0x30
};
static_assert(offsetof(WinterDrawCmd, x) == 0xc);
static_assert(offsetof(WinterDrawCmd, scale_x) == 0x14);
static_assert(offsetof(WinterDrawCmd, value_1c) == 0x1c);
static_assert(offsetof(WinterDrawCmd, color) == 0x20);
static_assert(offsetof(WinterDrawCmd, value_24) == 0x24);
static_assert(offsetof(WinterDrawCmd, offset_x) == 0x28);
static_assert(offsetof(WinterDrawCmd, extended) == 0x30);

using FnManager = std::uint64_t (*)(void* dest, const void* src, std::int32_t op);

// std::function<> slot as a local object; destructor == ~function().
struct FnSlot {
    std::uint64_t storage[2];
    FnManager manager;
    void* invoker;
    ~FnSlot() {
        if (manager != nullptr) manager(this, this, 3);
    }
};
static_assert(offsetof(FnSlot, manager) == 0x10);
static_assert(sizeof(FnSlot) == 0x20);

// Parameter block passed to 0x1407926c0 by smart() (0x68 bytes).
struct SmartParams {
    std::int32_t value_0;  // +0x00 = 2
    std::int32_t value_4;  // +0x04 = 1
    std::string name;      // +0x08
    std::string base;      // +0x28 (copy of App+0x10ec0)
    FnSlot exists;         // +0x48 std::function<bool(std::string const&)>
};
static_assert(offsetof(SmartParams, name) == 0x8);
static_assert(offsetof(SmartParams, base) == 0x28);
static_assert(offsetof(SmartParams, exists) == 0x48);
static_assert(sizeof(SmartParams) == 0x68);

}  // namespace
}  // namespace gt::world

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
bool sub_140a847f0(const void* a, const void* b);                 // type_info equality
int _stat64i32(const char* path, void* st);                       // CRT import
void* memcpy(void* dst, const void* src, std::size_t n);
void* memset(void* dst, int c, std::size_t n);

// game / engine
void* sub_140008d50();                                            // GetApp()
void* sub_14030d300();                                            // audio manager singleton
void sub_14018f810();                                             // default (empty) vtable slot 0xa0
std::string sub_140001770(std::uint32_t v);                       // std::to_string(unsigned)
std::string sub_14030a6a0();
std::string sub_1407926c0(const std::string* path, void* params);
std::string sub_1403f2560(const std::string* path);               // smart(path), this batch
std::uint64_t sub_1403f1800(void* dest, const void* src, std::int32_t op);
bool sub_1403f1e70(const void* functor, const std::string* path);  // this batch
void sub_1403f2980(void* self, void* surface, const std::string* path, std::uint32_t flag);
std::uint64_t sub_1405d4650(void* surface, float x, float y, const std::uint64_t* scale,
                            std::uint32_t a5, std::uint32_t a6, float a7, const float* pos,
                            std::uint64_t a9);
std::uint64_t sub_1405e01a0(void* surface, float x, float y, std::uint32_t a4, std::uint32_t a5,
                            const std::uint64_t* scale, std::uint32_t a7, std::uint32_t a8,
                            float a9, const float* pos, std::uint32_t a11, std::uint32_t a12,
                            std::uint64_t a13, const void* a14);
void sub_1405c51a0(std::uint32_t index, float a, float b, float c, float d);
void sub_14077bdc0(void* particles, std::int32_t type, float x, float y, std::int32_t a5,
                   float a6, std::int32_t a7, std::int32_t a8, void* fn9, void* fn10,
                   std::uint64_t a11);
void sub_140628ce0(void* p);
void* sub_1405d58c0(void* resources, const std::string* path, std::int32_t flag);
void sub_1405d4b90(void* surface, std::uint32_t flag);
void sub_1405d57c0(void* surface, const std::string* path, std::int32_t flag);
void sub_14015d8b0(void* commands, std::string&& cmd);
void sub_1405d4300(void* surface);                                // Surface::Surface()
void sub_1405cd950(void* surface);                                // Surface::~Surface() (base)
void sub_1405cda40(void* surface);                                // SurfaceAnim::~SurfaceAnim()
std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t hi);
void sub_140872260(void* flake, const float* rect, std::int32_t side, void* rng);
void sub_140872410(void* flake, const float* rect, void* rng);
}

namespace gt::world {
namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* At(const void* p, std::uintptr_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(p) + off);
}
inline float Bits(std::uint32_t u) { return std::bit_cast<float>(u); }

// std::function presence / invocation (manager at +0x10, invoker at +0x18).
inline void CheckFn(const void* self, std::uintptr_t off) {
    if (F<void*>(self, off + 0x10) == nullptr) sub_140b99cb0();
}
template <class Sig>
inline Sig* Invoker(const void* self, std::uintptr_t off) {
    return F<Sig*>(self, off + 0x18);
}
inline std::int32_t CallInt(const void* self, std::uintptr_t off) {
    return Invoker<std::int32_t(const void*)>(self, off)(At(self, off));
}

// lrand48()-style generator inlined by the original (state behind 0x140d04bc0).
inline std::int32_t Lrand48() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t x = (0x5deece66dull * *state + 0xb) & 0xffffffffffffull;
    *state = x;
    return static_cast<std::int32_t>(x >> 17);
}

// floorf() as expanded inline by the original (|x| < 2^23 path, sign kept).
inline float FloorInline(float x) {
    if (8388608.0f > __builtin_fabsf(x)) {
        float f = static_cast<float>(static_cast<std::int32_t>(x));
        if (!(f <= x)) f = f - 1.0f;
        x = std::bit_cast<float>(std::bit_cast<std::uint32_t>(f) |
                                 (std::bit_cast<std::uint32_t>(x) & 0x80000000u));
    }
    return x;
}

// vector<Flake(20 bytes)> size as computed by the original.
inline std::uint64_t FlakeCount(const char* state) {
    std::int64_t bytes = F<char*>(state, 0x48) - F<char*>(state, 0x40);
    return static_cast<std::uint64_t>(bytes >> 2) * 0xcccccccccccccccdull;
}

const char* RangeFmt() { return GB_GP(const char, 0x140c43978); }

inline void DrawCall(char* self, const WinterDrawCmd* cmd) {
    CheckFn(self, 0xc0);
    Invoker<void(const void*, const WinterDrawCmd*)>(self, 0xc0)(At(self, 0xc0), cmd);
}

// One horizontal tile row: start at x, step until x > limit.
inline void InitCmd(WinterDrawCmd* c, std::uint32_t index, float x, float y, float s,
                    std::uint32_t value_1c) {
    c->index = index;
    c->value_4 = 0;
    c->value_8 = 0;
    c->x = x;
    c->y = y;
    c->scale_x = s;
    c->scale_y = s;
    c->value_1c = value_1c;
    c->color = 0xffffffffu;
    c->value_24 = 0.0f;
    c->offset_x = 0.0f;
    c->offset_y = 0.0f;
    c->extended = 0;
}

}  // namespace

// 0x1403f1e70: smart()::{lambda(std::string const&)#1}::_M_invoke - file exists.
bool SmartExistsInvoke(const void* /*functor*/, const std::string* path) {
    alignas(16) std::uint8_t st[48] = {};
    return _stat64i32(path->c_str(), st) == 0;
}

// 0x1403f1eb0: draw-sprite lambda: picks the surface by index and draws it.
std::uint64_t WinterDrawSpriteInvoke(void* const* closure, const WinterDrawCmd* c) {
    char* self = static_cast<char*>(*closure);
    std::uint32_t idx = c->index;
    char* s;
    if (idx <= 6) {
        s = self + 0x188 + static_cast<std::uint64_t>(idx) * 0x88;
        if (F<std::int32_t>(s, 0x18) == 2000000000 && F<void*>(s, 0x50) == nullptr)
            return reinterpret_cast<std::uint64_t>(c);
    } else {
        if (idx <= 10)
            s = F<char*>(self, 0x540) + static_cast<std::uint64_t>(idx - 7) * 0x88;
        else
            s = F<char*>(self, 0x548);
        if (s == nullptr) return reinterpret_cast<std::uint64_t>(c);
        if (F<std::int32_t>(s, 0x18) == 2000000000 && F<void*>(s, 0x50) == nullptr)
            return reinterpret_cast<std::uint64_t>(c);
    }
    float x = c->x;
    float y = c->y;
    std::uint64_t scale = F<std::uint64_t>(c, 0x14);
    if (c->extended == 0) {
        float pos[2] = {x, y};
        return sub_1405d4650(s, x, y, &scale, c->value_1c, c->color, c->value_24, pos, 0);
    }
    float pos[2] = {x + c->offset_x, y + c->offset_y};
    alignas(16) std::uint8_t zero16[16] = {};
    return sub_1405e01a0(s, x, y, c->value_4, c->value_8, &scale, c->value_1c, c->color,
                         c->value_24, pos, 0, 0, 0, zero16);
}

// 0x1403f2040: fill-screen lambda(uint32 const&).
void WinterFillInvoke(const void* /*functor*/, const std::uint32_t* index) {
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    sub_1405c51a0(*index, 0.0f, 0.0f, w, h);
}

// 0x1403f2080: lazily load game/particles.rttex into self+0x548.
void WinterLoadParticlesInvoke(void* const* closure) {
    if (F<void*>(*closure, 0x548) != nullptr) return;
    char* resources = static_cast<char*>(sub_140008d50()) + 0x810;
    {
        std::string path("game/particles.rttex", 20);
        char* self = static_cast<char*>(*closure);
        void* surf = sub_1405d58c0(resources, &path, 1);
        F<void*>(self, 0x548) = surf;
    }
    char* a = F<char*>(*closure, 0x548);
    if (a != nullptr) {
        std::int32_t frames = F<std::int32_t>(a, 0x24) / 32;
        F<std::int32_t>(a, 0x74) = frames;
        F<std::int32_t>(a, 0x78) = frames;
        F<std::uint64_t>(a, 0x7c) = 0x4200000042000000ull;  // 32.0f, 32.0f
    }
}

// 0x1403f21c0: spawn-particle lambda(float, float, int): particle type 13.
void WinterSpawnParticleInvoke(void* const* closure, const float* x, const float* y,
                               const std::int32_t* amount) {
    FnSlot f60{};
    FnSlot f80{};
    FnSlot fa0{};
    FnSlot fc0{};
    sub_14077bdc0(*closure, 13, *x, *y, 0, static_cast<float>(*amount), 0, 0, &f80, &f60, 0);
}

// 0x1403f2350 / 0x1403f23d0: boost::function functor managers of the two
// lambda(VariantList*) (functor stored in place, one pointer).
static void VariantLambdaManage(void* const* in, void** out, std::uint32_t op, const void* ti) {
    if (op == 4) {  // get_functor_type_tag
        out[0] = const_cast<void*>(ti);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1) {  // clone / move
        out[0] = in[0];
        return;
    }
    if (op == 2) return;  // destroy
    if (op != 3) {
        out[0] = const_cast<void*>(ti);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    // check_functor_type_tag
    bool same = sub_140a847f0(out[0], ti);
    out[0] = same ? const_cast<void**>(in) : nullptr;
}
void WinterVariantLambda1Manage(void* const* in, void** out, std::uint32_t op) {
    VariantLambdaManage(in, out, op, GB_GP(void, 0x140c44830));
}
void WinterVariantLambda2Manage(void* const* in, void** out, std::uint32_t op) {
    VariantLambdaManage(in, out, op, GB_GP(void, 0x140c44820));
}

// 0x1403f2450: lambda: stop the pending audio state.
void WinterStopAudioInvoke(void* const* closure) {
    char* self = static_cast<char*>(*closure);
    if (F<std::uint8_t>(self, 0x5fc) != 0) {
        F<std::int32_t>(self, 0x5f8) = 0;
        sub_140628ce0(self + 0x550);
        F<std::uint8_t>(self, 0x5fc) = 0;
    }
}

// 0x1403f2490: std::vector<uint32_t>::_M_realloc_append(uint32_t const&).
void VectorU32ReallocAppend(std::uint32_t** v, const std::uint32_t* value) {
    std::uint32_t* old = v[0];
    std::int64_t bytes = reinterpret_cast<char*>(v[1]) - reinterpret_cast<char*>(old);
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 2);
    if (n == 0x1fffffffffffffffull) std::__throw_length_error(GB_GP(const char, 0x140c43940));
    std::uint64_t len = n + (n != 0 ? n : 1);
    if (len > 0x1fffffffffffffffull) len = 0x1fffffffffffffffull;
    std::uint64_t cap_bytes = len * 4;
    char* nb = static_cast<char*>(sub_140af2030(cap_bytes));
    F<std::uint32_t>(nb, static_cast<std::uintptr_t>(bytes)) = *value;
    if (bytes != 0) memcpy(nb, old, static_cast<std::size_t>(bytes));
    char* finish = nb + bytes + 4;
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(v[2]) -
                                                      reinterpret_cast<char*>(old)));
    v[0] = reinterpret_cast<std::uint32_t*>(nb);
    v[1] = reinterpret_cast<std::uint32_t*>(finish);
    v[2] = reinterpret_cast<std::uint32_t*>(nb + cap_bytes);
}

// 0x1403f2560: `anonymous namespace'::smart(std::string const&) (hidden result).
std::string* Smart(std::string* result, const std::string* path) {
    SmartParams p{2, 1, std::string(), std::string(), FnSlot{}};
    p.name = sub_14030a6a0();
    p.base = *reinterpret_cast<const std::string*>(static_cast<char*>(sub_140008d50()) + 0x10ec0);
    {
        FnSlot old = p.exists;
        p.exists.storage[0] = 0;
        p.exists.storage[1] = 0;
        p.exists.manager = &sub_1403f1800;
        p.exists.invoker = reinterpret_cast<void*>(&sub_1403f1e70);
    }
    new (result) std::string(sub_1407926c0(path, &p));
    return result;
}

// 0x1403f2980: load one SurfaceAnim and queue its "L|..." command.
void WinterLoadSurface(char* self, char* surface, const std::string* path, std::uint8_t flag) {
    std::uint32_t f = flag;  // movzx edi, r9b
    sub_1405d4b90(surface, f);
    {
        std::string h = sub_140001770(F<std::uint32_t>(surface, 0x34));
        std::string w = sub_140001770(f);
        sub_14015d8b0(self + 0x608,
                      "L|" + *path + "|" + std::move(w) + "|" + std::move(h) + "|0");
    }
    sub_1405d57c0(surface, &static_cast<const std::string&>(sub_1403f2560(path)), 0);
}

namespace {
struct SurfaceArrayGuard {
    char* arr;
    std::int32_t constructed;
    bool active;
    ~SurfaceArrayGuard() {
        if (!active) return;
        for (std::int32_t i = constructed; i > 0;) {
            --i;
            sub_1405cda40(arr + static_cast<std::int64_t>(i) * 0x88);
        }
        sub_140af1ff0(arr, 0x220);
    }
};

void QueueAnimCmd(char* self, const char* cmd) {
    sub_14015d8b0(self + 0x608, std::string(cmd, 5));
}
}  // namespace

// 0x1403f31f0: lambda: (re)create the 4 groch SurfaceAnims at self+0x540.
void WinterLoadGrochInvoke(void* const* closure) {
    char* self = static_cast<char*>(*closure);
    char* arr = static_cast<char*>(sub_140af2030(0x220));
    memset(arr, 0, 0x220);
    {
        SurfaceArrayGuard g{arr, 0, true};
        for (std::int32_t k = 0; k < 4; ++k) {
            char* e = arr + k * 0x88;
            sub_1405d4300(e);
            g.constructed = k + 1;
            F<char*>(e, 0) = GB_G(char*, 0x140d07e20) + 0x10;
            F<std::uint64_t>(e, 0x74) = 0x100000001ull;
            F<std::uint64_t>(e, 0x7c) = 0;
        }
        g.active = false;
    }
    char* old = F<char*>(self, 0x540);
    F<char*>(self, 0x540) = arr;
    if (old != nullptr) {
        char* vt = GB_G(char*, 0x140d07e20) + 0x10;
        char* e = old + 0x220;
        do {
            e -= 0x88;
            F<char*>(e, 0) = vt;
            sub_1405cd950(e);
        } while (old != e);
        sub_140af1ff0(old, 0x220);
        arr = F<char*>(self, 0x540);
    }
    F<std::int32_t>(arr, 0x34) = 0;
    {
        std::string s("game/groch_b.rttex", 18);
        sub_1403f2980(self, F<char*>(self, 0x540), &s, 1);
    }
    {
        std::string s("game/groch_h.rttex", 18);
        sub_1403f2980(self, F<char*>(self, 0x540) + 0x198, &s, 1);
    }
    {
        char* e = F<char*>(self, 0x540) + 0x198;
        std::int32_t w = F<std::int32_t>(e, 0x24);
        std::int32_t h = F<std::int32_t>(e, 0x28);
        F<std::uint64_t>(e, 0x74) = 0x100000002ull;
        F<float>(e, 0x7c) = static_cast<float>(w / 2);
        F<float>(e, 0x80) = static_cast<float>(h);
    }
    QueueAnimCmd(self, "A|2|1");
    {
        std::string s("game/groch_l.rttex", 18);
        sub_1403f2980(self, F<char*>(self, 0x540) + 0x88, &s, 1);
    }
    {
        char* e = F<char*>(self, 0x540) + 0x88;
        std::int32_t w = F<std::int32_t>(e, 0x24);
        std::int32_t h = F<std::int32_t>(e, 0x28);
        F<std::uint64_t>(e, 0x74) = 0x100000002ull;
        F<float>(e, 0x7c) = static_cast<float>(w / 2);
        F<float>(e, 0x80) = static_cast<float>(h);
    }
    QueueAnimCmd(self, "A|2|1");
    {
        std::string s("game/groch_a.rttex", 18);
        sub_1403f2980(self, F<char*>(self, 0x540) + 0x110, &s, 1);
    }
    {
        char* e = F<char*>(self, 0x540) + 0x110;
        std::int32_t w = F<std::int32_t>(e, 0x24);
        F<std::uint64_t>(e, 0x74) = 0x100000004ull;
        std::int32_t h = F<std::int32_t>(e, 0x28);
        F<float>(e, 0x7c) = static_cast<float>(w / 4);
        F<float>(e, 0x80) = static_cast<float>(h);
    }
    QueueAnimCmd(self, "A|4|1");
}

// 0x1403f3720: NativeWinterBackground update (snow flakes, wind, scroll).
// WinterState (self+0x180): +0 bool winter-mode, +4 fade, +8/+0xc position,
// +0x10/+0x14 zoom, +0x18 respawn timer, +0x1c (copy of +0x10), +0x34..+0x3c
// scroll, +0x40 vector<Flake{x,y,vx,vy,f10}>, +0x60..+0x7c wind, +0x80..+0xa4.
void WinterUpdate(char* self, float x, float y) {
    char* st = F<char*>(self, 0x180);
    F<float>(st, 0x8) = x;
    F<float>(st, 0xc) = y;
    CheckFn(self, 0x0);
    const float dt = static_cast<float>(CallInt(self, 0x0)) / 1000.0f;
    if (F<std::uint8_t>(st, 0) != 0) {
        float v = 200.0f * dt * 0.1f + F<float>(st, 0x34);
        if (!(1024.0f > v)) v = v - 1024.0f;
        F<float>(st, 0x34) = v;
    } else {
        CheckFn(self, 0x0);
        const float d2 = static_cast<float>(CallInt(self, 0x0)) / 1000.0f;
        float v = F<float>(st, 0x64) * d2 + F<float>(st, 0x60);
        if (v > 45.0f)
            F<std::uint64_t>(st, 0x60) = 0xc2b4000042340000ull;
        else if (-45.0f > v)
            F<std::uint64_t>(st, 0x60) = 0x42b40000c2340000ull;
        else
            F<float>(st, 0x60) = v;
        v = F<float>(st, 0x70) * d2 + F<float>(st, 0x68);
        if (v > 0.0f) {
            F<std::uint32_t>(st, 0x68) = 0;
            F<std::uint32_t>(st, 0x70) = 0xc1a00000u;  // -20.0f
        } else if (-8.0f > v) {
            F<std::uint32_t>(st, 0x70) = 0x42700000u;  // 60.0f
            F<float>(st, 0x68) = -8.0f;
        } else {
            F<float>(st, 0x68) = v;
        }
        v = F<float>(st, 0x74) * d2 + F<float>(st, 0x6c);
        if (v > 0.0f) {
            F<std::uint32_t>(st, 0x74) = 0xc1a00000u;
            F<float>(st, 0x6c) = 0.0f;
        } else if (-8.0f > v) {
            F<std::uint32_t>(st, 0x74) = 0x42700000u;
            F<float>(st, 0x6c) = -8.0f;
        } else {
            F<float>(st, 0x6c) = v;
        }
        v = d2 * F<float>(st, 0x7c) + F<float>(st, 0x78);
        if (v > 6.0f)
            F<std::uint64_t>(st, 0x78) = 0xc180000040c00000ull;
        else if (-6.0f > v)
            F<std::uint64_t>(st, 0x78) = 0x42080000c0c00000ull;
        else
            F<float>(st, 0x78) = v;
        const float w = 250.0f * dt;
        v = 0.1f * w + F<float>(st, 0x34);
        if (v >= 512.0f) v = v - 512.0f;
        F<float>(st, 0x34) = v;
        v = 0.2f * w + F<float>(st, 0x38);
        if (v >= 512.0f) v = v - 512.0f;
        F<float>(st, 0x38) = v;
        v = w * 0.3f + F<float>(st, 0x3c);
        if (v >= 512.0f) v = v - 512.0f;
        F<float>(st, 0x3c) = v;
    }

    CheckFn(self, 0x40);
    const float* cam = Invoker<const float*(const void*)>(self, 0x40)(At(self, 0x40));
    const float cx = cam[0];
    const float rx = cam[6] + cx;
    const float cy = cam[1];
    const float by = cam[7] + cy;
    alignas(16) float rect[4] = {cx, cy, rx, by};

    float t = F<float>(st, 0x18);
    if (t > 0.0f) {
        t = t - dt;
        if (0.0f >= t) {
            F<std::uint32_t>(st, 0x18) = 0;
            for (std::uint64_t i = 0; i != 250; ++i) {
                std::uint64_t n = FlakeCount(st);
                if (i >= n) sub_140b99ad0(RangeFmt(), i, n);
                sub_140872410(F<char*>(st, 0x40) + i * 20, rect, self + 0x60);
            }
            F<std::uint64_t>(st, 0x1c) = F<std::uint64_t>(st, 0x10);
        } else {
            F<float>(st, 0x18) = t;
        }
    }

    std::uint32_t moved = 0;
    for (std::uint64_t i = 0; i != 250; ++i) {
        std::uint64_t n = FlakeCount(st);
        if (i >= n) sub_140b99ad0(RangeFmt(), i, n);
        float* p = reinterpret_cast<float*>(F<char*>(st, 0x40) + i * 20);
        const float g = F<std::uint8_t>(st, 0) != 0 ? 0.0f : -100.0f;
        CheckFn(self, 0x0);
        const float d = static_cast<float>(CallInt(self, 0x0)) / 1000.0f;
        float vx = p[2];
        const float nx = (d * vx + p[0]) + g * d;
        const float ny = p[1] + p[3] * d;
        p[0] = nx;
        p[1] = ny;
        const float d20 = d * 20.0f;
        p[4] = (((g * 0.5f) + vx) * 0.5f) * d20 + p[4];
        const float m = (rx - cx) * 0.03125f;
        if (cx - m > nx) {
            ++moved;
            sub_140872260(p, rect, 3, self + 0x60);
            continue;
        }
        if (nx > rx + m) {
            ++moved;
            sub_140872260(p, rect, 2, self + 0x60);
        } else if (ny > by + m) {
            sub_140872260(p, rect, 0, self + 0x60);
            ++moved;
        } else if (cy - m > ny) {
            ++moved;
            sub_140872260(p, rect, 1, self + 0x60);
        } else {
            using RandF = float(const void*, const float*, const float*);
            float r;
            if (F<void*>(self, 0x90) != nullptr) {
                float lo = -d20;
                float hi = d20;
                r = Invoker<RandF>(self, 0x80)(At(self, 0x80), &lo, &hi);
                vx = p[2];
            } else {
                std::int32_t k;
                if (F<void*>(self, 0xb0) != nullptr) {
                    k = CallInt(self, 0xa0);
                    vx = p[2];
                } else {
                    k = Lrand48();
                }
                r = ((static_cast<float>(k) * Bits(0x30000000u)) * (d20 + d20)) - d20;
            }
            const float twelve = 12.0f * d;
            p[2] = r + vx;
            const float m6 = d * -6.0f;
            float r2;
            if (F<void*>(self, 0x90) != nullptr) {
                float lo = m6;
                float hi = twelve;
                r2 = Invoker<RandF>(self, 0x80)(At(self, 0x80), &lo, &hi);
            } else {
                std::int32_t k = F<void*>(self, 0xb0) != nullptr ? CallInt(self, 0xa0) : Lrand48();
                r2 = m6 + (static_cast<float>(k) * Bits(0x30000000u)) * (twelve - m6);
            }
            p[3] = r2 + p[3];
        }
    }
    if (moved > 0x3e) F<float>(st, 0x18) = dt;
    if (F<std::uint8_t>(st, 0) == 0) return;

    CheckFn(self, 0x0);
    const float d = static_cast<float>(CallInt(self, 0x0)) / 1000.0f;
    float v = F<float>(st, 0x80) + d;
    v = (3.0f < v) ? 3.0f : v;
    F<float>(st, 0x80) = v;
    while (v > 0.5f) {
        v = v - 0.5f;
        F<float>(st, 0x80) = v;
        CheckFn(self, 0x140);
        std::int32_t cnt = CallInt(self, 0x140);
        if (cnt != 0) {
            std::int32_t a = sub_14075f4c0(self + 0x60, -40, 40);
            float fa = static_cast<float>(a);
            std::int32_t b = sub_14075f4c0(self + 0x60, -80, -40);
            float px = fa + F<float>(st, 0x84);
            float py = static_cast<float>(b) + F<float>(st, 0x88);
            std::int32_t amount = cnt;
            CheckFn(self, 0x160);
            Invoker<void(const void*, const float*, const float*, const std::int32_t*)>(self, 0x160)(
                At(self, 0x160), &px, &py, &amount);
        }
        v = F<float>(st, 0x80);
    }
    const float wind = F<float>(st, 0x8c) + d * F<float>(st, 0x90);
    F<float>(st, 0x8c) = wind;
    float a4;
    float c;
    if (wind > 10.0f) {
        F<std::uint64_t>(st, 0x8c) = 0xc2f0000041200000ull;
        a4 = Bits(0x3fd55555u);  // 1.6666666f
        c = -7.5f;
    } else if (-50.0f > wind) {
        F<std::uint64_t>(st, 0x8c) = 0x42f00000c2480000ull;
        a4 = Bits(0xc1055555u);  // -8.333333f
        c = 0.0f;
    } else {
        a4 = wind / 6.0f;
        c = 0.0f;
        if (!(-20.0f > wind)) c = (wind + 20.0f) * -0.25f;
    }
    F<float>(st, 0xa4) = a4;
    F<float>(st, 0x94) = c;
    F<float>(st, 0x98) = c;
}

// 0x1403f4120: NativeWinterBackground draw (background, tiled layers, fade).
void WinterDraw(char* self, const float* offset, float alpha) {
    CheckFn(self, 0x40);
    const float* cam = Invoker<const float*(const void*)>(self, 0x40)(At(self, 0x40));
    char* st = F<char*>(self, 0x180);
    const float z = cam[2];
    if (z != F<float>(st, 0x10) || z != F<float>(st, 0x14)) {
        F<float>(st, 0x10) = z;
        F<float>(st, 0x14) = z;
        CheckFn(self, 0x0);
        float t = static_cast<float>(CallInt(self, 0x0)) / 1000.0f;
        F<float>(st, 0x18) = t + t;
        st = F<char*>(self, 0x180);
    }
    using PtrFn = void(const void*, const void*);
    if (F<std::uint8_t>(st, 0) != 0) {
        std::uint32_t color = 0xefce3dffu;
        CheckFn(self, 0xe0);
        Invoker<PtrFn>(self, 0xe0)(At(self, 0xe0), &color);
    } else {
        WinterDrawCmd c;
        c.index = 0;
        c.value_4 = 0;
        c.value_8 = 0;
        c.x = 0.0f;
        c.y = 0.0f;
        c.scale_x = F<float>(st, 0x8) * 0.125f;
        c.scale_y = F<float>(st, 0xc) * 0.015625f;
        c.value_1c = 0;
        c.color = 0xffffffffu;
        c.value_24 = 0.0f;
        c.offset_x = 0.0f;
        c.offset_y = 0.0f;
        c.extended = 0;
        CheckFn(self, 0xc0);
        Invoker<PtrFn>(self, 0xc0)(At(self, 0xc0), &c);
    }

    if (alpha > 0.1f) {
        float w = F<float>(st, 0x8);
        const float s = 0.001953125f * w;
        const float step = 512.0f * s;
        float xx = (-0.2f * offset[0]) * F<float>(st, 0x10);
        xx = FloorInline(xx);
        float x7;
        do {
            x7 = xx;
            xx = xx + step;
        } while (0.0f > xx);
        if (w >= x7) {
            const float y = (2.0f + F<float>(st, 0xc)) + (-46.0f * s);
            do {
                WinterDrawCmd c;
                InitCmd(&c, 1, x7, y, s, 4);
                DrawCall(self, &c);
                x7 = x7 + step;
            } while (w >= x7);
        }

        if (F<std::uint8_t>(st, 0) == 0) {
            float a0 = offset[0];
            float zoom = F<float>(st, 0x10);
            float w2 = F<float>(st, 0x8);
            const float m20 = -20.0f * s;
            xx = ((-0.2f * a0) * zoom) - (F<float>(st, 0x34) * s);
            xx = FloorInline(xx);
            do {
                x7 = xx;
                xx = xx + step;
            } while (0.0f > xx);
            if (w2 >= x7) {
                do {
                    WinterDrawCmd c;
                    InitCmd(&c, 4, x7, m20, s, 0);
                    DrawCall(self, &c);
                    x7 = x7 + step;
                } while (w2 >= x7);
                w2 = F<float>(st, 0x8);
                a0 = offset[0];
                zoom = F<float>(st, 0x10);
            }
            xx = ((a0 * -0.4f) * zoom) - (F<float>(st, 0x38) * s);
            xx = FloorInline(xx);
            do {
                x7 = xx;
                xx = xx + step;
            } while (0.0f > xx);
            if (w2 >= x7) {
                do {
                    WinterDrawCmd c;
                    InitCmd(&c, 5, x7, m20, s, 0);
                    DrawCall(self, &c);
                    x7 = x7 + step;
                } while (w2 >= x7);
            }
        }

        CheckFn(self, 0x120);
        Invoker<void(const void*)>(self, 0x120)(At(self, 0x120));
        float a0 = offset[0];
        float zoom = F<float>(st, 0x10);
        float yb = F<float>(st, 0xc) + 2.0f;
        float w3 = F<float>(st, 0x8);
        xx = (-0.4f * a0) * zoom;
        xx = FloorInline(xx);
        do {
            x7 = xx;
            xx = xx + step;
        } while (0.0f > xx);
        if (w3 >= x7) {
            const float y = yb + 60.0f * s;
            do {
                WinterDrawCmd c;
                InitCmd(&c, 2, x7, y, s, 4);
                DrawCall(self, &c);
                x7 = x7 + step;
            } while (w3 >= x7);
            yb = 2.0f + F<float>(st, 0xc);
            w3 = F<float>(st, 0x8);
            a0 = offset[0];
            zoom = F<float>(st, 0x10);
        }
        xx = (a0 * -0.6f) * zoom;
        xx = FloorInline(xx);
        do {
            x7 = xx;
            xx = xx + step;
        } while (0.0f > xx);
        if (w3 >= x7) {
            do {
                WinterDrawCmd c;
                InitCmd(&c, 3, x7, yb, s, 4);
                DrawCall(self, &c);
                x7 = x7 + step;
            } while (w3 >= x7);
        }

        const float fv = 255.0f * F<float>(st, 0x4);
        if (!__builtin_isnan(fv)) {
            bool fade = false;
            std::int32_t col = 0;
            if (fv >= 2147483648.0f) {
                col = 0x7ffffeff;
                fade = true;
            } else if (!(-2147483648.0f >= fv)) {
                std::int32_t a = static_cast<std::int32_t>(fv);
                if (a > 0) {
                    col = a - 0x100;
                    fade = true;
                }
            }
            if (fade) {
                std::int32_t color = col;
                CheckFn(self, 0xe0);
                Invoker<PtrFn>(self, 0xe0)(At(self, 0xe0), &color);
                const float prev = F<float>(st, 0x4);
                CheckFn(self, 0x0);
                F<float>(st, 0x4) = static_cast<float>(CallInt(self, 0x0)) / -1000.0f + prev;
            }
        }
    }

    if (F<std::uint8_t>(self, 0x620) != 0) return;
    CheckFn(self, 0x628);
    const float vol = Invoker<float(const void*)>(self, 0x628)(At(self, 0x628)) * 0.25f;
    if (!(vol != F<float>(self, 0x600))) return;
    F<float>(self, 0x600) = vol;
    if (F<std::uint8_t>(self, 0x5fc) != 0) return;
    if ((F<std::uint32_t>(self, 0x5f8) & 0xfffffffdu) != 0) return;
    if (F<void*>(self, 0x5e0) == nullptr) return;
    void* audio = sub_14030d300();
    auto fn = GB_VCALL(void(void*, void*, float), audio, 0xa0);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_14018f810)) return;
    fn(audio, F<void*>(self, 0x5e0), vol);
}

}  // namespace gt::world

GB_HOOK(0x1403f1e70, gt::world::SmartExistsInvoke)
GB_HOOK(0x1403f1eb0, gt::world::WinterDrawSpriteInvoke)
GB_HOOK(0x1403f2040, gt::world::WinterFillInvoke)
GB_HOOK(0x1403f2080, gt::world::WinterLoadParticlesInvoke)
GB_HOOK(0x1403f21c0, gt::world::WinterSpawnParticleInvoke)
GB_HOOK(0x1403f2350, gt::world::WinterVariantLambda1Manage)
GB_HOOK(0x1403f23d0, gt::world::WinterVariantLambda2Manage)
GB_HOOK(0x1403f2450, gt::world::WinterStopAudioInvoke)
GB_HOOK(0x1403f2490, gt::world::VectorU32ReallocAppend)
GB_HOOK(0x1403f2560, gt::world::Smart)
GB_HOOK(0x1403f2980, gt::world::WinterLoadSurface)
GB_HOOK(0x1403f31f0, gt::world::WinterLoadGrochInvoke)
GB_HOOK(0x1403f3720, gt::world::WinterUpdate)
GB_HOOK(0x1403f4120, gt::world::WinterDraw)
