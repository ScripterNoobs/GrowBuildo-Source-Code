// Batch gt-0135 (index 134): NativeWorldView lambda support code at
// 0x14024bc70..0x14024c51d (text/chunks/1402428b0.asm).
// Most functions are libstdc++ std::function _Function_handler::_M_manager
// instances for locally stored lambdas:
//   op 0 (__get_type_info)   -> *dest = &typeid(lambda) (original typeinfo VA)
//   op 1 (__get_functor_ptr) -> *dest = src
//   op 2 (__clone_functor)   -> copy the stored functor bytes (8 or 16), or
//                               nothing for empty lambdas
//   op 3 (__destroy_functor) -> nothing
// Always returns false (eax = 0).  Lambda names come from IDA RTTI names.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {
// Functor = one 8-byte capture (mov rax,[rdx]; mov [rcx],rax for op 2).
inline bool ManagerPtr(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { *dest = *src; }
    return false;
}
// Functor = 16 bytes of captures (movdqu/movups for op 2).
inline bool ManagerPair(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { std::memcpy(dest, src, 16); }
    return false;
}
// Empty (captureless) functor: op 2 copies nothing.
inline bool ManagerEmpty(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; }
    return false;
}
}  // namespace

#define GB_MGR_PTR(VA, TI)                                                   \
    bool sub_##VA(void** dest, void** src, std::int32_t op) {                \
        return ManagerPtr(dest, src, op, GB_GP(void, TI));                   \
    }
#define GB_MGR_PAIR(VA, TI)                                                  \
    bool sub_##VA(void** dest, void** src, std::int32_t op) {                \
        return ManagerPair(dest, src, op, GB_GP(void, TI));                  \
    }
#define GB_MGR_EMPTY(VA, TI)                                                 \
    bool sub_##VA(void** dest, void* src, std::int32_t op) {                 \
        return ManagerEmpty(dest, src, op, GB_GP(void, TI));                 \
    }

