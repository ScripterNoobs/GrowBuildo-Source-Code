// Batch gt-0498 (index 497): world / tiles / rendering (weak), 0x1408541c0..0x1408549bd
// (text/chunks/140849a60.asm).  Mostly std::function managers and invokers of
// lambdas.  Manager ops: 0 type_info, 1 functor ptr, 2 clone, 3 destroy; all
// paths return 0 (xor eax,eax).  Translated from the disassembly.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {
template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline std::uint64_t ManagerClone8(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
inline std::uint64_t ManagerClone16(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);  // movdqu xmm0,[rdx]; movups [rcx],xmm0
    }
    return 0;
}
inline std::uint64_t ManagerEmpty(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

using ManagerFn = std::uint64_t (*)(void* dst, void* src, std::int32_t op);
}  // namespace

// 0x1408541c0: invoker returning the stored pointer-sized functor value.
std::uint64_t sub_1408541c0(const std::uint64_t* functor) {
    return *functor;
}

// 0x1408542d0: empty invoker (plain ret).
void sub_1408542d0() {}

// 0x1408543d0 / 0x1408545b0: invokers returning the float constant at 0x140cc5d68.
float sub_1408543d0() {
    return GB_G(float, 0x140cc5d68);
}
float sub_1408545b0() {
    return GB_G(float, 0x140cc5d68);
}

// 0x140854410 / 0x1408545a0: invokers returning 0.0f (pxor xmm0,xmm0).
float sub_140854410() {
    return 0.0f;
}
float sub_1408545a0() {
    return 0.0f;
}

// 0x140854580 / 0x140854590 / 0x140854650: invokers returning 0 (xor eax,eax).
std::uint32_t sub_140854580() {
    return 0;
}
std::uint32_t sub_140854590() {
    return 0;
}
std::uint32_t sub_140854650() {
    return 0;
}

// 0x1408544e0: drand48-style LCG step on the 48-bit state reached through the
// pointer slot at 0x140d04bc0; returns state >> 17 (64-bit shr).
std::uint64_t sub_1408544e0() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dULL * *state + 0xb) & 0xffffffffffffULL;
    *state = v;
    return v >> 17;
}

// 0x1408545c0: atexit destructor of a static array of three std::function
// objects (base from the slot at 0x140d094e0; functions at +0x48, +0x28, +0x08
// destroyed in that order: manager(f, f, 3) when the manager is set).
void sub_1408545c0() {
    char* obj = GB_G(char*, 0x140d094e0);
    if (ManagerFn m = F<ManagerFn>(obj, 0x58)) m(obj + 0x48, obj + 0x48, 3);
    if (ManagerFn m = F<ManagerFn>(obj, 0x38)) m(obj + 0x28, obj + 0x28, 3);
    if (ManagerFn m = F<ManagerFn>(obj, 0x18)) m(obj + 0x08, obj + 0x08, 3);
}

// 0x1408546e0: invoker forwarding a u16 (copied to a stack temp) to a captured
// std::function at +0x18 of the captured object (manager +0x28, invoker +0x30);
// returns 0 when that function is empty, else the inner invoker's rax.
std::uint64_t sub_1408546e0(void* const* functor, const std::uint16_t* arg) {
    char* cap = static_cast<char*>(*functor);
    if (F<std::uint64_t>(cap, 0x28) == 0) return 0;
    std::uint16_t tmp = *arg;
    using Inv = std::uint64_t (*)(void* f, std::uint16_t* a);
    return F<Inv>(cap, 0x30)(cap + 0x18, &tmp);
}

// 0x140854750: tile lookup invoker: (x, y) -> &tiles[y * width + x] (0xf8-byte
// records at +0x68, width +0x38, height +0x3c, unsigned bounds), else nullptr.
void* sub_140854750(void* const* functor, const std::int32_t* px, const std::int32_t* py) {
    std::uint32_t x = static_cast<std::uint32_t>(*px);
    std::uint32_t y = static_cast<std::uint32_t>(*py);
    if (static_cast<std::int32_t>(x | y) < 0) return nullptr;
    char* obj = static_cast<char*>(*functor);
    std::uint32_t w = F<std::uint32_t>(obj, 0x38);
    if (x >= w) return nullptr;
    if (y >= F<std::uint32_t>(obj, 0x3c)) return nullptr;
    std::uint64_t idx = static_cast<std::uint64_t>(y) * w + x;
    return F<char*>(obj, 0x68) + idx * 0xf8;
}

