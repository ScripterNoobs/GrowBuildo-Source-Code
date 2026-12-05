// Batch gt-0479 (index 478): 0x1407f7110 .. 0x1407fd6d6.
// gt::NativePetBattleOwners / NativePetBattleRenderer std::function plumbing:
// _M_manager bodies of locally stored lambdas (type names from RTTI), constant
// lambda invokers, and the BindPosition / BindSetup random-range invokers
// (std::function override, else host RNG std::function, else lrand48 LCG).
// Translated from the assembly (rebuild-asm/text/chunks/1407f7110.asm),
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::avatar {

namespace {

// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor (8-byte functor
// stored locally); op 3 __destroy_functor does nothing.
inline std::uint32_t ManagerLocal8(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Empty lambda: clone and destroy are no-ops.
inline std::uint32_t ManagerEmpty(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

// The captured owner object holds three std::function members:
//   +0x1e0 int(int,int) range override, +0x200 float(float,float) range
//   override, +0x220 int() random source.
// layout: owner +0x1e0/+0x200/+0x220 std::function (manager at +0x10, invoker at +0x18)
inline void* FnManager(std::uint8_t* o, std::uint32_t off) {
    return *reinterpret_cast<void**>(o + off + 0x10);
}
inline void* FnInvoker(std::uint8_t* o, std::uint32_t off) {
    return *reinterpret_cast<void**>(o + off + 0x18);
}

// Fallback random source: lrand48-style LCG on the state reached through the
// original pointer slot 0x140d04bc0.
inline std::int32_t HostRandom(std::uint8_t* o) {
    if (FnManager(o, 0x220) != nullptr) {
        return reinterpret_cast<std::int32_t (*)(void*)>(FnInvoker(o, 0x220))(o + 0x220);
    }
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t x = (*state * 0x5deece66dULL + 0xb) & 0xffffffffffffULL;
    *state = x;
    return static_cast<std::int32_t>(x >> 17);
}

inline float RandomRangeF(void** functor, const float* a, const float* b) {
    std::uint8_t* o = static_cast<std::uint8_t*>(*functor);
    float hi = *b;
    float lo = *a;
    if (FnManager(o, 0x200) != nullptr) {
        float a_copy = lo;
        float b_copy = hi;
        return reinterpret_cast<float (*)(void*, float*, float*)>(FnInvoker(o, 0x200))(o + 0x200, &a_copy, &b_copy);
    }
    std::int32_t r = HostRandom(o);
    // cvtsi2ss; mulss [0x140cba680]; mulss (hi-lo); addss lo
    return static_cast<float>(r) * GB_G(float, 0x140cba680) * (hi - lo) + lo;
}

inline std::int32_t RandomRangeI(void** functor, const std::int32_t* a, const std::int32_t* b) {
    std::int32_t hi = *b;
    std::int32_t lo = *a;
    std::uint8_t* o = static_cast<std::uint8_t*>(*functor);
    if (FnManager(o, 0x1e0) != nullptr) {
        std::int32_t a_copy = lo;
        std::int32_t b_copy = hi;
        return reinterpret_cast<std::int32_t (*)(void*, std::int32_t*, std::int32_t*)>(FnInvoker(o, 0x1e0))(o + 0x1e0, &a_copy, &b_copy);
    }
    if (hi == lo) return lo;
    std::int32_t r = HostRandom(o);
    std::int32_t span = hi - lo;
    return r % span + lo;
}

}  // namespace

// _M_manager: gt::NativePetBattleOwners::BindEffects(void)::{lambda(float,float,std::string const&)#1}
std::uint32_t Manager_1407fcd00(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba640));
}

// _M_manager: gt::NativePetBattleRenderer::UpdateFromNetAvatar(gt::SpawnData &,gt::NetAvatarConstructOwner *,unsigned int,gt::AvatarRenderHandoffContext &)::{lambda(unsigned int)#1}
std::uint32_t Manager_1407fcd40(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba630));
}

// _M_manager: lambda typeinfo via pointer slot 0x140d07a30
std::uint32_t Manager_1407fcd80(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d07a30));
}

