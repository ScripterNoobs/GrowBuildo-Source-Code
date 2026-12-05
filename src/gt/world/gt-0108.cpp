// Batch gt-0108 (work/batches.json index 107): gt-app functions at
// 0x140198db0..0x1401a2c0e.  Several are std::function<> invokers of test
// lambdas (first argument = _Any_data holding captured pointers); the rest
// are world-view / player-object update helpers.  Translated from the
// disassembly (out/cache/text.dis) with ida-full as a hint.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
void sub_140ad2440(void* str, const void* other);                // string::_M_assign
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);  // string::_M_append
void* sub_140075c40(void* out_str, const char* s, void* alloc);  // std::string(const char*)
bool sub_140076850(const void* str, const char* s);              // string == const char*
char* sub_140aec260(void* node);                                 // _Rb_tree_increment
[[noreturn]] void sub_140b99a80(const char* what);               // std::__throw_out_of_range
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_140077ce0(void* cb);                                    // _Sp_counted_base::_M_release (slow path)
int gb_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");

// original code
void sub_1407e3ab0(void* p);
std::uint32_t sub_1407e3ae0(void* p);
void sub_1406d9640(void* a, std::uint64_t b, std::uint64_t c);
void sub_14009c050(void* vec, const void* first, const void* last);
std::uint32_t sub_14074fa90(void* a, void* b, void* c, void* d, void* e);
void sub_1402406f0();
void sub_14024b820();
void sub_1401a81f0(void* a, void* b, void* c, void* d, void* e, void* f);
void sub_1402558c0();
void sub_1402558d0();
void sub_140255900();
void sub_140259950();
void sub_140240830();
void sub_140240820();
void sub_14020bf30(void* p);
void sub_14038a790(void* p);
void sub_14024b2a0(void* p);
void sub_14009da80(void* node);
void sub_1402420a0(void* p);
void sub_140241ef0(void* p);
void sub_140241d40(void* p);
bool sub_14069cc90(void* a, void* b);
void sub_14077abe0(void* a, std::int32_t b, float c, float d, float e, std::int32_t f, std::int32_t g,
                   std::int32_t h, void* i, void* j);
void sub_140255830();
void sub_140255860();
void sub_1401ed840(void* a, float b, float c, void* d);
void sub_140001e00(void* p);
void* sub_1406db7f0(void* out_vec, void* src);
std::uint32_t sub_14073e870(void* p);
void sub_14073e880(void* p, std::uint32_t v);
std::int32_t sub_14024b8b0(void* p);
std::int32_t sub_14024b920(void* p);
void sub_1402408e0();
void sub_140240910();
void sub_14019ff30(void* a, void* b, std::uint64_t c, std::uint64_t d, float e, float f, std::int32_t g);
void sub_14035caf0(void* a, void* b);
char* sub_1407b0fb0(void* a, void* b);
void sub_1407cda80(void* p);
void* sub_14030a8b0(void* out_str);
void sub_140abde70(void* ifs, const void* path, std::int32_t mode);  // ifstream(const string&, openmode)
void sub_140239550(void* out_vec, void* first, void* last);           // vector<char>(istreambuf_iterator range)
void sub_140741220(void* obj, void* vec);
void sub_140082e60(void* p);
void sub_140365cc0(void* obj, void* data, void* name);
void sub_140ab0eb0(void* fb);   // basic_filebuf::close
void sub_140aa7310(void* bf);   // __basic_file<char>::~__basic_file
void sub_140ace280(void* loc);  // locale::~locale
void sub_140ae7a60(void* ios);  // ios_base::~ios_base
void sub_140abe600(void* ifs);  // basic_ifstream::~basic_ifstream
void* sub_140af2120(std::uint64_t size);                                      // __cxa_allocate_exception
void sub_140af2410(void* exc);                                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* exc, const char* what);                              // logic_error(const char*)
void sub_140aa5e20(void* exc);                                                // logic_error::~logic_error
void sub_1401a7c70(void* self);
void sub_14009d070(void* node);
std::uint32_t sub_14078f240(void* obj, std::uint32_t off);
void sub_14078f310(void* obj, std::uint32_t off, std::uint32_t bits);
void* sub_140360740(void* p);
void sub_14024d070();
void sub_14024d040();
void sub_14024d0a0();
void sub_140254630();
void sub_14024d0d0();
void sub_140254690();
void sub_14024d100();
void sub_140254700();
void sub_14024d130();
void sub_1402501e0();
void sub_140234cc0();
void sub_140234c40();
void sub_14035d930(void* out, void* src, void* fn);
void sub_140250250();
void sub_14024e470();
void sub_14075c3c0(void* out, void* tile);
void sub_1401d0260(void* state);
void sub_1401917f0(void* callbacks);
std::uint64_t sub_14079bf70(void* tile, std::uint32_t pos);
void sub_1407c72a0();
void sub_1407c72e0();
void sub_1407953a0(void* state, void* fn);
void sub_14085fa70(void* timers, void* pos, std::uint32_t flags, std::uint32_t fl, std::int32_t dur, void* z,
                   std::uint32_t b, float c, float d, std::int32_t e, std::int32_t f, void* cbs);
void sub_1407cb5f0(void* tile, void* state);
void sub_140ac6080(void* exc, const char* what);  // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* exc);                    // std::invalid_argument::~invalid_argument
}

