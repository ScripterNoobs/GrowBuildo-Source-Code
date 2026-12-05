// Batch gt-0481 (index 480): 0x1407fe2c0 .. 0x1407ffe7b.
// gt::NativePetBattleOwners / NativePetBattleRenderer std::function lambdas
// (typeinfo names "gt::NativePetBattleOwners::BindTickEv/UpdateEv/BindEffectsEv
// ::{lambda...}", "gt::NativePetBattleRenderer::UpdateFromNetAvatar(...)::
// {lambda()#1}"): local and heap functor managers, invokers that read/write
// pet battle words, the GameLogic/WorldRenderer/World/TileMap/NetAvatar token
// accessors, and the std::map<unsigned, unsigned char> emplace-hint helper.
//
// Translated from rebuild-asm/text/chunks/1407f7110.asm (out/cache/text.dis
// for the addressed throw blocks), cross-checked with Hex-Rays.
//
// Layouts (no owning header yet, accessed through GB_FIELD):
//   std::function (libstdc++): +0x00 _Any_data[16], +0x10 manager, +0x18 invoker
//   std::_Rb_tree node:        +0x10 left, +0x18 right, +0x20 key, +0x24/+0x28 value
//   std::_Rb_tree (map):       +0x08 header, +0x10 root, +0x18 leftmost,
//                              +0x20 rightmost, +0x28 node count
//   live world object w:       +0x18c "constructed" byte, +0x148 map<int,NetAvatar>
//                              header (root +0x150), +0x68/+0x70 tile vector
//                              (stride 0xf8), +0x38 u32
#include <bit>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
void sub_140aa9330(void* exc, const char* what);                      // std::out_of_range(const char*)
void sub_140aa9490(void* exc);                                        // ~out_of_range()
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140ac61e0(void* exc);                                        // ~runtime_error()
void* sub_140aec1b0(void* node);                                      // _Rb_tree_decrement
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
float cosf(float x);                                                  // import (thunk 0x1409e14f0)
float sinf(float x);                                                  // import (thunk 0x1409e1570)

// game code
void sub_1408061f0();                                                 // wrapper lambda invoker (address only)
std::uint64_t sub_1407f3c10(void* p);
void sub_140239b00(void* dst, const void* src);                       // std::function copy constructor
char* sub_1407feb50(char* tree, char* hint, const std::uint32_t* const* key_tuple);
char* sub_140243b20(char* tree, char* hint, const std::uint32_t* const* key_tuple);
}

namespace gt::adventure {

namespace {

using Manager = bool (*)(void* dest, const void* src, int op);

using FnI32II = std::int32_t (*)(void*, std::int32_t*, std::int32_t*);
using FnI32 = std::int32_t (*)(void*);
using FnU64 = std::uint64_t (*)(void*);
using FnVoidB = void (*)(void*, std::uint8_t*);
using FnVoidUU = void (*)(void*, std::uint32_t*, std::uint32_t*);
using FnPtr = char* (*)(void*);

struct FnRaw {  // libstdc++ std::function layout
    std::uint64_t data[2];
    Manager manager;
    void* invoker;
};

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa9330(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa5ba0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline char* Owner(void* const* functor) { return static_cast<char*>(*functor); }

// *functor points at a std::function<World*()>; returns the world when the
// function is set, returns non-null and the world's byte +0x18c is set.
inline char* TryLiveWorld(char* fn) {
    if (GB_FIELD(void*, fn, 0x10) == nullptr) return nullptr;
    char* w = GB_FIELD(FnPtr, fn, 0x18)(fn);
    if (w == nullptr) return nullptr;
    if (GB_FIELD(std::uint8_t, w, 0x18c) == 0) return nullptr;
    return w;
}

inline std::uint64_t PackFloats(float x, float y) {
    float v[2] = {x, y};
    std::uint64_t r;
    std::memcpy(&r, v, sizeof r);
    return r;
}

// Inline-stored lambda manager (ops 0..3); clone copies one qword.
inline bool LocalManager(void* dest, const void* src, int op, void* tinfo) {
    if (op == 0) {
        *static_cast<void**>(dest) = tinfo;
    } else if (op == 1) {
        *static_cast<const void**>(dest) = src;
    } else if (op == 2) {
        *static_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    }
    return false;
}

// Empty lambda manager: only get_type_info and get_functor_ptr.
inline bool EmptyManager(void* dest, const void* src, int op, void* tinfo) {
    if (op == 0) {
        *static_cast<void**>(dest) = tinfo;
    } else if (op == 1) {
        *static_cast<const void**>(dest) = src;
    }
    return false;
}

// Heap-stored trivially copyable lambda manager of `size` bytes.
inline bool HeapManager(void* dest, const void* src, int op, void* tinfo, std::uint64_t size) {
    if (op == 0) {
        *static_cast<void**>(dest) = tinfo;
    } else if (op == 1) {
        *static_cast<void**>(dest) = *static_cast<void* const*>(src);
    } else if (op == 2) {
        const void* s = *static_cast<void* const*>(src);
        void* p = sub_140af2030(size);
        std::memcpy(p, s, size);
        *static_cast<void**>(dest) = p;
    } else if (op == 3) {
        void* p = *static_cast<void**>(dest);
        if (p != nullptr) sub_140af1ff0(p, size);
    }
    return false;
}

}  // namespace

// ---- NativePetBattleOwners::BindTickEv() lambda managers --------------------

// 0x1407fe2c0: manager of BindTickEv()::{lambda(float, float)#1}.
bool BindTickFFManager_1407fe2c0(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba330));
}
GB_HOOK(0x1407fe2c0, gt::adventure::BindTickFFManager_1407fe2c0)

