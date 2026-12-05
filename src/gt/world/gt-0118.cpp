// Batch gt-0118 (index 117): 0x1401e8960 .. 0x1401f2710, world / tiles / rendering.
//
// The `world` object used here (rcx of most functions) holds a number of
// std::map<int, ...> keyed by a player/net id (int at +0x20 of the object passed
// in rdx).  libstdc++ _Rb_tree layout: map object = { cmp, header(+0x08),
// root(+0x10) ...}, node = { color, parent, left(+0x10), right(+0x18),
// key(+0x20), value(+0x24/+0x28) }.  Every lookup in the original is the
// inlined lower_bound loop followed by `it == end || key < it->key`; misses
// either throw out_of_range via std::__throw_out_of_range ("map::at") or go
// through an LTO-specialised _M_emplace_hint_unique(tree, hint, &key_ptr).
//
// 0x1407e2340(target, EventArg*, extra) receives a 0x108-byte stack object
// whose first member is a std::string built from (ptr, len); the remaining
// members are zero apart from two further SSO strings at +0x28/+0x50 and a
// qword -1 at +0xc8.  The three strings are released in the order
// +0x00, +0x50, +0x28 (also on the unwind path).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // string::_M_create
void sub_140ad2440(void* dst, const void* src);                          // string::_M_assign
void sub_1400883a0(void* str, const char* src, std::uint64_t len);       // string::_M_construct(ptr, len)
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* e);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);          // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                           // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                             // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a80(const char* what);                       // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                                       // std::__throw_bad_function_call
std::uint64_t sub_140305160(const char* fmt, ...);                       // logger
void* sub_140aec260(void* node);                                         // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                         // _Rb_tree_decrement
void sub_140aecde0(bool insert_left, void* x, void* p, void* header);    // _Rb_tree_insert_and_rebalance
void* sub_140af2030(std::uint64_t size);                                 // operator new(size_t)
std::uint32_t sub_14077cc00(void* obj, std::uint32_t id);
void sub_140794720(void* player, std::uint32_t a5, std::uint32_t a6, std::uint32_t a7, void* ctx);
void sub_1401f0e50(void* ctx);                                           // destructor of the 0x1b0 context
void* sub_14030d300();
void* sub_140008d50();
void sub_14030a6a0(void* out_string);
void sub_1407926c0(void* out_string, void* a4, void* req);
float sub_14024f200(void* fn);                                           // lambda invoker: float()
void sub_140251800(void* node);                                          // _Rb_tree::_M_erase (local map)
void sub_1407e5ee0(void* fn, void* arg);
bool sub_14024c0f0(void* dst, const void* src, int op);                  // lambda manager

void sub_1407e2340(void* target, void* arg, void* extra);
void sub_14073e880(void* counter, std::uint32_t value);
std::int32_t sub_14073e870(void* counter);
std::uint16_t* sub_14079bfb0(std::uint32_t a, std::uint32_t b, void* c, std::uint32_t d, std::int32_t e);
void sub_1401c9c70(void* world, void* player, void* a3, std::uint16_t* tile, std::uint32_t a4,
                   std::int32_t a7);
void sub_1407909a0(void* obj, void* fns);
void sub_1407907d0(void* obj);

// LTO-specialised std::map::_M_emplace_hint_unique(tree, hint, &key_ptr)
void* sub_140251da0(void* tree, void* hint, void* key_ref);
void* sub_140242250(void* tree, void* hint, void* key_ref);
void* sub_140251180(void* tree, void* hint, void* key_ref);
void* sub_1402514b0(void* tree, void* hint, void* key_ref);
void* sub_140243430(void* tree, void* hint, void* key_ref);
void* sub_140241720(void* tree, void* hint, void* key_ref);

void sub_14075f610(void* dst, void* src);
void sub_140001e00(void* obj);                                            // destructor of the 0x60-byte temp
void sub_140790f70(void* obj);
void sub_1407ca810(void* obj, std::uint32_t off, std::uint32_t bits);
std::uint32_t sub_1407ca770(void* obj, std::uint32_t off);
void sub_140075c40(void* str, const char* s, void* alloc);              // std::string(const char*, alloc)
void sub_140acf650(void* str);                                           // std::string::~string
bool sub_14024c1e0(void* dst, const void* src, int op);                  // lambda manager
}

