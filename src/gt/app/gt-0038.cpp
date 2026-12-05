// Batch gt-0038 (index 37): gt-app functions at 0x1400a33a0..0x1400a558d.
// Almost all of them are std::function invokers/managers of App lambdas
// (typeinfo names "App::Update(void)::{lambda(gt::SpawnData &...)#N}"): the
// first argument is the functor storage whose first qword is the captured
// App* (here `app`).  The App layout is not owned by any header yet, so every
// field is reached through GB_FIELD with the observed offset.
//
// Translated from out/cache/text.dis, text/chunks/14009c4a0.asm and the
// ida-full Hex-Rays output.  Landing pads (operator delete of local byte
// vectors, std::string disposal, std::function manager(op 3), exception
// object release) are reproduced with RAII in the same order.
#include <bit>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);             // std::logic_error(const char*)
void sub_140aa5e20(void* self);                              // ~logic_error
void sub_140ac6080(void* self, const char* msg);             // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                              // ~invalid_argument
[[noreturn]] void sub_140b99a80(const char* what);           // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                           // std::__throw_bad_function_call
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                               // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);              // string::_M_assign
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                       // string::_M_replace
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);  // string::insert(pos, const char*)
void sub_140ad27c0(void* dst, void* src);                    // string(string&&)
void sub_140001770(void* out, std::uint32_t v);              // std::to_string(unsigned)
char* getenv(const char* name);
int _stat64i32(const char* path, void* st);

// original code
void* sub_14073e980(void* out_vec, void* pkt);
std::uint8_t sub_1405bd990(void* self, std::uint64_t a, void* vec, std::uint32_t b);
std::int64_t sub_140010040(void* functor, std::uint32_t a, std::uint32_t b, std::uint32_t c,
                           std::uint32_t d, std::uint32_t e, std::uint32_t f, float g);
void sub_14007b830(void* app, void* str, void* a3, void* a4);
void* sub_1405e9310(void* obj, void* str);
void sub_1405f30f0(void* obj, void* a2);
std::int64_t sub_140209770(void* a, void* b, std::uint32_t c, void* d, void* e, void* f);
std::uint8_t sub_140207480(void* a, void* b, void* c);
void sub_14020c7f0(void* a, void* b, void* c);
void sub_14040d970(void* a, void* b, void* c);
std::int64_t sub_14040dd70(void* a, void* b);
std::int64_t sub_1401c5b70(void* a, void* b, void* c);
std::int64_t sub_1407e1e40(void* a, float b, void* c);
void* sub_14030d300();
void sub_1405c0240();
void sub_1405c0820();
void sub_1404b42f0();
void* sub_14030a6a0(void* out_str);
void* sub_1407926c0(void* result, void* a, void* opts);
void sub_14000dda0(void* opts);
bool sub_1400a0df0(void* dst, const void* src, int op);
void* sub_1405cfad0(void* obj, void* str);
void* sub_14021a180(void* a, std::uint32_t b, void* c);
std::int64_t sub_14021ab20(void* a, void* b, void* c, void* d, std::uint32_t e);
void* sub_14035e190(void* out, void* src);
std::int64_t sub_1402e60c0(void* a, std::uint32_t b);
void sub_140305160(const char* fmt, ...);
bool sub_1400a3060(void* dst, const void* src, int op);
std::uint8_t sub_1400a3710(void* functor, void* pkt, std::uint32_t* arg);
std::uint32_t sub_14073e870(const void* p);
void sub_14073e880(void* p, std::uint32_t v);
std::uint32_t sub_14073e890(const void* pkt);
void sub_14073e8a0(void* pkt, std::uint32_t v);
std::int32_t sub_1407ca770(void* a, std::uint32_t b);
void* sub_140008d50();
void sub_1407e1af0(void* a, void* b, void* c);
void sub_1407e1890(void* a, void* b, void* c);
void sub_140755ca0(void* a, std::uint32_t b, float c);
std::int64_t sub_140221bd0(void* a, void* b, std::uint32_t c, void* d, void* e);
std::int64_t sub_140220850(void* a, void* b, std::uint32_t c, void* d, void* e);
std::int64_t sub_14021c0f0(void* a, void* b, std::uint32_t c, void* d, std::uint32_t e);
std::int64_t sub_140217fd0(void* a, void* b, std::uint32_t c, void* d);
bool sub_14024c5e0(void* dst, const void* src, int op);
bool sub_14024c620(void* dst, const void* src, int op);
bool sub_14024c660(void* dst, const void* src, int op);
void sub_140254160();
void sub_1402541e0();
void sub_14024f9e0();
void sub_1400a3fd0();
}