// 0x1407fe300: invoker returning the GameLogic world-renderer token.
std::uint32_t TokenInvoker_1407fe300(const void*) { return 0x2000000; }
GB_HOOK(0x1407fe300, gt::adventure::TokenInvoker_1407fe300)

// 0x1407fe310: manager of BindTickEv()::{lambda()#2} (empty functor).
bool BindTickV0Manager_1407fe310(void* dest, const void* src, int op) {
    return EmptyManager(dest, src, op, GB_GP(void, 0x140cba320));
}
GB_HOOK(0x1407fe310, gt::adventure::BindTickV0Manager_1407fe310)

// 0x1407fe340: random int in [0, n): uses the owner's std::function<int(int,int)>
// at +0x1e0 when set, otherwise the std::function<int()> at +0x220 or the
// 48-bit lrand48 state, then takes the signed remainder.
std::int32_t RandomBelow_1407fe340(void* const* functor, const std::int32_t* np) {
    char* o = Owner(functor);
    std::int32_t n = *np;
    if (GB_FIELD(void*, o, 0x1f0) != nullptr) {
        std::int32_t hi = n;
        std::int32_t lo = 0;
        return GB_FIELD(FnI32II, o, 0x1f8)(o + 0x1e0, &lo,
                                                                                         &hi);
    }
    if (n == 0) return n;
    std::int32_t r;
    if (GB_FIELD(void*, o, 0x230) != nullptr) {
        r = GB_FIELD(FnI32, o, 0x238)(o + 0x220);
    } else {
        std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
        std::uint64_t v = (0x5deece66dull * *state + 0xb) & 0xffffffffffffull;
        *state = v;
        r = static_cast<std::int32_t>(v >> 17);
    }
    return r % n;
}
GB_HOOK(0x1407fe340, gt::adventure::RandomBelow_1407fe340)

// 0x1407fe3e0: manager of BindTickEv()::{lambda(int)#1}.
bool BindTickIManager_1407fe3e0(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba310));
}
GB_HOOK(0x1407fe3e0, gt::adventure::BindTickIManager_1407fe3e0)

// 0x1407fe420: manager of BindTickEv()::{lambda()#3}.
bool BindTickV1Manager_1407fe420(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba300));
}
GB_HOOK(0x1407fe420, gt::adventure::BindTickV1Manager_1407fe420)

// 0x1407fe460: manager of BindTickEv()::{lambda(unsigned)#2}.
bool BindTickJManager_1407fe460(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba2f0));
}
GB_HOOK(0x1407fe460, gt::adventure::BindTickJManager_1407fe460)

// ---- NativePetBattleOwners::UpdateEv() lambdas ------------------------------

// 0x1407fe4a0: UpdateEv()::{lambda(float)#1} -> cosf(x) (tail call).
float UpdateCos_1407fe4a0(const void*, const float* x) { return cosf(*x); }
GB_HOOK(0x1407fe4a0, gt::adventure::UpdateCos_1407fe4a0)

// 0x1407fe4b0: manager of UpdateEv()::{lambda(float)#1}.
bool UpdateCosManager_1407fe4b0(void* dest, const void* src, int op) {
    return EmptyManager(dest, src, op, GB_GP(void, 0x140cba2e0));
}
GB_HOOK(0x1407fe4b0, gt::adventure::UpdateCosManager_1407fe4b0)

// 0x1407fe4e0: UpdateEv()::{lambda(float)#2} -> sinf(x) (tail call).
float UpdateSin_1407fe4e0(const void*, const float* x) { return sinf(*x); }
GB_HOOK(0x1407fe4e0, gt::adventure::UpdateSin_1407fe4e0)

// 0x1407fe4f0: manager of UpdateEv()::{lambda(float)#2}.
bool UpdateSinManager_1407fe4f0(void* dest, const void* src, int op) {
    return EmptyManager(dest, src, op, GB_GP(void, 0x140cba2d0));
}
GB_HOOK(0x1407fe4f0, gt::adventure::UpdateSinManager_1407fe4f0)

// 0x1407fe520: manager of UpdateEv()::{lambda()#1}.
bool UpdateVManager_1407fe520(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba2c0));
}
GB_HOOK(0x1407fe520, gt::adventure::UpdateVManager_1407fe520)

// 0x1407fe560: manager of UpdateEv()::{lambda(float, float, const std::string&)#1}.
bool UpdateFFSManager_1407fe560(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba2b0));
}
GB_HOOK(0x1407fe560, gt::adventure::UpdateFFSManager_1407fe560)

