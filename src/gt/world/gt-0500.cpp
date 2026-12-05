// Batch gt-0500 (index 499): avatar / world-tile functions at
// 0x1408559e0..0x14085b1f8.
//
// Translated from the Intel disassembly of out/base.exe (objdump, this range)
// and the ida-full Hex-Rays output.  Hex-Rays was used for structure only; all
// branch directions, NaN handling (comiss/ucomiss + jp), integer widths and
// float operation order were checked against the assembly.  Functions with
// Hex-Rays warnings/JUMPOUT were rebuilt from the assembly (exception paths
// are the original landing pads: __cxa_free_exception on a throwing
// exception constructor, out-of-line ~basic_string on unwinding).
//
// Objects are opaque here; fields are reached with GB_FIELD at the observed
// offsets.  std::function objects inside original structs are 0x20 bytes:
// functor storage +0x00, manager +0x10, invoker +0x18.  An empty std::function
// call goes to std::__throw_bad_function_call (0x140b99cb0).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_499_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
void sub_140ac6080(void* self, const char* msg);                  // invalid_argument(const char*)
void sub_140ac60b0(void* self, const void* str);                  // invalid_argument(const string&)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140abd5c0(void* self, const char* msg);                  // runtime_error(const char*)
void sub_140abd840(void* self);                                   // ~runtime_error
void sub_140aa5ba0(void* self, const char* msg);                  // logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140acf650(void* str);                                    // ~basic_string()
void* sub_140075c40(void* str, const char* s, void* alloc);       // basic_string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const char* s);                    // basic_string::append(const char*)
void* sub_140ad27c0(void* str, void* from);                       // basic_string(basic_string&&)
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // basic_string::_M_replace
// memcpy (0x1409e1470) is the original CRT import thunk, used via std::memcpy
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use_cold
void sub_140191790(void* bundle);                                 // ~visual-host bundle (landing pad)

// original code
std::uint64_t sub_1407907d0(void* p);
std::uint64_t sub_1407b0fb0(void* a, void* b);
void* sub_1407a1710(void* a, std::uint32_t id, void* b);
void* sub_14035db60(void* p);
void sub_1402393d0(void* dst, const void* src);  // std::function copy
void sub_14015e3e0(void* dst, const void* src);  // std::function copy
std::uint64_t sub_1407b1a10(void* a, std::uint32_t b, void* c, std::uint32_t d, void* e);
void sub_1407953a0(void* a, void* b);
std::int32_t sub_14073eba0(void* a, std::uint64_t b);
void* sub_14084b0e0(void* map, std::uint32_t x, std::uint32_t y);
std::uint8_t sub_14084b1b0(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t id,
                           std::uint32_t side);
std::uint8_t sub_14084b4c0(void* map, std::uint32_t a5, std::uint32_t x, std::uint32_t y,
                           std::uint32_t id, std::uint32_t flag);
std::int32_t sub_140755500(std::uint8_t* neighbours);
gt::b499::Vec2f sub_1407a65a0(void* a, void* b);
std::uint64_t sub_14079d290(void* a, void* b);
void* sub_14079bfb0(std::uint32_t a, std::uint32_t b, std::uint64_t c, std::int32_t x,
                    std::int32_t y);
std::uint32_t sub_1407ca770(void* obj, std::uint32_t key);  // property get (raw bits)
std::uint32_t sub_1407c7fe0(void* obj, std::uint32_t key);  // property get (raw bits)
std::uint64_t sub_1407c8080(void* obj, std::uint32_t key);  // property get (int)
std::uint64_t sub_1407c7e80(void* obj, std::uint32_t key, std::uint32_t bits);  // property set
std::uint64_t sub_1407c81a0(void* obj, std::uint32_t key, std::uint32_t value);
void sub_140859fb0(std::uint32_t id);
std::uint32_t sub_14073e870(void* p);  // float accessor (raw bits)
bool sub_1408556e0(void* ctx, std::uint32_t id, void* args);  // scripted render hook
void sub_1407a78e0(void* self, std::uint32_t a, void* b);
void sub_140855810(void* closure, float x);
void sub_140861560(void* self, float a, float b, std::uint32_t c, std::uint32_t d, std::uint32_t e, void* f);
void sub_140862570(void* self, float a, float b, std::uint32_t c, std::uint32_t d, std::uint32_t e, void* f);
void sub_1408640d0(void* self, float a, float b, std::uint32_t c, std::uint32_t d, std::uint32_t e, void* f);
void sub_1408651d0(void* self, float a, float b, std::uint32_t c, std::uint32_t d, void* e);
void sub_1407cbb80(void* self, float a, float b, std::uint32_t c, std::uint32_t d, std::uint32_t e,
                   std::uint32_t f, void* g);
std::uint64_t sub_140372740(void* a, void* b);
void* sub_140793310(void* db, std::uint32_t id);
std::uint32_t sub_14073ead0(void* e, std::uint32_t key);
void* sub_14079c8e0(float x, float y, float w, float h, void* map);
std::uint32_t sub_14079bf70(void* tile, std::uint32_t coord);
void sub_1407a6a30(std::uint32_t a1, std::uint32_t a2, std::uint32_t a3, std::uint64_t a4, std::uint64_t a5,
                   std::uint32_t a6, std::uint32_t a7, float a8, std::uint64_t a9, std::uint32_t a10, void* a11);
std::uint64_t sub_14085aa70(void* a, void* b);
}

