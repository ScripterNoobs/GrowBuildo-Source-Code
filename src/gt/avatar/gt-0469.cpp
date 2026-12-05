// Batch gt-0469 (index 468): 0x1407c0ce0 .. 0x1407c71ad.
// Native wrapper helpers: std::function "owner view" checks (throw
// std::logic_error when a bound std::function is empty), the NativeWorldFish
// binding table lookups (GetTick, GetCamera, SinPulseByMS, ...), the pet battle
// local-player lookup, a float three-way compare helper, a fixed-speed
// move-toward step, std::map<.., T*> erase with a devirtualized deleting
// destructor, the destructor / deleting destructor of an object holding eleven
// std::function members and that map, dialog/trade/GrowID callbacks, and
// small std::function managers/invokers of gt::PetRenderData::Setup,
// gt::OnClothingModified and gt::AvatarRenderer lambdas.
// Translated from the assembly (rebuild-asm/text/chunks/1407c0ce0.asm),
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*, const allocator&)
void* sub_140ad0ee0(void* str, const char* s);                          // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                               // string(string&&)
void sub_140acf650(void* str);                                          // string::_M_dispose()
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_1400883a0(void* str, const char* p, std::uint64_t n);          // string::_M_construct
void sub_140aa5c90(void* exc, const void* what);                        // logic_error(const string&)
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void sub_14009cc70(void* vec, const std::int32_t* v);                   // vector<int>::_M_realloc_append

// game code
std::int32_t sub_14073e870(void* p);
float atan2f(float y, float x);  // CRT import thunk 0x1409e14d0
float sqrtf(float v);            // CRT import thunk 0x1409e1580
void sub_1401d02e0(void* obj);  // deleting destructor (address compared only)
void sub_1407a6670(void* camera, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4,
                   std::uint64_t a5, std::uint64_t a6, std::int32_t a7, std::int32_t a8,
                   float a9, std::uint64_t a10, std::uint32_t a11, std::uint32_t a12,
                   void* owner);
void sub_14002e760(void* p);

void sub_140ac6080(void* exc, const char* what);                        // std exception ctor (typeinfo 0x140d06aa0)
void sub_140ac61e0(void* exc);                                          // its destructor
void sub_1405c1300(void* out_vec, void* src, void* sep);               // split string -> vector<string>
void sub_1400776c0(void* vec);                                          // vector<string>::~vector
std::uint64_t sub_140a3a820(void* str, const char* s, std::uint64_t pos, std::uint64_t n);  // string::find_first_of
void sub_14073e940(void* pkt);                                          // packet object ctor

// this batch (called through the original entries)
void* sub_1407c2bf0(void* fn, const char* what);
std::uint32_t sub_1407c2e10(float a, float b);
void sub_1407c30d0(void* tree, void* node);
void* sub_1407c3660(void* fn, const char* name);
}

