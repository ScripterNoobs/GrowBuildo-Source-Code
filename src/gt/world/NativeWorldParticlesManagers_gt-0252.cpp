// Batch gt-0252 (world / tiles / rendering): std::function _M_manager
// instances for NativeWorldParticles / SDK avatar lambdas, four small
// _M_invoker bodies, a trivial destructor and a forwarding virtual.
// Translated from text/chunks/1403838b0.asm (re-checked in out/cache/text.dis).
//
// GCC std::function manager (dest _Any_data*, src const _Any_data*, op):
//   op 0 __get_type_info   -> *dest = &typeid(lambda)
//   op 1 __get_functor_ptr -> *dest = src (functor stored locally)
//   op 2 __clone_functor   -> trivially-copyable local functor, copy N bytes
//   op 3 destroy           -> nothing. Always returns false (eax = 0).
// Managers whose op-2 branch is absent in the binary (empty functors) are
// reproduced as such. Typeinfo addresses are the original objects; four
// managers load them through an 8-byte pointer slot (mov, not lea).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {
namespace {
inline void* At(void* p, std::uintptr_t off) {
    return reinterpret_cast<char*>(p) + off;
}
}  // namespace

// 0x14038b8d0: manager for NativeWorldParticles ctor lambda()#21.
std::uint64_t FunctionManager_14038b8d0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d88));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038b900: manager for NativeWorldParticles ctor lambda(std::string const&)#2.
std::uint64_t FunctionManager_14038b900(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d78));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038b940: manager for NativeWorldParticles ctor lambda(std::string const&)#3.
std::uint64_t FunctionManager_14038b940(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d68));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038b980: manager for NativeWorldParticles ctor lambda(unsigned long long,bool)#1.
std::uint64_t FunctionManager_14038b980(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d58));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038b9c0: manager for NativeWorldParticles ctor lambda(unsigned long long,int,int)#1.
std::uint64_t FunctionManager_14038b9c0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d48));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038ba00: manager for NativeWorldParticles ctor lambda(char const*)#1.
std::uint64_t FunctionManager_14038ba00(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d38));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038ba30: manager for NativeWorldParticles ctor lambda()#22.
std::uint64_t FunctionManager_14038ba30(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d28));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038ba70: manager for NativeWorldParticles ctor lambda(TileCollisionRuntimeContext&, vector<unique_ptr<TileExtra>>&)#1.
std::uint64_t FunctionManager_14038ba70(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35d18));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bab0: manager for NativeWorldParticles::Frame lambda()#1.
std::uint64_t FunctionManager_14038bab0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35cf8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038bae0: manager for lambda whose typeinfo is loaded from pointer slot 0x140d075e0.
std::uint64_t FunctionManager_14038bae0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d075e0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bb50: manager for lambda whose typeinfo is loaded from pointer slot 0x140d075d0.
std::uint64_t FunctionManager_14038bb50(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d075d0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bb90: manager for lambda whose typeinfo is loaded from pointer slot 0x140d075c0.
std::uint64_t FunctionManager_14038bb90(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d075c0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bbd0: manager for NativeWorldParticles::Drawing lambda()#1.
std::uint64_t FunctionManager_14038bbd0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35ce8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038bc00: manager for NativeWorldParticles::Drawing lambda()#2.
std::uint64_t FunctionManager_14038bc00(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35cd8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038bc30: manager for NativeWorldParticles::Drawing lambda()#3.
std::uint64_t FunctionManager_14038bc30(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35cc8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bc70: manager for NativeWorldParticles::Drawing lambda(unsigned,float x5)#1.
std::uint64_t FunctionManager_14038bc70(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35cb8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038bca0: manager for NativeWorldParticles::Pose lambda()#1.
std::uint64_t FunctionManager_14038bca0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35ca8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038bcd0: manager for NativeWorldParticles::Pose lambda()#2.
std::uint64_t FunctionManager_14038bcd0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c98));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    }
    return 0;
}

// 0x14038bd10: manager for NativeWorldParticles::Pose lambda()#3.
std::uint64_t FunctionManager_14038bd10(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c88));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bd60: manager for NativeWorldParticles::Pose lambda()#4.
std::uint64_t FunctionManager_14038bd60(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c78));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bdb0: manager for NativeWorldParticles::Pose lambda()#5.
std::uint64_t FunctionManager_14038bdb0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c68));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bdf0: manager for gt::SDKClothingReceiverVariants lambda(unsigned,unsigned)#1.
std::uint64_t FunctionManager_14038bdf0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c58));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038be30: manager for gt::SDKClothingReceiverVariants lambda(unsigned)#1.
std::uint64_t FunctionManager_14038be30(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c48));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038be70: manager for gt::VerifySDKNetMovingConstructor lambda(char,NetAvatarConstructOwner&)#1.
std::uint64_t FunctionManager_14038be70(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35c38));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038beb0: manager for gt::BindSDKNetMovingConstructor lambda(NetAvatarConstructOwner&)#1.
std::uint64_t FunctionManager_14038beb0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35bf0));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 4);
    }
    return 0;
}

