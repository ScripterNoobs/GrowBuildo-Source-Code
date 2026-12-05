// Batch gt-0182 (index 181): gt-app functions 0x140276e40..0x140278f40.
//
// Every function here is a lambda body or std::function _M_invoke thunk from the
// native world view / actor glue (first parameter = const _Any_data&, captures are
// stored inline or behind one pointer).  Translated from the disassembly
// (out/cache/text.dis); Hex-Rays dropped float arguments passed by reference,
// stack arguments and several tail calls in this range.
//
// Recurring pieces:
//   * std::function objects: _Any_data (16 bytes), manager at +0x10 (called with
//     (dest, src, 3) = __destroy_functor), invoker at +0x18;
//   * the "packet sender owner" sync used by 0x140277720..0x140277f10: copy
//     app(+0xe59c) to owner+0xa28, call the std::function at owner+0x720 and
//     store floats [0],[1],[6],[7] of its result at owner+0xa50 (shufps 0xe4);
//   * std::map<int, ...> lookups (lower_bound + "map::at") on the actor maps
//     at world+0x148 and ctx+0x1b18 (value pointer at node+0x28);
//   * the raw-actor key: unaligned u32 at actor+0x111c of
//     (*(av+0x1200) ?: av) where av = *(value+0x1470);
//   * tiles: std::vector of 0xf8-byte tiles at world+0x68
//     (0xef7bdef7bdef7bdf = 31^-1 mod 2^64).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                           // __cxa_allocate_exception
void sub_140af2410(void* ex);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                   // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                    // ~logic_error
void sub_140ac6080(void* self, const char* msg);                   // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                    // ~invalid_argument
[[noreturn]] void sub_140b99cb0();                                 // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* msg);                  // std::__throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);             // std::__throw_out_of_range_fmt
void* sub_140aec260(void* node);                                   // _Rb_tree_increment
void* sub_140ad2440(void* self, const void* other);                // basic_string::_M_assign
// atan2f / cosf / sinf import thunks (0x1409e14d0 / 0x1409e14f0 / 0x1409e1570), bound by
// asm label so GCC does not treat them as builtins (no sincosf fusion).
float gb_atan2f_thunk(float y, float x) __asm__("atan2f");
float gb_cosf_thunk(float x) __asm__("cosf");
float gb_sinf_thunk(float x) __asm__("sinf");

// game
void* sub_140008d50();                                             // app singleton
std::uint32_t sub_14073e870(void* p);                              // raw 32-bit value at p
void sub_14073e880(void* p, std::uint32_t bits);                   // store raw 32-bit value
float sub_1401911b0(float a, float b);                             // NaN-propagating float op
float sub_1401912c0(float a, float b);
void sub_140790f70(void* obj);
void sub_1407907d0(void* obj);
std::uint64_t sub_140281e30(void* any_data, void* arg);            // lambda invoker
bool sub_14027ec40(void*, const void*, int);                       // managers / invokers
bool sub_14024c560(void*, const void*, int);
bool sub_14024c7a0(void*, const void*, int);
bool sub_14024c520(void*, const void*, int);
bool sub_1402747d0(void*, const void*, int);
bool sub_140274810(void*, const void*, int);
bool sub_140274850(void*, const void*, int);
bool sub_140274880(void*, const void*, int);
std::uint64_t sub_14024e340(void*);
std::uint32_t sub_140254260(void*);
std::uint64_t sub_14024f540(void*);
std::uint64_t sub_1402747c0(void*);
std::uint64_t sub_140274800(void*);
std::uint64_t sub_140274840(void*);
std::uint64_t sub_1402785d0(void*);
void sub_140252400(void* vec, void* elem);                         // vector<64-byte>::_M_realloc_append
std::uint64_t sub_140305160(const char* fmt, ...);
std::uint64_t sub_14019caf0(void* self, void* arg);
std::uint64_t sub_14077abe0(void* self, std::int32_t a, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* p, void* q);
std::uint64_t sub_14077bdc0(void* self, std::int32_t a, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* p, void* fn, void* q);
std::uint64_t sub_1407a9c20(void* self, std::int32_t a, void* p, float f, std::int32_t b, void* q);
std::uint8_t sub_1407e3840(void* fns);
void sub_1405cb520(void* out, void* self, void* rect, void* a, std::uint32_t b, std::uint32_t c,
                   std::uint32_t d, float f, std::uint32_t e, std::uint32_t g);
void sub_140248dd0(void* node);
void sub_140248f80(void* node);
void* sub_14024a4d0(void* map, void* hint, void* key_ref);
void* sub_140250bb0(void* map, void* hint, void* key_ref);
std::uint64_t sub_140792d50(void* a, void* b, void* fn);
}

namespace gt::world {
namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}
inline char* At(void* base, std::uintptr_t off) { return reinterpret_cast<char*>(base) + off; }

inline float BitsF(std::uint32_t b) { return __builtin_bit_cast(float, b); }
inline std::uint32_t FBits(float f) { return __builtin_bit_cast(std::uint32_t, f); }

using Manager = bool (*)(void*, const void*, int);

// A std::function / functor object living on the stack of the original.
struct LocalFn {
    void* d0;
    void* d1;
    Manager mgr;
    void* inv;
    ~LocalFn() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(LocalFn) == 0x20);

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