// _M_manager: gt::NativePetBattleRenderer::UpdateFromNetAvatar(gt::SpawnData &,gt::NetAvatarConstructOwner *,unsigned int,gt::AvatarRenderHandoffContext &)::{lambda(unsigned int,unsigned char)#1}
std::uint32_t Manager_1407fcdc0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba620));
}

// _M_manager: gt::NativePetBattleRenderer::BindModifierFlags(gt::AvatarClothingModifiedContext &)::{lambda(void)#1}
std::uint32_t Manager_1407fce00(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba600));
}

// _M_manager: gt::NativePetBattleRenderer::BindModifierFlags(gt::AvatarClothingModifiedContext &)::{lambda(unsigned int)#1}
std::uint32_t Manager_1407fce40(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba5f0));
}

// constant-returning lambda invoker (mov eax,0x1000000)
std::uint32_t ConstInvoker_1407fce80() { return 0x1000000u; }

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(void)#1}
std::uint32_t Manager_1407fce90(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba5e0));
}

// constant-returning lambda invoker (mov eax,0x2000000)
std::uint32_t ConstInvoker_1407fcec0() { return 0x2000000u; }

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(void)#2}
std::uint32_t Manager_1407fced0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba5d0));
}

// constant-returning lambda invoker (mov eax,0x3000000)
std::uint32_t ConstInvoker_1407fcf00() { return 0x3000000u; }

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(void)#3}
std::uint32_t Manager_1407fcf10(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba5c0));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int)#1}
std::uint32_t Manager_1407fcf40(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba5b0));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int,unsigned int,unsigned int)#1}
std::uint32_t Manager_1407fcf80(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba5a0));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int,unsigned int,unsigned int)#2}
std::uint32_t Manager_1407fcfc0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba590));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int,unsigned int,unsigned char)#1}
std::uint32_t Manager_1407fd000(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba580));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int,unsigned int,unsigned char)#2}
std::uint32_t Manager_1407fd040(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba570));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int,unsigned int)#1}
std::uint32_t Manager_1407fd080(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba560));
}

// _M_manager: lambda typeinfo via pointer slot 0x140d07970
std::uint32_t Manager_1407fd0b0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d07970));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int)#3}
std::uint32_t Manager_1407fd0f0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba550));
}

// _M_manager: lambda typeinfo via pointer slot 0x140d07980
std::uint32_t Manager_1407fd130(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d07980));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int,int,unsigned int,unsigned int,float)#1}
std::uint32_t Manager_1407fd170(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba540));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int)#4}
std::uint32_t Manager_1407fd1b0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba530));
}

// _M_manager: gt::NativePetBattleOwners::BindSession(void)::{lambda(unsigned int)#5}
std::uint32_t Manager_1407fd1f0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba520));
}

// gt::NativePetBattleOwners::BindPosition(void)::{lambda(float,float)#1} invoker (manager 0x1407fd300)
float RandomRangeF_1407fd230(void** functor, const float* a, const float* b) { return RandomRangeF(functor, a, b); }

// _M_manager: gt::NativePetBattleOwners::BindPosition(void)::{lambda(float,float)#1}
std::uint32_t Manager_1407fd300(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba510));
}

// gt::NativePetBattleOwners::BindPosition(void)::{lambda(int,int)#1} invoker (manager 0x1407fd400)
std::int32_t RandomRangeI_1407fd340(void** functor, const std::int32_t* a, const std::int32_t* b) { return RandomRangeI(functor, a, b); }

// _M_manager: gt::NativePetBattleOwners::BindPosition(void)::{lambda(int,int)#1}
std::uint32_t Manager_1407fd400(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba500));
}

// _M_manager: lambda typeinfo via pointer slot 0x140d07990
std::uint32_t Manager_1407fd440(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d07990));
}

// _M_manager: gt::NativePetBattleOwners::BindSetup(void)::{lambda(void)#1}
std::uint32_t Manager_1407fd480(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba4f0));
}

// gt::NativePetBattleOwners::BindSetup(void)::{lambda(float,float)#1} invoker (manager 0x1407fd590)
float RandomRangeF_1407fd4c0(void** functor, const float* a, const float* b) { return RandomRangeF(functor, a, b); }

