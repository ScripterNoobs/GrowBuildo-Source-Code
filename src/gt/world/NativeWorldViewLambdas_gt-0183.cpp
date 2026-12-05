// gt-0183 (batch index 182, 0x140278fa0 .. 0x14027c7b2): std::function
// invokers/managers of NativeWorldView lambdas (UpdateReceiver, the native
// actor "setter" lambdas, UpdatePacketSender, original action creators,
// surface/tile-map helpers) and the lazily constructed application singleton
// accessors used by audio code.
//
// Translated from out/cache/text.dis (Hex-Rays only as a hint).  Exception
// landing pads were checked against the LSDA call-site tables of each function
// and are reproduced with RAII guards (string disposal, vector storage,
// local std::map / std::function destruction, exception-object release).
//
// Conventions used below:
//  * a std::function object at X: _Any_data at X, manager at X+0x10, invoker
//    at X+0x18; calling it with an empty manager throws bad_function_call.
//  * std::map<int,T*> node: left +0x10, right +0x18, key +0x20, value +0x28;
//    the map object's header is at map+0x8, root at map+0x10.
//  * "resolved" actor data: *(obj+0x1200) when non-null, otherwise obj.
#include <bit>
#include <cstdint>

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
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);        // string(const char*, const alloc&)
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct
void sub_140aecde0(std::uint8_t insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");

// original code
void* sub_140008d50();                                            // application singleton
void sub_1400111d0(void* app);                                    // application object constructor
void sub_1400057b0(void* counter);                                // shared count release
void sub_14016d9a0(void* vec, std::uint8_t flag);
void* sub_14035cb50(void* gl);
void sub_140252af0(void* node);                                   // _Rb_tree::_M_erase
void* sub_140251da0(void* map, void* hint, void* key_tuple);      // map<int,..>::_M_emplace_hint_unique
void* sub_140242250(void* map, void* hint, void* key_tuple);      // map<int,..>::_M_emplace_hint_unique
void* sub_1402520d0(void* map, void* hint, void* key_tuple);      // map<int,..>::_M_emplace_hint_unique
void* sub_1407e3b80(void* out, void* src);
void sub_140204da0(void* a, void* b);
std::uint64_t sub_1401f2710(void* a, void* b, std::int32_t c, std::int32_t d);
std::uint64_t sub_1401f2fb0(void* a, void* b, std::int32_t c, std::int32_t d);
std::uint64_t sub_1401f1c40(void* a, void* b);
std::uint64_t sub_1401ef2a0(void* a, void* b);
std::uint64_t sub_1401edf80(void* a, void* b, void* c);
std::uint64_t sub_1401efaf0(void* a, void* b, void* c);
std::uint64_t sub_1401f0ac0(void* a, void* b, void* c);
std::uint64_t sub_1401f11c0(void* a, void* b, void* c, void* d, std::int32_t e, std::int32_t f,
                            std::int32_t g);
void sub_1401cd0c0(void* a, void* b, void* c, void* d, void* e);
void sub_1401c9c70(void* a, void* b, void* c, void* d, std::int32_t e, std::int32_t f);
void sub_14021c0f0(void* a, void* b, std::int32_t c, void* d, std::int32_t e);
void sub_1407907d0(void* a);
void sub_1407915a0(void* a, std::int32_t b);
std::uint64_t sub_1407ca810(void* a, std::uint32_t off, std::uint32_t value);
std::int32_t sub_1407ca770(void* a, std::uint32_t off);
std::uint32_t sub_14073e870(const void* p);                       // *(u32*)p
void sub_14073e880(void* p, std::uint32_t v);                     // *(u32*)p = v
std::uint32_t sub_14073e890(const void* p);                       // *(u32*)(*(p+0x38)+0xc)
std::uint32_t sub_14073eb40(void* rec, std::uint64_t idx);        // checked byte read
std::uint32_t sub_14073eba0(void* rec, std::uint64_t idx);        // checked u32 read
void sub_14078f310(void* a, std::int32_t which, std::uint32_t v);
void* sub_14079bfb0(std::uint32_t a, std::uint64_t b, void* c, std::int32_t x, std::int32_t y);
float sub_1407e1d90(void* a, std::uint32_t off);
std::uint32_t sub_1407e21d0(void* a, std::uint32_t off);
void sub_1407e2220(void* a, std::uint32_t off, std::uint32_t v);
void* sub_1407e22c0(void* a);
void sub_1407a01b0(void* a, float x, float y, void* out, std::uint32_t e, std::int32_t f, void* g);
std::uint32_t sub_1407b1a10(void* a, std::uint32_t b, void* c, std::uint32_t d, void* e);
void sub_1407ab350(void* a, void* b, void* c);
std::uint64_t sub_14077db10(void* a, std::uint32_t b, std::uint32_t c, std::uint32_t d, void* e,
                            std::int32_t f, std::int32_t g, std::int32_t h, std::int32_t i);
std::uint64_t sub_1405c0d60(const char* fmt, ...);
std::uint32_t sub_14075f4c0(void* a, std::uint32_t b, std::int32_t c);
float sub_14075f560(void* a, float b, float c);
float sub_1401911b0(float a, float b);
float sub_1401912c0(float a, float b);
float sub_140191370(float a, float b);
void sub_140832b30(void* lambda, float v);
void sub_14024f930();  // std::function invoker (address only)
}

