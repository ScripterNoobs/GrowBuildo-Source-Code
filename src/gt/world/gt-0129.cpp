// Batch gt-0129 (batches.json index 128): small world / tile rendering helpers
// around NativeWorldView (DrawSilkwormTile lambdas, std::function call
// wrappers, map lookups keyed by int).  Translated from the original machine
// code (text/chunks/14022b9a0.asm) with Hex-Rays (ida-full) as a hint.
//
// std::function objects in the original are the libstdc++ layout:
//   +0x00 _Any_data (16 bytes), +0x10 _M_manager, +0x18 _M_invoker.
// The original lambda managers/invokers are reused as-is; the manager
// pointers that the original loads from .rdata slots are read from the same
// slots (relocated by the loader).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

using FnManager = std::uint64_t (*)(void* dest, void* src, int op);

// libstdc++ std::function<...> storage as seen in the original stack frames.
struct alignas(16) Gt0129Function {
    std::uint64_t storage[2];   // _Any_data
    FnManager manager;          // _M_manager
    void* invoker;              // _M_invoker
};
static_assert(sizeof(Gt0129Function) == 0x20);

// Original std::function destructor: manager(&f, &f, __destroy_functor).
static inline void DestroyFunction(Gt0129Function* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

}  // namespace gt::world

extern "C" {
std::uint64_t sub_1407562e0(void* rcx, void* view, void* p8, void* p9, int value, std::uint64_t zero,
                            void* f7, void* f8, void* f9, void* f10, void* f11, void* f12, void* f13,
                            void* f14, void* f7set);
void* sub_140008d50();  // App singleton getter (allocates 71152 bytes on first use)
void sub_140756110(void* rcx, void* view, void* params, std::uint32_t value);
void sub_140234d00(void* self, int value);
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_1401c5b70(void* rcx, void* rdx, void* r8);
void sub_14024fd10(void* functor, void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);
// lambda invokers referenced by address
void sub_14024fd00();
void sub_14024fc60();
void sub_14024cf80();
}

namespace gt::world {

// 0x140234c40 (116 bytes): lambda body; writes a 16-byte float block at
// view+0x9b8, clears the qword at +0x9c8 and stores two scaled screen
// dimensions at +0x9d0.  Note: both divisions use the float at +0x1a80 (the
// original's shufps 0xe0 duplicates lane 0).  Returns view+0x9b8 in rax like
// the original.
void* SilkwormLambdaSetView(void** closure) {
    char* view = static_cast<char*>(*closure);
    float a = GB_FIELD(float, view, 0x1a80);
    float f1aa4 = GB_FIELD(float, view, 0x1aa4);
    GB_FIELD(std::uint64_t, view, 0x9c8) = 0;
    char* out = view + 0x9b8;
    float f1aa0 = GB_FIELD(float, out, 0x10e8);
    std::int32_t i1 = **GB_GP(std::int32_t*, 0x140d099b0);  // .refptr -> 0x140dec2bc
    std::int32_t* p0 = *GB_GP(std::int32_t*, 0x140d099a0);   // .refptr -> 0x140dec2b8
    GB_FIELD(float, out, 0x0) = f1aa0;
    GB_FIELD(float, out, 0x4) = f1aa4;
    GB_FIELD(float, out, 0x8) = a;
    GB_FIELD(float, out, 0xc) = a;
    std::int32_t i0 = *p0;
    float r0 = static_cast<float>(i0) / a;
    float r1 = static_cast<float>(i1) / a;
    GB_FIELD(float, out, 0x18) = r0;
    GB_FIELD(float, out, 0x1c) = r1;
    return out;
}

// 0x140234cc0 (61 bytes): std::function manager of
// NativeWorldView::DrawSilkwormTile(...)::{lambda()#4} (locally stored,
// pointer-sized trivially copyable functor).
std::uint64_t SilkwormLambda4Manager(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bf7408);  // typeinfo for the lambda
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Destroys the call's temporaries in the original order: eight single
// std::function objects, then the seven-member block (reverse member order,
// identical to its out-of-line destructor 0x14022b140 used on the unwind path).
struct Gt0129DrawCallTemps {
    Gt0129Function f170, f150, f130, f110, f0f0, f0d0, f0b0, f090;
    Gt0129Function block[7];
    ~Gt0129DrawCallTemps() noexcept(false) {
        DestroyFunction(&f170);
        DestroyFunction(&f150);
        DestroyFunction(&f130);
        DestroyFunction(&f110);
        DestroyFunction(&f0f0);
        DestroyFunction(&f0d0);
        DestroyFunction(&f0b0);
        DestroyFunction(&f090);
        for (int i = 6; i >= 0; --i) DestroyFunction(&block[i]);
    }
};

// 0x140234d00 (1419 bytes): calls 0x1407562e0 on view+0xe0 with mostly empty
// std::function arguments; two of them wrap closure[3] with the original
// lambdas (managers from .rdata 0x140bf7470 / 0x140bf7478).
void DrawWithCallbacks(void** closure, int value) {
    char* view = static_cast<char*>(closure[0]);
    Gt0129DrawCallTemps t{};
    void* cap = closure[3];
    t.f130.storage[0] = reinterpret_cast<std::uint64_t>(cap);
    t.f130.storage[1] = 0;
    t.f130.manager = GB_G(FnManager, 0x140bf7470);
    t.f130.invoker = reinterpret_cast<void*>(&sub_14024fd00);
    t.f150.storage[0] = reinterpret_cast<std::uint64_t>(cap);
    t.f150.storage[1] = 0;
    t.f150.manager = GB_G(FnManager, 0x140bf7478);
    t.f150.invoker = reinterpret_cast<void*>(&sub_14024fc60);
    sub_1407562e0(view + 0xe0, view, closure[1], closure[2], value, 0, &t.f170, &t.f150, &t.f130,
                  &t.f110, &t.f0f0, &t.f0d0, &t.f0b0, &t.f090, &t.block[0]);
}

// 88-byte parameter block built on the stack by 0x140235290 (+0x38 points to
// the block itself, +0x40..+0x58 is a std::vector-like begin/end/cap triple).
struct alignas(16) Gt0129DrawParams {
    std::uint8_t bytes[0x58];
    ~Gt0129DrawParams() {
        std::uint64_t begin = GB_FIELD(std::uint64_t, bytes, 0x40);
        if (begin != 0)
            sub_140af1ff0(reinterpret_cast<void*>(begin), GB_FIELD(std::uint64_t, bytes, 0x50) - begin);
    }
};

static inline std::uint32_t AppSelectedValue() {
    if (GB_FIELD(std::uint8_t, sub_140008d50(), 0x1e4) == 0)
        return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1d4);
    return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
}