namespace gt::app {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct FnHolder {
    void* storage[2];
    Manager mgr;
    void* inv;
    ~FnHolder() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(FnHolder) == 0x20);

// std::vector<unsigned char> as laid out by libstdc++.
struct ByteVec {
    std::uint8_t* b;
    std::uint8_t* e;
    std::uint8_t* c;
};

struct ByteVecGuard {
    std::uint8_t* b;
    std::uint8_t* c;
    ~ByteVecGuard() {
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
};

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

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {  // inline basic_string destructor
    Str* s;
    ~StrGuard() { StrDestroyInline(s); }
};

struct StrDisposeGuard {  // out-of-line _M_dispose
    Str* s;
    ~StrDisposeGuard() { sub_140acf650(s); }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline char* AppOf(void* functor) { return *static_cast<char**>(functor); }

// std::map<int, T*>::lower_bound on a red-black tree header (left +0x10,
// right +0x18, key +0x20); returns the header when nothing is found.
inline char* MapLowerBound(char* header, char* root, std::int32_t key) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        char* left = GB_FIELD(char*, x, 0x10);
        char* right = GB_FIELD(char*, x, 0x18);
        if (key > GB_FIELD(std::int32_t, x, 0x20)) {
            x = right;
        } else {
            y = x;
            x = left;
        }
    }
    return y;
}

// Common body of 0x1400a33a0 / 0x1400a3450 / 0x1400a3500 / 0x1400a35b0 /
// 0x1400a3660: serialize the packet and hand it to the client at +0xeb40.
inline void SendIfConnected(void* functor, void* pkt, const std::uint64_t* a3) {
    char* app = AppOf(functor);
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, app, 0xe628) != 6) return;
    std::uint64_t peer = *a3;
    ByteVec v;
    sub_14073e980(&v, pkt);
    ByteVecGuard g{v.b, v.c};
    sub_1405bd990(app + 0xeb40, peer, &v, 1);
}

}  // namespace

// 0x1400a33a0
void Invoke_1400a33a0(void* functor, void* pkt, const std::uint64_t* a3) {
    SendIfConnected(functor, pkt, a3);
}
// 0x1400a3450
void Invoke_1400a3450(void* functor, void* pkt, const std::uint64_t* a3) {
    SendIfConnected(functor, pkt, a3);
}
// 0x1400a3500
void Invoke_1400a3500(void* functor, void* pkt, const std::uint64_t* a3) {
    SendIfConnected(functor, pkt, a3);
}
// 0x1400a35b0
void Invoke_1400a35b0(void* functor, void* pkt, const std::uint64_t* a3) {
    SendIfConnected(functor, pkt, a3);
}
// 0x1400a3660
void Invoke_1400a3660(void* functor, void* pkt, const std::uint64_t* a3) {
    SendIfConnected(functor, pkt, a3);
}

// 0x1400a3710: send to the peer stored at +0xeb48 with the caller's channel
// flags; counts successfully sent packets of type 3 at +0xe030.
void Invoke_1400a3710(void* functor, void* pkt, const std::uint32_t* a3) {
    char* app = AppOf(functor);
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, app, 0xe628) != 6) return;
    std::uint32_t flags = *a3;
    std::uint8_t ok;
    {
        ByteVec v;
        sub_14073e980(&v, pkt);
        ByteVecGuard g{v.b, v.c};
        ok = sub_1405bd990(app + 0xeb40, GB_FIELD(std::uint64_t, app, 0xeb48), &v, flags);
    }
    if (ok != 0 && *GB_FIELD(std::uint8_t*, pkt, 0x38) == 3) {
        GB_FIELD(std::uint32_t, app, 0xe030) += 1;
    }
}

// 0x1400a3810: invoker forwarding dereferenced arguments.
std::int64_t Invoke_1400a3810(void* functor, const std::uint32_t* a, const std::uint32_t* b,
                              const std::uint32_t* c, const std::uint32_t* d,
                              const std::uint32_t* e, const std::uint32_t* f, const float* g) {
    std::uint32_t va = *a;
    std::uint32_t vb = *b;
    std::uint32_t vc = *c;
    float vg = *g;
    std::uint32_t vf = *f;
    std::uint32_t ve = *e;
    std::uint32_t vd = *d;
    return sub_140010040(functor, va, vb, vc, vd, ve, vf, vg);
}

// 0x1400a3850: pet battle avatar owner -> store value at +0x13a8 / +0x1518.
std::uint32_t Invoke_1400a3850(void* functor, const std::int32_t* key_p, const std::uint32_t* val_p) {
    char* app = AppOf(functor);
    char* root = GB_FIELD(char*, app, 0x3d40);
    if (root != nullptr) {
        char* header = app + 0x3d38;
        std::int32_t key = *key_p;
        char* node = MapLowerBound(header, root, key);
        if (header != node && !(key < GB_FIELD(std::int32_t, node, 0x20))) {
            std::uint32_t v = *val_p;
            char* obj = GB_FIELD(char*, GB_FIELD(char*, node, 0x28), 0x12b8);
            if (obj != nullptr) {
                GB_FIELD(std::uint32_t, obj, 0x13a8) = v;
                GB_FIELD(std::uint32_t, GB_FIELD(char*, node, 0x28), 0x1518) = v;
                return v;
            }
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140bca2d0));  // "pet battle avatar owner unavailable"
}

// 0x1400a3920: copy seven stats of the local avatar into app+0xb508.
void* Invoke_1400a3920(void* functor) {
    char* app = AppOf(functor);
    char* root = GB_FIELD(char*, app, 0x3d40);
    if (root == nullptr) return nullptr;
    char* header = app + 0x3d38;
    std::int32_t key = GB_FIELD(std::int32_t, app, 0xedb8);
    char* node = MapLowerBound(header, root, key);
    if (header == node) return nullptr;
    if (key < GB_FIELD(std::int32_t, node, 0x20)) return nullptr;
    char* p = GB_FIELD(char*, GB_FIELD(char*, node, 0x28), 0x12b8);
    if (p == nullptr) return nullptr;
    GB_FIELD(std::uint32_t, app, 0xb508) = GB_FIELD(std::uint32_t, p, 0x1a4);
    GB_FIELD(std::uint32_t, app, 0xb50c) = GB_FIELD(std::uint32_t, p, 0xb4);
    GB_FIELD(std::uint32_t, app, 0xb510) = GB_FIELD(std::uint32_t, p, 0x12c);
    GB_FIELD(std::uint32_t, app, 0xb514) = GB_FIELD(std::uint32_t, p, 0x140);
    GB_FIELD(std::uint32_t, app, 0xb518) = GB_FIELD(std::uint32_t, p, 0x14c);
    GB_FIELD(std::uint32_t, app, 0xb51c) = GB_FIELD(std::uint32_t, p, 0x160);
    GB_FIELD(std::uint32_t, app, 0xb520) = GB_FIELD(std::uint32_t, p, 0x16c);
    return app + 0xb508;
}