namespace gt::world {
namespace {

using gt::b499::Vec2f;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline float BitsToF(std::uint32_t b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}
inline std::uint32_t FToBits(float f) {
    std::uint32_t b;
    std::memcpy(&b, &f, 4);
    return b;
}

// std::function at base+off: empty when the manager pointer is null.
inline bool FnEmpty(void* base, std::uintptr_t off) {
    return F<void*>(base, off + 0x10) == nullptr;
}
template <class Sig>
inline Sig* FnInv(void* base, std::uintptr_t off) {
    return F<Sig*>(base, off + 0x18);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// Out-of-line ~basic_string() while unwinding (the original pads call
// 0x140acf650); disarmed before the inline normal-path dispose.
struct StrGuard {
    void* str;
    ~StrGuard() {
        if (str != nullptr) sub_140acf650(str);
    }
};

// Inline basic_string dispose: free the heap buffer when not the local one.
inline void StrDisposeInline(gt::b499::RawString* s) {
    if (s->ptr != s->local) sub_140af1ff0(s->ptr, s->cap + 1);
}

// throw std::invalid_argument(msg); typeinfo pointer read from 0x140d06aa0.
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::runtime_error(msg); typeinfo pointer read from 0x140d06a80.
[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140abd5c0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// throw std::logic_error(msg); typeinfo pointer read from 0x140d06a10.
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline char* OwnerOr(char* obj) {
    char* o = F<char*>(obj, 0x1200);
    return o != nullptr ? o : obj;
}

// shared_ptr control block add-ref with the libstdc++ overflow trap.
inline void SpAddRefCopy(void* ctrl) {
    if (ctrl != nullptr) {
        int old = __atomic_fetch_add(&F<int>(ctrl, 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1408559e0: copy a 28-byte record (5 dwords, 2 bytes, 1 dword) byte by byte
// into the avatar fields +0xdc8..+0xeeb of (ctx+0x3a8)->+0x1470 (redirected
// through its owner at +0x1200, re-read before every store), then tail-call
// 0x1407907d0(ctx+0x3a8).
std::uint64_t sub_1408559e0(char* self, const std::uint32_t* rec) {
    char* av = F<char*>(F<char*>(self, 0x3a8), 0x1470);
    const std::uint32_t offs[5] = {0xdc8, 0xdd0, 0xdd4, 0xddc, 0xde0};
    for (int i = 0; i < 5; ++i) {
        std::uint32_t v = rec[i];
        F<std::uint8_t>(OwnerOr(av), offs[i] + 0) = static_cast<std::uint8_t>(v);
        F<std::uint8_t>(OwnerOr(av), offs[i] + 1) = static_cast<std::uint8_t>(v >> 8);
        F<std::uint8_t>(OwnerOr(av), offs[i] + 2) = static_cast<std::uint8_t>(v >> 16);
        F<std::uint8_t>(OwnerOr(av), offs[i] + 3) = static_cast<std::uint8_t>(v >> 24);
    }
    {
        std::uint8_t b = reinterpret_cast<const std::uint8_t*>(rec)[0x14];
        F<std::uint8_t>(OwnerOr(av), 0xe10) = b;
    }
    {
        std::uint8_t b = reinterpret_cast<const std::uint8_t*>(rec)[0x15];
        F<std::uint8_t>(OwnerOr(av), 0xe60) = b;
    }
    {
        std::uint32_t v = rec[6];
        F<std::uint8_t>(OwnerOr(av), 0xee8) = static_cast<std::uint8_t>(v);
        F<std::uint8_t>(OwnerOr(av), 0xee9) = static_cast<std::uint8_t>(v >> 8);
        F<std::uint8_t>(OwnerOr(av), 0xeea) = static_cast<std::uint8_t>(v >> 16);
        F<std::uint8_t>(OwnerOr(av), 0xeeb) = static_cast<std::uint8_t>(v >> 24);
    }
    return sub_1407907d0(F<void*>(self, 0x3a8));
}

// 0x140855c80: avatar resource metadata guard.
std::uint64_t sub_140855c80(char** self) {
    char* m = F<char*>(*self, 0x38);
    if (F<std::uint64_t>(m, 0x128) == F<std::uint64_t>(F<char*>(m, 0x120), 8))
        return sub_1407b0fb0(m + 0x218, m + 0x240);
    ThrowRuntimeError(GB_GP(const char, 0x140cc2e68));  // "avatar resource metadata owner replaced"
}

namespace {
// Shared tail of 0x140855d00/0x140855ee0/0x140855f40.
inline char* LookupResult(char* out, char** cap, std::uint32_t id) {
    char* owner = reinterpret_cast<char*>(cap[0]);
    void* r = sub_1407a1710(cap[1], id, cap[2]);
    F<std::uint64_t>(out, 0) = 0;
    F<std::uint64_t>(out, 8) = 0;
    char* o = F<char*>(owner, 0);
    if (r != nullptr) {
        F<void*>(out, 0) = sub_14035db60(F<void*>(o, 0x38));
        F<std::uint32_t>(out, 8) = F<std::uint32_t>(r, 0x74);
    }
    return out;
}
}  // namespace

// 0x140855d00: map (key, variant) to a resource id, then look it up.
char* sub_140855d00(char* out, char*** cap, const std::int32_t* variant, const std::int32_t* key) {
    char** c = *cap;
    std::int32_t k = *key;
    std::int32_t v = *variant;
    std::uint32_t id;
    if (k > 0x1430) {
        if (k == 0x1440) {
            id = (v != 0x136) ? 0u : 0x1440u;
        } else if (k > 0x1440) {
            if (k != 0x1442) id = 0;
            else id = (v != 0x136) ? 0u : 0x1440u;
        } else {
            std::uint32_t m = static_cast<std::uint32_t>(k) & 0xfffffffdu;
            if (m != 0x143c) id = 0;
            else id = (v != 0x136) ? 0u : m;
        }
    } else if (k > 0x141b) {
        std::uint64_t bit = 1ull << (static_cast<std::uint32_t>(k - 0x141c) & 63);
        std::uint32_t lo = static_cast<std::uint32_t>(bit);
        if (lo & 0x140000u) id = (v != 0x12aa) ? 0u : 0x142eu;
        else if (lo & 0x14000u) id = (v != 0x12aa) ? 0u : 0x142au;
        else if (lo & 5u) id = (v != 0xece) ? 0u : 0x141cu;
        else id = 0;
    } else {
        std::uint32_t c6 = static_cast<std::uint32_t>(k - 0x1406);
        if (c6 > 0x14) {
            id = 0;
        } else {
            std::uint64_t bit = 1ull << c6;
            std::uint32_t lo = static_cast<std::uint32_t>(bit);
            if (lo & 0x140000u) id = (v != 0xece) ? 0u : 0x1418u;
            else if (lo & 0x50u) id = (v != 0xca4) ? 0u : 0x140au;
            else if (lo & 5u) id = (v != 0xca4) ? 0u : 0x1406u;
            else id = 0;
        }
    }
    return LookupResult(out, c, id);
}

// 0x140855ee0 / 0x140855f40: same lookup with the id taken directly.
char* sub_140855ee0(char* out, char*** cap, const std::uint32_t* id) {
    return LookupResult(out, *cap, *id);
}
char* sub_140855f40(char* out, char*** cap, const std::uint32_t* id) {
    return LookupResult(out, *cap, *id);
}

// 0x140855fa0: std::function manager for the heap-stored lambda in
// gt::NativeTileAvatarRenderer::Observe(gt::WorldCameraContext,bool)
// (0x30 bytes: qword +0, std::function +8, byte +0x28).
bool sub_140855fa0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cc5c50);  // typeinfo of the lambda
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* d = static_cast<char*>(sub_140af2030(0x30));
        struct Guard {
            char* p;
            ~Guard() {
                if (p != nullptr) sub_140af1ff0(p, 0x30);
            }
        } g{d};
        F<std::uint64_t>(d, 0) = F<std::uint64_t>(s, 0);
        sub_1402393d0(d + 8, s + 8);
        g.p = nullptr;
        std::uint8_t b = F<std::uint8_t>(s, 0x28);
        *dest = d;
        F<std::uint8_t>(d, 0x28) = b;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            using Mgr = bool(void*, void*, std::int32_t);
            Mgr* m = F<Mgr*>(p, 0x18);
            if (m != nullptr) m(p + 8, p + 8, 3);
            sub_140af1ff0(p, 0x30);
        }
    }
    return false;
}

// 0x140856090: tile predicate lambda.
std::uint64_t sub_140856090(void** cap, char* tile, const std::uint8_t* flag) {
    char* ctx = static_cast<char*>(cap[0]);
    char* r = F<char*>(ctx, 0x10);
    if (r != nullptr) return sub_1407b1a10(tile, 0, cap[1], *flag, r + 0x1c0);
    std::int32_t kind = F<std::int32_t>(tile, 0xc8);
    if (kind == 9) return (F<std::uint16_t>(tile, 0x1a) >> 6) & 1u;
    if (kind == 4) return ((F<std::uint8_t>(tile, 0x1a) >> 6) & 1u) ^ 1u;
    return F<std::uint8_t>(tile, 0xcc);
}

// 0x140856110
std::uint32_t sub_140856110(char** cap) {
    char* c = *cap;
    char* obj = F<char*>(c, 0);
    sub_1407953a0(obj, c + 0x10);
    return F<std::uint32_t>(obj, 0x8c);
}

// 0x140856140: fruit bloom progress in [.., 1].
float sub_140856140(char*** cap, char* tile) {
    char** c = *cap;
    char* obj = F<char*>(c[0], 0);
    if (obj == nullptr) return 0.0f;
    char* db = c[1];
    std::uint64_t idx = F<std::uint16_t>(tile, 0x14);
    char* begin = F<char*>(db, 8);
    char* end = F<char*>(db, 0x10);
    char* arg = c[2] + 0x78;
    std::uint64_t n = static_cast<std::uint64_t>((end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= n) ThrowInvalidArgument(GB_GP(const char, 0x140cc2e90));  // "Fruit bloom requires foreground metadata"
    std::uint64_t key = ((static_cast<std::uint16_t>(idx) | 2u) == 0xc82) ? 0x6c : 0x54;
    std::int32_t t = sub_14073eba0(begin + idx * 0x118, key);
    float div = (t != 0) ? static_cast<float>(t) : 0.0001f;
    sub_1407953a0(obj, arg);
    float x = static_cast<float>(static_cast<std::int64_t>(F<std::uint32_t>(obj, 0x8c))) / div;
    return (1.0f < x) ? 1.0f : x;
}

namespace {
// Neighbour test used by 0x140856280 when foreground (a5 != 0): no tile, or
// a tile whose id (+0x16) is set while flag 0x08 of +0x1b is set, yields dflt.
inline bool NeighbourFg(void* t, std::uint16_t id, bool dflt) {
    if (t == nullptr) return dflt;
    std::uint16_t d = F<std::uint16_t>(t, 0x16);
    if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) return dflt;
    return id == d;
}
// "No tile / masked / equal" test (the 2nd-neighbour form used by cases 3/7/5).
inline bool NeighbourFgSame(void* t, std::uint16_t id) {
    if (t == nullptr) return true;
    std::uint16_t d = F<std::uint16_t>(t, 0x16);
    if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) return true;
    return id == d;
}
// Byte-valued form used by the 8-neighbour loop: the default is the raw a5
// byte ([rsp+0xc0]), not a normalised bool.
inline std::uint8_t NeighbourFgB(void* t, std::uint16_t id, std::uint8_t dflt) {
    if (t == nullptr) return dflt;
    std::uint16_t d = F<std::uint16_t>(t, 0x16);
    if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) return dflt;
    return id == d;
}
// Shared block 0x140856a48 (mode 3 with a7 bit 0 set, both layers).
std::uint32_t Mode3Flag(void** self, const std::uint16_t* tile, std::uint8_t b5, std::uint32_t xp,
                        std::uint32_t xm, std::uint32_t y, std::uint16_t id, std::int32_t* out) {
    std::uint16_t f20 = tile[0x1a / 2] & 0x20;
    std::uint32_t f1 = static_cast<std::uint16_t>(f20 >> 5) & 1u;
    std::uint8_t r15 = sub_14084b4c0(self[0], b5, xp, y, id, f1);
    std::uint8_t r2 = sub_14084b4c0(self[0], b5, xm, y, id, f1);
    std::int32_t v;
    if (f20 != 0) {
        v = r15;
        if (r2 == 0) v = 3 - static_cast<std::int32_t>(r15);
    } else {
        v = r2;
        if (r15 == 0) v = 3 - static_cast<std::int32_t>(r2);
    }
    *out = v;
    return 1;
}
}  // namespace

// 0x140856280: compute a tile connection/variant index into *out.
std::uint32_t sub_140856280(void** self, const std::uint16_t* tile, std::uint32_t x,
                            std::uint32_t y, std::uint8_t a5, std::int32_t mode,
                            std::uint8_t a7, std::int32_t* out) {
    void* map;
    std::uint16_t id;
    std::uint8_t b5 = a5;
    if (a5 != 0) {
        id = tile[0x16 / 2];
        switch (static_cast<std::uint32_t>(mode)) {
        case 0:
        case 1:
        case 6:
            *out = 0;
            return 1;
        case 2: {
            const std::int32_t* dx = GB_G(const std::int32_t*, 0x140d095a0);
            const std::int32_t* dy = GB_G(const std::int32_t*, 0x140d095b0);
            std::uint8_t nb[8] = {0, 0, 0, 0, 0, 0, 0, 0};
            for (std::uint64_t i = 0; i != 8; ++i) {
                map = self[0];
                void* t = sub_14084b0e0(map, static_cast<std::uint32_t>(dx[i]) + x,
                                        static_cast<std::uint32_t>(dy[i]) + y);
                nb[i] = NeighbourFgB(t, id, b5);
            }
            *out = sub_140755500(nb);
            return 1;
        }
        case 3: {
            std::uint32_t xp = x + 1, xm = x - 1;
            if ((a7 & 1) != 0) return Mode3Flag(self, tile, b5, xp, xm, y, id, out);
            void* t1 = sub_14084b0e0(self[0], xp, y);
            std::uint8_t r12;
            if (t1 == nullptr) r12 = b5;
            else {
                std::uint16_t d = F<std::uint16_t>(t1, 0x16);
                if (d != 0 && (F<std::uint8_t>(t1, 0x1b) & 8) != 0) r12 = b5;
                else r12 = (id == d);
            }
            void* t2 = sub_14084b0e0(self[0], xm, y);
            if (NeighbourFgSame(t2, id)) *out = 2 - static_cast<std::int32_t>(r12);
            else *out = (r12 == 0) ? 3 : 0;
            return b5;
        }
        case 5: {
            std::uint32_t ym = y - 1, yp = y + 1, xm = x - 1;
            std::uint8_t r13, r12;
            {
                void* t = sub_14084b0e0(self[0], x + 1, y);
                if (t == nullptr) r13 = b5;
                else {
                    std::uint16_t d = F<std::uint16_t>(t, 0x16);
                    if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) r13 = b5;
                    else r13 = (id == d);
                }
            }
            {
                void* t = sub_14084b0e0(self[0], x, yp);
                if (t == nullptr) r12 = b5;
                else {
                    std::uint16_t d = F<std::uint16_t>(t, 0x16);
                    if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) r12 = b5;
                    else r12 = (id == d);
                }
            }
            std::int32_t ebx;
            {
                void* t = sub_14084b0e0(self[0], xm, y);
                if (t == nullptr) {
                    ebx = 13;
                } else {
                    std::uint16_t d = F<std::uint16_t>(t, 0x16);
                    if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) {
                        ebx = 13;
                    } else {
                        std::uint8_t c = b5;
                        ebx = 13;
                        if (id != d) {
                            ebx = 14;
                            c = 0;
                        }
                        b5 = c;
                    }
                }
            }
            void* t4 = sub_14084b0e0(self[0], x, ym);
            if (NeighbourFgSame(t4, id)) {
                std::int32_t m = -static_cast<std::int32_t>(b5 == 0);
                if (r13 != 0) {
                    if (r12 != 0) ebx = m & 3;
                    else ebx = (m & 5) + 2;
                } else if (r12 != 0) {
                    ebx = (m & 5) + 4;
                } else {
                    ebx = (m & 3) + 8;
                }
            } else if (r13 != 0) {
                if (r12 != 0) ebx = (-static_cast<std::int32_t>(b5 == 0) & 4) + 1;
            } else {
                std::int32_t m = -static_cast<std::int32_t>(b5 == 0);
                if (r12 != 0) ebx = (m & 4) + 6;
                else ebx = static_cast<std::int32_t>(static_cast<std::uint32_t>(m) & 0xfffffffdu) + 15;
            }
            *out = ebx;
            return 1;
        }
        case 7: {
            std::uint8_t r12;
            void* t1 = sub_14084b0e0(self[0], x, y - 1);
            if (t1 == nullptr) r12 = b5;
            else {
                std::uint16_t d = F<std::uint16_t>(t1, 0x16);
                if (d != 0 && (F<std::uint8_t>(t1, 0x1b) & 8) != 0) r12 = b5;
                else r12 = (id == d);
            }
            void* t2 = sub_14084b0e0(self[0], x, y + 1);
            if (NeighbourFgSame(t2, id)) *out = 2 - static_cast<std::int32_t>(r12);
            else *out = (r12 == 0) ? 3 : 0;
            return b5;
        }
        case 8:
            goto mode8;
        default:
            return 0;
        }
    }
    id = tile[0x14 / 2];
    switch (static_cast<std::uint32_t>(mode)) {
    case 0:
    case 1:
    case 6:
        *out = 0;
        return 1;
    case 2: {
        const std::int32_t* dx = GB_G(const std::int32_t*, 0x140d095a0);
        const std::int32_t* dy = GB_G(const std::int32_t*, 0x140d095b0);
        std::uint8_t nb[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        for (std::uint64_t i = 0; i != 8; ++i)
            nb[i] = sub_14084b1b0(self, static_cast<std::uint32_t>(dx[i]) + x,
                                  static_cast<std::uint32_t>(dy[i]) + y, id, 0);
        *out = sub_140755500(nb);
        return 1;
    }
    case 3: {
        std::uint32_t xp = x + 1, xm = x - 1;
        if ((a7 & 1) != 0) return Mode3Flag(self, tile, b5, xp, xm, y, id, out);
        std::uint8_t r12 = sub_14084b1b0(self, xp, y, id, 0);
        std::uint8_t al = sub_14084b1b0(self, xm, y, id, 0);
        std::int32_t v = al;
        if (r12 == 0) v = 3 - static_cast<std::int32_t>(al);
        *out = v;
        return 1;
    }
    case 5: {
        std::uint8_t r12 = sub_14084b1b0(self, x + 1, y, id, 0);
        std::uint8_t r13 = sub_14084b1b0(self, x, y + 1, id, 1);
        std::uint8_t r14 = sub_14084b1b0(self, x - 1, y, id, 0);
        std::uint8_t al = sub_14084b1b0(self, x, y - 1, id, 2);
        std::int32_t ebx;
        if (r12 != 0) {
            if (r13 != 0) {
                if (r14 != 0) ebx = static_cast<std::uint8_t>(al ^ 1);
                else ebx = (-static_cast<std::int32_t>(al == 0) & 2) + 3;
            } else {
                std::int32_t m = -static_cast<std::int32_t>(al == 0);
                if (r14 != 0) ebx = (m & 0xb) + 2;
                else ebx = (m & 7) + 7;
            }
        } else if (r13 != 0) {
            if (r14 != 0) ebx = (-static_cast<std::int32_t>(al == 0) & 2) + 4;
            else ebx = 10 - static_cast<std::int32_t>(al);
        } else if (r14 != 0) {
            ebx = (-static_cast<std::int32_t>(al == 0) & 7) + 8;
        } else {
            ebx = 12 - static_cast<std::int32_t>(al);
        }
        *out = ebx;
        return 1;
    }
    case 7: {
        std::uint32_t ym = y - 1, yp = y + 1;
        if ((a7 & 1) == 0) {
            std::uint8_t r12 = sub_14084b1b0(self, x, ym, id, 2);
            std::uint8_t al = sub_14084b1b0(self, x, yp, id, 1);
            std::int32_t v = al;
            if (r12 == 0) v = 3 - static_cast<std::int32_t>(al);
            *out = v;
            return 1;
        }
        std::uint32_t f1 = (F<std::uint8_t>(const_cast<std::uint16_t*>(tile), 0x1a) >> 5) & 1u;
        std::uint8_t r13 = sub_14084b4c0(self[0], 0, x, ym, id, f1);
        std::uint8_t al = sub_14084b4c0(self[0], 0, x, yp, id, f1);
        std::int32_t v = al;
        if (r13 == 0) v = 3 - static_cast<std::int32_t>(al);
        *out = v;
        return 1;
    }
    case 8:
        goto mode8;
    default:
        return b5;
    }

mode8: {
    std::uint32_t xp = x + 1, xm = x - 1;
    void* r = sub_14084b0e0(self[0], xp, y);
    bool left = false;   // [rsp+0x38]
    bool right = false;  // r14
    if (x != 0) {
        void* l = sub_14084b0e0(self[0], xm, y);
        left = false;
        if (r != nullptr) left = F<std::uint16_t>(r, 0x14) == 0xdec;
        right = (l != nullptr) && F<std::uint16_t>(l, 0x14) == 0xdec;
    } else if (r != nullptr) {
        left = F<std::uint16_t>(r, 0x14) == 0xdec;
        right = false;
    }
    std::uint8_t r12;
    if (b5 != 0) {
        void* t = sub_14084b0e0(self[0], xp, y);
        if (t == nullptr) r12 = b5;
        else {
            std::uint16_t d = F<std::uint16_t>(t, 0x16);
            if (d != 0 && (F<std::uint8_t>(t, 0x1b) & 8) != 0) r12 = b5;
            else r12 = (id == d);
        }
        void* t2 = sub_14084b0e0(self[0], xm, y);
        if (t2 != nullptr) {
            std::uint16_t d = F<std::uint16_t>(t2, 0x16);
            if (d == 0 || (F<std::uint8_t>(t2, 0x1b) & 8) == 0) b5 = (id == d);
        }
    } else {
        r12 = sub_14084b1b0(self, xp, y, id, 0);
        b5 = sub_14084b1b0(self, xm, y, id, 0);
    }
    std::int32_t v;
    void* below = sub_14084b0e0(self[0], x, y + 1);
    bool nine;
    if (below == nullptr) {
        nine = true;
    } else {
        std::uint16_t d = F<std::uint16_t>(below, 0x14);
        nine = false;
        if (d != 0 && (d & 1) == 0) {
            std::uint16_t fl = F<std::uint16_t>(below, 0x1a);
            if ((fl & 0x800) != 0 || d == 0xdee || (d == 0x13aa && (fl & 0x400) != 0)) nine = true;
        }
    }
    if (nine) {
        v = 9;
    } else if (right) {
        v = 6;
        if (!left) v = (-static_cast<std::int32_t>(r12 == 0) & 3) + 4;
    } else if (left) {
        v = (-static_cast<std::int32_t>(b5 == 0) & 3) + 5;
    } else {
        v = b5;
        if (r12 == 0) v = 3 - v;
    }
    *out = v;
    return 1;
}
}

