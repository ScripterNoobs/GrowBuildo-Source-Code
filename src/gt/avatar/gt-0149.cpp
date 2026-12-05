// gt-0149: std::function managers and invokers of the lambdas created in
// NativeWorldView::UpdateOwnedAvatarHandoff / UpdateOwnedAvatarFrame /
// DrawOwnedAvatar (names from the RTTI typeinfo the managers return).
// Managers: (void** dest /*_Any_data*/, void* src /*_Any_data*/, int op);
//   op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor, 3 destroy.
// Invokers: (_Any_data* functor, args...); the first 8 bytes of _Any_data
// hold the lambda's captured pointer.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

namespace gt::avatar {

// 0x14025f8c0: std::function _M_manager for unnamed functor
// (locally stored functor). op 0: typeinfo pointer loaded from 0x140d07200; op 1: functor address;
// other ops (no clone/destroy code): nothing. Always returns false.
bool sub_14025f8c0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_G(const void* const, 0x140d07200));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x14025f8f0: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarHandoff(gt::WorldState &,gt::SpawnData &)::{lambda(void)#2}
// (locally stored functor). op 0: &typeinfo at 0x140c06018; op 1: functor address;
// other ops (no clone/destroy code): nothing. Always returns false.
bool sub_14025f8f0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c06018));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x14025f920: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarHandoff(gt::WorldState &,gt::SpawnData &)::{lambda(gt::NetAvatarHandoff &)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c06008; op 1: functor address;
// other ops (no clone/destroy code): nothing. Always returns false.
bool sub_14025f920(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c06008));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x14025f950: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarHandoff(gt::WorldState &,gt::SpawnData &)::{lambda(void)#3}
// (locally stored functor). op 0: &typeinfo at 0x140c05ff8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025f950(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05ff8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025f9a0: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(void)#2}
// (locally stored functor). op 0: &typeinfo at 0x140c05fe8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025f9a0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05fe8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025f9e0: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(float,float,std::string const&)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05fd8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025f9e0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05fd8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fa20: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(unsigned int,unsigned int)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05fc8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fa20(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05fc8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fa60: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(unsigned int,unsigned int)#2}
// (locally stored functor). op 0: &typeinfo at 0x140c05fb8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fa60(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05fb8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fab0: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(void)#3}
// (locally stored functor). op 0: &typeinfo at 0x140c05fa8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fab0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05fa8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fb00: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(void)#4}
// (locally stored functor). op 0: &typeinfo at 0x140c05f98; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fb00(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f98));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fb50: std::function _M_manager for unnamed functor
// (locally stored functor). op 0: typeinfo pointer loaded from 0x140d071f0; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fb50(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_G(const void* const, 0x140d071f0));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fc10: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(void)#6}
// (locally stored functor). op 0: &typeinfo at 0x140c05f88; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fc10(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f88));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fc50: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(void)#7}
// (locally stored functor). op 0: &typeinfo at 0x140c05f78; op 1: functor address;
// other ops (no clone/destroy code): nothing. Always returns false.
bool sub_14025fc50(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f78));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x14025fc80: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(unsigned int)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05f68; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fc80(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f68));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fcc0: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(gt::AvatarHandSpotStorage &)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05f58; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fcc0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f58));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fd00: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(gt::AvatarHandSpotStorage &,float)#1}::operator() const(gt::AvatarHandSpotStorage &,float)::{lambda(void)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05f48; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fd00(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f48));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fd50: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(gt::AvatarHandSpotStorage &,float)#1}::operator() const(gt::AvatarHandSpotStorage &,float)::{lambda(void)#2}
// (locally stored functor). op 0: &typeinfo at 0x140c05f38; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fd50(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f38));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fd90: std::function _M_manager for NativeWorldView::UpdateOwnedAvatarFrame(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&)::{lambda(gt::AvatarHandSpotStorage &,float)#1}::operator() const(gt::AvatarHandSpotStorage &,float)::{lambda(char const*,char const*)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05f18; op 1: functor address;
// other ops (no clone/destroy code): nothing. Always returns false.
bool sub_14025fd90(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05f18));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x14025fe00: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(void)#2}
// (locally stored functor). op 0: &typeinfo at 0x140c05ea8; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fe00(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05ea8));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fe50: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(void)#3}
// (locally stored functor). op 0: &typeinfo at 0x140c05e98; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fe50(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e98));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fe90: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(void)#4}
// (locally stored functor). op 0: &typeinfo at 0x140c05e88; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fe90(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e88));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025fed0: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(unsigned int)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05e78; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025fed0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e78));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025ff10: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(void)#5}
// (locally stored functor). op 0: &typeinfo at 0x140c05e68; op 1: functor address;
// op 2: 16-byte clone; other ops: nothing. Always returns false.
bool sub_14025ff10(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e68));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) __builtin_memcpy(dest, src, 16);
    return false;
}

