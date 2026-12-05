// Batch gt-0338 (index 337): 0x14053fe80 .. 0x140541480.
//
// std::function managers of locally stored App lambdas (typeinfo objects at
// 0x140c7ce90 .. 0x140c7cf10), the heap manager of
// App::SyncLuaUI(void)::{lambda(void)#1}, small deleting destructors, a
// vector<pair<string,string>> destructor, tile lookups on the world/tile map,
// the "texture-readiness/" asset-cache warm-up, the "sfx_vol" variant read,
// the "Server confirmed dungeon request" world-menu verification and the
// rectangle helpers that forward to the GL batcher (sub_1402c8710).
//
// Translated from rebuild-asm/text/chunks/1405355b0.asm (lines 8499..9910),
// cross-checked with Hex-Rays.  Notes on Hex-Rays errors corrected from asm:
//  * 0x1409e1468 is memcmp (3 args), not strcmp;
//  * 0x140540b10 passes *a2 as the second argument;
//  * 0x14054153a: sub_14071df70 receives *(*(obj+0xd0));
//  * 0x140541280 passes a float in xmm3 plus two stack args to sub_1402c8710;
//  * 0x140541330/0x140541380 forward *a4 as the fourth argument.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_337_types.hpp"

using gt::app::b337::Obj6e6d90;
using gt::app::b337::Obj8ed700;
using gt::app::b337::RawString;
using gt::app::b337::RawVector;
using gt::app::b337::StringPair40;
using gt::app::b337::SyncLuaUIFunctor;

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t size);                                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                         // string::_M_dispose
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old); // string::_M_create
RawString* sub_140ad2390(RawString* s, const char* p, std::uint64_t n);   // string::_M_append
RawString* sub_140acf670(RawString* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                         std::uint64_t n2);                               // string::_M_replace
void sub_140acf8d0(RawString* s, std::uint64_t n, int c);                // string::_M_construct(n, c)
[[noreturn]] void sub_140b99a30(const char* what);                        // std::__throw_length_error
[[noreturn]] void sub_140b99940(const char* what);                        // std::__throw_logic_error
std::int64_t sub_140acb700();                                             // clock now (ns)
void sub_140aa6080(std::int64_t sec, std::int64_t nsec);                  // this_thread::__sleep_for
char* sub_1409e1638(const char* name) __asm__("getenv");                  // getenv (import thunk)
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");             // strlen (import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (import thunk)
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp"); // memcmp (import thunk)

// game code
void sub_14008c2e0(void* p);
void sub_140088ca0(void* owner, void* variant);
void sub_14030a8b0(RawString* out);
std::uint64_t sub_140305160(const char* key, void* value);
void sub_1400052a0(Obj8ed700* obj);
void sub_1408ed700(Obj8ed700* out, RawString* a, RawString* b, RawString* c);
void sub_14049f740(void* app, Obj8ed700* obj, RawString* s);
void sub_1404a1f80(void* app);
void sub_1406e6d90(Obj6e6d90* out, void* p);
void sub_14073e8b0(RawVector* out, int kind, std::uint64_t value);
std::uint32_t sub_1405bd990(void* p, void* q, RawVector* v, int one);
char* sub_1405cfad0(void* map, RawString* key);
void sub_140001770(RawString* out, std::uint32_t value);
void sub_140678810(RawVector* out, void* p, RawString* key);
void sub_1403d7cd0(RawVector* v);
void* sub_1405e9310(void* entity, RawString* name);
void sub_140075c40(RawString* s, const char* lit, void* alloc);
char* sub_1405e98f0(void* entity, RawString* name);
std::uint64_t sub_140529990(void* r, void* a, void* b, void* c, std::uint64_t e);
void sub_1405e3160();
void sub_1402c8710(void* self, std::uint32_t id, std::uint64_t* pos, float scale,
                   std::uint32_t color, std::uint32_t zero);
std::uint64_t sub_14049df30(void* p);
void sub_1406e4110(void* p, int v);
void sub_14071df70(void* p);
void sub_140495e30(void* p);
void sub_14049e5b0(void* p);
std::uint64_t sub_140677da0(void* p);
}