namespace gt::avatar {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

struct StringGuard {
    RawString* s;
    ~StringGuard() { sub_140acf650(s); }
};

// String whose normal-path destruction is inlined (operator delete), while the
// exception path goes through string::_M_dispose like the original pads.
struct LocalStringGuard {
    RawString* s;
    bool armed;
    ~LocalStringGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void FreeString(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

template <class Sig>
inline Sig* Inv(const RawStdFunction* f) {
    return reinterpret_cast<Sig*>(f->invoker);
}

inline RawStdFunction* Fn(void* base, std::uint64_t off) {
    return reinterpret_cast<RawStdFunction*>(static_cast<std::uint8_t*>(base) + off);
}

inline void DestroyFunction(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Inlined body of sub_1401d02e0 (devirtualized deleting destructor of a
// 0xd0-byte record: vector at +0x70, strings at +0x50/+0x30/+0x10).
inline void DeleteRecord(std::uint8_t* obj) {
    std::uint8_t* vb = GB_FIELD(std::uint8_t*, obj, 0x70);
    if (vb != nullptr) sub_140af1ff0(vb, GB_FIELD(std::uint8_t*, obj, 0x80) - vb);
    for (std::uint64_t off : {0x50ull, 0x30ull, 0x10ull}) {
        char* p = GB_FIELD(char*, obj, off);
        if (p != reinterpret_cast<char*>(obj + off + 0x10))
            sub_140af1ff0(p, GB_FIELD(std::uint64_t, obj, off + 0x10) + 1);
    }
    sub_140af1ff0(obj, 0xd0);
}

// One node of std::map<K, Record*> (node size 0x30): destroy value, free node.
inline void DestroyNodeValue(std::uint8_t* obj) {
    if (obj == nullptr) return;
    void* fn = (*reinterpret_cast<void***>(obj))[1];
    if (fn == reinterpret_cast<void*>(&sub_1401d02e0))
        DeleteRecord(obj);
    else
        reinterpret_cast<void (*)(void*)>(fn)(obj);
}

}  // namespace

// 0x1407c2bf0: "owner view" check of a bound std::function.
void* sub_1407c2bf0(void* self, const char* detail) {
    if (GB_FIELD(void*, self, 0x10) != nullptr) return self;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard eguard{exc, true};
        RawString s60;
        char alloc;
        sub_140075c40(&s60, GB_GP(const char, 0x140cb2aa8), &alloc);  // "ToolSelectComponent pet-battle owner view unavailable: "
        StringGuard g60{&s60};
        void* r = sub_140ad0ee0(&s60, detail);
        RawString s40;
        sub_140ad27c0(&s40, r);
        StringGuard g40{&s40};
        sub_140aa5c90(exc, &s40);
        eguard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x1407c2cd0: find the local player's pet battle and which side it is on.
std::int32_t sub_1407c2cd0(std::uint8_t* self, std::uint8_t* out) {
    RawStdFunction* f0 = Fn(self, 0x0);
    RawStdFunction* f1 = Fn(self, 0x20);
    ::sub_1407c2bf0(self, GB_GP(const char, 0x140cb2ae0));  // "GetLocalPlayer"
    if (f0->manager == nullptr) sub_140b99cb0();
    if (Inv<std::int32_t(void*)>(f0)(f0) == 0) return 0;
    ::sub_1407c2bf0(f1, GB_GP(const char, 0x140cb2aef));  // "NetAvatar+0x13ac"
    if (f0->manager == nullptr) sub_140b99cb0();
    std::int32_t a = Inv<std::int32_t(void*)>(f0)(f0);
    if (f1->manager == nullptr) sub_140b99cb0();
    if (Inv<std::int32_t(void*, std::int32_t*)>(f1)(f1, &a) < 0) return 0;
    if (f0->manager == nullptr) sub_140b99cb0();
    std::int32_t b = Inv<std::int32_t(void*)>(f0)(f0);
    if (f1->manager == nullptr) sub_140b99cb0();
    std::int32_t id = Inv<std::int32_t(void*, std::int32_t*)>(f1)(f1, &b);
    auto* f2 = static_cast<RawStdFunction*>(
        ::sub_1407c2bf0(self + 0x40, GB_GP(const char, 0x140cb2b00)));  // "GetClientPetBattleByID"
    std::int32_t c = id;
    if (f2->manager == nullptr) sub_140b99cb0();
    std::uint8_t* battle = Inv<std::uint8_t*(void*, std::int32_t*)>(f2)(f2, &c);
    if (battle == nullptr) return 0;
    if (f0->manager == nullptr) sub_140b99cb0();
    std::int32_t local = Inv<std::int32_t(void*)>(f0)(f0);
    std::int32_t side;
    if (local == sub_14073e870(battle + 0x18)) {
        side = 0x14;
    } else {
        if (local != sub_14073e870(battle + 0x16dc)) return 0;
        side = 0x16d8;
    }
    GB_FIELD(std::int32_t, out, 0x8) = side;
    GB_FIELD(std::uint8_t*, out, 0x0) = battle;
    return 1;
}

// 0x1407c2e10: packed float compare: 0x1010000 unordered, 1 if b > a,
// 0x10100 if equal, otherwise 0x10000.
std::uint32_t sub_1407c2e10(float a, float b) {
    if (__builtin_isunordered(a, b)) return 0x1010000;
    if (b > a) return 1;
    if (a == b) return 0x10100;
    return 0x10000;
}

// 0x1407c2e40: NPC update local player (std::function at +0xd8).
void* sub_1407c2e40(std::uint8_t* self) {
    RawStdFunction* f = Fn(self, 0xd8);
    if (f->manager == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2b18));  // "NPC update local player owner unavailable"
    return Inv<void*(void*)>(f)(f);
}

// 0x1407c2eb0
void* sub_1407c2eb0(void* player) {
    if (player == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2b48));  // "NPC update local player vanished between original lookups"
    return player;
}

// 0x1407c2f10: move position (+0x8,+0xc) toward target (+0x10,+0x14) with
// speed +0x20 for dt; writes the applied step to *dx / *dy.
void sub_1407c2f10(float* s, float dt, float* dx, float* dy) {
    float ang = atan2f(s[5] - s[3], s[4] - s[2]);
    float ex = s[2] - s[4];
    float ey = s[3] - s[5];
    float dist = sqrtf(ex * ex + ey * ey);
    float speed = s[8];
    float step = speed * dt;
    if (step > dist) {
        *dx = s[4] - s[2];
        *dy = s[5] - s[3];
    } else {
        float c1 = GB_G(float, 0x140cb37ac);
        float c2 = GB_G(float, 0x140cb380c);
        float a = ang * c1;
        a = a / c2;
        a = a * c2;
        a = a / c1;
        using F1 = float (*)(float);
        float c = GB_G(F1, 0x140d09830)(a);
        float sn = GB_G(F1, 0x140d09a60)(a);
        *dx = c * speed * dt;
        *dy = speed * sn * dt;
    }
    s[2] = s[2] + *dx;
    s[3] = s[3] + *dy;
}

// 0x1407c3060: range test via 0x1407c2e10.
std::uint8_t sub_1407c3060(float a, float b, float c) {
    if (__builtin_isunordered(a, b)) return 0;
    if (!(b > a)) {
        std::uint32_t r = ::sub_1407c2e10(a, c);
        if ((r & 0xff0000) == 0) return 1;
        std::uint8_t h = static_cast<std::uint8_t>(r >> 8);
        if (h != 0) return h;
        if (!(b > a) && !(a == b)) return 0;
    }
    if (c != c) return 0;
    return !(c > a);
}

// 0x1407c30d0: std::map<K, Record*>::_M_erase(node).
void sub_1407c30d0(void* tree, std::uint8_t* node) {
    while (node != nullptr) {
        sub_1407c30d0(tree, GB_FIELD(std::uint8_t*, node, 0x18));
        std::uint8_t* obj = GB_FIELD(std::uint8_t*, node, 0x28);
        std::uint8_t* left = GB_FIELD(std::uint8_t*, node, 0x10);
        DestroyNodeValue(obj);
        sub_140af1ff0(node, 0x30);
        node = left;
    }
}

namespace {

inline void DestroyBindingTable(std::uint8_t* self) {
    GB_FIELD(char*, self, 0x0) = GB_G(char*, 0x140d080f0) + 0x10;
    std::uint8_t* node = GB_FIELD(std::uint8_t*, self, 0x188);
    while (node != nullptr) {
        ::sub_1407c30d0(self + 0x178, GB_FIELD(void*, node, 0x18));
        std::uint8_t* obj = GB_FIELD(std::uint8_t*, node, 0x28);
        std::uint8_t* left = GB_FIELD(std::uint8_t*, node, 0x10);
        DestroyNodeValue(obj);
        sub_140af1ff0(node, 0x30);
        node = left;
    }
    static constexpr std::uint64_t kFns[] = {0x150, 0x128, 0x108, 0xe8, 0xc8, 0xa8,
                                             0x88,  0x68,  0x48,  0x28, 0x08};
    for (std::uint64_t off : kFns) DestroyFunction(Fn(self, off));
}

}  // namespace

// 0x1407c31c0: destructor.
void sub_1407c31c0(std::uint8_t* self) { DestroyBindingTable(self); }

// 0x1407c3410: deleting destructor (size 0x1b0).
void sub_1407c3410(std::uint8_t* self) {
    DestroyBindingTable(self);
    sub_140af1ff0(self, 0x1b0);
}

// 0x1407c3660: NativeWorldFish binding check.
void* sub_1407c3660(void* self, const char* name) {
    if (GB_FIELD(void*, self, 0x10) != nullptr) return self;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard eguard{exc, true};
        RawString s80;
        char alloc;
        sub_140075c40(&s80, GB_GP(const char, 0x140cb2b82), &alloc);  // "NativeWorldFish: "
        StringGuard g80{&s80};
        void* r = sub_140ad0ee0(&s80, name);
        RawString s60;
        sub_140ad27c0(&s60, r);
        StringGuard g60{&s60};
        r = sub_140ad0ee0(&s60, GB_GP(const char, 0x140cb2b94));  // " is not bound"
        RawString s40;
        sub_140ad27c0(&s40, r);
        StringGuard g40{&s40};
        sub_140aa5c90(exc, &s40);
        eguard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

namespace {
inline RawStdFunction* Binding(std::uint8_t* self, std::uint64_t off, std::uint64_t name_va_off) {
    auto* f = static_cast<RawStdFunction*>(
        ::sub_1407c3660(self + off, ::gb_image_base + (name_va_off - GB_IMAGE_BASE)));
    return f;
}
}  // namespace

// 0x1407c3790: GetTick
std::uint32_t sub_1407c3790(std::uint8_t* self) {
    RawStdFunction* f = Binding(self, 0x8, 0x140cb2ba2);
    if (f->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint32_t(void*)>(f)(f);
}

// 0x1407c37c0: GetApp()+0x180
std::int32_t sub_1407c37c0(std::uint8_t* self) {
    RawStdFunction* f = Binding(self, 0x28, 0x140cb2baa);
    if (f->manager == nullptr) sub_140b99cb0();
    return Inv<std::int32_t(void*)>(f)(f);
}

// 0x1407c37f0: GetApp()+0xa20
float sub_1407c37f0(std::uint8_t* self) {
    RawStdFunction* f = Binding(self, 0x48, 0x140cb2bb9);
    if (f->manager == nullptr) sub_140b99cb0();
    return Inv<float(void*)>(f)(f);
}

// 0x1407c3820: GetTileSheetManager
std::int32_t sub_1407c3820(std::uint8_t* self, std::uint16_t a, std::uint8_t b) {
    RawStdFunction* f = Binding(self, 0x68, 0x140cb2bc8);
    std::uint16_t va = a;
    std::uint8_t vb = b;
    if (f->manager == nullptr) sub_140b99cb0();
    return Inv<std::int32_t(void*, std::uint16_t*, std::uint8_t*)>(f)(f, &va, &vb);
}

// 0x1407c3870: SurfaceAnim::SetBlendingMode
void sub_1407c3870(std::uint8_t* self, std::int32_t a, std::int32_t b) {
    RawStdFunction* f = Binding(self, 0x88, 0x140cb2bdc);
    std::int32_t va = a;
    std::int32_t vb = b;
    if (f->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, std::int32_t*, std::int32_t*)>(f)(f, &va, &vb);
}

// 0x1407c38c0: GetCamera
void* sub_1407c38c0(std::uint8_t* self) {
    RawStdFunction* f = Binding(self, 0xa8, 0x140cb2bf9);
    if (f->manager == nullptr) sub_140b99cb0();
    void* cam = Inv<void*(void*)>(f)(f);
    if (cam == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2c08));  // "NativeWorldFish: camera unavailable"
    return cam;
}

namespace {
// Result of the "WorldCamera sprite owner" binding: two std::function objects.
struct SpriteOwnerPair {
    RawStdFunction first;   // +0x00
    RawStdFunction second;  // +0x20
};
static_assert(sizeof(SpriteOwnerPair) == 0x40);

struct PairGuard {
    SpriteOwnerPair* p;
    bool armed;
    ~PairGuard() {
        if (armed) sub_14002e760(p);
    }
};
}  // namespace

// 0x1407c3940: draw through the world camera.
void sub_1407c3940(std::uint8_t* self, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4,
                   std::uint64_t a5, std::uint64_t a6, std::int32_t a7, std::int32_t a8,
                   float a9, std::uint64_t a10, std::uint8_t a11, std::uint8_t a12) {
    RawStdFunction* fc = Binding(self, 0xa8, 0x140cb2bf9);  // "GetCamera"
    if (fc->manager == nullptr) sub_140b99cb0();
    void* cam = Inv<void*(void*)>(fc)(fc);
    if (cam == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2c08));  // "NativeWorldFish: camera unavailable"
    RawStdFunction* fo = Binding(self, 0xc8, 0x140cb2c2c);  // "WorldCamera sprite owner"
    if (fo->manager == nullptr) sub_140b99cb0();
    SpriteOwnerPair owner;
    Inv<void(SpriteOwnerPair*, void*)>(fo)(&owner, fo);
    {
        PairGuard guard{&owner, true};
        sub_1407a6670(cam, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, &owner);
        guard.armed = false;
    }
    GB_FIELD(std::int32_t, self, 0x1ac) += 1;
    DestroyFunction(&owner.second);
    DestroyFunction(&owner.first);
}

// 0x1407c3ae0: SinPulseByMS
float sub_1407c3ae0(std::uint8_t* self, std::int32_t ms) {
    RawStdFunction* f = Binding(self, 0xe8, 0x140cb2c45);
    std::int32_t v = ms;
    if (f->manager == nullptr) sub_140b99cb0();
    return Inv<float(void*, std::int32_t*)>(f)(f, &v);
}

// 0x1407c3b20: TurnAngleToward_Degrees
float sub_1407c3b20(std::uint8_t* self, float a, float b, float c) {
    RawStdFunction* f = Binding(self, 0x108, 0x140cb2c52);
    float va = a;
    float vb = b;
    float vc = c;
    if (f->manager == nullptr) sub_140b99cb0();
    return Inv<float(void*, float*, float*, float*)>(f)(f, &va, &vb, &vc);
}

// 0x1407c3ba0
void* sub_1407c3ba0(void* self) {
    if (GB_FIELD(void*, self, 0x10) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2c70));  // "NetAvatar::DrawPlayerNameLabel owner view unavailable"
    return self;
}

namespace {
[[noreturn]] void ThrowStdError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

struct StringVec {
    RawString* begin;
    RawString* end;
    RawString* cap;
};

struct StringVecGuard {
    StringVec* v;
    bool armed;
    ~StringVecGuard() {
        if (armed) sub_1400776c0(v);
    }
};

// Local object built by sub_14073e940 (0x58 bytes on the stack).
struct PacketLocal {
    std::uint8_t unknown_00[0x38];
    std::uint8_t* data;        // +0x38
    std::uint8_t* vec_begin;   // +0x40
    std::uint8_t* vec_end;     // +0x48
    std::uint8_t* vec_cap;     // +0x50
};
static_assert(offsetof(PacketLocal, data) == 0x38);
static_assert(offsetof(PacketLocal, vec_cap) == 0x50);

struct PacketGuard {
    PacketLocal* p;
    bool armed;
    ~PacketGuard() {
        if (armed && p->vec_begin != nullptr)
            sub_140af1ff0(p->vec_begin, p->vec_cap - p->vec_begin);
    }
};
}  // namespace

// 0x1407c5300: OnConsoleMessage
void sub_1407c5300(std::uint8_t* msg, std::uint8_t* fns) {
    RawStdFunction* f0 = Fn(fns, 0x0);
    RawStdFunction* f1 = Fn(fns, 0x20);
    RawStdFunction* f2 = Fn(fns, 0x40);
    if (f0->manager == nullptr || f1->manager == nullptr || f2->manager == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2d50));  // "OnConsoleMessage owner unavailable"
    // copy of the string at msg+0x40 (the terminator is copied with the data)
    RawString str;
    str.p = str.buf;
    const char* src = GB_FIELD(const char*, msg, 0x40);
    std::uint64_t len = GB_FIELD(std::uint64_t, msg, 0x48);
    char* dst = str.buf;
    if (len > 0xf) {
        dst = sub_140ad2550(&str, &len, 0);
        str.p = dst;
        str.cap = len;
    }
    if (len == 0)
        *dst = *src;
    else
        std::memcpy(dst, src, len + 1);
    str.n = len;
    LocalStringGuard g{&str, true};
    if (f0->manager == nullptr) sub_140b99cb0();
    if (Inv<std::int32_t(void*)>(f0)(f0) != 0) {
        bool flag = true;
        if (f1->manager == nullptr) sub_140b99cb0();
        RawString tmp;
        Inv<void(RawString*, void*, RawString*, bool*)>(f1)(&tmp, f1, &str, &flag);
        // str = std::move(tmp)
        if (tmp.p != tmp.buf) {
            if (str.p != str.buf) {
                char* old = str.p;
                std::uint64_t oldcap = str.cap;
                str.p = tmp.p;
                str.n = tmp.n;
                str.cap = tmp.cap;
                tmp.p = old;
                tmp.cap = oldcap;
            } else {
                str.p = tmp.p;
                str.n = tmp.n;
                str.cap = tmp.cap;
                tmp.p = tmp.buf;
            }
        } else {
            std::uint64_t n = tmp.n;
            if (n != 0) {
                if (n == 1)
                    str.p[0] = tmp.buf[0];
                else
                    std::memcpy(str.p, tmp.buf, n);
            }
            str.p[n] = 0;
            str.n = n;
        }
        tmp.p[0] = 0;
        FreeString(&tmp);
    }
    if (f2->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, RawString*)>(f2)(f2, &str);
    g.armed = false;
    FreeString(&str);
}

// 0x1407c6a90: OnSendToServer (redirect: ints at variants 0..2 and 4, "host|path" string at variant 3)
void sub_1407c6a90(std::uint8_t* msg, std::uint8_t* fns) {
    for (std::uint64_t off : {0x0ull, 0x20ull, 0x40ull, 0x60ull, 0x80ull, 0xa0ull})
        if (Fn(fns, off)->manager == nullptr)
            ThrowLogicError(GB_GP(const char, 0x140cb2e70));  // "OnSendToServer owner unavailable"
    const char* kExpectedInt = GB_GP(const char, 0x140cb2e50);  // "Expected integer variant"
    if (((GB_FIELD(std::int32_t, msg, 0x38) - 5) & ~4) != 0) ThrowStdError(kExpectedInt);
    std::int32_t v_60 = GB_FIELD(std::int32_t, msg, 0x60);
    if (((GB_FIELD(std::int32_t, msg, 0x70) - 5) & ~4) != 0) ThrowStdError(kExpectedInt);
    std::int32_t v_98 = GB_FIELD(std::int32_t, msg, 0x98);
    if (((GB_FIELD(std::int32_t, msg, 0xa8) - 5) & ~4) != 0) ThrowStdError(kExpectedInt);
    std::int32_t v_d0 = GB_FIELD(std::int32_t, msg, 0xd0);
    if (((GB_FIELD(std::int32_t, msg, 0x118) - 5) & ~4) != 0) ThrowStdError(kExpectedInt);
    std::int32_t v_140 = GB_FIELD(std::int32_t, msg, 0x140);
    if (GB_FIELD(std::int32_t, msg, 0xe0) != 2)
        ThrowStdError(GB_GP(const char, 0x140cb2e91));  // "Invalid redirect"

    StringVec parts;
    {
        RawString sep;
        sep.p = sep.buf;
        sep.n = 1;
        sep.buf[0] = '|';
        sep.buf[1] = 0;
        LocalStringGuard gs{&sep, true};
        sub_1405c1300(&parts, msg + 0xe8, &sep);
        gs.armed = false;
        FreeString(&sep);
    }
    StringVecGuard gv{&parts, true};
    if (parts.end == parts.begin)
        ThrowStdError(GB_GP(const char, 0x140cb2e91));  // "Invalid redirect"
    RawString host;
    host.p = host.buf;
    sub_1400883a0(&host, parts.begin[0].p, parts.begin[0].n);
    LocalStringGuard gh{&host, true};
    if (host.n == 0 ||
        sub_140a3a820(&host, GB_GP(const char, 0x140cb2ea2), 0, 5) != ~0ull)  // "\r\n /\t"
        ThrowStdError(GB_GP(const char, 0x140cb2ea8));  // "Invalid redirect host"
    RawString path;
    if (reinterpret_cast<std::uint8_t*>(parts.end) - reinterpret_cast<std::uint8_t*>(parts.begin) <=
        0x20) {
        path.buf[0] = 0;
        path.p = path.buf;
        path.n = 0;
    } else {
        path.p = path.buf;
        sub_1400883a0(&path, parts.begin[1].p, parts.begin[1].n);
    }
    LocalStringGuard gp{&path, true};
    RawStdFunction* f6 = Fn(fns, 0xc0);
    if (f6->manager != nullptr) Inv<void(void*)>(f6)(f6);
    std::int32_t a0 = v_140;
    RawStdFunction* f0 = Fn(fns, 0x0);
    if (f0->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, std::int32_t*)>(f0)(f0, &a0);
    PacketLocal pkt;
    sub_14073e940(&pkt);
    PacketGuard gk{&pkt, true};
    pkt.data[0] = 0x1a;
    GB_FIELD(std::int32_t, pkt.data, 0xc) = 0;
    RawStdFunction* f1 = Fn(fns, 0x20);
    if (f1->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, PacketLocal*)>(f1)(f1, &pkt);
    RawStdFunction* f2 = Fn(fns, 0x40);
    if (f2->manager == nullptr) sub_140b99cb0();
    Inv<void(void*)>(f2)(f2);
    RawStdFunction* f3 = Fn(fns, 0x60);
    if (f3->manager == nullptr) sub_140b99cb0();
    Inv<void(void*)>(f3)(f3);
    std::int32_t a_d0 = v_d0;
    std::int32_t a_98 = v_98;
    RawStdFunction* f4 = Fn(fns, 0x80);
    if (f4->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, std::int32_t*, std::int32_t*)>(f4)(f4, &a_d0, &a_98);
    std::uint16_t a_60 = static_cast<std::uint16_t>(v_60);
    RawStdFunction* f5 = Fn(fns, 0xa0);
    if (f5->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, RawString*, std::uint16_t*, RawString*)>(f5)(f5, &host, &a_60, &path);
    gk.armed = false;
    if (pkt.vec_begin != nullptr) sub_140af1ff0(pkt.vec_begin, pkt.vec_cap - pkt.vec_begin);
    gp.armed = false;
    FreeString(&path);
    gh.armed = false;
    FreeString(&host);
    gv.armed = false;
    for (RawString* it = parts.begin; it != parts.end; ++it) FreeString(it);
    if (parts.begin != nullptr)
        sub_140af1ff0(parts.begin, static_cast<std::uint64_t>(
                                       reinterpret_cast<std::uint8_t*>(parts.cap) -
                                       reinterpret_cast<std::uint8_t*>(parts.begin)));
}

// 0x1407c5f80: OnDialogRequest
std::int32_t sub_1407c5f80(void* request, std::uint8_t* fns) {
    RawStdFunction* f0 = Fn(fns, 0x0);
    RawStdFunction* f1 = Fn(fns, 0x20);
    RawStdFunction* f2 = Fn(fns, 0x40);
    if (f0->manager == nullptr || f1->manager == nullptr || f2->manager == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2db0));  // "OnDialogRequest owner unavailable"
    if (Inv<std::int32_t(void*)>(f0)(f0) != 1) {
        if (f2->manager == nullptr) sub_140b99cb0();
        Inv<void(void*, void*)>(f2)(f2, request);
        return 1;
    }
    RawString s;
    char alloc;
    sub_140075c40(&s, GB_GP(const char, 0x140cb2dd2), &alloc);  // "Ignoring dialog request"
    {
        LocalStringGuard g{&s, true};
        if (f1->manager == nullptr) sub_140b99cb0();
        Inv<void(void*, RawString*)>(f1)(f1, &s);
        g.armed = false;
    }
    FreeString(&s);
    return 0;
}

