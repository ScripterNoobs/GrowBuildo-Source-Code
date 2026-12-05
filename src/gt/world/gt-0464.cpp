// Batch gt-0464 (index 463): 0x1407a72e0 .. 0x1407aa051.
// Accessory / colour / particle-emitter helpers of the world renderer and the
// pet launch / V2 emitter-pool helpers.  Translated from the assembly
// (out/cache/text.dis, rebuild-asm/text/chunks/14079e630.asm), cross-checked
// with Hex-Rays.  Exception strings are the original literals (GB_GP).
//
// Emitter objects: byte buffer selected by Buf(e) = e+0x160 ? *(e+0x160) : e,
// field offsets bounds-checked against 0x15c ("Emitter field bounds").
// std::function members are used inline: manager at +0x10 (null = empty),
// invoker at +0x18, called with the address of the storage (+0x00).
// Maps: std::map<uint32_t, T*> (_Rb_tree: header +0x08 from the map base,
// root +0x10, node key +0x20, value +0x28, left +0x10, right +0x18).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_463_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140ac61e0(void* exc);                                        // ~runtime_error()
void* sub_140aec1b0(void* node);                                      // std::_Rb_tree_decrement

// game code
std::uint64_t sub_14073e870(void* p);
std::uint64_t sub_14079ce00(void* self, std::uint64_t off, std::uint32_t value);
std::uint64_t sub_14079d940(void* self, void* src);
char* sub_1407a7190(void* self, void* ctx);
std::uint64_t sub_1407a6a30(std::uint32_t a1, std::uint32_t a2, std::uint32_t a3, std::uint64_t pos,
                            std::uint64_t a5, std::int32_t a6, std::int32_t a7, std::int32_t a8,
                            std::uint64_t a9, std::int32_t a10, void* a11);
std::uint64_t sub_14079bfb0(std::uint32_t a1, std::uint32_t a2, std::uint64_t a3, std::int32_t tx,
                            std::int32_t ty);
std::uint32_t sub_1405c44d0(std::uint32_t from, std::uint32_t to, float t);
std::uint32_t sub_1405c4660(std::uint32_t a1, std::uint32_t color);
std::uint64_t sub_14085a170(std::uint32_t* item, std::uint32_t a2);
float sub_1407a5010(void* self, void* fn);
std::uint64_t sub_1407a2570(void* dst, void* src, int op);  // _M_manager of the 0x1407a9ab0 functor
std::uint64_t sub_1407a4bd0(void* functor);                 // _M_invoker of the 0x1407a9ab0 functor

// this batch (called through the original entries)
std::uint32_t sub_1407a7e70(char* e, std::uint64_t off);
std::uint32_t sub_1407a7ee0(char* e, std::uint64_t off, std::uint32_t value);
void sub_1407a7fa0(char* e);
std::uint64_t sub_1407a8530(char* e, std::uint32_t kind, std::uint32_t* pos, float a4, std::int32_t a5,
                            char* ctx);