namespace gt::app {

namespace {

// Disposes a std::string on scope exit while armed (landing-pad cleanup).
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inlined std::string move construction from the string returned by an
// out-of-line member (the source keeps an empty SSO state).
inline void MoveString(RawString* dst, RawString* src) {
    char* sbuf = src->buf;
    dst->p = dst->buf;
    std::uint64_t n;
    if (src->p == sbuf) {
        n = src->n;
        std::uint32_t cnt = static_cast<std::uint32_t>(n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = sbuf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
        n = src->n;
    }
    src->p = sbuf;
    src->n = 0;
    src->buf[0] = 0;
    dst->n = n;
}

inline void SetSso(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

// std::function manager body of a locally stored, trivially copyable 8-byte
// functor (op 0 typeinfo, 1 functor pointer, 2 clone, 3 destroy = nothing).
template <std::uint64_t TypeinfoVa>
inline bool LocalManager8(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, TypeinfoVa);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

}  // namespace

// Manager of an empty locally stored functor (typeinfo 0x140c7cf10).
bool sub_14053fe80(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c7cf10);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

bool sub_14053feb0(void** d, void** s, int op) { return LocalManager8<0x140c7cf00>(d, s, op); }
bool sub_14053fef0(void** d, void** s, int op) { return LocalManager8<0x140c7cef0>(d, s, op); }
bool sub_14053ff30(void** d, void** s, int op) { return LocalManager8<0x140c7cee0>(d, s, op); }
bool sub_14053ff70(void** d, void** s, int op) { return LocalManager8<0x140c7ced0>(d, s, op); }
void sub_14053ffb0() {}
void sub_14053ffc0() {}
bool sub_14053ffd0(void** d, void** s, int op) { return LocalManager8<0x140c7cec0>(d, s, op); }
bool sub_140540010(void** d, void** s, int op) { return LocalManager8<0x140c7ceb0>(d, s, op); }
bool sub_140540050(void** d, void** s, int op) { return LocalManager8<0x140c7ce90>(d, s, op); }

// Deleting destructors of trivially destructible objects.
void sub_140540090(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1405400a0(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1405400b0(void* p) { sub_140af1ff0(p, 0x20); }
void sub_1405400c0(void* p) { sub_140af1ff0(p, 0x20); }

// std::vector<{std::string, std::string}>::~vector()
void sub_1405400d0(RawVector* v) {
    auto* end = reinterpret_cast<StringPair40*>(v->end);
    for (auto* e = reinterpret_cast<StringPair40*>(v->begin); end != e; ++e) {
        if (e->second.p != e->second.buf) sub_140af1ff0(e->second.p, e->second.cap + 1);
        if (e->first.p != e->first.buf) sub_140af1ff0(e->first.p, e->first.cap + 1);
    }
    char* b = v->begin;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(v->cap - b));
}

// Tile lookup: out[0] = tile word (+0x16 when *alt else +0x14), out[1..2] =
// map width/height.  Returns the map's "ready" byte or 0.
std::uint32_t sub_140540160(char** self, const std::int32_t* px, const std::int32_t* py,
                            const std::uint8_t* alt, std::uint32_t* out) {
    char* m = *self;
    std::uint32_t ready = *reinterpret_cast<std::uint8_t*>(m + 0x11bc);
    if (static_cast<std::uint8_t>(ready) == 0) return 0;
    std::uint32_t y = static_cast<std::uint32_t>(*py);
    std::uint8_t a = *alt;
    std::uint32_t x = static_cast<std::uint32_t>(*px);
    out[1] = *reinterpret_cast<std::uint32_t*>(m + 0x1068);
    std::uint32_t h = *reinterpret_cast<std::uint32_t*>(m + 0x106c);
    out[2] = h;
    if (static_cast<std::int32_t>(y | x) < 0) return 0;
    std::uint32_t w = *reinterpret_cast<std::uint32_t*>(m + 0x1068);
    if (y >= h || x >= w) return 0;
    std::uint64_t idx = static_cast<std::uint64_t>(y) * static_cast<std::uint64_t>(w) + x;
    char* b = *reinterpret_cast<char**>(m + 0x1098);
    char* e = *reinterpret_cast<char**>(m + 0x10a0);
    std::uint64_t count = static_cast<std::uint64_t>((e - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= count) return 0;
    char* t = b + idx * 0xf8;
    std::uint16_t v = a != 0 ? *reinterpret_cast<std::uint16_t*>(t + 0x16)
                             : *reinterpret_cast<std::uint16_t*>(t + 0x14);
    out[0] = v;
    return ready;
}

// Element (stride 0x118) of the vector at +0xf88 exists for index *pi.
bool sub_140540230(char** self, const std::int32_t* pi) {
    char* m = *self;
    std::int32_t i = *pi;
    char* b = *reinterpret_cast<char**>(m + 0xf88);
    char* e = *reinterpret_cast<char**>(m + 0xf90);
    std::uint64_t count = static_cast<std::uint64_t>((e - b) >> 3) * 0xaf8af8af8af8af8bull;
    bool ok = static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) < count && i >= 0;
    if (!ok) return ok;
    return reinterpret_cast<std::uintptr_t>(b) + static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) * 0x118 != 0;
}

std::uint32_t sub_140540280(char** self, std::uint64_t arg) {
    char* m = *self;
    if (*reinterpret_cast<std::uint8_t*>(m + 0x32a6) == 0) return 0;
    if (*reinterpret_cast<std::uint8_t*>(m + 0x32a2) != 0) return 0;
    if (*reinterpret_cast<std::uint8_t*>(m + 0x32a7) != 0) return 0;
    void* p = *reinterpret_cast<void**>(m + 0x890);
    if (p == nullptr) return 0;
    Obj6e6d90 obj;
    sub_1406e6d90(&obj, p);
    StrGuard g08{&obj.s08, true};
    StrGuard g28{&obj.s28, true};
    std::uint32_t r = obj.flag_49;
    if (static_cast<std::uint8_t>(r) != 0) {
        char* app = *self;
        std::int32_t st = *reinterpret_cast<std::int32_t*>(app + 0xa28);
        bool b = static_cast<std::uint32_t>(st - 5) <= 1u;
        b = b | (static_cast<std::uint32_t>(st - 10) <= 1u);
        r = (r & 0xffffff00u) | static_cast<std::uint8_t>(b);
        if (b) {
            RawVector vec;
            sub_14073e8b0(&vec, 2, arg);
            char* vb = vec.begin;
            char* vc = vec.cap;
            struct VecGuard {
                char* b;
                char* c;
                ~VecGuard() {
                    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
                }
            } gv{vb, vc};
            r = sub_1405bd990(app + 0xf40, *reinterpret_cast<void**>(app + 0xf48), &vec, 1);
        }
    }
    return r;  // guards dispose obj.s28 then obj.s08
}

// Concatenates the "texture-readiness/" and "/api/client/type1-assets/11017/"
// cache paths, hands them to the asset loader, then waits up to 5 s for it.
void sub_140540430(char** self, char c) {
    void* app = *self;
    {
        RawString s80;
        StrGuard g80{&s80, false};
        sub_14030a8b0(&s80);
        g80.armed = true;
        if (s80.n + 0x8000000000000013ull <= 0x11) sub_140b99a30(GB_GP(const char, 0x140c7bc60));
        RawString* r = sub_140ad2390(&s80, GB_GP(const char, 0x140c7bc75), 0x12);
        RawString s60;
        MoveString(&s60, r);
        StrGuard g60{&s60, true};
        RawString sa0;
        SetSso(&sa0, "11017", 5);
        StrGuard ga0{&sa0, true};
        RawString s100;
        s100.p = s100.buf;
        StrGuard g100{&s100, false};
        sub_140acf8d0(&s100, 0x40, static_cast<int>(c));
        g100.armed = true;
        r = sub_140acf670(&s100, 0, 0, GB_GP(const char, 0x140c7bc88), 0x1f);
        RawString se0;
        MoveString(&se0, r);
        StrGuard ge0{&se0, true};
        if (se0.n + 0x8000000000000008ull <= 6) sub_140b99a30(GB_GP(const char, 0x140c7bc60));
        r = sub_140ad2390(&se0, GB_GP(const char, 0x140c7bca8), 7);
        RawString sc0;
        MoveString(&sc0, r);
        StrGuard gc0{&sc0, true};
        const char* src = *reinterpret_cast<const char**>(self[1]);
        RawString s120;
        s120.p = s120.buf;
        StrGuard g120{&s120, false};
        if (src == nullptr) sub_140b99940(GB_GP(const char, 0x140c7bcb0));
        std::uint64_t len = sub_1409e1260(src);
        std::uint64_t cap = len;
        char* d;
        if (len > 0xf) {
            d = sub_140ad2550(&s120, &cap, 0);
            s120.p = d;
            s120.cap = cap;
            sub_1409e1470(d, src, len);
            len = cap;
            d = s120.p;
        } else if (len == 1) {
            s120.buf[0] = *src;
            d = s120.buf;
        } else if (len == 0) {
            d = s120.buf;
        } else {
            sub_1409e1470(s120.buf, src, len);
            len = cap;
            d = s120.p;
        }
        d[len] = 0;
        s120.n = len;
        g120.armed = true;
        Obj8ed700 obj;
        sub_1408ed700(&obj, &s120, &sc0, &sa0);
        struct ObjGuard {
            Obj8ed700* o;
            bool armed;
            ~ObjGuard() {
                if (armed) sub_1400052a0(o);
            }
        } gobj{&obj, true};
        sub_14049f740(app, &obj, &s60);
        gobj.armed = false;
        sub_140acf650(&obj.s68);
        sub_140acf650(&obj.s48);
        sub_140acf650(&obj.s28);
        sub_140acf650(&obj.s08);
    }  // disposes s120, sc0, se0, s100, sa0, s60, s80 in that order
    std::int64_t t0 = sub_140acb700();
    char* st = **reinterpret_cast<char***>(self);
    if (*reinterpret_cast<std::uint8_t*>(st + 0x118) != 0) return;
    std::int64_t deadline = t0 / 1000000 + 5000;
    while (*reinterpret_cast<std::uint64_t*>(st + 0xc8) == 0) {
        std::int64_t t = sub_140acb700();
        if (static_cast<std::uint64_t>(t / 1000000) >= static_cast<std::uint64_t>(deadline)) return;
        sub_1404a1f80(*self);
        sub_140aa6080(0, 1000000);
        st = **reinterpret_cast<char***>(self);
        if (*reinterpret_cast<std::uint8_t*>(st + 0x118) != 0) return;
    }
}

std::uint64_t sub_140540b10(void* /*unused*/, void** value) {
    return sub_140305160(GB_GP(const char, 0x140c7bce2), *value);
}

// Lua world-menu module name ("local.world_menu_demo" when
// GT_VERIFY_LUA_MANIFESTLESS == "1", else "example.world_menu").
const char* sub_140540b20() {
    const char* v = sub_1409e1638(GB_GP(const char, 0x140c7bd0e));
    if (v == nullptr || v[0] != '1') return GB_GP(const char, 0x140c7bcfb);
    if (v[1] != 0) return GB_GP(const char, 0x140c7bcfb);
    return GB_GP(const char, 0x140c7bce5);
}

// Reads the "sfx_vol" option (1.0 when there is no option map).
float sub_140540b70(char** self) {
    void* map = *reinterpret_cast<void**>(*self + 0xa30);
    if (map == nullptr) return GB_G(float, 0x140c7cf44);
    RawString key;
    SetSso(&key, "sfx_vol", 7);
    StrGuard gk{&key, true};
    char* v = sub_1405cfad0(map, &key);
    float result;
    if (*reinterpret_cast<std::int32_t*>(v) != 0) {
        result = *reinterpret_cast<float*>(v + 0x10);
    } else {
        char* owner = *reinterpret_cast<char**>(v + 0x40);
        *reinterpret_cast<std::int32_t*>(v) = 1;
        *reinterpret_cast<std::int32_t*>(v + 0x10) = 0;
        if (owner != nullptr) {
            sub_140088ca0(*reinterpret_cast<void**>(owner + 8), v);
            result = *reinterpret_cast<float*>(v + 0x10);
        } else {
            result = 0.0f;
        }
    }
    return result;
}

// Manager of App::SyncLuaUI(void)::{lambda(void)#1} (heap stored).
bool sub_140540c50(SyncLuaUIFunctor** dest, SyncLuaUIFunctor* const* src, int op) {
    if (op == 0) {
        *reinterpret_cast<void**>(dest) = GB_GP(char, 0x140c7cea0);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        SyncLuaUIFunctor* s = *src;
        auto* n = static_cast<SyncLuaUIFunctor*>(sub_140af2030(0x18));
        n->value_0 = s->value_0;
        n->value_8 = s->value_8;
        char* c = s->counted;
        n->counted = c;
        if (c != nullptr) {
            if (__atomic_add_fetch(reinterpret_cast<std::int32_t*>(c + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
                __builtin_trap();
        }
        *dest = n;
    } else if (op == 3) {
        SyncLuaUIFunctor* p = *dest;
        if (p != nullptr) {
            if (p->counted != nullptr) sub_14008c2e0(p->counted);
            sub_140af1ff0(p, 0x18);
        }
    }
    return false;
}

// Verifies that the "world_menu.actions" registry holds the "label" action of
// the world-menu module with the dungeon confirmation text, and that the
// entity's "txtStatus" TextRender shows the same text.
bool sub_140540d10(void** self, void* entity, std::uint32_t request) {
    if (*self == nullptr || entity == nullptr) return false;
    RawString s70;
    StrGuard g70{&s70, false};
    sub_140001770(&s70, request);
    g70.armed = true;
    RawString* r = sub_140acf670(&s70, 0, 0, GB_GP(const char, 0x140c7bd30), 0x21);
    RawString s50;
    MoveString(&s50, r);
    StrGuard g50{&s50, true};
    sub_140acf650(&s70);
    g70.armed = false;
    void* reg = *self;
    s70.p = s70.buf;
    g70.armed = true;
    std::uint64_t len = 0x12;
    char* d = sub_140ad2550(&s70, &len, 0);
    s70.p = d;
    s70.cap = len;
    std::memcpy(d, "world_menu.actions", 0x12);
    s70.p[len] = 0;
    s70.n = len;
    RawVector vec;
    sub_140678810(&vec, reg, &s70);
    sub_140acf650(&s70);
    g70.armed = false;
    bool found = false;
    char* e = vec.begin;
    char* end = vec.end;
    for (; e != end; e += 0x198) {
        const char* v = sub_1409e1638(GB_GP(const char, 0x140c7bd0e));
        std::uint64_t n;
        const char* name;
        if (v != nullptr && v[0] == '1' && v[1] == 0) {
            n = 0x15;
            name = GB_GP(const char, 0x140c7bce5);
        } else {
            n = 0x12;
            name = GB_GP(const char, 0x140c7bcfb);
        }
        if (*reinterpret_cast<std::uint64_t*>(e + 0x20) != n) continue;
        if (sub_1409e1468(*reinterpret_cast<char**>(e + 0x18), name, n) != 0) continue;
        if (*reinterpret_cast<std::uint64_t*>(e + 0x40) != 5) continue;
        const char* k = *reinterpret_cast<char**>(e + 0x38);
        if (*reinterpret_cast<const std::uint32_t*>(k) != 0x6562616cu) continue;  // "labe"
        if (k[4] != 'l') continue;
        std::uint64_t tl = *reinterpret_cast<std::uint64_t*>(e + 0x80);
        if (tl != s50.n) continue;
        if (tl == 0) {
            found = true;
            continue;
        }
        found = found | (sub_1409e1468(*reinterpret_cast<char**>(e + 0x78), s50.p, tl) == 0);
    }
    sub_1403d7cd0(&vec);
    SetSso(&s70, "txtStatus", 9);
    g70.armed = true;
    bool result = false;
    void* status = sub_1405e9310(entity, &s70);
    if (status != nullptr) {
        g70.armed = false;
        sub_140075c40(&s70, GB_GP(const char, 0x140c7bd58), &vec);
        g70.armed = true;
        char* comp = sub_1405e98f0(status, &s70);
        sub_140acf650(&s70);
        g70.armed = false;
        found = found & (comp != nullptr);
        if (found) {
            sub_140075c40(&s70, GB_GP(const char, 0x140c7bd63), &vec);
            g70.armed = true;
            char* var = sub_1405cfad0(comp + 0x40, &s70);
            std::uint64_t vl = *reinterpret_cast<std::uint64_t*>(var + 0x28);
            if (vl == s50.n) {
                result = found;
                if (vl != 0) result = sub_1409e1468(*reinterpret_cast<char**>(var + 0x20), s50.p, vl) == 0;
            }
            sub_140acf650(&s70);
            g70.armed = false;
        }
    }
    return result;  // g50 disposes s50
}

// Rebuilds the dungeon overlay through sub_140529990 when the selected entry
// exists in both maps (key at +0xedb8).
std::uint64_t sub_140541110(char** self, std::uint64_t arg) {
    char* a = *self;
    if (*reinterpret_cast<std::uint8_t*>(a + 0xedbc) == 0) return reinterpret_cast<std::uint64_t>(a);
    char* rc = *reinterpret_cast<char**>(a + 0x3b20);
    if (rc == nullptr) return reinterpret_cast<std::uint64_t>(a);
    if (*reinterpret_cast<char**>(rc + 0x120) != a + 0xeb80) return reinterpret_cast<std::uint64_t>(a);
    if (*reinterpret_cast<char**>(a + 0xeb88) != *reinterpret_cast<char**>(rc + 0x128))
        return reinterpret_cast<std::uint64_t>(a);
    char* hdr1 = a + 0xed78;
    char* node = *reinterpret_cast<char**>(a + 0xed80);
    char* f1;
    if (node == nullptr) {
        f1 = hdr1;
    } else {
        std::int32_t key = *reinterpret_cast<std::int32_t*>(a + 0xedb8);
        char* lb = hdr1;
        while (node != nullptr) {
            char* l = *reinterpret_cast<char**>(node + 0x10);
            char* rr = *reinterpret_cast<char**>(node + 0x18);
            if (key > *reinterpret_cast<std::int32_t*>(node + 0x20)) {
                node = rr;
            } else {
                lb = node;
                node = l;
            }
        }
        if (hdr1 == lb) {
            f1 = hdr1;
        } else {
            f1 = key < *reinterpret_cast<std::int32_t*>(lb + 0x20) ? hdr1 : lb;
        }
    }
    node = *reinterpret_cast<char**>(a + 0x3d40);
    if (node == nullptr) return reinterpret_cast<std::uint64_t>(a);
    std::int32_t key = *reinterpret_cast<std::int32_t*>(a + 0xedb8);
    char* hdr2 = a + 0x3d38;
    char* lb = hdr2;
    while (node != nullptr) {
        char* l = *reinterpret_cast<char**>(node + 0x10);
        char* rr = *reinterpret_cast<char**>(node + 0x18);
        if (key > *reinterpret_cast<std::int32_t*>(node + 0x20)) {
            node = rr;
        } else {
            lb = node;
            node = l;
        }
    }
    if (lb == hdr2) return reinterpret_cast<std::uint64_t>(a);
    if (key < *reinterpret_cast<std::int32_t*>(lb + 0x20)) return reinterpret_cast<std::uint64_t>(a);
    if (hdr1 == f1) return reinterpret_cast<std::uint64_t>(a);
    if (*reinterpret_cast<std::uint8_t*>(f1 + 0xa0) == 0) return reinterpret_cast<std::uint64_t>(a);
    return sub_140529990(rc, *reinterpret_cast<void**>(lb + 0x28), f1 + 0x28, a + 0x3b80, arg);
}

// Draws rect r = {x, y, w, h} as a rounded quad of colour rgba.
std::uint32_t sub_140541280(void* self, std::uint32_t id, const float* r, std::uint32_t rgba) {
    float w = r[2];
    float h = r[3];
    float m = h < w ? h : w;  // minss
    std::uint32_t color = __builtin_bswap32(rgba);
    color = (color << 8) | (color >> 24);
    const float* k = GB_GP(const float, 0x140c7cf70);
    float pos[2];
    pos[0] = (w - m) * k[0] + r[0];
    pos[1] = (h - m) * k[1] + r[1];
    sub_1405e3160();
    float scale = m * GB_G(float, 0x140c7cf60);
    std::uint64_t packed;
    std::memcpy(&packed, pos, 8);
    sub_1402c8710(self, id, &packed, scale, color, 0);
    sub_1405e3160();
    return 1;
}

std::uint32_t sub_140541330(char** self, const std::uint32_t* pid, const float* r,
                            const std::uint32_t* prgba) {
    char* a = *self;
    if (*reinterpret_cast<std::uint8_t*>(a + 0xedbc) == 0) return 0;
    std::uint32_t id = *pid;
    if (id == 0) return 0;
    char* b = *reinterpret_cast<char**>(a + 0xeb88);
    char* e = *reinterpret_cast<char**>(a + 0xeb90);
    std::uint64_t count = static_cast<std::uint64_t>((e - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(id) >= count) return 0;
    return sub_140541280(a + 0xeb80, id, r, *prgba);
}

// Same as above, but the rect comes from four corner points (x/y pairs).
std::uint32_t sub_140541380(char** self, const std::uint32_t* pid, const float* q,
                            const std::uint32_t* prgba) {
    char* a = *self;
    std::uint32_t ok = *reinterpret_cast<std::uint8_t*>(a + 0xedbc);
    if (static_cast<std::uint8_t>(ok) == 0) return ok;
    float x0 = q[6] < q[0] ? q[6] : q[0];
    float y1 = q[7] > q[5] ? q[7] : q[5];
    float y0 = q[3] < q[1] ? q[3] : q[1];
    std::uint32_t id = *pid;
    std::uint32_t rgba = *static_cast<const volatile std::uint32_t*>(prgba);
    float x1 = q[4] > q[2] ? q[4] : q[2];
    float rect[4];
    rect[3] = y1 - y0;
    rect[2] = x1 - x0;
    rect[0] = x0;
    rect[1] = y0;
    if (id == 0) return 0;
    char* b = *reinterpret_cast<char**>(a + 0xeb88);
    char* e = *reinterpret_cast<char**>(a + 0xeb90);
    std::uint64_t count = static_cast<std::uint64_t>((e - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(id) >= count) return 0;
    sub_140541280(a + 0xeb80, id, rect, rgba);
    return ok;
}

std::uint64_t sub_140541470(char* p) { return sub_14049df30(p + 0x10); }

std::uint64_t sub_140541480(char* self) {
    char** h = *reinterpret_cast<char***>(self + 0x890);
    if (h != nullptr) {
        char* o = *h;
        o[0x22a] = 1;
        if (o[0x22c] != 0) {
            o[0x22d] = 1;
        } else {
            sub_1406e4110(o, 0);
            char** q = *reinterpret_cast<char***>(o + 0xd0);
            if (q != nullptr) {
                char* t = *q;
                if (t[0x92] != 0)
                    t[0x93] = 1;
                else
                    sub_14071df70(t);
            }
        }
    }
    void* p = *reinterpret_cast<void**>(self + 0x898);
    if (p != nullptr) sub_140495e30(p);
    p = *reinterpret_cast<void**>(self + 0x8c8);
    if (p != nullptr) sub_14049e5b0(p);
    p = *reinterpret_cast<void**>(self + 0x8a8);
    *reinterpret_cast<std::uint16_t*>(self + 0x8e0) = 0;
    if (p != nullptr) return sub_140677da0(p);
    return 0;
}

}  // namespace gt::app

GB_HOOK(0x14053fe80, gt::app::sub_14053fe80)
GB_HOOK(0x14053feb0, gt::app::sub_14053feb0)
GB_HOOK(0x14053fef0, gt::app::sub_14053fef0)
GB_HOOK(0x14053ff30, gt::app::sub_14053ff30)
GB_HOOK(0x14053ff70, gt::app::sub_14053ff70)
// 0x14053ffb0 not hooked: 1-byte entry, no room for the patch
// 0x14053ffc0 not hooked: 1-byte entry, no room for the patch
GB_HOOK(0x14053ffd0, gt::app::sub_14053ffd0)
GB_HOOK(0x140540010, gt::app::sub_140540010)
GB_HOOK(0x140540050, gt::app::sub_140540050)
GB_HOOK(0x140540090, gt::app::sub_140540090)
GB_HOOK(0x1405400a0, gt::app::sub_1405400a0)
GB_HOOK(0x1405400b0, gt::app::sub_1405400b0)
GB_HOOK(0x1405400c0, gt::app::sub_1405400c0)
GB_HOOK(0x1405400d0, gt::app::sub_1405400d0)
GB_HOOK(0x140540160, gt::app::sub_140540160)
GB_HOOK(0x140540230, gt::app::sub_140540230)
GB_HOOK(0x140540280, gt::app::sub_140540280)
GB_HOOK(0x140540430, gt::app::sub_140540430)
GB_HOOK(0x140540b10, gt::app::sub_140540b10)
GB_HOOK(0x140540b20, gt::app::sub_140540b20)
GB_HOOK(0x140540b70, gt::app::sub_140540b70)
GB_HOOK(0x140540c50, gt::app::sub_140540c50)
GB_HOOK(0x140540d10, gt::app::sub_140540d10)
GB_HOOK(0x140541110, gt::app::sub_140541110)
GB_HOOK(0x140541280, gt::app::sub_140541280)
GB_HOOK(0x140541330, gt::app::sub_140541330)
GB_HOOK(0x140541380, gt::app::sub_140541380)
GB_HOOK(0x140541470, gt::app::sub_140541470)
GB_HOOK(0x140541480, gt::app::sub_140541480)