// 0x1407c60a0: OnTradeStatus
void sub_1407c60a0(std::uint8_t* status, std::uint8_t on, RawStdFunction* log_fn,
                   RawStdFunction* data_fn) {
    if (log_fn->manager == nullptr || data_fn->manager == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2df0));  // "OnTradeStatus owner unavailable"
    if (on != 0) {
        std::int32_t v = GB_FIELD(std::int32_t, status, 0x60);
        Inv<void(void*, std::int32_t*, void*, void*, void*)>(data_fn)(
            data_fn, &v, status + 0x78, status + 0xb0, status + 0xe8);
        return;
    }
    RawString s;
    s.p = s.buf;
    std::uint64_t len = 0x28;
    char* p = sub_140ad2550(&s, &len, 0);
    std::uint64_t n = len;
    s.p = p;
    s.cap = n;
    std::memcpy(p, "Ignoring trade data, trade window not on", 0x28);
    s.p[n] = 0;
    s.n = n;
    {
        LocalStringGuard g{&s, true};
        if (log_fn->manager == nullptr) sub_140b99cb0();
        Inv<void(void*, RawString*)>(log_fn)(log_fn, &s);
        g.armed = false;
    }
    FreeString(&s);
}

// 0x1407c6210: SetHasGrowID
void sub_1407c6210(std::uint8_t* msg, std::uint8_t* fns) {
    RawStdFunction* f0 = Fn(fns, 0x0);
    RawStdFunction* f1 = Fn(fns, 0x20);
    RawStdFunction* f2 = Fn(fns, 0x40);
    RawStdFunction* f3 = Fn(fns, 0x60);
    if (f0->manager == nullptr || f1->manager == nullptr || f2->manager == nullptr ||
        f3->manager == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2e10));  // "SetHasGrowID owner unavailable"
    std::int32_t has = GB_FIELD(std::int32_t, msg, 0x60);
    bool b = has != 0;
    Inv<void(void*, bool*)>(f0)(f0, &b);
    if (has == 0) return;
    RawString s1;
    s1.p = s1.buf;
    sub_1400883a0(&s1, GB_FIELD(const char*, msg, 0x78), GB_FIELD(std::uint64_t, msg, 0x80));
    LocalStringGuard g1{&s1, true};
    RawString s2;
    s2.p = s2.buf;
    sub_1400883a0(&s2, GB_FIELD(const char*, msg, 0xb0), GB_FIELD(std::uint64_t, msg, 0xb8));
    {
        LocalStringGuard g2{&s2, true};
        if (f1->manager == nullptr) sub_140b99cb0();
        Inv<void(void*, RawString*)>(f1)(f1, &s1);
        if (f2->manager == nullptr) sub_140b99cb0();
        Inv<void(void*, RawString*)>(f2)(f2, &s2);
        if (f3->manager == nullptr) sub_140b99cb0();
        Inv<void(void*)>(f3)(f3);
        g2.armed = false;
    }
    g1.armed = false;
    FreeString(&s2);
    FreeString(&s1);
}

