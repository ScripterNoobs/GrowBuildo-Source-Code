// Batch gt-0236 (index 235): gt-app functions at 0x14033b3f0..0x14033eada
// ("world / tiles / rendering").  Most of them are std::function invokers of
// NativeWorldView lambdas (the first argument is the functor storage whose
// first qword points at the capture block), plus a few helpers: a world
// object map[7] assignment, the native world camera self-test checks
// ("Native world camera: FAIL %s"), a dotted-path splitter and a teardown
// of a heap-owned renderer block.
//
// Translated from out/cache/text.dis, text/chunks/1403344c0.asm and the
// ida-full Hex-Rays output (Hex-Rays dropped several stack/register
// arguments here; the assembly was followed).  Layouts are not owned by a
// header yet: fields are reached with GB_FIELD at the observed offsets.
// Landing pads (std::string _M_dispose, std::function manager(op 3),
// operator delete, __cxa_free_exception) are reproduced with RAII guards.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void sub_140ad2260(void* str, std::uint64_t n);                   // string::reserve
void sub_140ad2390(void* str, const char* s, std::uint64_t n);    // string::_M_append
void* sub_140ad0ee0(void* str, const char* s);                    // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                         // string(string&&)
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                           // string::_M_mutate
void sub_1400883a0(void* str, const char* s, std::uint64_t n);    // string::_M_construct<true>

// original code
std::uint64_t sub_140193e00(void* a, void* str, std::int32_t b, std::int32_t c);
void* sub_1403332f0(void* a);
std::uint64_t sub_14085bd50(void* a, std::uint64_t b, std::uint64_t c);
void sub_14035d930(void* out_pair, void* a, void* fn);
bool sub_14032cf70(void* dst, const void* src, int op);
void sub_14032cef0();
bool sub_140855fa0(void* dst, const void* src, int op);
void sub_14085b200();
void sub_14085cf00(void* a, std::uint64_t b, std::uint64_t c, void* d, void* e);
void sub_14085c790(void* a, std::uint64_t b, std::uint64_t c, void* d, void* e);
void sub_14002e760(void* pair);
std::uint64_t sub_1405d4b90(void* a, std::uint32_t b);
std::uint64_t sub_1405e01a0(void* obj, float a, float b, std::uint32_t c, std::uint32_t d,
                            std::uint64_t* e, std::uint32_t f, std::uint32_t g, float h,
                            std::uint64_t* i, std::uint32_t j, std::uint32_t k,
                            std::uint64_t l, void* m);
std::uint64_t sub_140330ef0(void* a, std::uint32_t b, float c, std::uint64_t d,
                            std::uint32_t e);
std::uint64_t sub_140333c00(void* a, std::uint32_t b, std::uint32_t c, float d, float e,
                            std::uint32_t f, std::uint64_t g, std::uint32_t h,
                            std::uint32_t i);
std::uint32_t sub_14073eba0(void* a, std::uint64_t b);
std::uint8_t sub_14073eb40(void* a, std::uint64_t b);
void sub_140331ea0(void* a, const char** b);
std::uint64_t sub_140331260(void* a, std::uint32_t b, std::uint32_t c, float d, float e,
                            std::uint32_t f, std::uint64_t g, std::uint32_t h,
                            std::uint32_t i, std::uint32_t j, std::uint32_t k);
void sub_140001520(void* out, std::uint32_t v);
void sub_140075c40(void* out, const char* s, void* alloc);
void sub_140077ea0(void* out, void* a, void* b);
void sub_14015d8b0(void* a, void* str);
void sub_14082b240(void* a, void* b, void* c);
std::uint64_t sub_1405cfad0(void* a, void* str);
std::uint64_t sub_14034a3e0(void* a);
void sub_14008a470(void* vec, void* str);
void sub_1400776c0(void* vec);
void* sub_140241b60(void* map, void* hint, void* key_tuple);
void sub_140087ce0(void* dst_vec, void* src_vec);
void sub_1400370c0(void* obj);
std::uint64_t sub_1401d9720(void* a, void* b);
void sub_140087fa0(void* out, const char* s, std::uint64_t n, const char* tail);
void sub_1402e47e0(void* out, void* fn, std::uint64_t n, const char* fmt, ...);
void sub_1402d8f40();
void sub_140305160(const char* fmt, ...);
void sub_140284ee0(void* a);
void sub_1400057b0(void* a);
void sub_1407c73b0(void* a);
void sub_1407c7e80(void* a, std::uint64_t b, std::uint32_t c);
void sub_1400111d0(void* a);
std::uint64_t sub_1405d58c0(void* a, void* b, std::uint32_t c);
void* sub_140008d50();
void* sub_14030d300();
}