// 0x140856cf0: recompute the background (+0xc4) and foreground (+0xc2)
// connection variants of the tile at (x, y).
std::uint32_t sub_140856cf0(char* self, std::uint32_t x, std::uint32_t y) {
    if (static_cast<std::int32_t>(x | y) < 0) return x;
    char* dims = F<char*>(self, 0);
    std::int32_t w = F<std::int32_t>(dims, 0);
    if (w <= static_cast<std::int32_t>(x)) return x;
    if (F<std::int32_t>(dims, 4) <= static_cast<std::int32_t>(y)) return x;
    char** store = F<char**>(dims, 8);
    if (store == nullptr) {
        ThrowLogicError(GB_GP(const char, 0x140cc2dc8));  // "WorldTileMap tile storage unavailable"
    }
    char* begin = store[0];
    std::uint64_t idx =
        static_cast<std::uint64_t>(y) * static_cast<std::uint64_t>(static_cast<std::int64_t>(w)) + x;
    std::uint64_t n = static_cast<std::uint64_t>((store[1] - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140cc2d78), idx, n);
    std::int32_t out = 0;
    std::uint16_t* tile = reinterpret_cast<std::uint16_t*>(begin + idx * 0xf8);
    std::uint16_t w0 = tile[0];
    std::uint32_t tx = static_cast<std::uint8_t>(w0);
    std::uint32_t ty = static_cast<std::uint8_t>(w0 >> 8);
    using Inv = std::uint64_t(void*, std::uint16_t*);
    std::uint16_t key = tile[0x14 / 2];
    if (F<void*>(self, 0x18) == nullptr) sub_140b99cb0();
    std::uint64_t r = F<Inv*>(self, 0x20)(self + 8, &key);
    if (static_cast<std::uint8_t>(sub_140856280(reinterpret_cast<void**>(self), tile, tx, ty, 0,
                                                static_cast<std::int32_t>(r),
                                                static_cast<std::uint8_t>(r >> 32), &out)) != 0)
        tile[0xc4 / 2] = static_cast<std::uint16_t>(out);
    std::uint16_t key2 = tile[0x16 / 2];
    if (F<void*>(self, 0x18) == nullptr) sub_140b99cb0();
    r = F<Inv*>(self, 0x20)(self + 8, &key2);
    std::uint32_t res = sub_140856280(reinterpret_cast<void**>(self), tile, tx, ty, 1,
                                      static_cast<std::int32_t>(r), static_cast<std::uint8_t>(r >> 32),
                                      &out);
    if (static_cast<std::uint8_t>(res) == 0) return res;
    tile[0xc2 / 2] = static_cast<std::uint16_t>(out);
    return static_cast<std::uint32_t>(out);
}

// 0x140856eb0: std::function manager for the lambda in
// gt::MakeWorldTileMapVisualHost(gt::ItemDatabase const&) (heap: ptr + shared_ptr ctrl).
bool sub_140856eb0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cc5cf0);
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* d = static_cast<char*>(sub_140af2030(0x10));
        F<std::uint64_t>(d, 0) = F<std::uint64_t>(s, 0);
        void* ctrl = F<void*>(s, 8);
        F<void*>(d, 8) = ctrl;
        SpAddRefCopy(ctrl);
        *dest = d;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            void* ctrl = F<void*>(p, 8);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
            sub_140af1ff0(p, 0x10);
        }
    }
    return false;
}

// 0x140856f80: std::function manager for the inner lambda of
// gt::NativePickVisualOnTheFly(...) (0x30 bytes: ptr, shared_ptr ctrl, std::function).
bool sub_140856f80(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cc5bb0);
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* d = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint64_t>(d, 0) = F<std::uint64_t>(s, 0);
        void* ctrl = F<void*>(s, 8);
        F<void*>(d, 8) = ctrl;
        SpAddRefCopy(ctrl);
        struct Guard {
            char* p;
            ~Guard() {
                if (p != nullptr) {
                    void* c = F<void*>(p, 8);
                    if (c != nullptr) sub_1400057b0(c);
                    sub_140af1ff0(p, 0x30);
                }
            }
        } g{d};
        sub_14015e3e0(d + 0x10, s + 0x10);
        g.p = nullptr;
        *dest = d;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            using Mgr = bool(void*, void*, std::int32_t);
            Mgr* m = F<Mgr*>(p, 0x20);
            if (m != nullptr) m(p + 0x10, p + 0x10, 3);
            void* ctrl = F<void*>(p, 8);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
            sub_140af1ff0(p, 0x30);
        }
    }
    return false;
}

