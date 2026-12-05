// Batch gt-0186 (index 185): std::function managers and invokers of lambdas
// inside NativeWorldView::ReceiveClothing / PetBattleClothingModified /
// PetBattleRendererFromNetAvatar / VerifyClothingDraw / VerifyTileAutoDoors /
// VerifyTileExtras / ReceiveNPCPacket (names from the typeinfo symbols the
// managers return), plus an lrand48-style LCG step at 0x14027e8a0.
// Translated from out/cache/text.dis and the ida-full Hex-Rays output.
// Managers return 0 in eax (bool false, upper bits zeroed by xor eax,eax).
// Invokers are named by VA: their owning lambda is not proven.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

// 0x14027e170: mov rax,[rcx]: returns the first captured qword
std::uint64_t Lambda_14027e170_Invoke(const std::uint64_t* functor) {
    return functor[0];
}

// 0x14027e180: std::function _M_manager for a locally stored 8-byte lambda.
int Lambda_14027e180_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_G(const void*, 0x140d06de0));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e1c0: std::function _M_manager for a locally stored 16-byte lambda.
int ReceiveClothing_StringLambda2_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14240)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        std::memcpy(dest, source, 16);  // movdqu/movups: 16-byte local functor
    }
    return 0;
}

// 0x14027e200: returns captured pointer + 0x1e38
std::uint64_t Lambda_14027e200_Invoke(const std::uint64_t* functor) {
    return functor[0] + 0x1e38;
}

// 0x14027e210: std::function _M_manager for a locally stored 8-byte lambda.
int ReceiveClothing_Lambda3_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14230)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e250: returns captured pointer + 0x1e38
std::uint64_t Lambda_14027e250_Invoke(const std::uint64_t* functor) {
    return functor[0] + 0x1e38;
}

// 0x14027e260: std::function _M_manager for a locally stored 8-byte lambda.
int PetBattleClothingModified_Lambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14220)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e2a0: mov rax,[rcx]
std::uint64_t Lambda_14027e2a0_Invoke(const std::uint64_t* functor) {
    return functor[0];
}

// 0x14027e2b0: std::function _M_manager for a locally stored 8-byte lambda.
int PetBattleRendererFromNetAvatar_Lambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14210)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e2f0: std::function _M_manager for a locally stored empty lambda
// (ops 0 get_type_info, 1 get_functor_ptr; clone/destroy are no-ops).
int PetBattleRendererFromNetAvatar_Lambda2_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14200)));
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14027e320: std::function _M_manager for a locally stored empty lambda
// (ops 0 get_type_info, 1 get_functor_ptr; clone/destroy are no-ops).
int PetBattleRendererFromNetAvatar_HandoffLambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c141f0)));
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14027e350: std::function _M_manager for a locally stored 8-byte lambda.
int PetBattleRendererFromNetAvatar_Lambda3_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c141e0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e390: returns captured pointer + 0x1e38
std::uint64_t Lambda_14027e390_Invoke(const std::uint64_t* functor) {
    return functor[0] + 0x1e38;
}

// 0x14027e3a0: std::function _M_manager for a locally stored 8-byte lambda.
int PetBattleRendererFromNetAvatar_Lambda4_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c141d0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e3e0: mov rax,[rcx]
std::uint64_t Lambda_14027e3e0_Invoke(const std::uint64_t* functor) {
    return functor[0];
}

// 0x14027e3f0: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c141c0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e430: std::function _M_manager for a locally stored empty lambda
// (ops 0 get_type_info, 1 get_functor_ptr; clone/destroy are no-ops).
int VerifyClothingDraw_Lambda2_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c141b0)));
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14027e460: std::function _M_manager for a locally stored empty lambda
// (ops 0 get_type_info, 1 get_functor_ptr; clone/destroy are no-ops).
int VerifyClothingDraw_HandoffLambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c141a0)));
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14027e490: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda3_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14190)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e4d0: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda5_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14170)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e510: movss xmm0,[captured+0x10c8]
float Lambda_14027e510_Invoke(void* const* functor) {
    return GB_FIELD(float, functor[0], 0x10c8);
}

// 0x14027e520: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda6_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14160)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e560: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda7_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14150)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e5a0: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_UIntLambda2_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14140)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e5e0: std::function _M_manager for a locally stored 16-byte lambda.
int VerifyClothingDraw_Lambda8_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14130)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        std::memcpy(dest, source, 16);  // movdqu/movups: 16-byte local functor
    }
    return 0;
}

// 0x14027e620: ++*(u32*)captured; eax = 0x40000000
std::uint32_t Lambda_14027e620_Invoke(void* const* functor) {
    GB_FIELD(std::uint32_t, functor[0], 0) += 1;
    return 0x40000000u;
}

// 0x14027e630: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda9_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14120)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e670: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_UIntUIntLambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14110)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e6b0: mov rax,[rcx]
std::uint64_t Lambda_14027e6b0_Invoke(const std::uint64_t* functor) {
    return functor[0];
}

// 0x14027e6c0: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyClothingDraw_Lambda12_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c140e0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e700: ++*(u32*)captured; eax = 0x1234
std::uint32_t Lambda_14027e700_Invoke(void* const* functor) {
    GB_FIELD(std::uint32_t, functor[0], 0) += 1;
    return 0x1234u;
}

// 0x14027e710: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyTileAutoDoors_Lambda3_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c140d0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e750: std::function _M_manager for a locally stored 8-byte lambda.
int VerifyTileAutoDoors_PacketLambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c140c0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e790: std::function _M_manager for a locally stored 16-byte lambda.
int VerifyTileExtras_CameraImageLambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c140b0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        std::memcpy(dest, source, 16);  // movdqu/movups: 16-byte local functor
    }
    return 0;
}