namespace gt::world {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct Fn {
    void* stor[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

// Landing-pad guard: destroys the functor if it still owns one.
struct FnGuard {
    Fn* f;
    ~FnGuard() {
        if (f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

// Explicit destruction (normal path), then disarm the guard.
inline void FnDestroy(Fn* f) {
    if (f->mgr != nullptr) {
        f->mgr(f, f, 3);
        f->mgr = nullptr;
    }
}

// std::function copy constructor as inlined by the original.
inline void FnCopy(Fn* dst, Fn* src) {
    dst->stor[0] = nullptr;
    dst->stor[1] = nullptr;
    dst->mgr = nullptr;
    dst->inv = nullptr;
    if (src->mgr != nullptr) {
        src->mgr(dst, src, 2);
        dst->mgr = src->mgr;
        dst->inv = src->inv;
    }
}

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void StrInit(Str* s) {
    s->p = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Pad guard calling the out-of-line _M_dispose; disarmed on the normal path.
struct StrGuard {
    Str* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inlined basic_string copy construction from (src, len) as emitted by the
// original: copies len+1 bytes (terminator included) with memcpy.
inline void StrConstructCopy(Str* dst, const char* src, std::uint64_t len) {
    std::uint64_t n = len;
    char* d = dst->buf;
    dst->p = d;
    if (n > 0xf) {
        d = sub_140ad2550(dst, &n, 0);
        dst->p = d;
        dst->cap = n;
        if (n == 0) {
            *d = *src;
            dst->len = n;
            return;
        }
        if (n + 1 == 0) {
            dst->len = ~0ull;
            return;
        }
        std::memcpy(d, src, n + 1);
        dst->len = n;
        return;
    }
    if (n == 0) {
        *d = *src;
        dst->len = n;
        return;
    }
    std::memcpy(d, src, n + 1);
    dst->len = n;
}

// Tile index -> (quotient, remainder) by world width: the 0x108-byte tile
// stride is folded into the 0xef7bdef7bdef7bdf multiplicative inverse.
inline std::uint64_t TileIndex(std::uint64_t tile, const void* world) {
    std::int64_t d = static_cast<std::int64_t>(tile - GB_FIELD(std::uint64_t, world, 0x68));
    return static_cast<std::uint64_t>(d >> 3) * 0xef7bdef7bdef7bdfull;
}

// comiss-style predicates (CF set for "below" and for unordered).
inline bool Below(float a, float b) { return !(a >= b); }

}  // namespace

// 0x14033b3f0: build "game/pickup_box.rttex" and pass it with (20, 20).
std::uint64_t LoadPickupBoxTexture(void** functor) {
    void* obj = functor[0];
    Str s;
    std::uint64_t n = 0x15;
    s.p = s.buf;
    s.p = sub_140ad2550(&s, &n, 0);
    s.cap = n;
    std::memcpy(s.p, "game/pickup_box.rttex", 21);
    s.p[n] = 0;
    s.len = n;
    StrGuard g{&s, true};
    std::uint64_t r = sub_140193e00(obj, &s, 20, 20);
    g.armed = false;
    StrDestroyInline(&s);
    return r;
}

// 0x14033b4b0: std::string copy construction into *dst from *src.
Str* StringCopyConstruct(Str* dst, std::uint64_t /*unused*/, const Str* src) {
    StrConstructCopy(dst, src->p, src->len);
    return dst;
}

// 0x14033b560: forwards (a2, a3) to sub_14085bd50 on sub_1403332f0(self).
std::uint64_t Forward_14033b560(void* self, std::uint64_t a2, std::uint64_t a3) {
    void* o = sub_1403332f0(self);
    return sub_14085bd50(o, a2, a3);
}

// 0x14033b590: wraps the second std::function of a callback pair produced
// by sub_14035d930 in a heap-stored lambda (manager sub_140855fa0, invoker
// sub_14085b200) and hands the pair to sub_14085cf00 / sub_14085c790.
void WrapCallbackPair(void** functor, std::uint64_t a2, const std::uint8_t* flag_p) {
    void** cap = static_cast<void**>(functor[0]);
    std::uint8_t flag = *flag_p;
    void* world = cap[0];

    struct Pair {
        Fn f1;
        Fn f2;
    };
    struct PairGuard {
        Pair* p;
        bool armed;
        ~PairGuard() {
            if (armed) sub_14002e760(p);
        }
    };

    Pair F;
    {
        Fn arg;
        arg.stor[0] = world;
        arg.stor[1] = nullptr;
        arg.mgr = &sub_14032cf70;
        arg.inv = reinterpret_cast<void*>(&sub_14032cef0);
        FnGuard ga{&arg};
        sub_14035d930(&F, GB_FIELD(void*, world, 0x1900), &arg);
        FnDestroy(&arg);
    }
    PairGuard gF{&F, true};

    void* v8 = sub_1403332f0(cap + 1);

    Fn G1;
    G1.stor[0] = G1.stor[1] = nullptr;
    G1.mgr = nullptr;
    G1.inv = nullptr;
    FnGuard gG1{&G1};
    FnCopy(&G1, &F.f1);

    Fn G2;
    G2.stor[0] = G2.stor[1] = nullptr;
    G2.mgr = nullptr;
    G2.inv = nullptr;
    FnGuard gG2{&G2};
    FnCopy(&G2, &F.f2);

    Fn H;
    H.stor[0] = H.stor[1] = nullptr;
    H.mgr = nullptr;
    H.inv = nullptr;
    FnGuard gH{&H};
    FnCopy(&H, &G2);

    struct Closure {
        void* v8;
        Fn fn;
        std::uint8_t flag;
        std::uint8_t pad[7];
    };
    static_assert(sizeof(Closure) == 0x30);

    Closure C;
    C.v8 = v8;
    C.fn.stor[0] = C.fn.stor[1] = nullptr;
    C.fn.mgr = nullptr;
    C.fn.inv = nullptr;
    FnGuard gC{&C.fn};
    FnCopy(&C.fn, &H);
    C.flag = flag;

    auto* heap = static_cast<Closure*>(sub_140af2030(0x30));
    heap->fn.mgr = nullptr;
    heap->fn.inv = C.fn.inv;
    heap->v8 = C.v8;
    heap->fn.stor[0] = nullptr;
    heap->fn.stor[1] = nullptr;
    if (C.fn.mgr != nullptr) {
        heap->fn.mgr = C.fn.mgr;
        C.fn.mgr = nullptr;
        C.fn.inv = nullptr;
        heap->fn.stor[0] = C.fn.stor[0];
        heap->fn.stor[1] = C.fn.stor[1];
    }
    heap->flag = flag;

    // G2 = std::function(closure): swap in, destroy the old target.
    {
        Fn T;
        T.stor[0] = G2.stor[0];
        T.stor[1] = G2.stor[1];
        T.mgr = G2.mgr;
        T.inv = G2.inv;
        G2.stor[0] = heap;
        G2.stor[1] = nullptr;
        G2.mgr = &sub_140855fa0;
        G2.inv = reinterpret_cast<void*>(&sub_14085b200);
        FnGuard gT{&T};
        if (T.mgr != nullptr) {
            FnDestroy(&T);
            FnDestroy(&C.fn);
        }
    }

    // Temporary pair P = { std::move(G1), std::move(G2) }.
    Pair P;
    P.f1.stor[0] = P.f1.stor[1] = nullptr;
    P.f1.mgr = nullptr;
    P.f1.inv = G1.inv;
    if (G1.mgr != nullptr) {
        P.f1.mgr = G1.mgr;
        G1.mgr = nullptr;
        G1.inv = nullptr;
        P.f1.stor[0] = G1.stor[0];
        P.f1.stor[1] = G1.stor[1];
    }
    FnGuard gP1{&P.f1};
    P.f2.stor[0] = P.f2.stor[1] = nullptr;
    P.f2.mgr = nullptr;
    P.f2.inv = G2.inv;
    if (G2.mgr != nullptr) {
        P.f2.mgr = G2.mgr;
        G2.mgr = nullptr;
        G2.inv = nullptr;
        P.f2.stor[0] = G2.stor[0];
        P.f2.stor[1] = G2.stor[1];
    }
    FnGuard gP2{&P.f2};

    FnDestroy(&H);

    // F = std::move(P)
    {
        Manager m = P.f1.mgr;
        void* inv = P.f1.inv;
        Fn T;
        T.stor[0] = T.stor[1] = nullptr;
        if (m != nullptr) {
            T.stor[0] = P.f1.stor[0];
            T.stor[1] = P.f1.stor[1];
            P.f1.mgr = nullptr;
            P.f1.inv = nullptr;
        }
        void* o0 = F.f1.stor[0];
        void* o1 = F.f1.stor[1];
        F.f1.stor[0] = T.stor[0];
        F.f1.stor[1] = T.stor[1];
        T.stor[0] = o0;
        T.stor[1] = o1;
        T.mgr = F.f1.mgr;
        T.inv = F.f1.inv;
        F.f1.mgr = m;
        F.f1.inv = inv;
        FnGuard gT{&T};
        FnDestroy(&T);
    }
    {
        Manager m = P.f2.mgr;
        void* inv = P.f2.inv;
        Fn T;
        T.stor[0] = T.stor[1] = nullptr;
        if (m != nullptr) {
            T.stor[0] = P.f2.stor[0];
            T.stor[1] = P.f2.stor[1];
            P.f2.mgr = nullptr;
            P.f2.inv = nullptr;
        }
        void* o0 = F.f2.stor[0];
        void* o1 = F.f2.stor[1];
        F.f2.stor[0] = T.stor[0];
        F.f2.stor[1] = T.stor[1];
        T.stor[0] = o0;
        T.stor[1] = o1;
        T.mgr = F.f2.mgr;
        T.inv = F.f2.inv;
        F.f2.mgr = m;
        F.f2.inv = inv;
        FnGuard gT{&T};
        if (T.mgr != nullptr) {
            FnDestroy(&T);
            FnDestroy(&P.f2);
        }
    }
    FnDestroy(&P.f1);
    FnDestroy(&G2);
    FnDestroy(&G1);

    void* w = cap[0];
    std::uint64_t c3 = reinterpret_cast<std::uint64_t>(cap[3]);
    if (flag != 0) {
        sub_14085cf00(v8, a2, c3, static_cast<char*>(w) + 0x1e38, &F);
    } else {
        sub_14085c790(v8, a2, c3, static_cast<char*>(w) + 0x1e38, &F);
    }
    gF.armed = false;
    FnDestroy(&F.f2);
    FnDestroy(&F.f1);
}

// 0x14033bd00: map<uint32, T*> lookup (world+0x1900, map at +0x380) and
// sub_1405d4b90(found ? value : nullptr, flag).
std::uint64_t LookupAndApply_14033bd00(void** functor, const std::uint32_t* key_p,
                                       const std::uint8_t* flag_p) {
    char* m = GB_FIELD(char*, functor[0], 0x1900);
    char* node = GB_FIELD(char*, m, 0x390);
    std::uint32_t flag = *flag_p;
    if (node == nullptr) return sub_1405d4b90(nullptr, flag);
    char* header = m + 0x388;
    std::uint32_t key = *key_p;
    char* best = header;
    while (node != nullptr) {
        char* left = GB_FIELD(char*, node, 0x10);
        char* right = GB_FIELD(char*, node, 0x18);
        if (GB_FIELD(std::uint32_t, node, 0x20) < key) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    }
    if (header == best || key < GB_FIELD(std::uint32_t, best, 0x20))
        return sub_1405d4b90(nullptr, flag);
    return sub_1405d4b90(GB_FIELD(void*, best, 0x28), flag);
}

// 0x14033bd90: draws a dinosaur sprite object; throws std::logic_error
// "DrawObject dinosaur sprite unavailable" when the sprite is missing.
std::uint64_t DrawDinosaurObject(void** functor, char* obj) {
    char* m = GB_FIELD(char*, functor[0], 0x1900);
    char* node = GB_FIELD(char*, m, 0x390);
    void* sprite = nullptr;
    if (node != nullptr) {
        char* header = m + 0x388;
        std::uint32_t key = static_cast<std::uint32_t>(GB_FIELD(std::uint64_t, obj, 0));
        char* best = header;
        while (node != nullptr) {
            char* left = GB_FIELD(char*, node, 0x10);
            char* right = GB_FIELD(char*, node, 0x18);
            if (GB_FIELD(std::uint32_t, node, 0x20) >= key) {
                best = node;
                node = left;
            } else {
                node = right;
            }
        }
        if (header != best && key >= GB_FIELD(std::uint32_t, best, 0x20))
            sprite = GB_FIELD(void*, best, 0x28);
    }
    if (sprite == nullptr) {
        void* ex = sub_140af2120(16);
        struct ExGuard {
            void* p;
            bool armed;
            ~ExGuard() {
                if (armed) sub_140af2410(p);
            }
        } g{ex, true};
        sub_140aa5ba0(ex, GB_GP(const char, 0x140c279a8));
        g.armed = false;
        sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    std::uint32_t e38 = GB_FIELD(std::uint32_t, obj, 0x38);
    std::uint32_t e34 = GB_FIELD(std::uint32_t, obj, 0x34);
    std::uint64_t zero[2] = {0, 0};
    float f28 = GB_FIELD(float, obj, 0x28);
    std::uint64_t q2c = GB_FIELD(std::uint64_t, obj, 0x2c);
    std::uint64_t q18 = GB_FIELD(std::uint64_t, obj, 0x18);
    return sub_1405e01a0(sprite, GB_FIELD(float, obj, 0x10), GB_FIELD(float, obj, 0x14),
                         GB_FIELD(std::uint32_t, obj, 0x8), GB_FIELD(std::uint32_t, obj, 0xc),
                         &q18, GB_FIELD(std::uint32_t, obj, 0x20),
                         GB_FIELD(std::uint32_t, obj, 0x24), f28, &q2c, e34 != 0 ? 1u : 0u,
                         e38 != 0 ? 1u : 0u, 0, zero);
}

// 0x14033bef0: std::function invoker forwarding dereferenced arguments.
std::uint64_t Invoke_14033bef0(void* functor, const std::uint32_t* a2, const float* a3,
                               std::uint64_t a4, const std::uint32_t* a5) {
    return sub_140330ef0(functor, *a2, *a3, a4, *a5);
}

// 0x14033bf10: std::function invoker forwarding dereferenced arguments.
std::uint64_t Invoke_14033bf10(void** functor, const std::uint16_t* a2, const std::uint32_t* a3,
                               const float* a4, const float* a5, const std::uint32_t* a6,
                               const std::uint64_t* a7, const std::uint8_t* a8,
                               const std::uint8_t* a9) {
    return sub_140333c00(functor[0], *a2, *a3, *a4, *a5, *a6, *a7, *a8, *a9);
}

// 0x14033bf70: reads six item properties of item *id (280-byte records).
struct ItemProps16 {
    std::uint32_t p28;
    std::uint8_t p55;
    std::uint8_t p70;
    std::uint8_t p71;
    std::uint8_t pad7;
    std::uint32_t p72;
    std::uint32_t p76;
};
static_assert(sizeof(ItemProps16) == 16);

ItemProps16* ReadItemProps(ItemProps16* out, void** items_pp, const std::uint16_t* id) {
    char* items = static_cast<char*>(items_pp[0]);
    char* begin = GB_FIELD(char*, items, 0x8);
    std::int64_t span = GB_FIELD(char*, items, 0x10) - begin;
    std::memset(out, 0, 16);
    std::uint64_t idx = *id;
    std::uint64_t count = static_cast<std::uint64_t>(span >> 3) * 0xaf8af8af8af8af8bull;
    if (idx < count) {
        char* it = begin + idx * 0x118;
        out->p28 = sub_14073eba0(it, 0x1c);
        out->p55 = sub_14073eb40(it, 0x37);
        out->p70 = sub_14073eb40(it, 0x46);
        out->p71 = sub_14073eb40(it, 0x47);
        out->p72 = sub_14073eba0(it, 0x48);
        out->p76 = sub_14073eba0(it, 0x4c);
    }
    return out;
}

// 0x14033c030: invoker: unless a matching 248-byte shadow record exists,
// logs "shadow-tree" (when the profiler at +0x8b8 is set) and calls the
// captured std::function<void(tile, bool)> with true.
std::uint64_t ShadowTreeInvoke(void** functor, const std::uint64_t* idx_p) {
    void** c = static_cast<void**>(functor[0]);
    std::uint64_t idx = *idx_p;
    std::uint64_t tile = (*static_cast<std::uint64_t**>(c[0]))[idx];
    char** vec = *static_cast<char***>(c[1]);
    char* it = vec[0];
    char* end = vec[1];
    if (it != end) {
        void* w3 = *static_cast<void**>(c[3]);
        std::uint32_t row = static_cast<std::uint32_t>(
            TileIndex(tile, w3) / GB_FIELD(std::uint32_t, w3, 0x38));
        void* w2 = *static_cast<void**>(c[2]);
        std::uint64_t q2 = TileIndex(tile, w2);
        std::uint64_t width2 = GB_FIELD(std::uint32_t, w2, 0x38);
        std::uint32_t col = static_cast<std::uint32_t>(q2 % width2);
        for (;;) {
            if (GB_FIELD(std::int32_t, it, 0x38) != 2 && col == GB_FIELD(std::uint32_t, it, 0x40) &&
                row == GB_FIELD(std::uint32_t, it, 0x44) && GB_FIELD(std::uint8_t, it, 0x48) == 0)
                return q2 / width2;  // rax keeps the last quotient
            it += 0xf8;
            if (end == it) break;
        }
    }
    const char* name = GB_GP(const char, 0x140c279cf);  // "shadow-tree"
    void* prof = GB_FIELD(void*, *static_cast<void**>(c[4]), 0x8b8);
    if (prof != nullptr) {
        sub_140331ea0(prof, &name);
        tile = (*static_cast<std::uint64_t**>(c[0]))[*idx_p];
    }
    char* f = static_cast<char*>(c[5]);
    std::uint8_t one = 1;
    if (GB_FIELD(void*, f, 0x90) == nullptr) sub_140b99cb0();
    using TreeInvoker = std::uint64_t (*)(void*, std::uint64_t, std::uint8_t*);
    return GB_FIELD(TreeInvoker, f, 0x98)(f + 0x80, tile, &one);
}

// 0x14033c170: invoker: per-tile shadow drawing (fg/bg) unless a matching
// shadow record exists; profiler label "shadow-fg:<id>" / "shadow-bg:<id>".
std::uint64_t ShadowDrawInvoke(void** functor, const std::uint16_t* a2, const std::uint32_t* a3,
                      const float* a4, const float* a5, const std::uint32_t* a6,
                      std::uint64_t** a7, const std::uint8_t* a8, const std::uint8_t* a9) {
    void** c = static_cast<void**>(functor[0]);
    std::uint8_t bg = *a8;
    std::uint64_t* idxp = *a7;
    if (idxp != nullptr) {
        char** vec = *static_cast<char***>(c[1]);
        char* it = vec[0];
        char* end = vec[1];
        if (it != end) {
            std::uint64_t tile = (*static_cast<std::uint64_t**>(c[0]))[*idxp];
            void* w3 = *static_cast<void**>(c[3]);
            std::uint32_t row = static_cast<std::uint32_t>(
                TileIndex(tile, w3) / GB_FIELD(std::uint32_t, w3, 0x38));
            void* w2 = *static_cast<void**>(c[2]);
            std::uint64_t q2 = TileIndex(tile, w2);
            std::uint64_t width2 = GB_FIELD(std::uint32_t, w2, 0x38);
            std::uint32_t col = static_cast<std::uint32_t>(q2 % width2);
            for (;;) {
                if (GB_FIELD(std::int32_t, it, 0x38) != 2 &&
                    col == GB_FIELD(std::uint32_t, it, 0x40) &&
                    row == GB_FIELD(std::uint32_t, it, 0x44) && bg == GB_FIELD(std::uint8_t, it, 0x48))
                    return q2 / width2;  // rax keeps the last quotient
                it += 0xf8;
                if (end == it) break;
            }
        }
    }
    std::uint8_t a9v = *a9;
    if (*static_cast<std::uint8_t*>(c[4]) != 0) {
        return sub_140331260(c[5], *a2, *a3, *a4, *a5, *a6, *idxp, 0, bg, a9v, 0);
    }
    if (a9v != 0) return a9v;
    std::uint64_t tile = (*static_cast<std::uint64_t**>(c[0]))[*idxp];
    void* prof = GB_FIELD(void*, c[6], 0x8b8);
    std::uint8_t alloc_or_flag;
    if (prof != nullptr) {
        Str s1;
        sub_140001520(&s1, GB_FIELD(std::uint16_t, tile, 0x14));
        StrGuard g1{&s1, true};
        const char* label = bg != 0 ? GB_GP(const char, 0x140c279db)   // "shadow-bg:"
                                    : GB_GP(const char, 0x140c279e6);  // "shadow-fg:"
        Str s2;
        sub_140075c40(&s2, label, &alloc_or_flag);
        StrGuard g2{&s2, true};
        Str s3;
        sub_140077ea0(&s3, &s2, &s1);
        StrGuard g3{&s3, true};
        sub_14015d8b0(prof, &s3);
        g3.armed = false;
        StrDestroyInline(&s3);
        g2.armed = false;
        StrDestroyInline(&s2);
        g1.armed = false;
        StrDestroyInline(&s1);
    }
    char* fn = static_cast<char*>(c[7]);
    void* w3 = *static_cast<void**>(c[3]);
    std::uint32_t row = static_cast<std::uint32_t>(
        TileIndex(tile, w3) / GB_FIELD(std::uint32_t, w3, 0x38));
    void* w2 = *static_cast<void**>(c[2]);
    std::uint64_t q = TileIndex(tile, w2);
    std::uint32_t width = GB_FIELD(std::uint32_t, w2, 0x38);
    alloc_or_flag = bg;
    std::uint32_t row_v = row;
    std::uint8_t one = 1;
    std::uint32_t col_v = static_cast<std::uint32_t>(q % width);
    if (GB_FIELD(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    using DrawInvoker = std::uint64_t (*)(void*, std::uint64_t, std::uint32_t*, std::uint32_t*,
                                          std::uint8_t*, std::uint8_t*);
    return GB_FIELD(DrawInvoker, fn, 0x18)(fn, tile, &col_v, &row_v, &alloc_or_flag, &one);
}

// 0x14033c500: invoker: refills a vector of {index, packed id/flags, xy}
// (24-byte records) from the tile pointer list rebuilt by sub_14082b240.
void CollectTileRecords(void** functor, const std::uint8_t* rect16, char** out_vec) {
    void** c = static_cast<void**>(functor[0]);
    char** src = static_cast<char**>(c[0]);
    std::uint8_t rect[16];
    std::memcpy(rect, rect16, 16);
    if (src[0] != src[1]) src[1] = src[0];
    sub_14082b240(*static_cast<void**>(c[1]), rect, src);
    char* b = src[0];
    char* e = src[1];
    if (b == e) return;
    char* end = out_vec[1];
    char* cap = out_vec[2];
    std::uint64_t i = 0;
    do {
        char* p = reinterpret_cast<char**>(b)[i];
        std::uint64_t xy;
        std::memcpy(&xy, p + 4, 8);
        std::uint32_t packed = static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, p, 0xc)) << 16;
        packed |= static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, p, 0xd)) << 24;
        packed |= GB_FIELD(std::uint16_t, p, 0);
        if (end != cap) {
            GB_FIELD(std::uint64_t, end, 0) = i;
            end += 0x18;
            GB_FIELD(std::uint32_t, end, -0x10) = packed;
            std::memcpy(end - 0xc, &xy, 8);
            out_vec[1] = end;
        } else {
            char* ob = out_vec[0];
            std::uint64_t bytes = static_cast<std::uint64_t>(end - ob);
            std::uint64_t n =
                static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 3) * 0xaaaaaaaaaaaaaaabull;
            if (n == 0x555555555555555ull) sub_140b99a30(GB_GP(const char, 0x140c279f1));
            std::uint64_t grow = n != 0 ? n : 1;
            std::uint64_t nn = grow + n;
            if (nn > 0x555555555555555ull) nn = 0x555555555555555ull;
            std::uint64_t nbytes = nn * 24;
            char* nb = static_cast<char*>(sub_140af2030(nbytes));
            GB_FIELD(std::uint64_t, nb + bytes, 0) = i;
            GB_FIELD(std::uint32_t, nb + bytes, 8) = packed;
            std::memcpy(nb + bytes + 0xc, &xy, 8);
            char* ne;
            if (ob == end) {
                ne = nb + 0x18;
            } else {
                char* s = ob;
                char* d = nb;
                do {
                    std::memcpy(d, s, 16);
                    GB_FIELD(std::uint64_t, d, 0x10) = GB_FIELD(std::uint64_t, s, 0x10);
                    s += 0x18;
                    d += 0x18;
                } while (s != end);
                std::uint64_t k = ((static_cast<std::uint64_t>(s - 0x18 - ob) >> 3) *
                                   0xaaaaaaaaaaaaaabull) &
                                  0x1fffffffffffffffull;
                ne = nb + (k * 3 + 3) * 8 + 0x18;
            }
            if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(cap - ob));
            char** s2 = static_cast<char**>(c[0]);
            cap = nb + nbytes;
            out_vec[0] = nb;
            out_vec[1] = ne;
            b = s2[0];
            e = s2[1];
            out_vec[2] = cap;
            end = ne;
        }
        ++i;
    } while (i < static_cast<std::uint64_t>((e - b) >> 3));
}

// 0x14033c730: index of the first std::string equal to *key (or size()).
std::int64_t FindStringIndex(Str** vec, const Str* key) {
    Str* b = vec[0];
    Str* e = vec[1];
    Str* it = b;
    for (; it != e; ++it) {
        std::uint64_t n = it->len;
        if (n == key->len && (n == 0 || std::memcmp(it->p, key->p, n) == 0)) break;
    }
    return (reinterpret_cast<char*>(it) - reinterpret_cast<char*>(b)) >> 5;
}

// 0x14033c900: counts strings in [first, last) whose compare() against *key
// (with the length difference taken from min(len, key.len)) is zero.
std::int64_t CountStringPrefixMatches(Str* first, Str* last, const Str* key) {
    if (first == last) return 0;
    std::uint64_t klen = key->len;
    const char* kp = key->p;
    std::int64_t count = 0;
    for (Str* it = first; it != last; ++it) {
        std::uint64_t n = it->len;
        if (klen <= n) n = klen;
        std::int64_t d;
        if (n != 0) {
            if (std::memcmp(it->p, kp, n) != 0) continue;
            d = static_cast<std::int64_t>(n - klen);
            if (d > 0x7fffffff) continue;
        } else {
            d = -static_cast<std::int64_t>(klen);
        }
        count += static_cast<std::int64_t>((d >= -0x80000000ll) &
                                           (static_cast<std::int32_t>(d) == 0));
    }
    return count;
}

// 0x14033c9b0: sub_1405cfad0(*functor, "music_vol").
std::uint64_t GetMusicVolume(void** functor) {
    void* o = functor[0];
    Str s;
    s.p = s.buf;
    std::memcpy(s.buf, "music_vol", 10);
    s.len = 9;
    StrGuard g{&s, true};
    std::uint64_t r = sub_1405cfad0(o, &s);
    g.armed = false;
    StrDestroyInline(&s);
    return r;
}

// 0x14033ca30: sub_14034a3e0(self + 0x10).
std::uint64_t Forward_14033ca30(char* self) { return sub_14034a3e0(self + 0x10); }

// 0x14033ca40: splits [s, s+n) at '.' into a vector<std::string> (*out).
// The last segment is always appended (also when empty).
char** SplitDotted(char** out, const char* s, std::uint64_t n) {
    const char* end = s + n;
    out[2] = nullptr;
    Str cur;
    StrInit(&cur);
    out[0] = nullptr;
    out[1] = nullptr;
    struct VecGuard {
        char** v;
        bool armed;
        ~VecGuard() {
            if (armed) sub_1400776c0(v);
        }
    } gv{out, true};
    StrGuard gc{&cur, true};
    if (end != s) {
        do {
            char ch = *s;
            if (ch == '.') {
                Str* slot = reinterpret_cast<Str*>(out[1]);
                if (reinterpret_cast<char*>(slot) == out[2]) {
                    sub_14008a470(out, &cur);
                } else {
                    StrConstructCopy(slot, cur.p, cur.len);
                    out[1] += 0x20;
                }
                ++s;
                cur.p[0] = 0;
                cur.len = 0;
            } else {
                std::uint64_t len = cur.len;
                std::uint64_t capacity = cur.p != cur.buf ? cur.cap : 0xf;
                if (capacity < len + 1) sub_140ad25d0(&cur, len, 0, nullptr, 1);
                cur.p[len] = ch;
                ++s;
                cur.p[len + 1] = 0;
                cur.len = len + 1;
            }
        } while (end != s);
        Str* slot = reinterpret_cast<Str*>(out[1]);
        if (reinterpret_cast<char*>(slot) != out[2]) {
            slot->p = slot->buf;
            sub_1400883a0(slot, cur.p, cur.len);
            out[1] += 0x20;
        } else {
            sub_14008a470(out, &cur);
        }
    } else {
        sub_14008a470(out, &cur);
    }
    gc.armed = false;
    gv.armed = false;
    StrDestroyInline(&cur);
    return out;
}

// 0x14033cca0: (*self)->map<int, Value>[7] = Value(a2, a3, a4, a5).  The
// temporary is built at the same offsets as the original stack object
// (t + 0x30 is the Value, node + 0x28 its copy in the map).
void SetDefaultEntry7(void** self, float a2, float a3, float a4, float a5) {
    alignas(16) std::uint8_t t[0x380];
    std::memset(t, 0, sizeof(t));
    GB_FIELD(char*, t, 0x30) = GB_G(char*, 0x140d08290) + 0x10;
    GB_FIELD(std::int32_t, t, 0x38) = -1;
    GB_FIELD(std::int32_t, t, 0x50) = 7;
    GB_FIELD(std::int32_t, t, 0x54) = -1;
    GB_FIELD(float, t, 0x58) = a2;
    GB_FIELD(float, t, 0x5c) = a3;
    GB_FIELD(float, t, 0x60) = a4;
    GB_FIELD(float, t, 0x64) = a5;
    Str* s1 = reinterpret_cast<Str*>(t + 0x68);
    StrInit(s1);
    Str* s2 = reinterpret_cast<Str*>(t + 0x88);
    s2->p = s2->buf;
    s2->buf[0] = 'u';
    s2->buf[1] = 's';
    s2->buf[2] = 0;
    s2->len = 2;
    GB_FIELD(std::uint64_t, t, 0xa8) = 0xffffffff00000000ull;
    GB_FIELD(std::uint64_t, t, 0xb0) = 0xffffffffull;
    GB_FIELD(std::uint16_t, t, 0x110) = 0xbb64;
    GB_FIELD(std::uint8_t, t, 0x112) = 0x51;
    GB_FIELD(std::uint8_t*, t, 0x210) = t + 0x1d8;
    GB_FIELD(std::uint8_t*, t, 0x268) = t + 0x230;
    GB_FIELD(std::uint8_t*, t, 0x2c0) = t + 0x288;
    GB_FIELD(std::uint16_t, t, 0x2f8) = 0x100;
    GB_FIELD(std::uint64_t, t, 0x328) = ~0ull;
    GB_FIELD(std::uint64_t, t, 0x330) = ~0ull;
    GB_FIELD(std::uint64_t, t, 0x338) = ~0ull;
    GB_FIELD(std::uint64_t, t, 0x36c) = ~0ull;
    std::int32_t key = 7;

    struct TempGuard {
        void* p;
        bool armed;
        ~TempGuard() {
            if (armed) sub_1400370c0(p);
        }
    } g{t + 0x30, true};

    char* obj = static_cast<char*>(*self);
    char* header = obj + 0x148;
    char* node = GB_FIELD(char*, obj, 0x150);
    char* n = header;
    while (node != nullptr) {
        char* left = GB_FIELD(char*, node, 0x10);
        char* right = GB_FIELD(char*, node, 0x18);
        if (GB_FIELD(std::int32_t, node, 0x20) <= 6) {
            node = right;
        } else {
            n = node;
            node = left;
        }
    }
    if (header == n || GB_FIELD(std::int32_t, n, 0x20) > 7) {
        std::int32_t* kp = &key;
        n = static_cast<char*>(sub_140241b60(obj + 0x140, n, &kp));
    }
    GB_FIELD(std::int32_t, n, 0x30) = GB_FIELD(std::int32_t, t, 0x38);
    GB_FIELD(std::int32_t, n, 0x48) = GB_FIELD(std::int32_t, t, 0x50);
    GB_FIELD(std::int32_t, n, 0x4c) = GB_FIELD(std::int32_t, t, 0x54);
    GB_FIELD(std::uint16_t, n, 0x44) = GB_FIELD(std::uint16_t, t, 0x4c);
    GB_FIELD(std::uint16_t, n, 0x46) = GB_FIELD(std::uint16_t, t, 0x4e);
    std::memcpy(n + 0x34, t + 0x3c, 16);
    std::memcpy(n + 0x50, t + 0x58, 16);
    sub_140ad2440(n + 0x60, t + 0x68);
    sub_140ad2440(n + 0x80, t + 0x88);
    GB_FIELD(std::uint64_t, n, 0xa0) = GB_FIELD(std::uint64_t, t, 0xa8);
    GB_FIELD(std::uint64_t, n, 0xa8) = GB_FIELD(std::uint64_t, t, 0xb0);
    GB_FIELD(std::uint16_t, n, 0xb0) = GB_FIELD(std::uint16_t, t, 0xb8);
    GB_FIELD(std::uint64_t, n, 0xb4) = GB_FIELD(std::uint64_t, t, 0xbc);
    std::memcpy(n + 0xbc, t + 0xc4, 16);
    std::memcpy(n + 0xcc, t + 0xd4, 16);
    std::memcpy(n + 0xdc, t + 0xe4, 16);
    GB_FIELD(std::uint64_t, n, 0xec) = GB_FIELD(std::uint64_t, t, 0xf4);
    std::memcpy(n + 0xf8, t + 0x100, 16);
    GB_FIELD(std::uint16_t, n, 0xf4) = GB_FIELD(std::uint16_t, t, 0xfc);
    for (int k = 0; k < 11; ++k) std::memcpy(n + 0x108 + 16 * k, t + 0x110 + 16 * k, 16);
    GB_FIELD(std::uint64_t, n, 0x1c8) = GB_FIELD(std::uint64_t, t, 0x1d0);
    std::memcpy(n + 0x1b4, t + 0x1bc, 16);
    static constexpr int kBlk[3][4] = {
        // node block, node data ptr, node vector, temp block (data ptr at +0x38, vector at +0x40)
        {0x1d0, 0x208, 0x210, 0x1d8},
        {0x228, 0x260, 0x268, 0x230},
        {0x280, 0x2b8, 0x2c0, 0x288},
    };
    for (const auto& bk : kBlk) {
        if (n + bk[0] != reinterpret_cast<char*>(t + bk[3])) {
            char* sd = GB_FIELD(char*, t, bk[3] + 0x38);
            char* dd = GB_FIELD(char*, n, bk[1]);
            std::memcpy(dd, sd, 0x30);
            GB_FIELD(std::uint64_t, dd, 0x30) = GB_FIELD(std::uint64_t, sd, 0x30);
        }
        sub_140087ce0(n + bk[2], t + bk[3] + 0x40);
    }
    GB_FIELD(std::uint64_t, n, 0x2d8) = GB_FIELD(std::uint64_t, t, 0x2e0);
    GB_FIELD(float, n, 0x2fc) = GB_FIELD(float, t, 0x304);
    GB_FIELD(std::uint16_t, n, 0x2e0) = GB_FIELD(std::uint16_t, t, 0x2e8);
    GB_FIELD(std::uint64_t, n, 0x2e8) = GB_FIELD(std::uint64_t, t, 0x2f0);
    GB_FIELD(std::uint16_t, n, 0x2f0) = GB_FIELD(std::uint16_t, t, 0x2f8);
    GB_FIELD(std::uint8_t, n, 0x2f2) = GB_FIELD(std::uint8_t, t, 0x2fa);
    GB_FIELD(std::uint32_t, n, 0x2f4) = GB_FIELD(std::uint32_t, t, 0x2fc);
    std::memcpy(n + 0x30c, t + 0x314, 16);
    GB_FIELD(std::uint8_t, n, 0x2f8) = GB_FIELD(std::uint8_t, t, 0x300);
    GB_FIELD(std::uint16_t, n, 0x300) = GB_FIELD(std::uint16_t, t, 0x308);
    GB_FIELD(std::uint8_t, n, 0x302) = GB_FIELD(std::uint8_t, t, 0x30a);
    GB_FIELD(std::uint64_t, n, 0x304) = GB_FIELD(std::uint64_t, t, 0x30c);
    GB_FIELD(std::uint8_t, n, 0x31c) = GB_FIELD(std::uint8_t, t, 0x324);
    std::memcpy(n + 0x320, t + 0x328, 16);
    std::memcpy(n + 0x330, t + 0x338, 16);
    GB_FIELD(std::uint32_t, n, 0x340) = GB_FIELD(std::uint32_t, t, 0x348);
    GB_FIELD(std::uint64_t, n, 0x344) = GB_FIELD(std::uint64_t, t, 0x34c);
    std::memcpy(n + 0x354, t + 0x35c, 16);
    GB_FIELD(std::uint64_t, n, 0x34c) = GB_FIELD(std::uint64_t, t, 0x354);
    GB_FIELD(std::uint64_t, n, 0x364) = GB_FIELD(std::uint64_t, t, 0x36c);
    GB_FIELD(float, n, 0x374) = GB_FIELD(float, t, 0x37c);
    GB_FIELD(std::uint64_t, n, 0x36c) = GB_FIELD(std::uint64_t, t, 0x374);

    g.armed = false;
    static constexpr int kVec[3] = {0x2c8, 0x270, 0x218};
    for (int off : kVec) {
        char* vb = GB_FIELD(char*, t, off);
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(GB_FIELD(char*, t, off + 0x10) - vb));
    }
    StrDestroyInline(s2);
    StrDestroyInline(s1);
}

namespace {

// Shared body of the two native world camera self-test checks
// (0x14033d5e0 with the optional 0.72 follow scale, 0x14033de30 without).
void CameraCheck(char* ctx, const Str* name, const float* screen, std::uint32_t tiles_w,
                 std::uint32_t tiles_h, float y, float y8) {
    float x = screen[0];
    float z = screen[2];
    const char* fail = GB_GP(const char, 0x140c27a36);  // "Native world camera: FAIL %s"

    char* obj = GB_FIELD(char*, ctx, 0x8);
    std::int32_t key = 7;
    char* header = obj + 0x148;
    char* node = GB_FIELD(char*, obj, 0x150);
    char* n = header;
    while (node != nullptr) {
        char* left = GB_FIELD(char*, node, 0x10);
        char* right = GB_FIELD(char*, node, 0x18);
        if (GB_FIELD(std::int32_t, node, 0x20) <= 6) {
            node = right;
        } else {
            n = node;
            node = left;
        }
    }
    if (header == n || GB_FIELD(std::int32_t, n, 0x20) > 7) {
        std::int32_t* kp = &key;
        n = static_cast<char*>(sub_140241b60(obj + 0x140, n, &kp));
    }
    std::uint64_t pos = sub_1401d9720(GB_FIELD(void*, ctx, 0x10), n + 0x28);
    float px, py;
    {
        std::uint32_t lo = static_cast<std::uint32_t>(pos);
        std::uint32_t hi = static_cast<std::uint32_t>(pos >> 32);
        std::memcpy(&px, &lo, 4);
        std::memcpy(&py, &hi, 4);
    }
    std::int32_t** counters = GB_FIELD(std::int32_t**, ctx, 0x20);
    const char* nm = name->p;
    std::uint64_t nlen = name->len;
    ++*GB_FIELD(std::int32_t*, ctx, 0x18);
    {
        Str s;
        StrInit(&s);
        StrGuard g{&s, true};
        sub_140ad2260(&s, nlen + 21);
        if (0x7ffffffffffffffeull - s.len < nlen)
            sub_140b99a30(GB_GP(const char, 0x140c27a0b));  // "basic_string::append"
        sub_140ad2390(&s, nm, nlen);
        if (s.len + 0x8000000000000016ull <= 0x14) sub_140b99a30(GB_GP(const char, 0x140c27a0b));
        sub_140ad2390(&s, GB_GP(const char, 0x140c27a20), 0x15);  // ": avatar is on screen"
        std::int32_t* c0 = counters[0];
        std::int32_t v = *c0 + 1;
        if (Below(px, 0.0f) || Below(screen[0], px) || Below(py, 0.0f) || Below(screen[1], py)) {
            *c0 = v;
            ++*counters[1];
            sub_140305160(fail, s.p);
        } else {
            *c0 = v;
        }
        g.armed = false;
        StrDestroyInline(&s);
    }

    const float k32 = GB_G(float, 0x140c2a2c4);
    float ry = y / z;
    float lim_y = static_cast<float>(static_cast<std::int64_t>(tiles_h)) * k32;
    if (ry > lim_y) return;
    float rx = x / z;
    float lim_x = static_cast<float>(static_cast<std::int64_t>(tiles_w)) * k32;
    if (rx > lim_x) return;
    float want = y * GB_G(float, 0x140c2a2c8);
    char* view = GB_FIELD(char*, ctx, 0x10);
    float room_y = lim_y - ry;
    want = want + y8;
    want = want * GB_G(float, 0x140c2a2cc);
    counters = GB_FIELD(std::int32_t**, ctx, 0x20);
    want = want - k32;
    float clamp_y = GB_FIELD(float, view, 0x1aa4);
    const float k15 = GB_G(float, 0x140c2a2e0);
    float tol;
    std::uint32_t absmask = GB_G(std::uint32_t, 0x140c2a2d0);

    if (Below(clamp_y, room_y) && Below(0.0f, clamp_y)) {
        // unclamped vertical camera
        ++*GB_FIELD(std::int32_t*, ctx, 0x28);
        {
            Str want_s;
            sub_1402e47e0(&want_s, reinterpret_cast<void*>(&sub_1402d8f40), 0x3a,
                          GB_GP(const char, 0x140c27a53), static_cast<double>(want));
            StrGuard g1{&want_s, true};
            double got_d = static_cast<double>(py);
            Str got_s;
            sub_1402e47e0(&got_s, reinterpret_cast<void*>(&sub_1402d8f40), 0x3a,
                          GB_GP(const char, 0x140c27a53), got_d);
            StrGuard g2{&got_s, true};
            Str a;
            sub_140087fa0(&a, name->p, name->len, GB_GP(const char, 0x140c27a58));
            StrGuard g3{&a, true};
            Str b;
            sub_140077ea0(&b, &a, &got_s);
            StrGuard g4{&b, true};
            Str c;
            sub_140ad27c0(&c, sub_140ad0ee0(&b, GB_GP(const char, 0x140c27a8e)));  // " want "
            StrGuard g5{&c, true};
            Str d;
            sub_140077ea0(&d, &c, &want_s);
            StrGuard g6{&d, true};
            Str msg;
            sub_140ad27c0(&msg, sub_140ad0ee0(&d, GB_GP(const char, 0x140c27a95)));  // ")"
            StrGuard g7{&msg, true};
            float diff;
            {
                float df = py - want;
                std::uint32_t bits;
                std::memcpy(&bits, &df, 4);
                bits &= absmask;
                std::memcpy(&diff, &bits, 4);
            }
            ++*counters[0];
            tol = k15;
            if (Below(k15, diff)) {
                ++*counters[1];
                sub_140305160(fail, msg.p);
            }
            // pads and normal path dispose in reverse construction order
            g7.armed = false;
            sub_140acf650(&msg);
            g6.armed = false;
            sub_140acf650(&d);
            g5.armed = false;
            sub_140acf650(&c);
            g4.armed = false;
            sub_140acf650(&b);
            g3.armed = false;
            sub_140acf650(&a);
            g2.armed = false;
            sub_140acf650(&got_s);
            g1.armed = false;
            sub_140acf650(&want_s);

            std::int32_t** cnt2 = GB_FIELD(std::int32_t**, ctx, 0x20);
            Str got2;
            sub_1402e47e0(&got2, reinterpret_cast<void*>(&sub_1402d8f40), 0x3a,
                          GB_GP(const char, 0x140c27a53), got_d);
            StrGuard h1{&got2, true};
            Str a2;
            sub_140087fa0(&a2, name->p, name->len, GB_GP(const char, 0x140c27a98));
            StrGuard h2{&a2, true};
            Str b2;
            sub_140077ea0(&b2, &a2, &got2);
            StrGuard h3{&b2, true};
            Str msg2;
            sub_140ad27c0(&msg2, sub_140ad0ee0(&b2, GB_GP(const char, 0x140c27a95)));
            StrGuard h4{&msg2, true};
            float sh = screen[1];
            std::int32_t* c0 = cnt2[0];
            float lo = GB_G(float, 0x140c2a2e4) * sh;
            std::int32_t v = *c0 + 1;
            if (Below(py, lo) || Below(sh * GB_G(float, 0x140c2a2e8), py)) {
                *c0 = v;
                ++*cnt2[1];
                sub_140305160(fail, msg2.p);
            } else {
                *c0 = v;
            }
            h4.armed = false;
            sub_140acf650(&msg2);
            h3.armed = false;
            sub_140acf650(&b2);
            h2.armed = false;
            sub_140acf650(&a2);
            h1.armed = false;
            sub_140acf650(&got2);
        }
    } else {
        Str msg;
        bool top = !Below(0.0f, clamp_y);
        if (top) {
            ++*GB_FIELD(std::int32_t*, ctx, 0x30);
            sub_140087fa0(&msg, name->p, name->len, GB_GP(const char, 0x140c27ad8));
        } else {
            ++*GB_FIELD(std::int32_t*, ctx, 0x38);
            sub_140087fa0(&msg, name->p, name->len, GB_GP(const char, 0x140c27b30));
        }
        StrGuard g{&msg, true};
        ++*counters[0];
        tol = k15;
        bool ok = top ? !Below(want + k15, py) : !Below(py, want - k15);
        if (!ok) {
            ++*counters[1];
            sub_140305160(fail, msg.p);
        }
        g.armed = false;
        sub_140acf650(&msg);
    }

    view = GB_FIELD(char*, ctx, 0x10);
    float room_x = lim_x - rx;
    float clamp_x = GB_FIELD(float, view, 0x1aa0);
    if (!Below(clamp_x, room_x)) return;
    if (!Below(0.0f, clamp_x)) return;
    std::int32_t** cnt3 = GB_FIELD(std::int32_t**, ctx, 0x20);
    Str msg;
    sub_140087fa0(&msg, name->p, name->len, GB_GP(const char, 0x140c27b88));
    StrGuard g{&msg, true};
    float half = GB_G(float, 0x140c2a2cc) * screen[0];
    ++*cnt3[0];
    float diff;
    {
        float df = px - half;
        std::uint32_t bits;
        std::memcpy(&bits, &df, 4);
        bits &= absmask;
        std::memcpy(&diff, &bits, 4);
    }
    if (Below(tol, diff)) {
        ++*cnt3[1];
        sub_140305160(fail, msg.p);
    }
    g.armed = false;
    sub_140acf650(&msg);
}

}  // namespace

// 0x14033d5e0: native world camera check (optional 0.72 follow scale).
void NativeWorldCameraCheckScaled(char* ctx, const Str* name, const float* screen,
                                  std::uint32_t tiles_w, std::uint32_t tiles_h, char scaled) {
    float y = screen[1];
    float y8 = y;
    if (scaled != 0) y8 = y * GB_G(float, 0x140c2a2c0);
    CameraCheck(ctx, name, screen, tiles_w, tiles_h, y, y8);
}

// 0x14033de30: native world camera check.
void NativeWorldCameraCheck(char* ctx, const Str* name, const float* screen,
                            std::uint32_t tiles_w, std::uint32_t tiles_h) {
    float y = screen[1];
    CameraCheck(ctx, name, screen, tiles_w, tiles_h, y, y);
}

// 0x14033e690: destructor body of an object owning a 0x15e0-byte renderer
// block at +0x3b8, three vectors, two strings, a refcounted handle at +0x60
// and a vector of 56-byte records whose first member is a std::string.
void DestroyOwner_14033e690(char* self) {
    char* r = GB_FIELD(char*, self, 0x3b8);
    if (r != nullptr) {
        sub_140284ee0(GB_FIELD(void*, r, 0x15a8));
        char* p = GB_FIELD(char*, r, 0x14f0);
        if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, r, 0x1500) - p));
        p = GB_FIELD(char*, r, 0x1480);
        if (p != nullptr) sub_140af1ff0(p, 0xc0);
        p = GB_FIELD(char*, r, 0x1458);
        if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, r, 0x1468) - p));
        auto destroy_fn = [](char* f) {
            Manager m = GB_FIELD(Manager, f, 0x10);
            if (m != nullptr) m(f, f, 3);
        };
        destroy_fn(r + 0x13e8);
        destroy_fn(r + 0x13c8);
        p = GB_FIELD(char*, r, 0x12e0);
        if (p != nullptr) sub_140af1ff0(p, 0x28);
        p = GB_FIELD(char*, r, 0x12d8);
        if (p != nullptr) sub_1400057b0(p);
        p = GB_FIELD(char*, r, 0x12c0);
        if (p != nullptr) sub_1400057b0(p);
        destroy_fn(r + 0x1298);
        char* o = GB_FIELD(char*, r, 0x1290);
        if (o != nullptr) {
            auto dtor = GB_VCALL(void(void*), o, 0x8);
            if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(dtor)) == 0x1407c73b0) {
                GB_FIELD(char*, o, 0) = GB_G(char*, 0x140d08070) + 0x10;
                sub_1407c7e80(o, 0, 0x51c130);
                char* sp = GB_FIELD(char*, o, 0x248);
                if (sp != o + 0x258) sub_140af1ff0(sp, GB_FIELD(std::uint64_t, o, 0x258) + 1);
                sub_140af1ff0(o, 0x268);
            } else {
                dtor(o);
            }
        }
        destroy_fn(r + 0x1268);
        destroy_fn(r + 0x1248);
        destroy_fn(r + 0x1228);
        destroy_fn(r + 0x1208);
        sub_140af1ff0(r, 0x15e0);
    }
    char* p = GB_FIELD(char*, self, 0x300);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x310) - p));
    p = GB_FIELD(char*, self, 0x2a8);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x2b8) - p));
    p = GB_FIELD(char*, self, 0x250);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x260) - p));
    StrDestroyInline(reinterpret_cast<Str*>(self + 0xc0));
    StrDestroyInline(reinterpret_cast<Str*>(self + 0xa0));
    char* rc = GB_FIELD(char*, self, 0x60);
    if (rc != nullptr) {
        if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(rc + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            GB_VCALL(void(void*), rc, 0x18)(rc);
    }
    char* e = GB_FIELD(char*, self, 0x28);
    char* b = GB_FIELD(char*, self, 0x20);
    if (e != b) {
        do {
            StrDestroyInline(reinterpret_cast<Str*>(b));
            b += 0x38;
        } while (e != b);
        b = GB_FIELD(char*, self, 0x20);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x30) - b));
}