// std::map<int, ...>: lower_bound from the header; root at header+8, left +0x10,
// right +0x18, key (int) +0x20.
inline char* MapLowerBound(char* header, std::int32_t key) {
    char* res = header;
    char* n = F<char*>(header, 0x8);
    while (n != nullptr) {
        if (key > F<std::int32_t>(n, 0x20)) {
            n = F<char*>(n, 0x18);
        } else {
            res = n;
            n = F<char*>(n, 0x10);
        }
    }
    return res;
}
inline bool MapFound(char* header, char* node, std::int32_t key) {
    return node != header && !(key < F<std::int32_t>(node, 0x20));
}

// Unaligned raw-actor key at +0x111c of the actor's raw object.
inline std::uint32_t RawActorKey(char* value) {
    char* av = F<char*>(value, 0x1470);
    char* raw = F<char*>(av, 0x1200);
    if (raw == nullptr) raw = av;
    std::uint32_t k;
    std::memcpy(&k, raw + 0x111c, 4);
    return k;
}

// Find the actor-map node (ctx+0x1b18) whose raw key equals id; null at end.
inline char* FindActorByRawKey(char* ctx, std::uint32_t id) {
    char* header = ctx + 0x1b18;
    char* node = F<char*>(ctx, 0x1b28);
    while (node != header) {
        char* value = F<char*>(node, 0x28);
        if (RawActorKey(value) == id) return node;
        node = static_cast<char*>(sub_140aec260(node));
    }
    return nullptr;
}

// owner+0xa28 <- app+0xe59c; owner+0xa50 <- floats [0],[1],[6],[7] of the
// std::function at owner+0x720.
inline std::uint32_t* SyncSenderOwner(char* owner) {
    F<std::uint32_t>(owner, 0xa28) = F<std::uint32_t>(sub_140008d50(), 0xe59c);
    if (F<void*>(owner, 0x730) == nullptr) sub_140b99cb0();
    auto* r = F<std::uint32_t* (*)(void*)>(owner, 0x738)(At(owner, 0x720));
    std::uint32_t v0 = r[0], v1 = r[1], v6 = r[6], v7 = r[7];
    F<std::uint32_t>(owner, 0xa50) = v0;
    F<std::uint32_t>(owner, 0xa54) = v1;
    F<std::uint32_t>(owner, 0xa58) = v6;
    F<std::uint32_t>(owner, 0xa5c) = v7;
    return r;
}

// a - w*0.5 with the original's explicit NaN handling (0x140276ef0 pattern).
// quiet_self: a quiet-NaN w is passed itself to sub_1401911b0 (else 0x7fc00000).
float HalfSpan(std::uint32_t w, char* pa, bool quiet_self) {
    float h;
    if ((~w & 0x7f800000u) == 0 && (w & 0x7fffffu) != 0) {
        if ((w & 0x400000u) != 0) {
            std::uint32_t a = sub_14073e870(pa);
            return sub_1401911b0(BitsF(a), quiet_self ? BitsF(w) : BitsF(0x7fc00000u));
        }
        w |= 0x400000u;
        h = BitsF(w);
    } else {
        h = BitsF(w) * 0.5f;
        if (h != h) {
            std::uint32_t a = sub_14073e870(pa);
            return sub_1401911b0(BitsF(a), BitsF(0x7fc00000u));
        }
        w = FBits(h);
    }
    std::uint32_t a = sub_14073e870(pa);
    if ((~a & 0x7f800000u) == 0 && (a & 0x7fffffu) != 0) return sub_1401911b0(BitsF(a), h);
    if ((~w & 0x7f800000u) == 0 && (w & 0x7fffffu) != 0) return sub_1401911b0(BitsF(a), h);
    float r = BitsF(a) - h;
    if (r != r) r = BitsF(0x7fc00000u);
    return r;
}

inline std::uint64_t TileCount(char* begin, char* end) {
    return static_cast<std::uint64_t>((end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
}

}  // namespace

// 0x140276e40: deadly-contact forwarder.  capture -> {std::function*, actor, world}.
std::uint32_t DeadlyContactForward_6e40(void** any, char* out, char* tile) {
    void** cap = static_cast<void**>(*any);
    char* fn = static_cast<char*>(cap[0]);
    if (F<void*>(fn, 0x10) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140c0a9b8));
    char* tile_local = tile;
    std::int64_t diff = tile - F<char*>(cap[2], 0x68);
    std::int32_t index = static_cast<std::int32_t>(static_cast<std::uint64_t>(diff >> 3) * 0xef7bdef7bdef7bdfull);
    F<void (*)(void*, void*, char**, std::int32_t*)>(fn, 0x18)(fn, cap[1], &tile_local, &index);
    std::uint32_t v = F<std::uint32_t>(cap[1], 0x2e8);
    F<std::uint32_t>(out, 0x100) = v;
    return v;
}

