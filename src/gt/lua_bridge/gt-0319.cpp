// Batch gt-0319 (index 318): 0x1404cbdc0 .. 0x1404ccf4d.
// gt::ClientLuaTexturesNative (typeinfo names "gt::ClientLuaTexturesNative::
// ClientLuaTexturesNative(gt::lua::ClientLuaAssetLimits)::{lambda...}") helpers:
// the texture-token map (std::map<unsigned long long, GLuint>, node 0x40)
// erase/destructor/release paths, boost::function managers for the two
// lambda(void) callbacks (they hold boost weak_ptrs), std::function managers
// for the upload/release lambdas (they hold a std::shared_ptr), the native
// PNG / sprite-scene pixel verification helpers, and the native sprite scene
// state helpers ("native sprite scene is not reentrant").
//
// Translated from rebuild-asm/text/chunks/1404c13a0.asm (out/cache/text.dis
// for the landing pads; LSDA call-site tables parsed from .xdata),
// cross-checked with Hex-Rays.
//
// Layouts (no owning header yet, accessed through GB_FIELD):
//   std::_Rb_tree node: +0x10 left, +0x18 right, +0x20 u64 key, +0x28 u32 GL name
//   boost sp_counted_base: +0x00 vtable (+0x08 deleting dtor, +0x18 destroy),
//                          +0x08 use_count, +0x0c weak_count
//   std::_Sp_counted_base: +0x08 use_count
//   texture owner (cc060): +0x18 map header, +0x20 root, +0x28 leftmost,
//                          +0x50 std::string, +0x70/+0x78 and +0x80/+0x88
//                          (ptr, boost counter) pairs
//   texture registry (cc1a0): +0x08 map header, +0x10 root, +0x28 count,
//                          +0x38 bool error flag, +0x40 error string (sub_140b7fd32)
//   sprite scene (ccaf0..cccd0): +0x40/+0x48 vector<0x50 stride, std::string first>,
//                          +0x58..+0x8f 56-byte state, +0x91 busy byte,
//                          +0x98 std::string
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
bool sub_140a847f0(const void* self, const void* other);              // std::type_info::operator==
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                        // _Rb_tree_rebalance_for_erase
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1,
                    const char* s, std::uint64_t len2);               // std::string::_M_replace
std::uint64_t gb_strlen(const char* s) __asm__("strlen");               // strlen (import thunk 0x1409e1260)
void sub_140abd5c0(void* exc, const char* what);                      // runtime_error-type ctor
void sub_140abd840(void* exc);                                        // its dtor
void sub_140ac6080(void* exc, const char* what);                      // runtime_error-type ctor
void sub_140ac61e0(void* exc);                                        // its dtor
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // ~logic_error()
// original code
void sub_1404c13a0(void* self, void* arg);
void sub_140006e40(void* p);
void sub_1400014a0(void* count);                                      // sp_counted_base::destroy (default)
void sub_14008c2e0(void* count);                                      // sp_counted_base::weak_release
void sub_1400057b0(void* count);                                      // std::_Sp_counted_base::_M_release
void sub_1405e3160();
std::uint64_t sub_140305160(const char* fmt, ...);
void sub_140b7fd32(void* registry, const char* msg) noexcept;         // sets +0x38, assigns +0x40 (swallows)
}

