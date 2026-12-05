// Batch gt-0137 (work/batches.json index 136): gt-app NativeWorldView
// std::function lambda managers and invokers at 0x14024cdd0..0x14024d754.
// Translated from rebuild-asm/text/chunks/1402428b0.asm (lines 11508-12230);
// Hex-Rays used only as a hint.
//
// std::function _M_manager (libstdc++): (_Any_data& dest, const _Any_data& src,
// _Manager_operation op) -> bool, always false here:
//   op 0 __get_type_info   : dest = &typeid(lambda)
//   op 1 __get_functor_ptr : dest = &src (locally stored functor)
//   op 2 __clone_functor   : copy the 8/16-byte local functor (nothing when empty)
//   op 3 __destroy_functor : nothing (trivial)
// Lambda owners (typeinfo names): NativeWorldView::VerifyWallHang,
// VerifyTrampoline, VerifyScreenShotMode, ParticleEffect, ReceiveNPCPacket,
// DrawSilkwormTile, DrawTreeTile.
//
// Object fields used (opaque, by offset):
//   view+0x1900  world object W; W+0x388 std::map<uint32_t, T*> header
//                (root at +0x390; node left +0x10, right +0x18, key +0x20 u32,
//                value +0x28); T+0x24 i32, +0x74 i32, +0x78 i32, +0x7c f32[2]
//   obj+0x9b8 f32[4], +0x9c8 u64, +0x9d0 f32[2], +0x1a80 f32, +0x1aa0 f32,
//   +0x1aa4 f32
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {
// 8-byte local functor (mov rax,[rdx]; mov [rcx],rax for op 2).
inline bool Mgr8_0137(void** dest, void** src, std::int32_t op, const void* ti) {
    if (op == 0) { *dest = const_cast<void*>(ti); return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { *dest = *src; }
    return false;
}
// 16-byte local functor (movdqu/movups for op 2).
inline bool Mgr16_0137(void** dest, void** src, std::int32_t op, const void* ti) {
    if (op == 0) { *dest = const_cast<void*>(ti); return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { std::memcpy(dest, src, 16); }
    return false;
}
// Empty lambda: no clone.
inline bool Mgr0_0137(void** dest, void** src, std::int32_t op, const void* ti) {
    if (op == 0) { *dest = const_cast<void*>(ti); return false; }
    if (op == 1) { *dest = src; }
    return false;
}
}  // namespace

#define GT0137_MGR(KIND, VA, TI_EXPR)                                        \
    bool Manager_##VA(void** dest, void** src, std::int32_t op) {            \
        return KIND(dest, src, op, (TI_EXPR));                               \
    }

// VerifyWallHang::{lambda(unsigned)#1}::{lambda(gt::SpawnData&,bool)#2}
GT0137_MGR(Mgr8_0137, 14024cdd0, GB_GP(const void, 0x140bfbde8))
// VerifyWallHang::{lambda(float,float)#1}
GT0137_MGR(Mgr0_0137, 14024ce10, GB_GP(const void, 0x140bfbdd8))
// VerifyTrampoline::{lambda()#1}
GT0137_MGR(Mgr16_0137, 14024ce60, GB_GP(const void, 0x140bfbdb8))
// VerifyTrampoline::{lambda(float,float,std::string const&)#1}
GT0137_MGR(Mgr8_0137, 14024cea0, GB_GP(const void, 0x140bfbda8))
// VerifyTrampoline::{lambda(float,float)#1}
GT0137_MGR(Mgr0_0137, 14024cee0, GB_GP(const void, 0x140bfbd98))
// VerifyTrampoline::{lambda(float,float)#2}
GT0137_MGR(Mgr0_0137, 14024cf20, GB_GP(const void, 0x140bfbd88))
// VerifyScreenShotMode::{lambda(float,float)#1}
GT0137_MGR(Mgr0_0137, 14024cf50, GB_GP(const void, 0x140bfbd78))
// ParticleEffect::{lambda()#1}
GT0137_MGR(Mgr0_0137, 14024cf90, GB_GP(const void, 0x140bfbd68))
// ParticleEffect::{lambda(unsigned,int,float,float,float,float,float,int)#1}
GT0137_MGR(Mgr16_0137, 14024cfc0, GB_GP(const void, 0x140bfbd58))
// ReceiveNPCPacket::{lambda(unsigned,float,float,float,...)}
GT0137_MGR(Mgr8_0137, 14024d000, GB_GP(const void, 0x140bfbd48))
// DrawSilkwormTile::{lambda()#1}
GT0137_MGR(Mgr0_0137, 14024d070, GB_GP(const void, 0x140bfbd38))
// DrawSilkwormTile::{lambda()#2}
GT0137_MGR(Mgr0_0137, 14024d0a0, GB_GP(const void, 0x140bfbd28))
// DrawSilkwormTile::{lambda()#3}
GT0137_MGR(Mgr0_0137, 14024d0d0, GB_GP(const void, 0x140bfbd18))
// DrawSilkwormTile::{lambda(unsigned)#1}
GT0137_MGR(Mgr0_0137, 14024d100, GB_GP(const void, 0x140bfbd08))
// DrawSilkwormTile::{lambda(unsigned short,bool)#1}
GT0137_MGR(Mgr16_0137, 14024d130, GB_GP(const void, 0x140bfbcf8))
// DrawTreeTile::{lambda()#1}
GT0137_MGR(Mgr8_0137, 14024d180, GB_GP(const void, 0x140bfbcd8))
// typeinfo address read from .refptr cell 0x140d06b90 (-> 0x140be7be0)
GT0137_MGR(Mgr16_0137, 14024d1c0, GB_G(const void*, 0x140d06b90))
// DrawTreeTile::{lambda()#2}
GT0137_MGR(Mgr8_0137, 14024d200, GB_GP(const void, 0x140bfbcc8))
// DrawTreeTile::{lambda(unsigned long long)#1}
GT0137_MGR(Mgr8_0137, 14024d2c0, GB_GP(const void, 0x140bfbcb8))
// DrawTreeTile::{lambda(unsigned long long,unsigned,unsigned)#1}
GT0137_MGR(Mgr8_0137, 14024d3a0, GB_GP(const void, 0x140bfbca8))
// DrawTreeTile::{lambda(unsigned long long,bool)#1}
GT0137_MGR(Mgr8_0137, 14024d3e0, GB_GP(const void, 0x140bfbc98))
// typeinfo address read from .refptr cell 0x140d06ba0
GT0137_MGR(Mgr0_0137, 14024d420, GB_G(const void*, 0x140d06ba0))
// DrawTreeTile::{lambda()#4}
GT0137_MGR(Mgr8_0137, 14024d450, GB_GP(const void, 0x140bfbc78))
// DrawTreeTile::{lambda(ull,int,float,std::array<float,2>&,unsigned)#1}::... (inner lambdas)
GT0137_MGR(Mgr8_0137, 14024d4a0, GB_GP(const void, 0x140bfbc68))
GT0137_MGR(Mgr8_0137, 14024d4e0, GB_GP(const void, 0x140bfbc58))
GT0137_MGR(Mgr8_0137, 14024d520, GB_GP(const void, 0x140bfbc48))
GT0137_MGR(Mgr8_0137, 14024d600, GB_GP(const void, 0x140bfbc38))
GT0137_MGR(Mgr16_0137, 14024d640, GB_GP(const void, 0x140bfbc28))
GT0137_MGR(Mgr0_0137, 14024d6b0, GB_GP(const void, 0x140bfbc08))

#undef GT0137_MGR

// ---- invokers / small functions --------------------------------------------

// Lambda capturing two int& : ++*a; (*b)++.  rax keeps the old *b.
std::uint32_t Invoke_14024ce40(std::uint32_t** functor) {
    std::uint32_t* a = functor[0];
    std::uint32_t* b = functor[1];
    *a += 1;
    std::uint32_t old = *b;
    *b = old + 1;
    return old;
}

// Empty lambda body.
void Invoke_14024cf10() {}

std::uint32_t Invoke_14024cf80() { return 0x6000000u; }

// lrand48-style LCG on the 48-bit state reached through .refptr 0x140d04bc0.
std::uint64_t Invoke_14024d040() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*state * 0x5deece66dull + 0xbull) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// Lambda returning its single captured pointer.
void* Invoke_14024d170(void** functor) { return functor[0]; }

