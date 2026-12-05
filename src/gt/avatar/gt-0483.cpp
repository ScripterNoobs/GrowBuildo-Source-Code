// Batch gt-0483 (index 482): 0x140803110 .. 0x140805c10 (pet battle native owners).
// gt::NativePetBattleOwners binding lambdas (NetAvatar word owner accessors,
// ParticleSystem / GetActiveTimingSystem host getters, WorldRenderer token
// lambdas), NativePetBattleOwners storage queries and the std::function
// managers (_M_manager) of the locally stored lambdas named in RTTI.
// Translated from the assembly (out/cache/text.dis), cross-checked with
// Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                  // std::__throw_out_of_range_fmt
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140aa9330(void* exc, const char* what);                        // out_of_range(const char*)
void sub_140aa9490(void* exc);                                          // ~out_of_range()

// game code
RawStdFunction* sub_1408023e0(void* owner_fn, const char* name);       // native owner host std::function, throws if unbound
std::uint64_t sub_14077abe0(void* particles, std::uint32_t id, float x, float y,
                            std::uint32_t a5, std::uint32_t a6, std::uint32_t a7,
                            std::uint32_t a8, void* p9, void* p10);
void sub_140769240(void* particles, std::uint32_t id, void* a3, void* a4, void* a5,
                   RawStdFunction* fn, void* a7);
std::uint64_t sub_140802ad0(void* functor, std::int32_t* a, std::int32_t* b, void* c);  // PlayPositioned lambda invoker
}

namespace gt::avatar {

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

// throw std::out_of_range(msg)   (typeinfo pointer read from 0x140d06a60)
[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// std::function destroy on scope exit (manager op 3 == __destroy_functor).
struct FunctionGuard {
    RawStdFunction* fn;
    ~FunctionGuard() {
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
};

// Shared body of the "NetAvatar word owner" lambdas: the owner std::function at
// (*closure)+0x40 maps (avatar - 1) to the avatar record.
std::uint8_t* NetAvatarWordOwner(void** closure, const std::int32_t* avatar) {
    std::int32_t key = *avatar - 1;
    RawStdFunction* fn = sub_1408023e0(static_cast<std::uint8_t*>(*closure) + 0x40,
                                       GB_GP(const char, 0x140cb8ca7));  // "NetAvatar word owner"
    if (fn->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint8_t* (*)(RawStdFunction*, std::int32_t*)>(fn->invoker)(fn, &key);
}

// Host getter lambda: std::function at (*closure)+off, invoked with no args (tail call).
inline void* HostGet(void** closure, std::uint64_t off, const char* name) {
    RawStdFunction* fn = sub_1408023e0(static_cast<std::uint8_t*>(*closure) + off, name);
    if (fn->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<void* (*)(RawStdFunction*)>(fn->invoker)(fn);
}

// Fetch the ParticleSystem host and the optional std::function at ctx[2]+0x20.
inline void* ParticlesAndAux(void** ctx, void** aux) {
    RawStdFunction* fn = sub_1408023e0(static_cast<std::uint8_t*>(ctx[0]) + 0xc0,
                                       GB_GP(const char, 0x140cb8d40));  // "ParticleSystem (GetWorldRenderer+0x7c)"
    if (fn->manager == nullptr) sub_140b99cb0();
    void* particles = reinterpret_cast<void* (*)(RawStdFunction*)>(fn->invoker)(fn);
    auto* other = reinterpret_cast<RawStdFunction*>(static_cast<std::uint8_t*>(ctx[2]) + 0x20);
    void* r = nullptr;
    if (other->manager != nullptr) r = reinterpret_cast<void* (*)(RawStdFunction*)>(other->invoker)(other);
    *aux = r;
    return particles;
}

// Manager body of a lambda stored locally in _Any_data.
// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor (8-byte functor).
inline std::uint64_t ManagerLocal8(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Same with a 16-byte functor (clone copies both qwords, movdqu/movups).
inline std::uint64_t ManagerLocal16(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::uint8_t tmp[16];
        std::memcpy(tmp, src, 16);
        std::memcpy(dest, tmp, 16);
    }
    return 0;
}

struct PosArg {
    void* p;               // +0x00
    std::uint64_t zero8;   // +0x08
    std::uint32_t zero10;  // +0x10
};

}  // namespace

// --- NetAvatar word owner lambdas --------------------------------------------

// u32 field of the NetAvatar record at byte offset *offset (<= 0x14fc).
std::uint32_t NetAvatarWordU32_140803110(void** closure, const std::int32_t* avatar,
                                         const std::uint32_t* offset) {
    std::uint32_t off = *offset;
    std::uint8_t* rec = NetAvatarWordOwner(closure, avatar);
    if (rec == nullptr)  // "pet battle NetAvatar word owner: avatar has no actor owner"
        ThrowRuntimeError(GB_GP(const char, 0x140cb8cc0));
    if (off > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140cb8874));  // "NetAvatar construction field"
    std::uint32_t v;
    std::memcpy(&v, rec + off, 4);
    return v;
}

// Identical second instance (different lambda).
std::uint32_t NetAvatarWordU32_1408031e0(void** closure, const std::int32_t* avatar,
                                         const std::uint32_t* offset) {
    std::uint32_t off = *offset;
    std::uint8_t* rec = NetAvatarWordOwner(closure, avatar);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb8cc0));
    if (off > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140cb8874));
    std::uint32_t v;
    std::memcpy(&v, rec + off, 4);
    return v;
}