char* sub_1407a9610(std::uint32_t* item, std::uint32_t key2, char* ctx);
std::uint32_t sub_1407a9c20(char* self, std::uint32_t kind, std::uint64_t* pos, float a4, std::int32_t a5,
                            char* ctx);
}

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::runtime_error(msg)   (typeinfo pointer read from 0x140d06aa0)
[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

template <class T>
inline T Load(const char* p, std::uint64_t off) {
    T v;
    __builtin_memcpy(&v, p + off, sizeof(T));
    return v;
}

template <class T>
inline void Store(char* p, std::uint64_t off, T v) {
    __builtin_memcpy(p + off, &v, sizeof(T));
}

// Emitter byte buffer: the external buffer at +0x160 when present, else the object.
inline char* Buf(char* e) {
    char* b = GB_FIELD(char*, e, 0x160);
    return b != nullptr ? b : e;
}

// _Rb_tree lower_bound on a uint32 key (key at node +0x20); returns hdr when
// no node has key >= k.
inline char* LowerBound(char* hdr, char* x, std::uint32_t k) {
    char* y = hdr;
    while (x != nullptr) {
        if (GB_FIELD(std::uint32_t, x, 0x20) < k) {
            x = GB_FIELD(char*, x, 0x18);
        } else {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        }
    }
    return y;
}

// Value of an exact match, or null.
inline char* FindValue(char* hdr, char* root, std::uint32_t k) {
    if (root == nullptr) return nullptr;
    char* n = LowerBound(hdr, root, k);
    if (n == hdr || k < GB_FIELD(std::uint32_t, n, 0x20)) return nullptr;
    return GB_FIELD(char*, n, 0x28);
}

inline bool Empty(const char* fn) { return GB_FIELD(void*, fn, 0x10) == nullptr; }

template <class Sig>
inline Sig* Invoker(const char* fn) {
    return GB_FIELD(Sig*, fn, 0x18);
}

struct ByteStore {
    std::uint8_t off;
    std::uint8_t val;
};

// 0x1407a7fa0 store sequence (offset, byte); each store re-selects the buffer.
constexpr ByteStore kResetStores[] = {
    {0x60, 0x00}, {0x61, 0x00}, {0x62, 0x00}, {0x63, 0x00}, {0x28, 0x00}, {0x20, 0x00}, {0x24, 0x00},
    {0x25, 0x00}, {0x26, 0x00}, {0x27, 0x00}, {0x1c, 0x00}, {0x1d, 0x00}, {0x1e, 0x00}, {0x1f, 0x00},
    {0x14, 0x00}, {0x15, 0x00}, {0x16, 0x00}, {0x17, 0x00}, {0x10, 0x00}, {0x11, 0x00}, {0x12, 0x00},
    {0x13, 0x00}, {0x0c, 0x00}, {0x0d, 0x00}, {0x0e, 0x00}, {0x0f, 0x00}, {0x08, 0x00}, {0x09, 0x00},
    {0x0a, 0x00}, {0x0b, 0x00}, {0x04, 0x00}, {0x05, 0x00}, {0x06, 0x00}, {0x07, 0x00}, {0x3c, 0x00},
    {0x38, 0x00}, {0x39, 0x00}, {0x3a, 0x00}, {0x3b, 0x00}, {0x34, 0x00}, {0x35, 0x00}, {0x36, 0x00},
    {0x37, 0x00}, {0x30, 0x00}, {0x31, 0x00}, {0x32, 0x00}, {0x33, 0x00}, {0x18, 0x01}, {0x19, 0x00},
    {0x1a, 0x00}, {0x1b, 0x00}, {0x2c, 0x00}, {0x2d, 0x00}, {0x2e, 0x00}, {0x2f, 0x00}, {0x40, 0x00},
    {0x41, 0x00}, {0x42, 0x80}, {0x43, 0x3f}, {0x44, 0x00}, {0x45, 0x00}, {0x46, 0x80}, {0x47, 0x3f},
    {0x48, 0x00}, {0x49, 0x00}, {0x4a, 0x80}, {0x4b, 0x3f}, {0x4c, 0x01}, {0x4d, 0x00}, {0x4e, 0x00},
    {0x4f, 0x00}, {0x58, 0x00}, {0x59, 0x00}, {0x5a, 0x80}, {0x5b, 0x3f}, {0x5c, 0x00}, {0x5d, 0x00},
    {0x5e, 0x80}, {0x5f, 0x3f},
};
static_assert(sizeof(kResetStores) / sizeof(kResetStores[0]) == 79);

// 0x1407a9030: stores between the two table loops.
constexpr ByteStore kClearStoresA[] = {
    {0x28, 0x00}, {0x20, 0x00}, {0x24, 0x00}, {0x25, 0x00}, {0x26, 0x00}, {0x27, 0x00},
    {0x1c, 0x00}, {0x1d, 0x00}, {0x1e, 0x00}, {0x1f, 0x00}, {0x3c, 0x00},
};
// 0x1407a9030: stores after the second table loop.
constexpr ByteStore kClearStoresB[] = {
    {0x18, 0x01}, {0x19, 0x00}, {0x1a, 0x00}, {0x1b, 0x00}, {0x2c, 0x00}, {0x2d, 0x00}, {0x2e, 0x00},
    {0x2f, 0x00}, {0x40, 0x00}, {0x41, 0x00}, {0x42, 0x80}, {0x43, 0x3f}, {0x44, 0x00}, {0x45, 0x00},
    {0x46, 0x80}, {0x47, 0x3f}, {0x48, 0x00}, {0x49, 0x00}, {0x4a, 0x80}, {0x4b, 0x3f}, {0x4c, 0x01},
    {0x4d, 0x00}, {0x4e, 0x00}, {0x4f, 0x00}, {0x58, 0x00}, {0x59, 0x00}, {0x5a, 0x80}, {0x5b, 0x3f},
    {0x5c, 0x00}, {0x5d, 0x00}, {0x5e, 0x80}, {0x5f, 0x3f}, {0x64, 0x00}, {0x65, 0x00}, {0x66, 0x00},
    {0x67, 0x00}, {0xa4, 0x00}, {0xa5, 0x00}, {0xa6, 0x00}, {0xa7, 0x00},
};

// Zeroes the four bytes of every field listed in [p, end) (int32 offsets,
// sign-extended, bounds-checked like the field accessors).
inline void ClearFieldTable(char* e, const std::int32_t* p, const std::int32_t* end) {
    do {
        std::int64_t off = *p;
        if (static_cast<std::uint64_t>(off + 4) > 0x15c) ThrowRuntimeError(GB_GP(const char, 0x140caff56));
        Buf(e)[off] = 0;
        Buf(e)[off + 1] = 0;
        Buf(e)[off + 2] = 0;
        ++p;
        Buf(e)[off + 3] = 0;
    } while (p != end);
}

// RAII for a std::function built on the stack: destroy_functor on scope exit.
struct StackFunctionGuard {
    gt::world::B463StdFunction* fn;
    ~StackFunctionGuard() {
        if (fn->manager != nullptr)
            reinterpret_cast<std::uint64_t (*)(void*, void*, int)>(fn->manager)(fn, fn, 3);
    }
};

}  // namespace