// 0x1407fe5a0: manager of UpdateEv()::{lambda(unsigned, unsigned)#1}.
bool UpdateJJManager_1407fe5a0(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba2a0));
}
GB_HOOK(0x1407fe5a0, gt::adventure::UpdateJJManager_1407fe5a0)

// 0x1407fe5e0: manager of UpdateEv()::{lambda(unsigned, unsigned)#2}.
bool UpdateJJ2Manager_1407fe5e0(void* dest, const void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(void, 0x140cba290));
}
GB_HOOK(0x1407fe5e0, gt::adventure::UpdateJJ2Manager_1407fe5e0)

// 0x1407fe620: read the u32 assembled from bytes +0x1150..+0x1153 of
// (o->+0x1200 ? o->+0x1200 : o), o = **functor.
std::uint32_t PackedWordGet_1407fe620(void* const* functor) {
    char* o = GB_FIELD(char*, Owner(functor), 0);
    char* t = GB_FIELD(char*, o, 0x1200);
    if (t == nullptr) t = o;
    std::uint32_t b1 = GB_FIELD(std::uint8_t, t, 0x1151);
    std::uint32_t b2 = GB_FIELD(std::uint8_t, t, 0x1152);
    std::uint32_t b0 = GB_FIELD(std::uint8_t, t, 0x1150);
    std::uint32_t b3 = GB_FIELD(std::uint8_t, t, 0x1153);
    return (b3 << 24) | ((b1 << 8) | (b2 << 16) | b0);
}
GB_HOOK(0x1407fe620, gt::adventure::PackedWordGet_1407fe620)

// 0x1407fe660: store v at owner+0x178 and its bytes at +0x1150..+0x1153 of
// (o->+0x1200 ? o->+0x1200 : o), o = *owner (target re-read for every byte).
void PackedWordSet_1407fe660(void* const* functor, const std::uint32_t* vp) {
    std::uint32_t v = *vp;
    char* own = Owner(functor);
    GB_FIELD(std::uint32_t, own, 0x178) = v;
    char* o = GB_FIELD(char*, own, 0);
    char* t = GB_FIELD(char*, o, 0x1200);
    if (t == nullptr) t = o;
    GB_FIELD(std::uint8_t, t, 0x1150) = static_cast<std::uint8_t>(v);
    t = GB_FIELD(char*, o, 0x1200);
    if (t == nullptr) t = o;
    GB_FIELD(std::uint8_t, t, 0x1151) = static_cast<std::uint8_t>(v >> 8);
    t = GB_FIELD(char*, o, 0x1200);
    if (t == nullptr) t = o;
    GB_FIELD(std::uint8_t, t, 0x1152) = static_cast<std::uint8_t>(v >> 16);
    t = GB_FIELD(char*, o, 0x1200);
    if (t == nullptr) t = o;
    GB_FIELD(std::uint8_t, t, 0x1153) = static_cast<std::uint8_t>(v >> 24);
}
GB_HOOK(0x1407fe660, gt::adventure::PackedWordSet_1407fe660)

// 0x1407fe6d0: replace *fn by a heap lambda {owner, std::function copy of *fn}
// (manager read from 0x140cba688 = 0x140806950, invoker 0x1408061f0).
void WrapFunction_1407fe6d0(void* owner, FnRaw* fn) {
    FnRaw tmp1{};
    Manager m = fn->manager;
    if (m != nullptr) {
        m(&tmp1, fn, 2);
        tmp1.manager = fn->manager;
        tmp1.invoker = fn->invoker;
        m = fn->manager;
    }
    struct {
        void* owner;
        FnRaw f;
    } lam;
    lam.owner = owner;
    lam.f = FnRaw{};
    void* inv = nullptr;
    try {
        if (m != nullptr) {
            m(&lam.f, &tmp1, 2);
            inv = tmp1.invoker;
            m = tmp1.manager;
            lam.f.manager = m;
            lam.f.invoker = inv;
        }
    } catch (...) {
        if (tmp1.manager != nullptr) tmp1.manager(&tmp1, &tmp1, 3);
        throw;
    }
    char* node;
    try {
        node = static_cast<char*>(sub_140af2030(0x28));
    } catch (...) {
        if (m != nullptr) m(&lam.f, &lam.f, 3);
        if (tmp1.manager != nullptr) tmp1.manager(&tmp1, &tmp1, 3);
        throw;
    }
    GB_FIELD(void*, node, 0x18) = nullptr;
    GB_FIELD(void*, node, 0x20) = inv;
    GB_FIELD(void*, node, 0x00) = lam.owner;
    GB_FIELD(std::uint64_t, node, 0x08) = 0;
    GB_FIELD(std::uint64_t, node, 0x10) = 0;
    if (m != nullptr) {
        GB_FIELD(Manager, node, 0x18) = m;
        lam.f.manager = nullptr;
        lam.f.invoker = nullptr;
        GB_FIELD(std::uint64_t, node, 0x08) = lam.f.data[0];
        GB_FIELD(std::uint64_t, node, 0x10) = lam.f.data[1];
    }
    FnRaw tmp2;
    tmp2.data[0] = 0;
    tmp2.data[1] = 0;
    tmp2.manager = nullptr;
    tmp2.data[0] = reinterpret_cast<std::uint64_t>(node);
    std::uint64_t old0 = fn->data[0];
    std::uint64_t old1 = fn->data[1];
    fn->data[0] = tmp2.data[0];
    fn->data[1] = tmp2.data[1];
    tmp2.data[0] = old0;
    tmp2.data[1] = old1;
    Manager old_m = fn->manager;
    void* old_i = fn->invoker;
    tmp2.manager = old_m;
    tmp2.invoker = old_i;
    fn->manager = GB_G(Manager, 0x140cba688);
    fn->invoker = reinterpret_cast<void*>(&sub_1408061f0);
    if (old_m != nullptr) {
        try {
            old_m(&tmp2, &tmp2, 3);
        } catch (...) {
            if (lam.f.manager != nullptr) lam.f.manager(&lam.f, &lam.f, 3);
            if (tmp1.manager != nullptr) tmp1.manager(&tmp1, &tmp1, 3);
            throw;
        }
        try {
            if (lam.f.manager != nullptr) lam.f.manager(&lam.f, &lam.f, 3);
        } catch (...) {
            if (tmp1.manager != nullptr) tmp1.manager(&tmp1, &tmp1, 3);
            throw;
        }
    }
    if (tmp1.manager != nullptr) tmp1.manager(&tmp1, &tmp1, 3);
}
GB_HOOK(0x1407fe6d0, gt::adventure::WrapFunction_1407fe6d0)