namespace gt::world {

namespace {

template <class T>
inline T& F(void* p, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

using Emplacer = void* (*)(void*, void*, void*);

// Inlined lower_bound on a std::map<int, ...> at `tree`; returns the header
// when the key is absent.
inline char* MapLowerBound(char* tree, std::int32_t key) {
    char* header = tree + 0x08;
    char* y = header;
    char* x = F<char*>(tree, 0x10);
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

inline char* MapFind(char* tree, std::int32_t key) {
    char* y = MapLowerBound(tree, key);
    if (y == tree + 0x08 || key < F<std::int32_t>(y, 0x20)) return nullptr;
    return y;
}

// operator[]-style lookup: emplace through the original specialised helper.
inline char* MapFindOrEmplace(char* tree, void* key_ptr, Emplacer emplace) {
    std::int32_t key = *static_cast<std::int32_t*>(key_ptr);
    char* y = MapLowerBound(tree, key);
    if (y == tree + 0x08 || key < F<std::int32_t>(y, 0x20)) {
        void* ref = key_ptr;
        y = static_cast<char*>(emplace(tree, y, &ref));
    }
    return y;
}

// std::map::at miss
[[noreturn]] inline void ThrowMapAt() { sub_140b99a80(GB_GP(const char, 0x140beeca0)); }

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    struct FreeGuard {
        void* e;
        ~FreeGuard() {
            if (e != nullptr) sub_140af2410(e);
        }
    } g{e};
    sub_140aa5ba0(e, what);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

struct RawString {  // std::__cxx11::string
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

inline void DisposeString(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// layout: 0x108-byte argument of 0x1407e2340
struct alignas(16) EventArg {
    RawString str_00;              // +0x00
    std::uint64_t unknown_20;      // +0x20
    RawString str_28;              // +0x28 (layout of ptr/len/buf only)
    std::uint64_t unknown_48;      // +0x48
    RawString str_50;              // +0x50
    std::uint8_t unknown_70[0x58]; // +0x70
    std::int64_t value_c8;         // +0xc8 (-1)
    std::uint8_t unknown_d0[0x38]; // +0xd0
};
static_assert(offsetof(EventArg, str_28) == 0x28);
static_assert(offsetof(EventArg, str_50) == 0x50);
static_assert(offsetof(EventArg, value_c8) == 0xc8);
static_assert(sizeof(EventArg) == 0x110);  // 0x108 used, padded by alignas(16)

inline void EventArgInitTail(EventArg* a) {
    std::memset(reinterpret_cast<char*>(a) + 0x20, 0, 0xe8);
    a->str_28.ptr = a->str_28.buf;
    a->value_c8 = -1;
    a->str_50.ptr = a->str_50.buf;
    a->str_00.ptr = a->str_00.buf;
}

struct EventArgTailGuard {
    EventArg* a;
    ~EventArgTailGuard() {
        DisposeString(&a->str_50);
        DisposeString(&a->str_28);
    }
};
struct EventArgHeadGuard {
    EventArg* a;
    ~EventArgHeadGuard() { DisposeString(&a->str_00); }
};

// Inlined std::string(const char*, len) construction into a->str_00
// (the original copies len + 1 bytes, i.e. including the terminator).
inline void EventArgSetString(EventArg* a, const char* src, std::uint64_t len) {
    std::uint64_t n = len;
    char* p = a->str_00.buf;
    if (n > 0xf) {
        p = static_cast<char*>(sub_140ad2550(&a->str_00, &n, 0));
        a->str_00.ptr = p;
        a->str_00.cap = n;
    }
    std::memcpy(p, src, n + 1);
    a->str_00.len = n;
}

inline void PostEvent(void* target, const char* src, std::uint64_t len, void* extra) {
    EventArg a;
    EventArgInitTail(&a);
    EventArgTailGuard tail{&a};
    EventArgHeadGuard head{&a};
    EventArgSetString(&a, src, len);
    sub_1407e2340(target, &a, extra);
}

using Manager = bool (*)(void*, const void*, int);

struct FnSlot {  // libstdc++ std::function, 0x20 bytes
    void* data[2];
    Manager manager;  // +0x10
    void* invoker;    // +0x18
};
static_assert(sizeof(FnSlot) == 0x20);

inline void DestroyFn(FnSlot* f) {
    Manager m = f->manager;
    if (m != nullptr) m(f, f, 3);
}

}  // namespace

// 0x1401f05c0: map<int, 16-byte value> at world+0x4a8; returns zero when absent.
void* sub_1401f05c0(void* result, char* world, std::int32_t key) {
    char* n = MapFind(world + 0x4a8, key);
    if (n == nullptr) {
        std::memset(result, 0, 16);
    } else {
        std::memcpy(result, n + 0x24, 16);
    }
    return result;
}

// 0x1401f0630: map<int, std::string> at world+0x4d8; returns a copy or "".
void* sub_1401f0630(void* result, char* world, std::int32_t key) {
    RawString* r = static_cast<RawString*>(result);
    char* n = MapFind(world + 0x4d8, key);
    if (n == nullptr) {
        r->buf[0] = 0;
        r->ptr = r->buf;
        r->len = 0;
        return r;
    }
    RawString* s = reinterpret_cast<RawString*>(n + 0x28);
    std::uint64_t len = s->len;
    char* p = r->buf;
    r->ptr = p;
    const char* src = s->ptr;
    if (len > 0xf) {
        p = static_cast<char*>(sub_140ad2550(r, &len, 0));
        r->ptr = p;
        r->cap = len;
    }
    std::memcpy(p, src, len + 1);
    r->len = len;
    return r;
}

// 0x1401f0760: map<int, 32-byte value> at world+0x478.
void* sub_1401f0760(void* result, char* world, std::int32_t key) {
    char* n = MapFind(world + 0x478, key);
    if (n == nullptr) {
        std::memset(result, 0, 32);
    } else {
        std::memcpy(result, n + 0x24, 16);
        std::memcpy(static_cast<char*>(result) + 16, n + 0x34, 16);
    }
    return result;
}

// 0x1401f07e0
std::uint64_t sub_1401f07e0(char* world, char* player, void* a3, std::uint32_t a4, std::uint32_t a5,
                            std::int32_t a6, std::uint8_t a7, std::uint16_t* tile) {
    if (tile == nullptr) {
        tile = sub_14079bfb0(F<std::uint32_t>(world, 0x1960), F<std::uint32_t>(world, 0x1964),
                             F<void*>(world, 0x1968), a5, a6);
        if (tile == nullptr) return sub_140305160(GB_GP(const char, 0x140beed84));
    }
    std::uint16_t w = *tile;
    std::uint32_t hi = static_cast<std::uint8_t>(w >> 8);
    std::uint32_t lo = static_cast<std::uint8_t>(w);
    if (F<std::uint8_t>(player, 0x78) != 0) F<std::uint32_t>(player, 0x2cc) |= 0xc00;
    F<std::int32_t>(player, 0x330) += 1;
    F<std::uint32_t>(player, 0x2e0) = a4;
    F<std::uint32_t>(player, 0x33c) = lo;
    F<std::uint32_t>(player, 0x340) = hi;
    F<std::uint32_t>(player, 0x344) = lo;
    F<std::uint32_t>(player, 0x348) = hi;
    if (a7 == 0) {
        char* n = MapFind(world + 0x1b10, F<std::int32_t>(player, 0x20));
        if (n == nullptr) ThrowMapAt();
        char* counters = F<char*>(F<char*>(n, 0x28), 0x12b8);
        sub_14073e880(counters + 0x120, a4);
        sub_14073e880(counters + 0xac, *reinterpret_cast<std::uint8_t*>(tile));
        sub_14073e880(counters + 0xb0, static_cast<std::uint8_t>(*tile >> 8));
    }
    sub_1401c9c70(world, player, a3, tile, a4, a7);
    std::int32_t count = F<std::int32_t>(player, 0x330);
    char* n1 = MapFindOrEmplace(world + 0x9158, player + 0x20, &sub_140242250);
    F<std::int32_t>(n1, 0x24) = count;
    char* n2 = MapFindOrEmplace(world + 0x478, player + 0x20, &sub_140251da0);
    std::uint32_t v = (F<std::uint32_t>(n2, 0x40) << 4) | 7;
    F<std::uint32_t>(n2, 0x40) = v;
    return v;
}

// 0x1401f0ac0
std::uint32_t sub_1401f0ac0(char* world, char* player, RawString* text) {
    char* n = MapFind(world + 0x1b10, F<std::int32_t>(player, 0x20));
    if (n == nullptr) ThrowMapAt();
    void* target = F<void*>(F<char*>(n, 0x28), 0x12b8);
    PostEvent(target, text->ptr, text->len, F<char*>(world, 0x1940) + 0x648);
    char* n2 = MapFindOrEmplace(world + 0x478, player + 0x20, &sub_140251da0);
    F<std::int32_t>(n2, 0x30) += 1;
    F<std::uint32_t>(n2, 0x3c) = F<std::uint32_t>(F<char*>(world, 0x1940), 0xcd4);
    std::uint32_t v = (F<std::uint32_t>(n2, 0x40) << 4) | 5;
    F<std::uint32_t>(n2, 0x40) = v;
    return v;
}

// 0x1401f0dc0: map<int, 40-byte value> at world+0x448.
void* sub_1401f0dc0(void* result, char* world, std::int32_t key) {
    char* n = MapFind(world + 0x448, key);
    if (n == nullptr) {
        std::memset(result, 0, 40);
    } else {
        std::memcpy(result, n + 0x24, 16);
        std::memcpy(static_cast<char*>(result) + 16, n + 0x34, 16);
        std::memcpy(static_cast<char*>(result) + 32, n + 0x44, 8);
    }
    return result;
}

// 0x1401f0e50: destroys the twelve std::function members of an object
// (members at +0x20 .. +0x190, reverse declaration order).
void sub_1401f0e50(char* self) {
    static constexpr std::uint16_t kOffsets[12] = {0x190, 0x170, 0x148, 0x128, 0x108, 0xe8,
                                                   0xc0,  0xa0,  0x80,  0x60,  0x40,  0x20};
    for (std::uint16_t off : kOffsets) DestroyFn(reinterpret_cast<FnSlot*>(self + off));
}

// 0x1401f0fc0: ctx = { world*, counter_record* }
void* sub_1401f0fc0(char** ctx, void* target, const char* text, std::uint64_t len) {
    PostEvent(target, text, len, ctx[0] + 0x648);
    char* rec = ctx[1];
    F<std::int32_t>(rec, 4) += 1;
    F<std::uint32_t>(rec, 8) = F<std::uint32_t>(ctx[0], 0xcd4);
    return rec;
}

// 0x1401f1a50: ctx = { target, world* }
void sub_1401f1a50(void** ctx, const char* text, std::uint64_t len) {
    char* extra = static_cast<char*>(ctx[1]) + 0x648;
    EventArg a;
    EventArgInitTail(&a);
    EventArgTailGuard tail{&a};
    EventArgHeadGuard head{&a};
    EventArgSetString(&a, text, len);
    sub_1407e2340(ctx[0], &a, extra);
}

// 0x1401f1c40
void sub_1401f1c40(char* world, char* player) {
    char* n = MapFind(world + 0x1b10, F<std::int32_t>(player, 0x20));
    if (n == nullptr) ThrowLogicError(GB_GP(const char, 0x140beedc8));
    char* stats = F<char*>(world, 0x1940);
    if (stats == nullptr) ThrowLogicError(GB_GP(const char, 0x140beedf0));
    char* obj = F<char*>(n, 0x28);

    struct Fns {
        FnSlot f[13];
    } fns;
    static_assert(sizeof(Fns) == 0x1a0);
    std::memset(&fns, 0, sizeof(fns));
    fns.f[0].data[0] = world;
    fns.f[0].manager = GB_G(Manager, 0x140befa00);
    fns.f[0].invoker = GB_GP(char, 0x14026aed0);
    fns.f[1].data[0] = world;
    fns.f[1].manager = GB_G(Manager, 0x140befa10);
    fns.f[1].invoker = GB_GP(char, 0x14026ced0);
    fns.f[2].manager = GB_G(Manager, 0x140befa08);
    fns.f[2].invoker = GB_GP(char, 0x140273800);
    fns.f[6].manager = GB_G(Manager, 0x140befa18);
    fns.f[6].invoker = GB_GP(char, 0x14026ffa0);
    fns.f[7].data[0] = stats;
    fns.f[7].manager = GB_G(Manager, 0x140befa20);
    fns.f[7].invoker = GB_GP(char, 0x1402700d0);
    fns.f[8].data[0] = F<void*>(obj, 0x12b8);
    fns.f[8].data[1] = stats;
    fns.f[8].manager = GB_G(Manager, 0x140bef9f8);
    fns.f[8].invoker = GB_GP(char, 0x14026ff90);
    struct FnsGuard {
        Fns* p;
        ~FnsGuard() {
            for (int i = 12; i >= 0; --i) DestroyFn(&p->f[i]);
        }
    } guard{&fns};

    if (sub_14073e870(F<char*>(obj, 0x12b8) + 0xf0) == 0)
        ThrowLogicError(GB_GP(const char, 0x140beee20));
    std::int32_t before = F<std::int32_t>(stats, 0xcd0);
    sub_1407909a0(obj, &fns);
    sub_1407907d0(obj);
    F<std::uint8_t>(player, 0x2ca) = F<std::uint8_t>(F<char*>(obj, 0x1488), 0x74);

    char* n1 = MapFindOrEmplace(world + 0x4a8, player + 0x20, &sub_140251180);
    F<std::int32_t>(n1, 0x24) += 1;
    F<std::int32_t>(n1, 0x28) += F<std::int32_t>(stats, 0xcd0) - before;
    std::uint32_t t = 0;
    if (before != F<std::int32_t>(stats, 0xcd0)) t = F<std::uint32_t>(stats, 0xcd4);
    char* tiles = F<char*>(obj, 0x1470);
    F<std::uint32_t>(n1, 0x2c) = t;
    char* cur = F<char*>(tiles, 0x1200);
    if (cur == nullptr) cur = tiles;
    F<std::uint32_t>(n1, 0x30) = F<std::uint8_t>(cur, 0x1128);

    char* n2 = MapFindOrEmplace(world + 0x4d8, player + 0x20, &sub_1402514b0);
    sub_140ad2440(n2 + 0x28, stats + 0xce0);

    std::int32_t v32c = F<std::int32_t>(player, 0x32c);
    char* n3 = MapFindOrEmplace(world + 0x9188, player + 0x20, &sub_140242250);
    F<std::int32_t>(n3, 0x24) = v32c;

    char* n4 = MapFindOrEmplace(world + 0x478, player + 0x20, &sub_140251da0);
    F<std::uint32_t>(n4, 0x40) = (F<std::uint32_t>(n4, 0x40) << 4) | 1;
}

// 0x1401f2450: ctx = { world*, player* }
void* sub_1401f2450(char** ctx, std::int32_t net_id, RawString* text) {
    char* world = ctx[0];
    char* header = world + 0x1b18;  // _Rb_tree header (map at +0x1b10)
    char* it = F<char*>(world, 0x1b28);  // leftmost
    for (;;) {
        if (it == header) ThrowLogicError(GB_GP(const char, 0x140beee48));
        char* tiles = F<char*>(F<char*>(it, 0x28), 0x1470);
        char* cur = F<char*>(tiles, 0x1200);
        if (cur == nullptr) cur = tiles;
        std::int32_t id = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(F<std::uint8_t>(cur, 0x111f)) << 24 |
            (static_cast<std::uint32_t>(F<std::uint8_t>(cur, 0x111e)) << 16 |
             F<std::uint16_t>(cur, 0x111c)));
        if (net_id == id) break;
        it = static_cast<char*>(sub_140aec260(it));
    }
    {
        char* extra = F<char*>(world, 0x1940) + 0x648;
        EventArg a;
        EventArgInitTail(&a);
        EventArgTailGuard tail{&a};
        EventArgHeadGuard head{&a};
        sub_1400883a0(&a.str_00, text->ptr, text->len);
        sub_1407e2340(F<void*>(F<char*>(it, 0x28), 0x12b8), &a, extra);
    }
    char* n = MapFindOrEmplace(ctx[0] + 0x5f8, ctx[1] + 0x20, &sub_140243430);
    F<std::int32_t>(n, 0x28) += 1;
    std::uint32_t tick = F<std::uint32_t>(F<char*>(ctx[0], 0x1940), 0xcd4);
    F<std::int32_t>(n, 0x38) = net_id;
    F<std::uint32_t>(n, 0x2c) = tick;
    return n;
}

// 0x1401f2710
std::uint32_t sub_1401f2710(char* world, char* player, std::uint8_t a3, std::uint8_t a4) {
    void* key = player + 0x20;
    char* entry = MapFindOrEmplace(world + 0x1ae0, key, &sub_140241720);
    if (F<std::uint8_t>(entry, 0x79) == 0) {
        struct alignas(16) Temp {
            std::uint64_t q[12];
        } z;
        std::memset(&z, 0, sizeof(z));
        struct TempGuard {
            Temp* p;
            ~TempGuard() { sub_140001e00(p); }
        } zg{&z};
        sub_14075f610(entry + 0x28, &z);
    }

    struct StrGuard {
        RawString* s;
        ~StrGuard() { sub_140acf650(s); }
    };
    struct FnGuard {
        FnSlot* f;
        ~FnGuard() { DestroyFn(f); }
    };
    const float kTenth = 0.1f;  // 0x3dcccccd
    std::uint32_t r;

    char* n = MapFind(world + 0x1b10, F<std::int32_t>(player, 0x20));
    if (n == nullptr) {
        if (a3 == 0) {
            r = F<std::uint8_t>(entry, 0x9c);
            if (r == 0x13) {
                F<std::uint8_t>(entry, 0x9c) = 2;
                r = 2;
            }
            F<std::uint8_t>(player, 0x2ca) = static_cast<std::uint8_t>(r);
            return r;
        }
        FnSlot fn;
        fn.data[0] = world;
        fn.data[1] = player;
        fn.manager = GB_G(Manager, 0x140befa30);
        fn.invoker = GB_GP(char, 0x14024f4a0);
        float f74 = F<float>(entry, 0x74);
        F<std::uint8_t>(entry, 0x9c) = 0x13;
        F<std::uint8_t>(entry, 0xc0) = 0;
        F<std::uint8_t>(entry, 0x9f) = 0;
        F<std::uint32_t>(entry, 0x90) = 0;
        F<std::uint32_t>(entry, 0x88) = 0;
        F<std::uint32_t>(entry, 0xa0) = 0;
        if (!(0.0f >= f74)) {
            F<float>(entry, 0x74) = kTenth;
            sub_14024c1e0(&fn, &fn, 3);
        } else {
            FnGuard fg{&fn};
            {
                RawString text;
                std::int32_t alloc_tag;
                sub_140075c40(&text, GB_GP(const char, 0x140beee94), &alloc_tag);
                StrGuard sg{&text};
                if (fn.manager == nullptr) sub_140b99cb0();
                reinterpret_cast<void (*)(void*, void*)>(fn.invoker)(&fn, &text);
            }
            F<float>(entry, 0x74) = kTenth;
            // fg destroys fn (manager(&fn, &fn, 3)) here.
        }
        r = F<std::uint8_t>(entry, 0x9c);
        F<std::uint8_t>(player, 0x2ca) = static_cast<std::uint8_t>(r);
        return r;
    }

    char* obj = F<char*>(n, 0x28);
    bool go_d = false;
    if (a4 == 0) {
        sub_140790f70(obj);
        if (a3 != 0) {
            if (F<void*>(world, 0x1940) == nullptr) ThrowLogicError(GB_GP(const char, 0x140beee70));
            char* counters = F<char*>(obj, 0x12b8);
            sub_14073e880(counters + 4, F<std::uint32_t>(player, 0x28));
            sub_14073e880(counters + 8, F<std::uint32_t>(player, 0x2c));
            go_d = true;
        }
    } else if (a3 != 0) {
        if (F<void*>(world, 0x1940) == nullptr) ThrowLogicError(GB_GP(const char, 0x140beee70));
        go_d = true;
    }

    if (!go_d) {
        char* tiles = F<char*>(obj, 0x1470);
        char* cur = F<char*>(tiles, 0x1200);
        if (cur == nullptr) cur = tiles;
        if (F<std::uint8_t>(cur, 0xe24) == 0x13) {
            F<std::uint8_t>(cur, 0xe24) = 2;
        }
        sub_1407907d0(obj);
        r = F<std::uint8_t>(entry, 0x9c);
        F<std::uint8_t>(player, 0x2ca) = static_cast<std::uint8_t>(r);
        return r;
    }

    {
        FnSlot fn;
        fn.data[0] = world;
        fn.data[1] = player;
        fn.manager = GB_G(Manager, 0x140befa28);
        fn.invoker = GB_GP(char, 0x140270100);
        FnGuard fg{&fn};

        char* tiles = F<char*>(obj, 0x1470);
        bool check_count;  // path at 0x1401f2bb6
        if (tiles == nullptr) {
            float f74 = F<float>(entry, 0x74);
            F<std::uint8_t>(entry, 0x9c) = 0x13;
            F<std::uint8_t>(entry, 0xc0) = 0;
            F<std::uint8_t>(entry, 0x9f) = 0;
            F<std::uint32_t>(entry, 0x90) = 0;
            F<std::uint32_t>(entry, 0x88) = 0;
            F<std::uint32_t>(entry, 0xa0) = 0;
            if (!(0.0f >= f74)) {
                F<float>(entry, 0x74) = kTenth;
                check_count = false;
                goto record;
            }
            check_count = true;
        } else {
            char* cur = F<char*>(tiles, 0x1200);
            if (cur == nullptr) cur = tiles;
            F<std::uint8_t>(cur, 0xe24) = 0x13;
            cur = F<char*>(tiles, 0x1200);
            if (cur == nullptr) cur = tiles;
            F<std::uint8_t>(cur, 0xe61) = 0;
            sub_1407ca810(tiles, 0xe48, 0);
            sub_1407ca810(tiles, 0xe50, 0);
            sub_1407ca810(tiles, 0xe2c, 0);
            std::uint32_t bits = sub_1407ca770(tiles, 0xebc);
            float v;
            std::memcpy(&v, &bits, 4);
            check_count = (0.0f >= v);
        }
        if (check_count) {
            std::uint32_t count = sub_1407ca770(tiles, 0x111c);
            if (count != 0) {
                RawString text;
                std::uint8_t alloc_tag;
                sub_140075c40(&text, GB_GP(const char, 0x140beee94), &alloc_tag);
                StrGuard sg{&text};
                if (fn.manager == nullptr) ThrowLogicError(GB_GP(const char, 0x140beeea8));
                std::uint32_t arg = count;
                reinterpret_cast<void (*)(void*, void*, void*)>(fn.invoker)(&fn, &arg, &text);
            }
        }
        sub_1407ca810(tiles, 0xebc, 0x3dcccccd);
    record:
        char* node = MapFindOrEmplace(world + 0x5f8, key, &sub_140243430);
        char* t = F<char*>(obj, 0x1470);
        F<std::int32_t>(node, 0x24) += 1;
        char* cur = F<char*>(t, 0x1200);
        if (cur == nullptr) cur = t;
        F<std::uint32_t>(node, 0x30) = F<std::uint8_t>(cur, 0xe24);
        F<std::uint32_t>(node, 0x34) = sub_1407ca770(t, 0xebc);
    }
    sub_1407907d0(obj);
    r = F<std::uint8_t>(entry, 0x9c);
    F<std::uint8_t>(player, 0x2ca) = static_cast<std::uint8_t>(r);
    return r;
}

// Inlined std::map<int, V>::operator[] tail (_M_emplace_hint_unique with a
// freshly allocated node `z`, key already stored at z+0x20): libstdc++
// _M_get_insert_hint_unique_pos + _M_insert_node / node drop.
template <class K>
static char* MapInsertHintUnique(char* tree, char* pos, char* z, std::uint64_t node_size) {
    char* header = tree + 0x08;
    const K k = F<K>(z, 0x20);
    char* x = nullptr;  // pair.first
    char* p = nullptr;  // pair.second
    struct Pos {
        char* x;
        char* p;
    };
    auto key = [](char* nd) { return F<K>(nd, 0x20); };
    auto unique_pos = [&]() -> Pos {
        char* xx = F<char*>(tree, 0x10);
        char* y = header;
        bool comp = true;
        while (xx != nullptr) {
            y = xx;
            comp = k < key(xx);
            xx = comp ? F<char*>(xx, 0x10) : F<char*>(xx, 0x18);
        }
        char* j = y;
        if (comp) {
            if (j == F<char*>(tree, 0x18)) return {nullptr, y};
            j = static_cast<char*>(sub_140aec1b0(j));
        }
        if (key(j) < k) return {nullptr, y};
        return {j, nullptr};
    };
    Pos r;
    if (pos == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && key(F<char*>(tree, 0x20)) < k)
            r = {nullptr, F<char*>(tree, 0x20)};
        else
            r = unique_pos();
    } else if (k < key(pos)) {
        char* leftmost = F<char*>(tree, 0x18);
        if (pos == leftmost) {
            r = {leftmost, leftmost};
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(pos));
            if (key(before) < k) {
                if (F<char*>(before, 0x18) == nullptr)
                    r = {nullptr, before};
                else
                    r = {pos, pos};
            } else {
                r = unique_pos();
            }
        }
    } else if (key(pos) < k) {
        if (pos == F<char*>(tree, 0x20)) {
            r = {nullptr, pos};
        } else {
            char* after = static_cast<char*>(sub_140aec260(pos));
            if (k < key(after)) {
                if (F<char*>(pos, 0x18) == nullptr)
                    r = {nullptr, pos};
                else
                    r = {after, after};
            } else {
                r = unique_pos();
            }
        }
    } else {
        r = {pos, nullptr};
    }
    x = r.x;
    p = r.p;
    if (p != nullptr) {
        bool insert_left = x != nullptr || p == header || k < key(p);
        sub_140aecde0(insert_left, z, p, header);
        F<std::uint64_t>(tree, 0x28) += 1;
        return z;
    }
    sub_140af1ff0(z, node_size);
    return x;
}

// 0x1401f11c0
void sub_1401f11c0(char* world, char* player, char* a3, void* a4, std::uint32_t a5, std::uint32_t a6,
                   std::uint32_t a7) {
    std::int32_t key = F<std::int32_t>(player, 0x20);
    char* n = MapFind(world + 0x1b10, key);
    if (n == nullptr) ThrowMapAt();
    char* obj = F<char*>(n, 0x28);
    char* stats = F<char*>(world, 0x1940);
    char* counters = F<char*>(obj, 0x12b8);
    if (sub_14073e870(counters + 0xf0) == 0) ThrowLogicError(GB_GP(const char, 0x140beed98));

    struct alignas(16) Ctx {
        std::uint8_t b[0x1b0];
    } ctx;
    std::memset(&ctx, 0, 0x1b0);
    struct CtxGuard {
        Ctx* c;
        ~CtxGuard() { ::sub_1401f0e50(c); }
    } guard{&ctx};
    char* c = reinterpret_cast<char*>(&ctx);
    char* events = world + 0x1e38;
    F<void*>(c, 0x00) = a3;
    F<void*>(c, 0x08) = a4;
    F<void*>(c, 0x10) = F<void*>(obj, 0x1488);
    F<void*>(c, 0x18) = events;
    FnSlot* f80 = reinterpret_cast<FnSlot*>(c + 0x80);
    f80->manager = GB_G(Manager, 0x140bef9d0);
    f80->invoker = GB_GP(char, 0x140253ef0);
    F<void*>(c, 0xe0) = counters;
    FnSlot* fe8 = reinterpret_cast<FnSlot*>(c + 0xe8);
    fe8->data[0] = a3;
    fe8->manager = GB_G(Manager, 0x140bef9d8);
    fe8->invoker = GB_GP(char, 0x14026ad60);
    FnSlot* f108 = reinterpret_cast<FnSlot*>(c + 0x108);
    f108->data[0] = a4;
    f108->manager = GB_G(Manager, 0x140bef9e0);
    f108->invoker = GB_GP(char, 0x14026adb0);
    FnSlot* f128 = reinterpret_cast<FnSlot*>(c + 0x128);
    f128->data[0] = world;
    f128->manager = GB_G(Manager, 0x140bef9e8);
    f128->invoker = GB_GP(char, 0x14026ae00);

    // std::map<int, Rec>::operator[](key) on world+0x448 (0x50-byte nodes)
    char* tree = world + 0x448;
    char* rec = MapLowerBound(tree, key);
    if (rec == tree + 0x08 || key < F<std::int32_t>(rec, 0x20)) {
        char* z = static_cast<char*>(sub_140af2030(0x50));
        std::memset(z + 0x28, 0, 16);
        F<std::int32_t>(z, 0x24) = 0;
        F<std::int32_t>(z, 0x20) = F<std::int32_t>(player, 0x20);
        F<std::int32_t>(z, 0x48) = 0;
        std::memset(z + 0x38, 0, 16);
        rec = MapInsertHintUnique<std::int32_t>(tree, rec, z, 0x50);
    }

    {
        // std::function assignment into the slot at +0xc0 (old target destroyed).
        FnSlot* fc0 = reinterpret_cast<FnSlot*>(c + 0xc0);
        FnSlot old = *fc0;
        fc0->data[0] = stats;
        fc0->data[1] = rec + 0x24;
        fc0->manager = GB_G(Manager, 0x140bef9f0);
        fc0->invoker = GB_GP(char, 0x14026ff80);
        if (old.manager != nullptr) old.manager(&old, &old, 3);
    }

    std::uint32_t t0 = sub_14077cc00(events, 0x23);
    sub_140794720(player, a5, a6, a7, &ctx);
    sub_1407907d0(obj);
    std::int32_t v = sub_14073e870(counters + 0x124);
    F<std::int32_t>(player, 0x2dc) = v;
    F<std::uint8_t>(player, 0x2ca) = F<std::uint8_t>(F<char*>(obj, 0x1488), 0x74);
    F<std::int32_t>(rec, 0x24) += 1;
    F<std::uint32_t>(rec, 0x30) = F<std::uint8_t>(counters, 0x1358);
    F<std::uint32_t>(rec, 0x34) = sub_14077cc00(events, 0x23) - t0;
    F<std::int32_t>(rec, 0x40) = sub_14073e870(counters + 0xfc);
    F<std::int32_t>(rec, 0x44) = sub_14073e870(counters + 0xf0);
    char* tile = reinterpret_cast<char*>(sub_14079bfb0(F<std::uint32_t>(world, 0x1960),
                                                       F<std::uint32_t>(world, 0x1964),
                                                       F<void*>(world, 0x1968), a6,
                                                       static_cast<std::int32_t>(a7)));
    std::uint32_t index;
    if (tile != nullptr) {
        F<std::uint32_t>(rec, 0x38) = F<std::uint8_t>(tile, 0xe4);
        std::uint32_t e8 = F<std::uint32_t>(tile, 0xe8);
        std::int64_t d = (tile - F<char*>(a3, 0x68)) >> 3;
        F<std::uint32_t>(rec, 0x3c) = e8;
        index = static_cast<std::uint32_t>(d) * 0xbdef7bdfu;
    } else {
        F<std::uint64_t>(rec, 0x38) = 0;
        index = 0xffffffffu;
    }
    F<std::uint32_t>(rec, 0x48) = index;
    char* n2 = MapFindOrEmplace(world + 0x478, player + 0x20, &sub_140251da0);
    F<std::uint32_t>(n2, 0x40) = (F<std::uint32_t>(n2, 0x40) << 4) | 8;
}

// libstdc++ basic_string::operator=(basic_string&&) as inlined in the
// original, followed by the destruction of the (moved-from) source temp.
static void MoveAssignAndDispose(RawString* dst, RawString* src) {
    char* dp = dst->ptr;
    bool src_local = src->ptr == src->buf;
    if (!src_local) {
        if (dp == dst->buf) {
            dst->ptr = src->ptr;
            dst->len = src->len;
            dst->cap = src->cap;
            src->ptr = src->buf;
        } else {
            std::uint64_t old_cap = dst->cap;
            dst->ptr = src->ptr;
            dst->len = src->len;
            dst->cap = src->cap;
            if (dp != nullptr) {
                src->ptr = dp;
                src->cap = old_cap;
            } else {
                src->ptr = src->buf;
            }
        }
    } else {
        std::uint64_t n = src->len;
        if (n != 0) {
            if (n == 1)
                dp[0] = src->buf[0];
            else
                std::memcpy(dp, src->buf, n);
        }
        dst->ptr[n] = 0;
        dst->len = n;
    }
    src->ptr[0] = 0;
    DisposeString(src);
}

// 0x1401ed840
void sub_1401ed840(char* world, float x, float y, void* a4) {
    // layout: request object passed to 0x1407926c0 (destructor 0x14000dda0)
    struct Req {
        std::uint32_t kind_00;   // +0x00 = 2
        std::uint8_t one_04;     // +0x04 = 1 (high dword of 0x100000002)
        std::uint8_t flag_05;    // +0x05
        std::uint8_t flag_06;    // +0x06
        std::uint8_t pad_07;     // +0x07 = 0
        RawString str_08;        // +0x08
        RawString str_28;        // +0x28
        FnSlot fn_48;            // +0x48
    } req;
    static_assert(offsetof(Req, str_08) == 0x08);
    static_assert(offsetof(Req, str_28) == 0x28);
    static_assert(offsetof(Req, fn_48) == 0x48);
    F<std::uint64_t>(&req, 0) = 0x100000002ull;
    req.str_08.ptr = req.str_08.buf;
    req.str_08.buf[0] = 0;
    req.str_08.len = 0;
    req.str_28.ptr = req.str_28.buf;
    req.str_28.buf[0] = 0;
    req.str_28.len = 0;
    req.fn_48.manager = nullptr;
    req.fn_48.invoker = nullptr;
    req.fn_48.data[0] = nullptr;
    req.fn_48.data[1] = nullptr;
    struct ReqGuard {
        Req* r;
        ~ReqGuard() {
            DestroyFn(&r->fn_48);
            DisposeString(&r->str_28);
            DisposeString(&r->str_08);
        }
    } req_guard{&req};

    req.flag_05 = F<std::uint8_t>(sub_14030d300(), 0x90);
    req.flag_06 = F<std::uint8_t>(sub_140008d50(), 0xe570);
    {
        RawString tmp;
        sub_14030a6a0(&tmp);
        MoveAssignAndDispose(&req.str_08, &tmp);
    }
    sub_140ad2440(&req.str_28, world + 0x1a18);
    {
        FnSlot old = req.fn_48;
        req.fn_48.data[0] = nullptr;
        req.fn_48.data[1] = nullptr;
        req.fn_48.manager = GB_G(Manager, 0x140bef948);
        req.fn_48.invoker = GB_GP(char, 0x14026bda0);
        if (old.manager != nullptr) old.manager(&old, &old, 3);
    }

    FnSlot fn_a;  // rsp+0x30: void(string const&, float const&), captures {world, x, y}
    fn_a.data[0] = world;
    std::memcpy(reinterpret_cast<char*>(&fn_a.data[1]), &x, 4);
    std::memcpy(reinterpret_cast<char*>(&fn_a.data[1]) + 4, &y, 4);
    fn_a.manager = GB_G(Manager, 0x140bef950);
    fn_a.invoker = GB_GP(char, 0x14024f2e0);
    struct FnGuardA {
        FnSlot* f;
        ~FnGuardA() { DestroyFn(f); }
    } ga{&fn_a};
    FnSlot fn_b;  // rsp+0x50: float(), captures {world}
    fn_b.data[0] = world;
    fn_b.data[1] = nullptr;
    fn_b.manager = GB_G(Manager, 0x140bef958);
    fn_b.invoker = GB_GP(char, 0x14024f200);

    const float scale = GB_G(float, 0x140bef940);   // 0.5f
    const float margin = GB_G(float, 0x140bef944);  // 192.0f
    const float one = GB_G(float, 0x140befab8);     // 1.0f
    float s = F<float>(world, 0x1a80);
    float b = F<float>(world, 0x1aa4);
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float a = F<float>(world, 0x1aa0);
    h = h / s;
    w = w / s;
    h = h + b;
    h = h - b;
    w = w + a;
    w = w - a;
    w = w * scale;
    float hh = scale * h;
    h = h + margin;
    float dx = a + w;
    w = w + margin;
    float dy = b + hh;
    dx = dx - x;
    dy = dy - y;
    dx = dx / w;
    dy = dy / h;
    dx = dx * dx;
    dy = dy * dy;
    dx = dx + dy;
    float v = one - __builtin_sqrtf(dx);

    struct FnGuardB {
        FnSlot* f;
        ~FnGuardB() {
            if (f != nullptr) DestroyFn(f);
        }
    } gb{&fn_b};
    if (v > one) {
        v = one;
    } else if (0.0f > v) {
        gb.f = nullptr;
        sub_14024c0f0(&fn_b, &fn_b, 3);
        return;  // ga, req_guard
    }
    float r = sub_14024f200(&fn_b);
    v = v * r;
    if (v > one) {
        v = one;
    } else if (0.0f > v) {
        return;  // gb, ga, req_guard
    }
    RawString text;
    sub_1407926c0(&text, a4, &req);
    struct StrGuard {
        RawString* s;
        ~StrGuard() { DisposeString(s); }
    } sg{&text};
    float arg = v;
    if (fn_a.manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*, void*)>(fn_a.invoker)(&fn_a, &text, &arg);
}

// 0x1401ef2a0
void sub_1401ef2a0(char* world, char* player) {
    char* n = MapFind(world + 0x1b10, F<std::int32_t>(player, 0x20));
    if (n == nullptr) ThrowMapAt();
    char* pobj = F<char*>(n, 0x28);

    // local std::map<uint32_t, Entry> (0x110-byte nodes): tree object at rsp+0x60
    struct LocalTree {
        std::uint64_t cmp;
        std::uint32_t color;
        std::uint32_t pad;
        char* root;
        char* leftmost;
        char* rightmost;
        std::uint64_t count;
    } m;
    static_assert(sizeof(LocalTree) == 0x30);
    char* tree = reinterpret_cast<char*>(&m);
    char* mheader = tree + 0x08;
    m.color = 0;
    m.root = nullptr;
    m.leftmost = mheader;
    m.rightmost = mheader;
    m.count = 0;
    struct TreeGuard {
        LocalTree* t;
        ~TreeGuard() {
            if (t != nullptr) sub_140251800(t->root);
        }
    };

    char* wheader = world + 0x1b18;
    char* it = F<char*>(world, 0x1b28);
    {
        TreeGuard tg{&m};
        for (; it != wheader; it = static_cast<char*>(sub_140aec260(it))) {
            char* o = F<char*>(it, 0x28);
            void* counters = F<void*>(o, 0x12b8);
            char* tiles = F<char*>(o, 0x1470);
            char* cur = F<char*>(tiles, 0x1200);
            if (cur == nullptr) cur = tiles;
            std::uint32_t id = static_cast<std::uint32_t>(F<std::uint8_t>(cur, 0x111f)) << 24 |
                               (static_cast<std::uint32_t>(F<std::uint8_t>(cur, 0x111e)) << 16 |
                                F<std::uint16_t>(cur, 0x111c));
            // operator[](id)
            char* y = mheader;
            for (char* x = m.root; x != nullptr;) {
                if (F<std::uint32_t>(x, 0x20) < id) {
                    x = F<char*>(x, 0x18);
                } else {
                    y = x;
                    x = F<char*>(x, 0x10);
                }
            }
            if (y == mheader || id < F<std::uint32_t>(y, 0x20)) {
                char* z = static_cast<char*>(sub_140af2030(0x110));
                F<std::uint32_t>(z, 0x20) = id;
                std::memset(z + 0xd0, 0, 0x40);
                std::memset(z + 0x28, 0, 0xc0);
                std::memset(z + 0x8c, 0, 0x10);
                F<char*>(z, 0x30) = z + 0x40;
                F<char*>(z, 0x58) = z + 0x68;
                F<std::uint16_t>(z, 0x9c) = 0;
                F<std::uint64_t>(z, 0xd0) = GB_G(std::uint64_t, 0x140bef990);
                y = MapInsertHintUnique<std::uint32_t>(tree, y, z, 0x110);
            }
            F<void*>(y, 0x108) = counters;
        }

        {
        char* stats = F<char*>(world, 0x1940);
        struct Arg {
            FnSlot fn_00;           // rsp+0x90
            void* extra_20;         // rsp+0xb0
            FnSlot fn_28;           // rsp+0xb8
        } arg;
        static_assert(offsetof(Arg, extra_20) == 0x20);
        static_assert(offsetof(Arg, fn_28) == 0x28);
        arg.fn_00.data[0] = world;
        arg.fn_00.data[1] = nullptr;
        arg.fn_00.manager = GB_G(Manager, 0x140bef998);
        arg.fn_00.invoker = GB_GP(char, 0x14026c6c0);
        struct FnGuard0 {
            FnSlot* f;
            ~FnGuard0() { DestroyFn(f); }
        } g0{&arg.fn_00};
        std::int32_t before = F<std::int32_t>(stats, 0xcd0);
        arg.extra_20 = stats + 0x648;
        arg.fn_28.data[0] = &m;
        arg.fn_28.data[1] = &arg;
        arg.fn_28.manager = GB_G(Manager, 0x140bef9a0);
        arg.fn_28.invoker = GB_GP(char, 0x14026c1e0);
        FnGuard0 g28{&arg.fn_28};
        {
            FnSlot fn;  // rsp+0x40
            fn.data[0] = F<void*>(pobj, 0x1470);
            fn.data[1] = &arg;
            fn.manager = GB_G(Manager, 0x140bef9a8);
            fn.invoker = GB_GP(char, 0x1407dc410);
            FnGuard0 gf{&fn};
            sub_1407e5ee0(&fn, &arg);
        }
        std::int32_t after = F<std::int32_t>(F<char*>(world, 0x1940), 0xcd0);
        char* rec = MapFindOrEmplace(world + 0x628, player + 0x20, &sub_140251180);
        std::int32_t diff = after - before;
        F<std::int32_t>(rec, 0x24) += 1;
        F<std::int32_t>(rec, 0x28) += diff;
        void* t = F<void*>(pobj, 0x1470);
        if (diff != 0) {
            F<std::uint32_t>(rec, 0x2c) = F<std::uint32_t>(F<char*>(world, 0x1940), 0xcd4);
            F<std::uint32_t>(rec, 0x30) = sub_1407ca770(t, 0x111c);
            F<std::int32_t>(player, 0x338) += 1;
        } else {
            F<std::uint32_t>(rec, 0x2c) = 0;
            F<std::uint32_t>(rec, 0x30) = sub_1407ca770(t, 0x111c);
        }
        // g28, g0 destroy arg.fn_28 then arg.fn_00
        }
        // inlined _M_erase(root)
        tg.t = nullptr;
        for (char* x = m.root; x != nullptr;) {
            sub_140251800(F<char*>(x, 0x18));
            char* next = F<char*>(x, 0x10);
            DisposeString(reinterpret_cast<RawString*>(x + 0x58));
            DisposeString(reinterpret_cast<RawString*>(x + 0x30));
            sub_140af1ff0(x, 0x110);
            x = next;
        }
    }
}

}  // namespace gt::world

GB_HOOK(0x1401f05c0, gt::world::sub_1401f05c0)
GB_HOOK(0x1401f0630, gt::world::sub_1401f0630)
GB_HOOK(0x1401f0760, gt::world::sub_1401f0760)
GB_HOOK(0x1401f07e0, gt::world::sub_1401f07e0)
GB_HOOK(0x1401f0ac0, gt::world::sub_1401f0ac0)
GB_HOOK(0x1401f0dc0, gt::world::sub_1401f0dc0)
GB_HOOK(0x1401f0e50, gt::world::sub_1401f0e50)
GB_HOOK(0x1401f0fc0, gt::world::sub_1401f0fc0)
GB_HOOK(0x1401f1a50, gt::world::sub_1401f1a50)
GB_HOOK(0x1401f1c40, gt::world::sub_1401f1c40)
GB_HOOK(0x1401f2450, gt::world::sub_1401f2450)
GB_HOOK(0x1401f2710, gt::world::sub_1401f2710)
GB_HOOK(0x1401f11c0, gt::world::sub_1401f11c0)
GB_HOOK(0x1401ed840, gt::world::sub_1401ed840)
GB_HOOK(0x1401ef2a0, gt::world::sub_1401ef2a0)