namespace gt::world {

// 0x1407a72e0: accessory metadata manager (std::function at +0xb0).
std::uint64_t AccessoryMetadataManager(char* self) {
    if (Empty(self + 0xb0)) ThrowRuntimeError(GB_GP(const char, 0x140cafda8));
    return Invoker<std::uint64_t(void*)>(self + 0xb0)(self + 0xb0);
}

// 0x1407a7350: App owner (std::function at +0x00): its int at +8 > 32.
bool AccessoryAppOwnerCheck(char* self) {
    if (Empty(self)) ThrowRuntimeError(GB_GP(const char, 0x140cafdd0));
    char* app = Invoker<char*(void*)>(self)(self);
    return GB_FIELD(std::int32_t, app, 0x8) > 0x20;
}

// 0x1407a73c0: accessory surface setup.
std::uint64_t AccessorySetupSurface(char* self, std::uint16_t id, std::uint8_t refresh, char* ctx) {
    std::uint64_t r = sub_14073e870(self + 0x60);
    if (static_cast<std::uint32_t>(r) != 0) return r;
    if (Empty(ctx + 0x248)) ThrowRuntimeError(GB_GP(const char, 0x140cafdf0));
    std::uint16_t key = id;
    std::uint8_t flag = 0;
    std::uint32_t surf =
        Invoker<std::uint32_t(void*, std::uint16_t*, std::uint8_t*)>(ctx + 0x248)(ctx + 0x248, &key, &flag);
    sub_14079ce00(self, 0x60, surf);
    if (Empty(ctx + 0x288)) ThrowRuntimeError(GB_GP(const char, 0x140cafe18));
    std::uint32_t s = surf;
    std::int32_t w = 0x20;
    std::int32_t h = 0x20;
    Invoker<void(void*, std::uint32_t*, std::int32_t*, std::int32_t*)>(ctx + 0x288)(ctx + 0x288, &s, &w, &h);
    r = sub_14079d940(self, ctx + 0x208);
    if (refresh == 0) return r;
    char* o = sub_1407a7190(self, ctx);
    std::uint32_t m = static_cast<std::uint32_t>(sub_14073e870(self + 0x74));
    std::uint32_t x;
    if (!Empty(o + 0xe0))
        x = Invoker<std::uint32_t(void*)>(o + 0xe0)(o + 0xe0);
    else
        x = GB_FIELD(std::uint32_t, o, 0xd8);
    x |= m;
    GB_FIELD(std::uint32_t, o, 0xd8) = x;
    if (Empty(o + 0x100)) return x;
    std::uint32_t t = x;
    return Invoker<std::uint64_t(void*, std::uint32_t*)>(o + 0x100)(o + 0x100, &t);
}

// 0x1407a7560: active timing owner (std::function +0x20, then +0x308).
std::uint64_t AccessoryActiveTiming(char* self) {
    if (Empty(self + 0x20) || Empty(self + 0x308)) ThrowRuntimeError(GB_GP(const char, 0x140cafe40));
    Invoker<void(void*)>(self + 0x20)(self + 0x20);
    if (Empty(self + 0x308)) sub_140b99cb0();
    return Invoker<std::uint64_t(void*)>(self + 0x308)(self + 0x308);
}

// 0x1407a75f0: camera owner (std::function at +0x100), must be non-null.
void* AccessoryCameraOwner(char* self) {
    void* r = nullptr;
    if (!Empty(self + 0x100)) r = Invoker<void*(void*)>(self + 0x100)(self + 0x100);
    if (r == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafe70));
    return r;
}

// 0x1407a7670: forwards to 0x1407a6a30 with the owner's id/position words.
std::uint64_t AccessoryDraw(char* self, float x, float y, std::uint32_t a4, std::uint32_t a5, std::int32_t a6,
                            std::int32_t a7, char* a8) {
    std::uint64_t pos = static_cast<std::uint64_t>(__builtin_bit_cast(std::uint32_t, x)) |
                        (static_cast<std::uint64_t>(__builtin_bit_cast(std::uint32_t, y)) << 32);
    return sub_1407a6a30(GB_FIELD(std::uint32_t, self, 0x60), a4, a5, pos, Load<std::uint64_t>(self, 0x64), 2, a6,
                         0, 0, a7, a8 + 0x100);
}

// 0x1407a76f0: GetTileWeAreOver: tile under the centre of the avatar's rect.
std::uint64_t GetTileWeAreOver(std::uint32_t netId, char* ctx) {
    char* p = FindValue(ctx + 0x168, GB_FIELD(char*, ctx, 0x170), netId);
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafec0));
    float x0 = GB_FIELD(float, p, 0x28);
    float y0 = GB_FIELD(float, p, 0x2c);
    float h = GB_FIELD(float, p, 0x34);
    float x1 = GB_FIELD(float, p, 0x30) + x0;
    if (Empty(ctx + 0x190)) ThrowRuntimeError(GB_GP(const char, 0x140cafe98));
    char* map = Invoker<char*(void*)>(ctx + 0x190)(ctx + 0x190);
    float cx = (x1 - x0) * 0.5f + x0;
    if (0.0f > cx) return 0;
    float y1 = h + y0;
    float cy = (y1 - y0) * 0.5f + y0;
    if (0.0f > cy) return 0;
    std::uint32_t a1 = GB_FIELD(std::uint32_t, map, 0x0);
    std::uint32_t a2 = GB_FIELD(std::uint32_t, map, 0x4);
    std::uint64_t a3 = GB_FIELD(std::uint64_t, map, 0x8);
    float fx = cx * 0.03125f;
    std::int32_t tx = 0;
    if (!__builtin_isnan(fx)) {
        tx = 0x7fffffff;
        if (fx < 2147483648.0f) tx = static_cast<std::int32_t>(fx);
    }
    float fy = cy * 0.03125f;
    std::int32_t ty = 0;
    if (!__builtin_isnan(fy)) {
        ty = 0x7fffffff;
        if (fy < 2147483648.0f) ty = static_cast<std::int32_t>(fy);
    }
    return sub_14079bfb0(a1, a2, a3, tx, ty);
}

