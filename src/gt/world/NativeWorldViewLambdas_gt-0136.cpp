// Batch gt-0136 (index 135): NativeWorldView lambda support code at
// 0x14024c520..0x14024cd90 (text/chunks/1402428b0.asm).
// Most functions are libstdc++ std::function _Function_handler::_M_manager
// instances for locally stored lambdas:
//   op 0 (__get_type_info)   -> *dest = &typeid(lambda) (original typeinfo VA)
//   op 1 (__get_functor_ptr) -> *dest = src
//   op 2 (__clone_functor)   -> copy the stored functor bytes (8 or 16), or
//                               nothing for empty lambdas
//   op 3 (__destroy_functor) -> nothing
// Always returns false (eax = 0).  Lambda names come from IDA's RTTI names.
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

// DestroyedTile(...)::{lambda(ParticleSystem&,unsigned,array<float,5> const&)#1}::{lambda(float,float,std::string const&)#1}
GB_MGR_PTR(14024c520, 0x140bfc018)
// ReceiveAvatarSettings(...)::{lambda()#4}::{lambda()#1}
GB_MGR_PTR(14024c560, 0x140bfbff8)
// UpdateReceiver(...)::{lambda()#1}
GB_MGR_PTR(14024c5a0, 0x140bfbfe8)
// ReceiveMovement(...)::{lambda()#1}
GB_MGR_PTR(14024c5e0, 0x140bfbfd8)
// ReceiveMovement(...)::{lambda()#2}
GB_MGR_PTR(14024c620, 0x140bfbfc8)
// ReceiveMovement(...)::{lambda(std::string const&)#1}
GB_MGR_EMPTY(14024c660, 0x140bfbfb8)
// ReceiveCharacter(...)::{lambda()#1}
GB_MGR_PTR(14024c6a0, 0x140bfbfa8)
// ProcessAvatarTileEffects(...)::{lambda()#2}
GB_MGR_PTR(14024c6e0, 0x140bfbf98)
// ProcessAvatarTileEffects(...)::{lambda()#3}
GB_MGR_PTR(14024c720, 0x140bfbf88)
// ProcessAvatarTileEffects(...)::{lambda()#4}
GB_MGR_PAIR(14024c760, 0x140bfbf78)
// typeinfo at 0x140bfbf68 (not named by IDA)
GB_MGR_EMPTY(14024c7a0, 0x140bfbf68)
// ProcessCheckpointTile(...)::{lambda(WorldTileData&)#2}::{lambda(TileExtra&)#1}::{lambda()#1}
GB_MGR_EMPTY(14024c7d0, 0x140bfbf58)
// ProcessCheckpointTile(...)::{lambda(WorldTileData&,int)#1}::{lambda()#1}
GB_MGR_EMPTY(14024c800, 0x140bfbf48)
// VerifyClothingDraw(...)::{lambda()#4}
GB_MGR_PTR(14024c8b0, 0x140bfbf38)
// VerifyClothingDraw(...)::{lambda()#10}
GB_MGR_PTR(14024c900, 0x140bfbf28)
// VerifyGraphicDetail()::{lambda(float,float)#1}
GB_MGR_EMPTY(14024c940, 0x140bfbf18)
// VerifyTileAutoDoors()::{lambda()#1}
GB_MGR_EMPTY(14024c970, 0x140bfbf08)
// VerifyTileAutoDoors()::{lambda()#2}
GB_MGR_EMPTY(14024c9a0, 0x140bfbef8)
// VerifyTileAutoDoors()::{lambda(std::string const&)#1}
GB_MGR_PAIR(14024c9d0, 0x140bfbee8)
// VerifyTileAutoDoors()::{lambda(TextManagerAddContext&)#1}
GB_MGR_PTR(14024ca10, 0x140bfbed8)
// VerifyTileSigns()::{lambda(u32,u32,u32,std::string const&)#1}::{lambda()#1}
GB_MGR_EMPTY(14024ca50, 0x140bfbec8)
// VerifyTileSigns()::{lambda()#1}::{lambda(TextManagerAddContext&)#1}
GB_MGR_PTR(14024ca80, 0x140bfbeb8)
// VerifyTileSigns()::{lambda(float,float)#1}
GB_MGR_EMPTY(14024cac0, 0x140bfbea8)
// VerifyTileExtras()::{lambda(u32,u32,u32,vector<u8> const&)#1}::{lambda()#1}
GB_MGR_EMPTY(14024caf0, 0x140bfbe98)
// VerifyTileExtras()::{lambda(u32,u32,u32,vector<u8> const&)#1}::{lambda()#2}
GB_MGR_EMPTY(14024cb50, 0x140bfbe88)
// VerifyTileExtras()::{lambda(TextManagerAddContext&)#1}
GB_MGR_PTR(14024cb80, 0x140bfbe78)
// VerifyTileExtras()::{lambda(TextManagerAddContext&)#2}
GB_MGR_PTR(14024cbc0, 0x140bfbe68)
// VerifyTileExtras()::{lambda(float,float)#1}
GB_MGR_EMPTY(14024cc00, 0x140bfbe58)
// VerifyTileExtras()::{lambda(float,float)#2}
GB_MGR_EMPTY(14024cc30, 0x140bfbe48)
// VerifyBubblePositions(std::string const&)::{lambda(TextManagerAddContext&)#1}
GB_MGR_PTR(14024cc60, 0x140bfbe38)
// VerifyAvatarDamage()::{lambda(u32)#1}::{lambda(SpawnData&,bool)#1}
GB_MGR_PTR(14024cca0, 0x140bfbe28)
// VerifyAvatarDamage()::{lambda(float,float)#1}
GB_MGR_EMPTY(14024cce0, 0x140bfbe18)
// VerifyAvatarDamage()::{lambda(SpawnData&,bool)#1}
GB_MGR_PTR(14024cd10, 0x140bfbe08)
// VerifyAvatarDamage()::{lambda(float,float)#2}
GB_MGR_EMPTY(14024cd60, 0x140bfbdf8)
// VerifyWallHang()::{lambda(u32)#1}::{lambda(SpawnData&,bool)#1}
GB_MGR_PTR(14024cd90, 0x140bfbde8)