namespace {
struct Pair16 {
    std::uint64_t q0;
    char* q1;
};
inline void Call0(char* fn, Pair16* buf) {
    if (FnEmpty(fn, 0)) sub_140b99cb0();
    FnInv<void(Pair16*, void*)>(fn, 0)(buf, fn);
}
inline void* CallP(char* fn, std::uintptr_t off) {
    if (FnEmpty(fn, off)) sub_140b99cb0();
    return FnInv<void*(void*)>(fn, off)(fn + off);
}
}  // namespace

// 0x1408570c0: place a world-tile visual relative to a camera rectangle.
std::uint32_t sub_1408570c0(char* a1, char* fn) {
    Pair16 buf;
    Call0(fn, &buf);
    std::uint32_t ret = static_cast<std::uint32_t>(buf.q0);
    if (static_cast<std::uint8_t>(buf.q0) == 0) return ret;
    Call0(fn, &buf);
    if (buf.q1 == nullptr) return 0;
    Call0(fn, &buf);
    if (buf.q1 == nullptr || F<std::uint16_t>(buf.q1, 0x14) != 0x12c2) return 0;
    Call0(fn, &buf);
    if (CallP(fn, 0x20) == nullptr) return 0;
    Call0(fn, &buf);
    char* tile = buf.q1;
    Call0(fn, &buf);
    std::uint32_t* pp = static_cast<std::uint32_t*>(CallP(fn, 0x20));
    if (tile == nullptr || pp == nullptr) return 0;
    std::uint32_t v6c = *pp;
    if (FnEmpty(fn, 0x40)) sub_140b99cb0();
    if (FnInv<std::int32_t(void*, void*, void*)>(fn, 0x40)(fn + 0x40, tile, &v6c) != 1) return 0;

    Vec2f p0 = sub_1407a65a0(CallP(fn, 0x60), F<void*>(a1, 0));
    float s1 = F<float>(CallP(fn, 0x60), 8);
    float s2 = F<float>(CallP(fn, 0x60), 8);
    float qx = F<float>(a1, 8) * s1 + p0.x;
    float qy = F<float>(a1, 0xc) * s2 + p0.y;
    {
        char* r = static_cast<char*>(CallP(fn, 0x60));
        float rx = F<float>(r, 0x10);
        if (qx > rx && rx + F<float>(r, 0x20) > p0.x) {
            float ry = F<float>(r, 0x14);
            if (qy > ry && F<float>(r, 0x24) + ry > p0.y) return 0;
        }
    }
    const float half = 0.5f;
    float mx0 = (qx + p0.x) * half;
    float my0 = (qy + p0.y) * half;
    float mx = mx0, my = my0;
    {
        char* r = static_cast<char*>(CallP(fn, 0x60));
        float rx = F<float>(r, 0x10);
        float ry = F<float>(r, 0x14);
        float right = F<float>(r, 0x20) + rx;
        float bottom = F<float>(r, 0x24) + ry;
        if (mx > rx && right > mx && my > ry && bottom > my) goto placed;
        {
            float cx = (right + rx) * half;
            float cy = (bottom + ry) * half;
            float k = (cy - my) / (cx - mx);
            float t;
            if (!(mx > cx)) goto L680;
        L43e:
            t = (right - mx) * k + my;
            if (!(t >= ry)) goto L640;
        L459:
            if (!(bottom >= t)) goto L6ad;
            my = t;
            mx = right;
            goto placed;
        L640:
            if (!(my > cy)) goto L6e8;
        L64a:
            t = (bottom - my) / k + mx;
            if (!(t >= rx)) goto placed;
            if (!(right >= t)) goto placed;
            my = bottom;
            mx = t;
            goto placed;
        L6e8:
            if (my != my) goto placed;
            goto L6b3;
        L680:
            if (mx != mx) goto L640;
            if (cx != cx) goto L640;
            t = (rx - mx) * k + my;
            if (!(t >= ry)) goto L627;
            if (bottom >= t) {
                my = t;
                mx = rx;
                goto placed;
            }
            if (!(cx > mx)) goto L710;
        L6ad:
            if (my > cy) goto L64a;
        L6b3:
            if (cy != cy) goto placed;
            t = (ry - my) / k + mx;
            if (!(t >= rx)) goto L6f4;
            if (!(right >= t)) goto L6f4;
            my = ry;
            mx = t;
            goto placed;
        L6f4:
            if (cy > my) goto placed;
            goto L64a;
        L627:
            if (!(cx > mx)) goto L43e;
            goto L640;
        L710:
            t = (right - mx) * k + my;
            if (t >= ry) goto L459;
            goto L6ad;
        }
    }
placed : {
    char* r = static_cast<char*>(CallP(fn, 0x60));
    Vec2f v70{mx0, my0};
    float px = F<float>(r, 0x10), py = F<float>(r, 0x14);
    Vec2f v78{((F<float>(r, 0x20) + px) + px) * half, ((F<float>(r, 0x24) + py) + py) * half};
    if (FnEmpty(fn, 0x80)) sub_140b99cb0();
    float ang = FnInv<float(void*, void*, void*)>(fn, 0x80)(fn + 0x80, &v78, &v70);
    float rad = (3.14159274f * ang) / 180.0f;
    float v68 = rad;
    if (FnEmpty(fn, 0xa0)) sub_140b99cb0();
    float c = FnInv<float(void*, float*)>(fn, 0xa0)(fn + 0xa0, &v68);
    float ox = mx + c * 16.0f;
    float v64 = rad;
    if (FnEmpty(fn, 0xc0)) sub_140b99cb0();
    float sn = FnInv<float(void*, float*)>(fn, 0xc0)(fn + 0xc0, &v64);
    float oy = sn * 16.0f + my;
    void* r14 = CallP(fn, 0xe0);
    char* r2 = static_cast<char*>(CallP(fn, 0x60));
    alignas(16) unsigned char st[0x40];
    F<void*>(st, 0) = r14;
    F<float>(st, 8) = ox;
    F<float>(st, 0xc) = oy;
    F<std::uint64_t>(st, 0x10) = 0xb0000000eull;
    F<std::uint64_t>(st, 0x18) = F<std::uint64_t>(r2, 8);
    F<std::uint64_t>(st, 0x20) = 0xffffffff00000001ull;
    std::memset(st + 0x2c, 0, 0x10);
    F<float>(st, 0x28) = ang;
    if (FnEmpty(fn, 0x100)) sub_140b99cb0();
    FnInv<void(void*, void*)>(fn, 0x100)(fn + 0x100, st);
    return ret;
}
}

// 0x140857740: SDL keycode -> internal key id.
std::uint32_t sub_140857740(std::int32_t k) {
    std::uint32_t t;
    if (k == 0x40000052) return 0x7a124;
    if (k > 0x40000052) {
        std::uint32_t c = static_cast<std::uint32_t>(k - 0x400000e0);
        if (c <= 6) {
            std::uint64_t bit = 1ull << c;
            if (bit & 0x44) return 0x7a144;
            if (bit & 0x22) return 0x7a12b;
            if (bit & 0x11) return 0x7a12d;
        }
        t = static_cast<std::uint32_t>(k - 0x20);
    } else {
        if (k == 0x40000050) return 0x7a126;
        if (k == 0x40000051) return 0x7a125;
        if (k == 0x1b) return 0x7a120;
        if (k == 0x4000004f) return 0x7a127;
        if (static_cast<std::uint32_t>(k - 0x4000003a) <= 0xb)
            return static_cast<std::uint32_t>(k - 0x3ff85f07);
        t = static_cast<std::uint32_t>(k - 0x20);
        if (static_cast<std::uint32_t>(k - 0x61) <= 0x19) return t;
    }
    return (t < 0x5f) ? static_cast<std::uint32_t>(k) : 0u;
}

// 0x140857810: std::vector<T>::_M_realloc_append, sizeof(T) == 24, trivially copyable.
void sub_140857810(char** v, const void* elem) {
    char* old = v[0];
    std::uint64_t bytes = static_cast<std::uint64_t>(v[1] - old);
    std::uint64_t n =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 3) * 0xaaaaaaaaaaaaaaabull;
    if (n == 0x555555555555555ull)
        sub_140b99a30(GB_GP(const char, 0x140cc2f04));  // "vector::_M_realloc_append"
    std::uint64_t cap = n + (n != 0 ? n : 1);
    if (cap > 0x555555555555555ull) cap = 0x555555555555555ull;
    std::uint64_t nb = cap * 24;
    char* p = static_cast<char*>(sub_140af2030(nb));
    std::memcpy(p + bytes, elem, 24);
    if (bytes != 0) std::memcpy(p, old, bytes);  // call 0x1409e1470 (memcpy)
    char* fin = p + bytes + 24;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(v[2] - old));
    v[0] = p;
    v[1] = fin;
    v[2] = p + nb;
}

// 0x1408578f0
void sub_1408578f0(char* self, char* fn) {
    gt::b499::RawString a, b;
    F<std::uint32_t>(&a, 0) = 1;
    if (FnEmpty(fn, 0xc0)) sub_140b99cb0();
    FnInv<void(void*, void*)>(fn, 0xc0)(fn + 0xc0, &a);
    std::uint32_t* rdi = static_cast<std::uint32_t*>(CallP(fn, 0xe0));
    if (rdi[0] == 0) {
        if (FnEmpty(fn, 0x100)) sub_140b99cb0();
        FnInv<void(void*)>(fn, 0x100)(fn + 0x100);
    }
    F<std::uint32_t>(&b, 0) = rdi[1];
    if (FnEmpty(fn, 0xa0)) sub_140b99cb0();
    FnInv<void(void*, void*)>(fn, 0xa0)(fn + 0xa0, &b);
    bool is49 = F<std::int32_t>(self, 4) == 0x31;
    if (FnEmpty(fn, 0x40)) sub_140b99cb0();
    FnInv<void(void*, void*, void*)>(fn, 0x40)(&a, fn + 0x40, self + 8);
    StrGuard ga{&a};
    if (FnEmpty(fn, 0x60)) sub_140b99cb0();
    FnInv<void(void*, void*, void*)>(fn, 0x60)(&b, fn + 0x60, &a);
    StrGuard gb{&b};
    std::uint8_t b3f = 1, b3e = 1, b3d = 0;
    bool b3c = is49;
    if (FnEmpty(fn, 0x80)) sub_140b99cb0();
    FnInv<void(void*, void*, void*, void*, void*, void*)>(fn, 0x80)(fn + 0x80, &b, &b3f, &b3e, &b3d, &b3c);
    gb.str = nullptr;
    StrDisposeInline(&b);
    ga.str = nullptr;
    StrDisposeInline(&a);
}