namespace gt::world {

namespace {

template <class T> inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline float Bits(std::uint32_t v) { return std::bit_cast<float>(v); }
inline std::uint32_t Raw(float v) { return std::bit_cast<std::uint32_t>(v); }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogic(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalid(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] inline void MapAtFail() { sub_140b99a80(GB_GP(const char, 0x140c0a960)); }  // "map::at"

// std::map<int, ...>::lower_bound over the tree whose header is `hdr`.
inline char* LowerBound(char* hdr, std::int32_t key) {
    char* y = hdr;
    char* x = F<char*>(hdr, 0x8);
    while (x != nullptr) {
        if (F<std::int32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

// map.at(key) node (throws "map::at" when absent).  `map` is the map object.
inline char* MapAtNode(char* map, std::int32_t key) {
    char* hdr = map + 0x8;
    if (F<char*>(hdr, 0x8) == nullptr) MapAtFail();
    char* y = LowerBound(hdr, key);
    if (y == hdr || key < F<std::int32_t>(y, 0x20)) MapAtFail();
    return y;
}

using EmplaceFn = void* (*)(void*, void*, void*);

// map[key] node: lower_bound + _M_emplace_hint_unique(hint, piecewise, {key}).
inline char* MapIndex(char* map, std::int32_t* keyp, EmplaceFn emplace) {
    char* hdr = map + 0x8;
    std::int32_t key = *keyp;
    char* y = LowerBound(hdr, key);
    if (y == hdr || key < F<std::int32_t>(y, 0x20)) {
        std::int32_t* tuple = keyp;
        y = static_cast<char*>(emplace(map, y, &tuple));
    }
    return y;
}

inline char* Resolved(char* obj) {
    char* r = F<char*>(obj, 0x1200);
    return r != nullptr ? r : obj;
}

// std::function object at `fn`: throw bad_function_call when empty.
inline void FnCheck(char* fn) {
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
}
template <class Sig> inline Sig* FnInv(char* fn) { return F<Sig*>(fn, 0x18); }

// libstdc++ std::string layout (GCC __cxx11 ABI).
struct GStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(GStr) == 0x20);

struct StrGuard {
    GStr* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Native-actor setter prologue shared by the UpdateReceiver lambdas: the
// owner captured in cap[0][0] must still be the actor's +0xe0 owner.
inline char** SetterPrologue(void* const* fn, char* actor) {
    char** cap = static_cast<char**>(*fn);
    char** o = reinterpret_cast<char**>(cap[0]);
    if (F<char*>(actor, 0xe0) != o[0]) ThrowLogic(GB_GP(const char, 0x140c0ac60));
    sub_140204da0(o[2], o[1]);
    return cap;
}

struct ByteVec {
    char* b;
    char* e;
    char* c;
};

struct VecGuard {
    ByteVec* v;
    ~VecGuard() {
        if (v != nullptr && v->b != nullptr)
            sub_140af1ff0(v->b, static_cast<std::uint64_t>(v->c - v->b));
    }
};

// Lazily constructed application singleton (.refptr slot 0x140d04b70).
struct DeleteGuard {
    void* p;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};

inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140278fa0: builds a byte vector from the (data,size) pair returned by the
// std::function held at *holder (invoked with 3), then post-processes it.
ByteVec* sub_140278fa0(ByteVec* out, char* const* holder) {
    char* fn = *holder;
    std::int32_t arg = 3;
    if (F<void*>(fn, 0x30) == nullptr) sub_140b99cb0();
    char** src = F<char** (*)(char*, std::int32_t*)>(fn, 0x38)(fn + 0x20, &arg);
    std::uint64_t n = reinterpret_cast<std::uint64_t>(src[1]);
    char* end;
    if (n != 0) {
        char* data = src[0];
        char* p = static_cast<char*>(sub_140af2030(n));
        end = p + n;
        out->e = p;
        out->b = p;
        out->c = end;
        gb_memcpy(p, data, n);
    } else {
        out->b = nullptr;
        end = nullptr;
        out->c = nullptr;
    }
    out->e = end;
    {
        VecGuard g{out};
        sub_14016d9a0(out, 0);
        g.v = nullptr;
    }
    return out;
}

// ---------------------------------------------------------------------------
// 0x140279050: resolves the TileMap owner retained for World+8: builds a
// one-entry local std::map<u64, void*> {cap[1] -> cap[2]+0x1960} and a local
// std::function (manager *0x140c0f9b0, invoker 0x14024f930), then looks up the
// GameLogic singleton field's key in the local map.
namespace {
struct LocalMap {
    std::uint64_t cmp;
    std::int32_t color;
    std::uint32_t pad;
    char* parent;
    char* left;
    char* right;
    std::uint64_t count;
};
struct LocalMapGuard {
    LocalMap* m;
    ~LocalMapGuard() { sub_140252af0(m->parent); }
};
struct LocalFn {
    void* store[2];
    void* mgr;
    void* inv;
};
struct LocalFnGuard {
    LocalFn* f;
    ~LocalFnGuard() {
        if (f->mgr != nullptr)
            reinterpret_cast<void (*)(void*, void*, std::int32_t)>(f->mgr)(f, f, 3);
    }
};
}  // namespace

void* sub_140279050(void* const* fn) {
    char** cap = static_cast<char**>(*fn);
    void* key0 = cap[1];
    char* val0 = cap[2] + 0x1960;
    LocalMap m;
    m.color = 0;
    m.parent = nullptr;
    m.left = reinterpret_cast<char*>(&m.color);
    m.right = reinterpret_cast<char*>(&m.color);
    m.count = 0;
    LocalMapGuard mg{&m};
    char* node = static_cast<char*>(sub_140af2030(0x30));
    F<void*>(node, 0x20) = key0;
    F<char*>(node, 0x28) = val0;
    sub_140aecde0(1, node, &m.color, &m.color);
    LocalFn f;
    f.store[1] = nullptr;
    ++m.count;
    char* gl = *reinterpret_cast<char**>(cap[0]);
    f.store[0] = gl;
    f.mgr = GB_G(void*, 0x140c0f9b0);
    f.inv = reinterpret_cast<void*>(&sub_14024f930);
    LocalFnGuard fg{&f};
    char* field = *static_cast<char**>(sub_14035cb50(F<void*>(gl, 0x1900)));
    if (field == nullptr) ThrowInvalid(GB_GP(const char, 0x140c0ac08));
    char* hdr = reinterpret_cast<char*>(&m.color);
    char* x = m.parent;
    if (x != nullptr) {
        std::uint64_t key = F<std::uint64_t>(field, 0x8);
        char* y = hdr;
        while (x != nullptr) {
            if (F<std::uint64_t>(x, 0x20) < key) {
                x = F<char*>(x, 0x18);
            } else {
                y = x;
                x = F<char*>(x, 0x10);
            }
        }
        if (y != hdr && !(key < F<std::uint64_t>(y, 0x20)) && key != 0) {
            void* v = F<void*>(y, 0x28);
            if (v != nullptr) return v;
        }
    }
    ThrowInvalid(GB_GP(const char, 0x140c0ac30));
}

// ---------------------------------------------------------------------------
// 0x140279280: rectangle bounds of the retained native avatar for a's key:
// map.at(key) in *a2 +0x1b10, value +0x12b8 -> 0x1407e3b80.
void* sub_140279280(void* out, char* const* a2, char* a3) {
    char* o = *a2;
    char* y = MapAtNode(o + 0x1b10, F<std::int32_t>(a3, 0x20));
    sub_1407e3b80(out, F<void*>(F<char*>(y, 0x28), 0x12b8));
    return out;
}

// 0x140279320
void* sub_140279320(void* out, void* /*a2*/, void* a3) {
    sub_1407e3b80(out, a3);
    return out;
}

// 0x140279340 / 0x1402793d0 / 0x140279460: setter lambdas.
std::uint64_t sub_140279340(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    return sub_1401f2710(cap[2], cap[1], 1, 1);
}

std::uint64_t sub_1402793d0(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    return sub_1401f2fb0(cap[2], cap[1], 1, 1);
}

std::uint64_t sub_140279460(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    return sub_1401f2fb0(cap[2], cap[1], 0, 1);
}

// 0x1402794f0
std::uint64_t sub_1402794f0(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    char* b = cap[1];
    F<std::int32_t>(b, 0x32c) += 1;
    return sub_1401f1c40(cap[2], b);
}

// 0x140279580
std::uint64_t sub_140279580(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    char* view = cap[2];
    char* b = cap[1];
    MapAtNode(view + 0x1b10, F<std::int32_t>(b, 0x20));
    return sub_1401ef2a0(view, b);
}

// 0x140279670
std::uint64_t sub_140279670(void* const* fn, char* actor, void* a3) {
    char** cap = SetterPrologue(fn, actor);
    return sub_1401edf80(cap[2], cap[1], a3);
}

// 0x140279700
std::uint64_t sub_140279700(void* const* fn, void* a2, void* const* a3) {
    return sub_1401efaf0(*fn, a2, *a3);
}

// 0x140279710
std::uint32_t sub_140279710(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    char* a1470 = F<char*>(cap[1], 0x1470);
    if (F<std::uint8_t>(Resolved(a1470), 0xe24) == 6) *reinterpret_cast<std::uint8_t*>(cap[2]) = 1;
    char* view = cap[4];
    char* st = cap[3];
    char* y = MapAtNode(view + 0x1b10, F<std::int32_t>(st, 0x20));
    char* av = F<char*>(y, 0x28);
    char* r12 = F<char*>(av, 0x1470);
    char* r = F<char*>(r12, 0x1200);
    bool hit;
    if (r != nullptr) {
        hit = F<std::uint8_t>(r, 0xe24) == 6;
    } else {
        hit = F<std::uint8_t>(r12, 0xe24) == 6;
        r = r12;
    }
    if (hit) {
        F<std::uint8_t>(r, 0xe24) = 0;
        const std::int32_t* tbl = GB_GP(const std::int32_t, 0x140c0f4f0);
        for (const std::int32_t* p = tbl; p != tbl + 6; ++p)
            sub_1407ca810(r12, static_cast<std::uint32_t>(*p), 0);
        sub_1407ca810(r12, 0xec0, 0x3c23d70a);
        sub_1407ca810(r12, 0xec4, 0x3c23d70a);
        char* q = Resolved(r12);
        if (F<std::uint16_t>(q, 0) == 0x12d4) F<std::uint8_t>(q, 0x115c) = 1;
    }
    sub_1407907d0(av);
    F<std::uint8_t>(st, 0x2ca) = F<std::uint8_t>(F<char*>(av, 0x1488), 0x74);
    char* d = MapIndex(view + 0x478, &F<std::int32_t>(st, 0x20), &sub_140251da0);
    char* c = F<char*>(av, 0x1470);
    F<std::int32_t>(d, 0x2c) += 1;
    F<std::uint32_t>(d, 0x34) = F<std::uint8_t>(Resolved(c), 0xe24);
    std::uint32_t v = (F<std::uint32_t>(d, 0x40) << 4) | 4;
    F<std::uint32_t>(d, 0x40) = v;
    return v;
}

// 0x1402799c0
std::uint32_t sub_1402799c0(void* const* fn, char* actor, std::uint16_t* a3) {
    char** cap = SetterPrologue(fn, actor);
    std::uint16_t w = *a3;
    char* b = cap[1];
    char* view = cap[4];
    void* c3 = cap[3];
    std::uint32_t lo = w & 0xff;
    F<std::int32_t>(b, 0x334) += 1;
    std::uint32_t hi = w >> 8;
    F<std::uint32_t>(b, 0x33c) = lo;
    F<std::uint32_t>(b, 0x344) = lo;
    F<std::uint32_t>(b, 0x340) = hi;
    F<std::uint32_t>(b, 0x348) = hi;
    sub_1401cd0c0(view, cap[2], b, c3, a3);
    std::int32_t* keyp = &F<std::int32_t>(b, 0x20);
    std::int32_t cnt = F<std::int32_t>(b, 0x334);
    char* d = MapIndex(view + 0x9128, keyp, &sub_140242250);
    F<std::int32_t>(d, 0x24) = cnt;
    char* d2 = MapIndex(view + 0x478, keyp, &sub_140251da0);
    std::uint32_t v = (F<std::uint32_t>(d2, 0x40) << 4) | 6;
    F<std::uint32_t>(d2, 0x40) = v;
    return v;
}

// 0x140279b90
std::uint32_t sub_140279b90(void* const* fn, char* actor, std::uint16_t* a3, std::int32_t* a4) {
    std::int32_t a4v = *a4;
    char** cap = SetterPrologue(fn, actor);
    std::uint16_t w = *a3;
    char* view = cap[4];
    void* c3 = cap[3];
    char* b = cap[2];
    std::uint32_t hi = w >> 8;
    std::uint32_t lo = w & 0xff;
    if (F<std::uint8_t>(b, 0x78) != 0) F<std::uint32_t>(b, 0x2cc) |= 0xc00;
    F<std::int32_t>(b, 0x330) += 1;
    F<std::int32_t>(b, 0x2e0) = a4v;
    F<std::uint32_t>(b, 0x340) = hi;
    F<std::uint32_t>(b, 0x348) = hi;
    F<std::uint32_t>(b, 0x33c) = lo;
    F<std::uint32_t>(b, 0x344) = lo;
    sub_1401c9c70(view, b, c3, a3, a4v, 1);
    std::int32_t* keyp = &F<std::int32_t>(b, 0x20);
    std::int32_t cnt = F<std::int32_t>(b, 0x330);
    char* d = MapIndex(view + 0x9158, keyp, &sub_140242250);
    F<std::int32_t>(d, 0x24) = cnt;
    char* d2 = MapIndex(view + 0x478, keyp, &sub_140251da0);
    std::uint32_t v = (F<std::uint32_t>(d2, 0x40) << 4) | 7;
    F<std::uint32_t>(d2, 0x40) = v;
    return v;
}

// 0x140279da0
std::uint64_t sub_140279da0(void* const* fn, char* actor, std::int32_t* a3, std::int32_t* a4,
                            std::int32_t* a5) {
    std::int32_t v4 = *a4;
    std::int32_t v3 = *a3;
    std::int32_t v5 = *a5;
    char** cap = SetterPrologue(fn, actor);
    return sub_1401f11c0(cap[4], cap[1], cap[2], cap[3], v3, v4, v5);
}

// 0x140279e50
std::uint32_t sub_140279e50(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    char* view = cap[4];
    char* st = cap[2];
    std::int32_t before = F<std::int32_t>(view, 0x1a4c);
    sub_14021c0f0(view, cap[1], F<std::int32_t>(st, 0x20), cap[3], 1);
    std::int32_t* keyp = &F<std::int32_t>(st, 0x20);
    char* d = MapIndex(view + 0x478, keyp, &sub_140251da0);
    F<std::int32_t>(d, 0x24) += 1;
    char* y = MapAtNode(view + 0x1b10, *keyp);
    char* c = F<char*>(F<char*>(y, 0x28), 0x1470);
    F<std::uint32_t>(d, 0x34) = F<std::uint8_t>(Resolved(c), 0xe24);
    F<std::int32_t>(d, 0x38) += F<std::int32_t>(view, 0x1a4c) - before;
    std::uint32_t v = (F<std::uint32_t>(d, 0x40) << 4) | 2;
    F<std::uint32_t>(d, 0x40) = v;
    return v;
}

// 0x14027a040
std::uint8_t* sub_14027a040(void* const* fn, char* actor) {
    char** cap = SetterPrologue(fn, actor);
    char* view = cap[2];
    char* st = cap[1];
    char* y = MapAtNode(view + 0x1b10, F<std::int32_t>(st, 0x20));
    char* av = F<char*>(y, 0x28);
    sub_1407915a0(av, 0);
    std::int32_t n = F<std::int32_t>(st, 0x320);
    F<std::uint8_t>(st, 0x2f4) = 0;
    std::int32_t n1 = n + 1;
    F<std::int32_t>(st, 0x320) = n1;
    std::int32_t* keyp = &F<std::int32_t>(st, 0x20);
    char* d = MapIndex(view + 0x1df0, keyp, &sub_1402520d0);
    F<std::int32_t>(d, 0x28) = n1;
    F<std::uint8_t>(st, 0x2ca) = F<std::uint8_t>(F<char*>(av, 0x1488), 0x74);
    char* d2 = MapIndex(view + 0x478, keyp, &sub_140251da0);
    char* c = F<char*>(av, 0x1470);
    F<std::int32_t>(d2, 0x28) += 1;
    F<std::uint32_t>(d2, 0x34) = F<std::uint8_t>(Resolved(c), 0xe24);
    F<std::uint32_t>(d2, 0x40) = (F<std::uint32_t>(d2, 0x40) << 4) | 3;
    std::uint8_t* flag = reinterpret_cast<std::uint8_t*>(cap[3]);
    *flag = 1;
    return flag;
}

// 0x14027a2c0
std::uint64_t sub_14027a2c0(void* const* fn, char* actor, void* a3) {
    char** cap = SetterPrologue(fn, actor);
    return sub_1401f0ac0(cap[2], cap[1], a3);
}

// ---------------------------------------------------------------------------
// 0x14027a350: NativeWorldView::UpdateReceiver lambda applying an avatar
// update packet (a3 = packet, a5 = previous/state packet) to the receiver a2
// through the std::function table captured in cap[2] ("SetVisualState").
namespace {
struct UpdPacket {
    std::uint8_t raw[0x38];
    void* data;
    ByteVec ext;
};
static_assert(sizeof(UpdPacket) == 0x58);
struct UpdPacketGuard {
    UpdPacket* p;
    ~UpdPacketGuard() {
        if (p->ext.b != nullptr)
            sub_140af1ff0(p->ext.b, static_cast<std::uint64_t>(p->ext.c - p->ext.b));
    }
};
struct Rect4 {
    float x0, y0, x1, y1;
};

// std::map<u64, T> at fb+0x70 (header +0x78): node for key or "map::at".
inline char* U64MapAt(char* fb, std::uint64_t key) {
    char* hdr = fb + 0x78;
    char* x = F<char*>(fb, 0x80);
    if (x == nullptr) MapAtFail();
    char* y = hdr;
    while (x != nullptr) {
        if (F<std::uint64_t>(x, 0x20) >= key) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    if (y == hdr || key < F<std::uint64_t>(y, 0x20)) MapAtFail();
    return y;
}

inline void Call2(char* fn, void* a) {
    FnCheck(fn);
    FnInv<void(char*, void*)>(fn)(fn, a);
}
}  // namespace

float* sub_14027a350(void* const* fn, char* a2, char* a3, void* /*a4*/, char* a5) {
    char** cap = static_cast<char**>(*fn);
    char* c1 = cap[1];
    F<std::int32_t>(cap[0], 0) += 1;
    const float* g = GB_G(float*, 0x140d05250);
    float half = 0.5f * g[3];
    F<float>(c1, 0x14) = g[0] - half;
    char* fb = cap[2];
    std::uint32_t fl = sub_14073e890(a5);
    char* e0 = F<char*>(a2, 0xe0);
    if ((fl & 4) != 0) {
        char* r13 = F<char*>(a5, 0x38);
        std::uint32_t v18 = sub_14073e870(r13 + 0x18);
        if (e0 == nullptr) {
            F<std::uint32_t>(a2, 0x78) = v18;
            F<std::uint32_t>(a2, 0x7c) = sub_14073e870(r13 + 0x1c);
        } else {
            F<std::uint32_t>(e0, 0x4) = v18;
            std::uint32_t v1c = sub_14073e870(F<char*>(a5, 0x38) + 0x1c);
            char* c = F<char*>(a2, 0xe0);
            if (c == nullptr)
                F<std::uint32_t>(a2, 0x7c) = v1c;
            else
                sub_14078f310(c, 8, v1c);
        }
    } else {
        char* r13 = F<char*>(a3, 0x38);
        float y1c = Bits(sub_14073e870(r13 + 0x1c));
        float x18 = Bits(sub_14073e870(r13 + 0x18));
        if (e0 == nullptr) {
            F<float>(a2, 0xd0) = x18 - F<float>(a2, 0x78);
            F<float>(a2, 0xd4) = y1c - F<float>(a2, 0x7c);
        } else {
            float t4 = Bits(sub_14073e870(e0 + 0x4));
            float t8 = Bits(sub_14073e870(e0 + 0x8));
            F<float>(e0, 0x10c) = x18 - t4;
            float d = y1c - t8;
            char* c = F<char*>(a2, 0xe0);
            if (c == nullptr)
                F<float>(a2, 0xd4) = d;
            else
                F<float>(c, 0x110) = d;
        }
    }

    {
        char* recv;
        if (F<void*>(fb, 0xf0) != nullptr)
            recv = FnInv<char*(char*, char*)>(fb + 0xe0)(fb + 0xe0, a2);
        else
            recv = F<char*>(a2, 0xb8);
        if (recv == nullptr) ThrowInvalid(GB_GP(const char, 0x140c0ac88));
        FnCheck(fb + 0x10);
        std::int32_t* now = FnInv<std::int32_t*(char*)>(fb + 0x10)(fb + 0x10);
        float* base = F<float*>(fb, 0);
        float x = -0.5f * base[3];
        x = x + base[0];
        std::int32_t lim;
        if (__builtin_isnan(x)) {
            lim = 0;
        } else if (x >= 2147483648.0f) {
            lim = 0x7fffffff;
        } else if (-2147483648.0f >= x) {
            goto L52d;
        } else {
            lim = static_cast<std::int32_t>(x);
        }
        if (!(*now - F<std::int32_t>(recv, 0x1d4) < lim)) goto L52d;
    }

    // Fresh visual state.
    {
        float f = sub_1407e1d90(a2, 200);
        char* r12 = F<char*>(a3, 0x38);
        float v = Bits(sub_14073e870(r12 + 0x20));
        float h = 0.5f * f + v;
        char* e = F<char*>(a2, 0xe0);
        std::uint8_t* dst4;
        if (e == nullptr) {
            float s = f + v;
            F<float>(a2, 0x88) = h;
            F<float>(a2, 0xc8) = s;
            goto Lstatic;
        }
        F<float>(e, 0xbc) = h;
        e = F<char*>(a2, 0xe0);
        {
            float s = f + v;
            if (e == nullptr) {
                r12 = F<char*>(a3, 0x38);
                F<float>(a2, 0xc8) = s;
                goto Lstatic;
            }
            F<float>(e, 0xc4) = s;
        }
        {
            char* r13 = F<char*>(a2, 0xe0);
            r12 = F<char*>(a3, 0x38);
            if (r13 == nullptr) goto Lstatic;
            float q = Bits(sub_14073e870(r12 + 0x24));
            float w = F<float>(r13, 0xd8);
            float m1 = 0.5f * w + q;
            float m0 = q + w;
            F<float>(r13, 0xcc) = m1;
            e = F<char*>(a2, 0xe0);
            if (e == nullptr) {
                F<float>(a2, 0xcc) = m0;
                fl = sub_14073e890(a3);
                dst4 = reinterpret_cast<std::uint8_t*>(a2 + 0xa0);
            } else {
                F<float>(e, 0xd4) = m0;
                fl = sub_14073e890(a3);
                char* d = F<char*>(a2, 0xe0);
                dst4 = d != nullptr ? reinterpret_cast<std::uint8_t*>(d + 0x85)
                                    : reinterpret_cast<std::uint8_t*>(a2 + 0xa0);
            }
            goto Lflags;
        }
    Lstatic: {
        float w = F<float>(a2, 0x94);
        float q = Bits(sub_14073e870(r12 + 0x24));
        float m1 = 0.5f * w + q;
        float m0 = q + w;
        F<float>(a2, 0x90) = m1;
        F<float>(a2, 0xcc) = m0;
        fl = sub_14073e890(a3);
        dst4 = reinterpret_cast<std::uint8_t*>(a2 + 0xa0);
    }
    Lflags:
        *dst4 = static_cast<std::uint8_t>((fl >> 4) & 1);
        {
            char* d = F<char*>(a2, 0xe0);
            std::uint8_t* p = d != nullptr ? reinterpret_cast<std::uint8_t*>(d + 0xb8)
                                           : reinterpret_cast<std::uint8_t*>(a2 + 0xa1);
            *p = static_cast<std::uint8_t>((fl >> 5) & 1);
            d = F<char*>(a2, 0xe0);
            p = d != nullptr ? reinterpret_cast<std::uint8_t*>(d + 0xb9)
                             : reinterpret_cast<std::uint8_t*>(a2 + 0xa2);
            *p = static_cast<std::uint8_t>((fl >> 17) & 1);
            d = F<char*>(a2, 0xe0);
            p = d != nullptr ? reinterpret_cast<std::uint8_t*>(d + 0xba)
                             : reinterpret_cast<std::uint8_t*>(a2 + 0xdc);
            *p = static_cast<std::uint8_t>((fl >> 18) & 1);
            d = F<char*>(a2, 0xe0);
            p = d != nullptr ? reinterpret_cast<std::uint8_t*>(d + 0xbb)
                             : reinterpret_cast<std::uint8_t*>(a2 + 0xdd);
            *p = static_cast<std::uint8_t>((fl >> 19) & 1);
        }
        if ((fl & 0x200000) != 0) {
            Call2(fb + 0x160, a2);
        } else {
            char* d = F<char*>(a2, 0xe0);
            if (d != nullptr) {
                if (F<std::uint8_t>(d, 0x1054) == 0x13) F<std::uint8_t>(d, 0x1054) = 2;
            } else {
                if (F<std::uint8_t>(a2, 0xa3) == 0x13) F<std::uint8_t>(a2, 0xa3) = 2;
            }
        }
    }

L52d:
    fl = sub_14073e890(a3);
    if ((fl & 0x40) != 0) {
        Call2(fb + 0x180, a2);
        fl = sub_14073e890(a3);
    }
    if ((fl & 0x10000) != 0) {
        Call2(fb + 0x1a0, a2);
        fl = sub_14073e890(a3);
    }
    if ((fl & 0x80) != 0) {
        Call2(fb + 0x1c0, a2);
        fl = sub_14073e890(a3);
    }
    if ((fl & 0x1000) != 0) {
        Call2(fb + 0x1e0, a2);
        fl = sub_14073e890(a3);
    }
    if ((fl & 0x200) != 0) {
        FnCheck(fb + 0x30);
        char* src = FnInv<char*(char*)>(fb + 0x30)(fb + 0x30);
        char* r12 = F<char*>(a5, 0x38);
        std::int32_t tx = static_cast<std::int32_t>(sub_14073e870(r12 + 0x2c));
        std::int32_t ty = static_cast<std::int32_t>(sub_14073e870(r12 + 0x30));
        char* tile = static_cast<char*>(sub_14079bfb0(F<std::uint32_t>(src, 0), F<std::uint32_t>(src, 4),
                                                      F<void*>(src, 8), tx, ty));
        if (tile != nullptr) {
            if (sub_1407e21d0(a2, 0x13c) != 0x45) {
                if (sub_1407e21d0(a2, 0x13c) == 0x12) {
                    FnCheck(fb + 0x260);
                    FnInv<void(char*, char*, char*)>(fb + 0x260)(fb + 0x260, a2, tile);
                    goto La656;
                }
                FnCheck(fb + 0x50);
                if (F<void*>(FnInv<char*(char*)>(fb + 0x50)(fb + 0x50), 0x10) == nullptr) goto La656;
                {
                    void* k = sub_1407e22c0(fb);
                    std::uint8_t b0;
                    if (F<void*>(fb, 0xb0) != nullptr)
                        b0 = static_cast<std::uint8_t>(
                            FnInv<std::uint64_t(char*, void*)>(fb + 0xa0)(fb + 0xa0, k));
                    else
                        b0 = F<std::uint8_t>(U64MapAt(fb, reinterpret_cast<std::uint64_t>(k)), 0x28);
                    if ((b0 & 1) != 0) goto La656;
                }
                {
                    void* k = sub_1407e22c0(fb);
                    std::uint32_t hi;
                    if (F<void*>(fb, 0xb0) != nullptr)
                        hi = static_cast<std::uint32_t>(
                            FnInv<std::uint64_t(char*, void*)>(fb + 0xa0)(fb + 0xa0, k) >> 32);
                    else
                        hi = F<std::uint32_t>(U64MapAt(fb, reinterpret_cast<std::uint64_t>(k)), 0x2c);
                    if (hi != 0) goto La656;
                }
                {
                    char* who = static_cast<char*>(sub_1407e22c0(fb));
                    if (F<void*>(fb, 0x130) != nullptr)
                        FnInv<void(char*, void*)>(fb + 0x120)(fb + 0x120, who);
                    float x0, y0, x1, y1;
                    if (F<void*>(fb, 0xd0) != nullptr) {
                        Rect4 r;
                        FnInv<void(Rect4*, char*, void*)>(fb + 0xc0)(&r, fb + 0xc0, who);
                        x0 = r.x0;
                        x1 = r.x1;
                        y0 = r.y0;
                        y1 = r.y1;
                    } else {
                        x0 = F<float>(who, 0x28);
                        y0 = F<float>(who, 0x2c);
                        x1 = F<float>(who, 0x30) + x0;
                        y1 = F<float>(who, 0x34) + y0;
                    }
                    if (!(F<float>(tile, 0xc) > x0)) goto La656;
                    if (!(x1 > F<float>(tile, 0x4))) goto La656;
                    if (!(F<float>(tile, 0x10) > y0)) goto La656;
                    if (!(y1 > F<float>(tile, 0x8))) goto La656;
                }
                {
                    void* who = sub_1407e22c0(fb);
                    float f4 = sub_1407e1d90(a2, 4);
                    float f8 = sub_1407e1d90(a2, 8);
                    float pair[2] = {f4, f8};
                    FnCheck(fb + 0x2a0);
                    FnInv<void(char*, void*, float*, char*)>(fb + 0x2a0)(fb + 0x2a0, who, pair, a2);
                    UpdPacket pkt;
                    for (std::uint8_t& c : pkt.raw) c = 0;
                    pkt.raw[0] = 0x17;
                    pkt.data = &pkt;
                    pkt.ext.b = nullptr;
                    pkt.ext.e = nullptr;
                    pkt.ext.c = nullptr;
                    UpdPacketGuard pg{&pkt};
                    std::uint32_t net = sub_1407e21d0(a2, 0x28);
                    sub_14073e880(static_cast<char*>(pkt.data) + 0x8, net);
                    sub_14073e880(static_cast<char*>(pkt.data) + 0x14, F<std::uint16_t>(tile, 0x2));
                    FnCheck(fb + 0x140);
                    FnInv<void(char*, UpdPacket*)>(fb + 0x140)(fb + 0x140, &pkt);
                }
                goto La656;
            }
        La656:
            FnCheck(fb + 0x280);
            FnInv<void(char*, char*, char*)>(fb + 0x280)(fb + 0x280, a2, tile);
        }
        fl = sub_14073e890(a3);
    }
    if ((fl & 0x400) != 0) {
        FnCheck(fb + 0x30);
        char* src = FnInv<char*(char*)>(fb + 0x30)(fb + 0x30);
        char* r12 = F<char*>(a5, 0x38);
        std::int32_t tx = static_cast<std::int32_t>(sub_14073e870(r12 + 0x2c));
        std::int32_t ty = static_cast<std::int32_t>(sub_14073e870(r12 + 0x30));
        std::uint16_t* tile = static_cast<std::uint16_t*>(sub_14079bfb0(
            F<std::uint32_t>(src, 0), F<std::uint32_t>(src, 4), F<void*>(src, 8), tx, ty));
        if (tile == nullptr) {
            GStr s;
            char alloc;
            sub_140075c40(&s, GB_GP(const char, 0x140c0acb4), &alloc);  // "All, hell naw"
            {
                StrGuard sg{&s};
                FnCheck(fb + 0x320);
                FnInv<void(char*, GStr*)>(fb + 0x320)(fb + 0x320, &s);
            }
            fl = sub_14073e890(a3);
        } else {
            std::uint32_t at = sub_14073e870(F<char*>(a5, 0x38) + 0x14);
            char* d = F<char*>(a2, 0xe0);
            bool alive = d != nullptr ? sub_14073e870(d + 0xf0) != 0 : F<void*>(a2, 0xb8) != nullptr;
            if (!alive) {
                std::uint32_t v = sub_1407e21d0(a2, 0xfc);
                v |= 0xc00;
                sub_1407e2220(a2, 0xfc, v);
            }
            std::uint16_t t = *tile;
            sub_1407e2220(a2, 0x120, at);
            sub_1407e2220(a2, 0xac, t & 0xff);
            sub_1407e2220(a2, 0xb0, t >> 8);
            std::uint32_t atv = at;
            FnCheck(fb + 0x2c0);
            FnInv<void(char*, char*, std::uint16_t*, std::uint32_t*)>(fb + 0x2c0)(fb + 0x2c0, a2, tile,
                                                                                  &atv);
            fl = sub_14073e890(a3);
        }
    }
    if ((fl & 0x8000) != 0) {
        char* r12 = F<char*>(a5, 0x38);
        std::uint32_t v30 = sub_14073e870(r12 + 0x30);
        std::uint32_t v2c = sub_14073e870(r12 + 0x2c);
        std::uint32_t v14 = sub_14073e870(r12 + 0x14);
        std::uint32_t l60 = v2c;
        std::uint32_t l5c = v14;
        std::uint32_t l64 = v30;
        FnCheck(fb + 0x2e0);
        FnInv<void(char*, char*, std::uint32_t*, std::uint32_t*, std::uint32_t*)>(fb + 0x2e0)(
            fb + 0x2e0, a2, &l5c, &l60, &l64);
        fl = sub_14073e890(a3);
    }
    if ((fl & 0x100) != 0) {
        char* r12 = F<char*>(a5, 0x38);
        std::uint32_t v18 = sub_14073e870(r12 + 0x18);
        char* c = F<char*>(a2, 0xe0);
        if (c == nullptr) {
            F<std::uint32_t>(a2, 0x78) = v18;
            F<std::uint32_t>(a2, 0x7c) = sub_14073e870(r12 + 0x1c);
        } else {
            sub_14078f310(c, 4, v18);
            std::uint32_t v1c = sub_14073e870(F<char*>(a5, 0x38) + 0x1c);
            c = F<char*>(a2, 0xe0);
            if (c == nullptr)
                F<std::uint32_t>(a2, 0x7c) = v1c;
            else
                sub_14078f310(c, 8, v1c);
        }
        Call2(fb + 0x200, a2);
        fl = sub_14073e890(a3);
        if ((fl & 0x2000) == 0) goto La9af;
    } else if ((fl & 0x2000) == 0) {
        if ((fl & 0x4000) != 0) goto La816;
        goto La866;
    }
    {
        char* d = F<char*>(a2, 0xe0);
        bool alive = d != nullptr ? sub_14073e870(d + 0xf0) != 0 : F<void*>(a2, 0xb8) != nullptr;
        if (!alive) {
            std::uint32_t v = sub_1407e21d0(a2, 0xfc);
            v |= 0x2800;
            sub_1407e2220(a2, 0xfc, v);
            std::uint8_t* life;
            if (F<void*>(fb, 0x110) != nullptr)
                life = FnInv<std::uint8_t*(char*, char*)>(fb + 0x100)(fb + 0x100, a2);
            else
                life = F<std::uint8_t*>(a2, 0xc0);
            if (life == nullptr) ThrowInvalid(GB_GP(const char, 0x140c0acc8));
            *life = 1;
        }
        Call2(fb + 0x220, a2);
        fl = sub_14073e890(a3);
    }
La9af:
    if ((fl & 0x4000) == 0) goto La861;
La816: {
    GStr s;
    char alloc;
    sub_140075c40(&s, GB_GP(const char, 0x140c0acf2), &alloc);  // "audio/object_collect.wav"
    {
        StrGuard sg{&s};
        FnCheck(fb + 0x300);
        FnInv<void(char*, char*, GStr*)>(fb + 0x300)(fb + 0x300, a2, &s);
    }
    fl = sub_14073e890(a3);
}
La861:
    if ((fl & 0x100) != 0) goto La88b;
La866:
    if ((fl & 0x280) != 0) Call2(fb + 0x240, a2);
La88b: {
    float* r = F<float*>(fb, 0x8);
    float w = r[3];
    float hw = 0.5f * w;
    r[2] = w + 1.0f;
    r[0] = hw + 1.0f;
    return r;
}
}

// ---------------------------------------------------------------------------
// 0x14027b200: activation lambda: tile at the pixel position (a3[0], a3[1])
// of the captured tile map (cap[1]+0x1960), 0 for negative coordinates.
void* sub_14027b200(void* const* cap, char* a2, float* a3) {
    if (F<void*>(a2, 0x8) != cap[0]) ThrowLogic(GB_GP(const char, 0x140c0ad10));
    float x = a3[0];
    if (0.0f > x) return nullptr;
    float y = a3[1];
    if (0.0f > y) return nullptr;
    char* w = static_cast<char*>(cap[1]);
    x = x * 0.03125f;
    std::uint32_t c0 = F<std::uint32_t>(w, 0x1960);
    std::uint32_t c1 = F<std::uint32_t>(w, 0x1964);
    void* c2 = F<void*>(w, 0x1968);
    std::int32_t xi = 0;
    if (!__builtin_isnan(x)) {
        xi = 0x7fffffff;
        if (!(x >= 2147483648.0f)) xi = static_cast<std::int32_t>(x);
    }
    y = y * 0.03125f;
    std::int32_t yi = 0;
    if (!__builtin_isnan(y)) {
        yi = 0x7fffffff;
        if (!(y >= 2147483648.0f)) yi = static_cast<std::int32_t>(y);
    }
    return sub_14079bfb0(c0, c1, c2, xi, yi);
}

// 0x14027b2f0
std::uint64_t sub_14027b2f0(void* /*fn*/, const char* const* a2, const std::uint64_t* a3) {
    return sub_1405c0d60(*a2, *a3);
}

// 0x14027b300: 1-based index of a tile pointer inside the surface's tile
// vector (+0x68/+0x70, stride 0x108).
std::uint32_t sub_14027b300(void* const* cap, const std::uintptr_t* a2) {
    std::uintptr_t p = *a2;
    char* s = static_cast<char*>(cap[0]);
    if (p != 0) {
        std::uintptr_t b = F<std::uintptr_t>(s, 0x68);
        if (!(p < b) && p < F<std::uintptr_t>(s, 0x70)) {
            std::uint32_t q = static_cast<std::uint32_t>(static_cast<std::int64_t>(p - b) >> 3);
            return q * 0xbdef7bdfu + 1;
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c0ad38));
}

// 0x14027b380
char* sub_14027b380(void* const* cap, char* a2) {
    char* w = static_cast<char*>(cap[1]);
    if (cap[0] != F<void*>(a2, 0x8)) ThrowOutOfRange(GB_GP(const char, 0x140c0ad60));
    return w + 0x1960;
}

// 0x14027b3f0
void sub_14027b3f0(void* const* a1, char* a2, const float* a3, const float* a4,
                   const std::uint32_t* a5, const std::int32_t* a6) {
    struct Out {
        std::uint64_t head;
        GStr s;
    } out;
    float x = *a3;
    float y = *a4;
    out.s.p = out.s.buf;
    void* c = *a1;
    std::int32_t v6 = *a6;
    out.s.buf[0] = 0;
    out.s.len = 0;
    std::uint32_t v5 = *a5;
    if (F<std::uint8_t>(a2, 0x84) != 0) {
        {
            StrGuard sg{&out.s};
            sub_1407a01b0(a2, x, y, &out, v5, v6, c);
            sg.s = nullptr;
        }
        if (out.s.p != out.s.buf) sub_140af1ff0(out.s.p, out.s.cap + 1);
    }
}

// 0x14027b490
std::uint32_t sub_14027b490(void* const* a1, void* a2, const std::uint32_t* a3, void* a4,
                            const std::uint32_t* a5) {
    return static_cast<std::uint8_t>(sub_1407b1a10(a2, *a3, a4, *a5, *a1));
}

// 0x14027b4c0: whether an item id still fits / how many units remain.
std::uint32_t sub_14027b4c0(void* const* a1, void* /*a2*/, const std::uint32_t* a3, std::int32_t* a4) {
    std::uint32_t id = *a3;
    if (id == 0x70 || id == 0x65a) return 1;
    char* inv = static_cast<char*>(a1[0]);
    if (id != 0) {
        char* db = static_cast<char*>(a1[1]);
        char* rec0 = F<char*>(db, 0x8);
        std::uint64_t idx = id;
        std::uint64_t cnt = static_cast<std::uint64_t>(
                                static_cast<std::int64_t>(F<char*>(db, 0x10) - rec0) >> 3) *
                            0xaf8af8af8af8af8bull;
        if (idx >= cnt) return 0;
        char* end = F<char*>(inv, 0x10);
        char* it = F<char*>(inv, 0x8);
        for (; it != end; it += 4) {
            if (static_cast<std::int32_t>(*reinterpret_cast<std::int16_t*>(it)) ==
                static_cast<std::int32_t>(id))
                break;
        }
        if (it == end) {
            *a4 = static_cast<std::uint8_t>(sub_14073eb40(rec0 + idx * 0x118, 0x62));
        } else {
            std::uint64_t off = idx * 0x118;
            if (sub_14073eba0(rec0 + off, 4) == 0x40) return 0;
            std::int32_t d = static_cast<std::int32_t>(static_cast<std::uint8_t>(
                                 sub_14073eb40(F<char*>(db, 0x8) + off, 0x62))) -
                             static_cast<std::int32_t>(F<std::uint8_t>(it, 0x2));
            *a4 = d >= 0 ? d : 0;
            return d > 0;
        }
    }
    std::int32_t n = static_cast<std::int32_t>(
        static_cast<std::int64_t>(F<char*>(inv, 0x10) - F<char*>(inv, 0x8)) >> 2);
    return F<std::int32_t>(inv, 0x4) > n;
}

// 0x14027b6c0
std::uint32_t sub_14027b6c0(void* const* a1, void* /*a2*/, void* a3, void* a4) {
    char* v = static_cast<char*>(a1[0]);
    char* o = F<char*>(v, 0x1940);
    std::int32_t before = F<std::int32_t>(o, 0xcd0);
    sub_1407ab350(a3, a4, o);
    char* v2 = static_cast<char*>(a1[0]);
    char* o2 = F<char*>(v2, 0x1940);
    std::int32_t d = F<std::int32_t>(o2, 0xcd0) - before;
    F<std::int32_t>(v2, 0x348) += d;
    if (d == 0) return 0;
    std::uint32_t r = F<std::uint32_t>(o2, 0xcd4);
    if (r != 0) F<std::int32_t>(v2, 0x34c) += 1;
    return r;
}

// 0x14027b720
std::uint64_t sub_14027b720(void* const* a1, void* /*a2*/, const std::uint16_t* a3, void* a4,
                            const std::int32_t* a5, const std::int32_t* a6, const std::int32_t* a7) {
    std::int32_t v6 = *a6;
    char* v = static_cast<char*>(a1[0]);
    std::int32_t v5 = *a5;
    std::int32_t v7 = *a7;
    char* app = static_cast<char*>(sub_140008d50());
    std::uint16_t w = a3[0];
    return sub_14077db10(v + 0x1e20, a3[1], w & 0xff, w >> 8, a4, v5 != 0, v6 != 0,
                         F<std::int32_t>(app, 0x1cc), v7);
}

// 0x14027b7c0: std::function _M_manager,
// NativeWorldView::UpdatePacketSender(...)::{lambda(unsigned int)#1}: heap
// functor of 0x18 bytes {ptr, shared count*, u64}.
std::uint64_t sub_14027b7c0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0f6a8));
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* from = static_cast<char*>(*src);
        char* p = static_cast<char*>(sub_140af2030(0x18));
        std::uint64_t q0 = F<std::uint64_t>(from, 0);
        char* cnt = F<char*>(from, 8);
        F<std::uint64_t>(p, 0) = q0;
        F<char*>(p, 8) = cnt;
        if (cnt != nullptr) {
            if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(cnt + 8), 1, __ATOMIC_ACQ_REL) ==
                0x7fffffff)
                __builtin_trap();
        }
        F<std::uint64_t>(p, 0x10) = F<std::uint64_t>(from, 0x10);
        *dest = p;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            char* cnt = F<char*>(p, 8);
            if (cnt != nullptr) sub_1400057b0(cnt);
            sub_140af1ff0(p, 0x18);
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x14027b890: original action creator: applies the action identified by
// *a2 to the actor's resolved animation data (e24 action code, e61/e62
// flags, e48/e50/e2c/e68 values via 0x1407ca810), playing sounds through the
// captured std::functions (+0x60 play, +0x80 sound-name lookup).
namespace {
struct MLaunchLambda {
    void* cap;
    float* w;
    float* y;
    float* x;
    char* b;
};
static_assert(sizeof(MLaunchLambda) == 0x28);
}  // namespace

void sub_14027b890(void* const* fn, const std::uint32_t* a2, char* obj) {
    std::uint32_t id = *a2;
    char* cap = static_cast<char*>(*fn);
    std::uint32_t v;  // value written to e48 (and e50)
    char* r;
    std::uint8_t code;

    switch (id) {
    case 0x345ed8:
        r = F<char*>(obj, 0x1200);
        if (r == nullptr) {
            code = 0xd;
            v = 0x3f800000;
            goto Lset_self_a;
        }
        F<std::uint8_t>(r, 0xe24) = 0xd;
        r = F<char*>(obj, 0x1200);
        v = 0x3f800000;
        goto LtailA;
    case 0x364640: {
        GStr s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c0ad82), &alloc);  // "audio/whistle.wav"
        {
            StrGuard sg{&s};
            std::int32_t t = sub_1407ca770(obj, 0x111c);
            FnCheck(cap + 0x60);
            FnInv<void(char*, std::int32_t*, GStr*)>(cap + 0x60)(cap + 0x60, &t, &s);
        }
        r = F<char*>(obj, 0x1200);
        if (r == nullptr) {
            code = 0x16;
            v = 0;
            goto Lset_self_a;
        }
        F<std::uint8_t>(r, 0xe24) = 0x16;
        v = 0;
        r = F<char*>(obj, 0x1200);
        goto LtailA;
    }
    case 0x3645f8:
        r = F<char*>(obj, 0x1200);
        if (r == nullptr) {
            code = 0x15;
            v = 0;
            goto Lset_self_a;
        }
        F<std::uint8_t>(r, 0xe24) = 0x15;
        r = F<char*>(obj, 0x1200);
        v = 0;
        goto LtailA;
    case 0x364c34: code = 0xa; v = 0; goto LsetB;
    case 0x364e4c: code = 0x10; v = 0; goto LsetB;
    case 0x364e04: code = 0x12; v = 0; goto LsetB;
    case 0x364e28: code = 0x18; v = 0; goto LsetB;
    case 0x364e70: code = 0xb; v = 0; goto LsetB;
    case 0x364e90: code = 0xf; v = 0; goto LsetB;
    case 0x3645d8: code = 0x7; v = 0; goto LsetB;
    case 0x364bd0: code = 0xc; v = 0x3f800000; goto LsetB;
    case 0x364bf4:
        r = F<char*>(obj, 0x1200);
        if (r == nullptr) {
            F<std::uint8_t>(obj, 0xe24) = 9;
        } else {
            F<std::uint8_t>(r, 0xe24) = 9;
            r = F<char*>(obj, 0x1200);
            if (r != nullptr) {
                F<std::uint8_t>(r, 0xe61) = 0;
                goto Lbf4;
            }
        }
        F<std::uint8_t>(obj, 0xe61) = 0;
        goto Lbf4;
    case 0x362e9c: {
        r = F<char*>(obj, 0x1200);
        if (r == nullptr)
            F<std::uint8_t>(obj, 0xe24) = 8;
        else
            F<std::uint8_t>(r, 0xe24) = 8;
        std::uint32_t b = sub_14075f4c0(cap, 0, 4);
        F<std::uint8_t>(Resolved(obj), 0xe61) = static_cast<std::uint8_t>(b);
        F<std::uint8_t>(Resolved(obj), 0xe62) = 0;
        sub_1407ca810(obj, 0xe48, 0x3f800000);
        sub_1407ca810(obj, 0xe50, 0x3f800000);
        sub_1407ca810(obj, 0xe2c, 0);
        return;
    }
    default:
        ThrowLogic(GB_GP(const char, 0x140c0ad98));  // "unknown original action creator"
    }

LsetB:
    r = F<char*>(obj, 0x1200);
    if (r == nullptr) {
        F<std::uint8_t>(obj, 0xe24) = code;
        F<std::uint8_t>(obj, 0xe61) = 0;
        goto LtailB;
    }
    F<std::uint8_t>(r, 0xe24) = code;
    r = F<char*>(obj, 0x1200);
    if (r == nullptr)
        F<std::uint8_t>(obj, 0xe61) = 0;
    else
        F<std::uint8_t>(r, 0xe61) = 0;
LtailB:
    sub_1407ca810(obj, 0xe48, v);
    sub_1407ca810(obj, 0xe50, v);
    sub_1407ca810(obj, 0xe2c, 0);
    if (id == 0x364e4c || id == 0x364e04 || id == 0x364e28) {
        sub_1407ca810(obj, 0xe68, 0);
        return;
    }
    if (id != 0x364e90) return;
    {
        char* q = Resolved(obj);
        if (F<std::uint16_t>(q, 0x2) != 0x6f4) return;
        if ((F<std::uint8_t>(q, 0xdd6) & 1) != 0) return;
    }
    {
        std::int32_t sid = sub_1407ca770(obj, 0x111c);
        std::uint32_t df4 = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xdf4));
        std::uint32_t df8 = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xdf8));
        std::uint32_t dec = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xdec));
        if (sid != 0) {
            std::int32_t key = sid;
            FnCheck(cap + 0x80);
            const GStr* name = FnInv<const GStr*(char*, std::int32_t*)>(cap + 0x80)(cap + 0x80, &key);
            GStr s60;
            s60.p = s60.buf;
            sub_1400883a0(&s60, name->p, name->len);
            StrGuard g60{&s60};
            GStr s80;
            if (s60.len == 0) {
                char alloc;
                sub_140075c40(&s80, GB_GP(const char, 0x140c0adb8), &alloc);  // "audio/mlaunch.wav"
            } else {
                s80.p = s80.buf;
                sub_1400883a0(&s80, s60.p, s60.len);
            }
            StrGuard g80{&s80};
            std::int32_t t = sid;
            FnCheck(cap + 0x60);
            FnInv<void(char*, std::int32_t*, GStr*)>(cap + 0x60)(cap + 0x60, &t, &s80);
        }
        std::uint32_t e10 = F<std::uint16_t>(Resolved(obj), 0xe10);
        if (e10 > 0xff) return;
        float w, y, x;
        char b57;
        float sgn = static_cast<float>(static_cast<std::int32_t>(1 - static_cast<std::int32_t>(e10 + e10)));
        std::uint32_t ed4 = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xed4));
        float t0 = sub_1401911b0(Bits(df8), -30.0f);
        t0 = sub_1401911b0(t0, Bits(ed4));
        x = t0;
        y = sub_1401911b0(t0, 10.0f);
        std::uint32_t ed0 = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xed0));
        float z = sub_1401911b0(Bits(ed0), 8.0f);
        z = sub_1401912c0(z, sgn);
        float u = sub_140191370(Bits(df4), Bits(dec));
        u = sub_1401912c0(u, 0.5f);
        u = sub_1401911b0(Bits(dec), u);
        u = sub_1401911b0(u, z);
        w = u;
        float k = sub_1401912c0(sgn, -18.0f);
        float val = sub_1401911b0(u, k);
        MLaunchLambda lam{cap, &w, &y, &x, &b57};
        sub_140832b30(&lam, val);
        std::uint8_t e10b = F<std::uint8_t>(Resolved(obj), 0xe10);
        float sgn2 = static_cast<float>(static_cast<std::int32_t>(1 - static_cast<std::int32_t>(e10b + e10b)));
        float k2 = sub_1401912c0(sgn2, 26.0f);
        float val2 = sub_1401911b0(val, k2);
        sub_140832b30(&lam, val2);
    }
    return;