// 0x1407c63a0: GrowIDChanged
void sub_1407c63a0(std::uint8_t* msg, std::uint8_t* fns) {
    RawStdFunction* f0 = Fn(fns, 0x0);
    RawStdFunction* f1 = Fn(fns, 0x20);
    if (f0->manager == nullptr || f1->manager == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2e30));  // "GrowIDChanged owner unavailable"
    std::int32_t has = GB_FIELD(std::int32_t, msg, 0x60);
    bool b = has != 0;
    Inv<void(void*, bool*)>(f0)(f0, &b);
    if (has == 0) return;
    if (f1->manager == nullptr) sub_140b99cb0();
    Inv<void(void*, void*)>(f1)(f1, msg + 0x78);
}

// 0x1407c7040: lambda invoker: captured vector<int32_t>*->push_back(*v).
void sub_1407c7040(void** functor, const std::int32_t* v) {
    std::uint8_t* vec = static_cast<std::uint8_t*>(*functor);
    std::int32_t value = *v;
    std::int32_t* end = GB_FIELD(std::int32_t*, vec, 0x8);
    if (end == GB_FIELD(std::int32_t*, vec, 0x10)) {
        sub_14009cc70(vec, &value);
        return;
    }
    *end = value;
    GB_FIELD(std::int32_t*, vec, 0x8) = end + 1;
}

