// Batch gt-0235 (index 234): gt-app functions at 0x140339660..0x14033b3e4,
// std::function managers/invokers of NativeWorldView lambdas
// (VerifyWorldDrawOrder, DrawWorldOriginalOrder) plus a few small helpers.
//
// Translated from out/cache/text.dis (objdump of .text) with the ida-full
// Hex-Rays output as a hint.  Typeinfo names come from the RTTI references
// in the manager functions.
//
// Not converted (entry too small to patch, see manifest): 0x140339660,
// 0x1403397e0, 0x1403397f0, 0x140339800, 0x140339810 (bare ret) and
// 0x1403397a0 (xor eax,eax; ret).
//
// Layout notes (offsets only):
//  * std::function (GCC, 0x20 bytes): +0x00 functor storage (16 bytes),
//    +0x10 _M_manager(dst, src, op), +0x18 _M_invoker.  op 0 typeinfo,
//    1 get pointer, 2 clone, 3 destroy.
//  * std::__cxx11::string (0x20 bytes): +0x00 data pointer, +0x08 length,
//    +0x10 local buffer / capacity.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
void sub_140ad2260(void* str, std::uint64_t n);                   // std::string::reserve
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                          // std::string::_M_replace
void* sub_140ad2440(void* str, const void* src);                  // std::string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // std::string::_M_create

// original code
char* sub_140008d50();                                            // app singleton
float sub_1401912c0(float a, float b);
std::uint32_t sub_140338c80();
std::uint64_t sub_1402c4840(void* p, std::uint32_t a, std::uint32_t b);
std::uint64_t sub_1405c20c0(void* str);
void sub_14015d8b0(void* logger, void* str);
void* sub_14030a6a0(void* out_str);
char* sub_14030d300();
void* sub_1407926c0(void* result, void* a, void* obj);
void sub_14000dda0(void* obj);
std::uint64_t sub_1401d8ec0(void* p, void* a2);
std::uint64_t sub_140193e00(void* p, void* str, std::int32_t a, std::int32_t b);
std::uint64_t sub_14033ae00(void* fn, void* str);                 // invoker (this batch)
}

namespace gt::world {
namespace {

using Manager = std::uint64_t (*)(void* dst, void* src, std::int32_t op);

template <typename T>
inline T& F(void* p, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

// std::__cxx11::string storage; destroyed like the inlined ~basic_string().
struct Str {
    char* p;            // +0x00
    std::uint64_t len;  // +0x08
    union {
        char buf[16];       // +0x10
        std::uint64_t cap;  // +0x10
    };
    void Init() {
        p = buf;
        len = 0;
        buf[0] = 0;
    }
    void Free() {
        if (p != buf) sub_140af1ff0(p, cap + 1);
    }
};
static_assert(sizeof(Str) == 0x20);

struct StrHolder {
    Str s;
    StrHolder() { s.Init(); }
    ~StrHolder() { s.Free(); }
};

// Local std::function; destroyed like ~function().
struct Fn {
    void* storage[2];  // +0x00
    Manager mgr;       // +0x10
    void* inv;         // +0x18
};
static_assert(sizeof(Fn) == 0x20);

struct FnHolder {
    Fn f;
    ~FnHolder() {
        if (f.mgr != nullptr) f.mgr(f.storage, f.storage, 3);
    }
};

// Manager of an empty locally stored functor (clone is a no-op).
inline std::uint64_t EmptyManager(void** dest, void* src, std::int32_t op, void* ti) {
    if (op != 0) {
        if (op == 1) *dest = src;
        return 0;
    }
    *dest = ti;
    return 0;
}

// Manager of a heap-stored trivially copyable functor of Size bytes.
template <std::uint64_t Size>
inline std::uint64_t HeapManager(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* s = *src;
        void* p = sub_140af2030(Size);
        std::memcpy(p, s, Size);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, Size);
    }
    return 0;
}

[[noreturn]] inline void RangeCheckFail(std::uint64_t n, std::uint64_t size) {
    sub_140b99ad0(GB_GP(const char, 0x140c27940), n, size);  // "vector::_M_range_check: ..."
}

// Element of a std::vector<T*> with _M_range_check.
inline void* VecAt(void* vec, std::uint64_t n) {
    char** b = static_cast<char**>(vec);
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(b[1] - b[0]) >> 3);
    if (n >= size) RangeCheckFail(n, size);
    return reinterpret_cast<void**>(b[0])[n];
}