namespace {

// std::map<uint32_t, T*> lookup on W+0x388 exactly as the inlined
// lower_bound walk of the original.  Returns the node or nullptr.
inline std::uint8_t* MapFind_0137(std::uint8_t* world, std::uint32_t key) {
    std::uint8_t* header = world + 0x388;
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(world + 0x390);
    if (node == nullptr) return nullptr;
    std::uint8_t* best = header;
    do {
        std::uint8_t* left = *reinterpret_cast<std::uint8_t**>(node + 0x10);
        std::uint8_t* right = *reinterpret_cast<std::uint8_t**>(node + 0x18);
        if (*reinterpret_cast<std::uint32_t*>(node + 0x20) >= key) {
            best = node;
            node = left;
        } else {
            node = right;
        }
    } while (node != nullptr);
    if (header == best) return nullptr;
    if (key < *reinterpret_cast<std::uint32_t*>(best + 0x20)) return nullptr;
    return best;
}

// The original dereferences a null mapped value on a miss (GCC turned the UB
// into a load from a small absolute address followed by ud2).
[[noreturn]] inline void NullValueTrap(std::uintptr_t off) {
    // absolute low address (not an image VA): reproduces the faulting load
    (void)*reinterpret_cast<volatile std::int32_t*>(off);
    __builtin_trap();
}

inline void SetGrid_0137(std::uint8_t* v, std::int32_t a, std::int32_t b) {
    float fa = static_cast<float>(a);
    float fb = static_cast<float>(b);
    std::int32_t total = *reinterpret_cast<std::int32_t*>(v + 0x24);
    float f2[2] = {fa, fb};
    std::memcpy(v + 0x7c, f2, 8);
    *reinterpret_cast<std::int32_t*>(v + 0x74) = total / a;
    *reinterpret_cast<std::int32_t*>(v + 0x78) = total / b;
}

}  // namespace

