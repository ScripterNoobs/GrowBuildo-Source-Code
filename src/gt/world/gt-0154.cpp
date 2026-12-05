// Batch gt-0154 (index 153): std::function invokers / helpers at
// 0x140263d40..0x140266186 (text/chunks/14025a400.asm), mostly native world
// view / clothing particle / tile code.  Re-checked against out/cache/text.dis.
//
// Most functions are std::_Function_handler::_M_invoke bodies: the first
// argument is the functor storage (captured pointers), the remaining
// arguments are forwarded by reference.  Tail calls forward rax unchanged.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa9330(void* e, const char* what);                   // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* e);                                     // std::out_of_range::~out_of_range
void sub_140ac6080(void* e, const char* what);                   // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                     // std::invalid_argument::~invalid_argument
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a80(const char* what);               // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140acf650(void* s);                                     // std::string::~basic_string
char* sub_140aec260(char* n);                                    // _Rb_tree_increment
char* sub_140aec1b0(char* n);                                    // _Rb_tree_decrement
void sub_140aecde0(bool left, char* node, char* parent, char* header);  // _Rb_tree_insert_and_rebalance
void* sub_140af27e0(void* p, void* src_ti, void* dst_ti, std::int64_t hint);  // __dynamic_cast

// original code
std::uint64_t sub_1405c4ed0(std::uint32_t a, float b, float c, float d, float e, float f);
float sub_140821d50(std::uint32_t id, void* obj);
std::uint64_t sub_1401bcf40(void* a, std::uint32_t b);
std::uint64_t sub_140207cf0(void* a, void* b, void* c);
std::uint64_t sub_1401e2770(void* obj, float v, std::int32_t n);
void sub_140088ca0(void* a, void* b);
std::uint64_t sub_1401ce6b0(void* a, std::uint32_t b);
std::uint64_t sub_1401caa20(void* a, void* b);
void sub_1401cee90(void* res, void* b);
std::uint64_t sub_1401d0bb0(void* a);
std::uint64_t sub_14078ffa0(void* a, void* b);
std::uint64_t sub_140390180(void* a, std::uint64_t key);
std::uint64_t sub_14079bfb0(std::uint32_t a, std::uint32_t b, void* c, std::int32_t x, std::int32_t y);
void sub_1408275d0(std::uint32_t a, std::uint32_t b, void* c, void* d, void* fns);
void sub_1401fb680(void* a, void* b, void* fn);
std::uint64_t sub_14085a170(void* ev, std::uint32_t n);
std::uint64_t sub_1407a96d0(void* ev, void* obj);
std::uint64_t sub_1407a7ee0(void* b, std::int32_t slot, std::uint32_t bits);
std::uint64_t sub_1407a8530(void* b, std::int32_t state, float* pos, float f, std::int32_t z, void* ctx);
std::int32_t sub_1407a7e70(void* b, std::int32_t slot);
void sub_1407a7fa0(void* b);
char* sub_1407a9540(void* ev, void* obj);
char* sub_1407a9610(void* ev, std::int32_t id, void* obj);
std::int32_t sub_14073e870(void* p);
void* sub_1407e3b80(void* out, void* src);
std::uint64_t sub_14079ca10(void* rect, void* fn, void* a, void* ctx);
float acosf(float x);                                            // import thunk 0x1409e14b0
char* sub_140239960(void* a, void* b);
char* sub_1402450f0(void* tree, char* hint, void* keytuple);
char* sub_1402464e0(void* tree, char* hint, void* keytuple);
char* sub_1402428b0(void* tree, char* hint, void* keytuple);
std::uint64_t sub_140252400(void* vec, void* item);
void sub_14019cca0(void* ctx);
void sub_140b71b70(void* fns);
char* sub_140008d50();
void* sub_1406a4110(void* out, void* a, void* b, void* c);
void sub_1402420a0(void* n);
void sub_140241ef0(void* n);
void sub_140241d40(void* n);
std::uint64_t sub_1407988a0();
std::uint64_t sub_140268f40();
std::uint64_t sub_140265900();
std::uint64_t sub_140798330();
std::uint64_t sub_14024f8f0();
}

