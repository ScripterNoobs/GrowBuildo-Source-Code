// Batch gt-0488 (index 487): 0x1408193d0 .. 0x14081acb0 (text/chunks/14080f0c0.asm).
// WorldRenderer / world-background support code: std::function managers,
// invokers of the host-bridge lambdas (the host keeps std::function members
// that are looked up through sub_14081a000, which throws
// std::runtime_error("WorldBackground: host <name> unavailable") when empty),
// two small setters, deleting/complete destructors of an object holding a
// std::function and an owned handle, the item-4536/1496/1758/4152 particle
// spawner and the TileExtra-driven SetColor() of the world background.
// Translated from the assembly (out/cache/text.dis); Hex-Rays only as a hint.
// Exception paths follow the landing pads: the allocated exception object is
// freed (__cxa_free_exception) and temporary strings are destroyed in
// reverse order before unwinding continues.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world::b0488 {
// GCC __cxx11 std::string layout (32 bytes).
struct Str {
    char* p;
    std::uint64_t n;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 32, "std::string layout");
}  // namespace gt::world::b0488

using gt::world::b0488::Str;

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // std::logic_error::~logic_error
void sub_140ac6080(void* e, const char* what);                   // std::runtime_error::runtime_error(const char*)
void sub_140ac60b0(void* e, const Str* what);                    // std::runtime_error::runtime_error(const std::string&)
void sub_140ac61e0(void* e);                                     // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140075c40(Str* s, const char* lit, void* alloc);        // std::string(const char*, const allocator&)
Str* sub_140ad0ee0(Str* s, const char* t);                       // std::string::append(const char*)
void sub_140ad27c0(Str* out, Str* src);                          // std::string(std::string&&)
void sub_140acf650(Str* s);                                      // std::string::~string
Str* sub_140acf670(Str* s, std::uint64_t pos, std::uint64_t n1, const char* t,
                   std::uint64_t n2);                            // std::string::_M_replace
Str* sub_140ad2390(Str* s, const char* t, std::uint64_t n);      // std::string::_M_append
void sub_140001520(Str* out, int v);                             // std::to_string(int)
void sub_140077ea0(Str* out, Str* a, Str* b);                    // operator+(std::string&&, std::string&&)

// original code
std::uint64_t sub_14075f4c0(void* rng, std::uint32_t a, std::int32_t b);
float sub_14075f560(void* rng, float lo, float hi);
std::uint32_t sub_1407ca770(void* self, std::int32_t id);  // returns float bits in eax
void sub_14077abe0(void* emitter, std::int32_t id, float x, float y, float a5, float a6,
                   std::int32_t a7, std::int32_t a8, void* rng, void* a10);
void* sub_1407e3b80(void* out, void* src);
void* sub_140814440(void* holder);
void sub_1408102c0();  // compared by address only (devirtualised SetColor)
void sub_1408c49c0(void* elem, std::uint32_t a, void* b);
std::uint64_t sub_140819410(void** dest, void** src, std::int32_t op);
void sub_140819530();  // invoker; only its address is stored
std::uint64_t sub_140819840(void* ctx);
}