namespace {
[[noreturn]] void ThrowHostUnavailable(const char* prefix, const char* name) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    {
        gt::b499::RawString s1, s2, s3;
        char tag;
        sub_140075c40(&s1, prefix, &tag);
        StrGuard g1{&s1};
        void* r = sub_140ad0ee0(&s1, name);
        sub_140ad27c0(&s2, r);
        StrGuard g2{&s2};
        r = sub_140ad0ee0(&s2, GB_GP(const char, 0x140cc2f31));  // " unavailable"
        sub_140ad27c0(&s3, r);
        StrGuard g3{&s3};
        sub_140ac60b0(ex, &s3);
    }
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}
}  // namespace

// 0x140857aa0 / 0x140857bd0: require a non-empty std::function host.
void* sub_140857aa0(char* fn, const char* name) {
    if (F<void*>(fn, 0x10) != nullptr) return fn;
    ThrowHostUnavailable(GB_GP(const char, 0x140cc2f1e), name);  // "WorldCamera: host "
}
void* sub_140857bd0(char* fn, const char* name) {
    if (F<void*>(fn, 0x10) != nullptr) return fn;
    ThrowHostUnavailable(GB_GP(const char, 0x140cc2f3e), name);  // "MapBGComponent: "
}

// 0x140857d00
bool sub_140857d00(float a, float b) {
    if (a != a) return false;
    if (0.0f > a) {
        if (b != b) return false;
        return b <= a;
    }
    if (b != b) return false;
    if (b > a) return true;
    if (a == b) return true;
    if (a == 0.0f) return b <= a;
    return false;
}

// 0x140859170: std::function<T*()>::operator()
void* sub_140859170(char* fn) {
    if (F<void*>(fn, 0x10) != nullptr) return FnInv<void*(void*)>(fn, 0)(fn);
    ThrowInvalidArgument(GB_GP(const char, 0x140cc3070));  // "Jump world particle owner unavailable"
}

// 0x1408591d0
std::uint64_t sub_1408591d0(char* self, void* a2, std::int32_t a3, float a4, float a5, float a6,
                            float a7, std::int32_t a8) {
    if (F<void*>(self, 0xd0) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc3096));  // "Jump Add caller unavailable"
    std::int32_t v38 = a3;
    std::int32_t v3c = a8;
    struct alignas(16) {
        float v[4];
        std::int32_t z;
    } blk;
    blk.v[0] = a4;
    blk.v[1] = a5;
    blk.v[2] = a6;
    blk.v[3] = a7;
    blk.z = 0;
    return F<std::uint64_t (*)(void*, void*, void*, void*, void*)>(self, 0xd8)(self + 0xc0, a2, &v38, &blk,
                                                                                &v3c);
}

// 0x1408592a0: render-object virtual initializer dispatch.
std::uint64_t sub_1408592a0(std::uint32_t* p, void* a2) {
    std::uint32_t k = *p;
    if (k == 0x51d240) return sub_14079d290(p, a2);
    if (k == 0x51d524) {
        F<std::uint8_t>(p, 0x70) = 0;
        return k;
    }
    if (k == 0x51c904) return k;
    ThrowInvalidArgument(GB_GP(const char, 0x140cc30b8));  // "Unbound render object virtual initializer"
}

namespace {
// std::map<unsigned, T*> lower_bound + exact match (header at base+hdr, root at +8).
inline char* MapFind(char* base, std::uintptr_t hdr, std::uint32_t key) {
    char* header = base + hdr;
    char* n = F<char*>(base, hdr + 8);
    if (n == nullptr) return nullptr;
    char* best = header;
    do {
        char* l = F<char*>(n, 0x10);
        char* r = F<char*>(n, 0x18);
        if (F<std::uint32_t>(n, 0x20) >= key) {
            best = n;
            n = l;
        } else {
            n = r;
        }
    } while (n != nullptr);
    if (best == header) return nullptr;
    if (key < F<std::uint32_t>(best, 0x20)) return nullptr;
    return best;
}
}  // namespace

// 0x140859330: owner lookup in std::map at owner+0x88 by self+8.
void* sub_140859330(char* self, char* owner) {
    char* n = MapFind(owner, 0x88, F<std::uint32_t>(self, 8));
    if (n != nullptr) {
        void* v = F<void*>(n, 0x28);
        if (v != nullptr) return v;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140cc30e8));  // "Orbit renderer owner unavailable"
}

// 0x1408593f0: tile below the centre of avatar `id`.
void* sub_1408593f0(std::uint32_t id, char* owner) {
    char* n = MapFind(owner, 0x168, id);
    if (n == nullptr || F<char*>(n, 0x28) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc3138));  // "Sitting avatar owner unavailable"
    char* av = F<char*>(n, 0x28);
    float x = F<float>(av, 0x28);
    float right = F<float>(av, 0x30) + x;
    float y = F<float>(av, 0x2c);
    float h = F<float>(av, 0x34);
    if (F<void*>(owner, 0x1a0) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc3110));  // "GetTileWeAreOver map owner unavailable"
    char* m = static_cast<char*>(F<void* (*)(void*)>(owner, 0x1a8)(owner + 0x190));
    float cx = (right - x) * 0.5f + x;
    if (0.0f > cx) return nullptr;
    float cy = ((h + y) - y) * 0.5f + y;
    if (0.0f > cy) return nullptr;
    std::int32_t ix = 0;
    float fx = cx * 0.03125f;
    if (fx == fx) {
        ix = 0x7fffffff;
        if (!(fx >= 2147483648.0f)) ix = static_cast<std::int32_t>(fx);
    }
    float fy = cy * 0.03125f;
    std::int32_t iy = 0;
    if (fy == fy) {
        iy = 0x7fffffff;
        if (!(fy >= 2147483648.0f)) iy = static_cast<std::int32_t>(fy);
    }
    return sub_14079bfb0(F<std::uint32_t>(m, 0), F<std::uint32_t>(m, 4), F<std::uint64_t>(m, 8), ix, iy);
}

// 0x140859fb0: validate an empty-renderer function id.
void sub_140859fb0(std::uint32_t id) {
    if (id > 0x453680) {
        if (id > 0x45cca4) {
            std::uint32_t c = id - 0x45cfc8;
            if (c <= 0x1c && ((0x11111111ull >> c) & 1)) return;
        } else if (id > 0x45cc8b) {
            if ((0x1111111ull >> ((id - 0x45cc8c) & 63)) & 1) return;
        } else if (id > 0x45bce0) {
            if (((id - 0x45c57c) & 0xfffffffbu) == 0) return;
        } else if (id > 0x45bccb) {
            if ((0x111111ull >> ((id - 0x45bccc) & 63)) & 1) return;
        }
    } else if (id > 0x453653) {
        if ((0x111111111111ull >> ((id - 0x453654) & 63)) & 1) return;
    } else {
        std::uint32_t c = id - 0x453614;
        if (c <= 0x3c && ((0x1111111111111111ull >> c) & 1)) return;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140cc3260));  // "Unknown empty renderer function"
}

namespace {
const std::int32_t* SlotFind(std::int32_t a, std::int32_t b) {
    const std::int32_t* e = GB_GP(const std::int32_t, 0x140cc4100);
    const std::int32_t* end = GB_GP(const std::int32_t, 0x140cc5b10);
    for (; e != end; e += 3)
        if (e[0] == a && e[1] == b) return e;
    ThrowInvalidArgument(GB_GP(const char, 0x140cc3280));  // "Unbound empty renderer slot"
}
}  // namespace

// 0x14085a0e0
std::uint32_t sub_14085a0e0(std::int32_t a, std::int32_t b) {
    return static_cast<std::uint32_t>(SlotFind(a, b)[2]);
}
// 0x14085a170
void sub_14085a170(const std::int32_t* a, std::int32_t b) {
    sub_140859fb0(static_cast<std::uint32_t>(SlotFind(*a, b)[2]));
}

// 0x14085a200: float property read (fallback fields when no property store).
float sub_14085a200(char* obj, std::uint32_t key) {
    void* st = F<void*>(obj, 0x38);
    if (st != nullptr) return BitsToF(sub_1407ca770(st, key));
    if (key > 0xdf8) {
        if (key == 0xe90) return F<float>(obj, 0x30);
        return F<float>(obj, key == 0xe94 ? 0x34 : 0x2c);
    }
    if (key <= 0xddf) return F<float>(obj, 0);
    switch (key - 0xde4) {
    case 0: return F<float>(obj, 0xc);
    case 4: return F<float>(obj, 0x10);
    case 8: return F<float>(obj, 0x14);
    case 12: return F<float>(obj, 0x1c);
    case 16: return F<float>(obj, 0x18);
    case 20: return F<float>(obj, 0x24);
    default: return F<float>(obj, 4);
    }
}

// 0x14085a310
std::uint64_t sub_14085a310(char* obj, std::uint32_t a2) {
    char* d = F<char*>(obj, 0x238);
    if (d == nullptr) d = obj + 8;
    if (F<std::uint8_t>(d, 0x3e) == 6) return reinterpret_cast<std::uint64_t>(d);
    std::uint64_t r = sub_1407c8080(obj, 0x3e);
    if (static_cast<std::uint32_t>(r) == 0x12) return r;
    sub_1407c7e80(obj, 8, 0x3dcccccd);
    return sub_1407c81a0(obj, 0x34, a2);
}

// 0x14085a380: returns packed {x, y}.
std::uint64_t sub_14085a380(char* obj) {
    const std::uint8_t* d = F<std::uint8_t*>(obj, 0x238);
    if (d == nullptr) d = reinterpret_cast<std::uint8_t*>(obj + 8);
    std::uint32_t bits = (static_cast<std::uint32_t>(d[0xd]) << 8) | (static_cast<std::uint32_t>(d[0xe]) << 16) |
                         d[0xc] | (static_cast<std::uint32_t>(d[0xf]) << 24);
    float x = BitsToF(bits) + 0.0f;
    std::uint32_t xb = FToBits(x);
    float y = BitsToF(sub_1407c7fe0(obj, 0x10)) - 16.0f;
    if (F<void*>(obj, 0x240) != nullptr && sub_1407c7fe0(obj, 0x38) != 0) {
        if (sub_14073eba0(F<void*>(obj, 0x240), 0) == 0x9b4) y = y - 5.0f;
    }
    return (static_cast<std::uint64_t>(FToBits(y)) << 32) | xb;
}