#undef GB_MGR_PTR
#undef GB_MGR_PAIR
#undef GB_MGR_EMPTY

// 0x14024c690: _M_invoke of a lambda returning its single 8-byte capture
// (mov rax,[rcx]).
std::uint64_t sub_14024c690(const std::uint64_t* storage) { return *storage; }

// 0x14024c8f0: same body as 0x14024c690 (separate instance).
std::uint64_t sub_14024c8f0(const std::uint64_t* storage) { return *storage; }

// 0x14024c830: lambda invoker; the functor holds one object pointer P.
// Zeroes the qword at P+0x9c8, writes four floats at P+0x9b8 =
// {P[0x1aa0], P[0x1aa4], P[0x1a80], P[0x1a80]} and two floats at P+0x9d0 =
// {float(*int@[0x140d099a0]) / P[0x1a80], float(*int@[0x140d099b0]) / P[0x1a80]}
// (divps lanes 0/1; lanes 2/3 divide 0 by the constants at 0x140bfc2b8 and are
// discarded).  Returns P+0x9b8 in rax.
void* sub_14024c830(void* const* functor) {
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

// 0x14024cb20: 48-bit LCG (drand48 constants); the state lives behind the
// pointer stored at 0x140d04bc0 (same body as 0x140151e80).
std::uint64_t sub_14024cb20() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dULL * *state + 0xb) & 0xffffffffffffULL;
    *state = v;
    return v >> 17;
}

// 0x14024cd50: empty function (single ret). Not hooked (entry too small).
void sub_14024cd50() {}

}  // namespace gt::world

GB_HOOK(0x14024c520, gt::world::sub_14024c520)
GB_HOOK(0x14024c560, gt::world::sub_14024c560)
GB_HOOK(0x14024c5a0, gt::world::sub_14024c5a0)
GB_HOOK(0x14024c5e0, gt::world::sub_14024c5e0)
GB_HOOK(0x14024c620, gt::world::sub_14024c620)
GB_HOOK(0x14024c660, gt::world::sub_14024c660)
GB_HOOK(0x14024c690, gt::world::sub_14024c690)
GB_HOOK(0x14024c6a0, gt::world::sub_14024c6a0)
GB_HOOK(0x14024c6e0, gt::world::sub_14024c6e0)
GB_HOOK(0x14024c720, gt::world::sub_14024c720)
GB_HOOK(0x14024c760, gt::world::sub_14024c760)
GB_HOOK(0x14024c7a0, gt::world::sub_14024c7a0)
GB_HOOK(0x14024c7d0, gt::world::sub_14024c7d0)
GB_HOOK(0x14024c800, gt::world::sub_14024c800)
GB_HOOK(0x14024c830, gt::world::sub_14024c830)
GB_HOOK(0x14024c8b0, gt::world::sub_14024c8b0)
GB_HOOK(0x14024c8f0, gt::world::sub_14024c8f0)
GB_HOOK(0x14024c900, gt::world::sub_14024c900)
GB_HOOK(0x14024c940, gt::world::sub_14024c940)
GB_HOOK(0x14024c970, gt::world::sub_14024c970)
GB_HOOK(0x14024c9a0, gt::world::sub_14024c9a0)
GB_HOOK(0x14024c9d0, gt::world::sub_14024c9d0)
GB_HOOK(0x14024ca10, gt::world::sub_14024ca10)
GB_HOOK(0x14024ca50, gt::world::sub_14024ca50)
GB_HOOK(0x14024ca80, gt::world::sub_14024ca80)
GB_HOOK(0x14024cac0, gt::world::sub_14024cac0)
GB_HOOK(0x14024caf0, gt::world::sub_14024caf0)
GB_HOOK(0x14024cb20, gt::world::sub_14024cb20)
GB_HOOK(0x14024cb50, gt::world::sub_14024cb50)
GB_HOOK(0x14024cb80, gt::world::sub_14024cb80)
GB_HOOK(0x14024cbc0, gt::world::sub_14024cbc0)
GB_HOOK(0x14024cc00, gt::world::sub_14024cc00)
GB_HOOK(0x14024cc30, gt::world::sub_14024cc30)
GB_HOOK(0x14024cc60, gt::world::sub_14024cc60)
GB_HOOK(0x14024cca0, gt::world::sub_14024cca0)
GB_HOOK(0x14024cce0, gt::world::sub_14024cce0)
GB_HOOK(0x14024cd10, gt::world::sub_14024cd10)
// 0x14024cd50 not hooked: 1-byte entry (ret) followed directly by the next function.
GB_HOOK(0x14024cd60, gt::world::sub_14024cd60)
GB_HOOK(0x14024cd90, gt::world::sub_14024cd90)