// ---- NativePetBattleOwners::BindEffectsEv() heap lambda managers -------------

// 0x1407fe910: manager of BindEffectsEv()::{lambda(unsigned, int, unsigned x5, int)#1} (0x18 bytes).
bool BindEffectsManager18_1407fe910(void* dest, const void* src, int op) {
    return HeapManager(dest, src, op, GB_GP(void, 0x140cba4b0), 0x18);
}
GB_HOOK(0x1407fe910, gt::adventure::BindEffectsManager18_1407fe910)

// 0x1407fe9a0: manager of BindEffectsEv()::{lambda(unsigned, int, const array<float,2>&, ...)#1} (0x20 bytes).
bool BindEffectsManager20_1407fe9a0(void* dest, const void* src, int op) {
    return HeapManager(dest, src, op, GB_GP(void, 0x140cba470), 0x20);
}
GB_HOOK(0x1407fe9a0, gt::adventure::BindEffectsManager20_1407fe9a0)

// 0x1407fea30: manager of BindEffectsEv()::{lambda(const ClientPetBattleActionExtended&)#1}
// (0x50 bytes; typeinfo pointer read from 0x140d07940).
bool BindEffectsManager50_1407fea30(void* dest, const void* src, int op) {
    if (op == 0) {
        *static_cast<void**>(dest) = GB_G(void*, 0x140d07940);
        return false;
    }
    return HeapManager(dest, src, op, nullptr, 0x50);
}
GB_HOOK(0x1407fea30, gt::adventure::BindEffectsManager50_1407fea30)

// 0x1407feae0: std::array<unsigned char, 0x1500>::at(i) read.
std::uint8_t ByteArrayGet_1407feae0(void* const* functor, const std::uint32_t* ip) {
    std::uint64_t i = *ip;
    std::uint8_t* a = static_cast<std::uint8_t*>(*functor);
    if (i > 0x14ff) sub_140b99ad0(GB_GP(const char, 0x140cb8840), i, static_cast<std::uint64_t>(0x1500));
    return a[i];
}
GB_HOOK(0x1407feae0, gt::adventure::ByteArrayGet_1407feae0)

// 0x1407feb10: std::array<unsigned char, 0x1500>::at(i) = v.
void ByteArraySet_1407feb10(void* const* functor, const std::uint32_t* ip, const std::uint8_t* vp) {
    std::uint64_t i = *ip;
    std::uint8_t v = *vp;
    std::uint8_t* a = static_cast<std::uint8_t*>(*functor);
    if (i > 0x14ff) sub_140b99ad0(GB_GP(const char, 0x140cb8840), i, static_cast<std::uint64_t>(0x1500));
    a[i] = v;
}
GB_HOOK(0x1407feb10, gt::adventure::ByteArraySet_1407feb10)