namespace gt::world {

namespace {
template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

using Manager = std::uint64_t (*)(void* dst, void* src, int op);

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] inline void ThrowLogic(const char* msg) {
    void* e = sub_140af2120(16);
    ExcGuard g{e};
    sub_140aa5ba0(e, msg);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] inline void ThrowRuntime(const char* msg) {
    void* e = sub_140af2120(16);
    ExcGuard g{e};
    sub_140ac6080(e, msg);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Destroys the registered strings (std::string::~string, reverse order)
// when unwinding; disarmed on the normal path.
struct StrStack {
    Str* s[10];
    int n = 0;
    void push(Str* x) { s[n++] = x; }
    ~StrStack() {
        while (n > 0) sub_140acf650(s[--n]);
    }
};

// Inlined std::string move construction as emitted by the original.
inline void MoveStr(Str* dst, Str* src) {
    dst->p = dst->buf;
    std::uint64_t len;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
        len = src->n;
    } else {
        len = src->n;
        std::uint32_t cnt = static_cast<std::uint32_t>(len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = src->buf[i];
        len = src->n;
    }
    dst->n = len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

inline void DisposeStr(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void* HostFn(void* fn) {
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return fn;
}

inline char* Owner(char* self) {
    char* o = F<char*>(self, 0x1200);
    return o != nullptr ? o : self;
}

inline float Bits(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
}  // namespace

// 0x1408193d0: destroy the two std::function members at +0x38 and +0x18.
void sub_1408193d0(char* self) {
    Manager m = F<Manager>(self, 0x48);
    if (m != nullptr) m(self + 0x38, self + 0x38, 3);
    m = F<Manager>(self, 0x28);
    if (m != nullptr) m(self + 0x18, self + 0x18, 3);
}

// 0x140819410: manager of FollowingShoes351fe8(...)::{lambda()#3}::operator()::{lambda()#1}
std::uint64_t sub_140819410(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cbdcf8);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x140819450: store the same flag at +0xf8 and +0xdd.
void sub_140819450(char* self, std::uint8_t v) {
    F<std::uint8_t>(self, 0xf8) = v;
    F<std::uint8_t>(self, 0xdd) = v;
}

// 0x140819460: store a flag at +0x138.
void sub_140819460(char* self, std::uint8_t v) {
    F<std::uint8_t>(self, 0x138) = v;
}

// 0x140819470: manager of night(gt::PlayerItems&, gt::WorldLightingContext&)::{lambda()#1}
std::uint64_t sub_140819470(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cbdce8);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x1408194e0: invoker; stores the float returned by the captured owner's
// std::function (+0x80) into capture[0]+0x328 and returns its address.
float* sub_1408194e0(char* const* cap, void*) {
    char* o1 = cap[1];
    char* o0 = cap[0];
    if (F<void*>(o1, 0x90) == nullptr) sub_140b99cb0();
    float v = F<float (*)(void*)>(o1, 0x98)(o1 + 0x80);
    char* r = cap[0];
    F<float>(o0, 0x328) = v;
    return reinterpret_cast<float*>(r + 0x328);
}

// 0x140819560: invoker; dereferences the pointer returned by the captured
// std::function.
std::uint64_t sub_140819560(char* const* cap) {
    char* fn = cap[0];
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    std::uint64_t* p = F<std::uint64_t* (*)(void*)>(fn, 0x18)(fn);
    return *p;
}

// 0x140819590: deleting destructor (object size 0x38).
void sub_140819590(char* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08040) + 0x10;
    Manager m = F<Manager>(self, 0x28);
    if (m != nullptr) m(self + 0x18, self + 0x18, 3);
    char* h = F<char*>(self, 0x8);
    if (h != nullptr) {
        std::uint32_t v = F<std::uint32_t>(h, 0x10);
        char* owner = F<char*>(h, 0x8);
        GB_VCALL(void(void*), h, 0x8)(h);
        GB_VCALL(void(void*, std::uint32_t), owner, 0x18)(owner, v);
    }
    sub_140af1ff0(self, 0x38);
}

// 0x14081acb0: complete destructor of the same type as 0x140819590.
void sub_14081acb0(char* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08040) + 0x10;
    Manager m = F<Manager>(self, 0x28);
    if (m != nullptr) m(self + 0x18, self + 0x18, 3);
    char* h = F<char*>(self, 0x8);
    if (h != nullptr) {
        std::uint32_t v = F<std::uint32_t>(h, 0x10);
        char* owner = F<char*>(h, 0x8);
        GB_VCALL(void(void*), h, 0x8)(h);
        GB_VCALL(void(void*, std::uint32_t), owner, 0x18)(owner, v);
    }
}

// 0x140819600: deleting destructor of a trivially destructible 0x58-byte object.
void sub_140819600(void* self) {
    sub_140af1ff0(self, 0x58);
}

// 0x140819610: same for another 0x58-byte type.
void sub_140819610(void* self) {
    sub_140af1ff0(self, 0x58);
}

// 0x140819620: invoker; returns capture[0]+0x10 when the identity matches.
char* sub_140819620(char* const* cap, const std::uint32_t* id) {
    char* o = cap[0];
    if (*id != F<std::uint32_t>(o, 0x1c0)) ThrowRuntime(GB_GP(const char, 0x140cbce20));  // "Haze parent identity"
    return o + 0x10;
}

// 0x140819690: calls the particle-owner std::function at +0x80.
std::uint64_t sub_140819690(char* self) {
    if (F<void*>(self, 0x90) == nullptr)
        ThrowRuntime(GB_GP(const char, 0x140cbce38));  // "OnKilled particle owner unavailable"
    return F<std::uint64_t (*)(void*)>(self, 0x98)(self + 0x80);
}

// 0x140819700: invoker; TileExtra reader lookup, returns field +0x24.
std::uint32_t sub_140819700(char* const* cap, const std::uint32_t* key) {
    char* o = cap[0];
    std::uint32_t k = *key;
    if (F<void*>(o, 0x740) == nullptr)
        ThrowLogic(GB_GP(const char, 0x140cbce60));  // "WorldRenderer background: TileExtra reader unavailable"
    std::uint32_t local = k;
    char* r = F<char* (*)(void*, std::uint32_t*)>(o, 0x748)(o + 0x730, &local);
    return F<std::uint32_t>(r, 0x24);
}

// 0x140819780: lighting metadata of the tile's item (records of 0x118 bytes).
std::uint32_t sub_140819780(const char* tile, char* ctx) {
    if (F<void*>(ctx, 0xc0) == nullptr) sub_140b99cb0();
    char* r = F<char* (*)(void*)>(ctx, 0xc8)(ctx + 0xb0);
    char* meta = F<char*>(r, 0x8);
    if (meta == nullptr) ThrowLogic(GB_GP(const char, 0x140cbce97));  // "lighting metadata unavailable"
    char* begin = F<char*>(meta, 0x8);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(meta, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bull;
    std::uint64_t idx = F<std::uint16_t>(tile, 0x14);
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140cbceb8), idx, n);
    return F<std::uint32_t>(begin + idx * 0x118, 0x1c);
}

// 0x140819840: random variant 0..3 (std::function at +0x68 or rng at +0x28).
std::uint64_t sub_140819840(char* ctx) {
    if (F<void*>(ctx, 0x78) == nullptr) return sub_14075f4c0(ctx + 0x28, 0, 4);
    struct Fn {
        void* store[2];
        Manager mgr;
        void* inv;
    } fn;
    fn.store[0] = ctx;
    fn.store[1] = nullptr;
    fn.mgr = GB_G(Manager, 0x140cbddc8);
    fn.inv = reinterpret_cast<void*>(&sub_140819530);
    struct FnGuard {
        Fn* f;
        bool armed = true;
        ~FnGuard() {
            if (armed && f->mgr != nullptr) f->mgr(f, f, 3);
        }
    } fg{&fn};
    std::int32_t v = F<std::int32_t (*)(void*)>(ctx, 0x80)(ctx + 0x68);
    std::int32_t r = v % 4;
    fg.armed = false;
    if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
    return static_cast<std::uint32_t>(r);
}

// 0x140819900: particle effects of items 4536 (0x11b8), 1496 (0x5d8) and
// 1758/4152 (0x6de/0x1038).  pos: float block of the tile, ctx: emitter
// context (std::function at +0x8, rng at +0x28).
void sub_140819900(char* self, std::int32_t item, std::int32_t a3, std::int32_t a4, std::int32_t a5,
                   const float* pos, char* ctx) {
    std::int32_t id = item;
    if (id == 0x11b8 && a3 == 0) {
        float v = Bits(sub_1407ca770(self, 0xde4));
        if (!(v != 0.0f)) return;
        if (v != v) return;
        char* o = Owner(self);
        if (F<std::uint8_t>(o, 0xe12) != 0) return;
        if ((F<std::uint8_t>(o, 0xdd6) & 1) == 0) {
            if ((F<std::uint8_t>(o, 0x1150) & 1) != 0) return;
        }
        float s3 = pos[3];
        float s5 = pos[5];
        float m = (s3 + s5) * GB_G(float, 0x140cbddd4);
        void* rng = ctx + 0x28;
        float r1;
        if (F<std::uint8_t>(o, 0xe10) != 0)
            r1 = sub_14075f560(rng, m, s5);
        else
            r1 = sub_14075f560(rng, s3, m);
        float s6 = pos[6];
        float r2 = sub_14075f560(rng, (pos[4] + s6) * GB_G(float, 0x140cbddd4), s6);
        if (F<void*>(ctx, 0x18) == nullptr) sub_140b99cb0();
        void* em = F<void* (*)(void*)>(ctx, 0x20)(ctx + 0x8);
        std::uint8_t e10 = F<std::uint8_t>(Owner(self), 0xe10);
        float sgn = static_cast<float>(1 - 2 * static_cast<std::int32_t>(e10));
        float v7 = Bits(sub_1407ca770(self, 0xed0));
        float v3 = Bits(sub_1407ca770(self, 0xed4));
        float y = v3 + r2;
        float x = sgn * v7 + r1;
        sub_14077abe0(em, 0x66, x, y, 0.0f, 1.0f, 0, 0, rng, nullptr);
        id = F<std::uint16_t>(Owner(self), 0x6);
    }
    if (id == 0x5d8 && a4 == 0) {
        char* o = F<char*>(self, 0x1200);
        bool stop;
        if (o != nullptr) {
            stop = (F<std::uint8_t>(o, 0xdd6) & 1) != 0 || F<std::uint8_t>(o, 0xea1) != 0 ||
                   F<std::uint8_t>(o, 0xe24) == 9 || F<std::uint8_t>(o, 0xe12) != 0 ||
                   (F<std::uint8_t>(o, 0x1150) & 1) != 0;
        } else {
            stop = (F<std::uint8_t>(self, 0xdd6) & 1) != 0 || F<std::uint8_t>(self, 0xea1) != 0 ||
                   F<std::uint8_t>(self, 0xe24) == 9 || F<std::uint8_t>(self, 0xe12) != 0 ||
                   (F<std::uint8_t>(self, 0x1150) & 1) != 0;
        }
        if (!stop) {
            if (static_cast<std::uint32_t>(sub_140819840(ctx)) == 0) {
                float x = pos[1] - GB_G(float, 0x140cbddd8);
                if (F<void*>(ctx, 0x18) == nullptr) sub_140b99cb0();
                void* em = F<void* (*)(void*)>(ctx, 0x20)(ctx + 0x8);
                sub_14077abe0(em, 0x19, x, pos[2], 0.0f, 1.0f, 0, 0, ctx + 0x28, nullptr);
            }
            if (static_cast<std::uint32_t>(sub_140819840(ctx)) == 0) {
                float x = GB_G(float, 0x140cbddd8) + pos[1];
                if (F<void*>(ctx, 0x18) == nullptr) sub_140b99cb0();
                void* em = F<void* (*)(void*)>(ctx, 0x20)(ctx + 0x8);
                sub_14077abe0(em, 0x19, x, pos[2], 0.0f, 1.0f, 0, 0, ctx + 0x28, nullptr);
            }
        }
        id = F<std::uint16_t>(Owner(self), 0x6);
    }
    if (!(id == 0x1038 || id == 0x6de)) return;
    if (a5 != 1) return;
    if ((F<std::uint8_t>(Owner(self), 0xdd6) & 1) != 0) return;
    float v = Bits(sub_1407ca770(self, 0xde4));
    if (!(v != 0.0f)) return;
    if (v != v) return;
    {
        char* o = Owner(self);
        if (F<std::uint8_t>(o, 0xe12) != 0) return;
        if ((F<std::uint8_t>(o, 0x1150) & 1) != 0) return;
    }
    if (F<void*>(ctx, 0x18) == nullptr) sub_140b99cb0();
    void* em = F<void* (*)(void*)>(ctx, 0x20)(ctx + 0x8);
    float off = static_cast<float>((-static_cast<std::int32_t>(F<std::uint8_t>(Owner(self), 0xe10))) & 0x1e);
    float y = pos[2] - GB_G(float, 0x140cbdde0);
    float x0 = pos[1] - GB_G(float, 0x140cbdddc);
    void* rng = ctx + 0x28;
    float r8 = sub_14075f560(rng, GB_G(float, 0x140cbdde8), GB_G(float, 0x140cbdde4));
    std::uint8_t e10 = F<std::uint8_t>(Owner(self), 0xe10);
    std::uint32_t b = sub_1407ca770(self, 0xde4) & GB_G(std::uint32_t, 0x140cbddf0);
    float a6 = Bits(b) * GB_G(float, 0x140cbde00);
    float base = (e10 != 0) ? 0.0f : GB_G(float, 0x140cbddd0);
    float a5f = base + r8;
    float x = off + x0;
    sub_14077abe0(em, 0x2b, x, y, a5f, a6, 0, 0, rng, nullptr);
}

// 0x140819f40: rectangle bounds of the lighting geometry (hidden struct return).
void* sub_140819f40(void* out, char* ctx) {
    if (F<void*>(ctx, 0x10) == nullptr) sub_140b99cb0();
    char* r = *F<char** (*)(void*)>(ctx, 0x18)(ctx);
    if (F<void*>(r, 0x10) == nullptr)
        ThrowLogic(GB_GP(const char, 0x140cbcf08));  // "lighting geometry local owner unavailable"
    if (F<void*>(ctx, 0x50) == nullptr) sub_140b99cb0();
    void* g = F<void* (*)(void*)>(ctx, 0x58)(ctx + 0x40);
    if (F<void*>(ctx, 0x348) != nullptr) F<void (*)(void*, void*)>(ctx, 0x350)(ctx + 0x338, g);
    sub_1407e3b80(out, g);
    return out;
}

// 0x14081a000: checked access to a host std::function member.
char* sub_14081a000(char* fn, const char* name) {
    if (F<void*>(fn, 0x10) != nullptr) return fn;
    void* e = sub_140af2120(16);
    ExcGuard g{e};
    char alloc;
    StrStack ss;
    Str s80, s60, s40;
    sub_140075c40(&s80, GB_GP(const char, 0x140cbcf32), &alloc);  // "WorldBackground: host "
    ss.push(&s80);
    Str* r = sub_140ad0ee0(&s80, name);
    sub_140ad27c0(&s60, r);
    ss.push(&s60);
    r = sub_140ad0ee0(&s60, GB_GP(const char, 0x140cbcf49));  // " unavailable"
    sub_140ad27c0(&s40, r);
    ss.push(&s40);
    sub_140ac60b0(e, &s40);
    ss.n = 0;
    sub_140acf650(&s40);
    sub_140acf650(&s60);
    sub_140acf650(&s80);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

namespace {
// Devirtualised SetColor of the background (vtable slot 0x78 == 0x1408102c0)
// followed by the per-layer refresh of the 0x30-byte entries at +0x1a8.
inline void RefreshLayers(char* obj) {
    char* begin = F<char*>(obj, 0x1a8);
    if (F<char*>(obj, 0x1b0) == begin) return;
    std::uint64_t i = 0;
    do {
        char* e = begin + i * 0x30;
        ++i;
        sub_1408c49c0(e, F<std::uint32_t>(obj, 0x350), F<void*>(obj, 0x348));
        begin = F<char*>(obj, 0x1a8);
    } while (i < static_cast<std::uint64_t>((F<char*>(obj, 0x1b0) - begin) >> 4) * 0xaaaaaaaaaaaaaaabull);
}
}  // namespace

// 0x14081a130: colours the world background from the TileExtra of the next
// tile with item 3694 (0xe6e); logs "SetColor(r,g,b)" through the host.
void sub_14081a130(void* holder, char* host) {
    std::int32_t zero = 0;
    std::int32_t item = 0xe6e;
    char* fa = sub_14081a000(host + 0x40, GB_GP(const char, 0x140cbcf56));  // "FindNextTileByItemID"
    HostFn(fa);
    char* t = F<char* (*)(void*, std::int32_t*, std::int32_t*)>(fa, 0x18)(fa, &item, &zero);
    std::int32_t ext;
    if (t == nullptr || (ext = F<std::int32_t>(t, 0x4)) == 0) {
        if (F<void*>(host, 0xb0) != nullptr) {
            Str s;
            sub_140075c40(&s, GB_GP(const char, 0x140cbcf6b), &zero);  // "SetColor(255,128,64)"
            {
                StrStack ss;
                ss.push(&s);
                if (F<void*>(host, 0xb0) == nullptr) sub_140b99cb0();
                F<void (*)(void*, Str*)>(host, 0xb8)(host + 0xa0, &s);
                ss.n = 0;
            }
            DisposeStr(&s);
        }
        char* obj = static_cast<char*>(sub_140814440(holder));
        void* fn = F<void*>(F<char*>(obj, 0), 0x78);
        if (fn == reinterpret_cast<void*>(&sub_1408102c0)) {
            F<std::uint32_t>(obj, 0x88) = 0x3e808081u;
            F<std::uint64_t>(obj, 0x80) = 0x3f0080813f800000ull;
            RefreshLayers(obj);
            return;
        }
        reinterpret_cast<void (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t)>(fn)(obj, 0xff, 0x80,
                                                                                          0x40);
        return;
    }
    char* fb = sub_14081a000(host + 0x60, GB_GP(const char, 0x140cbcf80));  // "TileExtra field"
    std::int32_t key = ext;
    std::int32_t field = 0x24;
    HostFn(fb);
    std::uint32_t col = F<std::uint32_t (*)(void*, std::int32_t*, std::int32_t*)>(fb, 0x18)(fb, &key, &field);
    std::uint32_t c1 = (col >> 8) & 0xff;
    std::int32_t c3 = static_cast<std::int32_t>(col) >> 24;
    std::uint32_t c2 = (col >> 16) & 0xff;
    if (F<void*>(host, 0xb0) != nullptr) {
        Str s70, sd0, s130, s110, sf0, sb0, s90, s50, s30;
        StrStack ss;
        sub_140001520(&s70, c3);
        ss.push(&s70);
        sub_140001520(&sd0, static_cast<std::int32_t>(c2));
        ss.push(&sd0);
        sub_140001520(&s130, static_cast<std::int32_t>(c1));
        ss.push(&s130);
        const char* app = GB_GP(const char, 0x140cbcf9a);  // "basic_string::append"
        Str* r = sub_140acf670(&s130, 0, 0, GB_GP(const char, 0x140cbcf90), 9);  // "SetColor("
        MoveStr(&s110, r);
        ss.push(&s110);
        if (s110.n == 0x7ffffffffffffffeull) sub_140b99a30(app);
        r = sub_140ad2390(&s110, GB_GP(const char, 0x140cbcfaf), 1);  // ","
        MoveStr(&sf0, r);
        ss.push(&sf0);
        sub_140077ea0(&sb0, &sf0, &sd0);
        ss.push(&sb0);
        if (sb0.n == 0x7ffffffffffffffeull) sub_140b99a30(app);
        r = sub_140ad2390(&sb0, GB_GP(const char, 0x140cbcfaf), 1);  // ","
        MoveStr(&s90, r);
        ss.push(&s90);
        sub_140077ea0(&s50, &s90, &s70);
        ss.push(&s50);
        if (s50.n == 0x7ffffffffffffffeull) sub_140b99a30(app);
        r = sub_140ad2390(&s50, GB_GP(const char, 0x140cbcfb1), 1);  // ")"
        MoveStr(&s30, r);
        ss.push(&s30);
        if (F<void*>(host, 0xb0) == nullptr) sub_140b99cb0();
        F<void (*)(void*, Str*)>(host, 0xb8)(host + 0xa0, &s30);
        ss.n = 0;
        DisposeStr(&s30);
        DisposeStr(&s50);
        DisposeStr(&s90);
        DisposeStr(&sb0);
        DisposeStr(&sf0);
        DisposeStr(&s110);
        DisposeStr(&s130);
        DisposeStr(&sd0);
        sub_140acf650(&s70);
    }
    char* obj = static_cast<char*>(sub_140814440(holder));
    void* fn = F<void*>(F<char*>(obj, 0), 0x78);
    if (fn != reinterpret_cast<void*>(&sub_1408102c0)) {
        reinterpret_cast<void (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t)>(fn)(
            obj, c1, c2, static_cast<std::uint32_t>(c3));
        return;
    }
    const float* k = GB_GP(const float, 0x140cbde10);
    float r0 = static_cast<float>(static_cast<std::int32_t>(c1)) / k[0];
    float g0 = static_cast<float>(static_cast<std::int32_t>(c2)) / k[1];
    F<float>(obj, 0x80) = r0;
    F<float>(obj, 0x84) = g0;
    F<float>(obj, 0x88) = static_cast<float>(c3) / k[0];
    RefreshLayers(obj);
}

// 0x14081aaf0: invoker, host "App delta" (+0x4a8); callers ignore the result.
float sub_14081aaf0(char* const* cap) {
    char* fn = sub_14081a000(cap[0] + 0x4a8, GB_GP(const char, 0x140cbcfea));  // "App delta"
    HostFn(fn);
    return F<float (*)(void*)>(fn, 0x18)(fn);
}

// 0x14081ab70: invoker, host "App detail" (+0x488); callers read xmm0.
float sub_14081ab70(char* const* cap) {
    char* fn = sub_14081a000(cap[0] + 0x488, GB_GP(const char, 0x140cbd002));  // "App detail"
    HostFn(fn);
    return F<float (*)(void*)>(fn, 0x18)(fn);
}

// 0x14081abb0: invoker, host "screen rect" (+0x468), hidden struct return.
void* sub_14081abb0(void* out, char* const* cap) {
    char* fn = sub_14081a000(cap[0] + 0x468, GB_GP(const char, 0x140cbd00d));  // "screen rect"
    HostFn(fn);
    F<void (*)(void*, void*)>(fn, 0x18)(out, fn);
    return out;
}

}  // namespace gt::world

GB_HOOK(0x1408193d0, gt::world::sub_1408193d0)
GB_HOOK(0x140819410, gt::world::sub_140819410)
GB_HOOK(0x140819450, gt::world::sub_140819450)
GB_HOOK(0x140819460, gt::world::sub_140819460)
GB_HOOK(0x140819470, gt::world::sub_140819470)
GB_HOOK(0x1408194e0, gt::world::sub_1408194e0)
GB_HOOK(0x140819560, gt::world::sub_140819560)
GB_HOOK(0x140819590, gt::world::sub_140819590)
GB_HOOK(0x140819600, gt::world::sub_140819600)
GB_HOOK(0x140819610, gt::world::sub_140819610)
GB_HOOK(0x140819620, gt::world::sub_140819620)
GB_HOOK(0x140819690, gt::world::sub_140819690)
GB_HOOK(0x140819700, gt::world::sub_140819700)
GB_HOOK(0x140819780, gt::world::sub_140819780)
GB_HOOK(0x140819840, gt::world::sub_140819840)
GB_HOOK(0x140819900, gt::world::sub_140819900)
GB_HOOK(0x140819f40, gt::world::sub_140819f40)
GB_HOOK(0x14081a000, gt::world::sub_14081a000)
GB_HOOK(0x14081a130, gt::world::sub_14081a130)
GB_HOOK(0x14081aaf0, gt::world::sub_14081aaf0)
GB_HOOK(0x14081ab70, gt::world::sub_14081ab70)
GB_HOOK(0x14081abb0, gt::world::sub_14081abb0)
GB_HOOK(0x14081acb0, gt::world::sub_14081acb0)
