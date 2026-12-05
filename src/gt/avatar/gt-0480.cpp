// Batch gt-0480 (index 479): 0x1407fd6e0 .. 0x1407fe2b0.
// gt::NativePetBattleOwners BindEffects / BindInit / BindTick std::function
// plumbing: _M_manager bodies of locally stored lambdas (type names from the
// typeinfo name strings), constant lambda invokers, the random-range invokers
// (std::function override, else host RNG std::function, else lrand48 LCG on
// the state behind pointer slot 0x140d04bc0) and one id-lookup invoker.
// Translated from the assembly (rebuild-asm/text/chunks/1407f7110.asm),
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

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

// Same for a 16-byte locally stored functor (movdqu/movups clone).
inline std::uint32_t ManagerLocal16(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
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

// layout: std::function at owner+off (manager at +0x10, invoker at +0x18)
inline void* FnManager(std::uint8_t* o, std::uint32_t off) {
    return *reinterpret_cast<void**>(o + off + 0x10);
}
inline void* FnInvoker(std::uint8_t* o, std::uint32_t off) {
    return *reinterpret_cast<void**>(o + off + 0x18);
}

// Captured owner: +0x1e0 int(int,int) range override, +0x200
// float(float,float) range override, +0x220 int() random source.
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
    return r % span + lo;  // cdq; idiv
}

}  // namespace


// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda()#2}
std::uint32_t Manager_1407fd6e0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba4c0));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(unsigned int)#3}
std::uint32_t Manager_1407fd710(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba4a0));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda()#1}
std::uint32_t Manager_1407fd750(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba490));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(unsigned int)#1}
std::uint32_t Manager_1407fd790(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba480));
}

// constant-returning lambda invoker (mov eax,0x1000000)
std::uint32_t ConstInvoker_1407fd7d0() { return 0x1000000u; }

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda()#3}
std::uint32_t Manager_1407fd7e0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba460));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(unsigned int, std::array<float,2> const&, std::string const&)#1}
std::uint32_t Manager_1407fd810(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d07950));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(unsigned int)#4}
std::uint32_t Manager_1407fd850(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba450));
}

// float(float,float) random-range lambda invoker
float RandomRangeF_1407fd890(void** functor, const float* a, const float* b) {
    return RandomRangeF(functor, a, b);
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(float, float)#1}
std::uint32_t Manager_1407fd960(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba440));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(unsigned int, int, std::array<float,2> const&, std::array<float,2> const&)#2}
std::uint32_t Manager_1407fd9a0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal16(dest, src, op, GB_G(void*, 0x140d07960));
}

// _M_manager: gt::NativePetBattleOwners::BindEffects()::{lambda(unsigned int)#5}
std::uint32_t Manager_1407fd9e0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba430));
}

// float(float,float) random-range lambda invoker
float RandomRangeF_1407fda20(void** functor, const float* a, const float* b) {
    return RandomRangeF(functor, a, b);
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(float, float)#1}
std::uint32_t Manager_1407fdaf0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba420));
}

// int(int,int) random-range lambda invoker
std::int32_t RandomRangeI_1407fdb30(void** functor, const std::int32_t* a, const std::int32_t* b) {
    return RandomRangeI(functor, a, b);
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(int, int)#1}
std::uint32_t Manager_1407fdbf0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba410));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int, unsigned char const*, int&)#1}
std::uint32_t Manager_1407fdc30(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d079a0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int)#1}
std::uint32_t Manager_1407fdc70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba400));
}