// 0x14038bf10: manager for 16-byte local functor (typeinfo 0x140c35be0).
std::uint64_t FunctionManager_14038bf10(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35be0));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

// 0x14038bf50: manager for gt::SetupSDKAvatar lambda(u64,int,unsigned,unsigned,int)#1.
std::uint64_t FunctionManager_14038bf50(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35bd0));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

// 0x14038bf90: manager for gt::VerifySDKAvatarSetup lambda(unsigned)#2.
std::uint64_t FunctionManager_14038bf90(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35970));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bfd0: manager for gt::VerifySDKAvatarSetup lambda(unsigned)#1.
std::uint64_t FunctionManager_14038bfd0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35940));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038c010: manager for gt::VerifySDKAvatarSetup lambda(unsigned,unsigned)#1.
std::uint64_t FunctionManager_14038c010(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35930));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038c050: manager for gt::VerifySDKAvatarSetup lambda(unsigned,unsigned)#2.
std::uint64_t FunctionManager_14038c050(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c35920));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038c090: manager for (anon)::Runtime::Initialize lambda(unsigned)#1.
std::uint64_t FunctionManager_14038c090(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c358b8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038c0d0: manager for lambda whose typeinfo is loaded from pointer slot 0x140d06ad0.
std::uint64_t FunctionManager_14038c0d0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d06ad0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038c110: manager for (anon)::Runtime::Initialize lambda(unsigned,unsigned,unsigned)#1.
std::uint64_t FunctionManager_14038c110(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c358a8));
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 8);
    }
    return 0;
}

// 0x14038bb20: _M_invoker of a lambda capturing an object pointer;
// args (functor, u64 value, bool*). Clears byte +0xd08 then stores
// (flag ? value : 0) to +0xd40. rax = captured object pointer.
void* LambdaInvoke_14038bb20(void** functor, std::uint64_t value, const std::uint8_t* flag) {
    void* obj = *functor;
    if (*flag == 0) value = 0;
    GB_FIELD(std::uint8_t, obj, 0xd08) = 0;
    GB_FIELD(std::uint64_t, obj, 0xd40) = value;
    return obj;
}

// 0x14038bd00 / 0x14038bd50 / 0x14038bda0: lambda invokers returning a
// qword of the captured object (layout: <owner> +0xa30 / +0x710 / +0x718).
std::uint64_t LambdaInvoke_14038bd00(void** functor) {
    return GB_FIELD(std::uint64_t, *functor, 0xa30);
}
std::uint64_t LambdaInvoke_14038bd50(void** functor) {
    return GB_FIELD(std::uint64_t, *functor, 0x710);
}
std::uint64_t LambdaInvoke_14038bda0(void** functor) {
    return GB_FIELD(std::uint64_t, *functor, 0x718);
}

// 0x14038bef0: slot 0 (complete-object destructor) of the vtable at
// file offset 0xc34810 {0x14038bef0, 0x14038c2f0, 0x14038bf00, 0x14038c300}; trivial. Unhooked: 1-byte entry, not patchable.
void TrivialDtor_14038bef0(void* /*self*/) {}