// 0x14025ff60: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(bool)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05e58; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025ff60(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e58));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025ffb0: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(void)#6}
// (locally stored functor). op 0: &typeinfo at 0x140c05e48; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_14025ffb0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e48));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x140260000: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(void)#7}
// (locally stored functor). op 0: &typeinfo at 0x140c05e38; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_140260000(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e38));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x140260040: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(unsigned int,float,float,float,float,float)#1}
// (locally stored functor). op 0: &typeinfo at 0x140c05e28; op 1: functor address;
// other ops (no clone/destroy code): nothing. Always returns false.
bool sub_140260040(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e28));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1402600b0: std::function _M_manager for NativeWorldView::DrawOwnedAvatar(gt::WorldState &,gt::SpawnData &,gt::ItemDatabase const&,bool)::{lambda(unsigned int,float,float,float,float,float)#2}
// (locally stored functor). op 0: &typeinfo at 0x140c05e08; op 1: functor address;
// op 2: 8-byte clone; other ops: nothing. Always returns false.
bool sub_1402600b0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c05e08));
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *static_cast<void* const*>(src);
    return false;
}

// 0x14025f990: invoker; returns captured pointer + 0x1e38 (reference return).
void* sub_14025f990(char* const* functor) { return *functor + 0x1e38; }

// 0x14025faa0: invoker; captured pointer + 0x1960.
void* sub_14025faa0(char* const* functor) { return *functor + 0x1960; }

// 0x14025faf0: invoker; returns the captured pointer itself.
void* sub_14025faf0(void* const* functor) { return *functor; }

// 0x14025fd40: invoker; captured pointer + 0x1960 (separate lambda).
void* sub_14025fd40(char* const* functor) { return *functor + 0x1960; }

// 0x14025fb40: invoker; captured pointer + 0x124c.
void* sub_14025fb40(char* const* functor) { return *functor + 0x124c; }

// 0x14025fb90: invoker (inline lambda of UpdateOwnedAvatarFrame).  On the
// captured object o: o+0x9c8 (8 bytes) = 0; o+0x9b8..0x9c8 = {f[0x1aa0],
// f[0x1aa4], f[0x1a80], f[0x1a80]} (bit copies); o+0x9d0/0x9d4 =
// float(int*[0x140d099a0]) / f[0x1a80], float(int*[0x140d099b0]) / f[0x1a80]
// (cvtdq2ps + divps; the upper divps lanes are discarded).  Returns o+0x9b8.
void* sub_14025fb90(char* const* functor) {
    const std::int32_t* pi1 = GB_G(const std::int32_t* const, 0x140d099b0);
    char* o = *functor;
    std::uint32_t a_bits = GB_FIELD(const std::uint32_t, o, 0x1a80);
    float a = GB_FIELD(const float, o, 0x1a80);
    std::uint32_t v1aa4 = GB_FIELD(const std::uint32_t, o, 0x1aa4);
    GB_FIELD(std::uint64_t, o, 0x9c8) = 0;
    char* r = o + 0x9b8;
    std::uint32_t v1aa0 = GB_FIELD(const std::uint32_t, r, 0x10e8);
    std::int32_t i1 = *pi1;
    const std::int32_t* pi0 = GB_G(const std::int32_t* const, 0x140d099a0);
    GB_FIELD(std::uint32_t, r, 0x0) = v1aa0;
    GB_FIELD(std::uint32_t, r, 0x4) = v1aa4;
    GB_FIELD(std::uint32_t, r, 0x8) = a_bits;
    GB_FIELD(std::uint32_t, r, 0xc) = a_bits;
    std::int32_t i0 = *pi0;
    float q0 = static_cast<float>(i0) / a;
    float q1 = static_cast<float>(i1) / a;
    GB_FIELD(float, r, 0x18) = q0;
    GB_FIELD(float, r, 0x1c) = q1;
    return r;
}

// 0x14025fdc0: invoker; closure {int* out, obj, obj2} held by pointer.
// sub = *(obj+0x1470); p = *(sub+0x1200) ?: sub; *out = u8 at p+0xe24;
// if that value is 4, obj2+0x850 = 1.  rax as the original leaves it.
std::uint64_t sub_14025fdc0(char* const* functor) {
    char* c = *functor;
    char* sub = GB_FIELD(char* const, GB_FIELD(char* const, c, 0x8), 0x1470);
    char* p = GB_FIELD(char* const, sub, 0x1200);
    if (p == nullptr) p = sub;
    std::uint32_t v = GB_FIELD(const std::uint8_t, p, 0xe24);
    *GB_FIELD(std::uint32_t* const, c, 0x0) = v;
    if (v != 4) return v;
    char* o2 = GB_FIELD(char* const, c, 0x10);
    GB_FIELD(std::uint8_t, o2, 0x850) = 1;
    return reinterpret_cast<std::uint64_t>(o2);
}