// App time source: app+0x1e4 selects +0x1cc, otherwise +0x1d4.
inline std::uint32_t AppTime() {
    if (sub_140008d50()[0x1e4] != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}

}  // namespace

// 0x140339670: returns the constant 11730.
std::uint64_t Const_140339670() { return 0x2dd2; }

// 0x140339680: manager of VerifyWorldDrawOrder()::{lambda()#1}.
std::uint64_t VerifyWorldDrawOrder_Lambda1_Manager(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_GP(char, 0x140c29fc8));
}
// 0x1403396b0: manager of VerifyWorldDrawOrder()::{lambda(gt::SpawnData&,unsigned)#1}.
std::uint64_t VerifyWorldDrawOrder_SpawnLambda1_Manager(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_GP(char, 0x140c29fb8));
}
// 0x1403396e0: manager of VerifyWorldDrawOrder()::{lambda(float,float)#1}.
std::uint64_t VerifyWorldDrawOrder_FloatLambda1_Manager(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_GP(char, 0x140c29fa8));
}
// 0x140339710: manager of VerifyWorldDrawOrder()::{lambda(float,float)#2}.
std::uint64_t VerifyWorldDrawOrder_FloatLambda2_Manager(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_GP(char, 0x140c29f98));
}
// 0x140339740: manager of VerifyWorldDrawOrder()::{lambda(float,float)#3}.
std::uint64_t VerifyWorldDrawOrder_FloatLambda3_Manager(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_GP(char, 0x140c29f88));
}
// 0x140339770: manager of an empty functor whose typeinfo pointer is stored
// at 0x140d06ff0 (-> 0x140ba71b0).
std::uint64_t EmptyFunctorManager_140339770(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_G(void*, 0x140d06ff0));
}

// 0x1403397b0: manager of VerifyWorldDrawOrder()::{lambda(std::string const&)#3}.
std::uint64_t VerifyWorldDrawOrder_StringLambda3_Manager(void** d, void* s, std::int32_t op) {
    return EmptyManager(d, s, op, GB_GP(char, 0x140c29f78));
}

// 0x140339820: manager of VerifyWorldDrawOrder()::{lambda()#3} (8-byte local functor).
std::uint64_t VerifyWorldDrawOrder_Lambda3_Manager(void** d, void** s, std::int32_t op) {
    if (op == 0) {
        *d = GB_GP(char, 0x140c29f68);
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        *d = *s;
    }
    return 0;
}

// 0x140339860: invoker: (**fn)[n] of a vector<T*>, 0 when out of range.
void* VectorAtOrNull_140339860(void*** fn, const std::uint64_t* n) {
    char** vec = reinterpret_cast<char**>(**fn);
    std::uint64_t i = *n;
    void* r = nullptr;
    char* b = vec[0];
    if (i < static_cast<std::uint64_t>(static_cast<std::int64_t>(vec[1] - b) >> 3))
        r = reinterpret_cast<void**>(b)[i];
    return r;
}

// 0x140339890: invoker returning a struct (hidden result pointer); turns an
// element pointer (stride 0x108, base at +0x68) into (index % cols, index /
// cols) and forwards to the captured std::function.
void* TileIndexForward_140339890(void* result, char*** fn, char* elem, const std::uint8_t* a4,
                                 const std::uint8_t* a5) {
    char** cap = *fn;
    std::uint8_t c5 = *a5;
    char* inner = cap[0];
    char* g0 = *reinterpret_cast<char**>(cap[2]);
    std::uint8_t c4 = *a4;
    std::uint8_t b46 = c4;
    std::uint8_t b47 = c5;
    std::uint64_t q =
        (static_cast<std::uint64_t>(static_cast<std::int64_t>(elem - F<char*>(g0, 0x68)) >> 3) *
         0xef7bdef7bdef7bdfull) /
        F<std::uint32_t>(g0, 0x38);
    std::uint32_t quot = static_cast<std::uint32_t>(q);
    char* g1 = *reinterpret_cast<char**>(cap[1]);
    std::uint64_t r =
        (static_cast<std::uint64_t>(static_cast<std::int64_t>(elem - F<char*>(g1, 0x68)) >> 3) *
         0xef7bdef7bdef7bdfull) %
        F<std::uint32_t>(g1, 0x38);
    std::uint32_t rem = static_cast<std::uint32_t>(r);
    if (F<void*>(inner, 0x30) == nullptr) sub_140b99cb0();
    using Inv = void (*)(void*, void*, void*, std::uint32_t*, std::uint32_t*, std::uint8_t*,
                         std::uint8_t*);
    F<Inv>(inner, 0x38)(result, inner + 0x20, elem, &rem, &quot, &b46, &b47);
    return result;
}