// 0x140235290 (288 bytes)
void DrawWithParams(void** closure, std::uint32_t packed, int offset) {
    char* view = static_cast<char*>(closure[0]);
    Gt0129DrawParams p{};
    GB_FIELD(std::uint8_t, p.bytes, 0x0c) = 0x20;
    GB_FIELD(std::uint8_t, p.bytes, 0x0e) = static_cast<std::uint8_t>(packed >> 16);
    GB_FIELD(std::uint64_t, p.bytes, 0x18) = GB_FIELD(std::uint64_t, view, 0x28);
    GB_FIELD(void*, p.bytes, 0x38) = &p;
    std::uint32_t v = AppSelectedValue();
    sub_140756110(view + 0xe0, closure[0], &p, v);
    void* next = closure[1];
    std::uint32_t w = AppSelectedValue();
    sub_140234d00(next, static_cast<int>(static_cast<std::uint32_t>(offset) + w));
}

// 0x1402353b0 (113 bytes): move-assignment of the 88-byte parameter block:
// copies the 56 bytes behind +0x38, steals the vector at +0x40, frees the old one.
void DrawParamsMoveAssign(char* dst, char* src) {
    if (src != dst) {
        char* s = GB_FIELD(char*, src, 0x38);
        char* d = GB_FIELD(char*, dst, 0x38);
        std::uint64_t q0 = GB_FIELD(std::uint64_t, s, 0x00), q1 = GB_FIELD(std::uint64_t, s, 0x08);
        std::uint64_t q2 = GB_FIELD(std::uint64_t, s, 0x10), q3 = GB_FIELD(std::uint64_t, s, 0x18);
        std::uint64_t q4 = GB_FIELD(std::uint64_t, s, 0x20), q5 = GB_FIELD(std::uint64_t, s, 0x28);
        std::uint64_t q6 = GB_FIELD(std::uint64_t, s, 0x30);
        GB_FIELD(std::uint64_t, d, 0x00) = q0;
        GB_FIELD(std::uint64_t, d, 0x08) = q1;
        GB_FIELD(std::uint64_t, d, 0x30) = q6;
        GB_FIELD(std::uint64_t, d, 0x10) = q2;
        GB_FIELD(std::uint64_t, d, 0x18) = q3;
        GB_FIELD(std::uint64_t, d, 0x20) = q4;
        GB_FIELD(std::uint64_t, d, 0x28) = q5;
    }
    std::uint64_t n0 = GB_FIELD(std::uint64_t, src, 0x40);
    std::uint64_t n1 = GB_FIELD(std::uint64_t, src, 0x48);
    std::uint64_t old_begin = GB_FIELD(std::uint64_t, dst, 0x40);
    std::uint64_t old_cap = GB_FIELD(std::uint64_t, dst, 0x50);
    GB_FIELD(std::uint64_t, dst, 0x40) = n0;
    GB_FIELD(std::uint64_t, dst, 0x48) = n1;
    std::uint64_t n2 = GB_FIELD(std::uint64_t, src, 0x50);
    GB_FIELD(std::uint64_t, dst, 0x50) = n2;
    GB_FIELD(std::uint64_t, src, 0x50) = 0;
    GB_FIELD(std::uint64_t, src, 0x40) = 0;
    GB_FIELD(std::uint64_t, src, 0x48) = 0;
    if (old_begin != 0) sub_140af1ff0(reinterpret_cast<void*>(old_begin), old_cap - old_begin);
}