// 0x140854810: invoker: returns the second captured qword (+0x8) when the
// qword at +0x98 of the first capture is non-null, else that null value.
std::uint64_t sub_140854810(const std::uint64_t* functor) {
    std::uint64_t r = F<std::uint64_t>(reinterpret_cast<void*>(functor[0]), 0x98);
    if (r == 0) return r;
    return functor[1];
}

// 0x140854870: predicate invoker (the int is the third argument): false when
// the captured object pointer is null; true when the value equals the int at
// +0xc or occurs in the int vector [+0x70, +0x78) (std::find).
bool sub_140854870(void* const* functor, void* /*unused*/, const std::int32_t* pv) {
    char* obj = *static_cast<char* const*>(*functor);
    if (obj == nullptr) return false;
    std::int32_t v = *pv;
    if (v == F<std::int32_t>(obj, 0xc)) return true;
    const std::int32_t* end = F<const std::int32_t*>(obj, 0x78);
    const std::int32_t* it = F<const std::int32_t*>(obj, 0x70);
    for (; it != end; ++it)
        if (*it == v) break;
    return it != end;
}

// 0x140854960: invoker: u16 at +0x10c of the captured object, or the u16 at
// +0x108 when that is zero (zero-extended in eax).
std::uint32_t sub_140854960(void* const* functor) {
    char* obj = static_cast<char*>(*functor);
    std::uint16_t v = F<std::uint16_t>(obj, 0x10c);
    if (v != 0) return v;
    return F<std::uint16_t>(obj, 0x108);
}

// 0x1408541d0: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5d20).
std::uint64_t sub_1408541d0(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5d20));
}

// 0x140854210: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5d10).
std::uint64_t sub_140854210(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5d10));
}

// 0x140854250: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5d00).
std::uint64_t sub_140854250(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5d00));
}

// 0x140854290: std::function manager (8-byte functor copied on clone; type_info pointer read from the slot at 0x140d07a90).
std::uint64_t sub_140854290(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_G(void*, 0x140d07a90));
}

// 0x1408542e0: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5ce0).
std::uint64_t sub_1408542e0(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5ce0));
}

// 0x140854320: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5cd0).
std::uint64_t sub_140854320(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5cd0));
}

// 0x140854360: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5cb0).
std::uint64_t sub_140854360(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5cb0));
}

// 0x1408543a0: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5c20).
std::uint64_t sub_1408543a0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5c20));
}

// 0x1408543e0: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5c30).
std::uint64_t sub_1408543e0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5c30));
}

// 0x140854420: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5c40).
std::uint64_t sub_140854420(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5c40));
}

// 0x140854450: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5bf0).
std::uint64_t sub_140854450(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5bf0));
}

// 0x140854480: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5c00).
std::uint64_t sub_140854480(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5c00));
}

// 0x1408544b0: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5c10).
std::uint64_t sub_1408544b0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5c10));
}

// 0x140854510: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5ca0).
std::uint64_t sub_140854510(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5ca0));
}

// 0x140854540: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5c90).
std::uint64_t sub_140854540(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5c90));
}

// 0x140854620: std::function manager (empty functor: clone/destroy are no-ops; type_info at 0x140cc5ba0).
std::uint64_t sub_140854620(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5ba0));
}

// 0x140854660: std::function manager (16-byte functor copied on clone (movdqu); type_info at 0x140cc5be0).
std::uint64_t sub_140854660(void** dest, void** src, std::int32_t op) {
    return ManagerClone16(dest, src, op, GB_GP(void, 0x140cc5be0));
}

