// Batch gt-0143 (index 142): NativeWorldView std::function support code at
// 0x140256710..0x140256edd (text/chunks/14024e4c0.asm).
// Managers are libstdc++ _Function_handler::_M_manager instances for locally
// stored lambdas:
//   op 0 (__get_type_info)   -> *dest = &typeid(lambda) (original typeinfo VA, or
//                               the typeinfo pointer loaded from a .refptr slot)
//   op 1 (__get_functor_ptr) -> *dest = src
//   op 2 (__clone_functor)   -> copy the stored functor bytes (8 or 16), or
//                               nothing for empty lambdas
//   op 3 (__destroy_functor) -> nothing
// Always returns false (eax = 0).  Lambda names come from the typeinfo name
// strings in the image (NativeWorldView member lambdas).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {
inline bool ManagerPtr(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { *dest = *src; }
    return false;
}
inline bool ManagerPair(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { std::memcpy(dest, src, 16); }
    return false;
}
inline bool ManagerEmpty(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; }
    return false;
}
}  // namespace

// 0x140256710: _M_invoke for a std::function<void(NetAvatarConstructOwner&, u32)>
// wrapping a plain function pointer (typeinfo PFvRN2gt23NetAvatarConstructOwnerEjE):
// tail-calls the stored pointer with (owner, *arg).
void sub_140256710(void* const* functor, void* owner, const std::uint32_t* arg) {
    auto fn = reinterpret_cast<void (*)(void*, std::uint32_t)>(*functor);
    fn(owner, *arg);
}

// 0x140256720: _M_manager for the stored void(*)(NetAvatarConstructOwner&, u32) (typeinfo PFvRN2gt23NetAvatarConstructOwnerEjE, loaded via pointer at 0x140d069e0)
bool sub_140256720(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_G(void*, 0x140d069e0));
}

// 0x140256760: ControllerContext()::{lambda(std::string const&)#1}
bool sub_140256760(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c011d0));
}

// 0x140256790: UpdateLocalAvatarParent(...)::{lambda(u32)#2}
bool sub_140256790(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c011b0));
}

// 0x1402567d0: UpdateLocalAvatarParent(...)::{lambda()#2}
bool sub_1402567d0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c011a0));
}

// 0x140256810: UpdateLocalAvatarParent(...)::{lambda()#3}
bool sub_140256810(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01190));
}

// 0x140256850: UpdateLocalAvatarParent(...)::{lambda(u64)#1}
bool sub_140256850(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01180));
}

// 0x140256890: lambda returning the int behind the pointer at 0x140d099a0.
std::int32_t sub_140256890() { return *GB_G(const std::int32_t*, 0x140d099a0); }

// 0x1402568a0: UpdateLocalAvatarParent(...)::{lambda(u64)#2}::{lambda()#1}
bool sub_1402568a0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01170));
}

// 0x1402568d0: lambda returning the int behind the pointer at 0x140d099b0.
std::int32_t sub_1402568d0() { return *GB_G(const std::int32_t*, 0x140d099b0); }

// 0x1402568e0: UpdateLocalAvatarParent(...)::{lambda(u64)#2}::{lambda()#2}
bool sub_1402568e0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01160));
}

// 0x140256910: UpdateLocalAvatarParent(...)::{lambda(u64)#2}::{lambda()#3}
bool sub_140256910(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01150));
}

// 0x140256940: lambda returning float(int behind the pointer at 0x140d099a0) (cvtsi2ss).
float sub_140256940() { return static_cast<float>(*GB_G(const std::int32_t*, 0x140d099a0)); }

// 0x140256950: UpdateLocalAvatarParent(...)::{lambda(u64)#2}::{lambda()#4}
bool sub_140256950(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01140));
}

// 0x140256980: UpdateLocalAvatarParent(...)::{lambda(u64)#2}
bool sub_140256980(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01130));
}

// 0x1402569b0: UpdateLocalAvatarParent(...)::{lambda(NetAvatarConstructOwner&)#1}
bool sub_1402569b0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01120));
}

// 0x1402569f0: UpdateLocalAvatarParent(...)::{lambda(u64,float,float,float,float,int,u32)#1}
bool sub_1402569f0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01110));
}

// 0x140256a30: UpdateLocalAvatarMotion(...) lambda (typeinfo 0x140c01090)
bool sub_140256a30(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c01090));
}

// 0x140256a70: UpdateLocalAvatarMotion(...)::{lambda()#2}
bool sub_140256a70(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c01080));
}

// 0x140256ab0: UpdateLocalAvatarMotion(...)::{lambda()#3}
bool sub_140256ab0(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c01050));
}

// 0x140256af0: CheckAvatarData(...)::{lambda()#1}
bool sub_140256af0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01030));
}

// 0x140256b20: CheckAvatarData(...)::{lambda(int)#1}
bool sub_140256b20(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c01020));
}

// 0x140256b60: CheckAvatarData(...)::{lambda()#3}
bool sub_140256b60(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01000));
}

// 0x140256ba0: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#2}
bool sub_140256ba0(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c00fc0));
}

// 0x140256be0: UpdateControllerMovement(...)::{lambda(u64,float,float,float,float,int,u32)#1}
bool sub_140256be0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c00fb0));
}

// 0x140256c20: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda(NetAvatarConstructOwner&)#2}
bool sub_140256c20(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c00fa0));
}