// 0x14085a450: returns packed {x, y} label offset.
std::uint64_t sub_14085a450(char* obj) {
    float xf = BitsToF(sub_1407c7fe0(obj, 0xc));
    float yf = BitsToF(sub_1407c7fe0(obj, 0x10));
    std::uint32_t kind = static_cast<std::uint32_t>(sub_1407c8080(obj, 0x3e));
    char* d = F<char*>(obj, 0x238);
    std::uint32_t lo;
    if (d != nullptr) {
        lo = F<std::uint8_t>(d, 0x3c);
    } else {
        lo = F<std::uint8_t>(obj, 0x44);
        d = obj + 8;
    }
    std::uint32_t hi = F<std::uint8_t>(d, 0x3d);
    float x0, x1, x2, x3;
    if (static_cast<std::uint32_t>(sub_1407c8080(obj, 0x34)) == 0) {
        x0 = x1 = x2 = x3 = -0.0f;
    } else {
        x0 = -96.0f;
        x2 = -22.0f;
        x3 = -8.0f;
        x1 = -16.0f;
    }
    if (kind == 9) {
        x1 = x0;
        x2 = -13.0f;
        x0 = 48.0f;
    } else {
        std::uint32_t id = (hi << 8) | lo;
        if (kind == 10 || id - 0x119c <= 6 || id == 0x8b0) {
            x2 = -24.0f;
            x0 = 8.0f;
        } else if (id == 0xe0c) {
            x1 = x2;
            x0 = 11.0f;
            x2 = -16.0f;
        } else if (kind == 0x15) {
            x2 = -10.0f;
            x0 = 4.0f;
            x1 = x3;
        } else if (id == 0xed8 || id == 0xf2e) {
            x2 = -5.0f;
            x0 = 8.0f;
        } else if (id == 0xe60 || id == 0x1238 || kind == 0x1d) {
            float y = yf - 8.0f;
            y = y + BitsToF(sub_1407c7fe0(obj, 0x28));
            return (static_cast<std::uint64_t>(FToBits(y)) << 32) | FToBits(xf);
        } else {
            x2 = -16.0f;
            x0 = 8.0f;
        }
    }
    float X = (x0 + xf) + x1;
    float Y = yf + x2;
    return (static_cast<std::uint64_t>(FToBits(Y)) << 32) | FToBits(X);
}

// 0x14085a660
std::uint64_t sub_14085a660(char* obj, std::uint32_t a2, float* a3) {
    sub_1407c7e80(obj, 0x64, a2);
    sub_1407c7e80(obj, 0x94, 0x3f000000);
    sub_1407c7e80(obj, 0x98, 0x3f000000);
    std::uint32_t k = static_cast<std::uint32_t>(sub_1407c8080(obj, 0x3e));
    std::uint32_t a0 = FToBits(a3[0]);
    if (a2 != 3 && k <= 0x1e) {
        if ((0x40800e00ull >> k) & 1) {
            float c = (k == 0x1e) ? -32.0f : -16.0f;
            a3[1] = c + a3[1];
        } else if ((k | 1) == 5 || (k | 2) == 3) {
            a3[1] = -16.0f + a3[1];
        }
    }
    sub_1407c7e80(obj, 0x70, a0);
    sub_1407c7e80(obj, 0x74, FToBits(a3[1]));
    sub_1407c7e80(obj, 0x68, sub_1407c7fe0(obj, 0xc));
    sub_1407c7e80(obj, 0x6c, sub_1407c7fe0(obj, 0x10));
    sub_1407c7e80(obj, 0x80, 0);
    sub_1407c7e80(obj, 0x84, 0);
    sub_140acf670(obj + 0x248, 0, F<std::uint64_t>(obj, 0x250), GB_GP(const char, 0x140cc32f0), 0);
    sub_1407c7e80(obj, 0x90, 0);
    return sub_1407c7e80(obj, 0x50, 0);
}

namespace {
// Snap v*0.5*(1/32) to a 32-unit grid as 0x140859c80 does (cvttss2si with
// explicit NaN / overflow handling).
inline float SnapGrid(float t) {
    if (t != t) return 0.0f;
    if (t >= 2147483648.0f) return 68719476736.0f;
    if (-2147483648.0f >= t) return -68719476736.0f;
    return static_cast<float>(static_cast<std::int32_t>(t)) * 32.0f;
}
}  // namespace

// 0x140859c80: sitting-avatar render position, packed {x, y}; also stored to *owner[0x200].
std::uint64_t sub_140859c80(char* self, char* owner) {
    char* n = MapFind(owner, 0x88, F<std::uint32_t>(self, 8));
    float* out = nullptr;
    char* av = nullptr;
    if (n != nullptr) {
        out = F<float*>(owner, 0x200);
        av = F<char*>(n, 0x28);
    }
    if (av == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc3210));  // "Sitting renderer owner unavailable"
    float a148 = F<float>(av, 0x148);
    float a140 = F<float>(av, 0x140);
    float a13c = F<float>(av, 0x13c);
    float a144 = F<float>(av, 0x144);
    float d6 = a148 - a140;
    float s0 = a140 + a148;
    float s1 = a13c + a144;
    float d2 = a144 - a13c;
    float g5 = SnapGrid(s0 * 0.5f * 0.03125f);
    float g0 = SnapGrid((s1 * 0.5f) * 0.03125f);
    std::uint32_t sat = F<std::uint8_t>(av, 0x13a);
    float y = d6 * 0.5f + g5;
    float x = d2 * 0.5f + g0;
    if (out != nullptr) {
        out[0] = g0;
        out[1] = y;
    }
    std::int32_t e = 10 - static_cast<std::int32_t>(sat * 8);
    y = y - 2.0f;
    float rx = static_cast<float>(e) * F<float>(self, 0x64);
    y = y + 10.0f;
    rx = rx + x;
    char* t = static_cast<char*>(sub_1408593f0(F<std::uint32_t>(av, 0xdc), owner));
    if (t == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc3238));  // "Sitting selected tile unavailable"
    std::uint16_t id = F<std::uint16_t>(t, 0x14);
    if (id == 0xda || id == 0x814 || id == 0x1160) {
        y = y + 1.0f;
    } else if (id == 0x1142) {
        y = y + 2.0f;
    } else if (id == 0x28c) {
        rx = rx + static_cast<float>(static_cast<std::int32_t>((0u - sat) & 0xcu) - 6);
    } else if (id == 0x640) {
        y = y + 2.0f;
        rx = rx + static_cast<float>(static_cast<std::int32_t>((0u - sat) & 0xau) - 5);
    }
    if (out != nullptr) {
        out[0] = rx;
        out[1] = y;
    }
    return (static_cast<std::uint64_t>(FToBits(y)) << 32) | FToBits(rx);
}