// 0x1408546a0: std::function manager (8-byte functor copied on clone; type_info pointer read from the slot at 0x140d07a70).
std::uint64_t sub_1408546a0(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_G(void*, 0x140d07a70));
}

// 0x140854710: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5bd0).
std::uint64_t sub_140854710(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5bd0));
}

// 0x140854790: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5bc0).
std::uint64_t sub_140854790(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5bc0));
}

// 0x1408547d0: std::function manager (16-byte functor copied on clone (movdqu); type_info pointer read from the slot at 0x140d07a50).
std::uint64_t sub_1408547d0(void** dest, void** src, std::int32_t op) {
    return ManagerClone16(dest, src, op, GB_G(void*, 0x140d07a50));
}

// 0x140854830: std::function manager (16-byte functor copied on clone (movdqu); type_info pointer read from the slot at 0x140d07a80).
std::uint64_t sub_140854830(void** dest, void** src, std::int32_t op) {
    return ManagerClone16(dest, src, op, GB_G(void*, 0x140d07a80));
}

// 0x140854920: std::function manager (8-byte functor copied on clone; type_info pointer read from the slot at 0x140d07a60).
std::uint64_t sub_140854920(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_G(void*, 0x140d07a60));
}

// 0x140854980: std::function manager (8-byte functor copied on clone; type_info at 0x140cc5b80).
std::uint64_t sub_140854980(void** dest, void** src, std::int32_t op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140cc5b80));
}

}  // namespace gt::world

GB_HOOK(0x1408541c0, gt::world::sub_1408541c0)
GB_HOOK(0x1408543d0, gt::world::sub_1408543d0)
GB_HOOK(0x1408545b0, gt::world::sub_1408545b0)
GB_HOOK(0x140854410, gt::world::sub_140854410)
GB_HOOK(0x1408545a0, gt::world::sub_1408545a0)
GB_HOOK(0x1408544e0, gt::world::sub_1408544e0)
GB_HOOK(0x1408545c0, gt::world::sub_1408545c0)
GB_HOOK(0x1408546e0, gt::world::sub_1408546e0)
GB_HOOK(0x140854750, gt::world::sub_140854750)
GB_HOOK(0x140854810, gt::world::sub_140854810)
GB_HOOK(0x140854870, gt::world::sub_140854870)
GB_HOOK(0x140854960, gt::world::sub_140854960)
GB_HOOK(0x1408541d0, gt::world::sub_1408541d0)
GB_HOOK(0x140854210, gt::world::sub_140854210)
GB_HOOK(0x140854250, gt::world::sub_140854250)
GB_HOOK(0x140854290, gt::world::sub_140854290)
GB_HOOK(0x1408542e0, gt::world::sub_1408542e0)
GB_HOOK(0x140854320, gt::world::sub_140854320)
GB_HOOK(0x140854360, gt::world::sub_140854360)
GB_HOOK(0x1408543a0, gt::world::sub_1408543a0)
GB_HOOK(0x1408543e0, gt::world::sub_1408543e0)
GB_HOOK(0x140854420, gt::world::sub_140854420)
GB_HOOK(0x140854450, gt::world::sub_140854450)
GB_HOOK(0x140854480, gt::world::sub_140854480)
GB_HOOK(0x1408544b0, gt::world::sub_1408544b0)
GB_HOOK(0x140854510, gt::world::sub_140854510)
GB_HOOK(0x140854540, gt::world::sub_140854540)
GB_HOOK(0x140854620, gt::world::sub_140854620)
GB_HOOK(0x140854660, gt::world::sub_140854660)
GB_HOOK(0x1408546a0, gt::world::sub_1408546a0)
GB_HOOK(0x140854710, gt::world::sub_140854710)
GB_HOOK(0x140854790, gt::world::sub_140854790)
GB_HOOK(0x1408547d0, gt::world::sub_1408547d0)
GB_HOOK(0x140854830, gt::world::sub_140854830)
GB_HOOK(0x140854920, gt::world::sub_140854920)
GB_HOOK(0x140854980, gt::world::sub_140854980)