// 0x1407feb50: std::map<unsigned, unsigned char>::_M_emplace_hint_unique(
// hint, piecewise_construct, tuple<const unsigned&>, tuple<>).
char* MapU32U8EmplaceHint_1407feb50(char* tree, char* hint, const std::uint32_t* const* key_tuple) {
    char* node = static_cast<char*>(sub_140af2030(0x28));
    char* header = tree + 8;
    std::uint32_t k = **key_tuple;
    GB_FIELD(std::uint8_t, node, 0x24) = 0;
    GB_FIELD(std::uint32_t, node, 0x20) = k;
    auto key = [](char* n) { return GB_FIELD(std::uint32_t, n, 0x20); };
    char* root = GB_FIELD(char*, tree, 0x10);
    char*& leftmost = GB_FIELD(char*, tree, 0x18);
    char*& rightmost = GB_FIELD(char*, tree, 0x20);
    std::uint64_t& count = GB_FIELD(std::uint64_t, tree, 0x28);

    char* x = nullptr;  // pos.first
    char* p = nullptr;  // pos.second
    auto unique_pos = [&]() {
        char* cx = GB_FIELD(char*, tree, 0x10);
        char* y = header;
        bool comp = true;
        while (cx != nullptr) {
            y = cx;
            comp = k < key(cx);
            cx = comp ? GB_FIELD(char*, cx, 0x10) : GB_FIELD(char*, cx, 0x18);
        }
        char* j = y;
        if (comp) {
            if (j == leftmost) {
                x = nullptr;
                p = y;
                return;
            }
            j = static_cast<char*>(sub_140aec1b0(j));
        }
        if (key(j) < k) {
            x = nullptr;
            p = y;
            return;
        }
        x = j;
        p = nullptr;
    };
    (void)root;

    if (hint == header) {
        if (count != 0 && key(rightmost) < k) {
            x = nullptr;
            p = rightmost;
        } else {
            unique_pos();
        }
    } else if (k < key(hint)) {
        if (hint == leftmost) {
            x = leftmost;
            p = leftmost;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(hint));
            if (key(before) < k) {
                if (GB_FIELD(char*, before, 0x18) == nullptr) {
                    x = nullptr;
                    p = before;
                } else {
                    x = hint;
                    p = hint;
                }
            } else {
                unique_pos();
            }
        }
    } else if (key(hint) < k) {
        if (hint == rightmost) {
            x = nullptr;
            p = rightmost;
        } else {
            char* after = static_cast<char*>(sub_140aec260(hint));
            if (k < key(after)) {
                if (GB_FIELD(char*, hint, 0x18) == nullptr) {
                    x = nullptr;
                    p = hint;
                } else {
                    x = after;
                    p = after;
                }
            } else {
                unique_pos();
            }
        }
    } else {
        x = hint;
        p = nullptr;
    }

    if (p != nullptr) {
        bool left = x != nullptr || p == header || k < key(p);
        sub_140aecde0(left, node, p, header);
        ++count;
        return node;
    }
    sub_140af1ff0(node, 0x28);
    return x;
}
GB_HOOK(0x1407feb50, gt::adventure::MapU32U8EmplaceHint_1407feb50)

// 0x1407fee80: NetAvatar construction field read (u32 at base+offset, offset <= 0x14fc).
std::uint32_t NetAvatarFieldGet_1407fee80(void* const* functor, const std::uint32_t* offp) {
    std::uint32_t off = *offp;
    char* base = Owner(functor);
    if (off > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140cb8874));  // "NetAvatar construction field"
    return GB_FIELD(std::uint32_t, base, off);
}
GB_HOOK(0x1407fee80, gt::adventure::NetAvatarFieldGet_1407fee80)

// 0x1407feef0: pet battle string slot of the current battle storage.
char* PetBattleString_1407feef0(void* const* functor, const std::uint32_t* offp) {
    std::uint32_t off = *offp;
    char* o = Owner(functor);
    std::uint64_t storage = GB_FIELD(std::uint64_t, o, 0x1350);
    if (storage == 0) ThrowLogicError(GB_GP(const char, 0x140cb8898));  // "...outside a battle service"
    if (off <= 0x13) ThrowOutOfRange(GB_GP(const char, 0x140cb88cd));    // "pet battle string offset"
    char* header = o + 0x1488;
    char* n = GB_FIELD(char*, o, 0x1490);
    if (n == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140cb88e8));  // "...not constructed by the native owners"
    char* y = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (GB_FIELD(std::uint64_t, n, 0x20) < storage) {
            n = r;
        } else {
            y = n;
            n = l;
        }
    }
    if (header == y || storage < GB_FIELD(std::uint64_t, y, 0x20))
        ThrowOutOfRange(GB_GP(const char, 0x140cb88e8));
    bool high = off > 0x16d7;
    std::uint32_t rel = off - 0x14 - (off >= 0x16d8 ? 0x16c4u : 0u);
    char* base = GB_FIELD(char*, y, 0x28);
    std::uint64_t adj = high ? 0 : 0xfffffffffffffe20ull;
    if (rel == 0x26c) return base + adj + 0x230;
    if (rel > 0x26c) {
        if (rel == 0x16bc) return base + adj + 0x250;
        ThrowOutOfRange(GB_GP(const char, 0x140cb88cd));
    }
    if (rel == 0) return base + adj + 0x1f0;
    if (rel == 0xc) return base + adj + 0x210;
    ThrowOutOfRange(GB_GP(const char, 0x140cb88cd));
}
GB_HOOK(0x1407feef0, gt::adventure::PetBattleString_1407feef0)