// 0x14027e7d0: movzx eax, byte [captured+0x18c]
std::uint32_t Lambda_14027e7d0_Invoke(void* const* functor) {
    return GB_FIELD(std::uint8_t, functor[0], 0x18c);
}

// 0x14027e7e0: std::function _M_manager for a locally stored 8-byte lambda.
int ReceiveNPCPacket_Lambda1_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c140a0)));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e820: mov eax,1
std::uint32_t Lambda_14027e820_Invoke() {
    return 1u;
}

// 0x14027e830: std::function _M_manager for a locally stored empty lambda
// (ops 0 get_type_info, 1 get_functor_ptr; clone/destroy are no-ops).
int ReceiveNPCPacket_Lambda2_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const char, 0x140c14090)));
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14027e860: std::function _M_manager for a locally stored 8-byte lambda.
int Lambda_14027e860_Manager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_G(const void*, 0x140d06ee0));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *static_cast<void* const*>(source);
    }
    return 0;
}

// 0x14027e8a0: lrand48-style step: state = (state*0x5deece66d + 0xb) & 2^48-1; return state >> 17
std::uint64_t Lrand48Step() {
    // refptr at 0x140d04bc0 -> 48-bit LCG state (drand48 constants)
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*state * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

}  // namespace gt::world

GB_HOOK(0x14027e170, gt::world::Lambda_14027e170_Invoke)
GB_HOOK(0x14027e180, gt::world::Lambda_14027e180_Manager)
GB_HOOK(0x14027e1c0, gt::world::ReceiveClothing_StringLambda2_Manager)
GB_HOOK(0x14027e200, gt::world::Lambda_14027e200_Invoke)
GB_HOOK(0x14027e210, gt::world::ReceiveClothing_Lambda3_Manager)
GB_HOOK(0x14027e250, gt::world::Lambda_14027e250_Invoke)
GB_HOOK(0x14027e260, gt::world::PetBattleClothingModified_Lambda1_Manager)
GB_HOOK(0x14027e2a0, gt::world::Lambda_14027e2a0_Invoke)
GB_HOOK(0x14027e2b0, gt::world::PetBattleRendererFromNetAvatar_Lambda1_Manager)
GB_HOOK(0x14027e2f0, gt::world::PetBattleRendererFromNetAvatar_Lambda2_Manager)
GB_HOOK(0x14027e320, gt::world::PetBattleRendererFromNetAvatar_HandoffLambda1_Manager)
GB_HOOK(0x14027e350, gt::world::PetBattleRendererFromNetAvatar_Lambda3_Manager)
GB_HOOK(0x14027e390, gt::world::Lambda_14027e390_Invoke)
GB_HOOK(0x14027e3a0, gt::world::PetBattleRendererFromNetAvatar_Lambda4_Manager)
GB_HOOK(0x14027e3e0, gt::world::Lambda_14027e3e0_Invoke)
GB_HOOK(0x14027e3f0, gt::world::VerifyClothingDraw_Lambda1_Manager)
GB_HOOK(0x14027e430, gt::world::VerifyClothingDraw_Lambda2_Manager)
GB_HOOK(0x14027e460, gt::world::VerifyClothingDraw_HandoffLambda1_Manager)
GB_HOOK(0x14027e490, gt::world::VerifyClothingDraw_Lambda3_Manager)
GB_HOOK(0x14027e4d0, gt::world::VerifyClothingDraw_Lambda5_Manager)
GB_HOOK(0x14027e510, gt::world::Lambda_14027e510_Invoke)
GB_HOOK(0x14027e520, gt::world::VerifyClothingDraw_Lambda6_Manager)
GB_HOOK(0x14027e560, gt::world::VerifyClothingDraw_Lambda7_Manager)
GB_HOOK(0x14027e5a0, gt::world::VerifyClothingDraw_UIntLambda2_Manager)
GB_HOOK(0x14027e5e0, gt::world::VerifyClothingDraw_Lambda8_Manager)
GB_HOOK(0x14027e620, gt::world::Lambda_14027e620_Invoke)
GB_HOOK(0x14027e630, gt::world::VerifyClothingDraw_Lambda9_Manager)
GB_HOOK(0x14027e670, gt::world::VerifyClothingDraw_UIntUIntLambda1_Manager)
GB_HOOK(0x14027e6b0, gt::world::Lambda_14027e6b0_Invoke)
GB_HOOK(0x14027e6c0, gt::world::VerifyClothingDraw_Lambda12_Manager)
GB_HOOK(0x14027e700, gt::world::Lambda_14027e700_Invoke)
GB_HOOK(0x14027e710, gt::world::VerifyTileAutoDoors_Lambda3_Manager)
GB_HOOK(0x14027e750, gt::world::VerifyTileAutoDoors_PacketLambda1_Manager)
GB_HOOK(0x14027e790, gt::world::VerifyTileExtras_CameraImageLambda1_Manager)
GB_HOOK(0x14027e7d0, gt::world::Lambda_14027e7d0_Invoke)
GB_HOOK(0x14027e7e0, gt::world::ReceiveNPCPacket_Lambda1_Manager)
GB_HOOK(0x14027e820, gt::world::Lambda_14027e820_Invoke)
GB_HOOK(0x14027e830, gt::world::ReceiveNPCPacket_Lambda2_Manager)
GB_HOOK(0x14027e860, gt::world::Lambda_14027e860_Manager)
GB_HOOK(0x14027e8a0, gt::world::Lrand48Step)