// BackgroundOwner()::{lambda()#4}
GB_MGR_PTR(14024bc70, 0x140bfc248)
// BackgroundOwner()::{lambda()#5}
GB_MGR_PTR(14024bcc0, 0x140bfc238)
// BackgroundOwner()::{lambda()#6}
GB_MGR_PTR(14024bd50, 0x140bfc228)
// BackgroundOwner()::{lambda()#7}
GB_MGR_PTR(14024bd90, 0x140bfc218)
// BackgroundOwner()::{lambda()#8}
GB_MGR_PTR(14024bdd0, 0x140bfc208)
// VerifyPineappleArena(...)::{lambda(SpawnData&,unsigned)#1}
GB_MGR_EMPTY(14024be30, 0x140bfc1f8)
// VerifyPineappleArena(...)::{lambda(float,float)#1}
GB_MGR_EMPTY(14024be70, 0x140bfc1e8)
// PinchMod(float)::{lambda(float,bool)#1}
GB_MGR_PTR(14024bea0, 0x140bfc1d8)
// DrawWorldObjectLayers(...)::{lambda(int,int)#1}
GB_MGR_EMPTY(14024bee0, 0x140bfc1c8)
// DrawWorldDrops(...)::{lambda(DrawObjectView&)#1}::{lambda()#1}
GB_MGR_EMPTY(14024bf10, 0x140bfc1b8)
// DrawWithLighting(...)::{lambda()#5}::{lambda(NativeWorldFish&)#1}
GB_MGR_PAIR(14024bf40, 0x140bfc188)
// DrawWithLighting(...)::{lambda(WorldRendererMusicContext&)#1}
GB_MGR_PAIR(14024bf80, 0x140bfc178)
// DrawWithLighting(...)::{lambda(Particle const&,WorldCameraImage const&)#1}
GB_MGR_PTR(14024bfc0, 0x140bfc168)
// DrawWithLighting(...)::{lambda()#11}
GB_MGR_EMPTY(14024c000, 0x140bfc158)
// DrawWithLighting(...)::{lambda()#12}
GB_MGR_PTR(14024c0b0, 0x140bfc148)
// PlayPositioned(float,float,std::string const&)::{lambda()#1}
GB_MGR_PTR(14024c0f0, 0x140bfc138)
// PlayPositioned(...)::{lambda(std::string const&,float)#1}
GB_MGR_PAIR(14024c130, 0x140bfc128)
// OnPunchMusic(...)::{lambda()#2}::{lambda()#1}
GB_MGR_PTR(14024c170, 0x140bfc118)
// OnRemoteTrampoline(...)::{lambda()#1}
GB_MGR_EMPTY(14024c1b0, 0x140bfc108)
// OnWallHang(...)::{lambda(std::string const&)#1}
GB_MGR_PAIR(14024c1e0, 0x140bfc0f8)
// OnDamage(...)::{lambda(NetAvatarConstructOwner&,std::string const&)#1}
GB_MGR_PTR(14024c220, 0x140bfc0e8)
// OnDamage(...)::{lambda(float,float,std::string const&)#1}
GB_MGR_PTR(14024c260, 0x140bfc0d8)
// OnDamage(...)::{lambda()#1}
GB_MGR_EMPTY(14024c2a0, 0x140bfc0c8)
// ContactTrampoline(...)::{lambda()#1}
GB_MGR_EMPTY(14024c2d0, 0x140bfc0b8)
// ContactTrampoline(...)::{lambda(float,float,std::string const&)#1}
GB_MGR_PTR(14024c300, 0x140bfc0a8)
// Adventure(...)::{lambda(float,float,std::string const&)#1}
GB_MGR_PTR(14024c340, 0x140bfc098)
// UpdateWorldMusic(...)::{lambda(WorldRendererMusicContext&)#1}
GB_MGR_PTR(14024c380, 0x140bfc088)
// Update(...)::{lambda()#1}
GB_MGR_EMPTY(14024c3c0, 0x140bfc078)
// Update(...)::{lambda()#2}::{lambda(std::string const&)#1}
GB_MGR_PAIR(14024c3f0, 0x140bfc068)
// Update(...)::{lambda(NativeWorldFish&)#1}
GB_MGR_PAIR(14024c430, 0x140bfc058)
// Update(...)::{lambda()#7}
GB_MGR_EMPTY(14024c470, 0x140bfc048)
// Update(...)::{lambda(TextManagerAddContext&)#1}
GB_MGR_PTR(14024c4a0, 0x140bfc038)
// typeinfo at 0x140bfc028 (not named by IDA)
GB_MGR_EMPTY(14024c4f0, 0x140bfc028)

#undef GB_MGR_PTR
#undef GB_MGR_PAIR
#undef GB_MGR_EMPTY

// 0x14024bcb0: lambda invoker; functor holds object pointer P, returns P[0x10c8].
float sub_14024bcb0(void* const* functor) {
    return GB_FIELD(float, *functor, 0x10c8);
}

// 0x14024bd00: lambda invoker; functor holds object pointer P.  Calls the
// std::function at *(P+0x9b0) (if non-null and non-empty: _M_manager at +0x10)
// through its _M_invoker (+0x18); returns the result if it is non-null and its
// byte at +0x18c is set, else null.
void* sub_14024bd00(void* const* functor) {
    char* fn = GB_FIELD(char*, *functor, 0x9b0);
    if (fn == nullptr) return nullptr;
    if (GB_FIELD(void*, fn, 0x10) == nullptr) return nullptr;
    using Invoker = void* (*)(void*);
    void* r = GB_FIELD(Invoker, fn, 0x18)(fn);
    if (r == nullptr) return nullptr;
    if (GB_FIELD(std::uint8_t, r, 0x18c) == 0) return nullptr;
    return r;
}

// 0x14024be10 / 0x14024be20 / 0x14024be60: empty functions (single ret).
void sub_14024be10() {}
void sub_14024be20() {}
void sub_14024be60() {}