// ---- NativePetBattleRenderer ------------------------------------------------

// 0x1407ff0f0: UpdateFromNetAvatar(...)::{lambda()#1}: call 0x1407f3c10 on the
// captured object, then the captured std::function<void()> when set.
std::uint64_t UpdateFromNetAvatarLambda_1407ff0f0(void* const* functor) {
    char* c = Owner(functor);
    std::uint64_t r = sub_1407f3c10(GB_FIELD(void*, c, 0));
    if (GB_FIELD(void*, c, 0x18) != nullptr) return GB_FIELD(FnU64, c, 0x20)(c + 8);
    return r;
}
GB_HOOK(0x1407ff0f0, gt::adventure::UpdateFromNetAvatarLambda_1407ff0f0)

// 0x1407ff130: manager of UpdateFromNetAvatar(...)::{lambda()#1}
// (heap, 0x28 bytes: captured pointer + std::function<void()>).
bool UpdateFromNetAvatarManager_1407ff130(void* dest, const void* src, int op) {
    if (op == 0) {
        *static_cast<void**>(dest) = GB_GP(void, 0x140cba610);
    } else if (op == 1) {
        *static_cast<void**>(dest) = *static_cast<void* const*>(src);
    } else if (op == 2) {
        char* s = *static_cast<char* const*>(src);
        char* p = static_cast<char*>(sub_140af2030(0x28));
        GB_FIELD(void*, p, 0) = GB_FIELD(void*, s, 0);
        try {
            sub_140239b00(p + 8, s + 8);
        } catch (...) {
            sub_140af1ff0(p, 0x28);
            throw;
        }
        *static_cast<char**>(dest) = p;
    } else if (op == 3) {
        char* p = *static_cast<char**>(dest);
        if (p != nullptr) {
            Manager m = GB_FIELD(Manager, p, 0x18);
            if (m != nullptr) m(p + 8, p + 8, 3);
            sub_140af1ff0(p, 0x28);
        }
    }
    return false;
}
GB_HOOK(0x1407ff130, gt::adventure::UpdateFromNetAvatarManager_1407ff130)

// 0x1407ff210: GetLocalPlayer for GameLogic token 0x1000000: local avatar key
// (world +0x188) + 1 when it is present in the world's avatar map, else 0.
std::int32_t GetLocalPlayer_1407ff210(void* const* functor, const std::uint32_t* token) {
    char* fn = Owner(functor);
    if (*token != 0x1000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8928));
    char* w = TryLiveWorld(fn);
    if (w == nullptr) return 0;
    char* n = GB_FIELD(char*, w, 0x150);
    if (n == nullptr) return 0;
    char* header = w + 0x148;
    std::int32_t key = GB_FIELD(std::int32_t, w, 0x188);
    char* y = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (GB_FIELD(std::int32_t, n, 0x20) < key) {
            n = r;
        } else {
            y = n;
            n = l;
        }
    }
    if (header == y) return 0;
    if (key < GB_FIELD(std::int32_t, y, 0x20)) return 0;
    return key + 1;
}
GB_HOOK(0x1407ff210, gt::adventure::GetLocalPlayer_1407ff210)

// 0x1407ff2f0: GameLogic map<unsigned, unsigned char> at owner+0x13d8: [key] = v;
// key 0x120 additionally fires the std::function<void(unsigned char)> at +0x2c0.
void GameLogicByteSet_1407ff2f0(void* const* functor, const std::uint32_t* token,
                                const std::uint32_t* keyp, const std::uint8_t* vp) {
    std::uint8_t v = *vp;
    std::uint32_t key = *keyp;
    if (*token != 0x1000000) ThrowRuntimeError(GB_GP(const char, 0x140cb895b));
    char* o = Owner(functor);
    char* header = o + 0x13e0;
    char* n = GB_FIELD(char*, o, 0x13e8);
    char* y = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (GB_FIELD(std::uint32_t, n, 0x20) < key) {
            n = r;
        } else {
            y = n;
            n = l;
        }
    }
    if (header == y || key < GB_FIELD(std::uint32_t, y, 0x20)) {
        const std::uint32_t* kp = &key;
        y = sub_1407feb50(o + 0x13d8, y, &kp);
    }
    GB_FIELD(std::uint8_t, y, 0x24) = v;
    if (key != 0x120) return;
    char* o2 = Owner(functor);
    if (GB_FIELD(void*, o2, 0x2d0) == nullptr) return;
    std::uint8_t arg = v;
    GB_FIELD(FnVoidB, o2, 0x2d8)(o2 + 0x2c0, &arg);
}
GB_HOOK(0x1407ff2f0, gt::adventure::GameLogicByteSet_1407ff2f0)