// 0x14025fe40: invoker; float at captured pointer + 0x10c8.
float sub_14025fe40(char* const* functor) { return GB_FIELD(const float, *functor, 0x10c8); }

// 0x14025ff50: invoker of DrawOwnedAvatar {lambda(bool)#1}-style setter:
// stores the bool argument through the captured pointer; returns it in rax.
std::uint8_t* sub_14025ff50(std::uint8_t* const* functor, const std::uint8_t* value) {
    std::uint8_t v = *value;
    std::uint8_t* p = *functor;
    *p = v;
    return p;
}

// 0x14025ffa0: invoker; float at captured pointer + 0x13fc.
float sub_14025ffa0(char* const* functor) { return GB_FIELD(const float, *functor, 0x13fc); }

// 0x14025fff0: invoker; pointer at captured pointer + 0x958.
void* sub_14025fff0(char* const* functor) { return GB_FIELD(void* const, *functor, 0x958); }

// 0x140260070: invoker; {float(u32(32*o[0x24]+16)), float(u32(32*o[0x28]+8))}
// (cvtsi2ss from the zero-extended 64-bit value), packed into rax.
gt::inventory::Vec2f sub_140260070(char* const* functor) {
    char* o = *functor;
    std::uint32_t x = GB_FIELD(const std::uint32_t, o, 0x24);
    std::uint32_t y = GB_FIELD(const std::uint32_t, o, 0x28);
    x = (x << 5) + 16u;
    y = (y << 5) + 8u;
    gt::inventory::Vec2f r;
    r.x = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint64_t>(x)));
    r.y = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint64_t>(y)));
    return r;
}

}  // namespace gt::avatar

GB_HOOK(0x14025f8c0, gt::avatar::sub_14025f8c0)
GB_HOOK(0x14025f8f0, gt::avatar::sub_14025f8f0)
GB_HOOK(0x14025f920, gt::avatar::sub_14025f920)
GB_HOOK(0x14025f950, gt::avatar::sub_14025f950)
GB_HOOK(0x14025f990, gt::avatar::sub_14025f990)
GB_HOOK(0x14025f9a0, gt::avatar::sub_14025f9a0)
GB_HOOK(0x14025f9e0, gt::avatar::sub_14025f9e0)
GB_HOOK(0x14025fa20, gt::avatar::sub_14025fa20)
GB_HOOK(0x14025fa60, gt::avatar::sub_14025fa60)
GB_HOOK(0x14025faa0, gt::avatar::sub_14025faa0)
GB_HOOK(0x14025fab0, gt::avatar::sub_14025fab0)
GB_HOOK(0x14025faf0, gt::avatar::sub_14025faf0)
GB_HOOK(0x14025fb00, gt::avatar::sub_14025fb00)
GB_HOOK(0x14025fb40, gt::avatar::sub_14025fb40)
GB_HOOK(0x14025fb50, gt::avatar::sub_14025fb50)
GB_HOOK(0x14025fb90, gt::avatar::sub_14025fb90)
GB_HOOK(0x14025fc10, gt::avatar::sub_14025fc10)
GB_HOOK(0x14025fc50, gt::avatar::sub_14025fc50)
GB_HOOK(0x14025fc80, gt::avatar::sub_14025fc80)
GB_HOOK(0x14025fcc0, gt::avatar::sub_14025fcc0)
GB_HOOK(0x14025fd00, gt::avatar::sub_14025fd00)
GB_HOOK(0x14025fd40, gt::avatar::sub_14025fd40)
GB_HOOK(0x14025fd50, gt::avatar::sub_14025fd50)
GB_HOOK(0x14025fd90, gt::avatar::sub_14025fd90)
GB_HOOK(0x14025fdc0, gt::avatar::sub_14025fdc0)
GB_HOOK(0x14025fe00, gt::avatar::sub_14025fe00)
GB_HOOK(0x14025fe40, gt::avatar::sub_14025fe40)
GB_HOOK(0x14025fe50, gt::avatar::sub_14025fe50)
GB_HOOK(0x14025fe90, gt::avatar::sub_14025fe90)
GB_HOOK(0x14025fed0, gt::avatar::sub_14025fed0)
GB_HOOK(0x14025ff10, gt::avatar::sub_14025ff10)
GB_HOOK(0x14025ff50, gt::avatar::sub_14025ff50)
GB_HOOK(0x14025ff60, gt::avatar::sub_14025ff60)
GB_HOOK(0x14025ffa0, gt::avatar::sub_14025ffa0)
GB_HOOK(0x14025ffb0, gt::avatar::sub_14025ffb0)
GB_HOOK(0x14025fff0, gt::avatar::sub_14025fff0)
GB_HOOK(0x140260000, gt::avatar::sub_140260000)
GB_HOOK(0x140260040, gt::avatar::sub_140260040)
GB_HOOK(0x140260070, gt::avatar::sub_140260070)
GB_HOOK(0x1402600b0, gt::avatar::sub_1402600b0)