// 0x14038bf00: slot 2 of the same vtable; tail-calls slot 0 of the
// polymorphic member at +0x10 with this = self+0x10, forwarding rdx/r8/r9.
// Callee signature unknown (return may be in xmm0, xmm args possible): unhooked.
std::uint64_t ForwardMember_14038bf00(void* self, std::uint64_t a2, std::uint64_t a3,
                                      std::uint64_t a4) {
    void* member = At(self, 0x10);
    return GB_VCALL(std::uint64_t(void*, std::uint64_t, std::uint64_t, std::uint64_t),
                    member, 0x0)(member, a2, a3, a4);
}

}  // namespace gt::world

GB_HOOK(0x14038b8d0, gt::world::FunctionManager_14038b8d0)

GB_HOOK(0x14038b900, gt::world::FunctionManager_14038b900)

GB_HOOK(0x14038b940, gt::world::FunctionManager_14038b940)

GB_HOOK(0x14038b980, gt::world::FunctionManager_14038b980)

GB_HOOK(0x14038b9c0, gt::world::FunctionManager_14038b9c0)

GB_HOOK(0x14038ba00, gt::world::FunctionManager_14038ba00)

GB_HOOK(0x14038ba30, gt::world::FunctionManager_14038ba30)

GB_HOOK(0x14038ba70, gt::world::FunctionManager_14038ba70)

GB_HOOK(0x14038bab0, gt::world::FunctionManager_14038bab0)

GB_HOOK(0x14038bae0, gt::world::FunctionManager_14038bae0)

GB_HOOK(0x14038bb50, gt::world::FunctionManager_14038bb50)

GB_HOOK(0x14038bb90, gt::world::FunctionManager_14038bb90)

GB_HOOK(0x14038bbd0, gt::world::FunctionManager_14038bbd0)

GB_HOOK(0x14038bc00, gt::world::FunctionManager_14038bc00)

GB_HOOK(0x14038bc30, gt::world::FunctionManager_14038bc30)

GB_HOOK(0x14038bc70, gt::world::FunctionManager_14038bc70)

GB_HOOK(0x14038bca0, gt::world::FunctionManager_14038bca0)

GB_HOOK(0x14038bcd0, gt::world::FunctionManager_14038bcd0)

GB_HOOK(0x14038bd10, gt::world::FunctionManager_14038bd10)

GB_HOOK(0x14038bd60, gt::world::FunctionManager_14038bd60)

GB_HOOK(0x14038bdb0, gt::world::FunctionManager_14038bdb0)

GB_HOOK(0x14038bdf0, gt::world::FunctionManager_14038bdf0)

GB_HOOK(0x14038be30, gt::world::FunctionManager_14038be30)

GB_HOOK(0x14038be70, gt::world::FunctionManager_14038be70)

GB_HOOK(0x14038beb0, gt::world::FunctionManager_14038beb0)

GB_HOOK(0x14038bf10, gt::world::FunctionManager_14038bf10)

GB_HOOK(0x14038bf50, gt::world::FunctionManager_14038bf50)

GB_HOOK(0x14038bf90, gt::world::FunctionManager_14038bf90)

GB_HOOK(0x14038bfd0, gt::world::FunctionManager_14038bfd0)

GB_HOOK(0x14038c010, gt::world::FunctionManager_14038c010)

GB_HOOK(0x14038c050, gt::world::FunctionManager_14038c050)

GB_HOOK(0x14038c090, gt::world::FunctionManager_14038c090)

GB_HOOK(0x14038c0d0, gt::world::FunctionManager_14038c0d0)

GB_HOOK(0x14038c110, gt::world::FunctionManager_14038c110)

GB_HOOK(0x14038bb20, gt::world::LambdaInvoke_14038bb20)

GB_HOOK(0x14038bd00, gt::world::LambdaInvoke_14038bd00)

GB_HOOK(0x14038bd50, gt::world::LambdaInvoke_14038bd50)

GB_HOOK(0x14038bda0, gt::world::LambdaInvoke_14038bda0)