Lset_self_a:
    // tail A with the resolved slot absent: write the code on the object.
    F<std::uint8_t>(obj, 0xe24) = code;
    F<std::uint8_t>(obj, 0xe61) = 0;
    r = obj;
    goto Le62;
LtailA:
    if (r == nullptr) {
        F<std::uint8_t>(obj, 0xe61) = 0;
        if (id == 0x345ed8 || id == 0x3645f8 || id == 0x364640) {
            r = obj;
            goto Le62;
        }
        if (id == 0x364bf4) goto Lbf4;
        goto LtailB;
    }
    F<std::uint8_t>(r, 0xe61) = 0;
    r = F<char*>(obj, 0x1200);
    if (r == nullptr) r = obj;
Le62:
    F<std::uint8_t>(r, 0xe62) = 0;
    sub_1407ca810(obj, 0xe48, v);
    if (id == 0x364640) {
        sub_1407ca810(obj, 0xe50, 0xbf800000);
        sub_1407ca810(obj, 0xe2c, 0);
        sub_1407ca810(obj, 0xe68, 0);
        return;
    }
    sub_1407ca810(obj, 0xe50, v);
    sub_1407ca810(obj, 0xe2c, 0);
    return;

Lbf4: {
    sub_1407ca810(obj, 0xe48, 0xbf800000);
    sub_1407ca810(obj, 0xe50, 0xbf800000);
    float f = sub_14075f560(cap, 0.0f, 1.0f);
    sub_1407ca810(obj, 0xe2c, Raw(f));
    return;
}
}