// 0x140339960: invoker forwarding element (+0x18 base, 0x20 stride) to the
// std::function at +0x200 of the first capture.
std::uint64_t ForwardElement_140339960(char** fn, const std::uint64_t* n) {
    char* a = fn[0];
    char* b = fn[1];
    char* e = F<char*>(b, 0x18) + (*n << 5);
    if (F<void*>(a, 0x210) == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, void*);
    return F<Inv>(a, 0x218)(a + 0x200, e);
}

namespace {

// Shared body of 0x1403399a0 and 0x140339c60 (identical machine code).
float FadeAlpha(char*** fn, const std::uint64_t* n) {
    char* e = static_cast<char*>(VecAt(**fn, *n));
    FnHolder tmp;
    tmp.f.storage[0] = nullptr;
    tmp.f.storage[1] = nullptr;
    tmp.f.mgr = GB_G(Manager, 0x140c2a198);  // 0x14032ce80
    tmp.f.inv = reinterpret_cast<void*>(&sub_140338c80);
    using Inv = std::uint32_t (*)(void*);
    float r;
    std::uint32_t v18 = F<std::uint32_t>(e, 0x18);
    if (v18 != 0) {
        std::uint32_t t = AppTime();
        std::uint8_t fl = F<std::uint8_t>(e, 0xd);
        if (v18 + 3000u < t) {
            F<std::uint32_t>(e, 0x18) = 0;
            F<std::uint8_t>(e, 0xd) = fl & 0xfe;
            r = 1.0f;
        } else if ((fl & 1) == 0) {
            r = 0.995f;
        } else {
            if (tmp.f.mgr == nullptr) sub_140b99cb0();
            std::uint32_t now = reinterpret_cast<Inv>(tmp.f.inv)(tmp.f.storage);
            float x = static_cast<float>(static_cast<std::int64_t>(
                          static_cast<std::uint32_t>(now - F<std::uint32_t>(e, 0x18)))) /
                      1000.0f;
            if (x > 1.0f)
                r = 0.0f;
            else
                r = 1.0f - x;
        }
    } else {
        std::uint32_t v14 = F<std::uint32_t>(e, 0x14);
        if (v14 == 0) {
            r = 1.0f;
        } else {
            float f = static_cast<float>(static_cast<std::int64_t>(v14)) + 630.0f;
            std::uint32_t t = AppTime();
            if (static_cast<float>(static_cast<std::int64_t>(t)) > f) {
                r = 1.0f;
            } else {
                if (tmp.f.mgr == nullptr) sub_140b99cb0();
                std::uint32_t n1 = reinterpret_cast<Inv>(tmp.f.inv)(tmp.f.storage);
                float a = static_cast<float>(static_cast<std::int64_t>(
                    static_cast<std::uint32_t>(n1 - F<std::uint32_t>(e, 0x14))));
                if (tmp.f.mgr == nullptr) sub_140b99cb0();
                std::uint32_t n2 = reinterpret_cast<Inv>(tmp.f.inv)(tmp.f.storage);
                float b = static_cast<float>(static_cast<std::int64_t>(
                    static_cast<std::uint32_t>(n2 - F<std::uint32_t>(e, 0x14))));
                r = sub_1401912c0(a / 630.0f, b / 630.0f);
            }
        }
    }
    return r;
}

// Shared body of 0x140339f20 / 0x14033a3f0: logs "<prefix><id>" through the
// logger at owner+0x8b8, then calls the captured std::function at +0xa0.
std::uint64_t DrawObjectForward(char** fn, const std::uint64_t* idx, float* first, float* second,
                                const char* prefix, std::uint64_t prefix_len, std::uint8_t flag) {
    char* cap = *fn;
    char* logger = F<char*>(*reinterpret_cast<char**>(cap), 0x8b8);
    if (logger != nullptr) {
        char* elem = static_cast<char*>(VecAt(F<void*>(cap, 8), *idx));
        std::uint32_t v = *reinterpret_cast<std::uint16_t*>(elem);
        std::uint64_t len;
        std::uint32_t pos = 0;
        if (v <= 9) {
            len = 1;
        } else if (v <= 0x63) {
            len = 2;
        } else if (v <= 0x3e7) {
            pos = 2;
            len = 3;
        } else {
            pos = 4 - (v < 0x2710 ? 1u : 0u);
            len = 5 - (v < 0x2710 ? 1u : 0u);
        }
        StrHolder s;
        sub_140ad2260(&s.s, len);
        static constexpr char kDigits[201] =
            "0001020304050607080910111213141516171819"
            "2021222324252627282930313233343536373839"
            "4041424344454647484950515253545556575859"
            "6061626364656667686970717273747576777879"
            "8081828384858687888990919293949596979899";
        char* p = s.s.p;
        if (len >= 3) {
            std::uint32_t old;
            do {
                std::uint32_t r2 = (v % 100u) * 2u;
                old = v;
                v /= 100u;
                p[pos] = kDigits[r2 + 1];
                p[pos - 1] = kDigits[r2];
                pos -= 2;
            } while (old > 0x270f);
        }
        if (v > 9) {
            p[0] = kDigits[2 * v];
            p[1] = kDigits[2 * v + 1];
        } else {
            p[0] = static_cast<char>(v + 0x30);
        }
        s.s.p[len] = 0;
        s.s.len = len;
        Str* src = static_cast<Str*>(sub_140acf670(&s.s, 0, 0, prefix, prefix_len));
        StrHolder t;
        if (src->p == src->buf) {
            std::uint64_t l = src->len;
            std::uint32_t cnt = static_cast<std::uint32_t>(l + 1) & 0x3f;
            for (std::uint32_t i = 0; i < cnt; ++i) t.s.buf[i] = src->buf[i];
        } else {
            t.s.p = src->p;
            t.s.cap = src->cap;
        }
        t.s.len = src->len;
        src->p = src->buf;
        src->buf[0] = 0;
        src->len = 0;
        sub_14015d8b0(logger, &t.s);
    }
    char* inner = F<char*>(cap, 0x10);
    char* elem = static_cast<char*>(VecAt(F<void*>(cap, 8), *idx));
    std::uint8_t fl = flag;
    float* pa = first;
    float* pb = second;
    if (F<void*>(inner, 0xb0) == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, void*, std::uint8_t*, float**, float**);
    return F<Inv>(inner, 0xb8)(inner + 0xa0, elem, &fl, &pa, &pb);
}

}  // namespace

