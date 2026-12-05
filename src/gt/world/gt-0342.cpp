// Batch gt-0342 (index 341): 0x140556b00 .. 0x140558638.
//
// Lua-instance / native-world helpers around the global state object reached
// through the reference pointer at 0x140d04ad0 (object at 0x140defF80):
// counters, the key-repeat state (+0x2a4, SDL scancodes 0x4000004f/0x40000050
// = RIGHT/LEFT), the "stage-ready" LUA_INSTANCE_PHASE notification, the
// native world-replacement / native-resize verification lambdas, the
// boost::function managers of the ObserveInstanceNativeClick lambdas and two
// object destructors.
//
// Translated from rebuild-asm/text/chunks/14054c790.asm (lines 8051..9600)
// and out/cache/text.dis, cross-checked with Hex-Rays.  Hex-Rays errors
// corrected from the assembly:
//  * the global object is read through the refptr at 0x140d04ad0;
//  * 0x140556b20 passes the old +0x2a4 value as 2nd argument to sub_14006c750;
//  * 0x140556d00/0x140557990: sub_1405fa930 receives the entity as 2nd
//    argument; the float box is {f(d10), f(d18), f(d20), f(d20)}; the second
//    argument of sub_1407a65a0 is the packed float pair of elem+0x128/+0x130;
//  * 0x140557990: memcmp(local.begin, g+0x2c8, size); sub_140026e50 has one
//    argument; the realloc path is vector<u64>::_M_realloc_append inlined;
//    the "inactive" path returns the old g+9 byte (0);
//  * 0x140557230/0x1405572a0: typeinfo objects at 0x140c80500 / 0x140c804f0;
//  * 0x140557130 tail-calls fflush(__acrt_iob_func(1)).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_341_types.hpp"

using gt::world::b341::FloatBox18;
using gt::world::b341::RawString;
using gt::world::b341::U64Vector;
using gt::world::b341::ViewSnapshot50;

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                 // string::_M_dispose
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* p);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* obj, const char* what);                  // runtime_error(const char*)
void sub_140abd840(void* obj);                                    // ~runtime_error
[[noreturn]] void sub_140b99a30(const char* what);                // __throw_length_error
bool sub_140a847f0(const void* a, const void* b);                 // type_info::operator==
void sub_140075c40(RawString* out, const char* s, void* alloc);   // string(const char*, alloc)
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);
int sub_140305160(const char* fmt, ...);                          // printf

// game code
void sub_14006c750(void* p, std::uint32_t key);
void sub_140072850(void* p, std::uint32_t key);
void sub_140553aa0(RawString* s);
bool sub_140553880(void* p, RawString* s);
void sub_14008c2e0(void* cb);                                     // _Sp_counted_base::_M_weak_release
void sub_140006e40(void* p);
void sub_1403d7cd0(void* p);
void sub_1403d7940(void* p);
std::uint32_t sub_1405f3040(void* ent);
void sub_1405fa930(float* out, void* ent);
void sub_1405c0e40(float* out, const float* in, std::uint32_t v);
void sub_1405faaa0(float* out, void* ent);
bool sub_140579270(void* p, std::uint64_t id, float* x, float* y);
std::uint64_t sub_1407a65a0(FloatBox18* box, std::uint64_t xy);
void sub_1404e9450(U64Vector* v, const std::uint64_t* value);    // vector<u64>::_M_realloc_append
void sub_140026e50(void* world);
void sub_1400014a0(void* cb);                                     // default _M_destroy
}

namespace gt::world {

namespace {

inline char* G() { return GB_G(char*, 0x140d04ad0); }

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}

inline void InlineDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Disposes a std::string on scope exit while armed (landing-pad cleanup).
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Frees a local vector<u64> on scope exit (landing-pad cleanup).
struct VecGuard {
    U64Vector* v;
    bool armed;
    ~VecGuard() {
        if (armed && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                              reinterpret_cast<char*>(v->begin)));
    }
};