// 0x1407a78e0: resolve the render colour of a tile/item into self+0x40..0x50.
std::uint64_t ResolveColor(char* self, std::uint32_t color, char* ctx) {
    char* hdr = ctx + 0x88;
    char* root = GB_FIELD(char*, ctx, 0x90);
    if (root == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafee8));
    std::uint32_t k = GB_FIELD(std::uint32_t, self, 0x3c);
    char* p = FindValue(hdr, root, k);
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafee8));

    std::uint32_t c = 0xffffff;
    if (GB_FIELD(std::int32_t, self, 0x38) <= 1) c = GB_FIELD(std::uint32_t, p, 0x14c);
    GB_FIELD(std::uint32_t, self, 0x40) = c;
    if (GB_FIELD(std::uint8_t, p, 0x138) == 0x16) c = 0x6464ffff;
    Store<std::uint64_t>(self, 0x44, ~0ull);
    GB_FIELD(std::uint32_t, self, 0x4c) = color;
    GB_FIELD(std::uint32_t, self, 0x40) = c;
    GB_FIELD(std::uint32_t, self, 0x50) = GB_FIELD(std::uint32_t, p, 0x150);
    std::uint32_t flags = GB_FIELD(std::uint32_t, p, 0xd4);
    if ((flags & 0x10000u) == 0) {
        char** end = GB_FIELD(char**, p, 0x178);
        for (char** it = GB_FIELD(char**, p, 0x170); it != end; ++it) {
            char* fx = *it;
            if (fx == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140caff10));
            std::uint32_t v = GB_FIELD(std::uint32_t, fx, 0x6c);
            if (v != 0xffffffffu) Store<std::uint64_t>(self, 0x40, static_cast<std::uint64_t>(v) * 0x100000001ull);
            if (GB_FIELD(std::uint8_t, fx, 0x70) == 0) v = color;
            if (color == 0) color = v;
        }
    }
    if (color != 0) {
        GB_FIELD(std::uint32_t, self, 0x48) = color;
        if (GB_FIELD(std::int32_t, p, 0x130) != 0) GB_FIELD(std::uint32_t, self, 0x40) = GB_FIELD(std::uint32_t, p, 0x134);
    } else {
        if (GB_FIELD(std::int32_t, p, 0x130) != 0) GB_FIELD(std::uint32_t, self, 0x40) = GB_FIELD(std::uint32_t, p, 0x134);
        if ((flags & 0x1000u) != 0 || GB_FIELD(std::uint16_t, p, 0x16) == 0x4c0) {
            GB_FIELD(std::uint32_t, self, 0x44) = 0x808080ffu;
            color = 0x808080ffu;
        }
    }

    char* q = FindValue(hdr, root, k);
    if (q == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafee8));
    if (color == 0) {
        if ((GB_FIELD(std::uint8_t, q, 0xd6) & 1) != 0) {
            color = 0x2dd96fffu;
        } else {
            std::int32_t until = GB_FIELD(std::int32_t, q, 0x154);
            if (Empty(ctx + 0x20) || Empty(ctx + 0x40) || Empty(ctx + 0x60))
                ThrowRuntimeError(GB_GP(const char, 0x140caff30));
            Invoker<void(void*)>(ctx + 0x20)(ctx + 0x20);
            if (Empty(ctx + 0x40)) sub_140b99cb0();
            std::int32_t t = Invoker<std::int32_t(void*)>(ctx + 0x40)(ctx + 0x40);
            if (Empty(ctx + 0x60)) sub_140b99cb0();
            std::int32_t now = Invoker<std::int32_t(void*, std::int32_t*)>(ctx + 0x60)(ctx + 0x60, &t);
            std::int32_t left = until - now;
            char* root2 = GB_FIELD(char*, ctx, 0x90);
            if (left > 0) {
                float f;
                if (left <= 0xc7)
                    f = static_cast<float>(left) / 200.0f;
                else
                    f = 1.0f;
                char* r = FindValue(hdr, root2, GB_FIELD(std::uint32_t, self, 0x3c));
                if (r == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafee8));
                std::uint32_t c2 = sub_1405c44d0(GB_FIELD(std::uint32_t, self, 0x40), GB_FIELD(std::uint32_t, r, 0x158), f);
                GB_FIELD(std::uint32_t, self, 0x44) = c2;
                GB_FIELD(std::uint32_t, self, 0x40) = c2;
            } else if (root2 == nullptr) {
                ThrowRuntimeError(GB_GP(const char, 0x140cafee8));
            }
            char* r = FindValue(hdr, root2, GB_FIELD(std::uint32_t, self, 0x3c));
            if (r == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cafee8));
            if (GB_FIELD(std::uint8_t, r, 0x138) != 6) return reinterpret_cast<std::uint64_t>(r);
            Store<std::uint64_t>(self, 0x40, 0xdcf0c8ffdcf0c8ffull);
            return 0xdcf0c8ffdcf0c8ffull;
        }
    }
    GB_FIELD(std::uint32_t, self, 0x44) = color;
    GB_FIELD(std::uint32_t, self, 0x40) = color;
    std::uint32_t res = sub_1405c4660(GB_FIELD(std::uint32_t, q, 0x150), color);
    GB_FIELD(std::uint32_t, self, 0x50) = res;
    return res;
}

// 0x1407a7db0: move *v towards target by step, clamping at target.
void MoveTowards(float* v, float target, float step) {
    float x = *v;
    if (x > target) {
        x = x - step;
        *v = x;
        if (target > x) *v = target;
    } else {
        x = x + step;
        *v = x;
        if (x > target) *v = target;
    }
}

// 0x1407a7df0: move *v towards 0 by step, clamping at 0.
void MoveTowardsZero(float* v, float step) {
    float x = *v;
    if (x > 0.0f) {
        x = x - step;
        *v = x;
        if (0.0f > x) GB_FIELD(std::uint32_t, v, 0) = 0;
    } else {
        x = x + step;
        *v = x;
        if (x > 0.0f) GB_FIELD(std::uint32_t, v, 0) = 0;
    }
}

// 0x1407a7e70: emitter field read (u32 at offset).
std::uint32_t EmitterGetField(char* e, std::uint64_t off) {
    if (off + 4 > 0x15c) ThrowRuntimeError(GB_GP(const char, 0x140caff56));
    return Load<std::uint32_t>(Buf(e), off);
}

// 0x1407a7ee0: emitter field write, byte by byte; returns value >> 24.
std::uint32_t EmitterSetField(char* e, std::uint64_t off, std::uint32_t value) {
    if (off + 4 > 0x15c) ThrowRuntimeError(GB_GP(const char, 0x140caff56));
    Buf(e)[off] = static_cast<char>(value);
    Buf(e)[off + 1] = static_cast<char>(value >> 8);
    Buf(e)[off + 2] = static_cast<char>(value >> 16);
    Buf(e)[off + 3] = static_cast<char>(value >> 24);
    return value >> 24;
}

// 0x1407a7fa0: reset the emitter parameter block.
void EmitterResetParams(char* e) {
    for (const ByteStore& s : kResetStores) Buf(e)[s.off] = static_cast<char>(s.val);
}