// _M_manager: gt::NativePetBattleOwners::BindSetup(void)::{lambda(float,float)#1}
std::uint32_t Manager_1407fd590(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba4e0));
}

// gt::NativePetBattleOwners::BindSetup(void)::{lambda(int,int)#1} invoker (manager 0x1407fd690)
std::int32_t RandomRangeI_1407fd5d0(void** functor, const std::int32_t* a, const std::int32_t* b) { return RandomRangeI(functor, a, b); }

// _M_manager: gt::NativePetBattleOwners::BindSetup(void)::{lambda(int,int)#1}
std::uint32_t Manager_1407fd690(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba4d0));
}

// constant-returning lambda invoker (mov eax,0x2000000)
std::uint32_t ConstInvoker_1407fd6d0() { return 0x2000000u; }

}  // namespace gt::avatar

GB_HOOK(0x1407fcd00, gt::avatar::Manager_1407fcd00)
GB_HOOK(0x1407fcd40, gt::avatar::Manager_1407fcd40)
GB_HOOK(0x1407fcd80, gt::avatar::Manager_1407fcd80)
GB_HOOK(0x1407fcdc0, gt::avatar::Manager_1407fcdc0)
GB_HOOK(0x1407fce00, gt::avatar::Manager_1407fce00)
GB_HOOK(0x1407fce40, gt::avatar::Manager_1407fce40)
GB_HOOK(0x1407fce80, gt::avatar::ConstInvoker_1407fce80)
GB_HOOK(0x1407fce90, gt::avatar::Manager_1407fce90)
GB_HOOK(0x1407fcec0, gt::avatar::ConstInvoker_1407fcec0)
GB_HOOK(0x1407fced0, gt::avatar::Manager_1407fced0)
GB_HOOK(0x1407fcf00, gt::avatar::ConstInvoker_1407fcf00)
GB_HOOK(0x1407fcf10, gt::avatar::Manager_1407fcf10)
GB_HOOK(0x1407fcf40, gt::avatar::Manager_1407fcf40)
GB_HOOK(0x1407fcf80, gt::avatar::Manager_1407fcf80)
GB_HOOK(0x1407fcfc0, gt::avatar::Manager_1407fcfc0)
GB_HOOK(0x1407fd000, gt::avatar::Manager_1407fd000)
GB_HOOK(0x1407fd040, gt::avatar::Manager_1407fd040)
GB_HOOK(0x1407fd080, gt::avatar::Manager_1407fd080)
GB_HOOK(0x1407fd0b0, gt::avatar::Manager_1407fd0b0)
GB_HOOK(0x1407fd0f0, gt::avatar::Manager_1407fd0f0)
GB_HOOK(0x1407fd130, gt::avatar::Manager_1407fd130)
GB_HOOK(0x1407fd170, gt::avatar::Manager_1407fd170)
GB_HOOK(0x1407fd1b0, gt::avatar::Manager_1407fd1b0)
GB_HOOK(0x1407fd1f0, gt::avatar::Manager_1407fd1f0)
GB_HOOK(0x1407fd230, gt::avatar::RandomRangeF_1407fd230)
GB_HOOK(0x1407fd300, gt::avatar::Manager_1407fd300)
GB_HOOK(0x1407fd340, gt::avatar::RandomRangeI_1407fd340)
GB_HOOK(0x1407fd400, gt::avatar::Manager_1407fd400)
GB_HOOK(0x1407fd440, gt::avatar::Manager_1407fd440)
GB_HOOK(0x1407fd480, gt::avatar::Manager_1407fd480)
GB_HOOK(0x1407fd4c0, gt::avatar::RandomRangeF_1407fd4c0)
GB_HOOK(0x1407fd590, gt::avatar::Manager_1407fd590)
GB_HOOK(0x1407fd5d0, gt::avatar::RandomRangeI_1407fd5d0)
GB_HOOK(0x1407fd690, gt::avatar::Manager_1407fd690)
GB_HOOK(0x1407fd6d0, gt::avatar::ConstInvoker_1407fd6d0)