// 0x140276ef0: Growga bump - resolve the local actor and update its retained
// raw actor state.  closure = {world, ctx}.
void GrowgaBump_6ef0(void** cl, char* key_obj, const float* px, const float* py) {
    char* world = static_cast<char*>(cl[0]);
    char* h1 = world + 0x148;
    std::int32_t key = F<std::int32_t>(key_obj, 8);
    char* n1 = MapLowerBound(h1, key);
    if (F<char*>(world, 0x150) == nullptr || !MapFound(h1, n1, key))
        sub_140b99a80(GB_GP(const char, 0x140c0a960));
    char* ctx = static_cast<char*>(cl[1]);
    char* h2 = ctx + 0x1b18;
    std::int32_t key2 = F<std::int32_t>(n1, 0x48);
    char* n2 = MapLowerBound(h2, key2);
    if (F<char*>(ctx, 0x1b20) == nullptr || !MapFound(h2, n2, key2))
        ThrowLogicError(GB_GP(const char, 0x140c0a9e8));
    char* actor = F<char*>(n2, 0x28);
    float fy = *py;
    float fx = *px;
    char* raw = F<char*>(actor, 0x12b8);
    if (raw == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0a9e8));
    F<std::int32_t>(ctx, 0x290) += 1;
    std::uint8_t had = F<std::uint8_t>(raw, 0x13b0);
    sub_140790f70(actor);
    LocalFn fn{n1 + 0x28, ctx, &sub_14027ec40, reinterpret_cast<void*>(&sub_140281e30)};
    float* extent = nullptr;

    bool count = false;
    if (sub_14073e870(raw + 0xf0) != 0) {
        if (had == 0 && F<std::uint8_t>(raw, 0x13b0) != 0) count = true;
    } else if (F<std::uint8_t>(raw, 0x13b0) != 0) {
        if (had == 0) count = true;
    } else if ((F<std::uint8_t>(raw, 0x12c) & 1) == 0) {
        sub_140281e30(&fn, raw);
        float x = BitsF(sub_14073e870(raw + 0xc)) * 0.5f;
        x = x + BitsF(sub_14073e870(raw + 0x4));
        float y = BitsF(sub_14073e870(raw + 0x10)) * 0.5f;
        y = y + BitsF(sub_14073e870(raw + 0x8));
        x = x - fx;
        y = y - fy;
        float ang = gb_atan2f_thunk(y, x);
        float c = gb_cosf_thunk(ang);
        float* e = extent;
        if (e == nullptr) e = GB_G(float*, 0x140d05110);
        float half = 0.5f * e[3];
        float dx = (e[0] - half) * c;
        std::uint32_t wx = sub_14073e870(raw + 0xc8);
        sub_14073e880(raw + 0xbc, FBits(0.5f * BitsF(wx) + dx));
        sub_14073e880(raw + 0xc4, FBits(BitsF(wx) + dx));
        float s = gb_sinf_thunk(ang);
        float dy = (e[0] - half) * s;
        std::uint32_t wy = sub_14073e870(raw + 0xd8);
        sub_14073e880(raw + 0xcc, FBits(0.5f * BitsF(wy) + dy));
        sub_14073e880(raw + 0xd4, FBits(BitsF(wy) + dy));
        F<std::uint8_t>(raw, 0xb8) = 0;
        F<std::uint8_t>(raw, 0x1054) = 3;
        if (sub_14073e870(raw + 0xf0) == 0) {
            std::uint32_t f = sub_14073e870(raw + 0xfc);
            sub_14073e880(raw + 0xfc, f | 0x20000u);
        }
        F<std::uint8_t>(raw, 0xb9) = 1;
        F<std::uint8_t>(raw, 0x108) = 0;
        F<std::uint8_t>(raw, 0xf8) = 0;
        F<std::uint8_t>(raw, 0x13b0) = 1;
        if (had == 0) count = true;
    }
    if (count) F<std::int32_t>(ctx, 0x294) += 1;

    sub_1407907d0(actor);
    char* rv = n1;  // node of the world actor map; value fields at +0xf8..
    std::uint32_t wx = sub_14073e870(raw + 0xc8);
    F<float>(rv, 0xf8) = HalfSpan(wx, raw + 0xbc, false);
    std::uint32_t wy = sub_14073e870(raw + 0xd8);
    F<float>(rv, 0xfc) = HalfSpan(wy, raw + 0xcc, true);
    F<std::uint8_t>(rv, 0x2f1) = F<std::uint8_t>(raw, 0xb8) != 0;
    F<std::uint8_t>(rv, 0x300) = F<std::uint8_t>(raw, 0xb9) != 0;
    F<std::uint8_t>(rv, 0x302) = F<std::uint8_t>(raw, 0x108) != 0;
    F<std::uint8_t>(rv, 0x301) = F<std::uint8_t>(raw, 0xf8) != 0;
    F<std::uint32_t>(rv, 0x2f4) = sub_14073e870(raw + 0xfc);
    F<std::uint8_t>(rv, 0x2f2) = F<std::uint8_t>(raw, 0x1054);
}

// 0x140277630: NPC spinner OnTouchedDeadly.  closure = {ctx, world}.
std::uint64_t NpcSpinnerTouchedDeadly_7630(void** cl, char* key_obj) {
    char* ctx = static_cast<char*>(cl[0]);
    char* world = static_cast<char*>(cl[1]);
    if (F<void*>(ctx, 0x1e8) == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0aa18));
    char* h = world + 0x148;
    F<std::int32_t>(ctx, 0x298) += 1;
    if (F<char*>(world, 0x150) == nullptr) sub_140b99a80(GB_GP(const char, 0x140c0a960));
    std::int32_t key = F<std::int32_t>(key_obj, 8);
    char* n = MapLowerBound(h, key);
    if (!MapFound(h, n, key)) sub_140b99a80(GB_GP(const char, 0x140c0a960));
    return F<std::uint64_t (*)(void*, void*)>(ctx, 0x1f0)(At(ctx, 0x1d8), n + 0x28);
}