// u8 of the NetAvatar record (std::array<uint8_t, 0x1500>::at).
std::uint32_t NetAvatarByte_1408032b0(void** closure, const std::int32_t* avatar,
                                      const std::uint32_t* offset) {
    std::uint32_t off = *offset;
    std::uint8_t* rec = NetAvatarWordOwner(closure, avatar);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb8cc0));
    if (off > 0x14ff)  // "array::at: __n (which is %zu) >= _Nm (which is %zu)"
        sub_140b99ad0(GB_GP(const char, 0x140cb8840), static_cast<std::uint64_t>(off),
                      static_cast<std::uint64_t>(0x1500));
    return rec[off];
}

// --- host getters -------------------------------------------------------------

void* ParticleSystemGet_140803360(void** closure) {
    return HostGet(closure, 0xc0, GB_GP(const char, 0x140cb8d40));  // "ParticleSystem (GetWorldRenderer+0x7c)"
}

void* ParticleSystemGet_1408036a0(void** closure) {
    return HostGet(closure, 0xc0, GB_GP(const char, 0x140cb8d40));
}

void* ActiveTimingSystemGet_1408036e0(void** closure) {
    return HostGet(closure, 0x160, GB_GP(const char, 0x140cb8d67));  // "GetActiveTimingSystem"
}

void* ActiveTimingSystemGet_140803720(void** closure) {
    return HostGet(closure, 0x160, GB_GP(const char, 0x140cb8d67));
}

// --- WorldRenderer token lambdas ------------------------------------------------
// closure -> ctx: ctx[0] = owners (host std::function table), ctx[2] = object
// with a std::function at +0x20, ctx[3] = captured pointer.

std::uint64_t WorldRendererParticles_1408033a0(void*** closure, const std::uint32_t* token,
                                               const std::uint32_t* id, const float* x,
                                               const float* y, const std::uint32_t* a6,
                                               const std::uint32_t* a7, const std::uint32_t* a8,
                                               const std::uint32_t* a9) {
    void** ctx = *closure;
    std::uint32_t v_id = *id;
    std::uint32_t v9 = *a9;
    std::uint32_t v8 = *a8;
    std::uint32_t v7 = *a7;
    std::uint32_t v6 = *a6;
    float fy = *y;
    float fx = *x;
    if (*token != 0x2000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8978));  // "pet battle WorldRenderer token"
    void* aux;
    void* particles = ParticlesAndAux(ctx, &aux);
    return sub_14077abe0(particles, v_id, fx, fy, v6, v7, v8, v9,
                         static_cast<std::uint8_t*>(ctx[0]) + 0x1e0, aux);
}

void WorldRendererPlay_1408034f0(void*** closure, const std::uint32_t* token, const std::uint32_t* id,
                                 void* a4, void* a5) {
    void** ctx = *closure;
    std::uint32_t v_id = *id;
    if (*token != 0x2000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8978));
    void* aux;
    void* particles = ParticlesAndAux(ctx, &aux);

    RawStdFunction play;  // std::function holding a lambda that captures ctx[3] (PlayPositioned)
    play.storage[0] = reinterpret_cast<std::uint64_t>(ctx[3]);
    play.storage[1] = 0;
    play.manager = GB_G(gt::enet::StdFunctionManager, 0x140cba750);  // constant-pool slot: &sub_1407fcd00
    play.invoker = reinterpret_cast<void*>(&sub_140802ad0);
    PosArg pa5{a5, 0, 0};
    PosArg pa4{a4, 0, 0};
    FunctionGuard guard{&play};
    sub_140769240(particles, v_id, &pa4, &pa5, static_cast<std::uint8_t*>(ctx[0]) + 0x1e0, &play, aux);
}

// --- NativePetBattleOwners storage queries -------------------------------------