// 0x1400a3a00: u32 at +0x13ac of the avatar whose net id is at captured[1]+0x188.
std::uint32_t Invoke_1400a3a00(void** functor) {
    char* app = static_cast<char*>(functor[0]);
    char* root = GB_FIELD(char*, app, 0x3d40);
    if (root == nullptr) return 0xffffffffu;
    char* header = app + 0x3d38;
    std::int32_t key = GB_FIELD(std::int32_t, functor[1], 0x188);
    char* node = MapLowerBound(header, root, key);
    if (header == node) return 0xffffffffu;
    if (key < GB_FIELD(std::int32_t, node, 0x20)) return 0xffffffffu;
    char* p = GB_FIELD(char*, GB_FIELD(char*, node, 0x28), 0x12b8);
    if (p == nullptr) return 0xffffffffu;
    return GB_FIELD(std::uint32_t, p, 0x13ac);
}

// 0x1400a3a90: forwards to 0x14007b830 with the string "CHAT".
void Invoke_1400a3a90(void* functor, void* /*a2*/, void* a3, void* a4) {
    char* app = AppOf(functor);
    Str s;
    s.p = s.buf;
    std::memcpy(s.buf, "CHAT", 5);
    s.len = 4;
    StrGuard g{&s};
    sub_14007b830(app, &s, a3, a4);
}

// 0x1400a3b00: true when the "TEXT_TRASH" entry exists in the object at +0xc298.
bool Invoke_1400a3b00(void* functor) {
    void* obj = GB_FIELD(void*, AppOf(functor), 0xc298);
    if (obj == nullptr) return false;
    Str s;
    s.p = s.buf;
    std::memcpy(s.buf, "TEXT_TRASH", 11);
    s.len = 10;
    return sub_1405e9310(obj, &s) != nullptr;
}

// 0x1400a3b60: forwards a2 to the "TEXT_TRASH" entry of the object at +0xc298.
void Invoke_1400a3b60(void* functor, void* a2) {
    void* obj = GB_FIELD(void*, AppOf(functor), 0xc298);
    if (obj == nullptr) return;
    Str s;
    s.p = s.buf;
    std::memcpy(s.buf, "TEXT_TRASH", 11);
    s.len = 10;
    void* entry = sub_1405e9310(obj, &s);
    if (entry == nullptr) return;
    sub_1405f30f0(entry, a2);
}

// 0x1400a3be0
std::int64_t Invoke_1400a3be0(void* functor, const std::uint32_t* a2, void* a3, void* a4) {
    char* app = AppOf(functor);
    return sub_140209770(app + 0x2220, app + 0xec30, *a2, a3, a4, app + 0xeb80);
}

// 0x1400a3c20: clothing spawn handling.
void Invoke_1400a3c20(void* functor, void* spawn) {
    char* app = AppOf(functor);
    if (GB_FIELD(std::uint8_t, app, 0xd94) != 0 && GB_FIELD(std::uint8_t, spawn, 0x78) != 0) {
        if (sub_140207480(app + 0xec30, app + 0xeb80, spawn) == 0) {
            // "clothing map-start/received spawn mismatch"
            ThrowLogicError(GB_GP(const char, 0x140bca2f8));
        }
        app = AppOf(functor);
    }
    sub_14020c7f0(app + 0x2220, spawn, app + 0xca34);
    char* app2 = AppOf(functor);
    sub_14040d970(app2 + 0x2220, app2 + 0xec30, spawn);
}

// 0x1400a3ce0
std::int64_t Invoke_1400a3ce0(void* functor) {
    char* app = AppOf(functor);
    return sub_14040dd70(app + 0x2220, app + 0xec30);
}

// 0x1400a3d00
std::int64_t Invoke_1400a3d00(void* functor, void* a2, const float* a3) {
    char* app = AppOf(functor);
    float v = *a3;
    sub_1401c5b70(app + 0x2220, app + 0xec30, app + 0xeb80);
    return sub_1407e1e40(a2, v, GB_FIELD(char*, app, 0x3b60) + 0xad0);
}

// 0x1400a3d60
void* Invoke_1400a3d60(void* functor) {
    char* app = AppOf(functor);
    sub_1401c5b70(app + 0x2220, app + 0xec30, app + 0xeb80);
    return app + 0x4058;
}

// 0x1400a3d90
void* Invoke_1400a3d90(void* functor) {
    char* app = AppOf(functor);
    sub_1401c5b70(app + 0x2220, app + 0xec30, app + 0xeb80);
    return GB_FIELD(void*, app, 0x3b60);
}