// 0x1407a8530: start an emitter of the given kind at pos.
std::uint64_t EmitterStart(char* e, std::uint32_t kind, std::uint32_t* pos, float scale, std::int32_t flag,
                           char* ctx) {
    if (Empty(ctx)) ThrowRuntimeError(GB_GP(const char, 0x140caff70));
    Invoker<void(void*)>(ctx)(ctx);
    Buf(e)[1] = static_cast<char>(flag);
    sub_1407a7fa0(e);
    Buf(e)[0] = 1;
    sub_1407a7ee0(e, 0x60, kind);
    sub_1407a7ee0(e, 0x4, pos[0]);
    sub_1407a7ee0(e, 0x8, pos[1]);
    std::uint64_t last = sub_1407a7ee0(e, 0x14, __builtin_bit_cast(std::uint32_t, scale));

    auto SF = [e](std::uint64_t off, std::uint32_t v) { return static_cast<std::uint64_t>(sub_1407a7ee0(e, off, v)); };
    auto B1 = [e](std::uint64_t off) { Buf(e)[off] = 1; };

    switch (kind) {
        case 0:
        case 0x27:
            // rax still holds the jump-table target computed by the dispatch.
            return reinterpret_cast<std::uint64_t>(GB_GP(char, 0x1407a8798));
        case 1:
        case 2:
        case 3:
        case 4: {
            SF(0x1c, 1);
            std::uint32_t odd = kind & 0xfffffffdu;
            std::uint32_t k2 = kind - 2;
            SF(0x4c, 10);
            SF(0x24, 0x47c34f80u);
            SF(0x2c, 0);
            if (k2 <= 1) {
                SF(0x40, 0);
                if (odd == 1) {
                    SF(0x44, 0);
                    return SF(0x48, 0x3f800000u);
                }
                SF(0x44, 0x3f800000u);
                return SF(0x48, 0);
            }
            SF(0x40, 0x3f800000u);
            if (odd != 1) {
                SF(0x44, 0x3f800000u);
                return SF(0x48, 0x3f800000u);
            }
            SF(0x44, 0);
            return SF(0x48, 0);
        }
        case 5:
            SF(0x1c, 0);
            B1(0x20);
            SF(0x24, 0);
            B1(0x28);
            SF(0x2c, 0);
            SF(0x30, 0x3dcccccdu);
            SF(0xc, 0);
            return SF(0x10, 0xc1800000u);
        case 6:
            SF(0x1c, 0);
            B1(0x20);
            SF(0x24, 0x44164000u);
            SF(0x2c, 0);
            SF(0x30, 0x441dc000u);
            SF(0xc, 0);
            return SF(0x10, 0xc1a00000u);
        case 7:
        case 10:
        case 0x22:
            SF(0x1c, 1);
            if (kind == 7) SF(0x4c, 8);
            SF(0x24, 0x461c3c00u);
            return SF(0x2c, 0);
        case 8:
            B1(0x20);
            SF(0x24, 0x3f800000u);
            SF(0x2c, 0);
            return SF(0x30, 0x3e4ccccdu);
        case 9:
            B1(0x20);
            B1(0x28);
            SF(0x2c, 0);
            return SF(0x30, 0x3d4ccccdu);
        case 11:
            SF(0x4c, 4);
            B1(0x20);
            B1(0x28);
            SF(0x2c, 0);
            return SF(0x30, 0);
        case 12:
        case 13:
        case 14:
        case 0x23: {
            std::uint32_t n = 10;
            if (kind != 12) n = static_cast<std::uint32_t>(kind == 0x23) + 1;
            SF(0x1c, 1);
            SF(0x4c, n);
            SF(0x24, 0x47c34f80u);
            return SF(0x2c, 0);
        }
        case 15: {
            SF(0x4c, 1);
            B1(0x20);
            B1(0x28);
            SF(0x2c, 0);
            SF(0xc, 0);
            SF(0x10, 0xc1900000u);
            SF(0x34, 0x3c75c28fu);
            SF(0x38, 0x3d4ccccdu);
            if (Empty(ctx + 0x20)) ThrowRuntimeError(GB_GP(const char, 0x140caff98));
            std::uint32_t lo = 0x3c75c28fu;
            std::uint32_t hi = 0x3d4ccccdu;
            float r = Invoker<float(void*, std::uint32_t*, std::uint32_t*)>(ctx + 0x20)(ctx + 0x20, &lo, &hi);
            SF(0x30, __builtin_bit_cast(std::uint32_t, r));
            char* b = Buf(e);
            b[0x3c] = 1;
            return reinterpret_cast<std::uint64_t>(b);
        }
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
            SF(0x1c, 0);
            B1(0x20);
            if (kind > 0x1a) SF(0x4c, 2);
            SF(0x24, 0x44164000u);
            SF(0x2c, 0);
            SF(0x30, 0x3d4ccccdu);
            SF(0xc, 0);
            return SF(0x10, 0xc1500000u);
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
            SF(0x1c, 2);
            SF(0x4c, 7);
            B1(0x28);
            SF(0x2c, 0);
            SF(0xc, 0);
            SF(0x10, 0xc1800000u);
            return SF(0x30, 0x3dcccccdu);
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1f:
            B1(0x20);
            B1(0x28);
            B1(0x3c);
            if (kind == 0x18) {
                SF(0x34, 0x3f4ccccdu);
                return SF(0x38, 0x40000000u);
            }
            SF(0x34, 0x3cf5c28fu);
            return SF(0x38, 0x3e19999au);
        case 0x20:
            B1(0x3c);
            SF(0x34, 0x3f99999au);
            SF(0x38, 0x41000000u);
            B1(0x28);
            B1(0x20);
            SF(0x4c, 1);
            [[fallthrough]];
        case 0x21:
            B1(0x28);
            B1(0x20);
            SF(0x30, 0x3dcccccdu);
            return SF(0x4c, 2);
        case 0x24:
            return SF(0x1c, 1);
        case 0x25:
            B1(0x20);
            SF(0x4c, 1);
            SF(0x30, 0x3e99999au);
            SF(0x2c, 0);
            return SF(0x24, 0x40a00000u);
        case 0x26:
            B1(0x20);
            B1(0x28);
            SF(0x4c, 1);
            SF(0x30, 0);
            return SF(0x2c, 0);
        case 0x28:
            B1(0x20);
            B1(0x28);
            SF(0x4c, 1);
            B1(0x3c);
            SF(0x34, 0x3e4ccccdu);
            SF(0x38, 0x3f000000u);
            return SF(0x2c, 0);
        case 0x29:
            B1(0x20);
            B1(0x28);
            SF(0x4c, 4);
            SF(0x30, 0x3d4ccccdu);
            return SF(0x2c, 0);
        default:
            return last;
    }
}