// 0x140256c50: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda(NetAvatarConstructOwner&)#3}
bool sub_140256c50(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c00f90));
}

// 0x140256c90: lambda returning (captured pointer) + 0x1960.
char* sub_140256c90(char* const* functor) { return *functor + 0x1960; }

// 0x140256ca0: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda()#1}
bool sub_140256ca0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c00f80));
}

// 0x140256ce0: lambda(X&) returning (byte[+0x1c] == 1) & byte[+0xa0]
// (bitwise AND of the bytes, zero-extended to eax).
std::uint32_t sub_140256ce0(const void* /*functor*/, const std::uint8_t* obj) {
    std::uint8_t eq = static_cast<std::uint8_t>(obj[0x1c] == 1);
    return static_cast<std::uint8_t>(eq & obj[0xa0]);
}

// 0x140256d00: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda(WorldTileData&)#1}
bool sub_140256d00(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c00f70));
}

// 0x140256d30: lambda returning its single 8-byte capture (mov rax,[rcx]).
std::uint64_t sub_140256d30(const std::uint64_t* functor) { return *functor; }

// 0x140256d40: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda()#2}
bool sub_140256d40(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c00f60));
}

// 0x140256d80: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda(u64,int)#1}
bool sub_140256d80(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c00f50));
}

// 0x140256dc0: UpdateControllerMovement(...)::{lambda(NetAvatarConstructOwner&)#3}::{lambda()#3}
bool sub_140256dc0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c00f40));
}

// 0x140256e00: UpdateControllerMovement(...) lambda (typeinfo via pointer at 0x140d07cc0)
bool sub_140256e00(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_G(void*, 0x140d07cc0));
}

// 0x140256e30: UpdateControllerMovement(...) lambda (typeinfo via pointer at 0x140d07cb0)
bool sub_140256e30(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_G(void*, 0x140d07cb0));
}

// 0x140256e70: ApplyAcceleration(...)::{lambda()#1}
bool sub_140256e70(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c00ef0));
}

// 0x140256ea0: lambda(T* const&) returning the u32 at (*arg)+0x1e8.
std::uint32_t sub_140256ea0(const void* /*functor*/, char* const* arg) {
    return GB_FIELD(std::uint32_t, *arg, 0x1e8);
}

// 0x140256eb0: ApplyAcceleration(...)::{lambda(u64)#1}
bool sub_140256eb0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c00ee0));
}

}  // namespace gt::world

GB_HOOK(0x140256710, gt::world::sub_140256710)
GB_HOOK(0x140256720, gt::world::sub_140256720)
GB_HOOK(0x140256760, gt::world::sub_140256760)
GB_HOOK(0x140256790, gt::world::sub_140256790)
GB_HOOK(0x1402567d0, gt::world::sub_1402567d0)
GB_HOOK(0x140256810, gt::world::sub_140256810)
GB_HOOK(0x140256850, gt::world::sub_140256850)
GB_HOOK(0x140256890, gt::world::sub_140256890)
GB_HOOK(0x1402568a0, gt::world::sub_1402568a0)
GB_HOOK(0x1402568d0, gt::world::sub_1402568d0)
GB_HOOK(0x1402568e0, gt::world::sub_1402568e0)
GB_HOOK(0x140256910, gt::world::sub_140256910)
GB_HOOK(0x140256940, gt::world::sub_140256940)
GB_HOOK(0x140256950, gt::world::sub_140256950)
GB_HOOK(0x140256980, gt::world::sub_140256980)
GB_HOOK(0x1402569b0, gt::world::sub_1402569b0)
GB_HOOK(0x1402569f0, gt::world::sub_1402569f0)
GB_HOOK(0x140256a30, gt::world::sub_140256a30)
GB_HOOK(0x140256a70, gt::world::sub_140256a70)
GB_HOOK(0x140256ab0, gt::world::sub_140256ab0)
GB_HOOK(0x140256af0, gt::world::sub_140256af0)
GB_HOOK(0x140256b20, gt::world::sub_140256b20)
GB_HOOK(0x140256b60, gt::world::sub_140256b60)
GB_HOOK(0x140256ba0, gt::world::sub_140256ba0)
GB_HOOK(0x140256be0, gt::world::sub_140256be0)
GB_HOOK(0x140256c20, gt::world::sub_140256c20)
GB_HOOK(0x140256c50, gt::world::sub_140256c50)
GB_HOOK(0x140256c90, gt::world::sub_140256c90)
GB_HOOK(0x140256ca0, gt::world::sub_140256ca0)
GB_HOOK(0x140256ce0, gt::world::sub_140256ce0)
GB_HOOK(0x140256d00, gt::world::sub_140256d00)
GB_HOOK(0x140256d30, gt::world::sub_140256d30)
GB_HOOK(0x140256d40, gt::world::sub_140256d40)
GB_HOOK(0x140256d80, gt::world::sub_140256d80)
GB_HOOK(0x140256dc0, gt::world::sub_140256dc0)
GB_HOOK(0x140256e00, gt::world::sub_140256e00)
GB_HOOK(0x140256e30, gt::world::sub_140256e30)
GB_HOOK(0x140256e70, gt::world::sub_140256e70)
GB_HOOK(0x140256ea0, gt::world::sub_140256ea0)
GB_HOOK(0x140256eb0, gt::world::sub_140256eb0)