// 0x140277720: packet sender owner sync with GameLogic owner check.
std::uint32_t* PacketSenderSync_7720(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    if (owner == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0aa48));
    return SyncSenderOwner(owner);
}

// 0x1402777d0
std::uint32_t PacketSenderSeq_77d0(void** cl) {
    char* owner = static_cast<char*>(cl[0]);
    LocalFn fn{owner, nullptr, &sub_14024c560, reinterpret_cast<void*>(&sub_14024e340)};
    SyncSenderOwner(owner);
    std::uint32_t v = F<std::uint32_t>(owner, 0xa2c);
    return v + 0x7c;
}

// 0x1402778a0: forward an int by reference to the captured std::function*.
std::uint64_t ForwardInt_78a0(void** cl, const std::uint32_t* a) {
    std::uint32_t v = *a;
    char* fn = static_cast<char*>(cl[0]);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, std::uint32_t*)>(fn, 0x18)(fn, &v);
}

// 0x1402778d0: count, then forward the arguments to the captured std::function*.
std::uint64_t CountForward_78d0(void** cl, std::uint64_t a, std::uint64_t b, std::uint64_t c) {
    F<std::int32_t>(cl[0], 0x10) += 1;
    char* fn = static_cast<char*>(cl[1]);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t)>(fn, 0x18)(fn, a, b, c);
}

// 0x140277900 / 0x1402779d0 / 0x140277b00 / 0x140277f10
char* PacketSenderState_7900(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    return owner + 0xa28;
}
char* PacketSenderState_79d0(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    return owner + 0xa28;
}
char* PacketSenderState_7b00(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    return owner + 0xa28;
}
char* PacketSenderState_7f10(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    return owner + 0xa28;
}

// 0x140277960
char* PacketSenderLogic_7960(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    return static_cast<char*>(cl[0]) + 0x1960;
}

// 0x140277a30: surface packet sender.
std::int32_t SurfacePacketSender_7a30(void** cl, const std::uint32_t* id) {
    void** a = static_cast<void**>(cl[0]);
    std::uint32_t v = *id;
    char* s = F<char*>(a[0], 0x12c8);
    if (s == nullptr || v != F<std::uint32_t>(a[1], 0xf4))
        ThrowLogicError(GB_GP(const char, 0x140c0a990));
    char* b = static_cast<char*>(cl[1]);
    if (F<void*>(b, 0x70) == nullptr) sub_140b99cb0();
    std::uint64_t x = F<std::uint64_t (*)(void*)>(b, 0x78)(b + 0x60);
    if (F<void*>(b, 0x90) == nullptr) sub_140b99cb0();
    std::int32_t y = F<std::int32_t (*)(void*, std::uint64_t*)>(b, 0x98)(b + 0x80, &x);
    if (F<void*>(b, 0x30) == nullptr) sub_140b99cb0();
    std::int32_t r = F<std::int32_t (*)(void*, std::int32_t*)>(b, 0x38)(b + 0x20, &y);
    return r - F<std::int32_t>(s, 4);
}

// 0x140277b60
std::uint64_t CountForwardQword_7b60(void** cl, std::uint64_t a, const std::uint64_t* b) {
    std::uint64_t v = *b;
    F<std::int32_t>(cl[0], 0x344) += 1;
    char* fn = static_cast<char*>(cl[1]);
    if (F<void*>(fn, 0x30) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, std::uint64_t, std::uint64_t*)>(fn, 0x38)(fn + 0x20, a, &v);
}

// 0x140277ba0
void* PacketSenderSecond_7ba0(void** cl) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    return cl[1];
}