// DrawTreeTile lambda(unsigned long long): map[key]->+0x74 (64-bit key read,
// low 32 bits compared)
std::int32_t Invoke_14024d240(std::uint8_t** functor, std::uint64_t* key) {
    std::uint64_t k = *key;
    std::uint8_t* world = *reinterpret_cast<std::uint8_t**>(functor[0] + 0x1900);
    std::uint8_t* n = MapFind_0137(world, static_cast<std::uint32_t>(k));
    if (n == nullptr) NullValueTrap(0x74);
    std::uint8_t* v = *reinterpret_cast<std::uint8_t**>(n + 0x28);
    return *reinterpret_cast<std::int32_t*>(v + 0x74);
}

// DrawTreeTile lambda(unsigned long long, unsigned, unsigned)
void Invoke_14024d300(std::uint8_t** functor, std::uint64_t* key, std::int32_t* a,
                      std::int32_t* b) {
    std::int32_t va = *a;
    std::int32_t vb = *b;
    std::uint64_t k = *key;
    std::uint8_t* world = *reinterpret_cast<std::uint8_t**>(functor[0] + 0x1900);
    std::uint8_t* n = MapFind_0137(world, static_cast<std::uint32_t>(k));
    if (n == nullptr) NullValueTrap(0x24);
    SetGrid_0137(*reinterpret_cast<std::uint8_t**>(n + 0x28), va, vb);
}

// Lambda returning view->+0x1900
void* Invoke_14024d490(std::uint8_t** functor) {
    return *reinterpret_cast<void**>(functor[0] + 0x1900);
}

// Same as 0x14024d300 with a 32-bit key read.
void Invoke_14024d560(std::uint8_t** functor, std::uint32_t* key, std::int32_t* a,
                      std::int32_t* b) {
    std::int32_t va = *a;
    std::int32_t vb = *b;
    std::uint32_t k = *key;
    std::uint8_t* world = *reinterpret_cast<std::uint8_t**>(functor[0] + 0x1900);
    std::uint8_t* n = MapFind_0137(world, k);
    if (n == nullptr) NullValueTrap(0x24);
    SetGrid_0137(*reinterpret_cast<std::uint8_t**>(n + 0x28), va, vb);
}

struct Vec2f_0137 {
    float x, y;
};

// lambda(unsigned short): {lo byte, hi byte} * constant vec2 at 0x140bfc2c0,
// returned packed in rax.
Vec2f_0137 Invoke_14024d680(void* /*functor*/, const std::uint16_t* id) {
    std::uint16_t v = *id;
    const float* c = GB_GP(const float, 0x140bfc2c0);
    float hi = static_cast<float>(static_cast<std::int32_t>(v >> 8));
    float lo = static_cast<float>(static_cast<std::int32_t>(v & 0xff));
    Vec2f_0137 r;
    r.x = lo * c[0];
    r.y = hi * c[1];
    return r;
}