// Invoker: the captured owner holds a std::function<T*()> at +0x0 and a
// std::function<P(int)> at +0x40. Reads key *b, gets the object, requires
// byte +0x18c, looks the key up in its std::map<int,..> (header +0x148, root
// +0x150, node key int at +0x20; lower_bound), then calls the +0x40 function
// with the key; returns key+1 on non-null result, 0 otherwise. Second
// argument unused.
std::uint32_t Invoker_1407fdcb0(void** functor, const void* /*a*/, const std::int32_t* b) {
    std::uint8_t* o = static_cast<std::uint8_t*>(*functor);
    if (FnManager(o, 0x0) == nullptr) return 0;
    std::int32_t key = *b;
    std::uint8_t* obj = reinterpret_cast<std::uint8_t* (*)(void*)>(FnInvoker(o, 0x0))(o);
    if (obj == nullptr) return 0;
    if (*(obj + 0x18c) == 0) return 0;
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(obj + 0x150);
    if (node == nullptr) return 0;
    std::uint8_t* header = obj + 0x148;
    std::uint8_t* res = header;
    while (node != nullptr) {
        std::uint8_t* left = *reinterpret_cast<std::uint8_t**>(node + 0x10);
        std::uint8_t* right = *reinterpret_cast<std::uint8_t**>(node + 0x18);
        if (key > *reinterpret_cast<std::int32_t*>(node + 0x20)) {
            node = right;
        } else {
            res = node;
            node = left;
        }
    }
    if (res == header) return 0;
    if (key < *reinterpret_cast<std::int32_t*>(res + 0x20)) return 0;
    if (FnManager(o, 0x40) == nullptr) return 0;
    std::int32_t key_copy = key;
    void* r = reinterpret_cast<void* (*)(void*, std::int32_t*)>(FnInvoker(o, 0x40))(o + 0x40, &key_copy);
    if (r == nullptr) return 0;
    return static_cast<std::uint32_t>(key + 1);
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int, int)#1}
std::uint32_t Manager_1407fdd70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d079e0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int)#1}
std::uint32_t Manager_1407fddb0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba3f0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int, unsigned int)#1}
std::uint32_t Manager_1407fddf0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba3e0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int)#2}
std::uint32_t Manager_1407fde30(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba3d0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int, unsigned int)#2}
std::uint32_t Manager_1407fde70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba3c0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int)#2}
std::uint32_t Manager_1407fdeb0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal16(dest, src, op, GB_GP(void, 0x140cba3b0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int, unsigned int)#1}
std::uint32_t Manager_1407fdef0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal16(dest, src, op, GB_G(void*, 0x140d079c0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int, bool, bool)#1}::operator()(...)::{lambda(unsigned int, unsigned char)#1}
std::uint32_t Manager_1407fdf30(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba3a0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int, bool, bool)#1}
std::uint32_t Manager_1407fdf70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal16(dest, src, op, GB_G(void*, 0x140d079b0));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(gt::ClientPetBattleStorage&, unsigned int)#3}
std::uint32_t Manager_1407fdfb0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba390));
}

// lambda invoker returning the qword at 0x140d05030 (mov rax,[rel])
std::uint64_t GlobalInvoker_1407fdff0() { return GB_G(std::uint64_t, 0x140d05030); }

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda()#1}
std::uint32_t Manager_1407fe000(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_G(void*, 0x140d07a00));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int, float, float, std::string const&)#1}
std::uint32_t Manager_1407fe030(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d079d0));
}

// constant-returning lambda invoker (mov eax,0x4000000)
std::uint32_t ConstInvoker_1407fe070() { return 0x4000000u; }

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda()#2}
std::uint32_t Manager_1407fe080(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cba380));
}

// _M_manager: gt::NativePetBattleOwners::BindInit()::{lambda(unsigned int, unsigned int, std::string const&, int, unsigned int)#1}
std::uint32_t Manager_1407fe0b0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_G(void*, 0x140d079f0));
}

// _M_manager: gt::NativePetBattleOwners::BindTick()::{lambda()#1}
std::uint32_t Manager_1407fe0f0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba370));
}

// _M_manager: gt::NativePetBattleOwners::BindTick()::{lambda(unsigned int, unsigned int)#1}
std::uint32_t Manager_1407fe130(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba360));
}

// _M_manager: gt::NativePetBattleOwners::BindTick()::{lambda(unsigned int, unsigned int)#2}
std::uint32_t Manager_1407fe170(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba350));
}