// 0x140277c00: fade factor of a timed state (ms clock from the app singleton).
float TimedFade_7c00(void* /*any*/, char* st) {
    std::uint32_t t18 = F<std::uint32_t>(st, 0x18);
    LocalFn fn{nullptr, nullptr, &sub_14024c7a0, reinterpret_cast<void*>(&sub_140254260)};
    auto inv = [&fn]() -> std::uint32_t {
        if (fn.mgr == nullptr) sub_140b99cb0();
        return reinterpret_cast<std::uint32_t (*)(void*)>(fn.inv)(&fn);
    };
    float result;
    if (t18 != 0) {
        std::uint32_t now;
        if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0)
            now = F<std::uint32_t>(sub_140008d50(), 0x1cc);
        else
            now = F<std::uint32_t>(sub_140008d50(), 0x1d4);
        std::uint32_t lim = t18 + 3000;
        std::uint8_t fl = F<std::uint8_t>(st, 0xd);
        if (lim < now) {
            F<std::uint32_t>(st, 0x18) = 0;
            F<std::uint8_t>(st, 0xd) = fl & 0xfe;
            result = 1.0f;
        } else if ((fl & 1) == 0) {
            result = 0.995f;
        } else {
            std::uint32_t d = inv() - F<std::uint32_t>(st, 0x18);
            float x = static_cast<float>(static_cast<std::int64_t>(d)) / 1000.0f;
            if (x > 1.0f)
                result = 0.0f;
            else
                result = 1.0f - x;
        }
    } else {
        std::uint32_t t14 = F<std::uint32_t>(st, 0x14);
        if (t14 == 0) {
            result = 1.0f;
        } else {
            std::uint32_t s = FBits(static_cast<float>(static_cast<std::int64_t>(t14)));
            if ((~s & 0x7f800000u) == 0 && (s & 0x7fffffu) != 0) {
                if ((s & 0x400000u) == 0) s |= 0x400000u;
            } else {
                s = FBits(BitsF(s) + 630.0f);
            }
            std::uint32_t now;
            if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0)
                now = F<std::uint32_t>(sub_140008d50(), 0x1cc);
            else
                now = F<std::uint32_t>(sub_140008d50(), 0x1d4);
            float n = static_cast<float>(static_cast<std::int64_t>(now));
            if (n > BitsF(s)) {
                result = 1.0f;
            } else {
                std::uint32_t d1 = inv() - F<std::uint32_t>(st, 0x14);
                float a = static_cast<float>(static_cast<std::int64_t>(d1));
                std::uint32_t d2 = inv() - F<std::uint32_t>(st, 0x14);
                float b = static_cast<float>(static_cast<std::int64_t>(d2));
                result = sub_1401912c0(a / 630.0f, b / 630.0f);
            }
        }
    }
    return result;
}

// 0x140277e90
std::uint64_t PacketSenderForward_7e90(void** cl, void* a) {
    char* owner = F<char*>(cl[0], 0x1940);
    SyncSenderOwner(owner);
    char* fn = static_cast<char*>(cl[1]);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, void*)>(fn, 0x18)(fn, a);
}

// 0x140277f70 / 0x140277ff0: push_back of a 64-byte record into the vector at ctx+0x19e8.
namespace {
inline void PushRecord64(void** cl, const void* rec) {
    char* ctx = static_cast<char*>(cl[0]);
    alignas(16) unsigned char tmp[64];
    std::memcpy(tmp, rec, 64);
    char* end = F<char*>(ctx, 0x19f0);
    if (end != F<char*>(ctx, 0x19f8)) {
        std::memcpy(end, tmp, 64);
        F<char*>(ctx, 0x19f0) = end + 0x40;
        return;
    }
    sub_140252400(ctx + 0x19e8, tmp);
}
}  // namespace
void PushRecord64_7f70(void** cl, const void* rec) { PushRecord64(cl, rec); }
void PushRecord64_7ff0(void** cl, const void* rec) { PushRecord64(cl, rec); }

// 0x140278070 .. 0x1402780a0: log a C string.
std::uint64_t LogString_8070(void* /*any*/, const char* const* s) {
    return sub_140305160(GB_GP(const char, 0x140c0aa6c), *s);
}
std::uint64_t LogString_8080(void* /*any*/, const char* const* s) {
    return sub_140305160(GB_GP(const char, 0x140c0aa6c), *s);
}
std::uint64_t LogUnknownAction_8090(void* /*any*/, const char* const* s) {
    return sub_140305160(GB_GP(const char, 0x140c0aa6f), *s);
}
std::uint64_t LogString_80a0(void* /*any*/, const char* const* s) {
    return sub_140305160(GB_GP(const char, 0x140c0aa6c), *s);
}

// 0x1402780b0: fishing retained parent -> raw actor of the actor with that key.
void* FishingParentRaw_80b0(void** cl, const std::uint32_t* id) {
    std::uint32_t v = *id;
    char* n = FindActorByRawKey(static_cast<char*>(cl[0]), v);
    if (n == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0aa88));
    return F<void*>(F<char*>(n, 0x28), 0x12b8);
}

// 0x140278180: action parent -> raw actor + 0x2830.
char* ActionParent_8180(void*** cl, const std::uint32_t* id) {
    std::uint32_t v = *id;
    char* n = FindActorByRawKey(static_cast<char*>(*cl[0]), v);
    if (n == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0aab0));
    return F<char*>(F<char*>(n, 0x28), 0x12b8) + 0x2830;
}

// 0x140278260: world actor-map entry (+0x108) of the actor whose raw key + 0x1700
// equals tile_obj->(+0xe0)->(+0xf0); null if none.
char* ActorEntryForTile_8260(void** cl, char* obj) {
    char* ctx = static_cast<char*>(cl[0]);
    char* header = ctx + 0x1b18;
    char* node = F<char*>(header, 0x10);
    if (node == header) return nullptr;
    std::uint32_t want = F<std::uint32_t>(F<char*>(obj, 0xe0), 0xf0);
    for (;;) {
        if (RawActorKey(F<char*>(node, 0x28)) + 0x1700u == want) break;
        node = static_cast<char*>(sub_140aec260(node));
        if (node == header) return nullptr;
    }
    char* world = static_cast<char*>(cl[1]);
    char* h = world + 0x148;
    if (F<char*>(world, 0x150) == nullptr) sub_140b99a80(GB_GP(const char, 0x140c0a960));
    std::int32_t key = F<std::int32_t>(node, 0x20);
    char* n = MapLowerBound(h, key);
    if (!MapFound(h, n, key)) sub_140b99a80(GB_GP(const char, 0x140c0a960));
    return n + 0x108;
}