// 0x1407c7080: lambda invoker: return table[*index] (uint16, zero-extended).
std::uint32_t sub_1407c7080(void** functor) {
    const std::uint16_t* table = static_cast<const std::uint16_t*>(functor[0]);
    std::uint32_t idx = *static_cast<const std::uint32_t*>(functor[1]);
    return table[idx];
}

namespace {
template <std::uint64_t TypeinfoVa, std::size_t Size>
inline bool LocalManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, TypeinfoVa);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, Size);
    }
    return false;
}
}  // namespace

// 0x1407c7090: manager of PetRenderData::Setup(...)::{lambda()#3} (16 bytes, local)
bool sub_1407c7090(void** dest, void** src, std::int32_t op) {
    return LocalManager<0x140cb4a58, 16>(dest, src, op);
}

// 0x1407c70d0: lambda invoker: return **functor.
std::uint32_t sub_1407c70d0(std::uint32_t** functor) { return **functor; }

// 0x1407c70e0: manager of PetRenderData::Setup(...)::{lambda()#4} (8 bytes, local)
bool sub_1407c70e0(void** dest, void** src, std::int32_t op) {
    return LocalManager<0x140cb4a48, 8>(dest, src, op);
}

// 0x1407c7120: manager of OnClothingModified(...)::{lambda()#2} (16 bytes, local)
bool sub_1407c7120(void** dest, void** src, std::int32_t op) {
    return LocalManager<0x140cb4a08, 16>(dest, src, op);
}