// _M_manager: gt::NativePetBattleOwners::BindTick()::{lambda(unsigned int)#2}
std::uint32_t Manager_1407fe1b0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cba340));
}

// float(float,float) random-range lambda invoker
float RandomRangeF_1407fe1f0(void** functor, const float* a, const float* b) {
    return RandomRangeF(functor, a, b);
}

}  // namespace gt::avatar

GB_HOOK(0x1407fd6e0, gt::avatar::Manager_1407fd6e0)
GB_HOOK(0x1407fd710, gt::avatar::Manager_1407fd710)
GB_HOOK(0x1407fd750, gt::avatar::Manager_1407fd750)
GB_HOOK(0x1407fd790, gt::avatar::Manager_1407fd790)
GB_HOOK(0x1407fd7d0, gt::avatar::ConstInvoker_1407fd7d0)
GB_HOOK(0x1407fd7e0, gt::avatar::Manager_1407fd7e0)
GB_HOOK(0x1407fd810, gt::avatar::Manager_1407fd810)
GB_HOOK(0x1407fd850, gt::avatar::Manager_1407fd850)
GB_HOOK(0x1407fd890, gt::avatar::RandomRangeF_1407fd890)
GB_HOOK(0x1407fd960, gt::avatar::Manager_1407fd960)
GB_HOOK(0x1407fd9a0, gt::avatar::Manager_1407fd9a0)
GB_HOOK(0x1407fd9e0, gt::avatar::Manager_1407fd9e0)
GB_HOOK(0x1407fda20, gt::avatar::RandomRangeF_1407fda20)
GB_HOOK(0x1407fdaf0, gt::avatar::Manager_1407fdaf0)
GB_HOOK(0x1407fdb30, gt::avatar::RandomRangeI_1407fdb30)
GB_HOOK(0x1407fdbf0, gt::avatar::Manager_1407fdbf0)
GB_HOOK(0x1407fdc30, gt::avatar::Manager_1407fdc30)
GB_HOOK(0x1407fdc70, gt::avatar::Manager_1407fdc70)
GB_HOOK(0x1407fdcb0, gt::avatar::Invoker_1407fdcb0)
GB_HOOK(0x1407fdd70, gt::avatar::Manager_1407fdd70)
GB_HOOK(0x1407fddb0, gt::avatar::Manager_1407fddb0)
GB_HOOK(0x1407fddf0, gt::avatar::Manager_1407fddf0)
GB_HOOK(0x1407fde30, gt::avatar::Manager_1407fde30)
GB_HOOK(0x1407fde70, gt::avatar::Manager_1407fde70)
GB_HOOK(0x1407fdeb0, gt::avatar::Manager_1407fdeb0)
GB_HOOK(0x1407fdef0, gt::avatar::Manager_1407fdef0)
GB_HOOK(0x1407fdf30, gt::avatar::Manager_1407fdf30)
GB_HOOK(0x1407fdf70, gt::avatar::Manager_1407fdf70)
GB_HOOK(0x1407fdfb0, gt::avatar::Manager_1407fdfb0)
GB_HOOK(0x1407fdff0, gt::avatar::GlobalInvoker_1407fdff0)
GB_HOOK(0x1407fe000, gt::avatar::Manager_1407fe000)
GB_HOOK(0x1407fe030, gt::avatar::Manager_1407fe030)
GB_HOOK(0x1407fe070, gt::avatar::ConstInvoker_1407fe070)
GB_HOOK(0x1407fe080, gt::avatar::Manager_1407fe080)
GB_HOOK(0x1407fe0b0, gt::avatar::Manager_1407fe0b0)
GB_HOOK(0x1407fe0f0, gt::avatar::Manager_1407fe0f0)
GB_HOOK(0x1407fe130, gt::avatar::Manager_1407fe130)
GB_HOOK(0x1407fe170, gt::avatar::Manager_1407fe170)
GB_HOOK(0x1407fe1b0, gt::avatar::Manager_1407fe1b0)
GB_HOOK(0x1407fe1f0, gt::avatar::RandomRangeF_1407fe1f0)