namespace gt::world {

namespace {
template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

using Manager = std::uint64_t (*)(void* dst, void* src, int op);
struct Fn {
    std::uint64_t store[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::map lower_bound on a header (node key at +0x20).
inline char* LowerBoundI32(char* hdr, std::int32_t key) {
    char* y = hdr;
    char* x = F<char*>(hdr, 0x08);
    while (x != nullptr) {
        if (!(F<std::int32_t>(x, 0x20) < key)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}
inline char* LowerBoundU32(char* hdr, std::uint32_t key) {
    char* y = hdr;
    char* x = F<char*>(hdr, 0x08);
    while (x != nullptr) {
        if (!(F<std::uint32_t>(x, 0x20) < key)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}
inline char* LowerBoundU64(char* hdr, std::uint64_t key) {
    char* y = hdr;
    char* x = F<char*>(hdr, 0x08);
    while (x != nullptr) {
        if (!(F<std::uint64_t>(x, 0x20) < key)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}

// Particle state byte: [b+0x160] if set, else b itself.
inline bool StateActive(char* b) {
    char* p = F<char*>(b, 0x160);
    if (p == nullptr) p = b;
    return *p != 0;
}

inline float FC(std::uint64_t va) { return GB_G(float, va); }
}  // namespace

// 0x140263d40 / 0x140263df0: invoker forwarding (*id, *f0..*f4) to 0x1405c4ed0.
std::uint64_t ForwardDraw5(void* /*functor*/, std::uint32_t* id, float* a, float* b, float* c, float* d,
                           float* e) {
    return sub_1405c4ed0(*id, *a, *b, *c, *d, *e);
}
std::uint64_t ForwardDraw5b(void* /*functor*/, std::uint32_t* id, float* a, float* b, float* c, float* d,
                            float* e) {
    return sub_1405c4ed0(*id, *a, *b, *c, *d, *e);
}

// 0x140263d80: counts the call (+0xfc), records the first four floats at +0x104,
// then forwards to 0x1405c4ed0.
std::uint64_t CountedDraw5(char** functor, std::uint32_t* id, float* a, float* b, float* c, float* d,
                           float* e) {
    char* obj = *functor;
    std::uint32_t i = *id;
    float fa = *a, fb = *b, fc = *c, fd = *d, fe = *e;
    F<std::int32_t>(obj, 0xfc) += 1;
    F<float>(obj, 0x104) = fa;
    F<float>(obj, 0x108) = fb;
    F<float>(obj, 0x10c) = fc;
    F<float>(obj, 0x110) = fd;
    return sub_1405c4ed0(i, fa, fb, fc, fd, fe);
}

// 0x140263e30: actors.at(ev->id)->value_12b8 (map at owner+0x1b18).
void* ActorAtField12b8(char** functor, char* ev) {
    char* obj = *functor;
    char* hdr = obj + 0x1b18;
    if (F<char*>(obj, 0x1b20) != nullptr) {
        std::int32_t key = F<std::int32_t>(ev, 0x20);
        char* y = LowerBoundI32(hdr, key);
        if (hdr != y && !(key < F<std::int32_t>(y, 0x20))) {
            return F<void*>(F<char*>(y, 0x28), 0x12b8);
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140c01988));  // "map::at"
}

// 0x140263eb0: (*(owner+0x1900))->map_448.at(*key).
void* MapAt448(char** functor, std::uint64_t* key) {
    char* d = F<char*>(*functor, 0x1900);
    char* hdr = d + 0x448;
    if (F<char*>(d, 0x450) != nullptr) {
        std::uint64_t k = *key;
        char* y = LowerBoundU64(hdr, k);
        if (y != hdr && !(k < F<std::uint64_t>(y, 0x20))) return F<void*>(y, 0x28);
    }
    sub_140b99a80(GB_GP(const char, 0x140c01988));  // "map::at"
}

// 0x140263f30: avatar particle actor lookup returning {id, 0, actor_12b8}.
struct ActorRef {
    std::int32_t id;
    std::int32_t zero;
    void* p;
};
ActorRef* AvatarParticleActor(ActorRef* res, void*** functor, char* ev) {
    void** cap = *functor;
    char* obj = static_cast<char*>(cap[0]);
    char* hdr = obj + 0x1b18;
    std::int32_t key = 0;
    bool found = false;
    char* y = nullptr;
    if (F<char*>(obj, 0x1b20) != nullptr) {
        key = F<std::int32_t>(ev, 0x50);
        y = LowerBoundI32(hdr, key);
        found = hdr != y && !(key < F<std::int32_t>(y, 0x20));
    }
    if (!found) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa9330(e, GB_GP(const char, 0x140c01990));  // "native avatar particle actor unavailable"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
    }
    char* actor = F<char*>(y, 0x28);
    char* c3 = static_cast<char*>(cap[3]);
    *static_cast<char**>(cap[1]) = actor;
    char* hdr2 = c3 + 0x148;
    if (F<char*>(c3, 0x150) == nullptr) sub_140b99a80(GB_GP(const char, 0x140c01988));
    void** out2 = static_cast<void**>(cap[2]);
    char* y2 = LowerBoundI32(hdr2, key);
    if (y2 == hdr2 || key < F<std::int32_t>(y2, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c01988));
    std::int32_t id = F<std::int32_t>(actor, 0x15c8);
    res->zero = 0;
    *out2 = y2 + 0x28;
    res->id = id;
    res->p = F<void*>(actor, 0x12b8);
    return res;
}

// 0x140264090: forwards to a wrapped std::function<int(x, int, int, int, int)>
// and counts calls for "audio/lb_sfx2.wav".
std::uint64_t SoundPlayCounted(void*** functor, void* a2, std::uint32_t* a3, std::int32_t* a4,
                               std::int32_t* a5, std::uint32_t* a6) {
    void** cap = *functor;
    std::int32_t v4 = *a4;
    std::uint32_t v3 = *a3;
    std::uint32_t v6 = *a6;
    std::int32_t v5 = *a5;
    Fn* f = *static_cast<Fn**>(cap[0]);
    std::uint32_t l3 = v3;
    std::int32_t l4 = v4;
    std::int32_t l5 = v5;
    std::uint32_t l6 = v6;
    if (f->mgr == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, void*, void*, void*, void*, void*);
    std::uint64_t r = reinterpret_cast<Inv>(f->inv)(f, a2, &l3, &l4, &l5, &l6);
    char* s = static_cast<char*>(cap[1]);
    if (F<std::uint64_t>(s, 0x8) == 0x11) {
        char* p = F<char*>(s, 0);
        if (((F<std::uint64_t>(p, 0) ^ 0x626c2f6f69647561ull) | (F<std::uint64_t>(p, 8) ^ 0x61772e327866735full)) ==
                0 &&
            F<std::uint8_t>(p, 0x10) == 0x76) {
            char* o = static_cast<char*>(cap[2]);
            F<std::int32_t>(o, 0x1a40) += 1;
            F<std::int32_t>(o, 0x1a44) = static_cast<std::int32_t>(r);
        }
    }
    return r;
}

namespace {
struct LStr {
    char* p;
    std::uint64_t len;
    std::uint64_t buf[2];
};
struct LStrGuard {
    LStr* s;
    ~LStrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};
}  // namespace

// 0x140264150: returns true when lookup(get(), "PauseMenu") yields null.
std::uint64_t PauseMenuAbsent(char** functor) {
    char* fns = *functor;
    if (F<void*>(fns, 0x10) == nullptr) sub_140b99cb0();
    using Get = std::uint64_t (*)(void*);
    std::uint64_t v = reinterpret_cast<Get>(F<void*>(fns, 0x18))(fns);
    LStr s;
    s.p = reinterpret_cast<char*>(s.buf);
    std::memcpy(s.buf, "PauseMenu", 10);
    s.len = 9;
    std::uint64_t arg = v;
    LStrGuard g{&s};
    if (F<void*>(fns, 0x30) == nullptr) sub_140b99cb0();
    using Find = std::uint64_t (*)(void*, void*, void*);
    std::uint64_t r = reinterpret_cast<Find>(F<void*>(fns, 0x38))(fns + 0x20, &arg, &s);
    g.s = nullptr;
    if (s.p != reinterpret_cast<char*>(s.buf)) sub_140af1ff0(s.p, s.buf[0] + 1);
    return r == 0 ? 1 : 0;
}

// 0x140264200: SDK door values: lazily initialises the two observed values and
// applies them through 0x1401e2770.
std::uint64_t ApplySdkDoorValues(void** functor, void* /*a2*/, void* values) {
    char* v = static_cast<char*>(
        sub_140af27e0(values, GB_G(void*, 0x140d06890), GB_G(void*, 0x140d06870), 0));
    if (v == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c019cb));  // "door values are not SDK owned"
    std::int32_t n = F<std::int32_t>(v, 0x50);
    if (n == 0) {
        char* cb = F<char*>(v, 0x90);
        F<std::int32_t>(v, 0x50) = 5;
        F<std::int32_t>(v, 0x60) = 0;
        if (cb != nullptr) {
            sub_140088ca0(F<void*>(cb, 0x8), v + 0x50);
            n = F<std::int32_t>(v, 0x60);
        }
    } else {
        n = F<std::int32_t>(v, 0x60);
    }
    void* obj = functor[1];
    *static_cast<std::int32_t*>(functor[0]) = n;
    if (F<std::int32_t>(v, 0x8) != 0) return sub_1401e2770(obj, F<float>(v, 0x18), n);
    char* cb2 = F<char*>(v, 0x48);
    F<std::int32_t>(v, 0x8) = 1;
    F<std::int32_t>(v, 0x18) = 0;
    if (cb2 != nullptr) sub_140088ca0(F<void*>(cb2, 0x8), v + 0x8);
    return sub_1401e2770(obj, F<float>(v, 0x18), n);
}

// 0x140264340
float ForwardWord821d50(void** functor, void* /*a2*/, std::uint16_t* id) {
    return sub_140821d50(*id, *functor);
}

// 0x140264350
std::uint64_t ForwardDword1bcf40(void* functor, std::uint32_t* v) { return sub_1401bcf40(functor, *v); }

// 0x140264360: per-id statistics counters.
void CountEventStats(char** functor, std::uint32_t* idp, void* /*a3*/, void* /*a4*/, float* valp) {
    std::uint32_t id = *idp;
    float val = *valp;
    char* obj = *functor;
    bool skip_range = false;
    if (F<std::uint8_t>(obj, 0x848) != 0) {
        std::uint32_t key = id;
        char* hdr = obj + 0x1298;
        char* y = LowerBoundU32(hdr, id);
        if (y == hdr || id < F<std::uint32_t>(y, 0x20)) {
            std::uint32_t* kp = &key;
            y = sub_1402450f0(obj + 0x1290, y, &kp);
            obj = *functor;
        }
        F<std::int32_t>(y, 0x24) += 1;
        if (F<std::int32_t>(obj, 0x1380) >= 0) {
            if (id == 0x2b) {
                char* c = sub_140239960(obj + 0x1388, obj + 0x1380);
                F<std::int32_t>(c, 0x4) += 1;
                obj = *functor;
                skip_range = true;
            } else if (id == 2) {
                char* c = sub_140239960(obj + 0x1388, obj + 0x1380);
                F<std::int32_t>(c, 0x8) += 1;
                obj = *functor;
                skip_range = true;
            }
        }
    }
    if (!skip_range) {
        if (F<std::uint8_t>(obj, 0x13c0) != 0 && id == 0x35) {
            if (FC(0x140c061c4) > val || val > FC(0x140c061c8)) F<std::int32_t>(obj, 0x13bc) += 1;
        }
    }
    if (F<std::uint8_t>(obj, 0x850) != 0) {
        std::uint32_t key = id;
        char* hdr = obj + 0x860;
        char* y = LowerBoundU32(hdr, id);
        if (y == hdr || id < F<std::uint32_t>(y, 0x20)) {
            std::uint32_t* kp = &key;
            y = sub_1402450f0(obj + 0x858, y, &kp);
        }
        F<std::int32_t>(y, 0x24) += 1;
    }
}

// 0x1402645b0
std::uint64_t Forward207cf0(void** functor, void* a2) { return sub_140207cf0(functor[0], functor[1], a2); }

namespace {
// Local clothing query context (0xb8 bytes): std::function + three maps + owner.
struct ClothCtx {
    Fn fn;                    // +0x00
    std::uint64_t m1[6];      // +0x20 map (node 0x38)
    std::uint64_t m2[6];      // +0x50 map (node 0x30)
    std::uint64_t m3[6];      // +0x80 map (node 0x30)
    void* owner;              // +0xb0
};
static_assert(sizeof(ClothCtx) == 0xb8);
inline void MapInit(std::uint64_t* m) {
    m[0] = 0;
    F<std::int32_t>(m, 0x8) = 0;
    m[2] = 0;
    m[3] = reinterpret_cast<std::uint64_t>(m + 1);
    m[4] = reinterpret_cast<std::uint64_t>(m + 1);
    m[5] = 0;
}
struct CtxGuard {
    ClothCtx* c;
    ~CtxGuard() {
        if (c != nullptr) sub_14019cca0(c);
    }
};
struct FnGuard {
    Fn* f;
    ~FnGuard() {
        if (f != nullptr && f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

inline std::uint32_t ActorKey(char* actor) {
    char* d = F<char*>(actor, 0x1470);
    char* e = F<char*>(d, 0x1200);
    if (e == nullptr) e = d;
    return static_cast<std::uint32_t>(F<std::uint16_t>(e, 0x111c)) |
           (static_cast<std::uint32_t>(F<std::uint8_t>(e, 0x111e)) << 16) |
           (static_cast<std::uint32_t>(F<std::uint8_t>(e, 0x111f)) << 24);
}
}  // namespace

// 0x1402645c0: native clothing query for the actor whose id equals *idp.
std::uint64_t ClothingQuery(void*** functor, std::int32_t* idp) {
    void** cap = *functor;
    std::int32_t key = *idp;
    ClothCtx ctx;
    ctx.fn.store[0] = 0;
    ctx.fn.store[1] = 0;
    ctx.fn.mgr = nullptr;
    ctx.fn.inv = nullptr;
    MapInit(ctx.m1);
    MapInit(ctx.m2);
    MapInit(ctx.m3);
    ctx.owner = nullptr;
    Fn tmp{};
    CtxGuard cg{&ctx};
    Fn* src = static_cast<Fn*>(cap[0]);
    if (src->mgr != nullptr) {
        src->mgr(&tmp, src, 2);
        Manager smgr = src->mgr;
        void* sinv = src->inv;
        std::uint64_t s0 = tmp.store[0], s1 = tmp.store[1];
        tmp.mgr = ctx.fn.mgr;
        tmp.inv = ctx.fn.inv;
        tmp.store[0] = ctx.fn.store[0];
        tmp.store[1] = ctx.fn.store[1];
        ctx.fn.store[0] = s0;
        ctx.fn.store[1] = s1;
        ctx.fn.mgr = smgr;
        ctx.fn.inv = sinv;
        if (tmp.mgr != nullptr) tmp.mgr(&tmp, &tmp, 3);
    } else {
        ctx.fn.mgr = nullptr;
        ctx.fn.inv = nullptr;
        ctx.fn.store[0] = tmp.store[0];
        ctx.fn.store[1] = tmp.store[1];
    }
    char* c1 = static_cast<char*>(cap[1]);
    char* end1 = c1 + 0x148;
    char* m1hdr = reinterpret_cast<char*>(ctx.m1 + 1);
    for (char* n = F<char*>(c1, 0x158); n != end1; n = sub_140aec260(n)) {
        char* c2 = static_cast<char*>(cap[2]);
        if (F<char*>(c2, 0x1b20) == nullptr) break;
        char* hdr = c2 + 0x1b18;
        std::int32_t k = F<std::int32_t>(n, 0x20);
        char* y = LowerBoundI32(hdr, k);
        if (hdr == y || k < F<std::int32_t>(y, 0x20)) continue;
        char* a = F<char*>(F<char*>(y, 0x28), 0x12b8);
        if (a == nullptr) continue;
        std::uint8_t b20a = F<std::uint8_t>(a, 0x20a);
        std::uint16_t w208 = F<std::uint16_t>(a, 0x208);
        std::uint8_t b1b8 = F<std::uint8_t>(a, 0x1b8);
        std::int32_t d1ac = F<std::int32_t>(a, 0x1ac);
        std::uint64_t vkey = reinterpret_cast<std::uint64_t>(n + 0x28);
        char* z = LowerBoundU64(m1hdr, vkey);
        if (z == m1hdr || vkey < F<std::uint64_t>(z, 0x20)) {
            std::uint64_t* kp = &vkey;
            z = sub_1402428b0(ctx.m1, z, &kp);
        }
        F<std::int32_t>(z, 0x2c) = d1ac;
        F<std::uint16_t>(z, 0x28) = w208;
        F<std::uint8_t>(z, 0x2a) = b20a;
        F<std::uint8_t>(z, 0x2b) = b1b8;
        F<char*>(z, 0x30) = c1;
        c1 = static_cast<char*>(cap[1]);
    }
    ctx.owner = c1;
    char* obj = *static_cast<char**>(cap[3]);
    char* hdr = obj + 0x1b18;
    char* it = F<char*>(obj, 0x1b28);
    char* actor = nullptr;
    for (;;) {
        if (it == hdr) {
            void* e = sub_140af2120(0x10);
            {
                ExcGuard g{e};
                sub_140aa9330(e, GB_GP(const char, 0x140c019f0));  // "native clothing actor unavailable"
                g.e = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
        }
        actor = F<char*>(it, 0x28);
        if (static_cast<std::uint32_t>(key) == ActorKey(actor)) break;
        it = sub_140aec260(it);
    }
    void* p12b8 = F<void*>(actor, 0x12b8);
    char* c0 = static_cast<char*>(cap[0]);
    Fn fb;
    fb.store[1] = 0;
    fb.store[0] = reinterpret_cast<std::uint64_t>(p12b8);
    fb.mgr = GB_G(Manager, 0x140c061b0);
    fb.inv = reinterpret_cast<void*>(&sub_1407988a0);
    FnGuard fg{&fb};
    std::uint64_t rect[2];
    sub_1407e3b80(rect, p12b8);
    std::uint64_t r = sub_14079ca10(rect, &fb, c0 + 0x20, &ctx);
    fg.f = nullptr;
    cg.c = nullptr;
    if (fb.mgr != nullptr) fb.mgr(&fb, &fb, 3);
    for (char* x = reinterpret_cast<char*>(ctx.m3[2]); x != nullptr;) {
        sub_1402420a0(F<void*>(x, 0x18));
        char* l = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = l;
    }
    for (char* x = reinterpret_cast<char*>(ctx.m2[2]); x != nullptr;) {
        sub_140241ef0(F<void*>(x, 0x18));
        char* l = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = l;
    }
    for (char* x = reinterpret_cast<char*>(ctx.m1[2]); x != nullptr;) {
        sub_140241d40(F<void*>(x, 0x18));
        char* l = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x38);
        x = l;
    }
    if (ctx.fn.mgr != nullptr) ctx.fn.mgr(&ctx.fn, &ctx.fn, 3);
    return r;
}

// 0x140264b30: clothing callback for the owner's raw actor.
std::uint64_t ClothingCallbackRawOwner(char** functor, std::int32_t* id, void* a3) {
    char* obj = *functor;
    if (*id != F<std::int32_t>(obj, 0x15c8)) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa9330(e, GB_GP(const char, 0x140c01a18));  // "native clothing callback raw owner unavailable"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
    }
    return sub_14078ffa0(a3, F<void*>(obj, 0x1470));
}

namespace {
inline void PosSum(float* out, char* a, bool bc_first) {
    if (bc_first) {
        out[0] = F<float>(a, 0xbc) + F<float>(a, 0xc4);
        out[1] = F<float>(a, 0xc0) + F<float>(a, 0xc8);
    } else {
        out[0] = F<float>(a, 0xc4) + F<float>(a, 0xbc);
        out[1] = F<float>(a, 0xc8) + F<float>(a, 0xc0);
    }
}
using Inv1 = char* (*)(void*);
}  // namespace

// 0x140264ba0: clothing particle event dispatcher.
std::uint64_t ClothingParticleEvent(char** functor, std::uint32_t* ev) {
    std::uint32_t code = *ev;
    char* obj = *functor;
    float pos[2];
    if (code == 0x51cabc || code == 0x51ca28) {
        std::int32_t kind;
        std::int32_t id;
        char* a;
        if (code == 0x51cabc) {
            kind = 2;
            a = sub_1407a9540(ev, obj);
            id = 0x83c;
        } else {
            if (F<void*>(obj, 0x70) == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140c01a48));  // "Clothing particle App unavailable"
            char* app = reinterpret_cast<Inv1>(F<void*>(obj, 0x78))(obj + 0x60);
            if (F<std::int32_t>(app, 0x8) <= 0x20) return reinterpret_cast<std::uint64_t>(app);
            kind = 1;
            a = sub_1407a9540(ev, obj);
            id = 0xaf4;
        }
        char* b = sub_1407a9610(ev, id, obj);
        std::uint32_t flags = F<std::uint32_t>(a, 0xd4);
        if (StateActive(b)) {
            if ((flags & 0x10000) == 0) return reinterpret_cast<std::uint64_t>(b);
            return sub_1407a96d0(ev, obj);
        }
        if ((flags & 0x10000) != 0) return reinterpret_cast<std::uint64_t>(b);
        PosSum(pos, a, true);
        return sub_1407a8530(b, kind == 1 ? 0x1a : 0xf, pos, 0.0f, 0, obj + 0xa0);
    }
    if (code == 0x51c994) {
        if (F<void*>(obj, 0x70) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140c01a48));  // "Clothing particle App unavailable"
        char* app = reinterpret_cast<Inv1>(F<void*>(obj, 0x78))(obj + 0x60);
        if (F<std::int32_t>(app, 0x8) <= 0x20) return reinterpret_cast<std::uint64_t>(app);
        char* a = sub_1407a9540(ev, obj);
        char* b = sub_1407a9610(ev, 0x170, obj);
        if ((F<std::uint8_t>(a, 0xd6) & 1) != 0) {
            if (!StateActive(b)) return reinterpret_cast<std::uint64_t>(b);
            return sub_1407a96d0(ev, obj);
        }
        std::int32_t st;
        if (F<float>(a, 0xcc) == 0.0f && F<float>(a, 0xd0) == 0.0f) {
            st = 0x18;
        } else {
            if (F<void*>(obj, 0x90) == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140c01a70));  // "Clothing particle GameLogic unavailable"
            char* gl = reinterpret_cast<Inv1>(F<void*>(obj, 0x98))(obj + 0x80);
            st = F<std::int32_t>(gl, 0) == 8 ? 0x1f : 0x19;
        }
        char* b1 = sub_1407a9610(ev, 0x170, obj);
        if (StateActive(b1)) {
            std::int32_t cur = sub_1407a7e70(b1, 0x60);
            if (cur == st) return static_cast<std::uint32_t>(cur);
        }
        sub_1407a7fa0(b1);
        char* b2 = sub_1407a9610(ev, 0x170, obj);
        char* a2 = sub_1407a9540(ev, obj);
        PosSum(pos, a2, false);
        std::uint64_t r = sub_1407a8530(b2, st, pos, 0.0f, 0, obj + 0xa0);
        if (st == 0x18) return r;
        char* a3 = sub_1407a9540(ev, obj);
        char* b3 = sub_1407a9610(ev, 0x170, obj);
        std::uint32_t bits = F<std::uint8_t>(a3, 0x13a) == 0 ? 0x42b40000u : 0x43870000u;
        return sub_1407a7ee0(b3, 0x14, bits);
    }
    if (code == 0x51d2d4) {
        char* a = sub_1407a9540(ev, obj);
        char* b = sub_1407a9610(ev, 0x83c, obj);
        if (F<std::uint8_t>(a, 0x120) == 0 && F<float>(a, 0xd0) > 0.0f &&
            (F<std::uint8_t>(a, 0x13b) != 0 || F<float>(a, 0x168) > 0.0f)) {
            bool skip = false;
            if (StateActive(b)) skip = sub_1407a7e70(b, 0x60) == 0x21;
            if (!skip) {
                PosSum(pos, a, true);
                sub_1407a8530(b, 0x21, pos, 0.0f, 0, obj + 0xa0);
                char* b2 = sub_1407a9610(ev, 0x83c, obj);
                sub_1407a7ee0(b2, 0xc, 0);
                sub_1407a7ee0(b2, 0x10, 0xc1100000u);
                a = sub_1407a9540(ev, obj);
            }
        } else {
            if (StateActive(b)) {
                if (sub_1407a7e70(b, 0x60) == 0x21) {
                    sub_1407a96d0(ev, obj);
                    a = sub_1407a9540(ev, obj);
                }
            }
        }
        if (F<std::uint8_t>(a, 0x138) != 4) return 0;
        if (F<std::int32_t>(a, 0x15c) != 0x4f) return 0;
        char* b3 = sub_1407a9610(ev, 0x6e0, obj);
        if (StateActive(b3)) {
            std::int32_t cur = sub_1407a7e70(b3, 0x60);
            if (cur == 0x22) return static_cast<std::uint32_t>(cur);
        }
        float half = FC(0x140c061d4);
        float cx = (F<float>(a, 0x13c) + F<float>(a, 0x144)) * half;
        float cy = (F<float>(a, 0x140) + F<float>(a, 0x148)) * half;
        pos[1] = cy;
        char* a2 = sub_1407a9540(ev, obj);
        float off = F<std::uint8_t>(a2, 0x13a) != 0 ? FC(0x140c061cc) : FC(0x140c061d0);
        float px = off + cx;
        pos[0] = px;
        char* b4 = sub_1407a9610(ev, 0x6e0, obj);
        sub_1407a8530(b4, 0x22, pos, 0.0f, 0, obj + 0xa0);
        char* a3 = sub_1407a9540(ev, obj);
        char* b5 = sub_1407a9610(ev, 0x6e0, obj);
        sub_1407a7ee0(b5, 0x50, F<std::uint32_t>(a3, 0x160));
        sub_1407a7ee0(b5, 0x54, F<std::uint32_t>(a3, 0x164));
        float dy = F<float>(a3, 0x164) - cy;
        float dx = F<float>(a3, 0x160) - px;
        float len = __builtin_sqrtf(dx * dx + dy * dy);
        float ang = acosf((dy * 0.0f + dx) / len);
        ang = ang * FC(0x140c061d8) / FC(0x140c061dc);
        char* b6 = sub_1407a9610(ev, 0x6e0, obj);
        float cross = dx * 0.0f + dy;
        std::uint32_t abits = __builtin_bit_cast(std::uint32_t, ang);
        std::uint32_t mask = cross < 0.0f ? 0xffffffffu : 0u;
        std::uint32_t bits = ((abits ^ GB_G(std::uint32_t, 0x140c061e0)) & mask) | (~mask & abits);
        return sub_1407a7ee0(b6, 0x14, bits);
    }
    if (code == 0x51d5b8) {
        char* a = sub_1407a9540(ev, obj);
        if (F<void*>(obj, 0x140) != nullptr) {
            std::int32_t v = sub_14073e870(reinterpret_cast<char*>(ev) + 8);
            reinterpret_cast<void (*)(void*)>(F<void*>(obj, 0x148))(obj + 0x130);
            if (F<void*>(obj, 0x120) != nullptr) {
                std::int32_t lv = v;
                reinterpret_cast<void (*)(void*, void*)>(F<void*>(obj, 0x128))(obj + 0x110, &lv);
            }
        }
        float vy = F<float>(a, 0xd0);
        float vx = F<float>(a, 0xcc);
        float speed = __builtin_sqrtf(vx * vx + vy * vy);
        if (speed > 0.0f) {
            if (F<void*>(obj, 0x90) == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140c01a70));  // "Clothing particle GameLogic unavailable"
            char* gl = reinterpret_cast<Inv1>(F<void*>(obj, 0x98))(obj + 0x80);
            std::int32_t st = (F<std::int32_t>(gl, 0) == 9 ? 1 : 0) + 0x28;
            char* b = sub_1407a9610(ev, 0x14, obj);
            if (StateActive(b)) {
                std::int32_t cur = sub_1407a7e70(b, 0x60);
                if (cur == st) return static_cast<std::uint32_t>(cur);
            }
            char* a2 = sub_1407a9540(ev, obj);
            PosSum(pos, a2, false);
            return sub_1407a8530(b, st, pos, 0.0f, 0, obj + 0xa0);
        }
        char* b = sub_1407a9610(ev, 0x14, obj);
        if (!StateActive(b)) return reinterpret_cast<std::uint64_t>(b);
        std::uint32_t cur = static_cast<std::uint32_t>(sub_1407a7e70(b, 0x60)) & 0xfffffffeu;
        if (cur != 0x28) return cur;
        return sub_1407a96d0(ev, obj);
    }
    return sub_14085a170(ev, 0x78);
}

// 0x140265500: tile index under the clothing actor whose id equals *idp
// ("GetTileWeAreOver").
std::uint64_t ClothingTileWeAreOver(void*** functor, std::int32_t* idp) {
    std::uint32_t key = static_cast<std::uint32_t>(*idp);
    char* obj = static_cast<char*>(*functor[0]);
    char* hdr = obj + 0x1b18;
    char* it = F<char*>(obj, 0x1b28);
    char* actor;
    for (;;) {
        if (it == hdr) ThrowOutOfRange(GB_GP(const char, 0x140c019f0));  // "native clothing actor unavailable"
        actor = F<char*>(it, 0x28);
        if (key == ActorKey(actor)) break;
        it = sub_140aec260(it);
    }
    char* holder = static_cast<char*>(reinterpret_cast<void**>(functor)[1]);
    float rect[4];
    sub_1407e3b80(rect, F<void*>(actor, 0x12b8));
    float x0 = rect[0], y0 = rect[1], x1 = rect[2], y1 = rect[3];
    if (F<void*>(holder, 0x30) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140c01a98));  // "GetTileWeAreOver map owner unavailable"
    char* m = reinterpret_cast<Inv1>(F<void*>(holder, 0x38))(holder + 0x20);
    float half = FC(0x140c061d4);
    float cx = (x1 - x0) * half + x0;
    if (0.0f > cx) return 0;
    float cy = (y1 - y0) * half + y0;
    if (0.0f > cy) return 0;
    float scale = FC(0x140c061f0);
    float lim = FC(0x140c061bc);
    std::uint32_t a0 = F<std::uint32_t>(m, 0);
    std::uint32_t a1 = F<std::uint32_t>(m, 4);
    void* a2 = F<void*>(m, 8);
    float fx = cx * scale;
    std::int32_t ix = 0;
    if (!__builtin_isnan(fx)) {
        ix = 0x7fffffff;
        if (!(fx >= lim)) ix = static_cast<std::int32_t>(fx);
    }
    float fy = cy * scale;
    std::int32_t iy = 0;
    if (!__builtin_isnan(fy)) {
        iy = 0x7fffffff;
        if (!(fy >= lim)) iy = static_cast<std::int32_t>(fy);
    }
    return sub_14079bfb0(a0, a1, a2, ix, iy);
}

// 0x1402656f0: net id -> local index (own list first, then the cached map).
std::uint64_t NetIdToIndex(char** functor, std::uint64_t key) {
    char* obj = functor[0];
    char* end = obj + 0x15a0;
    for (char* n = F<char*>(obj, 0x15b0); n != end; n = sub_140aec260(n)) {
        if (F<std::uint64_t>(n, 0x28) == key)
            return static_cast<std::uint32_t>(F<std::int32_t>(n, 0x20) + F<std::int32_t>(obj, 0x15c8));
    }
    char* o = functor[1];
    char* hdr = o + 0xca0;
    if (F<char*>(o, 0xca8) != nullptr) {
        char* y = LowerBoundU64(hdr, key);
        if (y != hdr && !(key < F<std::uint64_t>(y, 0x20))) return F<std::uint32_t>(y, 0x28);
    }
    return sub_140390180(o, key);
}

// 0x1402657d0: rebuilds index -> net id map entries.
void RebuildIndexMap(void*** functor) {
    void** cap = *functor;
    char* src = static_cast<char*>(cap[0]);
    char* end = src + 0x8;
    std::uint32_t local;
    for (char* n = F<char*>(src, 0x18); n != end; n = sub_140aec260(n)) {
        char* o = static_cast<char*>(cap[1]);
        std::uint64_t k = F<std::uint64_t>(n, 0x28);
        std::uint32_t idx;
        char* hdr = o + 0xca0;
        char* y = hdr;
        bool found = false;
        if (F<char*>(o, 0xca8) != nullptr) {
            y = LowerBoundU64(hdr, k);
            found = y != hdr && !(k < F<std::uint64_t>(y, 0x20));
        }
        if (found) {
            idx = F<std::uint32_t>(y, 0x28);
        } else {
            idx = static_cast<std::uint32_t>(sub_140390180(o, k));
            k = F<std::uint64_t>(n, 0x28);
        }
        char* t = static_cast<char*>(cap[2]);
        local = idx;
        char* h2 = t + 0x340;
        char* z = LowerBoundU32(h2, idx);
        if (h2 == z || idx < F<std::uint32_t>(z, 0x20)) {
            std::uint32_t* kp = &local;
            z = sub_1402464e0(t + 0x338, z, &kp);
        }
        F<std::uint64_t>(z, 0x28) = k;
    }
}

// 0x140265900: vector<64-byte record>::push_back at owner+0x19e8.
std::uint64_t PushTileEffect(char** functor, const void* rec) {
    char* obj = *functor;
    std::uint64_t tmp[8];
    std::memcpy(tmp, rec, 0x40);
    char* e = F<char*>(obj, 0x19f0);
    if (e == F<char*>(obj, 0x19f8)) return sub_140252400(obj + 0x19e8, tmp);
    std::memcpy(e, tmp, 0x40);
    e += 0x40;
    F<char*>(obj, 0x19f0) = e;
    return reinterpret_cast<std::uint64_t>(e);
}

namespace {
struct Fns3 {
    Fn f[3];
};
struct Fns3Guard {
    Fns3* p;
    ~Fns3Guard() {
        if (p != nullptr) sub_140b71b70(p);
    }
};
}  // namespace

// 0x140265980: tile-create effect: builds the three callbacks and calls 0x1408275d0.
void TileCreateEffect(void** functor, char** owner_vec, std::uint32_t* a3, std::uint32_t* a4, void* a5,
                      void* a6) {
    char* obj = static_cast<char*>(functor[0]);
    std::uint32_t v4 = *a4;
    std::uint32_t v3 = *a3;
    if (obj + 0x19e8 != *owner_vec) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa5ba0(e, GB_GP(const char, 0x140c01ac0));  // "tile-create effect owner unavailable"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    Fn* src = static_cast<Fn*>(functor[1]);
    Fns3 s;
    s.f[1].mgr = nullptr;
    s.f[1].inv = nullptr;
    s.f[2].mgr = nullptr;
    s.f[2].inv = nullptr;
    s.f[1].store[0] = 0;
    s.f[1].store[1] = 0;
    s.f[2].store[0] = 0;
    s.f[2].store[1] = 0;
    s.f[0].mgr = GB_G(Manager, 0x140c061f8);
    s.f[0].inv = reinterpret_cast<void*>(&sub_140268f40);
    Fn t;
    t.mgr = nullptr;
    t.inv = nullptr;
    s.f[0].store[0] = 0;
    s.f[0].store[1] = 0;
    t.store[0] = 0;
    t.store[1] = 0;
    Fns3Guard sg{&s};
    if (src->mgr != nullptr) {
        FnGuard tg{&t};
        src->mgr(&t, src, 2);
        Manager smgr = src->mgr;
        void* sinv = src->inv;
        std::uint64_t c0 = t.store[0], c1 = t.store[1];
        t.mgr = s.f[1].mgr;
        t.inv = s.f[1].inv;
        t.store[0] = s.f[1].store[0];
        t.store[1] = s.f[1].store[1];
        s.f[1].store[0] = c0;
        s.f[1].store[1] = c1;
        s.f[1].mgr = smgr;
        s.f[1].inv = sinv;
        Manager m = t.mgr;
        if (m != nullptr) m(&t, &t, 3);
        tg.f = nullptr;
    } else {
        s.f[1].mgr = nullptr;
        s.f[1].inv = nullptr;
        s.f[1].store[0] = t.store[0];
        s.f[1].store[1] = t.store[1];
    }
    {
        std::uint64_t o = reinterpret_cast<std::uint64_t>(functor[0]);
        std::uint64_t f2s0 = s.f[2].store[0], f2s1 = s.f[2].store[1];
        t.store[0] = f2s0;
        t.store[1] = f2s1;
        s.f[2].store[0] = o;
        s.f[2].store[1] = 0;
        t.mgr = s.f[2].mgr;
        t.inv = s.f[2].inv;
        s.f[2].mgr = GB_G(Manager, 0x140c06200);
        s.f[2].inv = reinterpret_cast<void*>(&sub_140265900);
        Manager m = t.mgr;
        if (m != nullptr && reinterpret_cast<void*>(m) != reinterpret_cast<void*>(&sub_140798330)) {
            FnGuard tg{&t};
            m(&t, &t, 3);
            tg.f = nullptr;
        }
    }
    sub_1408275d0(v3, v4, a5, a6, &s);
    F<std::int32_t>(static_cast<char*>(functor[0]), 0x1a48) += 1;
    sg.p = nullptr;
    if (s.f[2].mgr != nullptr) s.f[2].mgr(&s.f[2], &s.f[2], 3);
    if (s.f[1].mgr != nullptr) s.f[1].mgr(&s.f[1], &s.f[1], 3);
    if (s.f[0].mgr != nullptr) s.f[0].mgr(&s.f[0], &s.f[0], 3);
}

// 0x140265c60
std::uint64_t Forward1ce6b0(void** functor, std::uint32_t* v) { return sub_1401ce6b0(*functor, *v); }

// 0x140265c70: runs 0x1401fb680 with a heap-stored lambda capturing the
// forwarded arguments when the tile entry exists and is enabled.
void TileLambdaDispatch(void** functor, void* /*a2*/, std::int32_t* a3, char* a4, std::int32_t* a5,
                        std::uint8_t* a6) {
    char* obj = static_cast<char*>(functor[0]);
    std::int32_t k = *a3;
    std::uint8_t c = *a6;
    std::int32_t v5 = *a5;
    void* who = functor[1];
    std::uint8_t lc = c;
    std::int32_t lk = k;
    std::int32_t l5 = v5;
    if (F<char*>(obj, 0x150) == nullptr) return;
    char* hdr = obj + 0x148;
    char* y = LowerBoundI32(hdr, k);
    if (y == hdr || k < F<std::int32_t>(y, 0x20)) return;
    if (F<std::uint8_t>(obj, 0x18c) == 0) return;
    if (F<void*>(a4, 0x8) == nullptr) return;
    Fn f;
    f.store[1] = 0;
    void** p = static_cast<void**>(sub_140af2030(0x28));
    p[1] = &lk;
    p[3] = &l5;
    p[4] = &lc;
    p[0] = who;
    p[2] = a4;
    f.store[0] = reinterpret_cast<std::uint64_t>(p);
    f.mgr = GB_G(Manager, 0x140c06208);
    f.inv = reinterpret_cast<void*>(&sub_14024f8f0);
    {
        FnGuard g{&f};
        sub_1401fb680(who, obj, &f);
        g.f = nullptr;
    }
    if (f.mgr != nullptr) f.mgr(&f, &f, 3);
}

// 0x140265de0
std::uint64_t Forward1caa20(void** functor, void* /*a2*/, void* a3) { return sub_1401caa20(*functor, a3); }

// 0x140265df0 (struct return)
void* Forward1cee90(void* res, void** v) {
    sub_1401cee90(res, *v);
    return res;
}

// 0x140265e10
std::uint64_t Forward1d0bb0(void** functor) { return sub_1401d0bb0(*functor); }

namespace {
struct ByteRestore {
    char* p;
    std::uint8_t v;
    ~ByteRestore() { F<std::uint8_t>(p, 0x9f0) = v; }
};
}  // namespace

// 0x140265e20: runs the captured callback, then 0x1406a4110 with app flag
// +0x9f0 temporarily cleared.
void RunWithFlag9f0Cleared(void*** functor) {
    void** cap = *functor;
    Fn* f = static_cast<Fn*>(cap[0]);
    if (f->mgr != nullptr) reinterpret_cast<void (*)(void*)>(f->inv)(f);
    char* app = sub_140008d50();
    void* a4 = cap[3];
    void* a3 = cap[2];
    std::uint8_t old = F<std::uint8_t>(app, 0x9f0);
    F<std::uint8_t>(app, 0x9f0) = 0;
    ByteRestore br{app, old};
    std::uint64_t buf[5];
    sub_1406a4110(buf, static_cast<char*>(cap[1]) + 0x38, a3, a4);
}

// 0x140265e90: std::map<uint32_t, bool>::emplace_hint(hint, key, true)
// (libstdc++ _M_emplace_hint_unique, node 0x28 bytes).
char* MapU32BoolEmplaceHint(char* tree, char* pos, std::uint32_t k) {
    char* z = static_cast<char*>(sub_140af2030(0x28));
    char* header = tree + 0x8;
    F<std::uint32_t>(z, 0x20) = k;
    F<std::uint8_t>(z, 0x24) = 1;
    auto key = [](char* n) { return F<std::uint32_t>(n, 0x20); };
    char*& root = F<char*>(tree, 0x10);
    char*& leftmost = F<char*>(tree, 0x18);
    char*& rightmost = F<char*>(tree, 0x20);
    std::uint64_t& count = F<std::uint64_t>(tree, 0x28);
    char* rx = nullptr;   // __res.first
    char* rp = nullptr;   // __res.second
    auto unique_pos = [&]() {
        char* x = root;
        char* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = k < key(x);
            x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
        }
        char* j = y;
        if (comp) {
            if (j == leftmost) {
                rx = nullptr;
                rp = y;
                return;
            }
            j = sub_140aec1b0(j);
        }
        if (key(j) < k) {
            rx = nullptr;
            rp = y;
            return;
        }
        rx = j;
        rp = nullptr;
    };
    if (pos == header) {
        if (count > 0 && key(rightmost) < k) {
            rx = nullptr;
            rp = rightmost;
        } else {
            unique_pos();
        }
    } else if (k < key(pos)) {
        if (pos == leftmost) {
            rx = leftmost;
            rp = leftmost;
        } else {
            char* before = sub_140aec1b0(pos);
            if (key(before) < k) {
                if (F<char*>(before, 0x18) == nullptr) {
                    rx = nullptr;
                    rp = before;
                } else {
                    rx = pos;
                    rp = pos;
                }
            } else {
                unique_pos();
            }
        }
    } else if (key(pos) < k) {
        if (pos == rightmost) {
            rx = nullptr;
            rp = rightmost;
        } else {
            char* after = sub_140aec260(pos);
            if (k < key(after)) {
                if (F<char*>(pos, 0x18) == nullptr) {
                    rx = nullptr;
                    rp = pos;
                } else {
                    rx = after;
                    rp = after;
                }
            } else {
                unique_pos();
            }
        }
    } else {
        rx = pos;
        rp = nullptr;
    }
    if (rp != nullptr) {
        bool left = rx != nullptr || rp == header || k < key(rp);
        sub_140aecde0(left, z, rp, header);
        ++count;
        return z;
    }
    sub_140af1ff0(z, 0x28);
    return rx;
}

}  // namespace gt::world

GB_HOOK(0x140263d40, gt::world::ForwardDraw5)
GB_HOOK(0x140263d80, gt::world::CountedDraw5)
GB_HOOK(0x140263df0, gt::world::ForwardDraw5b)
GB_HOOK(0x140263e30, gt::world::ActorAtField12b8)
GB_HOOK(0x140263eb0, gt::world::MapAt448)
GB_HOOK(0x140263f30, gt::world::AvatarParticleActor)
GB_HOOK(0x140264090, gt::world::SoundPlayCounted)
GB_HOOK(0x140264150, gt::world::PauseMenuAbsent)
GB_HOOK(0x140264200, gt::world::ApplySdkDoorValues)
GB_HOOK(0x140264340, gt::world::ForwardWord821d50)
GB_HOOK(0x140264350, gt::world::ForwardDword1bcf40)
GB_HOOK(0x140264360, gt::world::CountEventStats)
GB_HOOK(0x1402645b0, gt::world::Forward207cf0)
GB_HOOK(0x1402645c0, gt::world::ClothingQuery)
GB_HOOK(0x140264b30, gt::world::ClothingCallbackRawOwner)
GB_HOOK(0x140264ba0, gt::world::ClothingParticleEvent)
GB_HOOK(0x140265500, gt::world::ClothingTileWeAreOver)
GB_HOOK(0x1402656f0, gt::world::NetIdToIndex)
GB_HOOK(0x1402657d0, gt::world::RebuildIndexMap)
GB_HOOK(0x140265900, gt::world::PushTileEffect)
GB_HOOK(0x140265980, gt::world::TileCreateEffect)
GB_HOOK(0x140265c60, gt::world::Forward1ce6b0)
GB_HOOK(0x140265c70, gt::world::TileLambdaDispatch)
GB_HOOK(0x140265de0, gt::world::Forward1caa20)
GB_HOOK(0x140265df0, gt::world::Forward1cee90)
GB_HOOK(0x140265e10, gt::world::Forward1d0bb0)
GB_HOOK(0x140265e20, gt::world::RunWithFlag9f0Cleared)
GB_HOOK(0x140265e90, gt::world::MapU32BoolEmplaceHint)