// 0x1400a3dc0: returns (hidden result pointer) a copy of the four
// std::function objects at +0x648 of the object at app+0x3b60.
void* Invoke_1400a3dc0(void* result, void* functor) {
    char* app = AppOf(functor);
    sub_1401c5b70(app + 0x2220, app + 0xec30, app + 0xeb80);
    char* src = GB_FIELD(char*, app, 0x3b60);
    FnHolder* dst = static_cast<FnHolder*>(result);
    // On an exception while cloning function k, functions k..0 are destroyed
    // (manager op 3, skipped when the manager is null).
    struct Guard {
        FnHolder* d;
        int k;
        ~Guard() {
            for (int i = k; i >= 0; --i) {
                if (d[i].mgr != nullptr) d[i].mgr(&d[i], &d[i], 3);
            }
        }
    } guard{dst, 0};
    for (int i = 0; i < 4; ++i) {
        guard.k = i;
        FnHolder* s = reinterpret_cast<FnHolder*>(src + 0x648 + 0x20 * i);
        dst[i].storage[0] = nullptr;
        dst[i].storage[1] = nullptr;
        dst[i].mgr = nullptr;
        Manager m = s->mgr;
        dst[i].inv = nullptr;
        if (m != nullptr) {
            m(&dst[i], s, 2);
            dst[i].mgr = s->mgr;
            dst[i].inv = s->inv;
        }
    }
    guard.k = -1;
    return result;
}

// 0x1400a3fd0: file exists (stat succeeds) for the given std::string.
bool Invoke_1400a3fd0(void* /*functor*/, const char* const* path) {
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(*path, st) == 0;
}

namespace {
// AudioManager::Play(name, false, false, true, false) through the original
// vtable slot 0x20, skipped when the slot is the base no-op 0x1405c0240.
inline void PlaySound(const char* text, std::uint64_t n) {
    void* am = sub_14030d300();
    using PlayFn = void (*)(void*, void*, int, int, int, int);
    PlayFn play = GB_VCALL(void(void*, void*, int, int, int, int), am, 0x20);
    Str s;
    s.p = s.buf;
    std::uint64_t cap = n;
    s.p = sub_140ad2550(&s, &cap, 0);
    s.cap = cap;
    StrGuard g{&s};
    std::memcpy(s.p, text, n);
    s.p[cap] = 0;
    s.len = cap;
    if (reinterpret_cast<void*>(play) != reinterpret_cast<void*>(&sub_1405c0240)) {
        play(am, &s, 0, 0, 1, 0);
    }
}
}  // namespace

// 0x1400a4010
void Invoke_1400a4010(void* /*functor*/) { PlaySound("audio/tile_removed.wav", 22); }

// 0x1400a40f0
void Invoke_1400a40f0(void* /*functor*/) { PlaySound("audio/cant_place_tile.wav", 25); }

// 0x1400a41d0: builds an options record {2, 1, flags, string, string,
// std::function} and passes it to 0x1407926c0; returns the hidden result.
void* Invoke_1400a41d0(void* result, void* functor, void* a3) {
    struct Opts {
        std::uint64_t head;  // u32 2, u8 1, u8 +5, u8 +6, u8 0
        Str s1;
        Str s2;
        FnHolder fn;  // destroyed explicitly / by 0x14000dda0
    };
    static_assert(offsetof(Opts, s1) == 0x8);
    static_assert(offsetof(Opts, s2) == 0x28);
    static_assert(offsetof(Opts, fn) == 0x48);
    alignas(16) std::uint8_t raw[sizeof(Opts)];
    Opts* o = reinterpret_cast<Opts*>(raw);
    o->head = 0x100000002ull;
    o->s1.p = o->s1.buf;
    o->s1.buf[0] = 0;
    o->s1.len = 0;
    o->s2.p = o->s2.buf;
    o->s2.buf[0] = 0;
    o->s2.len = 0;
    o->fn.mgr = nullptr;
    o->fn.inv = nullptr;
    o->fn.storage[0] = nullptr;
    o->fn.storage[1] = nullptr;
    struct OptsGuard {
        void* p;
        ~OptsGuard() {
            if (p != nullptr) sub_14000dda0(p);
        }
    } og{o};

    {
        Str tmp;
        sub_14030a6a0(&tmp);
        // inline basic_string move assignment o->s1 = std::move(tmp)
        Str* d = &o->s1;
        if (tmp.p != tmp.buf) {
            char* data = nullptr;
            std::uint64_t cap = 0;
            if (d->p != d->buf) {
                data = d->p;
                cap = d->cap;
            }
            d->p = tmp.p;
            d->len = tmp.len;
            d->cap = tmp.cap;
            if (data != nullptr) {
                tmp.p = data;
                tmp.cap = cap;
            } else {
                tmp.p = tmp.buf;
            }
        } else {
            std::uint64_t n = tmp.len;
            if (n != 0) {
                if (n == 1) d->p[0] = tmp.buf[0];
                else std::memcpy(d->p, tmp.p, n);
            }
            d->p[n] = 0;
            d->len = n;
        }
        tmp.p[0] = 0;
        StrDestroyInline(&tmp);
    }

    char* app = AppOf(functor);
    sub_140ad2440(&o->s2, app + 0x10ec0);
    reinterpret_cast<std::uint8_t*>(&o->head)[6] = GB_FIELD(std::uint8_t, AppOf(functor), 0xe570);
    void* am = sub_14030d300();
    FnHolder old;
    old.storage[0] = o->fn.storage[0];
    old.storage[1] = o->fn.storage[1];
    std::uint8_t b90 = GB_FIELD(std::uint8_t, am, 0x90);
    o->fn.storage[0] = nullptr;
    o->fn.storage[1] = nullptr;
    old.mgr = o->fn.mgr;
    old.inv = o->fn.inv;
    reinterpret_cast<std::uint8_t*>(&o->head)[5] = b90;
    o->fn.mgr = GB_G(Manager, 0x140bcce10);  // 0x1400a0df0
    o->fn.inv = reinterpret_cast<void*>(&sub_1400a3fd0);
    {
        Manager m = old.mgr;
        old.mgr = nullptr;  // FnHolder destructor must not run it twice
        if (m != nullptr) m(&old, &old, 3);
    }

    sub_1407926c0(result, a3, o);

    og.p = nullptr;
    if (o->fn.mgr != nullptr) o->fn.mgr(&o->fn, &o->fn, 3);
    StrDestroyInline(&o->s2);
    StrDestroyInline(&o->s1);
    return result;
}