// 0x1403399a0 / 0x140339c60: fade-alpha invokers (identical code).
float FadeAlpha_1403399a0(char*** fn, const std::uint64_t* n) { return FadeAlpha(fn, n); }
float FadeAlpha_140339c60(char*** fn, const std::uint64_t* n) { return FadeAlpha(fn, n); }

// 0x140339f20: "object:<id>" variant.
std::uint64_t DrawObjectForward_140339f20(char** fn, void* a2, void* a3, const float* a4, void* a5,
                                          const float* a6, void* a7, void* a8,
                                          const std::uint64_t* a9) {
    (void)a2;
    (void)a3;
    (void)a5;
    (void)a7;
    (void)a8;
    float v38 = *a4;
    float v3c = *a6;
    return DrawObjectForward(fn, a9, &v38, &v3c, GB_GP(const char, 0x140c2798a), 7, 0);
}

// 0x14033a3f0: "shadow-object:<id>" variant (y offset by -4).
std::uint64_t DrawShadowObjectForward_14033a3f0(char** fn, void* a2, void* a3, const float* a4,
                                                void* a5, const float* a6, void* a7, void* a8,
                                                const std::uint64_t* a9) {
    (void)a2;
    (void)a3;
    (void)a5;
    (void)a7;
    (void)a8;
    float v38 = *a6;
    float v3c = a4[1] - 4.0f;
    return DrawObjectForward(fn, a9, &v3c, &v38, GB_GP(const char, 0x140c27992), 14, 1);
}