// 0x1407c7160: lambda invoker: (*functor)->field_30 = value.
void* sub_1407c7160(void** functor, void* value) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    GB_FIELD(void*, obj, 0x30) = value;
    return obj;
}

// 0x1407c7170: manager of AvatarRenderer::AvatarRenderer(...)::{lambda(PetRenderer&)#1}
bool sub_1407c7170(void** dest, void** src, std::int32_t op) {
    return LocalManager<0x140cb49f8, 8>(dest, src, op);
}

}  // namespace gt::avatar

GB_HOOK(0x1407c2bf0, gt::avatar::sub_1407c2bf0)
GB_HOOK(0x1407c2cd0, gt::avatar::sub_1407c2cd0)
GB_HOOK(0x1407c2e10, gt::avatar::sub_1407c2e10)
GB_HOOK(0x1407c2e40, gt::avatar::sub_1407c2e40)
GB_HOOK(0x1407c2eb0, gt::avatar::sub_1407c2eb0)
GB_HOOK(0x1407c2f10, gt::avatar::sub_1407c2f10)
GB_HOOK(0x1407c3060, gt::avatar::sub_1407c3060)
GB_HOOK(0x1407c30d0, gt::avatar::sub_1407c30d0)
GB_HOOK(0x1407c31c0, gt::avatar::sub_1407c31c0)
GB_HOOK(0x1407c3410, gt::avatar::sub_1407c3410)
GB_HOOK(0x1407c3660, gt::avatar::sub_1407c3660)
GB_HOOK(0x1407c3790, gt::avatar::sub_1407c3790)
GB_HOOK(0x1407c37c0, gt::avatar::sub_1407c37c0)
GB_HOOK(0x1407c37f0, gt::avatar::sub_1407c37f0)
GB_HOOK(0x1407c3820, gt::avatar::sub_1407c3820)
GB_HOOK(0x1407c3870, gt::avatar::sub_1407c3870)
GB_HOOK(0x1407c38c0, gt::avatar::sub_1407c38c0)
GB_HOOK(0x1407c3940, gt::avatar::sub_1407c3940)
GB_HOOK(0x1407c3ae0, gt::avatar::sub_1407c3ae0)
GB_HOOK(0x1407c3b20, gt::avatar::sub_1407c3b20)
GB_HOOK(0x1407c3ba0, gt::avatar::sub_1407c3ba0)
GB_HOOK(0x1407c5300, gt::avatar::sub_1407c5300)
GB_HOOK(0x1407c6a90, gt::avatar::sub_1407c6a90)
GB_HOOK(0x1407c5f80, gt::avatar::sub_1407c5f80)
GB_HOOK(0x1407c60a0, gt::avatar::sub_1407c60a0)
GB_HOOK(0x1407c6210, gt::avatar::sub_1407c6210)
GB_HOOK(0x1407c63a0, gt::avatar::sub_1407c63a0)
GB_HOOK(0x1407c7040, gt::avatar::sub_1407c7040)
GB_HOOK(0x1407c7080, gt::avatar::sub_1407c7080)
GB_HOOK(0x1407c7090, gt::avatar::sub_1407c7090)
GB_HOOK(0x1407c70d0, gt::avatar::sub_1407c70d0)
GB_HOOK(0x1407c70e0, gt::avatar::sub_1407c70e0)
GB_HOOK(0x1407c7120, gt::avatar::sub_1407c7120)
GB_HOOK(0x1407c7160, gt::avatar::sub_1407c7160)
GB_HOOK(0x1407c7170, gt::avatar::sub_1407c7170)