// Frees an allocated exception while the constructor runs.
struct ExcGuard {
    void* p;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* ex = sub_140af2120(0x10);
    {
        ExcGuard g{ex, true};
        sub_140abd5c0(ex, what);
        g.armed = false;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

inline std::uint64_t PackF2(double a, double b) {
    float f[2] = {static_cast<float>(a), static_cast<float>(b)};
    std::uint64_t r;
    std::memcpy(&r, f, 8);
    return r;
}

inline float LoF(std::uint64_t v) {
    std::uint32_t u = static_cast<std::uint32_t>(v);
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

inline float HiF(std::uint64_t v) {
    std::uint32_t u = static_cast<std::uint32_t>(v >> 32);
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

inline float AbsF(float x) {
    std::uint32_t u;
    std::memcpy(&u, &x, 4);
    u &= 0x7fffffffu;
    std::memcpy(&x, &u, 4);
    return x;
}

// Shared body of the native-world alignment check (closure c: [0] bool*,
// [1] object with element list at +0xb28/+0xb30, [2] ***entity, [3] world).
// Returns 0 on failure, otherwise the snapshot "active" byte.
std::uint32_t CheckViewAlignment(char** c) {
    std::uint32_t r = *reinterpret_cast<std::uint8_t*>(c[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    char* obj = c[1];
    if (F<char*>(obj, 0xb30) == F<char*>(obj, 0xb28)) return 0;
    char* src = **reinterpret_cast<char***>(c[2]);
    ViewSnapshot50 snap;
    std::memcpy(&snap, src + 0x198, sizeof snap);
    r = snap.active;
    if (snap.active == 0) return 0;
    char* world = c[3];
    if (snap.view_id != static_cast<std::uint64_t>(F<std::uint32_t>(world, 0x10e30))) return 0;
    char* ent = F<char*>(world, 0xc890);
    FloatBox18 box;
    box.zero_10 = 0;
    double scale = snap.d20;
    box.f[0] = static_cast<float>(snap.d10);
    box.f[1] = static_cast<float>(snap.d18);
    box.f[2] = static_cast<float>(snap.d20);
    box.f[3] = static_cast<float>(snap.d20);
    float sx = 0.0f;
    float sy = 0.0f;
    float a[2];
    float b[2];
    while (ent != nullptr) {
        std::uint32_t k = sub_1405f3040(ent);
        sub_1405fa930(a, ent);
        float base[2];
        sub_1405c0e40(base, a, k);
        sub_1405faaa0(b, ent);
        ent = F<char*>(ent, 0xd0);
        sx = (b[0] - base[0]) + sx;
        sy = (b[1] - base[1]) + sy;
    }
    obj = c[1];
    char* e = F<char*>(obj, 0xb30);
    for (char* it = F<char*>(obj, 0xb28); it != e; it += 0x198) {
        a[0] = 0.0f;
        b[0] = 0.0f;
        if (!sub_140579270(F<void*>(c[3], 0x112f8), F<std::uint64_t>(it, 0), &a[0], &b[0])) return 0;
        if (F<std::uint8_t>(it, 0x15f) == 0) continue;
        std::uint64_t p = sub_1407a65a0(&box, PackF2(F<double>(it, 0x128), F<double>(it, 0x130)));
        float tx = static_cast<float>(F<double>(it, 0x138) * scale * 0.5);
        tx = tx + LoF(p);
        tx = tx + sx;
        if (AbsF(a[0] - tx) > GB_G(const float, 0x140c80590)) return 0;
        float ty = static_cast<float>(0.5 * (scale * F<double>(it, 0x140)));
        ty = ty + HiF(p);
        ty = ty + sy;
        if (AbsF(b[0] - ty) > GB_G(const float, 0x140c80590)) return 0;
    }
    return r;
}

// _Sp_counted_base::_M_weak_release with the devirtualised default _M_destroy.
inline void WeakReleaseDevirt(void* cb) {
    if (cb == nullptr) return;
    if (__atomic_sub_fetch(&F<std::int32_t>(cb, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    void** vt = *reinterpret_cast<void***>(cb);
    auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (destroy == &sub_1400014a0)
        reinterpret_cast<void (*)(void*)>(vt[1])(cb);
    else
        destroy(cb);
}

// boost::function manager of a locally stored functor holding a weak_ptr
// (ops: 0 clone, 1 move, 2 destroy, 3 check type, 4 get type).
template <std::uint64_t TypeinfoVa>
inline void WeakFunctorManager(void** in, void** out, std::uint32_t op) {
    if (op == 4) {
        out[0] = GB_GP(char, TypeinfoVa);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1) {
        void* cb = in[1];
        out[0] = in[0];
        out[1] = cb;
        if (cb != nullptr && __atomic_add_fetch(&F<std::int32_t>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            __builtin_trap();
        if (op == 1) {
            void* scb = in[1];
            if (scb != nullptr) sub_14008c2e0(scb);
        }
        return;
    }
    if (op == 2) {
        void* cb = out[1];
        if (cb != nullptr && __atomic_sub_fetch(&F<std::int32_t>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            GB_VCALL(void(void*), cb, 0x18)(cb);
        return;
    }
    if (op != 3) {
        out[0] = GB_GP(char, TypeinfoVa);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    bool eq = sub_140a847f0(out[0], GB_GP(char, TypeinfoVa));
    out[0] = eq ? static_cast<void*>(in) : nullptr;
}

// boost::function manager of an empty locally stored functor.
template <std::uint64_t TypeinfoVa>
inline void EmptyFunctorManager(void** in, void** out, std::uint32_t op) {
    if (op == 4) {
        out[0] = GB_GP(char, TypeinfoVa);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1 || op == 2) return;
    if (op != 3) {
        out[0] = GB_GP(char, TypeinfoVa);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    bool eq = sub_140a847f0(out[0], GB_GP(char, TypeinfoVa));
    out[0] = eq ? static_cast<void*>(in) : nullptr;
}

}  // namespace

// Counter lambdas: ++g[+0x240] / ++g[+0x248].
void* sub_140556b00() {
    char* g = G();
    F<std::uint64_t>(g, 0x240) += 1;
    return g;
}

void* sub_140556b10() {
    char* g = G();
    F<std::uint64_t>(g, 0x248) += 1;
    return g;
}

// Releases the held key and records the current view/scope identity.
void sub_140556b20(void*** c) {
    char* g = G();
    std::uint32_t key = F<std::uint32_t>(g, 0x2a4);
    if (key != 0) {
        sub_14006c750(*c[0], key);
        F<std::uint32_t>(g, 0x2a4) = 0;
    }
    F<std::uint64_t>(g, 0x1b0) = F<std::uint32_t>(c[1], 0x10e30);
    F<std::uint64_t>(g, 0x1b8) = F<std::uint64_t>(c[2], 0xb70);
    F<std::uint64_t>(g, 0x230) = F<std::uint64_t>(g, 0x228);
}

// Holds RIGHT/LEFT (0x4000004f / 0x40000050) while the leftmost element is
// more than 10 units away from the target, otherwise releases the key.
void sub_140556b90(char* obj, char** c, void** a3) {
    char* b = F<char*>(obj, 0xb40);
    char* e = F<char*>(obj, 0xb48);
    std::uint32_t held = F<std::uint32_t>(G(), 0x2a4);
    void** r8 = a3;
    if (e != b) {
        double m = F<double>(b, 0x128);
        for (char* it = b + 0x198; it != e; it += 0x198) {
            double v = F<double>(it, 0x128);
            m = v < m ? v : m;  // minsd v, m
        }
        r8 = reinterpret_cast<void**>(c[2]);
        if (*reinterpret_cast<std::uint8_t*>(c[0]) != 0 && *reinterpret_cast<std::uint8_t*>(c[1]) != 0) {
            float d = static_cast<float>(m);
            d = d - GB_G(const float, 0x140c80560);
            d = d - F<float>(*reinterpret_cast<char**>(c[3]), 0x50);
            std::uint32_t want;
            if (d > GB_G(const float, 0x140c80564)) {
                if (held == 0x4000004f) return;
                want = 0x4000004f;
            } else if (GB_G(const float, 0x140c80568) > d) {
                if (held == 0x40000050) return;
                want = 0x40000050;
            } else {
                goto release;
            }
            if (held != 0) sub_14006c750(*r8, held);
            void* p = *r8;
            F<std::uint32_t>(G(), 0x2a4) = want;
            sub_140072850(p, want);
            return;
        }
    }
release:
    if (held == 0) return;
    sub_14006c750(*r8, held);
    F<std::uint32_t>(G(), 0x2a4) = 0;
}

// Native world replacement verification.
std::uint32_t sub_140556d00(char** a1) {
    std::uint32_t r = *reinterpret_cast<std::uint8_t*>(a1[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = CheckViewAlignment(reinterpret_cast<char**>(a1[1]));
    if (r == 0) return 0;
    char* obj = a1[2];
    char* e = F<char*>(obj, 0xb30);
    char* b = F<char*>(obj, 0xb28);
    if (e - b != 0xb28) return 0;
    char* g = G();
    if (F<std::uint64_t>(g, 0x1b0) == static_cast<std::uint64_t>(F<std::uint32_t>(a1[3], 0x10e30)) ||
        F<std::uint64_t>(obj, 0xb70) == F<std::uint64_t>(g, 0x1b8))
        ThrowRuntimeError(GB_GP(const char, 0x140c7ed60));
    if (e == b) return r;
    std::uint64_t h = F<std::uint64_t>(g, 0x230);
    for (char* it = b; it != e; it += 0x198) {
        if (h < F<std::uint64_t>(it, 0)) continue;
        ThrowRuntimeError(GB_GP(const char, 0x140c7eda0));
    }
    return r;
}

// Deleting destructors of 0x128-byte trivially destructible objects.
void sub_140557110(void* p) { sub_140af1ff0(p, 0x128); }
void sub_140557120(void* p) { sub_140af1ff0(p, 0x128); }

// "stage-ready" LUA_INSTANCE_PHASE notification.
int sub_140557130(void*** c) {
    char* g = G();
    F<std::uint32_t>(g, 0x2b0) = *reinterpret_cast<std::uint32_t*>(c[0]);
    char* o = reinterpret_cast<char*>(c[1]);
    RawString s;
    s.p = s.buf;
    std::uint64_t v28c = F<std::uint64_t>(o, 0xb88);
    std::uint32_t v294 = F<std::uint32_t>(o, 0xb90);
    s.buf[11] = 0;
    s.n = 11;
    F<std::uint32_t>(g, 0x294) = v294;
    std::memcpy(s.buf, "stage-ready", 11);
    std::memcpy(g + 0x28c, &v28c, 8);
    {
        StrGuard guard{&s, true};
        sub_140553aa0(&s);
        guard.armed = false;
    }
    InlineDispose(&s);
    void** p = reinterpret_cast<void**>(c[2]);
    const char* role = F<const char*>(g, 0x10);
    const char* stage = F<const char*>(g, 0x50);
    F<std::uint32_t>(g, 0x260) = 0x5a;
    F<std::uint64_t>(g, 0x1a0) = 0;
    F<void*>(g, 0x178) = *reinterpret_cast<void**>(*p);
    sub_140305160(GB_GP(const char, 0x140c7edd8), role, stage, 0x5a);
    return fflush(__acrt_iob_func(1));
}

void sub_140557230(void** in, void** out, std::uint32_t op) { EmptyFunctorManager<0x140c80500>(in, out, op); }
void sub_1405572a0(void** in, void** out, std::uint32_t op) { EmptyFunctorManager<0x140c804f0>(in, out, op); }

// ObserveInstanceNativeClick(...)::{lambda(VariantList*)#1..#5} managers.
void sub_140557310(void** in, void** out, std::uint32_t op) { WeakFunctorManager<0x140c80550>(in, out, op); }
void sub_1405573f0(void** in, void** out, std::uint32_t op) { WeakFunctorManager<0x140c80540>(in, out, op); }
void sub_1405574d0(void** in, void** out, std::uint32_t op) { WeakFunctorManager<0x140c80530>(in, out, op); }
void sub_1405575b0(void** in, void** out, std::uint32_t op) { WeakFunctorManager<0x140c80520>(in, out, op); }
void sub_140557690(void** in, void** out, std::uint32_t op) { WeakFunctorManager<0x140c80510>(in, out, op); }

// Destructor: five {connection-like, weak_ptr} pairs, one weak_ptr, four strings.
void sub_140557770(char* o) {
    static constexpr std::uint64_t kPairs[5] = {0x118, 0x108, 0xf8, 0xe8, 0xd8};
    for (std::uint64_t off : kPairs) {
        sub_140006e40(o + off);
        WeakReleaseDevirt(F<void*>(o, off + 8));
    }
    void* cb = F<void*>(o, 0xd0);
    if (cb != nullptr && __atomic_sub_fetch(&F<std::int32_t>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(void*), cb, 0x18)(cb);
    InlineDispose(reinterpret_cast<RawString*>(o + 0x70));
    InlineDispose(reinterpret_cast<RawString*>(o + 0x50));
    InlineDispose(reinterpret_cast<RawString*>(o + 0x30));
    InlineDispose(reinterpret_cast<RawString*>(o + 0x10));
}

// Native resize verification of the "active" campaign view.
std::uint32_t sub_140557990(char** a1, const char* name) {
    std::uint32_t r = *reinterpret_cast<std::uint8_t*>(a1[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    char* obj = a1[1];
    if (F<std::uint64_t>(obj, 0xb78) != F<std::uint64_t>(G(), 0x238)) return 0;
    if (F<std::uint64_t>(obj, 0xba8) != 6) return 0;
    const char* tag = F<const char*>(obj, 0xba0);
    if (*reinterpret_cast<const std::uint32_t*>(tag) != 0x69746361u) return 0;
    if (*reinterpret_cast<const std::uint16_t*>(tag + 4) != 0x6576) return 0;
    if (F<char*>(obj, 0xb48) - F<char*>(obj, 0xb40) != 0x4c8) return 0;
    r = F<std::uint8_t>(obj, 0x7bd);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = CheckViewAlignment(reinterpret_cast<char**>(a1[2]));
    if (r == 0) return 0;

    char* g = G();
    std::uint32_t was = F<std::uint8_t>(g, 9);
    obj = a1[1];
    char* e = F<char*>(obj, 0xb30);
    char* b = F<char*>(obj, 0xb28);
    if (static_cast<std::uint8_t>(was) != 0) {
        U64Vector v{nullptr, nullptr, nullptr};
        VecGuard vg{&v, true};
        if (e == b) {
            if (F<std::uint8_t>(g, 8) == 0 || F<std::uint64_t*>(g, 0x2c8) != F<std::uint64_t*>(g, 0x2d0))
                ThrowRuntimeError(GB_GP(const char, 0x140c7ee28));
        } else {
            for (char* it = b; it != e; it += 0x198) {
                if (v.end == v.cap) {
                    sub_1404e9450(&v, reinterpret_cast<const std::uint64_t*>(it));
                } else {
                    *v.end = F<std::uint64_t>(it, 0);
                    v.end = v.end + 1;
                }
            }
            g = G();
            if (F<std::uint8_t>(g, 8) == 0) ThrowRuntimeError(GB_GP(const char, 0x140c7ee28));
            std::uint64_t* gb = F<std::uint64_t*>(g, 0x2c8);
            std::uint64_t* ge = F<std::uint64_t*>(g, 0x2d0);
            std::int64_t n = reinterpret_cast<char*>(v.end) - reinterpret_cast<char*>(v.begin);
            if (n != reinterpret_cast<char*>(ge) - reinterpret_cast<char*>(gb))
                ThrowRuntimeError(GB_GP(const char, 0x140c7ee28));
            if (n != 0 && sub_1409e1468(v.begin, gb, static_cast<std::uint64_t>(n)) != 0)
                ThrowRuntimeError(GB_GP(const char, 0x140c7ee28));
        }
        char alloc_dummy[8];
        RawString s;
        sub_140075c40(&s, name, alloc_dummy);
        {
            StrGuard sg{&s, true};
            sub_140553aa0(&s);
            sg.armed = false;
        }
        sub_140acf650(&s);
        sub_140075c40(&s, name, alloc_dummy);
        bool ok;
        {
            StrGuard sg{&s, true};
            ok = sub_140553880(G() + 0x30, &s);
            sg.armed = false;
        }
        sub_140acf650(&s);
        return static_cast<std::uint8_t>(ok);
    }

    F<double>(g, 0x2c0) = F<double>(obj, 0xb98);
    std::uint32_t v284 = F<std::uint32_t>(g, 0x284);
    F<std::uint8_t>(g, 9) = 1;
    std::uint64_t* end = F<std::uint64_t*>(g, 0x2c8);
    F<std::uint32_t>(g, 0x288) = v284;
    if (end != F<std::uint64_t*>(g, 0x2d0)) F<std::uint64_t*>(g, 0x2d0) = end;
    if (e != b) {
        std::uint64_t* cap = F<std::uint64_t*>(G(), 0x2d8);
        for (char* it = b; it != e; it += 0x198) {
            if (end != cap) {
                *end = F<std::uint64_t>(it, 0);
                end = end + 1;
                F<std::uint64_t*>(G(), 0x2d0) = end;
                continue;
            }
            std::uint64_t* old = F<std::uint64_t*>(G(), 0x2c8);
            std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(old);
            std::uint64_t cnt = static_cast<std::uint64_t>(bytes >> 3);
            if (cnt == 0x0fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c7ee0c));
            std::uint64_t grow = cnt != 0 ? cnt : 1;
            std::uint64_t ncap = cnt + grow;
            if (ncap > 0x0fffffffffffffffull) ncap = 0x0fffffffffffffffull;
            auto* nb = static_cast<std::uint64_t*>(sub_140af2030(ncap * 8));
            *reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(nb) + bytes) = F<std::uint64_t>(it, 0);
            if (bytes != 0) sub_1409e1470(nb, old, static_cast<std::uint64_t>(bytes));
            end = reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(nb) + bytes + 8);
            if (old != nullptr)
                sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                             reinterpret_cast<char*>(old)));
            char* gg = G();
            F<std::uint64_t*>(gg, 0x2c8) = nb;
            F<std::uint64_t*>(gg, 0x2d0) = end;
            cap = nb + ncap;
            F<std::uint64_t*>(G(), 0x2d8) = cap;
        }
    }
    sub_140026e50(a1[3]);
    F<std::uint8_t>(G(), 8) = 1;
    return was;
}

void sub_140558200() {}

// Destructor of a large object (strings, a vector of 0x108-byte records,
// sub-objects destroyed by sub_1403d7cd0 / sub_1403d7940).
void sub_140558210(char* o) {
    InlineDispose(reinterpret_cast<RawString*>(o + 0xdf0));
    InlineDispose(reinterpret_cast<RawString*>(o + 0xdd0));
    InlineDispose(reinterpret_cast<RawString*>(o + 0xdb0));
    char* e = F<char*>(o, 0xd68);
    char* b = F<char*>(o, 0xd60);
    if (e != b) {
        for (char* it = b; it != e; it += 0x108) {
            InlineDispose(reinterpret_cast<RawString*>(it + 0xc8));
            InlineDispose(reinterpret_cast<RawString*>(it + 0xa8));
            InlineDispose(reinterpret_cast<RawString*>(it + 0x88));
            InlineDispose(reinterpret_cast<RawString*>(it + 0x60));
            InlineDispose(reinterpret_cast<RawString*>(it + 0x28));
        }
        b = F<char*>(o, 0xd60);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(o, 0xd70) - b));
    sub_1403d7cd0(o + 0xd48);
    static constexpr std::uint64_t kStr1[] = {0xc00, 0xbc8, 0xb60, 0xb40, 0xb20, 0xaf8,
                                              0xac0, 0xa58, 0xa38, 0xa18, 0x9f0, 0x9b8};
    for (std::uint64_t off : kStr1) InlineDispose(reinterpret_cast<RawString*>(o + off));
    static constexpr std::uint64_t kSub[5][2] = {
        {0x830, 0x810}, {0x698, 0x678}, {0x500, 0x4e0}, {0x368, 0x348}, {0x1d0, 0x1b0}};
    for (const auto& p : kSub) {
        sub_1403d7940(o + p[0]);
        InlineDispose(reinterpret_cast<RawString*>(o + p[1]));
    }
    sub_1403d7940(o + 0x38);
    InlineDispose(reinterpret_cast<RawString*>(o + 0x18));
}

}  // namespace gt::world

GB_HOOK(0x140556b00, gt::world::sub_140556b00)
GB_HOOK(0x140556b10, gt::world::sub_140556b10)
GB_HOOK(0x140556b20, gt::world::sub_140556b20)
GB_HOOK(0x140556b90, gt::world::sub_140556b90)
GB_HOOK(0x140556d00, gt::world::sub_140556d00)
GB_HOOK(0x140557110, gt::world::sub_140557110)
GB_HOOK(0x140557120, gt::world::sub_140557120)
GB_HOOK(0x140557130, gt::world::sub_140557130)
GB_HOOK(0x140557230, gt::world::sub_140557230)
GB_HOOK(0x1405572a0, gt::world::sub_1405572a0)
GB_HOOK(0x140557310, gt::world::sub_140557310)
GB_HOOK(0x1405573f0, gt::world::sub_1405573f0)
GB_HOOK(0x1405574d0, gt::world::sub_1405574d0)
GB_HOOK(0x1405575b0, gt::world::sub_1405575b0)
GB_HOOK(0x140557690, gt::world::sub_140557690)
GB_HOOK(0x140557770, gt::world::sub_140557770)
GB_HOOK(0x140557990, gt::world::sub_140557990)
// 0x140558200 not hooked: 1-byte ret with only 2 bytes before the next function (cannot patch).
GB_HOOK(0x140558210, gt::world::sub_140558210)