// 0x14033a8d0 / 0x14033a8e0 / 0x14033a8f0 / 0x14033a900: sized deallocations.
void Deallocate3c0_14033a8d0(void* p) { sub_140af1ff0(p, 0x3c0); }
void Deallocate3c0_14033a8e0(void* p) { sub_140af1ff0(p, 0x3c0); }
void Deallocate4d8_14033a8f0(void* p) { sub_140af1ff0(p, 0x4d8); }
void Deallocate4d8_14033a900(void* p) { sub_140af1ff0(p, 0x4d8); }

// DrawWorldOriginalOrder lambda managers (heap-stored functors).
// 0x14033a910: {lambda(int,float,float,unsigned char,float,bool,unsigned,gt::DrawObjectView&,bool,bool)#1}
std::uint64_t DrawWorldOriginalOrder_DrawObjectLambda_Manager(void** d, void** s, std::int32_t op) {
    return HeapManager<0x18>(d, s, op, GB_GP(char, 0x140c2a168));
}
// 0x14033a9a0: {lambda(gt::WorldTileData&,bool,bool)#1}
std::uint64_t DrawWorldOriginalOrder_TileLambda_Manager(void** d, void** s, std::int32_t op) {
    return HeapManager<0x18>(d, s, op, GB_GP(char, 0x140c2a0f8));
}
// 0x14033aa30: {lambda(gt::DTAvatarRenderFields const&,bool)#1}
std::uint64_t DrawWorldOriginalOrder_AvatarLambda_Manager(void** d, void** s, std::int32_t op) {
    return HeapManager<0x20>(d, s, op, GB_GP(char, 0x140c2a0c8));
}
// 0x14033aac0: functor of 0x78 bytes (typeinfo pointer stored at 0x140d071c0).
std::uint64_t DrawWorldOriginalOrder_Manager78(void** d, void** s, std::int32_t op) {
    return HeapManager<0x78>(d, s, op, GB_G(void*, 0x140d071c0));
}
// 0x14033ab90: {lambda(gt::ShadowTileView&,unsigned)#1}
std::uint64_t DrawWorldOriginalOrder_ShadowTileLambda_Manager(void** d, void** s, std::int32_t op) {
    return HeapManager<0x30>(d, s, op, GB_GP(char, 0x140c2a028));
}
// 0x14033ac30: functor of 0x40 bytes (typeinfo pointer stored at 0x140d071d0).
std::uint64_t DrawWorldOriginalOrder_Manager40(void** d, void** s, std::int32_t op) {
    return HeapManager<0x40>(d, s, op, GB_G(void*, 0x140d071d0));
}
// 0x14033acd0: {lambda(std::array<float,4> const&,std::vector<gt::ShadowObjectView>&)#1}
std::uint64_t DrawWorldOriginalOrder_ShadowRectLambda_Manager(void** d, void** s, std::int32_t op) {
    return HeapManager<0x18>(d, s, op, GB_GP(char, 0x140c2a018));
}
// 0x14033ad60: {lambda(int,std::array<float,2>const&,std::array<float,2>const&,unsigned char,float,bool,unsigned,gt::ShadowObjectView*,bool,bool)#1}
std::uint64_t DrawWorldOriginalOrder_ShadowObjectLambda_Manager(void** d, void** s, std::int32_t op) {
    return HeapManager<0x18>(d, s, op, GB_GP(char, 0x140c2a008));
}

// 0x14033adf0: invoker: sub_1402c4840(*fn, u16 id, u8 flag).
std::uint64_t TileSheetInvoker_14033adf0(void** fn, const std::uint16_t* id, const std::uint8_t* b) {
    std::uint32_t i = *id;
    void* p = *fn;
    std::uint32_t f = *b;
    return sub_1402c4840(p, i, f);
}