// Lambda capturing an object pointer: refresh the block at +0x9b8 from
// +0x1aa0/+0x1aa4/+0x1a80 and two globals (via .refptr 0x140d099a0/0x140d099b0).
// The shufps 0xe0 broadcasts lane 0 of +0x1a80 into both divisor lanes.
// Returns obj+0x9b8 (left in rax by the original).
void* Invoke_14024d6e0(std::uint8_t** functor) {
    std::int32_t* pb = GB_G(std::int32_t*, 0x140d099b0);
    std::uint8_t* o = functor[0];
    float f0 = *reinterpret_cast<float*>(o + 0x1a80);
    float g = *reinterpret_cast<float*>(o + 0x1aa4);
    *reinterpret_cast<std::uint64_t*>(o + 0x9c8) = 0;
    std::uint8_t* r = o + 0x9b8;
    float e = *reinterpret_cast<float*>(o + 0x1aa0);
    std::int32_t ib = *pb;
    std::int32_t* pa = GB_G(std::int32_t*, 0x140d099a0);
    float blk[4] = {e, g, f0, f0};
    std::memcpy(r, blk, 16);
    std::int32_t ia = *pa;
    float out[2] = {static_cast<float>(ia) / f0, static_cast<float>(ib) / f0};
    std::memcpy(r + 0x18, out, 8);
    return r;
}

}  // namespace gt::world

GB_HOOK(0x14024cdd0, gt::world::Manager_14024cdd0)
GB_HOOK(0x14024ce10, gt::world::Manager_14024ce10)
GB_HOOK(0x14024ce40, gt::world::Invoke_14024ce40)
GB_HOOK(0x14024ce60, gt::world::Manager_14024ce60)
GB_HOOK(0x14024cea0, gt::world::Manager_14024cea0)
GB_HOOK(0x14024cee0, gt::world::Manager_14024cee0)
// 0x14024cf10 not hooked: 1-byte entry (ret) with no room for jmp rel32
GB_HOOK(0x14024cf20, gt::world::Manager_14024cf20)
GB_HOOK(0x14024cf50, gt::world::Manager_14024cf50)
GB_HOOK(0x14024cf80, gt::world::Invoke_14024cf80)
GB_HOOK(0x14024cf90, gt::world::Manager_14024cf90)
GB_HOOK(0x14024cfc0, gt::world::Manager_14024cfc0)
GB_HOOK(0x14024d000, gt::world::Manager_14024d000)
GB_HOOK(0x14024d040, gt::world::Invoke_14024d040)
GB_HOOK(0x14024d070, gt::world::Manager_14024d070)
GB_HOOK(0x14024d0a0, gt::world::Manager_14024d0a0)
GB_HOOK(0x14024d0d0, gt::world::Manager_14024d0d0)
GB_HOOK(0x14024d100, gt::world::Manager_14024d100)
GB_HOOK(0x14024d130, gt::world::Manager_14024d130)
GB_HOOK(0x14024d170, gt::world::Invoke_14024d170)
GB_HOOK(0x14024d180, gt::world::Manager_14024d180)
GB_HOOK(0x14024d1c0, gt::world::Manager_14024d1c0)
GB_HOOK(0x14024d200, gt::world::Manager_14024d200)
GB_HOOK(0x14024d240, gt::world::Invoke_14024d240)
GB_HOOK(0x14024d2c0, gt::world::Manager_14024d2c0)
GB_HOOK(0x14024d300, gt::world::Invoke_14024d300)
GB_HOOK(0x14024d3a0, gt::world::Manager_14024d3a0)
GB_HOOK(0x14024d3e0, gt::world::Manager_14024d3e0)
GB_HOOK(0x14024d420, gt::world::Manager_14024d420)
GB_HOOK(0x14024d450, gt::world::Manager_14024d450)
GB_HOOK(0x14024d490, gt::world::Invoke_14024d490)
GB_HOOK(0x14024d4a0, gt::world::Manager_14024d4a0)
GB_HOOK(0x14024d4e0, gt::world::Manager_14024d4e0)
GB_HOOK(0x14024d520, gt::world::Manager_14024d520)
GB_HOOK(0x14024d560, gt::world::Invoke_14024d560)
GB_HOOK(0x14024d600, gt::world::Manager_14024d600)
GB_HOOK(0x14024d640, gt::world::Manager_14024d640)
GB_HOOK(0x14024d680, gt::world::Invoke_14024d680)
GB_HOOK(0x14024d6b0, gt::world::Manager_14024d6b0)
GB_HOOK(0x14024d6e0, gt::world::Invoke_14024d6e0)