// 0x140278370 / 0x140278380
std::uint64_t Forward19caf0_8370(void** cl, void* a) { return sub_14019caf0(cl[0], a); }
std::uint64_t Forward19caf0_8380(void** cl, void* a) { return sub_14019caf0(cl[0], a); }

// 0x140278390: action particle spawn (layer +0x80).
std::uint64_t ActionSpawn_8390(void** cl, void* self, const std::int32_t* id, const float* f) {
    char* fn = static_cast<char*>(cl[0]);
    std::int32_t v = *id;
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    void* r = F<void* (*)(void*)>(fn, 0x18)(fn);
    return sub_14077abe0(self, v, f[0], f[1], f[2], f[3], f[4], 0, static_cast<char*>(cl[0]) + 0x80, r);
}

// 0x140278420: action particle spawn (layer +0xc0); action 0x61 uses the
// 0x14077bdc0 variant with a local functor capturing cl[1].
void ActionSpawn_8420(void** cl, void* self, const std::int32_t* id, const float* f) {
    char* fn = static_cast<char*>(cl[0]);
    std::int32_t v = *id;
    if (v != 0x61) {
        if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
        void* r = F<void* (*)(void*)>(fn, 0x18)(fn);
        sub_14077abe0(self, v, f[0], f[1], f[2], f[3], f[4], 0, static_cast<char*>(cl[0]) + 0xc0, r);
        return;
    }
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    void* r = F<void* (*)(void*)>(fn, 0x18)(fn);
    LocalFn local{cl[1], nullptr, &sub_14024c520, reinterpret_cast<void*>(&sub_14024f540)};
    sub_14077bdc0(self, 0x61, f[0], f[1], f[2], f[3], f[4], 0, static_cast<char*>(cl[0]) + 0xc0, &local, r);
}

// 0x1402785a0
std::uint64_t Forward7a9c20_85a0(void** cl, void* self, const std::int32_t* a, void* p,
                                 const float* fl, const std::int32_t* b) {
    return sub_1407a9c20(self, *a, p, *fl, *b, cl[0]);
}

// 0x1402785e0: run sub_1407e3840 with four local std::function objects.
namespace {
struct FourFns {
    LocalFn f[4];
};
}  // namespace
std::uint32_t RunWithFourFns_85e0() {
    FourFns fns{{
        {nullptr, nullptr, &sub_1402747d0, reinterpret_cast<void*>(&sub_1402747c0)},
        {nullptr, nullptr, &sub_140274810, reinterpret_cast<void*>(&sub_140274800)},
        {nullptr, nullptr, &sub_140274850, reinterpret_cast<void*>(&sub_140274840)},
        {nullptr, nullptr, &sub_140274880, reinterpret_cast<void*>(&sub_1402785d0)},
    }};
    std::uint8_t r = sub_1407e3840(&fns);
    return r;
}

// 0x140278720: forwarder to 0x1405cb520 with an in/out 16-byte rect.
std::uint64_t Forward5cb520_8720(void*** cl, void* rect, void* a, const std::uint8_t* b,
                                 const std::uint8_t* c, const std::uint32_t* d, const float* e,
                                 const std::uint8_t* g, const std::uint32_t* h) {
    alignas(16) unsigned char tmp[16];
    std::memcpy(tmp, rect, 16);
    std::uint64_t out;
    sub_1405cb520(&out, *cl[0], tmp, a, *b, *c, *d, *e, *g, *h);
    std::memcpy(rect, tmp, 16);
    return out;
}

