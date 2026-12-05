// Batch gt-0490 (index 489): 0x1408246a0 .. 0x140826390 (world / tiles).
// Tile metadata accessors that throw std::logic_error / std::runtime_error,
// gt::(anonymous)::acceptsSteam (0x1408248f0) and std::function forwarding
// helpers.  Translated from the assembly (rebuild-asm chunk 14081ad10.asm),
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_489_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()

// game code
void* sub_14079bfb0(std::uint32_t a, std::uint32_t b, std::uint64_t c, std::uint32_t x,
                    std::uint32_t y);
std::uint8_t sub_1407b1a10(void* tile, std::uint64_t zero, std::uint64_t db, std::uint32_t a4,
                           std::uint64_t ctx);
std::int32_t sub_14073eba0(void* rec, std::uint64_t kind);
std::uint32_t sub_140754f10(void* a1, gt::world::TileQuery754* query);
void sub_14009c910(void* node);     // _Rb_tree::_M_erase (tree at +0x88)
void sub_14009cac0(void* node);     // _Rb_tree::_M_erase (tree at +0xd8)
void sub_14002e8e0(gt::world::TileQuery754* query);  // ~TileQuery754
}

namespace gt::world {

namespace {

constexpr std::uint64_t kInv280Over8 = 0xaf8af8af8af8af8bull;  // (x >> 3) * k == x / 0x118
constexpr std::uint64_t kInv248Over8 = 0xef7bdef7bdef7bdfull;  // (x >> 3) * k == x / 0xf8

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::logic_error(msg)   (typeinfo pointer read from 0x140d06a10)
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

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

inline std::uint64_t Q(const void* p, std::uint64_t off) {
    return GB_FIELD(std::uint64_t, p, off);
}
inline void* P(const void* p, std::uint64_t off) {
    return GB_FIELD(void*, p, off);
}

struct QueryGuard {
    TileQuery754* q;
    bool armed;
    ~QueryGuard() {
        if (armed) sub_14002e8e0(q);
    }
};

inline void DestroyFn(gt::enet::RawStdFunction& f) {
    if (f.manager != nullptr) f.manager(&f, &f, 3);
}

}  // namespace

// Lambda: is the tile at (offset + x, offset + y) deadly?
// self+0: ptr to {ctxA**, uint16_t** offset}; self+8: ptr to world context.
std::uint8_t DeadlyTileCheck(void* self, std::int32_t x, std::int32_t y, std::uint32_t a4) {
    void* inner = P(self, 0);
    void* ctxA = P(inner, 0);
    const std::uint16_t* offset = static_cast<const std::uint16_t*>(P(P(inner, 8), 0));
    void* fnOwner = P(ctxA, 0);                     // std::function at +0x20
    std::uint64_t key = Q(P(ctxA, 0xa0), 0x30);
    std::uint16_t off = *offset;
    if (Q(fnOwner, 0x30) == 0) sub_140b99cb0();
    auto inv = reinterpret_cast<void* (*)(void*, std::uint64_t)>(P(fnOwner, 0x38));
    void* r = inv(static_cast<std::uint8_t*>(fnOwner) + 0x20, key);
    std::uint32_t tx = static_cast<std::uint32_t>(off & 0xff) + static_cast<std::uint32_t>(x);
    std::uint32_t ty = static_cast<std::uint32_t>(off >> 8) + static_cast<std::uint32_t>(y);
    void* tile = sub_14079bfb0(GB_FIELD(std::uint32_t, r, 0), GB_FIELD(std::uint32_t, r, 4),
                               Q(r, 8), tx, ty);
    if (tile == nullptr) return 0;
    void* ctxB = P(self, 8);
    std::uint8_t ok = sub_1407b1a10(tile, 0, Q(P(ctxB, 0xa0), 0x30), a4, Q(ctxB, 0) + 0x1c0);
    if (ok == 0) return ok;
    void* owner = P(P(self, 8), 0);
    if (Q(owner, 0x120) == 0) sub_140b99cb0();
    auto inv2 = reinterpret_cast<void* (*)(void*)>(P(owner, 0x128));
    void* r2 = inv2(static_cast<std::uint8_t*>(owner) + 0x110);
    void* meta = P(r2, 8);
    if (meta == nullptr) ThrowLogicError("background metadata unavailable");
    std::uint64_t begin = Q(meta, 8);
    std::uint64_t end = Q(meta, 0x10);
    std::uint64_t idx = GB_FIELD(std::uint16_t, tile, 0x14);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * kInv280Over8;
    if (idx >= count) ThrowRuntimeError("Deadly tile requires foreground metadata");
    return sub_14073eba0(reinterpret_cast<void*>(begin + idx * 0x118), 4) != 6;
}

// Index of a registry tile (0xf8-byte records at +0x68/+0x70) owned by the world.
std::uint64_t RegistryTileIndex(void* world, std::uint64_t tile) {
    std::uint64_t begin = Q(world, 0x68);
    std::uint64_t diff = tile - begin;
    std::uint64_t index = static_cast<std::uint64_t>(static_cast<std::int64_t>(diff) >> 3) * kInv248Over8;
    if (tile < begin || diff >= Q(world, 0x70) - begin)
        ThrowRuntimeError("registry tile is not owned by world");
    return index;
}

// gt::(anonymous namespace)::acceptsSteam(gt::WorldTileData const&, gt::ItemDatabase const&)
std::uint32_t AcceptsSteam(void* tileData, std::uint64_t itemDb) {
    std::uint64_t capture[2];
    capture[0] = 0;
    capture[1] = itemDb;
    TileQuery754 q;
    q.f0 = {{0, 0}, nullptr, nullptr};
    q.f1 = {{0, 0}, nullptr, nullptr};
    q.f2 = {{0, 0}, nullptr, nullptr};
    q.f3 = {{0, 0}, nullptr, nullptr};
    q.tree0.color = 0;
    q.tree0.parent = nullptr;
    q.tree0.left = &q.tree0;
    q.tree0.right = &q.tree0;
    q.tree0.count = 0;
    q.f4.storage[0] = reinterpret_cast<std::uint64_t>(&capture[0]);
    q.f4.storage[1] = 0;
    q.f4.manager = GB_G(gt::enet::StdFunctionManager, 0x140cbef90);  // == sub_140823fd0
    q.f4.invoker = GB_GP(char, 0x140823fc0);
    q.tree1.color = 0;
    q.tree1.parent = nullptr;
    q.tree1.left = &q.tree1;
    q.tree1.right = &q.tree1;
    q.tree1.count = 0;
    q.f5 = {{0, 0}, nullptr, nullptr};
    q.f6 = {{0, 0}, nullptr, nullptr};
    q.f7 = {{0, 0}, nullptr, nullptr};
    std::uint32_t r;
    {
        QueryGuard guard{&q, true};
        r = sub_140754f10(tileData, &q);
        guard.armed = false;
    }
    DestroyFn(q.f7);
    DestroyFn(q.f6);
    DestroyFn(q.f5);
    for (void* n = q.tree1.parent; n != nullptr;) {
        sub_14009cac0(P(n, 0x18));
        void* next = P(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = next;
    }
    DestroyFn(q.f4);
    for (void* n = q.tree0.parent; n != nullptr;) {
        sub_14009c910(P(n, 0x18));
        void* next = P(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = next;
    }
    DestroyFn(q.f3);
    DestroyFn(q.f2);
    DestroyFn(q.f1);
    DestroyFn(q.f0);
    return r;
}

// Background metadata: std::function at +0xb0 returns an object whose +8 must be set.
void* BackgroundMetadata(void* self) {
    if (Q(self, 0xc0) == 0) sub_140b99cb0();
    auto inv = reinterpret_cast<void* (*)(void*)>(P(self, 0xc8));
    void* r = inv(static_cast<std::uint8_t*>(self) + 0xb0);
    void* meta = P(r, 8);
    if (meta == nullptr) ThrowLogicError("background metadata unavailable");
    return meta;
}

// (*self)->+0x50 holds three std::functions: call f0(), v = f1(), return f2(&v).
std::uint64_t ForwardThroughFunctions(void** self) {
    void* f = P(*self, 0x50);
    if (Q(f, 0x10) == 0) sub_140b99cb0();
    reinterpret_cast<void (*)(void*)>(P(f, 0x18))(f);
    f = P(*self, 0x50);
    if (Q(f, 0x30) == 0) sub_140b99cb0();
    std::uint32_t v =
        reinterpret_cast<std::uint32_t (*)(void*)>(P(f, 0x38))(static_cast<std::uint8_t*>(f) + 0x20);
    f = P(*self, 0x50);
    if (Q(f, 0x50) == 0) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, std::uint32_t*)>(P(f, 0x58))(
        static_cast<std::uint8_t*>(f) + 0x40, &v);
}

}  // namespace gt::world

GB_HOOK(0x1408246a0, gt::world::DeadlyTileCheck)
GB_HOOK(0x140824860, gt::world::RegistryTileIndex)
GB_HOOK(0x1408248f0, gt::world::AcceptsSteam)
GB_HOOK(0x1408262b0, gt::world::BackgroundMetadata)
GB_HOOK(0x140826330, gt::world::ForwardThroughFunctions)