namespace gt::world {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

inline void InitEmpty(RawString* s) {
    s->ptr = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// std::function<> layout (_Any_data, _M_manager, _M_invoker).
using Manager = void (*)(void*, void*, int);
struct RawFunction {
    std::uint64_t data[2];
    void* manager;
    void* invoker;
};
static_assert(sizeof(RawFunction) == 0x20);

inline void DestroyFunction(RawFunction* f) {
    if (f->manager != nullptr) reinterpret_cast<Manager>(f->manager)(f, f, 3);
}

struct FunctionGuard {
    RawFunction* f;
    ~FunctionGuard() { DestroyFunction(f); }
};

template <class Fn>
inline void* FnAddr(Fn* f) {
    return reinterpret_cast<void*>(f);
}

inline float BitsToFloat(std::uint32_t v) {
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}
inline std::uint32_t FloatToBits(float f) {
    std::uint32_t v;
    std::memcpy(&v, &f, 4);
    return v;
}

// std::map<int, Obj*> lookup used by map::at() in this batch: header at
// self+0x1b18 (root +0x1b20), key at node+0x20, value at node+0x28.
inline char* MapAt_1b18(char* self, std::int32_t key) {
    char* node = F(char*, self, 0x1b20);
    if (node != nullptr) {
        char* header = self + 0x1b18;
        char* best = header;
        do {
            char* left = F(char*, node, 0x10);
            char* right = F(char*, node, 0x18);
            if (key > F(std::int32_t, node, 0x20)) {
                node = right;
            } else {
                best = node;
                node = left;
            }
        } while (node != nullptr);
        if (best != header && key >= F(std::int32_t, best, 0x20)) return best;
    }
    sub_140b99a80(GB_GP(const char, 0x140be7ff9));  // "map::at"
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14019b7a0: lambda(float x, float y) - resets the test object and places it.
struct CapPlace {
    char* obj;
    char** body;
    char* tracker;
};

void Lambda_14019b7a0(CapPlace* cap, float x, float y) {
    char* o = cap->obj;
    F(std::uint64_t, o, 0xd0) = 0;
    F(std::uint32_t, o, 0x2e8) = 0;
    F(float, o, 0x28) = x;
    F(float, o, 0x2c) = y;
    F(float, *cap->body, 0x4) = x;
    F(float, *cap->body, 0x8) = y;
    F(std::uint32_t, *cap->body, 0x88) = 0;
    F(std::uint32_t, *cap->body, 0x8c) = 0;
    F(std::uint32_t, cap->tracker, 0x100) = 0;
    sub_1407e3ab0(cap->tracker);
}

// 0x14019b820: lambda(float y)
struct CapY {
    char** a;
    char* b;
    char** c;
};

char* Lambda_14019b820(CapY* cap, float y) {
    float h = F(float, *cap->a, 0xd8);
    F(float, cap->b, 0xd4) = y;
    F(float, *cap->c, 0xcc) = 0.5f * h + y;
    char* r = *cap->c;
    F(float, r, 0xd4) = y + h;
    return r;
}

// 0x14019b870: lambda(bool, uint8_t, uint8_t) -> uint32_t
struct CapTwo {
    void* a;
    void* b;
};

namespace {
struct alignas(16) Msg_b870 {
    unsigned char head[0x30];
    std::uint64_t value_30;
    void* self_38;
    char* vec_begin;
    char* vec_end;
    char* vec_cap;
};
static_assert(sizeof(Msg_b870) == 0x60);  // 0x58 used, padded by alignas
struct VecGuard_b870 {
    Msg_b870* m;
    ~VecGuard_b870() {
        if (m->vec_begin != nullptr)
            sub_140af1ff0(m->vec_begin, static_cast<std::uint64_t>(m->vec_cap - m->vec_begin));
    }
};
}  // namespace

std::uint32_t Lambda_14019b870(CapTwo* cap, char a2, std::uint8_t a3, char a4) {
    alignas(16) unsigned char tmp[8];
    Msg_b870 m;
    std::memset(m.head, 0, sizeof(m.head));
    m.value_30 = a3;
    m.head[0x2c] = static_cast<unsigned char>(a2);
    tmp[0] = static_cast<unsigned char>(a4);
    std::memset(tmp + 1, 0, 7);
    m.head[0] = 5;
    m.self_38 = &m;
    m.vec_begin = nullptr;
    m.vec_end = nullptr;
    m.vec_cap = nullptr;
    VecGuard_b870 vg{&m};
    sub_14009c050(&m.vec_begin, tmp, tmp + 8);
    RawFunction f0{{0, 0}, nullptr, nullptr};
    FunctionGuard g0{&f0};
    RawFunction f1{{0, 0}, FnAddr(&sub_1402406f0), FnAddr(&sub_14024b820)};
    FunctionGuard g1{&f1};
    return sub_14074fa90(cap->a, &m, cap->b, &f1, &f0);
}

// 0x14019ba30: lambda(float x) -> uint32_t
struct CapBa30 {
    CapPlace* place;
    char* obj;
    void* a2;
    void* a3;
    void* a4;
    void* tracker;
};

namespace {
struct Pair_ba30 {
    RawFunction f0;
    RawFunction f1;
    std::uint64_t tail;
};
struct PairGuard_ba30 {
    Pair_ba30* p;
    ~PairGuard_ba30() {
        DestroyFunction(&p->f1);
        DestroyFunction(&p->f0);
    }
};
}  // namespace

std::uint32_t Lambda_14019ba30(CapBa30* cap, float x) {
    CapPlace* pl = cap->place;
    char* o = pl->obj;
    F(std::uint64_t, o, 0xd0) = 0;
    F(std::uint64_t, o, 0x28) = 0x4362000043040000ull;  // {132.0f, 226.0f}
    F(std::uint32_t, o, 0x2e8) = 0;
    F(std::uint32_t, *pl->body, 0x4) = 0x43040000u;
    F(std::uint32_t, *pl->body, 0x8) = 0x43620000u;
    F(std::uint32_t, *pl->body, 0x88) = 0;
    F(std::uint32_t, *pl->body, 0x8c) = 0;
    F(std::uint32_t, pl->tracker, 0x100) = 0;
    sub_1407e3ab0(pl->tracker);

    char* obj = cap->obj;
    void* a2 = cap->a2;
    std::int32_t state = 0;
    F(std::uint64_t, obj, 0x2ec) = 0;
    F(float, obj, 0x28) = x;
    F(float, obj, 0x2c) = 200.0f;
    Pair_ba30 pair{{{0, 0}, FnAddr(&sub_1402558d0), FnAddr(&sub_1402558c0)},
                   {{reinterpret_cast<std::uint64_t>(&state), 0}, FnAddr(&sub_140255900), FnAddr(&sub_140259950)},
                   0};
    PairGuard_ba30 pg{&pair};
    {
        RawFunction fb{{0, 0}, FnAddr(&sub_140240830), FnAddr(&sub_140240820)};
        FunctionGuard gb{&fb};
        sub_1401a81f0(a2, obj, cap->a3, cap->a4, &pair, &fb);
    }
    char* r = cap->obj;
    std::uint32_t result = 0;
    float dx = F(float, r, 0x28) - x;
    if (0.01f > __builtin_fabsf(dx)) {
        float dy = F(float, r, 0x2c) - 200.0f;
        if (0.01f > __builtin_fabsf(dy) && state == 1 && F(std::int32_t, r, 0x2ec) == 1)
            result = sub_1407e3ae0(cap->tracker) ^ 1u;
    }
    return result;
}

// 0x14019bca0: lambda(uint32_t idx)
void Lambda_14019bca0(void** cap, std::uint32_t idx) {
    void* o = *cap;
    sub_1406d9640(o, 0x2bc, F(std::uint64_t, *static_cast<char**>(o), 0x80) + idx);
}

// 0x14019b5c0: destructor of an object holding sixteen std::function members
// at +0x08 .. +0x1e8 (destroyed in reverse order).
void SixteenFunctions_Destroy(char* self) {
    for (int off = 0x1e8; off >= 0x8; off -= 0x20) {
        RawFunction* f = reinterpret_cast<RawFunction*>(self + off);
        if (f->manager != nullptr) reinterpret_cast<Manager>(f->manager)(f, f, 3);
    }
}

// 0x14019cca0: destructor: three std::map members and a std::function.
void ThreeMaps_Destroy(char* self) {
    for (char* n = F(char*, self, 0x90); n != nullptr;) {
        sub_1402420a0(F(void*, n, 0x18));
        char* d = n;
        n = F(char*, n, 0x10);
        sub_140af1ff0(d, 0x30);
    }
    for (char* n = F(char*, self, 0x60); n != nullptr;) {
        sub_140241ef0(F(void*, n, 0x18));
        char* d = n;
        n = F(char*, n, 0x10);
        sub_140af1ff0(d, 0x30);
    }
    for (char* n = F(char*, self, 0x30); n != nullptr;) {
        sub_140241d40(F(void*, n, 0x18));
        char* d = n;
        n = F(char*, n, 0x10);
        sub_140af1ff0(d, 0x38);
    }
    void* m = F(void*, self, 0x10);
    if (m != nullptr) reinterpret_cast<Manager>(m)(self, self, 3);
}

// 0x14019c630: constructor of the tile-query result block (0xb8 bytes) that
// sub_14069cc90 fills (two strings, the second defaults to "none").
void TileQuery_Init(char* q) {
    q[0x30] = 0;
    F(char*, q, 0x20) = q + 0x30;
    F(char*, q, 0x40) = q + 0x50;
    F(std::uint64_t, q, 0x28) = 0;
    F(std::uint32_t, q, 0x50) = 0x656e6f6e;  // "none"
    q[0x54] = 0;
    F(std::uint64_t, q, 0x48) = 4;
    q[0x60] = 1;
    F(std::uint64_t, q, 0x64) = 0;
    F(std::uint64_t, q, 0x6c) = 0xffffffff00000000ull;
    std::memset(q, 0, 0x20);
    std::memset(q + 0x78, 0, 0x40);
}

// 0x14019ad70: replaces the world name (+0x1a18) and resets dependent state.
void World_SetName(char* self, RawString* name) {
    std::uint64_t len = F(std::uint64_t, self, 0x1a20);
    if (len == name->len) {
        if (len == 0) return;
        if (gb_memcmp(F(char*, self, 0x1a18), name->ptr, len) == 0) return;
    }
    sub_14020bf30(self);
    char* p = F(char*, self, 0x1940);
    F(char*, self, 0x1940) = nullptr;
    if (p != nullptr) {
        sub_14038a790(p);
        sub_140af1ff0(p, 0xe28);
    }
    char* cb = F(char*, self, 0x1170);
    F(std::uint64_t, self, 0x1168) = 0;
    F(std::uint64_t, self, 0x1170) = 0;
    if (cb != nullptr) {
        if (F(std::uint64_t, cb, 0x8) == 0x100000001ull) {
            F(std::uint64_t, cb, 0x8) = 0;
            GB_VCALL(void(void*), cb, 0x10)(cb);
            GB_VCALL(void(void*), cb, 0x18)(cb);
        } else if (__atomic_sub_fetch(&F(std::int32_t, cb, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(cb);
        }
    }
    p = F(char*, self, 0x1900);
    F(char*, self, 0x1900) = nullptr;
    if (p != nullptr) {
        sub_14024b2a0(p);
        sub_140af1ff0(p, 0x4f0);
    }
    for (char* n = F(char*, self, 0x1ac0); n != nullptr;) {
        char* d = n;
        sub_14009da80(F(void*, n, 0x18));
        n = F(char*, d, 0x10);
        DisposeInline(reinterpret_cast<RawString*>(d + 0x20));
        sub_140af1ff0(d, 0x48);
    }
    F(std::uint64_t, self, 0x1ac0) = 0;
    F(char*, self, 0x1ac8) = self + 0x1ab8;
    F(char*, self, 0x1ad0) = self + 0x1ab8;
    F(std::uint64_t, self, 0x1ad8) = 0;
    sub_140ad2440(self + 0x1a18, name);
    self[0x1998] = 0;
}

// 0x14019c6a0: fishing-spot check for a tile event; plays the splash.
namespace {
struct alignas(16) TileQuery {
    std::uint64_t id_00;
    std::uint8_t unknown_08[0x18];
    RawString name_20;
    RawString kind_40;  // "none" by default
    std::uint8_t flag_60;
    std::uint8_t unknown_61[3];
    std::uint32_t x_64;
    std::uint32_t y_68;
    std::uint8_t value_6c[8];  // unaligned 64-bit value in the original block
    std::uint8_t tail_74[0x44];
};
static_assert(offsetof(TileQuery, name_20) == 0x20);
static_assert(offsetof(TileQuery, kind_40) == 0x40);
static_assert(offsetof(TileQuery, x_64) == 0x64);
static_assert(offsetof(TileQuery, tail_74) == 0x74);
static_assert(sizeof(TileQuery) == 0xc0);

struct TileQueryGuard {
    TileQuery* q;
    bool armed;
    ~TileQueryGuard() {
        if (armed) {
            sub_140acf650(&q->kind_40);
            sub_140acf650(&q->name_20);
        }
    }
};

struct SplashCb {
    RawFunction f0;
    RawFunction f1;
    RawFunction f2;
};
struct SplashCbGuard {
    SplashCb* s;
    ~SplashCbGuard() { sub_140001e00(s); }
};
struct StringGuard {
    RawString* s;
    ~StringGuard() { sub_140acf650(s); }
};
}  // namespace

void Fishing_OnTileEvent(char* self, char* ev) {
    void* src = F(void*, self, 0x10);
    if (src == nullptr || ev[0x18c] == 0) return;
    char* header = ev + 0x148;
    char* node = F(char*, ev, 0x150);
    char* best = header;
    if (node != nullptr) {
        std::int32_t key = F(std::int32_t, ev, 0x188);
        do {
            char* left = F(char*, node, 0x10);
            char* right = F(char*, node, 0x18);
            if (key > F(std::int32_t, node, 0x20)) {
                node = right;
            } else {
                best = node;
                node = left;
            }
        } while (node != nullptr);
        if (best != header && F(std::int32_t, best, 0x20) > key) best = header;
    }
    TileQuery q;
    q.name_20.buf[0] = 0;
    std::memset(&q, 0, 0x20);
    q.name_20.ptr = q.name_20.buf;
    q.name_20.len = 0;
    q.kind_40.ptr = q.kind_40.buf;
    std::memcpy(q.kind_40.buf, "none", 5);
    q.kind_40.len = 4;
    q.flag_60 = 1;
    q.x_64 = 0;
    q.y_68 = 0;
    {
        std::uint64_t v6c = 0xffffffff00000000ull;
        std::memcpy(q.value_6c, &v6c, 8);
    }
    std::memset(reinterpret_cast<char*>(&q) + 0x78, 0, 0x40);
    if (best == header || static_cast<std::uint8_t>(best[0x2f2]) == 6) return;

    TileQueryGuard qg{&q, true};
    bool ok = sub_14069cc90(src, &q);
    if (ok && q.kind_40.len == 7) {
        const char* k = q.kind_40.ptr;
        std::uint32_t w0, w1;
        std::memcpy(&w0, k, 4);
        std::memcpy(&w1, k + 3, 4);
        std::uint32_t x = q.x_64;
        std::uint32_t y = q.y_68;
        if (w0 == 0x68736966u && w1 == 0x676e6968u  // "fishing"
            && x < F(std::uint32_t, ev, 0x38) && y < F(std::uint32_t, ev, 0x3c)) {
            std::uint16_t t = F(std::uint16_t, best, 0x3e);
            if (t == 0xc1c || static_cast<std::uint16_t>(t | 2) == 0xbc2 ||
                static_cast<std::uint16_t>(t | 0x80) == 0xbe0) {
                char* r14 = *F(char**, self, 0x10);
                char* r8 = *reinterpret_cast<char**>(r14);
                if (r8 != nullptr && q.id_00 == F(std::uint64_t, r8, 0) &&
                    sub_140076850(r8 + 0x40, GB_GP(const char, 0x140be7fe0)) && r8[0x140] == 0 &&
                    static_cast<std::uint64_t>(F(std::uint64_t, r14, 0x38) - F(std::uint64_t, r8, 0x138)) > 0x1f3) {
                    r8[0x140] = 1;
                    SplashCb cb{{{0, 0}, nullptr, nullptr},
                                {{0, 0}, nullptr, nullptr},
                                {{0, 0}, FnAddr(&sub_140255860), FnAddr(&sub_140255830)}};
                    {
                        SplashCbGuard cg{&cb};
                        std::uint32_t px = (x << 5) + 0x10;
                        std::uint32_t py = y << 5;
                        sub_14077abe0(self + 0x1e38, 0x22, static_cast<float>(static_cast<std::int64_t>(px)),
                                      static_cast<float>(static_cast<std::int64_t>(py)), 270.0f, 0, 0, 0, &cb,
                                      nullptr);
                        RawString snd;
                        char alloc;
                        sub_140075c40(&snd, GB_GP(const char, 0x140be7fe8), &alloc);  // "audio/splash.wav"
                        StringGuard sg{&snd};
                        sub_1401ed840(self, F(float, best, 0x50), F(float, best, 0x54), &snd);
                    }
                    return;  // qg disposes both strings
                }
            }
        }
    }
    qg.armed = false;
    DisposeInline(&q.kind_40);
    DisposeInline(&q.name_20);
}

// 0x14019caf0: screen position of a tile: the centre of the matching
// placed object when one exists, otherwise tile * 32 + 16.
struct Vec2f {
    float x;
    float y;
};

Vec2f Tile_GetCenter(void** self, const std::uint16_t* tile) {
    if (*self != nullptr) {
        std::uint16_t t = *tile;
        struct {
            char* begin;
            char* end;
            char* cap;
        } v;
        sub_1406db7f0(&v, *self);
        char* begin = v.begin;
        char* end = v.end;
        std::uint32_t tx = t & 0xff;
        std::uint32_t ty = t >> 8;
        if (end == begin) {
            if (end != nullptr) sub_140af1ff0(end, static_cast<std::uint64_t>(v.cap - end));
        } else {
            int found = 0;
            double a0 = 0, a1 = 0, b0 = 0, b1 = 0;
            for (char* e = end; e != begin; e -= 0xf8) {
                if (F(std::int32_t, e, -0xc0) == 1 && F(std::uint8_t, e, -0xad) != 0 &&
                    F(std::uint32_t, e, -0xb8) == tx && F(std::uint32_t, e, -0xb4) == ty) {
                    found = 2;
                    a0 = F(double, e, -0x68);
                    a1 = F(double, e, -0x60);
                    b0 = F(double, e, -0x58);
                    b1 = F(double, e, -0x50);
                    break;
                }
            }
            for (char* e = begin; e != end; e += 0xf8) {
                DisposeInline(reinterpret_cast<RawString*>(e + 0xc8));
                DisposeInline(reinterpret_cast<RawString*>(e + 0x18));
            }
            if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(v.cap - begin));
            if (found == 2) {
                Vec2f r;
                r.x = static_cast<float>(0.5 * b0 + a0);
                r.y = static_cast<float>(0.5 * b1 + a1);
                return r;
            }
        }
    }
    std::uint16_t t = *tile;
    Vec2f r;
    r.x = static_cast<float>(static_cast<std::int32_t>(t & 0xff)) * 32.0f + 16.0f;
    r.y = static_cast<float>(static_cast<std::int32_t>(t >> 8)) * 32.0f + 16.0f;
    return r;
}

// 0x14019cd50: per-frame cooldown update of a player object; returns the
// frame delta (0 when the object is frozen).
namespace {
struct alignas(16) CooldownCtx {
    RawFunction f0;  // +0x00
    RawFunction f1;  // +0x20
    std::uint8_t unknown_40[8];
    std::uint64_t value_48;
    RawString str_50;
    std::uint64_t value_70;
    RawString str_78;
    std::uint8_t unknown_98[0x48];
    std::int32_t value_e0;
    float value_e4;
    std::uint32_t value_e8;
    std::uint32_t quad_ec[4];
    std::uint8_t unknown_fc[0x2c];
    char* owner;  // +0x128
};
static_assert(offsetof(CooldownCtx, value_48) == 0x48);
static_assert(offsetof(CooldownCtx, str_50) == 0x50);
static_assert(offsetof(CooldownCtx, str_78) == 0x78);
static_assert(offsetof(CooldownCtx, value_e0) == 0xe0);
static_assert(offsetof(CooldownCtx, quad_ec) == 0xec);
static_assert(offsetof(CooldownCtx, owner) == 0x128);

struct CooldownCtxGuard {
    CooldownCtx* c;
    bool normal;
    ~CooldownCtxGuard() {
        if (normal) {
            DisposeInline(&c->str_78);
            DisposeInline(&c->str_50);
        } else {
            sub_140acf650(&c->str_78);
            sub_140acf650(&c->str_50);
        }
        DestroyFunction(&c->f1);
        DestroyFunction(&c->f0);
    }
};
}  // namespace

float Player_UpdateCooldowns(char* self, char* ev) {
    char* entry = MapAt_1b18(self, F(std::int32_t, ev, 0x20));
    char* pl = F(char*, F(char*, entry, 0x28), 0x12b8);
    if (pl[0x2c] != 0) return 0.0f;
    const float* timing = GB_G(const float*, 0x140d04fb0);
    CooldownCtx c;
    std::memset(&c, 0, sizeof(c));
    c.f0.manager = FnAddr(&sub_1402408e0);
    c.f0.invoker = FnAddr(&sub_14024b8b0);
    c.f1.manager = FnAddr(&sub_140240910);
    c.f1.invoker = FnAddr(&sub_14024b920);
    InitEmpty(&c.str_50);
    InitEmpty(&c.str_78);
    c.quad_ec[0] = 0;
    c.quad_ec[1] = 0xffffffffu;
    c.quad_ec[2] = 0xffffffffu;
    c.quad_ec[3] = 0;
    c.owner = pl;
    CooldownCtxGuard guard{&c, false};

    std::int32_t ticks;
    if (sub_14073e870(pl + 0xe4) == 0) {
        ticks = sub_14024b920(&c.f1);
    } else {
        float v = static_cast<float>(sub_14024b8b0(&c.f0)) / -1000.0f;
        char* o = c.owner;
        bool clear;
        if (o != nullptr) {
            char* p = o + 0xe8;
            v = v + BitsToFloat(sub_14073e870(p));
            sub_14073e880(p, FloatToBits(v));
            clear = 0.0f >= v;
            if (clear) {
                if (c.owner == nullptr) {
                    c.value_e0 = 0;
                    c.value_e4 = 0.0f;
                } else {
                    sub_14073e880(c.owner + 0xe4, 0);
                    if (c.owner == nullptr) {
                        c.value_e4 = 0.0f;
                    } else {
                        sub_14073e880(c.owner + 0xe8, 0);
                    }
                }
            }
        } else {
            v = v + c.value_e4;
            c.value_e4 = v;
            if (0.0f >= v) {
                c.value_e0 = 0;
                c.value_e4 = 0.0f;
            }
        }
        if (c.f1.manager == nullptr) sub_140b99cb0();
        ticks = reinterpret_cast<std::int32_t (*)(void*)>(c.f1.invoker)(&c.f1);
    }
    float dt = static_cast<float>(ticks) / (-0.5f * timing[3] + timing[0]);
    float a = BitsToFloat(sub_14073e870(pl + 0x198));
    float b = BitsToFloat(sub_14073e870(pl + 0x194));
    float d2 = dt + dt;
    float n;
    if (a > b) {
        float t = a - d2;
        n = b > t ? b : t;
    } else {
        float t = a + d2;
        n = b < t ? b : t;
    }
    sub_14073e880(pl + 0x198, FloatToBits(n));
    float cd = BitsToFloat(sub_14073e870(pl + 0x98));
    if (cd > 0.0f) {
        cd = cd - dt;
        sub_14073e880(pl + 0x98, FloatToBits(cd));
        if (0.0f > cd) sub_14073e880(pl + 0x98, 0);
    }
    guard.normal = true;
    return dt;
}

// 0x1401a2ae0: applies the authoritative position of a player object.
std::uint64_t Player_SyncPosition(char* self, char* ev, std::uint64_t a3, std::uint64_t a4, float a5, float a6,
                                  bool keep) {
    char* entry = MapAt_1b18(self, F(std::int32_t, ev, 0x20));
    char* pl = F(char*, F(char*, entry, 0x28), 0x12b8);
    if (!keep) {
        sub_14073e880(pl + 4, F(std::uint32_t, ev, 0x28));
        sub_14073e880(pl + 8, F(std::uint32_t, ev, 0x2c));
    }
    sub_14019ff30(self, pl, a3, a4, a5, a6, F(std::int32_t, pl, 0x104));
    F(std::uint32_t, ev, 0x28) = F(std::uint32_t, pl, 0x4);
    F(std::uint32_t, ev, 0x2c) = F(std::uint32_t, pl, 0x8);
    F(std::uint32_t, ev, 0xd8) = F(std::uint32_t, pl, 0x88);
    std::uint32_t r = F(std::uint32_t, pl, 0x8c);
    F(std::uint32_t, ev, 0xdc) = r;
    return r;
}

// 0x14019af20: (re)loads the item cache and refreshes the item list snapshot.
namespace {
struct alignas(16) RawIfstream {
    unsigned char bytes[0x1f8];
};
struct IfstreamGuard {
    RawIfstream* s;
    bool armed;
    ~IfstreamGuard() {
        if (armed) sub_140abe600(s);
    }
};
struct ByteVec {
    char* begin;
    char* end;
    char* cap;
};
struct ByteVecGuard {
    ByteVec* v;
    bool armed;
    ~ByteVecGuard() {
        if (armed && v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};
struct StringDisposeGuard {
    RawString* s;
    bool armed;
    ~StringDisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};
struct ItemsGuard {
    char* p;
    ~ItemsGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x28);
    }
};
struct ExcGuard {
    void* exc;
    ~ExcGuard() {
        if (exc != nullptr) sub_140af2410(exc);
    }
};
struct Big4f0Guard {
    char* p;
    ~Big4f0Guard() {
        if (p != nullptr) sub_140af1ff0(p, 0x4f0);
    }
};

inline void SpAddRef(char* ctrl) {
    if (__atomic_add_fetch(&F(std::int32_t, ctrl, 0xc), 1, __ATOMIC_ACQ_REL) == 0) __builtin_trap();
}
inline void SpRelease(char* ctrl) {
    if (__atomic_sub_fetch(&F(std::int32_t, ctrl, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
}

void LoadItemCache(char* self) {
    RawString path;
    sub_14030a8b0(&path);
    StringDisposeGuard pathg{&path, true};
    if (path.len + 0x8000000000000010ull <= 0xe) sub_140b99a30(GB_GP(const char, 0x140be6ff7));
    RawString* r = static_cast<RawString*>(sub_140ad2390(&path, GB_GP(const char, 0x140be700c), 0xf));
    RawString full;
    full.ptr = full.buf;
    char* rb = r->buf;
    std::uint64_t n;
    if (r->ptr == rb) {
        n = r->len;
        std::uint32_t cnt = static_cast<std::uint32_t>(n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) full.buf[i] = rb[i];
        n = r->len;
    } else {
        full.ptr = r->ptr;
        full.cap = r->cap;
        n = r->len;
    }
    r->ptr = rb;
    rb[0] = 0;
    r->len = 0;
    full.len = n;
    RawIfstream ifs;
    {
        StringDisposeGuard fullg{&full, true};
        sub_140abde70(&ifs, &full, 4);
        fullg.armed = false;
    }
    DisposeInline(&full);
    pathg.armed = false;
    DisposeInline(&path);
    IfstreamGuard ifg{&ifs, true};

    char* s = reinterpret_cast<char*>(&ifs);
    char* base_vptr = F(char*, s, 0);
    std::uint64_t it_end[2] = {GB_G(std::uint64_t, 0x140be7fc0), GB_G(std::uint64_t, 0x140be7fc8)};
    std::uint64_t it_begin[2];
    it_begin[0] = F(std::uint64_t, s + 0xe8, F(std::int64_t, base_vptr, -0x18));  // rdbuf()
    it_begin[1] = 0xffffffffull;
    ByteVec vec;
    sub_140239550(&vec, it_begin, it_end);
    ByteVecGuard vg{&vec, true};
    char* items = static_cast<char*>(sub_140af2030(0x28));
    {
        ItemsGuard ig{items};
        sub_140741220(items, &vec);
        ig.p = nullptr;
    }
    char* old = F(char*, self, 0x1908);
    F(char*, self, 0x1908) = items;
    if (old != nullptr) {
        sub_140082e60(old + 8);
        sub_140af1ff0(old, 0x28);
        items = F(char*, self, 0x1908);
    }
    if (static_cast<std::uint64_t>(F(char*, items, 0x10) - F(char*, items, 0x8)) != 0x1746c0) {
        void* exc = sub_140af2120(0x10);
        ExcGuard eg{exc};
        sub_140aa5ba0(exc, GB_GP(const char, 0x140be7020));
        eg.exc = nullptr;
        sub_140af2760(exc, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    char* db = static_cast<char*>(sub_140af2030(0x4f0));
    {
        Big4f0Guard bg{db};
        sub_140365cc0(db, items, self + 0x1a18);
        bg.p = nullptr;
    }
    char* olddb = F(char*, self, 0x1900);
    F(char*, self, 0x1900) = db;
    if (olddb != nullptr) {
        sub_14024b2a0(olddb);
        sub_140af1ff0(olddb, 0x4f0);
    }
    vg.armed = false;
    if (vec.begin != nullptr) sub_140af1ff0(vec.begin, static_cast<std::uint64_t>(vec.cap - vec.begin));

    // ~basic_ifstream (inlined in the original)
    ifg.armed = false;
    char* vt = GB_G(char*, 0x140d08ee0);
    F(char*, s, 0xe0) = vt + 0x40;
    F(char*, s, 0x0) = vt + 0x18;
    F(char*, s, 0x10) = GB_G(char*, 0x140d08e90) + 0x10;
    try {
        sub_140ab0eb0(s + 0x10);
    } catch (...) {
    }
    sub_140aa7310(s + 0x58);
    F(char*, s, 0x10) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(s + 0x48);
    char* vtt = GB_G(char*, 0x140d07de0);
    char* v1 = F(char*, vtt, 0x8);
    char* v2 = F(char*, vtt, 0x10);
    F(char*, s, 0x0) = v1;
    F(char*, s, F(std::int64_t, v1, -0x18)) = v2;
    F(std::uint64_t, s, 0x8) = 0;
    F(char*, s, 0xe0) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(s + 0xe0);
}
}  // namespace

void ItemCache_Refresh(char* self) {
    sub_14020bf30(self);
    if (F(char*, self, 0x1900) == nullptr) LoadItemCache(self);
    char* b = F(char*, self, 0x1900);
    sub_14035caf0(F(void*, b, 0x120), F(void*, b, 0x128));
    char* tree = sub_1407b0fb0(b + 0x218, b + 0x240);
    b = F(char*, self, 0x1900);
    sub_14035caf0(F(void*, b, 0x120), F(void*, b, 0x128));
    sub_1407cda80(b + 0x20);
    char* src = F(char*, self, 0x1900);
    std::uint64_t sp0 = F(std::uint64_t, src, 0x218);
    char* sp1 = F(char*, src, 0x220);
    if (sp1 != nullptr) SpAddRef(sp1);
    char* oldc = F(char*, self, 0x1918);
    F(std::uint64_t, self, 0x1910) = sp0;
    F(char*, self, 0x1918) = sp1;
    if (oldc != nullptr) SpRelease(oldc);

    char* vb = F(char*, self, 0x1920);
    char* ve = F(char*, self, 0x1928);
    if (vb != ve) {
        for (char* e = vb; e != ve; e += 0x10) {
            char* c = F(char*, e, 0x8);
            if (c != nullptr) SpRelease(c);
        }
        F(char*, self, 0x1928) = vb;
    }
    char* header = tree + 8;
    for (char* node = F(char*, tree, 0x18); node != header; node = sub_140aec260(node)) {
        char* p = F(char*, node, 0x28);
        if (p == nullptr) continue;
        char* ctrl = F(char*, node, 0x30);
        if (ctrl != nullptr) SpAddRef(ctrl);
        char* end = F(char*, self, 0x1928);
        char* cap = F(char*, self, 0x1930);
        if (end != cap) {
            F(char*, end, 0) = p;
            F(char*, end, 8) = ctrl;
            F(char*, self, 0x1928) = end + 0x10;
            continue;
        }
        char* begin = F(char*, self, 0x1920);
        std::uint64_t used = static_cast<std::uint64_t>(end - begin);
        std::uint64_t cnt = static_cast<std::uint64_t>(static_cast<std::int64_t>(used) >> 4);
        if (cnt == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140be6760));
        std::uint64_t grow = cnt != 0 ? cnt : 1;
        std::uint64_t ncap = cnt + grow;
        if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
        std::uint64_t bytes = ncap << 4;
        char* nb = static_cast<char*>(sub_140af2030(bytes));
        F(char*, nb + used, 0) = p;
        F(char*, nb + used, 8) = ctrl;
        char* nend;
        if (end == begin) {
            nend = nb + 0x10;
            if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
        } else {
            std::uint64_t total = ((static_cast<std::uint64_t>(end - 0x10 - begin)) >> 4) + 1;
            std::uint64_t off = 0;
            for (std::uint64_t i = 0; i < total; ++i, off += 0x10) {
                F(std::uint64_t, nb + off, 0) = F(std::uint64_t, begin + off, 0);
                F(std::uint64_t, nb + off, 8) = F(std::uint64_t, begin + off, 8);
            }
            nend = nb + used + 0x10;
            sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
        }
        F(char*, self, 0x1920) = nb;
        F(char*, self, 0x1928) = nend;
        F(char*, self, 0x1930) = nb + bytes;
    }
    self[0x1938] = 1;
}

// 0x14019bcc0: applies a pending spawn/teleport record (or the stored one)
// to the local player object; returns the event's flag byte when applied.
namespace {
struct alignas(16) SpawnRec {
    std::uint64_t id_00;
    std::uint64_t value_08;
    std::uint64_t value_10;
    RawString name_18;
    double clamp_38[2];
    double size_48[2];
    double value_58[2];
    double pos_68[2];
    std::uint8_t copy_78[0x40];
    std::uint64_t value_b8;
    std::uint8_t flag_c0;
    std::uint8_t pad_c1[7];
    std::uint8_t tail_c8[0x20];
};
static_assert(offsetof(SpawnRec, name_18) == 0x18);
static_assert(offsetof(SpawnRec, clamp_38) == 0x38);
static_assert(offsetof(SpawnRec, pos_68) == 0x68);
static_assert(offsetof(SpawnRec, value_b8) == 0xb8);
static_assert(offsetof(SpawnRec, flag_c0) == 0xc0);
static_assert(sizeof(SpawnRec) == 0xf0);

struct SpawnRecGuard {
    SpawnRec* r;
    ~SpawnRecGuard() {
        if (r != nullptr) sub_140acf650(&r->name_18);
    }
};
}  // namespace

std::uint32_t Player_ApplySpawn(char* self, char* ev, char* world) {
    std::uint32_t ret = static_cast<std::uint8_t>(ev[0x78]);
    if (ret == 0) return 0;
    if (F(std::int32_t, ev, 0x20) != F(std::int32_t, world, 0x188)) return 0;

    SpawnRec L;
    InitEmpty(&L.name_18);
    std::memset(&L, 0, 0x18);
    std::memset(L.clamp_38, 0, 0x20);
    L.value_58[0] = 0.0;
    L.value_58[1] = 1000.0;
    L.pos_68[0] = 20.0;
    L.pos_68[1] = 30.0;
    std::memset(L.copy_78, 0, 0x40);
    {
        // +0x98 word = 0, +0xa0 = 0.5 (double), +0xa8 = 0
        F(std::uint16_t, &L, 0x98) = 0;
        F(double, &L, 0xa0) = 0.5;
        F(std::uint64_t, &L, 0xa8) = 0;
    }
    L.value_b8 = 0;
    L.flag_c0 = 0;
    std::memset(L.tail_c8, 0, 0x20);
    SpawnRecGuard lg{&L};

    bool have = false;  // r15b
    std::uint8_t wflag = static_cast<std::uint8_t>(world[0x18c]);
    bool scan = true;
    if (wflag != 0) {
        char** pp = F(char**, self, 0x68);
        char* rec;
        if (pp != nullptr && (rec = *reinterpret_cast<char**>(*pp)) != nullptr) {
            L.id_00 = F(std::uint64_t, rec, 0x0);
            L.value_08 = F(std::uint64_t, rec, 0x8);
            L.value_10 = F(std::uint64_t, rec, 0x10);
            sub_140ad2440(&L.name_18, rec + 0x18);
            std::uint8_t evflag = static_cast<std::uint8_t>(ev[0x2f4]);
            std::memcpy(reinterpret_cast<char*>(&L) + 0x38, rec + 0x38, 0x80);  // +0x38 .. +0xb8
            L.value_b8 = F(std::uint64_t, rec, 0xb8);
            L.flag_c0 = static_cast<std::uint8_t>(rec[0xc0]);
            std::memcpy(L.tail_c8, rec + 0xc8, 0x20);
            if (evflag != 0) {
                have = false;
            } else {
                bool outside = L.pos_68[0] > static_cast<double>(F(std::uint32_t, world, 0x38)) * 32.0 ||
                               L.pos_68[1] > static_cast<double>(F(std::uint32_t, world, 0x3c)) * 32.0;
                if (!outside) {
                    have = wflag != 0;
                } else {
                    have = false;
                    char** slot = reinterpret_cast<char**>(*F(char**, self, 0x68));
                    char* cur = *slot;
                    if (cur != nullptr && F(std::uint64_t, cur, 0) == L.id_00 &&
                        F(std::uint64_t, cur, 0x20) == L.name_18.len) {
                        std::uint64_t n = F(std::uint64_t, cur, 0x20);
                        char* cp = F(char*, cur, 0x18);
                        bool same = true;
                        if (n != 0) same = gb_memcmp(cp, L.name_18.ptr, n) == 0;
                        if (same) {
                            *slot = nullptr;
                            if (cp != cur + 0x28) sub_140af1ff0(cp, F(std::uint64_t, cur, 0x28) + 1);
                            sub_140af1ff0(cur, 0xe8);
                        }
                    }
                }
            }
            if (F(char*, self, 0x1b20) == nullptr) scan = false;
        } else if (F(char*, self, 0x1b20) == nullptr) {
            lg.r = nullptr;
            return 0;
        }
    } else if (F(char*, self, 0x1b20) == nullptr) {
        lg.r = nullptr;
        return 0;
    }

    char* pl = nullptr;
    if (scan) {
        std::int32_t key = F(std::int32_t, ev, 0x20);
        char* header = self + 0x1b18;
        char* best = header;
        char* node = F(char*, self, 0x1b20);
        do {
            char* left = F(char*, node, 0x10);
            char* right = F(char*, node, 0x18);
            if (key > F(std::int32_t, node, 0x20)) {
                node = right;
            } else {
                best = node;
                node = left;
            }
        } while (node != nullptr);
        if (best != header && key >= F(std::int32_t, best, 0x20)) pl = F(char*, F(char*, best, 0x28), 0x12b8);
    }
    if (pl == nullptr) {
        DisposeInline(&L.name_18);
        lg.r = nullptr;
        return 0;
    }

    std::int32_t key = F(std::int32_t, ev, 0x20);
    enum { kApply, kStored, kReset } path;
    bool set_ids = false;
    bool set_minus = false;
    std::uint64_t cur = F(std::uint64_t, self, 0xe0);
    if (cur == 0) {
        path = have ? kApply : kReset;
        set_ids = have;
    } else {
        std::int32_t ck = F(std::int32_t, self, 0xe8);
        if (have) {
            if (cur == L.id_00) {
                if (key == ck) {
                    path = kApply;
                } else {
                    path = kApply;
                    set_ids = true;
                    set_minus = true;
                }
            } else if (key == ck) {
                path = kStored;
            } else {
                path = kApply;
                set_ids = true;
                set_minus = true;
            }
        } else if (key == ck) {
            path = kStored;
        } else {
            F(std::uint64_t, self, 0xe0) = 0;
            F(std::int32_t, self, 0xe8) = -1;
            path = kReset;
        }
    }

    if (path == kStored) {
        float sx = F(float, self, 0xec);
        F(float, ev, 0x30) = sx;
        float sy = F(float, self, 0xf0);
        F(float, ev, 0x34) = sy;
        F(float, pl, 0xc) = sx;
        F(float, pl, 0x10) = sy;
        F(float, pl, 0x1c) = sx / 6.6f;
        F(float, pl, 0x20) = sy / 1.3f;
        ev[0x2c9] = 0;
        ev[0x2d9] = 0;
        std::memset(ev + 0xd0, 0, 0x10);
        sub_14073e880(pl + 0x88, 0);
        sub_14073e880(pl + 0x8c, 0);
        float v = BitsToFloat(sub_14073e870(pl + 0xc8));
        sub_14073e880(pl + 0xbc, FloatToBits(0.5f * v + 0.0f));
        sub_14073e880(pl + 0xc4, FloatToBits(v + 0.0f));
        v = BitsToFloat(sub_14073e870(pl + 0xd8));
        sub_14073e880(pl + 0xcc, FloatToBits(0.5f * v + 0.0f));
        sub_14073e880(pl + 0xd4, FloatToBits(v + 0.0f));
        pl[0xdd] = 0;
        pl[0xf8] = 0;
        pl[0xb8] = 0;
        sub_14073e880(pl + 4, F(std::uint32_t, ev, 0x28));
        sub_14073e880(pl + 8, F(std::uint32_t, ev, 0x2c));
        sub_1407e3ab0(pl);
        sub_1401a7c70(self);
        F(std::uint64_t, self, 0xe0) = 0;
        F(std::int32_t, self, 0xe8) = -1;
        if (have) {
            path = kApply;
            set_ids = true;
        } else {
            path = kReset;
        }
    }

    if (path == kReset) {
        sub_14009d070(F(void*, self, 0x88));
        F(std::uint64_t, self, 0x88) = 0;
        F(char*, self, 0x90) = self + 0x80;
        F(char*, self, 0x98) = self + 0x80;
        F(std::uint64_t, self, 0xc0) = 0;
        F(std::uint64_t, self, 0xd8) = 0;
        std::memset(self + 0xa0, 0, 0x20);
        std::memset(self + 0xc8, 0, 0x10);
        DisposeInline(&L.name_18);
        lg.r = nullptr;
        return 0;
    }

    if (set_ids) {
        if (set_minus) F(std::int32_t, self, 0xe8) = -1;
        std::int32_t k = F(std::int32_t, ev, 0x20);
        F(std::uint64_t, self, 0xe0) = L.id_00;
        F(std::int32_t, self, 0xe8) = k;
        F(std::uint64_t, self, 0xec) = F(std::uint64_t, ev, 0x30);
        sub_1401a7c70(self);
    }

    // apply the record
    double d0 = L.pos_68[0];
    double d1 = L.pos_68[1];
    float f0 = static_cast<float>(d0);
    float f1 = static_cast<float>(d1);
    F(float, ev, 0x30) = f0;
    F(float, ev, 0x34) = f1;
    {
        double lim = static_cast<double>(F(std::uint32_t, world, 0x38)) * 32.0 - d0;
        double c = L.clamp_38[0];
        double m = c < lim ? c : lim;
        F(float, ev, 0x28) = m > 0.0 ? static_cast<float>(m) : 0.0f;
    }
    {
        double lim = static_cast<double>(F(std::uint32_t, world, 0x3c)) * 32.0 - d1;
        double c = L.clamp_38[1];
        double m = c < lim ? c : lim;
        F(float, ev, 0x2c) = m > 0.0 ? static_cast<float>(m) : 0.0f;
    }
    F(std::uint16_t, ev, 0x2d8) = 0;
    float q0 = f0 / 6.6f;
    float q1 = f1 / 1.3f;
    ev[0x2c9] = 0;
    float s0 = static_cast<float>(L.size_48[0]);
    float s1 = static_cast<float>(L.size_48[1]);
    F(std::uint64_t, ev, 0xd8) = 0;
    ev[0x2d0] = 0;
    F(float, ev, 0xd0) = s0;
    F(float, ev, 0xd4) = s1;
    F(float, pl, 0xc) = f0;
    F(float, pl, 0x10) = f1;
    F(float, pl, 0x1c) = q0;
    F(float, pl, 0x20) = q1;
    sub_14073e880(pl + 0x88, 0);
    sub_14073e880(pl + 0x8c, 0);
    sub_14073e880(pl + 4, F(std::uint32_t, ev, 0x28));
    sub_14073e880(pl + 8, F(std::uint32_t, ev, 0x2c));
    float bx = F(float, ev, 0xd0);
    float w = BitsToFloat(sub_14078f240(pl, 0xc8));
    sub_14073e880(pl + 0xbc, FloatToBits(0.5f * w + bx));
    sub_14078f310(pl, 0xc4, FloatToBits(w + bx));
    float by = F(float, ev, 0xd4);
    w = BitsToFloat(sub_14078f240(pl, 0xd8));
    sub_14073e880(pl + 0xcc, FloatToBits(0.5f * w + by));
    sub_14078f310(pl, 0xd4, FloatToBits(w + by));
    pl[0xdd] = 0;
    F(std::uint16_t, pl, 0xf8) = 0;
    F(std::uint16_t, pl, 0xb8) = 0;
    sub_1407e3ab0(pl);
    DisposeInline(&L.name_18);
    lg.r = nullptr;
    return ret;
}

// 0x140198db0: silkworm tile timer update (builds the tile-timing callback
// set, evaluates the tile and schedules the timer).
namespace {
struct alignas(16) TimingCallbacks {
    RawFunction f[11];  // +0x00 .. +0x160
};
static_assert(sizeof(TimingCallbacks) == 0x160);

struct TimingCallbacksGuard {
    TimingCallbacks* c;
    bool armed;
    ~TimingCallbacksGuard() {
        if (armed) sub_1401917f0(c);
    }
};

struct alignas(16) TileTimerState {
    unsigned char bytes[0xd0];
};
struct TileTimerStateGuard {
    TileTimerState* s;
    bool armed;
    ~TileTimerStateGuard() {
        if (armed) sub_1401d0260(s);
    }
};

// std::function move-assignment as inlined in the binary:
// function(std::move(src)).swap(dst) and destruction of the temporary.
inline void FnMoveAssign(RawFunction* dst, RawFunction* src) {
    void* mgr = src->manager;
    void* inv = src->invoker;
    RawFunction m{{0, 0}, nullptr, nullptr};
    if (mgr != nullptr) {
        m.data[0] = src->data[0];
        m.data[1] = src->data[1];
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    RawFunction old = *dst;
    dst->data[0] = m.data[0];
    dst->data[1] = m.data[1];
    dst->manager = mgr;
    dst->invoker = inv;
    m = old;
    if (m.manager != nullptr) reinterpret_cast<Manager>(m.manager)(&m, &m, 3);
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* exc = sub_140af2120(0x10);
    ExcGuard eg{exc};
    sub_140ac6080(exc, msg);
    eg.exc = nullptr;
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// Heap functor of the wrapping lambda: { std::function inner; owner }.
struct WrapLambda {
    RawFunction inner;
    char* owner;
};
static_assert(sizeof(WrapLambda) == 0x28);
}  // namespace

void Silkworm_UpdateTileTimer(char* self, char* tile, void* a3, std::uint8_t mirrored) {
    void* timers = sub_140360740(F(void*, self, 0x1900));
    TimingCallbacks C;
    std::memset(&C, 0, sizeof(C));
    C.f[2].manager = FnAddr(&sub_14024d070);
    C.f[2].invoker = FnAddr(&sub_14024d040);
    C.f[3].manager = FnAddr(&sub_14024d0a0);
    C.f[3].invoker = FnAddr(&sub_140254630);
    C.f[4].manager = FnAddr(&sub_14024d0d0);
    C.f[4].invoker = FnAddr(&sub_140254690);
    C.f[5].manager = FnAddr(&sub_14024d100);
    C.f[5].invoker = FnAddr(&sub_140254700);
    C.f[7].data[0] = reinterpret_cast<std::uint64_t>(self);
    C.f[7].data[1] = reinterpret_cast<std::uint64_t>(a3);
    C.f[7].manager = FnAddr(&sub_14024d130);
    C.f[7].invoker = FnAddr(&sub_1402501e0);
    TimingCallbacksGuard cg{&C, true};
    {
        RawFunction T{{reinterpret_cast<std::uint64_t>(self), 0}, FnAddr(&sub_140234cc0), FnAddr(&sub_140234c40)};
        FunctionGuard tg{&T};
        RawFunction R[2];
        sub_14035d930(R, F(void*, self, 0x1900), &T);
        FnMoveAssign(&C.f[8], &R[0]);
        FnMoveAssign(&C.f[9], &R[1]);
        DestroyFunction(&R[1]);
        DestroyFunction(&R[0]);
    }
    if (F(std::uint64_t, self, 0x378) != 0) {
        RawFunction W{{0, 0}, nullptr, nullptr};
        FunctionGuard wg{&W};
        WrapLambda V;
        V.inner = RawFunction{{0, 0}, nullptr, nullptr};
        void* vinv = nullptr;
        void* vmgr = nullptr;
        if (C.f[9].manager != nullptr) {
            reinterpret_cast<Manager>(C.f[9].manager)(&W, &C.f[9], 2);
            W.manager = C.f[9].manager;
            W.invoker = C.f[9].invoker;
            if (W.manager != nullptr) {
                reinterpret_cast<Manager>(W.manager)(&V.inner, &W, 2);
                vinv = W.invoker;
                vmgr = W.manager;
                V.inner.invoker = vinv;
                V.inner.manager = vmgr;
            }
        }
        V.owner = self;
        WrapLambda* p = static_cast<WrapLambda*>(sub_140af2030(0x28));
        p->inner.manager = nullptr;
        p->inner.data[0] = 0;
        p->inner.data[1] = 0;
        p->inner.invoker = vinv;
        if (vmgr != nullptr) {
            p->inner.manager = vmgr;
            p->inner.data[0] = V.inner.data[0];
            p->inner.data[1] = V.inner.data[1];
            V.inner.manager = nullptr;
            V.inner.invoker = nullptr;
        }
        p->owner = self;
        RawFunction M = C.f[9];
        C.f[9].data[0] = reinterpret_cast<std::uint64_t>(p);
        C.f[9].data[1] = 0;
        C.f[9].manager = FnAddr(&sub_140250250);
        C.f[9].invoker = FnAddr(&sub_14024e470);
        if (M.manager != nullptr) {
            reinterpret_cast<Manager>(M.manager)(&M, &M, 3);
            DestroyFunction(&V.inner);
        }
    }
    std::uint8_t kind = static_cast<std::uint8_t>(tile[0x1c]);
    if ((tile[0xa0] != 0 || kind != 0) && kind == 0x1f) {
        TileTimerState S;
        sub_14075c3c0(&S, tile);
        TileTimerStateGuard sg{&S, true};
        if (S.bytes[8] == 0x1f) {
            std::uint32_t flags = static_cast<std::uint32_t>(mirrored) << 7;
            std::uint16_t pos16 = F(std::uint16_t, tile, 0);
            if (C.f[3].manager == nullptr || C.f[4].manager == nullptr || C.f[5].manager == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140be6f60));
            reinterpret_cast<void (*)(void*)>(C.f[3].invoker)(&C.f[3]);
            if (C.f[4].manager == nullptr) sub_140b99cb0();
            std::int32_t now = reinterpret_cast<std::int32_t (*)(void*)>(C.f[4].invoker)(&C.f[4]);
            if (C.f[5].manager == nullptr) sub_140b99cb0();
            std::uint32_t h = reinterpret_cast<std::uint32_t (*)(void*, void*)>(C.f[5].invoker)(&C.f[5], &now);
            std::uint8_t fl = S.bytes[9];
            if ((fl & 1) == 0) {
                std::uint32_t sum = 1000u * (pos16 & 0xffu) + 1500u * (pos16 >> 8) + h;
                std::uint32_t t = sum % 20000u;
                fl = t <= 0x270f ? static_cast<std::uint8_t>(fl | 0x20) : static_cast<std::uint8_t>(fl & 0xdf);
                S.bytes[9] = fl;
            }
            std::uint64_t pos = sub_14079bf70(tile, pos16);
            float px = BitsToFloat(static_cast<std::uint32_t>(pos));
            float py = BitsToFloat(static_cast<std::uint32_t>(pos >> 32));
            if (mirrored != 0) {
                px = px + -4.0f;
                py = py + 4.0f;
            }
            {
                RawFunction G{{reinterpret_cast<std::uint64_t>(&C), 0}, FnAddr(&sub_1407c72a0),
                              FnAddr(&sub_1407c72e0)};
                FunctionGuard gg{&G};
                sub_1407953a0(&S, &G);
            }
            std::int32_t dur = F(std::int32_t, S.bytes, 0x8c);
            if (S.bytes[0x95] == 0) ThrowInvalidArgument(GB_GP(const char, 0x140be6f88));
            struct {
                std::uint64_t a;
                std::uint64_t b;
                void* c;
            } z{0, 0, S.bytes + 0x98};
            float P[2] = {px, py};
            sub_14085fa70(timers, P, flags, static_cast<std::uint32_t>(fl), dur, &z, static_cast<std::uint32_t>(S.bytes[0x94]), 1.0f,
                          -1.0f, 0, 0, &C);
        }
        sub_1407cb5f0(tile, &S);
        sg.armed = false;
        sub_1401d0260(&S);
    }
    cg.armed = false;
    for (int i = 10; i >= 0; --i) DestroyFunction(&C.f[i]);
}

}  // namespace gt::world

GB_HOOK(0x14019b7a0, gt::world::Lambda_14019b7a0)
GB_HOOK(0x14019b820, gt::world::Lambda_14019b820)
GB_HOOK(0x14019b870, gt::world::Lambda_14019b870)
GB_HOOK(0x14019ba30, gt::world::Lambda_14019ba30)
GB_HOOK(0x14019bca0, gt::world::Lambda_14019bca0)
GB_HOOK(0x14019b5c0, gt::world::SixteenFunctions_Destroy)
GB_HOOK(0x14019cca0, gt::world::ThreeMaps_Destroy)
GB_HOOK(0x14019c630, gt::world::TileQuery_Init)
GB_HOOK(0x14019ad70, gt::world::World_SetName)
GB_HOOK(0x14019c6a0, gt::world::Fishing_OnTileEvent)
GB_HOOK(0x14019caf0, gt::world::Tile_GetCenter)
GB_HOOK(0x14019cd50, gt::world::Player_UpdateCooldowns)
GB_HOOK(0x1401a2ae0, gt::world::Player_SyncPosition)
GB_HOOK(0x14019af20, gt::world::ItemCache_Refresh)
GB_HOOK(0x14019bcc0, gt::world::Player_ApplySpawn)
GB_HOOK(0x140198db0, gt::world::Silkworm_UpdateTileTimer)