// 0x1402787c0: rebuild the two actor caches from the world actor map.
// capture -> {p0 (map<int,...> at +0x70), p1 (map<int, 0x110-node> at +0), world}.
char* RebuildActorCaches_87c0(void*** cl) {
    void** s = cl[0];
    char* p0 = static_cast<char*>(s[0]);
    for (char* n = F<char*>(p0, 0x80); n != nullptr;) {
        sub_140248dd0(F<void*>(n, 0x18));
        char* left = F<char*>(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
    F<void*>(p0, 0x80) = nullptr;
    F<char*>(p0, 0x88) = p0 + 0x78;
    F<char*>(p0, 0x90) = p0 + 0x78;
    F<std::uint64_t>(p0, 0x98) = 0;

    char* p1 = static_cast<char*>(s[1]);
    for (char* n = F<char*>(p1, 0x10); n != nullptr;) {
        sub_140248f80(F<void*>(n, 0x18));
        char* left = F<char*>(n, 0x10);
        if (F<char*>(n, 0x58) != n + 0x68) sub_140af1ff0(F<char*>(n, 0x58), F<std::uint64_t>(n, 0x68) + 1);
        if (F<char*>(n, 0x30) != n + 0x40) sub_140af1ff0(F<char*>(n, 0x30), F<std::uint64_t>(n, 0x40) + 1);
        sub_140af1ff0(n, 0x110);
        n = left;
    }
    F<void*>(p1, 0x10) = nullptr;
    F<char*>(p1, 0x18) = p1 + 8;
    F<char*>(p1, 0x20) = p1 + 8;
    F<std::uint64_t>(p1, 0x28) = 0;

    char* world = static_cast<char*>(s[2]);
    char* wh = world + 0x148;
    for (char* it = F<char*>(world, 0x158); it != wh;
         it = static_cast<char*>(sub_140aec260(it))) {
        char* m1 = static_cast<char*>(s[1]);
        void* keyp = it + 0x20;
        std::int32_t key = F<std::int32_t>(it, 0x20);
        char* h1 = m1 + 8;
        char* n1 = MapLowerBound(h1, key);
        if (!MapFound(h1, n1, key)) {
            void* tmp = keyp;
            n1 = static_cast<char*>(sub_14024a4d0(m1, n1, &tmp));
        }
        F<std::uint32_t>(n1, 0xa0) = F<std::uint32_t>(it, 0x50);
        char* m0 = static_cast<char*>(s[0]);
        char* val1 = n1 + 0x28;
        F<std::uint32_t>(n1, 0xa4) = F<std::uint32_t>(it, 0x54);
        F<std::uint32_t>(n1, 0xa8) = F<std::uint32_t>(it, 0x58);
        std::int32_t key2 = F<std::int32_t>(it, 0x20);
        char* h0 = m0 + 0x78;
        char* n0 = MapLowerBound(h0, key2);
        if (!MapFound(h0, n0, key2)) {
            void* tmp = keyp;
            n0 = static_cast<char*>(sub_140250bb0(m0 + 0x70, n0, &tmp));
        }
        F<char*>(n0, 0x28) = val1;
    }
    return static_cast<char*>(s[0]);
}

// 0x140278a30: indexed tile (index may equal size).
char* IndexedTile_8a30(void* /*any*/, char* obj, const std::int32_t* idx) {
    std::int32_t i = *idx;
    if (i < 0) return nullptr;
    char* vec = F<char*>(obj, 8);
    if (vec == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0aad0));
    char* begin = F<char*>(vec, 0);
    std::uint64_t n = static_cast<std::uint32_t>(i);
    if (TileCount(begin, F<char*>(vec, 8)) < n) return nullptr;
    return begin + n * 0xf8;
}

// 0x140278af0: action parent audio/particle trigger.
void ActionParentTrigger_8af0(void*** cl, const std::uint32_t* id, void* arg) {
    void** s = cl[0];
    std::uint32_t v = *id;
    char* n = FindActorByRawKey(static_cast<char*>(*static_cast<void**>(s[0])), v);
    if (n == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0aab0));
    char* c1 = static_cast<char*>(s[1]);
    char* raw = F<char*>(F<char*>(n, 0x28), 0x12b8);
    if (F<void*>(c1, 0x658) == nullptr) sub_140b99cb0();
    F<void (*)(void*)>(c1, 0x660)(c1 + 0x648);
    void* q = F<void*>(raw, 4);
    if (static_cast<std::uint8_t>(sub_140792d50(q, arg, static_cast<char*>(s[1]) + 0x648)) == 0) return;
    char* c2 = static_cast<char*>(s[2]);
    c1 = static_cast<char*>(s[1]);
    F<std::int32_t>(c2, 0x1a4c) += 1;
    F<void*>(c2, 0x1a50) = q;
    std::uint32_t k = F<std::uint32_t>(c1, 0xcd4);
    F<std::uint32_t>(c2, 0x1a58) = F<std::uint32_t>(c1, 0xcd8);
    F<std::uint32_t>(c2, 0x1a5c) = k;
    sub_140ad2440(c2 + 0x1a60, c1 + 0xce0);
}

// 0x140278c60
void ActionTrigger_8c60(void** cl, void* /*a*/, void* const* obj, void* arg) {
    void* q = *obj;
    char* ctx = static_cast<char*>(cl[0]);
    if (static_cast<std::uint8_t>(sub_140792d50(*obj, arg, F<char*>(ctx, 0x1940) + 0x648)) == 0) return;
    ctx = static_cast<char*>(cl[0]);
    char* src = F<char*>(ctx, 0x1940);
    F<std::int32_t>(ctx, 0x1a4c) += 1;
    F<void*>(ctx, 0x1a50) = q;
    std::uint32_t k = F<std::uint32_t>(src, 0xcd4);
    F<std::uint32_t>(ctx, 0x1a58) = F<std::uint32_t>(src, 0xcd8);
    F<std::uint32_t>(ctx, 0x1a5c) = k;
    sub_140ad2440(ctx + 0x1a60, src + 0xce0);
}

// 0x140278ce0: surface splash.
std::uint64_t SurfaceSplash_8ce0(void*** cl, const std::uint32_t* id, void* arg) {
    void** s = cl[0];
    if (*id != RawActorKey(static_cast<char*>(s[0]))) ThrowLogicError(GB_GP(const char, 0x140c0aaf8));
    char* gl = F<char*>(s[2], 0x1940);
    void* q = F<void*>(s[1], 4);
    char* fn = gl + 0x648;
    if (F<void*>(gl, 0x658) == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c0ab20));
    F<void (*)(void*)>(gl, 0x660)(fn);
    return sub_140792d50(q, arg, fn);
}