namespace {

// Lazily created 0x115f0-byte singleton behind the pointer at 0x140d04b70.
void* GetSingleton_d04b70() {
    void** slot = GB_G(void**, 0x140d04b70);
    void* o = *slot;
    if (o == nullptr) {
        o = sub_140af2030(0x115f0);
        struct NewGuard {
            void* p;
            bool armed;
            ~NewGuard() {
                if (armed) sub_140af1ff0(p, 0x115f0);
            }
        } g{o, true};
        sub_1400111d0(o);
        g.armed = false;
        *GB_G(void**, 0x140d04b70) = o;
    }
    return o;
}

}  // namespace

// 0x14033e9b0: sub_1405d58c0(singleton + 0x810, a2, 0).
std::uint64_t Invoke_14033e9b0(void* /*functor*/, void* a2) {
    char* o = static_cast<char*>(GetSingleton_d04b70());
    return sub_1405d58c0(o + 0x810, a2, 0);
}

// 0x14033ea30: copies singleton/app settings into the world state block
// (world+0x1900) and returns its address + 0x140.
char* SyncWorldStateSettings(void** functor) {
    char* st = GB_FIELD(char*, functor[0], 0x1900);
    char* o = static_cast<char*>(GetSingleton_d04b70());
    GB_FIELD(std::uint32_t, st, 0x1a8) = GB_FIELD(std::uint32_t, o, 0x1cc);
    GB_FIELD(std::uint8_t, st, 0x146) =
        GB_FIELD(std::uint8_t, sub_140008d50(), 0xe570);
    GB_FIELD(std::uint32_t, st, 0x138) =
        GB_FIELD(std::uint32_t, sub_140008d50(), 0xe598);
    GB_FIELD(std::uint8_t, st, 0x145) = GB_FIELD(std::uint8_t, sub_14030d300(), 0x90);
    return st + 0x140;
}

}  // namespace gt::world