// ---------------------------------------------------------------------------
// Application-singleton accessors (std::function invokers, audio code).
// 0x14027c2c0 / 0x14027c440: !app->flag_1e4
std::uint32_t sub_14027c2c0() { return static_cast<std::uint8_t>(F<std::uint8_t>(App(), 0x1e4) ^ 1); }
std::uint32_t sub_14027c440() { return static_cast<std::uint8_t>(F<std::uint8_t>(App(), 0x1e4) ^ 1); }

// 0x14027c330 / 0x14027c4b0: *a2 ? app+0x1d4 : app+0x1cc
std::uint32_t sub_14027c330(void* /*fn*/, const std::int32_t* a2) {
    std::int32_t sel = *a2;
    char* app = App();
    return sel != 0 ? F<std::uint32_t>(app, 0x1d4) : F<std::uint32_t>(app, 0x1cc);
}
std::uint32_t sub_14027c4b0(void* /*fn*/, const std::int32_t* a2) {
    std::int32_t sel = *a2;
    char* app = App();
    return sel != 0 ? F<std::uint32_t>(app, 0x1d4) : F<std::uint32_t>(app, 0x1cc);
}

// 0x14027c3c0: app->flag_1e4 ? app+0x1cc : app+0x1d4
std::uint32_t sub_14027c3c0() {
    char* app = App();
    return F<std::uint8_t>(app, 0x1e4) != 0 ? F<std::uint32_t>(app, 0x1cc) : F<std::uint32_t>(app, 0x1d4);
}