// Storage getter std::function at *closure; byte +0x18c of the storage.
std::uint32_t StorageFlag_140805840(RawStdFunction** closure) {
    RawStdFunction* fn = *closure;
    if (fn->manager != nullptr) {
        auto* s = reinterpret_cast<std::uint8_t* (*)(RawStdFunction*)>(fn->invoker)(fn);
        if (s != nullptr) return s[0x18c];
    }
    return 0;
}

// Looks key up in the storage's std::map<int,...> (header +0x148); when found and
// the predicate std::function at owners+0x40 accepts it, returns key + 1.
std::uint32_t StorageNext_1408058b0(std::uint8_t** closure, const std::int32_t* key_p) {
    std::uint8_t* owners = *closure;
    auto* fn = reinterpret_cast<RawStdFunction*>(owners);
    if (fn->manager == nullptr) return 0;
    std::int32_t key = *key_p;
    auto* s = reinterpret_cast<std::uint8_t* (*)(RawStdFunction*)>(fn->invoker)(fn);
    if (s == nullptr) return 0;
    if (s[0x18c] == 0) return 0;
    std::uint8_t* node = GB_FIELD(std::uint8_t*, s, 0x150);
    if (node == nullptr) return 0;
    std::uint8_t* header = s + 0x148;
    std::uint8_t* best = header;
    do {
        std::uint8_t* left = GB_FIELD(std::uint8_t*, node, 0x10);
        std::uint8_t* right = GB_FIELD(std::uint8_t*, node, 0x18);
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == best) return 0;
    if (key < GB_FIELD(std::int32_t, best, 0x20)) return 0;
    auto* pred = reinterpret_cast<RawStdFunction*>(owners + 0x40);
    if (pred->manager == nullptr) return 0;
    std::int32_t arg = key;
    if (reinterpret_cast<void* (*)(RawStdFunction*, std::int32_t*)>(pred->invoker)(pred, &arg) == nullptr)
        return 0;
    return static_cast<std::uint32_t>(key + 1);
}

std::uint8_t* OwnerField350_140805a30(std::uint8_t** closure) { return *closure + 0x350; }
std::uint8_t* OwnerField300_140805a40(std::uint8_t** closure) { return *closure + 0x300; }

// --- std::function managers ---------------------------------------------------
#define GB_MANAGER8(VA, TI_EXPR)                                                     \
    std::uint64_t Manager_##VA(void** dest, void** src, std::int32_t op) {          \
        return ManagerLocal8(dest, src, op, (TI_EXPR));                              \
    }
#define GB_MANAGER16(VA, TI_EXPR)                                                    \
    std::uint64_t Manager_##VA(void** dest, void** src, std::int32_t op) {          \
        return ManagerLocal16(dest, src, op, (TI_EXPR));                             \
    }

// NativePetBattleOwners::BindConstruct()::{lambda(unsigned int)#1}
GB_MANAGER8(140805580, GB_GP(void, 0x140cbbf28))
// NativePetBattleOwners::BindConstruct()::{lambda(unsigned int)#2}
GB_MANAGER8(1408055c0, GB_GP(void, 0x140cbbf18))
// NativePetBattleOwners::BindConstruct()::{lambda()#1}
GB_MANAGER8(140805600, GB_GP(void, 0x140cbbf08))
// NativePetBattleOwners::ConstructPlayer(unsigned)::{lambda(unsigned int)#2}
GB_MANAGER8(140805640, GB_GP(void, 0x140cbbef8))
GB_MANAGER16(140805680, GB_GP(void, 0x140cbbee8))
// three managers sharing the typeinfo at 0x140cbbed8
GB_MANAGER8(1408056c0, GB_GP(void, 0x140cbbed8))
GB_MANAGER8(140805700, GB_GP(void, 0x140cbbed8))
GB_MANAGER8(140805740, GB_GP(void, 0x140cbbed8))
GB_MANAGER16(140805780, GB_GP(void, 0x140cbbec8))
// NativePetBattleOwners::ConstructPlayer(unsigned)::{lambda(unsigned int)#5}
GB_MANAGER8(1408057c0, GB_GP(void, 0x140cbbeb8))
GB_MANAGER16(140805800, GB_GP(void, 0x140cbbe60))
// NativePetBattleOwners::Bind(PetBattleEventServices&)::{lambda()#1}
GB_MANAGER8(140805870, GB_GP(void, 0x140cbbe50))
// NativePetBattleOwners::Bind(PetBattleEventServices&)::{lambda(int)#1}
GB_MANAGER8(140805970, GB_GP(void, 0x140cbbe30))
// NativePetBattleOwners::Bind(PetBattleEventServices&)::{lambda(unsigned,unsigned,unsigned)#1}
GB_MANAGER8(1408059b0, GB_GP(void, 0x140cbbe20))
// NativePetBattleOwners::Bind(PetBattleEventServices&)::{lambda(unsigned int)#1}
GB_MANAGER8(1408059f0, GB_GP(void, 0x140cbbe10))
// NativePetBattleRender::RenderHUD(...)::{lambda(unsigned, std::array<float,2> const&)#1}
GB_MANAGER8(140805a50, GB_GP(void, 0x140cbbd80))
// NativePetBattleRender::RenderHUD(...)::{lambda(unsigned int)#2}
GB_MANAGER8(140805a90, GB_GP(void, 0x140cbbd70))
// typeinfo pointer loaded from an .rdata refptr slot
GB_MANAGER8(140805ad0, GB_G(void*, 0x140d07ae0))
GB_MANAGER8(140805b10, GB_G(void*, 0x140d07ad0))
// BindNativePetBattleRenderOwners(...)::{lambda(ClientPetBattleStorage&, unsigned)#1}
GB_MANAGER8(140805b50, GB_GP(void, 0x140cbbd60))
GB_MANAGER8(140805b90, GB_G(void*, 0x140d07ab0))
GB_MANAGER8(140805bd0, GB_G(void*, 0x140d07aa0))
GB_MANAGER8(140805c10, GB_G(void*, 0x140d07ac0))

}  // namespace gt::avatar