struct Gt0129CallTemps3 {
    Gt0129Function f70, f90, fb0;
    ~Gt0129CallTemps3() noexcept(false) {
        DestroyFunction(&fb0);
        DestroyFunction(&f90);
        DestroyFunction(&f70);
    }
};

// 0x140235430 (616 bytes)
void DrawTileEffect(void* self, int id, float x, float y, float a5, float a6, void* tile, void* extra) {
    if (id > 0xee) return;
    if (GB_FIELD(std::uint8_t, tile, 0x18c) == 0) return;
    sub_1401c5b70(self, tile, extra);
    Gt0129CallTemps3 t{};
    t.f90.storage[0] = reinterpret_cast<std::uint64_t>(self);
    t.f90.storage[1] = reinterpret_cast<std::uint64_t>(extra);
    t.f90.manager = GB_G(FnManager, 0x140bf7480);
    t.f90.invoker = reinterpret_cast<void*>(&sub_14024fd10);
    t.fb0.manager = GB_G(FnManager, 0x140bf7488);
    t.fb0.invoker = reinterpret_cast<void*>(&sub_14024cf80);
    struct {
        std::int32_t d50;
        std::int32_t d54;
        float f58, f5c, f60, f64;
        std::int32_t d68, d6c;
    } args{};
    args.d50 = 0x600007c;
    args.d54 = id;
    args.f58 = x;
    args.f5c = y;
    args.f60 = a5;
    args.f64 = a6;
    args.d68 = 0;
    args.d6c = 0;
    sub_14024fd10(&t.f90, &args.d50, &args.d54, &args.f58, &args.f5c, &args.f60, &args.f64, &args.d68,
                  &args.d6c);
}

// std::map<int, T*> lower_bound at +0x1b18 (header) / +0x1b20 (root);
// node: +0x10 left, +0x18 right, +0x20 key, +0x28 value.
static inline char* MapFind1b18(char* self, int key) {
    char* node = GB_FIELD(char*, self, 0x1b20);
    char* header = self + 0x1b18;
    char* best = header;
    if (node == nullptr) return nullptr;
    do {
        char* left = GB_FIELD(char*, node, 0x10);
        char* right = GB_FIELD(char*, node, 0x18);
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == best || key < GB_FIELD(std::int32_t, best, 0x20)) return nullptr;
    return best;
}

static inline std::uint8_t* MapValueData(char* node) {
    char* rec = GB_FIELD(char*, GB_FIELD(char*, node, 0x28), 0x1470);
    char* d = GB_FIELD(char*, rec, 0x1200);
    if (d == nullptr) d = rec;
    return reinterpret_cast<std::uint8_t*>(d);
}

// 0x1402356a0 (153 bytes): float at +0xeac of the entry's data, 0.0f if absent.
float LookupEntryFloatEac(char* self, int key) {
    char* best = MapFind1b18(self, key);
    if (best == nullptr) return 0.0f;
    std::uint8_t* d = MapValueData(best);
    std::uint32_t bits = (static_cast<std::uint32_t>(d[0xead]) << 8) | (static_cast<std::uint32_t>(d[0xeae]) << 16) |
                         d[0xeac] | (static_cast<std::uint32_t>(d[0xeaf]) << 24);
    return __builtin_bit_cast(float, bits);
}

// 0x140235740 (165 bytes): 8 bytes at +0x1160 of the entry's data, 0 if absent.
std::uint64_t LookupEntryQword1160(char* self, int key) {
    char* best = MapFind1b18(self, key);
    if (best == nullptr) return 0;
    std::uint8_t* d = MapValueData(best);
    std::uint64_t lo = GB_FIELD(std::uint32_t, d, 0x1160);
    std::uint32_t hi = static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, d, 0x1164)) |
                       (static_cast<std::uint32_t>(d[0x1166]) << 16) | (static_cast<std::uint32_t>(d[0x1167]) << 24);
    return lo | (static_cast<std::uint64_t>(hi) << 32);
}

}  // namespace gt::world

GB_HOOK(0x140234c40, gt::world::SilkwormLambdaSetView)
GB_HOOK(0x140234cc0, gt::world::SilkwormLambda4Manager)
GB_HOOK(0x140234d00, gt::world::DrawWithCallbacks)
GB_HOOK(0x140235290, gt::world::DrawWithParams)
GB_HOOK(0x1402353b0, gt::world::DrawParamsMoveAssign)
GB_HOOK(0x140235430, gt::world::DrawTileEffect)
GB_HOOK(0x1402356a0, gt::world::LookupEntryFloatEac)
GB_HOOK(0x140235740, gt::world::LookupEntryQword1160)