// 0x1407a8ec0: initialise a render-parameter block; returns 1.0f bits (left in eax).
std::uint64_t InitRenderParams(char* p) {
    Store<std::uint64_t>(p, 0x3c, 0);
    Store<std::uint64_t>(p, 0x44, 0);
    Store<std::uint64_t>(p, 0xa0, 0x3f8000003f800000ull);
    Store<std::uint64_t>(p, 0xac, 0x3f8000003f800000ull);
    Store<std::uint64_t>(p, 0xb4, 0x3f8000003f800000ull);
    Store<std::uint64_t>(p, 0xbc, 0x3f8000003f800000ull);
    Store<std::uint64_t>(p, 0x7c, 0);
    Store<std::uint64_t>(p, 0x84, 0x3f80000000000000ull);
    Store<std::uint16_t>(p, 0x11c, 0);
    Store<std::uint64_t>(p, 0x8c, 0x3f8000003f800000ull);
    Store<std::uint64_t>(p, 0x94, 0x000000003f800000ull);
    Store<std::uint64_t>(p, 0x120, 0x3f80000000000000ull);
    Store<std::uint32_t>(p, 0x60, 0);
    Store<std::uint32_t>(p, 0x70, 0);
    Store<std::uint64_t>(p, 0x58, 0);
    Store<std::uint64_t>(p, 0x4c, 0);
    Store<std::uint64_t>(p, 0x68, 0);
    Store<std::uint8_t>(p, 0x54, 0);
    Store<std::uint8_t>(p, 0x64, 0);
    Store<std::uint8_t>(p, 0x74, 0);
    Store<std::uint8_t>(p, 0x9c, 0);
    Store<std::uint8_t>(p, 0xa8, 0);
    Store<std::uint8_t>(p, 0xc4, 0);
    Store<std::uint32_t>(p, 0x118, 0);
    Store<std::uint32_t>(p, 0x128, 0x3f800000u);
    Store<std::uint32_t>(p, 0x104, 0x3f800000u);
    Store<std::uint8_t>(p, 0xd8, 0);
    Store<std::uint64_t>(p, 0xdc, 0);
    Store<std::uint8_t>(p, 0xe4, 0);
    Store<std::uint32_t>(p, 0xe8, 0);
    Store<std::uint8_t>(p, 0xec, 0);
    Store<std::uint64_t>(p, 0xc8, 0);
    Store<std::uint64_t>(p, 0xd0, 0x0000000200000000ull);
    Store<std::uint8_t>(p, 0x100, 0);
    Store<std::uint16_t>(p, 0x12c, 0);
    Store<std::uint32_t>(p, 0x4, 0);
    Store<std::uint32_t>(p, 0x24, 0);
    Store<std::uint32_t>(p, 0x170, 0);
    Store<std::uint64_t>(p, 0x140, 0);
    Store<std::uint32_t>(p, 0x148, 0);
    Store<std::uint8_t>(p, 0x13c, 0);
    Store<std::uint32_t>(p, 0x138, 0);
    Store<std::uint64_t>(p, 0x130, 0);
    Store<std::uint64_t>(p, 0xf0, 0);
    Store<std::uint64_t>(p, 0xf8, 0x0000000100000000ull);
    return 0x3f800000u;
}

// 0x1407a9030: clear the emitter, including the two field tables at
// 0x140cb08c0 (24 offsets) and 0x140cb0880 (13 offsets).
char* EmitterClear(char* e) {
    e[0] = 0;
    ClearFieldTable(e, GB_GP(const std::int32_t, 0x140cb08c0), GB_GP(const std::int32_t, 0x140cb0920));
    for (const ByteStore& s : kClearStoresA) Buf(e)[s.off] = static_cast<char>(s.val);
    ClearFieldTable(e, GB_GP(const std::int32_t, 0x140cb0880), GB_GP(const std::int32_t, 0x140cb08b4));
    for (const ByteStore& s : kClearStoresB) Buf(e)[s.off] = static_cast<char>(s.val);
    return e;
}

// 0x1407a9540: clothing particle avatar (map at ctx+0x08) for item->id (+8),
// notifying the std::function at ctx+0x110.
char* ClothingParticleAvatar(std::uint32_t* item, char* ctx) {
    char* root = GB_FIELD(char*, ctx, 0x10);
    if (root != nullptr) {
        std::uint32_t k = item[2];
        char* n = LowerBound(ctx + 0x8, root, k);
        if (n != ctx + 0x8 && k >= GB_FIELD(std::uint32_t, n, 0x20)) {
            char* v = GB_FIELD(char*, n, 0x28);
            if (v != nullptr) {
                if (Empty(ctx + 0x110)) return v;
                std::uint32_t t = k;
                Invoker<void(void*, std::uint32_t*, char*)>(ctx + 0x110)(ctx + 0x110, &t, v);
                return GB_FIELD(char*, n, 0x28);
            }
        }
    }
    ThrowRuntimeError(GB_GP(const char, 0x140cb0068));
}