// 0x1407ff430: WorldRenderer map<unsigned, unsigned char> at owner+0x1378: [key] = v.
void WorldRendererByteSet_1407ff430(void* const* functor, const std::uint32_t* token,
                                    const std::uint32_t* keyp, const std::uint8_t* vp) {
    std::uint32_t key = *keyp;
    std::uint8_t v = *vp;
    char* o = Owner(functor);
    if (*token != 0x2000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8978));
    char* header = o + 0x1380;
    char* n = GB_FIELD(char*, o, 0x1388);
    char* y = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (GB_FIELD(std::uint32_t, n, 0x20) < key) {
            n = r;
        } else {
            y = n;
            n = l;
        }
    }
    if (header == y || key < GB_FIELD(std::uint32_t, y, 0x20)) {
        const std::uint32_t* kp = &key;
        y = sub_1407feb50(o + 0x1378, y, &kp);
    }
    GB_FIELD(std::uint8_t, y, 0x24) = v;
}
GB_HOOK(0x1407ff430, gt::adventure::WorldRendererByteSet_1407ff430)

// 0x1407ff520: WorldRenderer word -> token (0x70 -> 0x2100000, 4 -> 0x2200000).
std::uint32_t WorldRendererWord_1407ff520(const void*, const std::uint32_t* token, const std::uint32_t* wordp) {
    std::uint32_t word = *wordp;
    if (*token != 0x2000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8978));
    if (word == 0x70) return 0x2100000;
    if (word == 4) return 0x2200000;
    ThrowOutOfRange(GB_GP(const char, 0x140cb8997));  // "pet battle WorldRenderer word"
}
GB_HOOK(0x1407ff520, gt::adventure::WorldRendererWord_1407ff520)

// 0x1407ff5e0: World token 0x2200000 -> live world.
char* WorldFromToken_1407ff5e0(void* const* functor, const std::uint32_t* token) {
    char* fn = Owner(functor);
    if (*token != 0x2200000) ThrowRuntimeError(GB_GP(const char, 0x140cb89b5));
    char* w = TryLiveWorld(fn);
    if (w == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
    return w;
}
GB_HOOK(0x1407ff5e0, gt::adventure::WorldFromToken_1407ff5e0)

// 0x1407ff680: WorldRenderer token 0x2000000 -> owner+0x1358.
char* WorldRendererFromToken_1407ff680(void* const* functor, const std::uint32_t* token) {
    char* o = Owner(functor);
    if (*token != 0x2000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8978));
    return o + 0x1358;
}
GB_HOOK(0x1407ff680, gt::adventure::WorldRendererFromToken_1407ff680)