GB_HOOK(0x140803110, gt::avatar::NetAvatarWordU32_140803110)
GB_HOOK(0x1408031e0, gt::avatar::NetAvatarWordU32_1408031e0)
GB_HOOK(0x1408032b0, gt::avatar::NetAvatarByte_1408032b0)
GB_HOOK(0x140803360, gt::avatar::ParticleSystemGet_140803360)
GB_HOOK(0x1408033a0, gt::avatar::WorldRendererParticles_1408033a0)
GB_HOOK(0x1408034f0, gt::avatar::WorldRendererPlay_1408034f0)
GB_HOOK(0x1408036a0, gt::avatar::ParticleSystemGet_1408036a0)
GB_HOOK(0x1408036e0, gt::avatar::ActiveTimingSystemGet_1408036e0)
GB_HOOK(0x140803720, gt::avatar::ActiveTimingSystemGet_140803720)
GB_HOOK(0x140805840, gt::avatar::StorageFlag_140805840)
GB_HOOK(0x1408058b0, gt::avatar::StorageNext_1408058b0)
GB_HOOK(0x140805a30, gt::avatar::OwnerField350_140805a30)
GB_HOOK(0x140805a40, gt::avatar::OwnerField300_140805a40)
GB_HOOK(0x140805580, gt::avatar::Manager_140805580)
GB_HOOK(0x1408055c0, gt::avatar::Manager_1408055c0)
GB_HOOK(0x140805600, gt::avatar::Manager_140805600)
GB_HOOK(0x140805640, gt::avatar::Manager_140805640)
GB_HOOK(0x140805680, gt::avatar::Manager_140805680)
GB_HOOK(0x1408056c0, gt::avatar::Manager_1408056c0)
GB_HOOK(0x140805700, gt::avatar::Manager_140805700)
GB_HOOK(0x140805740, gt::avatar::Manager_140805740)
GB_HOOK(0x140805780, gt::avatar::Manager_140805780)
GB_HOOK(0x1408057c0, gt::avatar::Manager_1408057c0)
GB_HOOK(0x140805800, gt::avatar::Manager_140805800)
GB_HOOK(0x140805870, gt::avatar::Manager_140805870)
GB_HOOK(0x140805970, gt::avatar::Manager_140805970)
GB_HOOK(0x1408059b0, gt::avatar::Manager_1408059b0)
GB_HOOK(0x1408059f0, gt::avatar::Manager_1408059f0)
GB_HOOK(0x140805a50, gt::avatar::Manager_140805a50)
GB_HOOK(0x140805a90, gt::avatar::Manager_140805a90)
GB_HOOK(0x140805ad0, gt::avatar::Manager_140805ad0)
GB_HOOK(0x140805b10, gt::avatar::Manager_140805b10)
GB_HOOK(0x140805b50, gt::avatar::Manager_140805b50)
GB_HOOK(0x140805b90, gt::avatar::Manager_140805b90)
GB_HOOK(0x140805bd0, gt::avatar::Manager_140805bd0)
GB_HOOK(0x140805c10, gt::avatar::Manager_140805c10)