// 0x1407a9610: embedded emitter keyed by (item->id, key2) (map at ctx+0x38).
char* ClothingParticleEmitter(std::uint32_t* item, std::uint32_t key2, char* ctx) {
    char* x = GB_FIELD(char*, ctx, 0x40);
    if (x != nullptr) {
        char* hdr = ctx + 0x38;
        std::uint32_t k1 = item[2];
        char* y = hdr;
        while (x != nullptr) {
            std::uint32_t nk = GB_FIELD(std::uint32_t, x, 0x20);
            if (nk >= k1 && (nk != k1 || GB_FIELD(std::uint32_t, x, 0x24) >= key2)) {
                y = x;
                x = GB_FIELD(char*, x, 0x10);
            } else {
                x = GB_FIELD(char*, x, 0x18);
            }
        }
        if (y != hdr) {
            std::uint32_t nk = GB_FIELD(std::uint32_t, y, 0x20);
            if (k1 >= nk && (nk != k1 || key2 >= GB_FIELD(std::uint32_t, y, 0x24))) {
                char* v = GB_FIELD(char*, y, 0x28);
                if (v != nullptr) return v;
            }
        }
    }
    ThrowRuntimeError(GB_GP(const char, 0x140cb0098));
}

namespace {
// Rebuilt on the stack by 0x1407a96d0 from 0x140cb0ad0 / 0x140cb0ae0.
constexpr std::uint32_t kClothEmitterKey[5] = {0x170, 0xaf4, 0x83c, 0x83c, 0x14};
constexpr std::int32_t kClothEmitterExpect[5] = {0, 0x1a, 0xf, 0, 0};

inline void StopEmitter(char* em) {
    Buf(em)[0] = 0;
    sub_1407a7ee0(em, 0x60, 0);
    sub_1407a7ee0(em, 0x64, 0);
    sub_1407a7fa0(em);
}
}  // namespace

// 0x1407a96d0: stop the clothing particle emitter(s) of an item.
std::uint64_t ClothingParticleStop(std::uint32_t* item, char* ctx) {
    std::uint32_t id = item[0];
    int idx;
    if (id == 0x51cabc) {
        idx = 2;
    } else if (id > 0x51cabc) {
        if (id == 0x51d2d4) {
            idx = 3;
        } else {
            idx = 4;
            if (id != 0x51d5b8) return sub_14085a170(item, 0x7c);
        }
    } else {
        if (id == 0x51c994) {
            idx = 0;
        } else {
            idx = 1;
            if (id != 0x51ca28) return sub_14085a170(item, 0x7c);
        }
        if (Empty(ctx + 0x60)) ThrowRuntimeError(GB_GP(const char, 0x140cb00c8));
        char* app = Invoker<char*(void*)>(ctx + 0x60)(ctx + 0x60);
        if (!(GB_FIELD(std::int32_t, app, 0x8) > 0x20)) return reinterpret_cast<std::uint64_t>(app);
    }
    std::uint32_t keys[5] = {kClothEmitterKey[0], kClothEmitterKey[1], kClothEmitterKey[2], kClothEmitterKey[3],
                             kClothEmitterKey[4]};
    std::int32_t expect[5] = {kClothEmitterExpect[0], kClothEmitterExpect[1], kClothEmitterExpect[2],
                              kClothEmitterExpect[3], kClothEmitterExpect[4]};
    char* em = sub_1407a9610(item, keys[idx], ctx);
    std::int32_t want = expect[idx];
    if (want != 0) {
        std::uint32_t got = sub_1407a7e70(em, 0x60);
        if (static_cast<std::uint32_t>(want) != got) return got;
    }
    StopEmitter(em);
    if (idx == 3) {
        char* em2 = sub_1407a9610(item, 0x6e0, ctx);
        StopEmitter(em2);
    }
    return 0;
}

// 0x1407a9ab0: game-time value through 0x1407a5010 with a {ctx} functor.
float V2GameTiming(char* self, char* ctx) {
    if (Empty(ctx + 0x20) || Empty(ctx + 0x160)) ThrowRuntimeError(GB_GP(const char, 0x140cb0138));
    B463StdFunction fn;
    fn.storage[0] = ctx;
    fn.storage[1] = nullptr;
    fn.manager = reinterpret_cast<void*>(&sub_1407a2570);
    fn.invoker = reinterpret_cast<void*>(&sub_1407a4bd0);
    StackFunctionGuard guard{&fn};
    return sub_1407a5010(self, &fn);
}

}  // namespace gt::world

namespace gt::avatar {

// 0x1407a98f0: pet launch point X word.
std::uint32_t PetLaunchPointX(PetLaunchPointRef* ref) {
    if (ref->emitter != nullptr) return sub_1407a7e70(ref->emitter, ref->field);
    if (ref->storage == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb00f0));
    return ref->storage[0];
}

// 0x1407a9970: pet launch point Y word.
std::uint32_t PetLaunchPointY(PetLaunchPointRef* ref) {
    if (ref->emitter != nullptr) return sub_1407a7e70(ref->emitter, static_cast<std::uint32_t>(ref->field + 4));
    if (ref->storage == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb00f0));
    return ref->storage[1];
}

// 0x1407a99f0: V2 emitter address by id (map at ctx+0x338).
char* V2EmitterAddress(std::uint32_t id, char* ctx) {
    char* v = FindValue(ctx + 0x338, GB_FIELD(char*, ctx, 0x340), id);
    if (v == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb0118));
    return v;
}

// 0x1407a9ba0: V2 field write (byte by byte); returns value >> 24.
std::uint32_t V2SetField(char* p, std::uint64_t off, std::uint32_t value) {
    if (off > 0x170) ThrowRuntimeError(GB_GP(const char, 0x140cb0159));
    p[off] = static_cast<char>(value);
    p[off + 1] = static_cast<char>(value >> 8);
    p[off + 2] = static_cast<char>(value >> 16);
    p[off + 3] = static_cast<char>(value >> 24);
    return value >> 24;
}