namespace gt::lua_bridge {
namespace {

using GlDeleteTextures = void (*)(int n, const std::uint32_t* names);
using GlGetError = std::uint32_t (*)();
using GlGetIntegerv = void (*)(std::uint32_t pname, std::int32_t* data);
using GlReadPixels = void (*)(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h,
                              std::uint32_t format, std::uint32_t type, void* pixels);

using VoidFn = void (*)(void*);

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// typeinfo 0x140d06a80 / dtor 0x140abd840 / ctor 0x140abd5c0
[[noreturn]] void ThrowError5c0(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// typeinfo 0x140d06aa0 / dtor 0x140ac61e0 / ctor 0x140ac6080
[[noreturn]] void ThrowError6080(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa5ba0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// boost weak_ptr release with the default destroy() devirtualised
// (destroy == sub_1400014a0 -> deleting destructor, vtable +0x08).
inline void WeakReleaseDevirt(char* cnt) {
    if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, cnt, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        char* vt = GB_FIELD(char*, cnt, 0);
        auto destroy = GB_FIELD(VoidFn, vt, 0x18);
        if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
            GB_FIELD(VoidFn, vt, 0x8)(cnt);
        else
            destroy(cnt);
    }
}

// boost weak_ptr release, plain virtual destroy() (vtable +0x18).
inline void WeakRelease(char* cnt) {
    if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, cnt, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        GB_FIELD(VoidFn, GB_FIELD(char*, cnt, 0), 0x18)(cnt);
}

// boost weak_add_ref: lock add +0xc, trap when the result wraps to zero.
inline void WeakAddRef(char* cnt) {
    if (__atomic_add_fetch(&GB_FIELD(std::int32_t, cnt, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        __builtin_trap();
}

// std::_Sp_counted_base::_M_add_ref_copy with overflow trap.
inline void SharedAddRef(char* cnt) {
    if (__atomic_fetch_add(&GB_FIELD(std::int32_t, cnt, 0x8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
        __builtin_trap();
}

// abs(d) as "mov eax,edx; neg eax; cmovs eax,edx" (INT_MIN stays INT_MIN).
inline std::int32_t AbsDiff(std::int32_t d) {
    std::int32_t a = -d;
    if (a < 0) a = d;
    return a;
}

struct PixelSample {
    std::uint8_t r, g, b, a;
};

// glGetIntegerv(GL_VIEWPORT) + glReadPixels(1x1, GL_RGBA, GL_UNSIGNED_BYTE)
// at the point (x, y) given in the screen space of the two original ints
// pointed to by 0x140d099a0 (width) / 0x140d099b0 (height).
inline std::uint32_t ReadPixelAt(float x, float y) {
    std::int32_t vp[4] = {0, 0, 0, 0};
    GB_G(GlGetIntegerv, 0x140df4e38)(0xba2, vp);
    std::uint32_t pixels = 0;
    std::int32_t py = vp[1] + vp[3] - 1 -
                      static_cast<std::int32_t>((static_cast<float>(vp[3]) * y) /
                                                static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
    std::int32_t px = static_cast<std::int32_t>((static_cast<float>(vp[2]) * x) /
                                                static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0))) +
                      vp[0];
    GB_G(GlReadPixels, 0x140df4eb0)(px, py, 1, 1, 0x1908, 0x1401, &pixels);
    return pixels;
}

}  // namespace

// 0x1404cbdc0 / 0x1404cbdd0: empty functions (single ret). Not hooked: the
// entries are too small to patch (build.py --check).
void sub_1404cbdc0() {}
void sub_1404cbdd0() {}

// 0x1404cbde0: forwards **arg to sub_1404c13a0 and returns self.
void* sub_1404cbde0(void* self, void* const* const* arg) {
    sub_1404c13a0(self, **arg);
    return self;
}

// 0x1404cbe00: std::_Rb_tree<u64, pair<const u64, GLuint>>::_M_erase (node 0x40).
void sub_1404cbe00(char* x) {
    while (x != nullptr) {
        sub_1404cbe00(GB_FIELD(char*, x, 0x18));
        char* y = GB_FIELD(char*, x, 0x10);
        sub_140af1ff0(x, 0x40);
        x = y;
    }
}

// 0x1404cbfb0 .. 0x1404cbfe0: deleting destructors of trivially destructible objects.
void sub_1404cbfb0(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1404cbfc0(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1404cbfd0(void* p) { sub_140af1ff0(p, 0x90); }
void sub_1404cbfe0(void* p) { sub_140af1ff0(p, 0x90); }

// 0x1404cbff0: verification check: counts the check, throws when it fails.
void sub_1404cbff0(bool ok, const char* msg) {
    GB_G(std::int32_t, 0x140defd10) += 1;
    if (!ok) ThrowError5c0(msg);
}

// 0x1404cc060: destructor of the native texture owner: deletes every live GL
// texture of the token map, releases both connection weak refs, frees the
// string and the map nodes.
void sub_1404cc060(char* self) {
    sub_140006e40(self + 0x70);
    char* header = self + 0x18;
    sub_140006e40(self + 0x80);
    char* n = GB_FIELD(char*, self, 0x28);
    if (n != header) {
        GlDeleteTextures del = GB_G(GlDeleteTextures, 0x140df4dd0);
        do {
            if (GB_FIELD(std::uint32_t, n, 0x28) != 0) del(1, &GB_FIELD(std::uint32_t, n, 0x28));
            n = static_cast<char*>(sub_140aec260(n));
        } while (header != n);
    }
    sub_140006e40(self + 0x80);
    if (char* c = GB_FIELD(char*, self, 0x88)) WeakReleaseDevirt(c);
    sub_140006e40(self + 0x70);
    if (char* c = GB_FIELD(char*, self, 0x78)) WeakReleaseDevirt(c);
    char* s = GB_FIELD(char*, self, 0x50);
    if (s != self + 0x60) sub_140af1ff0(s, GB_FIELD(std::uint64_t, self, 0x60) + 1);
    for (char* x = GB_FIELD(char*, self, 0x20); x != nullptr;) {
        sub_1404cbe00(GB_FIELD(char*, x, 0x18));
        char* y = GB_FIELD(char*, x, 0x10);
        sub_140af1ff0(x, 0x40);
        x = y;
    }
}

// 0x1404cc1a0: release one native texture token (lambda(unsigned long long,
// ClientLuaTextureRelease) body): erase the map entry, glDeleteTextures, and
// on a GL error record it in the registry and rethrow.
void sub_1404cc1a0(char* const* const* functor, const std::uint64_t* token) {
    char* reg = **functor;
    char* header = reg + 8;
    char* x = GB_FIELD(char*, reg, 0x10);
    if (x == nullptr) ThrowError6080(GB_GP(const char, 0x140c6a680));
    std::uint64_t key = *token;
    char* y = header;
    while (x != nullptr) {
        if (GB_FIELD(std::uint64_t, x, 0x20) >= key) {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        } else {
            x = GB_FIELD(char*, x, 0x18);
        }
    }
    if (header == y || key < GB_FIELD(std::uint64_t, y, 0x20))
        ThrowError6080(GB_GP(const char, 0x140c6a680));  // "native texture token is stale"
    const char* msg = GB_GP(const char, 0x140c6a69e);    // "native texture release failed"
    std::uint32_t tex = GB_FIELD(std::uint32_t, y, 0x28);
    void* node = sub_140aec890(y, header);
    sub_140af1ff0(node, 0x40);
    GB_FIELD(std::uint64_t, reg, 0x28) -= 1;
    sub_1405e3160();
    GB_G(GlDeleteTextures, 0x140df4dd0)(1, &tex);
    try {
        if (GB_G(GlGetError, 0x140df4e28)() != 0) ThrowError5c0(msg);
    } catch (...) {
        sub_140b7fd32(reg, msg);
        throw;
    }
}

// 0x1404cc310: boost::function functor_manager for the heap-stored
// ClientLuaTexturesNative lambda(void)#1 (32 bytes: two boost weak_ptrs).
void sub_1404cc310(char** in, char** out, std::int32_t op) {
    const void* ti = GB_GP(const void, 0x140c6bb28);
    switch (op) {
    case 0: {  // clone
        char* src = *in;
        char* f = static_cast<char*>(sub_140af2030(0x20));
        std::memcpy(f, src, 0x10);
        if (char* c = GB_FIELD(char*, f, 0x8)) WeakAddRef(c);
        std::memcpy(f + 0x10, src + 0x10, 0x10);
        if (char* c = GB_FIELD(char*, f, 0x18)) WeakAddRef(c);
        *out = f;
        return;
    }
    case 1:  // move
        *out = *in;
        *in = nullptr;
        return;
    case 2: {  // destroy
        char* f = *out;
        if (f != nullptr) {
            if (char* c = GB_FIELD(char*, f, 0x18)) WeakRelease(c);
            if (char* c = GB_FIELD(char*, f, 0x8)) WeakRelease(c);
            sub_140af1ff0(f, 0x20);
        }
        *out = nullptr;
        return;
    }
    case 3:  // check_functor_type
        if (sub_140a847f0(*out, ti))
            *out = *in;
        else
            *out = nullptr;
        return;
    default:  // get_functor_type
        GB_FIELD(const void*, out, 0) = ti;
        GB_FIELD(std::uint16_t, out, 8) = 0;
        return;
    }
}

// 0x1404cc490: boost::function functor_manager for the locally stored
// ClientLuaTexturesNative lambda(void)#2 (16 bytes: one boost weak_ptr).
void sub_1404cc490(char* in, char* out, std::int32_t op) {
    const void* ti = GB_GP(const void, 0x140c6bb18);
    if (op == 4) {
        GB_FIELD(const void*, out, 0) = ti;
        GB_FIELD(std::uint16_t, out, 8) = 0;
        return;
    }
    if (static_cast<std::uint32_t>(op) <= 1) {  // clone / move
        std::memcpy(out, in, 0x10);
        if (char* c = GB_FIELD(char*, out, 0x8)) WeakAddRef(c);
        if (op == 1) {
            if (char* c = GB_FIELD(char*, in, 0x8)) sub_14008c2e0(c);
        }
        return;
    }
    if (op == 2) {  // destroy
        if (char* c = GB_FIELD(char*, out, 0x8)) WeakRelease(c);
        return;
    }
    if (op == 3) {  // check_functor_type
        bool eq = sub_140a847f0(GB_FIELD(void*, out, 0), ti);
        GB_FIELD(char*, out, 0) = eq ? in : nullptr;
        return;
    }
    GB_FIELD(const void*, out, 0) = ti;
    GB_FIELD(std::uint16_t, out, 8) = 0;
}

// 0x1404cc570: verify one Lua texture pixel against the framebuffer.
void sub_1404cc570(float x, float y, std::int32_t r, std::int32_t g, std::int32_t b) {
    std::uint32_t px = ReadPixelAt(x, y);
    std::uint32_t ar = px & 0xff, ag = (px >> 8) & 0xff, ab = (px >> 16) & 0xff, aa = px >> 24;
    if (AbsDiff(static_cast<std::int32_t>(ar) - r) > 2 || AbsDiff(static_cast<std::int32_t>(ag) - g) > 2 ||
        AbsDiff(static_cast<std::int32_t>(ab) - b) > 2) {
        sub_140305160(GB_GP(const char, 0x140c6a6c0), static_cast<double>(x), static_cast<double>(y), r, g, b,
                      ar, ag, ab, aa);
        ThrowError5c0(GB_GP(const char, 0x140c6a708));
    }
}

// 0x1404cc740: verify one Lua sprite scene pixel (counted check).
void sub_1404cc740(float x, float y, std::int32_t r, std::int32_t g, std::int32_t b) {
    std::uint32_t px = ReadPixelAt(x, y);
    std::uint32_t ar = px & 0xff, ag = (px >> 8) & 0xff, ab = (px >> 16) & 0xff, aa = px >> 24;
    if (AbsDiff(static_cast<std::int32_t>(ar) - r) > 2 || AbsDiff(static_cast<std::int32_t>(ag) - g) > 2 ||
        AbsDiff(static_cast<std::int32_t>(ab) - b) > 2) {
        sub_140305160(GB_GP(const char, 0x140c6a738), static_cast<double>(x), static_cast<double>(y), r, g, b,
                      ar, ag, ab, aa);
        GB_G(std::int32_t, 0x140defd10) += 1;
        ThrowError5c0(GB_GP(const char, 0x140c6a780));
    }
    GB_G(std::int32_t, 0x140defd10) += 1;
}

// 0x1404cc920: as 0x1404cc740 with expected blue 0 (blue byte must be <= 2).
void sub_1404cc920(float x, float y, std::int32_t r, std::int32_t g) {
    std::uint32_t px = ReadPixelAt(x, y);
    std::uint32_t ar = px & 0xff, ag = (px >> 8) & 0xff, ab = (px >> 16) & 0xff, aa = px >> 24;
    if (AbsDiff(static_cast<std::int32_t>(ar) - r) > 2 || AbsDiff(static_cast<std::int32_t>(ag) - g) > 2 ||
        static_cast<std::uint8_t>(ab) > 2) {
        sub_140305160(GB_GP(const char, 0x140c6a738), static_cast<double>(x), static_cast<double>(y), r, g, 0,
                      ar, ag, ab, aa);
        GB_G(std::int32_t, 0x140defd10) += 1;
        ThrowError5c0(GB_GP(const char, 0x140c6a780));
    }
    GB_G(std::int32_t, 0x140defd10) += 1;
}

// 0x1404ccaf0: copy the 56-byte native sprite scene state out (struct return);
// throws std::logic_error while the scene is busy.
void* sub_1404ccaf0(void* result, char* const* scene_ref) {
    char* s = *scene_ref;
    if (GB_FIELD(std::uint8_t, s, 0x91) != 0) ThrowLogicError(GB_GP(const char, 0x140c6a7b0));
    std::memcpy(result, s + 0x58, 0x38);
    return result;
}

// 0x1404ccb80: reset the scene entries and assign the scene text.
void sub_1404ccb80(char* self, const char* text) {
    char* begin = GB_FIELD(char*, self, 0x40);
    char* end = GB_FIELD(char*, self, 0x48);
    GB_FIELD(std::uint8_t, self, 0x90) = 1;
    GB_FIELD(std::uint8_t, self, 0x88) = 0;
    if (begin != end) {
        for (char* e = begin; e != end; e += 0x50) {
            char* p = GB_FIELD(char*, e, 0);
            if (p != e + 0x10) sub_140af1ff0(p, GB_FIELD(std::uint64_t, e, 0x10) + 1);
        }
        GB_FIELD(char*, self, 0x48) = begin;
    }
    std::uint64_t len = gb_strlen(text);
    try {
        sub_140acf670(self + 0x98, 0, GB_FIELD(std::uint64_t, self, 0xa0), text, len);
    } catch (...) {
    }
}

namespace {
inline void SceneInitCommon(char* self, void* owner, std::uint64_t c48, std::uint64_t c58) {
    double one = GB_G(double, 0x140c6bbf0);
    GB_FIELD(double, self, 0xa8) = one;
    GB_FIELD(double, self, 0xb0) = one;
    GB_FIELD(char*, self, 0x18) = self + 0x28;
    std::memcpy(self + 0x48, GB_GP(const char, c48), 0x10);
    GB_FIELD(std::uint8_t, self, 0x28) = 0;
    GB_FIELD(std::uint64_t, self, 0x20) = 0;
    GB_FIELD(std::uint32_t, self, 0x38) = 0;
    GB_FIELD(std::uint64_t, self, 0x78) = 0;
    GB_FIELD(std::int32_t, self, 0x80) = -1;
    GB_FIELD(std::uint16_t, self, 0x84) = 0;
    GB_FIELD(std::uint8_t, self, 0x86) = 1;
    GB_FIELD(std::uint32_t, self, 0x88) = 0;
    GB_FIELD(std::uint8_t, self, 0x90) = 0;
    GB_FIELD(std::uint32_t, self, 0) = 1;
    GB_FIELD(void*, self, 0x8) = owner;
    GB_FIELD(std::uint32_t, self, 0x40) = 1;
    std::memset(self + 0x98, 0, 0x10);
    std::memcpy(self + 0x58, GB_GP(const char, c58), 0x10);
    std::memset(self + 0x68, 0, 0x10);
}
}  // namespace

// 0x1404ccc20: native sprite scene constructor (explicit mode).
void* sub_1404ccc20(char* self, void* owner, std::int32_t mode) {
    SceneInitCommon(self, owner, 0x140c6bc00, 0x140c6bc10);
    GB_FIELD(std::int32_t, self, 0x10) = mode;
    return self;
}

// 0x1404cccd0: native sprite scene constructor (mode 1).
void* sub_1404cccd0(char* self, void* owner) {
    SceneInitCommon(self, owner, 0x140c6bc20, 0x140c6bc30);
    GB_FIELD(std::int32_t, self, 0x10) = 1;
    return self;
}

namespace {
// std::function _M_manager for a heap-stored 16-byte functor holding a std::shared_ptr.
inline bool SharedFunctorManager(char** dest, char* const* src, std::int32_t op, const void* ti) {
    switch (op) {
    case 0:
        GB_FIELD(const void*, dest, 0) = ti;
        break;
    case 1:
        *dest = *src;
        break;
    case 2: {
        char* s = *src;
        char* f = static_cast<char*>(sub_140af2030(0x10));
        std::memcpy(f, s, 0x10);
        if (char* c = GB_FIELD(char*, f, 0x8)) SharedAddRef(c);
        *dest = f;
        break;
    }
    case 3: {
        char* f = *dest;
        if (f != nullptr) {
            if (char* c = GB_FIELD(char*, f, 0x8)) sub_1400057b0(c);
            sub_140af1ff0(f, 0x10);
        }
        break;
    }
    default:
        break;
    }
    return false;
}
}  // namespace

// 0x1404ccd80: manager of lambda(gt::lua::ClientLuaTextureUpload const&)#1.
bool sub_1404ccd80(char** dest, char* const* src, std::int32_t op) {
    return SharedFunctorManager(dest, src, op, GB_GP(const void, 0x140c6bb48));
}

// 0x1404cce50: manager of lambda(unsigned long long, gt::lua::ClientLuaTextureRelease)#1.
bool sub_1404cce50(char** dest, char* const* src, std::int32_t op) {
    return SharedFunctorManager(dest, src, op, GB_GP(const void, 0x140c6bb38));
}

// 0x1404ccf20: copy the std::shared_ptr at src+0x10 into *result.
void* sub_1404ccf20(void* result, const char* src) {
    std::memcpy(result, src + 0x10, 0x10);
    if (char* c = GB_FIELD(char*, result, 0x8)) SharedAddRef(c);
    return result;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1404cbde0, gt::lua_bridge::sub_1404cbde0)
GB_HOOK(0x1404cbe00, gt::lua_bridge::sub_1404cbe00)
GB_HOOK(0x1404cbfb0, gt::lua_bridge::sub_1404cbfb0)
GB_HOOK(0x1404cbfc0, gt::lua_bridge::sub_1404cbfc0)
GB_HOOK(0x1404cbfd0, gt::lua_bridge::sub_1404cbfd0)
GB_HOOK(0x1404cbfe0, gt::lua_bridge::sub_1404cbfe0)
GB_HOOK(0x1404cbff0, gt::lua_bridge::sub_1404cbff0)
GB_HOOK(0x1404cc060, gt::lua_bridge::sub_1404cc060)
GB_HOOK(0x1404cc1a0, gt::lua_bridge::sub_1404cc1a0)
GB_HOOK(0x1404cc310, gt::lua_bridge::sub_1404cc310)
GB_HOOK(0x1404cc490, gt::lua_bridge::sub_1404cc490)
GB_HOOK(0x1404cc570, gt::lua_bridge::sub_1404cc570)
GB_HOOK(0x1404cc740, gt::lua_bridge::sub_1404cc740)
GB_HOOK(0x1404cc920, gt::lua_bridge::sub_1404cc920)
GB_HOOK(0x1404ccaf0, gt::lua_bridge::sub_1404ccaf0)
GB_HOOK(0x1404ccb80, gt::lua_bridge::sub_1404ccb80)
GB_HOOK(0x1404ccc20, gt::lua_bridge::sub_1404ccc20)
GB_HOOK(0x1404cccd0, gt::lua_bridge::sub_1404cccd0)
GB_HOOK(0x1404ccd80, gt::lua_bridge::sub_1404ccd80)
GB_HOOK(0x1404cce50, gt::lua_bridge::sub_1404cce50)
GB_HOOK(0x1404ccf20, gt::lua_bridge::sub_1404ccf20)