// 0x14085a7f0: build the visual-host std::function bundle around a new
// make_shared'd state object (control block 0x180 bytes, vtable 0x140cc5d40).
char* sub_14085a7f0(char* out, void* a2) {
    char* blk = static_cast<char*>(sub_140af2030(0x180));
    int* use = &F<int>(blk, 8);
    F<std::uint64_t>(blk, 8) = 0x100000001ull;
    F<void*>(blk, 0) = GB_GP(void, 0x140cc5d40);
    char* obj = blk + 0x10;
    std::memset(obj, 0, 0x170);  // call 0x1409e1248 (memset)
    F<char*>(blk, 0xb8) = blk + 0xa8;
    F<char*>(blk, 0xc0) = blk + 0xa8;
    F<char*>(blk, 0x108) = blk + 0xf8;
    F<char*>(blk, 0x110) = blk + 0xf8;
    F<char*>(blk, 0xd0) = obj;
    F<std::uint64_t>(blk, 0xd8) = 0;
    F<void*>(blk, 0xe0) = GB_G(void*, 0x140cc5e00);
    F<void*>(blk, 0xe8) = GB_GP(void, 0x1408541c0);
    F<void*>(blk, 0x18) = a2;
    F<std::uint64_t>(out, 0x30) = 0;
    F<void*>(out, 0) = a2;
    F<std::uint64_t>(out, 8) = 0;
    F<std::uint64_t>(out, 0x38) = 0;
    F<std::uint64_t>(out, 0x50) = 0;
    F<std::uint64_t>(out, 0x58) = 0;
    std::memset(out + 0x20, 0, 0x10);
    std::memset(out + 0x40, 0, 0x10);
    F<void*>(out, 0x10) = GB_G(void*, 0x140cc5e08);
    F<void*>(out, 0x18) = GB_GP(void, 0x140854e50);
    if (__atomic_fetch_add(use, 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
    alignas(16) char tmp[0x20];
    std::memset(tmp, 0, 0x20);
    char* lam;
    {
        struct Pad {
            char* blk;
            char* out;
            bool armed;
            ~Pad() {
                if (armed) {
                    sub_1400057b0(blk);
                    sub_140191790(out);
                    sub_1400057b0(blk);
                }
            }
        } pad{blk, out, true};
        lam = static_cast<char*>(sub_140af2030(0x10));
        pad.armed = false;
    }
    F<char*>(lam, 0) = obj;
    F<char*>(lam, 8) = blk;
    if (__atomic_fetch_add(use, 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
    // swap the new functor into out+0x20 and destroy the previous one
    std::memcpy(tmp, out + 0x20, 0x20);
    F<char*>(out, 0x20) = lam;
    F<std::uint64_t>(out, 0x28) = 0;
    F<void*>(out, 0x30) = GB_G(void*, 0x140cc5e10);
    F<void*>(out, 0x38) = GB_GP(void, 0x140854e20);
    using Mgr = bool(void*, void*, std::int32_t);
    Mgr* old = F<Mgr*>(tmp, 0x10);
    if (old != nullptr) old(tmp, tmp, 3);
    for (int i = 0; i < 2; ++i) {
        if (F<std::uint64_t>(blk, 8) == 0x100000001ull) {
            F<std::uint64_t>(blk, 8) = 0;
            GB_VCALL(void(void*), blk, 0x10)(blk);
            GB_VCALL(void(void*), blk, 0x18)(blk);
        } else if (__atomic_sub_fetch(use, 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(blk);
        }
    }
    return out;
}

// 0x1408595e0: orbiting effect around an avatar (camera sprite submit).
void sub_1408595e0(char* self, std::uint8_t a2, std::uint32_t a3, std::uint32_t a4, char* owner) {
    if (F<void*>(owner, 0x10) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc3159));  // "Orbit App owner unavailable"
    char* app = static_cast<char*>(F<void* (*)(void*)>(owner, 0x18)(owner));
    if (F<std::int32_t>(app, 8) <= 0x20) return;
    float f78 = BitsToF(sub_14073e870(self + 0x78));
    float f7c = BitsToF(sub_14073e870(self + 0x7c));
    if (a2 != 0) {
        if (f7c > f78) return;
    } else {
        if (f78 >= f7c) return;
    }
    std::uint32_t v68;
    float x8, x7;
    if (a3 == 0) {
        x8 = BitsToF(sub_14073e870(self + 0x54));
        v68 = 9;
        x7 = GB_GP(const float, 0x140cc5b20)[a3];
    } else if (a3 == 1) {
        x8 = BitsToF(sub_14073e870(self + 0x54));
        v68 = 0x18;
        x7 = GB_GP(const float, 0x140cc5b20)[a3];
    } else if (a3 == 2) {
        if (F<void*>(owner, 0x30) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140cc3178));  // "Orbit base clock owner unavailable"
        std::uint32_t* clk = static_cast<std::uint32_t*>(F<void* (*)(void*)>(owner, 0x38)(owner + 0x20));
        v68 = ((*clk / 200u) & 1u) | 0xau;
        x8 = BitsToF(sub_14073e870(self + 0x54));
        x7 = GB_GP(const float, 0x140cc5b20)[a3];
    } else {
        x8 = BitsToF(sub_14073e870(self + 0x54));
        v68 = 0xc;
        x7 = -32.0f;
    }
    {
        float r14 = BitsToF(sub_14073e870(self + 0x58));
        float f68 = BitsToF(sub_14073e870(self + 0x68));
        x7 = f68 * x7 + r14;
    }
    std::uint32_t avid = F<std::uint32_t>(sub_140859330(self, owner), 0xdc);
    if (avid != 0) {
        char* n = MapFind(owner, 0x168, avid);
        if (n == nullptr || F<char*>(n, 0x28) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140cc31a0));  // "Orbit avatar owner unavailable"
        char* av = F<char*>(n, 0x28);
        char* tile = static_cast<char*>(sub_14079c8e0(F<float>(av, 0x28), F<float>(av, 0x2c), F<float>(av, 0x30),
                                                      F<float>(av, 0x34), owner + 0x190));
        if (tile != nullptr) {
            char* r = static_cast<char*>(sub_140859330(self, owner));
            std::uint16_t tid = F<std::uint16_t>(tile, 0x14);
            if (F<std::uint8_t>(r, 0x138) == 9 && (tid == 0x118 || tid == 0x4e8)) return;
            if (F<std::uint8_t>(r, 0x139) != 0) {
                std::uint16_t coord;
                if (F<void*>(owner, 0x1f0) != nullptr) {
                    char* key = tile;
                    coord = F<std::uint16_t (*)(void*, void*)>(owner, 0x1f8)(owner + 0x1e0, &key);
                } else {
                    char* header = owner + 0x1b8;
                    char* m = F<char*>(owner, 0x1c0);
                    char* best = header;
                    if (m == nullptr)
                        ThrowInvalidArgument(GB_GP(const char, 0x140cc31c0));  // "Orbit tile coordinate storage unavailable"
                    do {
                        char* l = F<char*>(m, 0x10);
                        char* rr = F<char*>(m, 0x18);
                        if (F<std::uint64_t>(m, 0x20) < reinterpret_cast<std::uint64_t>(tile)) {
                            m = rr;
                        } else {
                            best = m;
                            m = l;
                        }
                    } while (m != nullptr);
                    if (best == header || reinterpret_cast<std::uint64_t>(tile) < F<std::uint64_t>(best, 0x20))
                        ThrowInvalidArgument(GB_GP(const char, 0x140cc31c0));
                    coord = F<std::uint16_t>(best, 0x28);
                }
                x8 = BitsToF(sub_14079bf70(tile, coord));
                float d = (tid == 0x644) ? -4.0f : -8.0f;
                x7 = d + x7;
            }
        }
    }
    if (a4 != 0 && static_cast<std::uint8_t>(a4) <= 0xe0) return;
    std::uint32_t r12 = sub_14073e870(self + 0x64);
    float x6 = BitsToF(r12);
    float x2 = BitsToF(sub_14073e870(self + 0x78));
    float x0 = 1.0f - x2 * x2;
    float x9 = x0 * ((a2 != 0) ? 0.25f : -0.25f);
    float f68 = BitsToF(sub_14073e870(self + 0x68));
    float x3, lo, hi, sc;
    if ((a3 & 0xfffffffdu) == 0) {
        float t = x2 * 24.0f;
        float m = x9 * x6;
        x3 = x6 * t;
        lo = m + x6;
        hi = m + f68;
        sc = GB_GP(const float, 0x140cc5b10)[a3];
    } else {
        float t = x2 * 20.0f;
        x3 = t * x6;
        if (a3 == 1) {
            lo = x9 + x6;
            hi = x9 + f68;
            sc = GB_GP(const float, 0x140cc5b10)[a3];
        } else {
            float m = x9 * x6;
            lo = m + x6;
            hi = m + f68;
            sc = 0.5f;
        }
    }
    x3 = x3 + x8;
    Vec2f pos{lo * sc, hi * sc};
    Vec2f p2{x3, x7};
    if (F<void*>(owner, 0x110) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc31f0));  // "Orbit camera owner unavailable"
    char* cam_fn = owner + 0x100;
    if (F<void* (*)(void*)>(owner, 0x118)(cam_fn) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc31f0));
    std::uint32_t esi = sub_14073e870(self + 0x60);
    std::uint32_t ebx, eax, r8;
    float fz;
    if (a3 == 0) {
        ebx = 0xffffffe1u;
        fz = 0.0f;
        eax = 2;
        r8 = 0xd;
    } else {
        ebx = sub_14073e870(self + 0x6c);
        if (a3 == 3) {
            fz = BitsToF(sub_14073e870(self + 0x78)) * 45.0f;
            r8 = 0xd;
            eax = 1;
        } else {
            fz = 0.0f;
            eax = 2;
            r8 = (a3 == 1) ? 1u : 0xdu;
        }
    }
    std::uint64_t p2b, posb;
    std::memcpy(&p2b, &p2, 8);
    std::memcpy(&posb, &pos, 8);
    sub_1407a6a30(esi, v68, r8, p2b, posb, eax, ebx, fz, 0, 0, cam_fn);
}

namespace {
// Argument view passed to 0x1408556e0 (pointer + element count).
struct ArgSpan {
    void* data;
    std::uint64_t count;
};
inline char* PortraitAvatar(char* owner, std::uint32_t* key) {
    if (F<void*>(owner, 0x10) == nullptr) sub_140b99cb0();
    return static_cast<char*>(F<void* (*)(void*, std::uint32_t*)>(owner, 0x18)(owner, key));
}
inline char* PortraitDbEntry(char* db_owner, std::uint64_t idx) {
    char* db = F<char*>(db_owner, 8);
    if (db == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc2fc0));  // "Portrait item metadata unavailable"
    char* b = F<char*>(db, 8);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(db, 0x10) - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= n) ThrowInvalidArgument(GB_GP(const char, 0x140cc2fc0));
    return b + idx * 0x118;
}
}  // namespace