// 0x1407a9c20: start an emitter from the 32-slot pool of self (pool map at
// ctx+0x308, key self+0x48): first idle slot, else the one with the smallest
// age (+0x18); returns the slot index or -1.
std::uint32_t V2PoolStartEmitter(char* self, std::uint32_t kind, std::uint64_t* pos, float scale, std::int32_t flag,
                                 char* ctx) {
    char** pool = reinterpret_cast<char**>(FindValue(ctx + 0x308, GB_FIELD(char*, ctx, 0x310),
                                                     GB_FIELD(std::uint32_t, self, 0x48)));
    if (pool == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb0170));
    std::int32_t best = 9999;
    std::uint32_t bestIdx = 0xffffffffu;
    std::uint32_t slot = 0;
    bool idle = false;
    for (std::uint64_t i = 0; i != 0x20; ++i) {
        char* em = pool[i];
        if (em == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb0198));
        char* b = Buf(em);
        if (*b == 0) {
            slot = static_cast<std::uint32_t>(i);
            idle = true;
            break;
        }
        std::int32_t age = GB_FIELD(std::int32_t, b, 0x18);
        if (best > age) {
            best = age;
            bestIdx = static_cast<std::uint32_t>(i);
        }
    }
    if (!idle) {
        if (bestIdx == 0xffffffffu) return bestIdx;
        slot = bestIdx;
    }
    std::uint64_t p = *pos;
    sub_1407a8530(pool[slot], kind, reinterpret_cast<std::uint32_t*>(&p), scale, flag, ctx + 0x210);
    return slot;
}

// 0x1407a9dc0: launch a pet emitter and point it at the launch point.
void PetLaunch(char* self, std::uint32_t kind, std::uint64_t** from, PetLaunchPointRef* to, char* ctx) {
    if (kind == 0) return;
    if (*from == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb00f0));
    std::uint64_t p = **from;
    std::uint32_t slot = sub_1407a9c20(self, kind, &p, 0.0f, 0, ctx);
    char* root = GB_FIELD(char*, ctx, 0x340);
    if (root == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb01c0));
    std::uint32_t k = slot * 0x15cu + GB_FIELD(std::uint32_t, self, 0x48);
    char* em = FindValue(ctx + 0x338, root, k);
    if (em == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb01c0));
    std::uint32_t x;
    if (to->emitter != nullptr) {
        x = sub_1407a7e70(to->emitter, to->field);
    } else {
        if (to->storage == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb00f0));
        x = to->storage[0];
    }
    sub_1407a7ee0(em, 0x50, x);
    std::uint32_t y;
    if (to->emitter != nullptr) {
        y = sub_1407a7e70(to->emitter, static_cast<std::uint32_t>(to->field + 4));
    } else {
        if (to->storage == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb00f0));
        y = to->storage[1];
    }
    sub_1407a7ee0(em, 0x54, y);
}

}  // namespace gt::avatar

namespace gt::world {

// 0x1407a9fa0: std::map<uint32_t, ...>::_M_get_insert_unique_pos(k);
// out[0] = x (null when the key exists), out[1] = parent / existing node.
void** MapGetInsertUniquePos(void** out, char* map, std::uint32_t k) {
    char* x = GB_FIELD(char*, map, 0x10);
    char* y;
    std::uint32_t key;
    char* j;
    if (x != nullptr) {
        bool comp;
        for (;;) {
            key = GB_FIELD(std::uint32_t, x, 0x20);
            comp = k < key;
            char* next = comp ? GB_FIELD(char*, x, 0x10) : GB_FIELD(char*, x, 0x18);
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        j = x;
        if (!comp) goto check;
    } else {
        x = map + 0x8;
    }
    if (x == GB_FIELD(char*, map, 0x18)) {
        out[1] = x;
        out[0] = nullptr;
        return out;
    }
    y = x;
    j = static_cast<char*>(sub_140aec1b0(x));
    key = GB_FIELD(std::uint32_t, j, 0x20);
check:
    if (key < k) {
        j = nullptr;
    } else {
        y = nullptr;
    }
    out[1] = y;
    out[0] = j;
    return out;
}

}  // namespace gt::world

GB_HOOK(0x1407a72e0, gt::world::AccessoryMetadataManager)
GB_HOOK(0x1407a7350, gt::world::AccessoryAppOwnerCheck)
GB_HOOK(0x1407a73c0, gt::world::AccessorySetupSurface)
GB_HOOK(0x1407a7560, gt::world::AccessoryActiveTiming)
GB_HOOK(0x1407a75f0, gt::world::AccessoryCameraOwner)
GB_HOOK(0x1407a7670, gt::world::AccessoryDraw)
GB_HOOK(0x1407a76f0, gt::world::GetTileWeAreOver)
GB_HOOK(0x1407a78e0, gt::world::ResolveColor)
GB_HOOK(0x1407a7db0, gt::world::MoveTowards)
GB_HOOK(0x1407a7df0, gt::world::MoveTowardsZero)
GB_HOOK(0x1407a7e70, gt::world::EmitterGetField)
GB_HOOK(0x1407a7ee0, gt::world::EmitterSetField)
GB_HOOK(0x1407a7fa0, gt::world::EmitterResetParams)
GB_HOOK(0x1407a8530, gt::world::EmitterStart)
GB_HOOK(0x1407a8ec0, gt::world::InitRenderParams)
GB_HOOK(0x1407a9030, gt::world::EmitterClear)
GB_HOOK(0x1407a9540, gt::world::ClothingParticleAvatar)
GB_HOOK(0x1407a9610, gt::world::ClothingParticleEmitter)
GB_HOOK(0x1407a96d0, gt::world::ClothingParticleStop)
GB_HOOK(0x1407a98f0, gt::avatar::PetLaunchPointX)
GB_HOOK(0x1407a9970, gt::avatar::PetLaunchPointY)
GB_HOOK(0x1407a99f0, gt::avatar::V2EmitterAddress)
GB_HOOK(0x1407a9ab0, gt::world::V2GameTiming)
GB_HOOK(0x1407a9ba0, gt::avatar::V2SetField)
GB_HOOK(0x1407a9c20, gt::avatar::V2PoolStartEmitter)
GB_HOOK(0x1407a9dc0, gt::avatar::PetLaunch)
GB_HOOK(0x1407a9fa0, gt::world::MapGetInsertUniquePos)