GB_HOOK(0x14033b3f0, gt::world::LoadPickupBoxTexture)
GB_HOOK(0x14033b4b0, gt::world::StringCopyConstruct)
GB_HOOK(0x14033b560, gt::world::Forward_14033b560)
GB_HOOK(0x14033b590, gt::world::WrapCallbackPair)
GB_HOOK(0x14033bd00, gt::world::LookupAndApply_14033bd00)
GB_HOOK(0x14033bd90, gt::world::DrawDinosaurObject)
GB_HOOK(0x14033bef0, gt::world::Invoke_14033bef0)
GB_HOOK(0x14033bf10, gt::world::Invoke_14033bf10)
GB_HOOK(0x14033bf70, gt::world::ReadItemProps)
GB_HOOK(0x14033c030, gt::world::ShadowTreeInvoke)
GB_HOOK(0x14033c170, gt::world::ShadowDrawInvoke)
GB_HOOK(0x14033c500, gt::world::CollectTileRecords)
GB_HOOK(0x14033c730, gt::world::FindStringIndex)
GB_HOOK(0x14033c900, gt::world::CountStringPrefixMatches)
GB_HOOK(0x14033c9b0, gt::world::GetMusicVolume)
GB_HOOK(0x14033ca30, gt::world::Forward_14033ca30)
GB_HOOK(0x14033ca40, gt::world::SplitDotted)
GB_HOOK(0x14033cca0, gt::world::SetDefaultEntry7)
GB_HOOK(0x14033d5e0, gt::world::NativeWorldCameraCheckScaled)
GB_HOOK(0x14033de30, gt::world::NativeWorldCameraCheck)
GB_HOOK(0x14033e690, gt::world::DestroyOwner_14033e690)
GB_HOOK(0x14033e9b0, gt::world::Invoke_14033e9b0)
GB_HOOK(0x14033ea30, gt::world::SyncWorldStateSettings)