// 0x140857d50: render the avatar portrait (scripted hooks via 0x1408556e0,
// native fallbacks otherwise).
void sub_140857d50(char* self, std::uint32_t id, char* owner) {
    std::uint32_t idv = id;
    char* v_d0 = owner;
    char* v_d8 = owner;
    alignas(16) unsigned char buf[0x38];
    ArgSpan span;
    F<std::uint32_t>(self, 0x3c) = id;
    std::uint32_t k90 = id;
    std::uint32_t p = sub_1407ca770(PortraitAvatar(owner, &k90), 0xdd4);
    F<std::uint32_t>(buf, 0) = 0;
    F<std::uint32_t>(self, 0x38) = ((p >> 20) & 2u) | ((p >> 22) & 1u);
    F<std::uint64_t>(self, 0x54) = 0x3f19999a3f19999aull;
    span = {buf, 1};
    if (!sub_1408556e0(v_d8, 0x338994, &span)) sub_1407a78e0(self, 0, owner + 0x128);
    span = {buf, 1};
    F<std::uint32_t>(buf, 0) = idv;
    sub_1408556e0(v_d8, 0xaa8e8, &span);
    float x10 = F<float>(self, 0x58);
    std::uint32_t k98 = idv;
    std::uint32_t r12 = sub_1407ca770(PortraitAvatar(v_d0, &k98), 0xde0);
    std::uint32_t k94 = idv;
    std::uint8_t bp = F<std::uint8_t>(OwnerOr(PortraitAvatar(v_d0, &k94)), 0xe10);
    std::uint32_t k9c = idv;
    std::uint32_t v88 = sub_1407ca770(PortraitAvatar(v_d0, &k9c), 0xddc);
    std::uint32_t r9 = v88;
    {
        char* n = MapFind(owner, 0x1b0, idv);
        char* fx = (n != nullptr) ? F<char*>(n, 0x28) : nullptr;
        if (fx == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc2f58));  // "Portrait effect owner unavailable"
        char** it = F<char**>(fx, 0x170);
        char** end = F<char**>(fx, 0x178);
        for (; it != end; ++it) {
            char* e = *it;
            if (e == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc2f80));  // "Portrait effect object unavailable"
            F<std::uint32_t>(e, 8) = idv;
            F<std::uint32_t>(e, 4) = F<std::uint32_t>(owner, 0xf30);
            F<std::uint32_t>(e, 0x64) = F<std::uint32_t>(self, 0x54);
            F<std::uint32_t>(e, 0x68) = F<std::uint32_t>(self, 0x58);
        }
    }
    std::uint32_t v8c = r9;
    std::uint8_t v87 = (bp != 0);
    float x6 = 5.0f * x10 + BitsToF(r12);
    void* closA[2] = {&v_d0, &idv};
    void* closB[7] = {closA, self, &v_d8, &v88, &v87, &v8c, owner};
    if (F<void*>(owner, 0x1e8) == nullptr) sub_140b99cb0();
    char* items = static_cast<char*>(F<void* (*)(void*)>(owner, 0x1f0)(owner + 0x1d8));
    auto avA = [&](std::uint32_t* slot) -> char* {
        *slot = *static_cast<std::uint32_t*>(closA[1]);
        return OwnerOr(PortraitAvatar(*static_cast<char**>(closA[0]), slot));
    };
    std::uint32_t ka0, ka4, ka8, kb0, kb4, kb8, kbc, kc0, kc4, kc8, kcc, kac;
    if (F<std::uint16_t>(avA(&ka0), 8) == 0x10a4 || F<std::uint16_t>(avA(&ka4), 8) == 0x10c0) {
        char* o = avA(&kac);
        x6 = x6 - 6.0f;
        std::uint32_t x7 = F<std::uint32_t>(self, 0x44);
        std::uint32_t w8 = F<std::uint16_t>(o, 8);
        F<std::uint32_t>(buf, 0) = v88;
        F<float>(buf, 4) = x6;
        F<std::uint32_t>(buf, 8) = w8;
        F<std::uint32_t>(buf, 0xc) = x7;
        F<std::uint32_t>(buf, 0x10) = v87;
        span = {buf, 5};
        if (!sub_1408556e0(v_d8, 0x338fe4, &span))
            sub_140861560(self, BitsToF(v8c), x6, w8, x7, v87, owner);
        return;
    }
    ka8 = idv;
    if (F<std::uint8_t>(OwnerOr(PortraitAvatar(v_d0, &ka8)), 0xe0a) == 0) {
        kb0 = idv;
        if ((F<std::uint8_t>(OwnerOr(PortraitAvatar(v_d0, &kb0)), 0xdd4) & 0x24) == 0) {
            if (F<void*>(owner, 0xf0) == nullptr) sub_140b99cb0();
            char* cam_fn = owner + 0xe0;
            void* cam = F<void* (*)(void*)>(owner, 0xf8)(cam_fn);
            span = {nullptr, 0};
            sub_1408556e0(v_d8, 0xa868c, &span);
            float x7 = -16.0f * x10 + x6;
            F<std::uint32_t>(buf, 0) = F<std::uint32_t>(self, 0x68);
            F<std::uint64_t>(buf, 4) = 0;
            F<std::uint32_t>(buf, 0xc) = v88;
            F<float>(buf, 0x10) = x7;
            F<std::uint32_t>(buf, 0x14) = F<std::uint32_t>(self, 0x54);
            F<float>(buf, 0x18) = x10;
            F<std::uint32_t>(buf, 0x1c) = 2;
            F<std::uint32_t>(buf, 0x20) = F<std::uint32_t>(self, 0x40);
            F<std::uint32_t>(buf, 0x24) = 0;
            F<std::uint64_t>(buf, 0x28) = 0;
            F<std::uint32_t>(buf, 0x30) = v87;
            F<std::uint32_t>(buf, 0x34) = 0;
            span = {buf, 0xe};
            if (!sub_1408556e0(v_d8, 0x2f56dc, &span)) {
                if (cam == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc2fa3));  // "Portrait camera unavailable"
                Vec2f pr{BitsToF(v8c), x7};
                std::uint64_t prb;
                std::memcpy(&prb, &pr, 8);
                sub_1407a6a30(F<std::uint32_t>(self, 0x68), 0, 0, prb, F<std::uint64_t>(self, 0x54), 2,
                              F<std::uint32_t>(self, 0x40), 0.0f, 0, v87, cam_fn);
            }
        }
    }
    // 0x1408581e1
    span = {nullptr, 0};
    sub_1408556e0(v_d8, 0xa7d74, &span);
    if (sub_14073eba0(PortraitDbEntry(items, F<std::uint16_t>(avA(&kb4), 8)), 0x1c) == 0xd)
        sub_140855810(closB, x6);
    kb8 = idv;
    {
        char* o = OwnerOr(PortraitAvatar(v_d0, &kb8));
        if ((F<std::uint8_t>(o, 0xdd6) & 1) == 0 || F<std::int32_t>(self, 0x4c) == 0) {
            std::uint32_t x7 = F<std::uint32_t>(self, 0x40);
            std::uint32_t x8 = F<std::uint32_t>(self, 0x44);
            F<std::uint32_t>(buf, 0) = v88;
            F<float>(buf, 4) = x6;
            F<std::uint32_t>(buf, 8) = x7;
            F<std::uint32_t>(buf, 0xc) = x8;
            F<std::uint32_t>(buf, 0x10) = v87;
            F<std::uint32_t>(buf, 0x14) = 0;
            span = {buf, 6};
            if (!sub_1408556e0(v_d8, 0x339424, &span))
                sub_1407cbb80(self, BitsToF(v8c), x6, x7, x8, v87, 0, owner);
        }
    }
    // 0x140858305
    span = {nullptr, 0};
    sub_1408556e0(v_d8, 0xa7d74, &span);
    std::int32_t r15 = sub_14073eba0(PortraitDbEntry(items, F<std::uint16_t>(avA(&kbc), 0xe)), 0x1c);
    span = {nullptr, 0};
    sub_1408556e0(v_d8, 0xa7d74, &span);
    std::uint32_t r14, ebp;
    {
        std::uint16_t w = F<std::uint16_t>(avA(&kc0), 0xe);
        if (F<void*>(owner, 0xf48) != nullptr) {
            F<std::uint32_t>(buf, 0) = w;
            F<void (*)(void*, void*)>(owner, 0xf50)(owner + 0xf38, buf);
        }
        void* db = F<void*>(items, 8);
        if (db == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc2fe8));  // "Portrait safe metadata unavailable"
        void* e = sub_140793310(db, w);
        if (e == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc3010));  // "Portrait safe metadata pointer unavailable"
        r14 = sub_14073ead0(e, 0x36);
    }
    span = {nullptr, 0};
    sub_1408556e0(v_d8, 0xa7d74, &span);
    {
        std::uint16_t w = F<std::uint16_t>(avA(&kc4), 8);
        if (F<void*>(owner, 0xf48) != nullptr) {
            F<std::uint32_t>(buf, 0) = w;
            F<void (*)(void*, void*)>(owner, 0xf50)(owner + 0xf38, buf);
        }
        void* db = F<void*>(items, 8);
        if (db == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc2fe8));
        void* e = sub_140793310(db, w);
        if (e == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc3010));
        ebp = sub_14073ead0(e, 0x36);
    }
    span = {nullptr, 0};
    sub_1408556e0(v_d8, 0xa7d74, &span);
    std::int32_t kind = sub_14073eba0(PortraitDbEntry(items, F<std::uint16_t>(avA(&kc8), 8)), 0x1c);
    std::int32_t mode;
    r14 &= 0x2000;
    if (r14 != 0 && (ebp & 0x2000) != 0) {
        mode = (kind != 0xd) ? 2 : -1;
    } else if (r14 == 0 && (ebp & 0x2000) != 0) {
        mode = (kind != 0xd) ? 2 : -1;
    } else if (kind == 0xd) {
        mode = -1;
    } else if (r14 == 0 && static_cast<std::uint32_t>(r15 - 0xf) <= 2) {
        mode = 1;
    } else {
        mode = 0;
        sub_140855810(closB, x6);
    }
    // 0x140858627
    {
        char* o = avA(&kcc);
        char* r9p = owner + 0x2f8;
        std::uint32_t x7 = F<std::uint32_t>(self, 0x44);
        std::uint32_t w = F<std::uint16_t>(o, 0xe);
        sub_140372740(r9p, owner);
        F<std::uint32_t>(buf, 0) = v88;
        F<float>(buf, 4) = x6;
        F<std::uint32_t>(buf, 8) = w;
        F<std::uint32_t>(buf, 0xc) = x7;
        F<std::uint32_t>(buf, 0x10) = v87;
        span = {buf, 5};
        if (!sub_1408556e0(v_d8, 0x33995c, &span))
            sub_140862570(self, BitsToF(v8c), x6, w, x7, v87, r9p);
        if (mode == 1) sub_140855810(closB, x6);
    }
    // 0x1408586fb
    {
        F<std::uint32_t>(buf, 0) = *static_cast<std::uint32_t*>(closA[1]);
        char* o = OwnerOr(PortraitAvatar(*static_cast<char**>(closA[0]), reinterpret_cast<std::uint32_t*>(buf)));
        char* r9p = owner + 0xa08;
        std::uint32_t x7 = F<std::uint32_t>(self, 0x44);
        std::uint32_t w = F<std::uint16_t>(o, 0);
        sub_140372740(r9p, owner);
        F<std::uint32_t>(buf, 0) = v88;
        F<float>(buf, 4) = x6;
        F<std::uint32_t>(buf, 8) = w;
        F<std::uint32_t>(buf, 0xc) = x7;
        F<std::uint32_t>(buf, 0x10) = v87;
        span = {buf, 5};
        if (!sub_1408556e0(v_d8, 0x33a0a0, &span))
            sub_1408640d0(self, BitsToF(v8c), x6, w, x7, v87, r9p);
        if (mode == 2) sub_140855810(closB, x6);
    }
    // 0x1408587c9
    {
        std::uint32_t x7 = F<std::uint32_t>(self, 0x44);
        F<std::uint32_t>(buf, 0) = v88;
        F<float>(buf, 4) = x6;
        F<std::uint32_t>(buf, 8) = x7;
        F<std::uint32_t>(buf, 0xc) = v87;
        span = {buf, 4};
        if (!sub_1408556e0(v_d8, 0x33a744, &span)) sub_1408651d0(self, BitsToF(v8c), x6, x7, v87, owner);
    }
}

// 0x14085b1f0: std::function invoker forwarding to 0x14085aa70.
std::uint64_t sub_14085b1f0(void** functor, void* a2) {
    return sub_14085aa70(*functor, a2);
}

}  // namespace gt::world

GB_HOOK(0x1408559e0, gt::world::sub_1408559e0)
GB_HOOK(0x140855c80, gt::world::sub_140855c80)
GB_HOOK(0x140855d00, gt::world::sub_140855d00)
GB_HOOK(0x140855ee0, gt::world::sub_140855ee0)
GB_HOOK(0x140855f40, gt::world::sub_140855f40)
GB_HOOK(0x140855fa0, gt::world::sub_140855fa0)
GB_HOOK(0x140856090, gt::world::sub_140856090)
GB_HOOK(0x140856110, gt::world::sub_140856110)
GB_HOOK(0x140856140, gt::world::sub_140856140)
GB_HOOK(0x140856280, gt::world::sub_140856280)
GB_HOOK(0x140856cf0, gt::world::sub_140856cf0)
GB_HOOK(0x140856eb0, gt::world::sub_140856eb0)
GB_HOOK(0x140856f80, gt::world::sub_140856f80)
GB_HOOK(0x1408570c0, gt::world::sub_1408570c0)
GB_HOOK(0x140857740, gt::world::sub_140857740)
GB_HOOK(0x140857810, gt::world::sub_140857810)
GB_HOOK(0x1408578f0, gt::world::sub_1408578f0)
GB_HOOK(0x140857aa0, gt::world::sub_140857aa0)
GB_HOOK(0x140857bd0, gt::world::sub_140857bd0)
GB_HOOK(0x140857d00, gt::world::sub_140857d00)
GB_HOOK(0x140859170, gt::world::sub_140859170)
GB_HOOK(0x1408591d0, gt::world::sub_1408591d0)
GB_HOOK(0x1408592a0, gt::world::sub_1408592a0)
GB_HOOK(0x140859330, gt::world::sub_140859330)
GB_HOOK(0x1408593f0, gt::world::sub_1408593f0)
GB_HOOK(0x140859fb0, gt::world::sub_140859fb0)
GB_HOOK(0x14085a0e0, gt::world::sub_14085a0e0)
GB_HOOK(0x14085a170, gt::world::sub_14085a170)
GB_HOOK(0x14085a200, gt::world::sub_14085a200)
GB_HOOK(0x14085a310, gt::world::sub_14085a310)
GB_HOOK(0x14085a380, gt::world::sub_14085a380)
GB_HOOK(0x14085a450, gt::world::sub_14085a450)
GB_HOOK(0x14085a660, gt::world::sub_14085a660)
GB_HOOK(0x14085b1f0, gt::world::sub_14085b1f0)
GB_HOOK(0x140859c80, gt::world::sub_140859c80)
GB_HOOK(0x14085a7f0, gt::world::sub_14085a7f0)
GB_HOOK(0x1408595e0, gt::world::sub_1408595e0)
GB_HOOK(0x140857d50, gt::world::sub_140857d50)