// 0x140278e00: action particle with a typed packet (0x600007c).
void ActionParticle_8e00(void*** cl, const std::uint64_t* type, const std::uint32_t* id, const float* f0,
                         const float* f1, const float* f2, const float* f3, const float* f4,
                         const std::int32_t* b) {
    void** s = cl[0];
    float a0 = *f0;
    float a4 = *f4;
    std::int32_t bv = *b;
    std::uint32_t v = *id;
    float a3 = *f3;
    float a2 = *f2;
    float a1 = *f1;
    if (*type != 0x600007c) ThrowLogicError(GB_GP(const char, 0x140c0ab58));
    std::int32_t r = static_cast<std::int32_t>(
        sub_14077abe0(static_cast<char*>(s[0]) + 0x1e38, static_cast<std::int32_t>(v), a0, a1, a2, a3, a4, bv,
                      s[1], s[2]));
    if (r < 0) return;
    char* base = static_cast<char*>(s[0]);
    std::uint64_t idx = static_cast<std::uint32_t>(r);
    if (static_cast<std::uint32_t>(r) > 0x1ff) sub_140b99ad0(GB_GP(const char, 0x140c0ab80), idx, 0x200ull);
    if (F<std::uint32_t>(base, 0x1f10 + idx * 0x38) != v) return;
    if (v == 0x54)
        F<std::int32_t>(s[3], 0) += 1;
    else if (v == 0x55)
        F<std::int32_t>(s[4], 0) += 1;
}

// 0x140278f40: tile at world->(+0xe8) with vector range check.
char* WorldTileAt_8f40(void* /*any*/, char* world) {
    std::int32_t i = F<std::int32_t>(world, 0xe8);
    if (i < 0) return nullptr;
    char* begin = F<char*>(world, 0x68);
    std::uint64_t n = TileCount(begin, F<char*>(world, 0x70));
    std::uint64_t u = static_cast<std::uint32_t>(i);
    if (u >= n) sub_140b99ad0(GB_GP(const char, 0x140c0abb8), u, n);
    return begin + u * 0xf8;
}

}  // namespace gt::world

GB_HOOK(0x140276e40, gt::world::DeadlyContactForward_6e40)
GB_HOOK(0x140276ef0, gt::world::GrowgaBump_6ef0)
GB_HOOK(0x140277630, gt::world::NpcSpinnerTouchedDeadly_7630)
GB_HOOK(0x140277720, gt::world::PacketSenderSync_7720)
GB_HOOK(0x1402777d0, gt::world::PacketSenderSeq_77d0)
GB_HOOK(0x1402778a0, gt::world::ForwardInt_78a0)
GB_HOOK(0x1402778d0, gt::world::CountForward_78d0)
GB_HOOK(0x140277900, gt::world::PacketSenderState_7900)
GB_HOOK(0x140277960, gt::world::PacketSenderLogic_7960)
GB_HOOK(0x1402779d0, gt::world::PacketSenderState_79d0)
GB_HOOK(0x140277a30, gt::world::SurfacePacketSender_7a30)
GB_HOOK(0x140277b00, gt::world::PacketSenderState_7b00)
GB_HOOK(0x140277b60, gt::world::CountForwardQword_7b60)
GB_HOOK(0x140277ba0, gt::world::PacketSenderSecond_7ba0)
GB_HOOK(0x140277c00, gt::world::TimedFade_7c00)
GB_HOOK(0x140277e90, gt::world::PacketSenderForward_7e90)
GB_HOOK(0x140277f10, gt::world::PacketSenderState_7f10)
GB_HOOK(0x140277f70, gt::world::PushRecord64_7f70)
GB_HOOK(0x140277ff0, gt::world::PushRecord64_7ff0)
GB_HOOK(0x140278070, gt::world::LogString_8070)
GB_HOOK(0x140278080, gt::world::LogString_8080)
GB_HOOK(0x140278090, gt::world::LogUnknownAction_8090)
GB_HOOK(0x1402780a0, gt::world::LogString_80a0)
GB_HOOK(0x1402780b0, gt::world::FishingParentRaw_80b0)
GB_HOOK(0x140278180, gt::world::ActionParent_8180)
GB_HOOK(0x140278260, gt::world::ActorEntryForTile_8260)
GB_HOOK(0x140278370, gt::world::Forward19caf0_8370)
GB_HOOK(0x140278380, gt::world::Forward19caf0_8380)
GB_HOOK(0x140278390, gt::world::ActionSpawn_8390)
GB_HOOK(0x140278420, gt::world::ActionSpawn_8420)
GB_HOOK(0x1402785a0, gt::world::Forward7a9c20_85a0)
GB_HOOK(0x1402785e0, gt::world::RunWithFourFns_85e0)
GB_HOOK(0x140278720, gt::world::Forward5cb520_8720)
GB_HOOK(0x1402787c0, gt::world::RebuildActorCaches_87c0)
GB_HOOK(0x140278a30, gt::world::IndexedTile_8a30)
GB_HOOK(0x140278af0, gt::world::ActionParentTrigger_8af0)
GB_HOOK(0x140278c60, gt::world::ActionTrigger_8c60)
GB_HOOK(0x140278ce0, gt::world::SurfaceSplash_8ce0)
GB_HOOK(0x140278e00, gt::world::ActionParticle_8e00)
GB_HOOK(0x140278f40, gt::world::WorldTileAt_8f40)