// 0x1400a4610: lookup of "music_vol" in the variant DB at +0xd5a8.
void* Invoke_1400a4610(void* functor) {
    char* app = AppOf(functor);
    Str s;
    s.p = s.buf;
    std::memcpy(s.buf, "music_vol", 10);
    s.len = 9;
    StrGuard g{&s};
    return sub_1405cfad0(app + 0xd5a8, &s);
}

// 0x1400a46a0
void* Invoke_1400a46a0(void* functor, const std::uint32_t* a2) {
    char* app = AppOf(functor);
    return sub_14021a180(app + 0x2220, *a2, app + 0xeb80);
}

// 0x1400a46c0
std::int64_t Invoke_1400a46c0(void* functor, void* a2, const std::uint32_t* a3) {
    std::uint32_t v = *a3;
    char* app = AppOf(functor);
    return sub_14021ab20(app + 0x2220, app + 0xec30, app + 0xeb80, a2, v);
}

// 0x1400a4700: hidden-result copy of the object at app+0x3b20.
void* Invoke_1400a4700(void* result, void* functor) {
    char* app = AppOf(functor);
    sub_1401c5b70(app + 0x2220, app + 0xec30, app + 0xeb80);
    sub_14035e190(result, GB_FIELD(void*, app, 0x3b20));
    return result;
}

// 0x1400a4740: AudioManager::StopMusic devirtualized: Stop(m_bgMusicHandle),
// m_bgMusicHandle = 0, m_lastMusicFileName = "".
void* Invoke_1400a4740(void* /*functor*/) {
    char* am = static_cast<char*>(sub_14030d300());
    void* const* vt = *reinterpret_cast<void* const* const*>(am);
    void* stop_music = vt[0x50 / 8];
    if (stop_music != reinterpret_cast<void*>(&sub_1405c0820)) {
        return reinterpret_cast<void* (*)(void*)>(stop_music)(am);
    }
    std::uint64_t h = GB_FIELD(std::uint64_t, am, 0x30);
    if (h == 0) return am;
    void* stop = vt[0x30 / 8];
    if (stop != reinterpret_cast<void*>(&sub_1404b42f0)) {
        reinterpret_cast<void (*)(void*, std::uint64_t)>(stop)(am, h);
    }
    GB_FIELD(std::uint64_t, am, 0x30) = 0;
    return sub_140acf670(am + 0x8, 0, GB_FIELD(std::uint64_t, am, 0x10),
                         GB_GP(const char, 0x140bca323), 0);
}

// 0x1400a47d0
std::int64_t Invoke_1400a47d0(void* functor, const std::uint8_t* a2) {
    return sub_1402e60c0(AppOf(functor) + 0xc698, *a2);
}

// 0x1400a47f0: like 0x1400a33a0 and logs whether the packet was submitted.
void Invoke_1400a47f0(void* functor, void* pkt, const std::uint64_t* a3) {
    char* app = AppOf(functor);
    std::uint32_t submitted = 0;
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) != 0 && GB_FIELD(std::int32_t, app, 0xe628) == 6) {
        std::uint64_t peer = *a3;
        std::uint8_t ok;
        {
            ByteVec v;
            sub_14073e980(&v, pkt);
            ByteVecGuard g{v.b, v.c};
            ok = sub_1405bd990(app + 0xeb40, peer, &v, 1);
        }
        submitted = ok;
    }
    // "Native OnSetPos reason25 report: reliable1 submitted%u"
    sub_140305160(GB_GP(const char, 0x140bca328), submitted);
}

// 0x1400a48b0
void Invoke_1400a48b0(void* /*functor*/, const char* const* text) {
    sub_140305160(GB_GP(const char, 0x140bca35f), *text);  // "%s"
}