// 0x14024c030: lambda invoker; same body as 0x14024c830 (batch gt-0136).
// Zeroes P+0x9c8, writes {P[0x1aa0], P[0x1aa4], P[0x1a80], P[0x1a80]} at
// P+0x9b8 and {float(*int@[0x140d099a0]) / P[0x1a80],
// float(*int@[0x140d099b0]) / P[0x1a80]} at P+0x9d0.  Returns P+0x9b8.
void* sub_14024c030(void* const* functor) {
    const std::int32_t* py = GB_G(const std::int32_t*, 0x140d099b0);
    char* p = static_cast<char*>(*functor);
    float a = GB_FIELD(float, p, 0x1a80);
    float c = GB_FIELD(float, p, 0x1aa4);
    GB_FIELD(std::uint64_t, p, 0x9c8) = 0;
    float d = GB_FIELD(float, p, 0x1aa0);
    std::int32_t y = *py;
    const std::int32_t* px = GB_G(const std::int32_t*, 0x140d099a0);
    const float out4[4] = {d, c, a, a};
    std::memcpy(p + 0x9b8, out4, 16);
    std::int32_t x = *px;
    float r0 = static_cast<float>(x) / a;
    float r1 = static_cast<float>(y) / a;
    GB_FIELD(float, p, 0x9d0) = r0;
    GB_FIELD(float, p, 0x9d4) = r1;
    return p + 0x9b8;
}

// 0x14024c4e0: returns 0 (xor eax,eax; ret).
std::uint64_t sub_14024c4e0() { return 0; }

}  // namespace gt::world

GB_HOOK(0x14024bc70, gt::world::sub_14024bc70)
GB_HOOK(0x14024bcb0, gt::world::sub_14024bcb0)
GB_HOOK(0x14024bcc0, gt::world::sub_14024bcc0)
GB_HOOK(0x14024bd00, gt::world::sub_14024bd00)
GB_HOOK(0x14024bd50, gt::world::sub_14024bd50)
GB_HOOK(0x14024bd90, gt::world::sub_14024bd90)
GB_HOOK(0x14024bdd0, gt::world::sub_14024bdd0)
// 0x14024be10 not hooked: entry too small to patch (padding counts as next function).
// 0x14024be20 not hooked: entry too small to patch (padding counts as next function).
GB_HOOK(0x14024be30, gt::world::sub_14024be30)
// 0x14024be60 not hooked: entry too small to patch (padding counts as next function).
GB_HOOK(0x14024be70, gt::world::sub_14024be70)
GB_HOOK(0x14024bea0, gt::world::sub_14024bea0)
GB_HOOK(0x14024bee0, gt::world::sub_14024bee0)
GB_HOOK(0x14024bf10, gt::world::sub_14024bf10)
GB_HOOK(0x14024bf40, gt::world::sub_14024bf40)
GB_HOOK(0x14024bf80, gt::world::sub_14024bf80)
GB_HOOK(0x14024bfc0, gt::world::sub_14024bfc0)
GB_HOOK(0x14024c000, gt::world::sub_14024c000)
GB_HOOK(0x14024c030, gt::world::sub_14024c030)
GB_HOOK(0x14024c0b0, gt::world::sub_14024c0b0)
GB_HOOK(0x14024c0f0, gt::world::sub_14024c0f0)
GB_HOOK(0x14024c130, gt::world::sub_14024c130)
GB_HOOK(0x14024c170, gt::world::sub_14024c170)
GB_HOOK(0x14024c1b0, gt::world::sub_14024c1b0)
GB_HOOK(0x14024c1e0, gt::world::sub_14024c1e0)
GB_HOOK(0x14024c220, gt::world::sub_14024c220)
GB_HOOK(0x14024c260, gt::world::sub_14024c260)
GB_HOOK(0x14024c2a0, gt::world::sub_14024c2a0)
GB_HOOK(0x14024c2d0, gt::world::sub_14024c2d0)
GB_HOOK(0x14024c300, gt::world::sub_14024c300)
GB_HOOK(0x14024c340, gt::world::sub_14024c340)
GB_HOOK(0x14024c380, gt::world::sub_14024c380)
GB_HOOK(0x14024c3c0, gt::world::sub_14024c3c0)
GB_HOOK(0x14024c3f0, gt::world::sub_14024c3f0)
GB_HOOK(0x14024c430, gt::world::sub_14024c430)
GB_HOOK(0x14024c470, gt::world::sub_14024c470)
GB_HOOK(0x14024c4a0, gt::world::sub_14024c4a0)
// 0x14024c4e0 not hooked: entry too small to patch (padding counts as next function).
GB_HOOK(0x14024c4f0, gt::world::sub_14024c4f0)