// 0x1407ff6f0: tile token (0x6000000 + 96*i) -> tile centre in pixels
// (x * 32 + 16, y * 32 + 16), packed as two floats in rax.
std::uint64_t TileCenter_1407ff6f0(void* const* functor, const std::uint32_t* tokenp) {
    char* fn = Owner(functor);
    std::uint32_t token = *tokenp;
    char* w = TryLiveWorld(fn);
    if (w == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
    if (token <= 0x5ffffff) ThrowOutOfRange(GB_GP(const char, 0x140cb8a00));
    std::uint32_t t = token - 0x6000000;
    if (t % 96u != 0) ThrowOutOfRange(GB_GP(const char, 0x140cb8a00));
    std::uint64_t idx = t / 96u;
    char* begin = GB_FIELD(char*, w, 0x68);
    char* end = GB_FIELD(char*, w, 0x70);
    std::uint64_t count = static_cast<std::uint64_t>((end - begin) / 0xf8);
    if (idx >= count) ThrowOutOfRange(GB_GP(const char, 0x140cb8a16));
    std::uint16_t pos = GB_FIELD(std::uint16_t, begin, idx * 0xf8);
    float x = static_cast<float>(static_cast<std::int32_t>(pos & 0xff));
    float y = static_cast<float>(static_cast<std::int32_t>(pos >> 8));
    x = x * 32.0f;
    y = y * 32.0f;
    return PackFloats(x + 16.0f, y + 16.0f);
}
GB_HOOK(0x1407ff6f0, gt::adventure::TileCenter_1407ff6f0)

// 0x1407ff860: GameLogic token 0x1000000 -> World token 0x5000000 (needs live world).
std::uint32_t GameLogicWorldToken_1407ff860(void* const* functor, const std::uint32_t* token) {
    char* fn = Owner(functor);
    if (*token != 0x1000000) ThrowRuntimeError(GB_GP(const char, 0x140cb895b));
    if (TryLiveWorld(fn) == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
    return 0x5000000;
}
GB_HOOK(0x1407ff860, gt::adventure::GameLogicWorldToken_1407ff860)

// 0x1407ff900: TileMap word (token 0x5000000): 0x10 -> 0x6000000, 4 -> world +0x38.
std::uint32_t TileMapWord_1407ff900(void* const* functor, const std::uint32_t* token, const std::uint32_t* wordp) {
    std::uint32_t word = *wordp;
    if (*token != 0x5000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8a2c));
    if (word == 4) {
        char* w = TryLiveWorld(Owner(functor));
        if (w == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
        return GB_FIELD(std::uint32_t, w, 0x38);
    }
    if (word == 0x10) return 0x6000000;
    ThrowOutOfRange(GB_GP(const char, 0x140cb8a45));  // "pet battle TileMap word"
}
GB_HOOK(0x1407ff900, gt::adventure::TileMapWord_1407ff900)

// 0x1407ffa00: tile token -> tile origin in pixels (x * 32, y * 32), two floats in rax.
std::uint64_t TileOrigin_1407ffa00(void* const* functor, const std::uint32_t* tokenp) {
    char* fn = Owner(functor);
    std::uint32_t token = *tokenp;
    char* w = TryLiveWorld(fn);
    if (w == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
    if (token <= 0x5ffffff) ThrowOutOfRange(GB_GP(const char, 0x140cb8a00));
    std::uint32_t t = token - 0x6000000;
    if (t % 96u != 0) ThrowOutOfRange(GB_GP(const char, 0x140cb8a00));
    std::uint64_t idx = t / 96u;
    {
        char* begin = GB_FIELD(char*, w, 0x68);
        std::uint64_t count = static_cast<std::uint64_t>((GB_FIELD(char*, w, 0x70) - begin) / 0xf8);
        if (idx >= count) ThrowOutOfRange(GB_GP(const char, 0x140cb8a16));
    }
    char* w2 = TryLiveWorld(Owner(functor));
    if (w2 == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
    char* begin = GB_FIELD(char*, w2, 0x68);
    std::uint64_t count = static_cast<std::uint64_t>((GB_FIELD(char*, w2, 0x70) - begin) / 0xf8);
    if (idx >= count) ThrowOutOfRange(GB_GP(const char, 0x140cb8a16));
    std::uint16_t pos = GB_FIELD(std::uint16_t, begin, idx * 0xf8);
    float x = static_cast<float>(static_cast<std::int32_t>(pos & 0xff));
    float y = static_cast<float>(static_cast<std::int32_t>(pos >> 8));
    return PackFloats(x * 32.0f, y * 32.0f);
}
GB_HOOK(0x1407ffa00, gt::adventure::TileOrigin_1407ffa00)

// 0x1407ffbf0: NetAvatar word: avatar (token - 1) in the world's avatar map,
// offset 4/8/0xc/0x10 -> node +0x50/+0x54/+0x58/+0x5c.
std::uint32_t NetAvatarWord_1407ffbf0(void* const* functor, const std::int32_t* tokenp,
                                      const std::uint32_t* offp) {
    char* fn = Owner(functor);
    std::uint32_t off = *offp;
    std::int32_t token = *tokenp;
    char* w = TryLiveWorld(fn);
    if (w == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb89d0));
    char* n = GB_FIELD(char*, w, 0x150);
    if (n == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb8a60));
    char* header = w + 0x148;
    std::int32_t key = token - 1;
    char* y = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (key <= GB_FIELD(std::int32_t, n, 0x20)) {
            y = n;
            n = l;
        } else {
            n = r;
        }
    }
    if (header == y || GB_FIELD(std::int32_t, y, 0x20) > key)
        ThrowRuntimeError(GB_GP(const char, 0x140cb8a60));  // "...unknown avatar"
    switch (off) {
        case 0xc: return GB_FIELD(std::uint32_t, y, 0x58);
        case 0x10: return GB_FIELD(std::uint32_t, y, 0x5c);
        case 4: return GB_FIELD(std::uint32_t, y, 0x50);
        case 8: return GB_FIELD(std::uint32_t, y, 0x54);
        default: break;
    }
    ThrowOutOfRange(GB_GP(const char, 0x140cb8a90));  // "pet battle NetAvatar word offset"
}
GB_HOOK(0x1407ffbf0, gt::adventure::NetAvatarWord_1407ffbf0)

// 0x1407ffd60: map<unsigned, unsigned> at owner+0x13a8 (token 0x2100000): [key] = v,
// then fire the std::function<void(unsigned, unsigned)> at +0x2e0 when set.
void TokenWordSet_1407ffd60(void* const* functor, const std::uint32_t* token, const std::uint32_t* keyp,
                            const std::uint32_t* vp) {
    std::uint32_t key = *keyp;
    std::uint32_t v = *vp;
    if (*token != 0x2100000) ThrowRuntimeError(GB_GP(const char, 0x140cb8ab1));
    char* o = Owner(functor);
    char* header = o + 0x13b0;
    char* n = GB_FIELD(char*, o, 0x13b8);
    char* y = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (GB_FIELD(std::uint32_t, n, 0x20) < key) {
            n = r;
        } else {
            y = n;
            n = l;
        }
    }
    if (header == y || key < GB_FIELD(std::uint32_t, y, 0x20)) {
        const std::uint32_t* kp = &key;
        y = sub_140243b20(o + 0x13a8, y, &kp);
        o = Owner(functor);
    }
    GB_FIELD(std::uint32_t, y, 0x24) = v;
    if (GB_FIELD(void*, o, 0x2f0) == nullptr) return;
    std::uint32_t a = key;
    std::uint32_t b = v;
    GB_FIELD(FnVoidUU, o, 0x2f8)(o + 0x2e0, &a, &b);
}
GB_HOOK(0x1407ffd60, gt::adventure::TokenWordSet_1407ffd60)

}  // namespace gt::adventure