// 0x1400a48c0: punch the first type-9 NPC within 64 units of the given
// position: builds packet type 0x22 and sends it through the 0x1400a3710 lambda.
std::uint32_t Invoke_1400a48c0(void** functor) {
    void** cap = static_cast<void**>(functor[0]);
    FnHolder fn;
    fn.storage[0] = cap[1];
    fn.storage[1] = nullptr;
    char* avatar = static_cast<char*>(cap[0]);
    fn.mgr = GB_G(Manager, 0x140bcce20);  // 0x1400a3060
    fn.inv = reinterpret_cast<void*>(&sub_1400a3710);
    char* list = static_cast<char*>(cap[2]);
    char* begin = GB_FIELD(char*, list, 0x120);
    std::int64_t bytes = GB_FIELD(char*, list, 0x128) - begin;
    if (bytes == 0) return 0;
    const float* pos = static_cast<const float*>(cap[3]);
    float range = GB_G(float, 0x140bcce18);  // 64.0f
    float py = pos[1];
    float px = pos[0];
    std::uint64_t count = static_cast<std::uint64_t>(bytes >> 2) * 0x2e8ba2e8ba2e8ba3ull;
    std::uint32_t i = 0;
    char* e;
    for (;;) {
        e = begin + static_cast<std::uint64_t>(i) * 0x2c;
        if (GB_FIELD(std::int32_t, e, 4) == 9) {
            float dx = px - GB_FIELD(float, e, 8);
            float dy = py - GB_FIELD(float, e, 0xc);
            float d = __builtin_sqrtf(dx * dx + dy * dy);
            if (range > d) break;
        }
        i = i + 1;
        if (static_cast<std::uint64_t>(i) >= count) return 0;
    }
    std::uint8_t kind = GB_FIELD(std::uint8_t, e, 0);
    if (avatar == nullptr) {
        // "original NPC punch local avatar unavailable"
        ThrowInvalidArgument(GB_GP(const char, 0x140bca368));
    }
    float half = GB_G(float, 0x140bccdd4);  // 0.5f
    float tx = GB_FIELD(float, avatar, 0x30) * half + GB_FIELD(float, avatar, 0x28);
    float ty = half * GB_FIELD(float, avatar, 0x34) + GB_FIELD(float, avatar, 0x2c);
    std::uint32_t one = 1;
    // GameUpdatePacket header (0x38) + self pointer + extended data vector.
    alignas(16) std::uint8_t pkt[0x58];
    std::memset(pkt, 0, 0x38);
    pkt[0] = 0x22;
    pkt[2] = kind;
    pkt[3] = 8;
    GB_FIELD(void*, pkt, 0x38) = pkt;
    GB_FIELD(void*, pkt, 0x40) = nullptr;
    GB_FIELD(void*, pkt, 0x48) = nullptr;
    GB_FIELD(void*, pkt, 0x50) = nullptr;
    GB_FIELD(float, pkt, 0x18) = px;
    GB_FIELD(float, pkt, 0x1c) = py;
    GB_FIELD(float, pkt, 0x20) = tx;
    GB_FIELD(float, pkt, 0x24) = ty;
    {
        struct PktGuard {
            std::uint8_t* p;
            ~PktGuard() {
                std::uint8_t* b = GB_FIELD(std::uint8_t*, p, 0x40);
                if (b != nullptr)
                    sub_140af1ff0(b, static_cast<std::uint64_t>(GB_FIELD(std::uint8_t*, p, 0x50) - b));
            }
        } pg{pkt};
        sub_1400a3710(&fn, pkt, &one);
    }
    return 1;
}