// 0x14033ae00: invoker forwarding the string argument to sub_1405c20c0.
std::uint64_t FileExistsInvoker_14033ae00(void* fn, void* str) {
    (void)fn;
    return sub_1405c20c0(str);
}

namespace {
// Local parameter object built by 0x14033ae10 (destroyed by sub_14000dda0).
struct DrawParams {
    std::uint64_t head;  // +0x00 (u32 2, u32 1; bytes +5/+6 overwritten)
    Str s1;              // +0x08
    Str s2;              // +0x28
    Fn fn;               // +0x48
};
static_assert(offsetof(DrawParams, s1) == 0x08);
static_assert(offsetof(DrawParams, s2) == 0x28);
static_assert(offsetof(DrawParams, fn) == 0x48);
static_assert(sizeof(DrawParams) == 0x68);

struct DrawParamsGuard {
    DrawParams* o;
    bool active;
    ~DrawParamsGuard() {
        if (active) sub_14000dda0(o);
    }
};
}  // namespace

// 0x14033ae10: builds the parameter object and calls sub_1407926c0 (struct
// return through the hidden result pointer).
void* BuildAndCall_14033ae10(void* result, char** a2, void* a3) {
    DrawParams o;
    o.head = 0x100000002ull;
    o.s1.Init();
    o.s2.Init();
    o.fn.storage[0] = nullptr;
    o.fn.storage[1] = nullptr;
    o.fn.mgr = nullptr;
    o.fn.inv = nullptr;
    DrawParamsGuard guard{&o, true};

    Str tmp;
    sub_14030a6a0(&tmp);
    // inlined std::string move assignment o.s1 = std::move(tmp)
    if (tmp.p == tmp.buf) {
        std::uint64_t n = tmp.len;
        if (n != 0) {
            if (n == 1)
                o.s1.p[0] = tmp.buf[0];
            else
                std::memcpy(o.s1.p, tmp.buf, n);
        }
        o.s1.p[n] = 0;
        o.s1.len = n;
    } else if (o.s1.p == o.s1.buf) {
        o.s1.p = tmp.p;
        o.s1.len = tmp.len;
        o.s1.cap = tmp.cap;
        tmp.p = tmp.buf;
    } else {
        char* old = o.s1.p;
        std::uint64_t oldcap = o.s1.cap;
        o.s1.p = tmp.p;
        o.s1.len = tmp.len;
        o.s1.cap = tmp.cap;
        if (old != nullptr) {
            tmp.p = old;
            tmp.cap = oldcap;
        } else {
            tmp.p = tmp.buf;
        }
    }
    tmp.p[0] = 0;
    tmp.Free();

    sub_140ad2440(&o.s2, *a2 + 0x1a18);
    F<std::uint8_t>(&o, 6) = F<std::uint8_t>(sub_140008d50(), 0xe570);
    std::uint8_t b5 = F<std::uint8_t>(sub_14030d300(), 0x90);
    Fn old = o.fn;
    o.fn.storage[0] = nullptr;
    o.fn.storage[1] = nullptr;
    F<std::uint8_t>(&o, 5) = b5;
    o.fn.mgr = GB_G(Manager, 0x140c2a278);  // 0x140339000
    o.fn.inv = reinterpret_cast<void*>(&sub_14033ae00);
    if (old.mgr != nullptr) old.mgr(old.storage, old.storage, 3);

    sub_1407926c0(result, a3, &o);

    guard.active = false;
    if (o.fn.mgr != nullptr) o.fn.mgr(o.fn.storage, o.fn.storage, 3);
    o.s2.Free();
    o.s1.Free();
    return result;
}

// 0x14033b250: invoker: sub_1401d8ec0(*fn, a2) when *fn+0x1900 is set.
std::uint64_t Invoker_14033b250(char** fn, void* a2) {
    char* p = *fn;
    if (F<void*>(p, 0x1900) != nullptr) return sub_1401d8ec0(p, a2);
    return 0;
}

namespace {
std::uint64_t LoadTexture(char** fn, const char* name, std::uint64_t n, std::int32_t a,
                          std::int32_t b) {
    char* owner = *fn;
    std::uint64_t len = n;
    StrHolder s;
    s.s.p = sub_140ad2550(&s.s, &len, 0);
    s.s.cap = len;
    std::memcpy(s.s.p, name, n);
    s.s.p[len] = 0;
    s.s.len = len;
    return sub_140193e00(owner, &s.s, a, b);
}
}  // namespace