// 0x14027c540 / 0x14027c5b0: app+0x1cc
std::uint32_t sub_14027c540() { return F<std::uint32_t>(App(), 0x1cc); }
std::uint32_t sub_14027c5b0() { return F<std::uint32_t>(App(), 0x1cc); }

// 0x14027c620: **cap = app+0x1cc
std::int32_t* sub_14027c620(std::int32_t* const* cap) {
    char* app = App();
    std::int32_t* p = *cap;
    *p = F<std::int32_t>(app, 0x1cc);
    return p;
}

// 0x14027c6a0 / 0x14027c730: flag_1e4 ? singleton+0x1cc : singleton+0x1d4
// (the value is re-read through 0x140008d50).
std::uint32_t sub_14027c6a0() {
    char* app = App();
    if (F<std::uint8_t>(app, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}
std::uint32_t sub_14027c730() {
    char* app = App();
    if (F<std::uint8_t>(app, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}

}  // namespace gt::world

GB_HOOK(0x140278fa0, gt::world::sub_140278fa0)
GB_HOOK(0x140279050, gt::world::sub_140279050)
GB_HOOK(0x140279280, gt::world::sub_140279280)
GB_HOOK(0x140279320, gt::world::sub_140279320)
GB_HOOK(0x140279340, gt::world::sub_140279340)
GB_HOOK(0x1402793d0, gt::world::sub_1402793d0)
GB_HOOK(0x140279460, gt::world::sub_140279460)
GB_HOOK(0x1402794f0, gt::world::sub_1402794f0)
GB_HOOK(0x140279580, gt::world::sub_140279580)
GB_HOOK(0x140279670, gt::world::sub_140279670)
GB_HOOK(0x140279700, gt::world::sub_140279700)
GB_HOOK(0x140279710, gt::world::sub_140279710)
GB_HOOK(0x1402799c0, gt::world::sub_1402799c0)
GB_HOOK(0x140279b90, gt::world::sub_140279b90)
GB_HOOK(0x140279da0, gt::world::sub_140279da0)
GB_HOOK(0x140279e50, gt::world::sub_140279e50)
GB_HOOK(0x14027a040, gt::world::sub_14027a040)
GB_HOOK(0x14027a2c0, gt::world::sub_14027a2c0)
GB_HOOK(0x14027a350, gt::world::sub_14027a350)
GB_HOOK(0x14027b200, gt::world::sub_14027b200)
GB_HOOK(0x14027b2f0, gt::world::sub_14027b2f0)
GB_HOOK(0x14027b300, gt::world::sub_14027b300)
GB_HOOK(0x14027b380, gt::world::sub_14027b380)
GB_HOOK(0x14027b3f0, gt::world::sub_14027b3f0)
GB_HOOK(0x14027b490, gt::world::sub_14027b490)
GB_HOOK(0x14027b4c0, gt::world::sub_14027b4c0)
GB_HOOK(0x14027b6c0, gt::world::sub_14027b6c0)
GB_HOOK(0x14027b720, gt::world::sub_14027b720)
GB_HOOK(0x14027b7c0, gt::world::sub_14027b7c0)
GB_HOOK(0x14027b890, gt::world::sub_14027b890)
GB_HOOK(0x14027c2c0, gt::world::sub_14027c2c0)
GB_HOOK(0x14027c330, gt::world::sub_14027c330)
GB_HOOK(0x14027c3c0, gt::world::sub_14027c3c0)
GB_HOOK(0x14027c440, gt::world::sub_14027c440)
GB_HOOK(0x14027c4b0, gt::world::sub_14027c4b0)
GB_HOOK(0x14027c540, gt::world::sub_14027c540)
GB_HOOK(0x14027c5b0, gt::world::sub_14027c5b0)
GB_HOOK(0x14027c620, gt::world::sub_14027c620)
GB_HOOK(0x14027c6a0, gt::world::sub_14027c6a0)
GB_HOOK(0x14027c730, gt::world::sub_14027c730)