// 0x1400a4b60: verify a received movement packet against the receiver
// record and the local actor, then apply it.
std::uint32_t Invoke_1400a4b60(void* functor, void* pkt) {
    std::uint8_t* raw = GB_FIELD(std::uint8_t*, pkt, 0x38);
    if (raw[0] != 0) return 0;
    char* app = AppOf(functor);
    char* root = GB_FIELD(char*, app, 0xed80);
    if (root == nullptr) return 0;
    std::int32_t net = static_cast<std::int32_t>(sub_14073e870(raw + 4));
    char* hdr = app + 0xed78;
    char* rec = MapLowerBound(hdr, root, net);
    if (hdr == rec) return 0;
    if (net < GB_FIELD(std::int32_t, rec, 0x20)) return 0;
    std::uint8_t done = GB_FIELD(std::uint8_t, rec, 0xa0);
    if (done != 0) return 0;
    const float kMax = std::bit_cast<float>(GB_G(std::uint32_t, 0x140bcce40));  // FLT_MAX
    for (int off = 0x18; off <= 0x24; off += 4) {
        float f = __builtin_fabsf(std::bit_cast<float>(sub_14073e870(raw + off)));
        if (!(kMax >= f)) return 0;
    }
    // std::map<int, Avatar*>::at(net)
    char* aroot = GB_FIELD(char*, app, 0x3d40);
    if (aroot == nullptr) sub_140b99a80(GB_GP(const char, 0x140bca394));  // "map::at"
    char* ahdr = app + 0x3d38;
    char* anode = MapLowerBound(ahdr, aroot, net);
    if (ahdr == anode || net < GB_FIELD(std::int32_t, anode, 0x20))
        sub_140b99a80(GB_GP(const char, 0x140bca394));
    char* avatar = GB_FIELD(char*, anode, 0x28);
    char* visual = GB_FIELD(char*, avatar, 0x12d0);
    char* actor = GB_FIELD(char*, avatar, 0x12b8);
    // "movement receipt raw actor/receiver lifetime mismatch"
    const char* kMismatch = GB_GP(const char, 0x140bca420);
    if (visual == nullptr || visual != GB_FIELD(char*, rec, 0x1c8) ||
        actor != GB_FIELD(char*, visual, 0xe0))
        ThrowLogicError(kMismatch);
    char* token_p = actor + 0xf0;
    std::uint32_t token = sub_14073e870(token_p);
    if (static_cast<std::uint32_t>(sub_1407ca770(GB_FIELD(void*, avatar, 0x1470), 0x111c) + 0x1700) !=
        token)
        ThrowLogicError(kMismatch);
    std::uint32_t started = sub_14073e870(rec + 0x10c);
    if (started != static_cast<std::uint32_t>(sub_1407ca770(GB_FIELD(void*, avatar, 0x1470), 0x111c)))
        ThrowLogicError(kMismatch);

    std::int32_t i48 = 0;
    std::int32_t i4c = 0;
    std::uint8_t prev = GB_FIELD(std::uint8_t, rec, 0x2e0);
    {
        // destroyed in the order A, B, C, D
        FnHolder fnD{{nullptr, nullptr}, nullptr, nullptr};
        FnHolder fnC{{nullptr, nullptr}, GB_G(Manager, 0x140bcce48), reinterpret_cast<void*>(&sub_14024f9e0)};
        FnHolder fnB{{&i4c, nullptr}, GB_G(Manager, 0x140bcce50), reinterpret_cast<void*>(&sub_1402541e0)};
        FnHolder fnA{{&i48, nullptr}, GB_G(Manager, 0x140bcce58), reinterpret_cast<void*>(&sub_140254160)};

        std::int32_t v1cc = GB_FIELD(std::int32_t, sub_140008d50(), 0x1cc);
        *static_cast<std::int32_t*>(fnA.storage[0]) = v1cc;
        GB_FIELD(std::int32_t, rec, 0x2dc) = v1cc;
        std::uint8_t* hdr2 = GB_FIELD(std::uint8_t*, pkt, 0x38);
        std::uint32_t type = hdr2[0];
        if (type != 0) {
            if (fnC.mgr == nullptr) {
                // "Receiver warning console unavailable"
                ThrowInvalidArgument(GB_GP(const char, 0x140bca3a0));
            }
            Str s85;
            sub_140001770(&s85, type);
            StrDisposeGuard g85{&s85};
            void* r = sub_140ad1580(&s85, 0, GB_GP(const char, 0x140bca3c5));  // "corrupted packet: "
            Str s84;
            sub_140ad27c0(&s84, r);
            if (fnC.mgr == nullptr) sub_140b99cb0();
            StrDisposeGuard g84{&s84};
            reinterpret_cast<void (*)(void*, void*)>(fnC.inv)(&fnC, &s84);
        } else {
            char* mine = rec + 0x1d0;  // packet wrapper, header pointer at +0x38 (rec+0x208)
            if (static_cast<char*>(pkt) != mine) {
                std::uint8_t tmp[0x38];
                std::memcpy(tmp, hdr2, 0x38);
                std::memcpy(GB_FIELD(void*, rec, 0x208), tmp, 0x38);
            }
            void* vb = GB_FIELD(void*, rec, 0x210);
            if (vb != GB_FIELD(void*, rec, 0x218)) GB_FIELD(void*, rec, 0x218) = vb;
            if (fnB.mgr == nullptr) sub_140b99cb0();
            std::int32_t* rp = reinterpret_cast<std::int32_t* (*)(void*)>(fnB.inv)(&fnB);
            GB_FIELD(std::int32_t, rec, 0x2d8) = *rp;
            if ((sub_14073e890(pkt) & 4) != 0) {
                char* sh = GB_FIELD(char*, rec, 0x208);
                std::uint8_t tmp[0x38];
                std::memcpy(tmp, sh, 0x38);
                std::memcpy(GB_FIELD(void*, rec, 0x260), tmp, 0x38);
                char* h = GB_FIELD(char*, rec, 0x208);
                float f1 = std::bit_cast<float>(sub_14073e870(h + 0x18));
                float f2 = std::bit_cast<float>(sub_14073e870(h + 0x1c));
                sub_14073e8a0(mine, sub_14073e890(mine) | 4u);
                void* owner = GB_FIELD(void*, rec, 0x1c8);
                if (owner == nullptr) {
                    // "Receiver snap owner unavailable"
                    ThrowInvalidArgument(GB_GP(const char, 0x140bca400));
                }
                sub_140755ca0(owner, 4, f1);
                sub_140755ca0(owner, 8, f2);
            } else {
                char* owner = GB_FIELD(char*, rec, 0x1c8);
                if (owner == nullptr) {
                    // "Receiver visual owner unavailable"
                    ThrowInvalidArgument(GB_GP(const char, 0x140bca3d8));
                }
                char* sub = GB_FIELD(char*, owner, 0xe0);
                void* other = GB_FIELD(void*, rec, 0x260);
                if (sub != nullptr) sub_1407e1af0(sub, other, &fnD);
                else sub_1407e1890(owner, other, &fnD);
                sub_14073e8a0(rec + 0x228, sub_14073e890(mine));
                std::uint32_t v2c = sub_14073e870(GB_FIELD(char*, rec, 0x208) + 0x2c);
                sub_14073e880(GB_FIELD(char*, rec, 0x260) + 0x2c, v2c);
                std::uint32_t v30 = sub_14073e870(GB_FIELD(char*, rec, 0x208) + 0x30);
                sub_14073e880(GB_FIELD(char*, rec, 0x260) + 0x30, v30);
            }
            GB_FIELD(std::uint16_t, rec, 0x2e0) = 1;
        }
    }
    std::uint32_t x = sub_14073e870(actor + 4);
    std::uint32_t y = sub_14073e870(actor + 8);
    GB_FIELD(std::uint32_t, rec, 0x50) = x;
    GB_FIELD(std::uint32_t, rec, 0x54) = y;
    if (prev != 0) return prev;
    if (getenv(GB_GP(const char, 0x140bca456)) != nullptr) {  // "GT_VERIFY_RECEIVER_OWNER"
        std::uint32_t flags = sub_14073e890(pkt);
        std::uint32_t received = GB_FIELD(std::uint32_t, rec, 0x2d8);
        std::uint32_t started2 = GB_FIELD(std::uint32_t, rec, 0x2dc);
        std::uint32_t tok = sub_14073e870(token_p);
        // "Native receiver319128 raw owner: net%d token%08x received%u started%u snap%u: PASS"
        sub_140305160(GB_GP(const char, 0x140bca470), net, tok, started2, received, (flags >> 2) & 1u);
    }
    return 1;
}

// 0x1400a53b0
std::int64_t Invoke_1400a53b0(void* functor, const std::uint32_t* a2, void* a3) {
    char* app = AppOf(functor);
    return sub_140221bd0(app + 0x2220, app + 0xec30, *a2, a3, app + 0xeb80);
}