// 0x14033b270: loads "game/big_rainbow.rttex" (64, 50).
std::uint64_t LoadBigRainbow_14033b270(char** fn) {
    return LoadTexture(fn, "game/big_rainbow.rttex", 22, 0x40, 0x32);
}

// 0x14033b330: loads "game/chem_col.rttex" (8, 4).
std::uint64_t LoadChemCol_14033b330(char** fn) {
    return LoadTexture(fn, "game/chem_col.rttex", 19, 8, 4);
}

}  // namespace gt::world

GB_HOOK(0x140339670, gt::world::Const_140339670)
GB_HOOK(0x140339680, gt::world::VerifyWorldDrawOrder_Lambda1_Manager)
GB_HOOK(0x1403396b0, gt::world::VerifyWorldDrawOrder_SpawnLambda1_Manager)
GB_HOOK(0x1403396e0, gt::world::VerifyWorldDrawOrder_FloatLambda1_Manager)
GB_HOOK(0x140339710, gt::world::VerifyWorldDrawOrder_FloatLambda2_Manager)
GB_HOOK(0x140339740, gt::world::VerifyWorldDrawOrder_FloatLambda3_Manager)
GB_HOOK(0x140339770, gt::world::EmptyFunctorManager_140339770)
GB_HOOK(0x1403397b0, gt::world::VerifyWorldDrawOrder_StringLambda3_Manager)
GB_HOOK(0x140339820, gt::world::VerifyWorldDrawOrder_Lambda3_Manager)
GB_HOOK(0x140339860, gt::world::VectorAtOrNull_140339860)
GB_HOOK(0x140339890, gt::world::TileIndexForward_140339890)
GB_HOOK(0x140339960, gt::world::ForwardElement_140339960)
GB_HOOK(0x1403399a0, gt::world::FadeAlpha_1403399a0)
GB_HOOK(0x140339c60, gt::world::FadeAlpha_140339c60)
GB_HOOK(0x140339f20, gt::world::DrawObjectForward_140339f20)
GB_HOOK(0x14033a3f0, gt::world::DrawShadowObjectForward_14033a3f0)
GB_HOOK(0x14033a8d0, gt::world::Deallocate3c0_14033a8d0)
GB_HOOK(0x14033a8e0, gt::world::Deallocate3c0_14033a8e0)
GB_HOOK(0x14033a8f0, gt::world::Deallocate4d8_14033a8f0)
GB_HOOK(0x14033a900, gt::world::Deallocate4d8_14033a900)
GB_HOOK(0x14033a910, gt::world::DrawWorldOriginalOrder_DrawObjectLambda_Manager)
GB_HOOK(0x14033a9a0, gt::world::DrawWorldOriginalOrder_TileLambda_Manager)
GB_HOOK(0x14033aa30, gt::world::DrawWorldOriginalOrder_AvatarLambda_Manager)
GB_HOOK(0x14033aac0, gt::world::DrawWorldOriginalOrder_Manager78)
GB_HOOK(0x14033ab90, gt::world::DrawWorldOriginalOrder_ShadowTileLambda_Manager)
GB_HOOK(0x14033ac30, gt::world::DrawWorldOriginalOrder_Manager40)
GB_HOOK(0x14033acd0, gt::world::DrawWorldOriginalOrder_ShadowRectLambda_Manager)
GB_HOOK(0x14033ad60, gt::world::DrawWorldOriginalOrder_ShadowObjectLambda_Manager)
GB_HOOK(0x14033adf0, gt::world::TileSheetInvoker_14033adf0)
GB_HOOK(0x14033ae00, gt::world::FileExistsInvoker_14033ae00)
GB_HOOK(0x14033ae10, gt::world::BuildAndCall_14033ae10)
GB_HOOK(0x14033b250, gt::world::Invoker_14033b250)
GB_HOOK(0x14033b270, gt::world::LoadBigRainbow_14033b270)
GB_HOOK(0x14033b330, gt::world::LoadChemCol_14033b330)