// 0x1400a53e0
std::int64_t Invoke_1400a53e0(void* functor, const std::uint32_t* a2, void* a3) {
    char* app = AppOf(functor);
    return sub_140220850(app + 0x2220, app + 0xec30, *a2, a3, app + 0xeb80);
}

// 0x1400a5410
std::int64_t Invoke_1400a5410(void* functor, const std::uint32_t* a2) {
    char* app = AppOf(functor);
    return sub_14021c0f0(app + 0x2220, app + 0xec30, *a2, app + 0xeb80, 0);
}

// 0x1400a5450
std::int64_t Invoke_1400a5450(void* functor, const std::uint32_t* a2, void* a3) {
    char* app = AppOf(functor);
    return sub_140217fd0(app + 0x2220, app + 0xec30, *a2, a3);
}

namespace {
// std::function manager for a heap-stored 24-byte lambda.
inline bool HeapLambda24Manager(void** dst, void* const* src, int op, void* typeinfo) {
    switch (op) {
    case 0:
        *dst = typeinfo;
        break;
    case 1:
        *dst = *src;
        break;
    case 2: {
        void* s = *src;
        void* p = sub_140af2030(0x18);
        std::memcpy(p, s, 0x10);
        GB_FIELD(std::uint64_t, p, 0x10) = GB_FIELD(std::uint64_t, s, 0x10);
        *dst = p;
        break;
    }
    case 3:
        if (*dst != nullptr) sub_140af1ff0(*dst, 0x18);
        break;
    default:
        break;
    }
    return false;
}
}  // namespace

// 0x1400a5470: manager of App::Update(void)::{lambda(gt::SpawnData &,float,float,float &,float &)#1}
bool Manager_1400a5470(void** dst, void* const* src, int op) {
    return HeapLambda24Manager(dst, src, op, GB_GP(void, 0x140bcca28));
}

// 0x1400a5500: manager of App::Update(void)::{lambda(gt::SpawnData &)#2}
bool Manager_1400a5500(void** dst, void* const* src, int op) {
    return HeapLambda24Manager(dst, src, op, GB_GP(void, 0x140bcc9b8));
}

}  // namespace gt::app

GB_HOOK(0x1400a33a0, gt::app::Invoke_1400a33a0)
GB_HOOK(0x1400a3450, gt::app::Invoke_1400a3450)
GB_HOOK(0x1400a3500, gt::app::Invoke_1400a3500)
GB_HOOK(0x1400a35b0, gt::app::Invoke_1400a35b0)
GB_HOOK(0x1400a3660, gt::app::Invoke_1400a3660)
GB_HOOK(0x1400a3710, gt::app::Invoke_1400a3710)
GB_HOOK(0x1400a3810, gt::app::Invoke_1400a3810)
GB_HOOK(0x1400a3850, gt::app::Invoke_1400a3850)
GB_HOOK(0x1400a3920, gt::app::Invoke_1400a3920)
GB_HOOK(0x1400a3a00, gt::app::Invoke_1400a3a00)
GB_HOOK(0x1400a3a90, gt::app::Invoke_1400a3a90)
GB_HOOK(0x1400a3b00, gt::app::Invoke_1400a3b00)
GB_HOOK(0x1400a3b60, gt::app::Invoke_1400a3b60)
GB_HOOK(0x1400a3be0, gt::app::Invoke_1400a3be0)
GB_HOOK(0x1400a3c20, gt::app::Invoke_1400a3c20)
GB_HOOK(0x1400a3ce0, gt::app::Invoke_1400a3ce0)
GB_HOOK(0x1400a3d00, gt::app::Invoke_1400a3d00)
GB_HOOK(0x1400a3d60, gt::app::Invoke_1400a3d60)
GB_HOOK(0x1400a3d90, gt::app::Invoke_1400a3d90)
GB_HOOK(0x1400a3dc0, gt::app::Invoke_1400a3dc0)
GB_HOOK(0x1400a3fd0, gt::app::Invoke_1400a3fd0)
GB_HOOK(0x1400a4010, gt::app::Invoke_1400a4010)
GB_HOOK(0x1400a40f0, gt::app::Invoke_1400a40f0)
GB_HOOK(0x1400a41d0, gt::app::Invoke_1400a41d0)
GB_HOOK(0x1400a4610, gt::app::Invoke_1400a4610)
GB_HOOK(0x1400a46a0, gt::app::Invoke_1400a46a0)
GB_HOOK(0x1400a46c0, gt::app::Invoke_1400a46c0)
GB_HOOK(0x1400a4700, gt::app::Invoke_1400a4700)
GB_HOOK(0x1400a4740, gt::app::Invoke_1400a4740)
GB_HOOK(0x1400a47d0, gt::app::Invoke_1400a47d0)
GB_HOOK(0x1400a47f0, gt::app::Invoke_1400a47f0)
GB_HOOK(0x1400a48b0, gt::app::Invoke_1400a48b0)
GB_HOOK(0x1400a48c0, gt::app::Invoke_1400a48c0)
GB_HOOK(0x1400a4b60, gt::app::Invoke_1400a4b60)
GB_HOOK(0x1400a53b0, gt::app::Invoke_1400a53b0)
GB_HOOK(0x1400a53e0, gt::app::Invoke_1400a53e0)
GB_HOOK(0x1400a5410, gt::app::Invoke_1400a5410)
GB_HOOK(0x1400a5450, gt::app::Invoke_1400a5450)
GB_HOOK(0x1400a5470, gt::app::Manager_1400a5470)
GB_HOOK(0x1400a5500, gt::app::Manager_1400a5500)
