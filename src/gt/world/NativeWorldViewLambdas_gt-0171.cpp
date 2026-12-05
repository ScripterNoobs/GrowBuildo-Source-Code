// Batch gt-0171 (index 170): gt-app functions at 0x14026b350..0x14026bd76.
//
// Translated from text/chunks/140266190.asm (lines 5325..6040) and the ida-full
// Hex-Rays output. All functions belong to NativeWorldView lambdas (names from
// the typeinfo objects they return):
//   * 0x14026b350..0x14026bc10  std::function _M_manager of heap-stored lambdas
//     (op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor = operator
//     new(N) + trivial copy, 3 __destroy_functor = sized operator delete(p, N)).
//     All return 0 (xor eax,eax).
//   * 0x14026bca0  invoker: calls sub_1401d8ec0(captured pointer) (tail call).
//   * 0x14026bcb0  invoker: forwards a draw record to sub_1405e01a0
//     (SurfaceAnim::BlitScaledAnim).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_1401d8ec0(void* p);
void sub_1405e01a0(void* surf, float x, float y, std::uint32_t a4, std::uint32_t a5, const std::uint64_t* a6,
                   std::uint32_t a7, std::uint32_t a8, float a9, const std::uint64_t* a10, std::uint32_t a11,
                   std::uint32_t a12, std::uint64_t a13, void* a14);
}

namespace gt::world {
namespace {

template <std::uint64_t N>
inline std::uint64_t HeapLambdaManager(void** dst, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dst = ti;
    } else if (op == 1) {
        *dst = *src;
    } else if (op == 2) {
        void* from = *src;
        void* p = sub_140af2030(N);
        std::memcpy(p, from, N);
        *dst = p;
    } else if (op == 3) {
        void* p = *dst;
        if (p != nullptr) sub_140af1ff0(p, N);
    }
    return 0;
}

inline std::uint32_t Bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float FromBits(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
inline bool IsNaN(std::uint32_t u) { return (u & 0x7f800000u) == 0x7f800000u && (u & 0x007fffffu) != 0; }

// One lane of x86 addps dst,src: a NaN in the first operand wins (quieted),
// then a NaN in the second operand; otherwise the IEEE sum.
inline float AddPsLane(float a, float b) {
    const std::uint32_t ua = Bits(a), ub = Bits(b);
    if (IsNaN(ua)) return FromBits(ua | 0x00400000u);
    if (IsNaN(ub)) return FromBits(ub | 0x00400000u);
    return a + b;
}

template <class T>
inline T Fld(const void* base, std::uint64_t off) {
    T v;
    std::memcpy(&v, static_cast<const char*>(base) + off, sizeof(T));
    return v;
}

}  // namespace

#define GB171_MANAGER(NAME, N, TI_EXPR)                                         \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {               \
        return HeapLambdaManager<N>(dst, src, op, (void*)(TI_EXPR));            \
    }

// NativeWorldView::UpdateCameraForScreen(...)::{lambda(unsigned int)#2}
GB171_MANAGER(Manager_b350, 0x18, GB_GP(void, 0x140c0a618))
// NativeWorldView::DrawWorldDrops(...)::{lambda(std::array<float,4> const&, std::vector<gt::DrawObjectView>&)#1}
GB171_MANAGER(Manager_b3e0, 0x20, GB_GP(void, 0x140c0a588))
// typeinfo pointer loaded from [0x140d06d40] (mov, not lea)
GB171_MANAGER(Manager_b470, 0x40, GB_G(void*, 0x140d06d40))
// NativeWorldView::DrawWithLighting(...)::{lambda()#2}::operator()::{lambda(int)#2}
GB171_MANAGER(Manager_b510, 0x18, GB_GP(void, 0x140c0a518))
// DrawWithLighting ::{lambda(gt::WorldObjectData&,bool,float const*,float const*)#1}
GB171_MANAGER(Manager_b5a0, 0x30, GB_GP(void, 0x140c0a508))
// DrawWithLighting ::{lambda()#1}
GB171_MANAGER(Manager_b640, 0x18, GB_GP(void, 0x140c0a4f8))
// DrawWithLighting ::{lambda()#2}
GB171_MANAGER(Manager_b6d0, 0x18, GB_GP(void, 0x140c0a4e8))
// DrawWithLighting ::{lambda()#3}
GB171_MANAGER(Manager_b760, 0x40, GB_GP(void, 0x140c0a4d8))
// DrawWithLighting ::{lambda()#4}
GB171_MANAGER(Manager_b800, 0x18, GB_GP(void, 0x140c0a4c8))
// DrawWithLighting ::{lambda()#5}
GB171_MANAGER(Manager_b890, 0x18, GB_GP(void, 0x140c0a4b8))
// DrawWithLighting ::{lambda(gt::WorldTileData&,int,int,bool,bool,gt::NativeTilePick const&,bool,bool,float)#1}
GB171_MANAGER(Manager_b920, 0x30, GB_GP(void, 0x140c0a408))
// DrawWithLighting ::{lambda(gt::WorldWaterSprite const&)#1}
GB171_MANAGER(Manager_b9c0, 0x18, GB_GP(void, 0x140c0a388))
// DrawWithLighting ::{lambda(int,int)#1}
GB171_MANAGER(Manager_ba50, 0x18, GB_GP(void, 0x140c0a318))
// NativeWorldView::UpdateWorldMusic(...)::{lambda(std::string const&,float)#1}
GB171_MANAGER(Manager_bae0, 0x18, GB_GP(void, 0x140c0a198))
// NativeWorldView::Update(...)::{lambda(gt::NetAvatarConstructOwner&)#1}
GB171_MANAGER(Manager_bb70, 0x28, GB_GP(void, 0x140c0a188))
// NativeWorldView::Update(...)::{lambda(gt::NetAvatarConstructOwner&,unsigned int)#1}
GB171_MANAGER(Manager_bc10, 0x18, GB_GP(void, 0x140c0a168))

#undef GB171_MANAGER

// 0x14026bca0: invoker of a locally stored lambda capturing one pointer.
void* Invoke_bca0(void** functor) { return sub_1401d8ec0(*functor); }

// 0x14026bcb0: invoker; the functor itself is unused, `rec` is the lambda argument.
void Invoke_bcb0(void* /*functor*/, const void* rec) {
    const float x = Fld<float>(rec, 0x8);
    const float y = Fld<float>(rec, 0xc);
    const std::uint32_t f38 = Fld<std::uint32_t>(rec, 0x38);
    const std::uint32_t f34 = Fld<std::uint32_t>(rec, 0x34);
    std::uint64_t offset;  // [rsp+0x78]: {f[0x2c]+x, f[0x30]+y} (addps, rec+0x2c first)
    {
        float o[2];
        o[0] = AddPsLane(Fld<float>(rec, 0x2c), x);
        o[1] = AddPsLane(Fld<float>(rec, 0x30), y);
        std::memcpy(&offset, o, 8);
    }
    std::uint64_t scale = Fld<std::uint64_t>(rec, 0x18);  // [rsp+0x70]
    alignas(16) std::uint64_t extra[2] = {0, 0};          // [rsp+0x80]
    void* surf = Fld<void*>(rec, 0x0);
    sub_1405e01a0(surf, x, y, Fld<std::uint32_t>(rec, 0x10), Fld<std::uint32_t>(rec, 0x14), &scale,
                  Fld<std::uint32_t>(rec, 0x20), Fld<std::uint32_t>(rec, 0x24), Fld<float>(rec, 0x28), &offset,
                  f34 != 0 ? 1u : 0u, f38 != 0 ? 1u : 0u, 0, extra);
}

}  // namespace gt::world

GB_HOOK(0x14026b350, gt::world::Manager_b350)
GB_HOOK(0x14026b3e0, gt::world::Manager_b3e0)
GB_HOOK(0x14026b470, gt::world::Manager_b470)
GB_HOOK(0x14026b510, gt::world::Manager_b510)
GB_HOOK(0x14026b5a0, gt::world::Manager_b5a0)
GB_HOOK(0x14026b640, gt::world::Manager_b640)
GB_HOOK(0x14026b6d0, gt::world::Manager_b6d0)
GB_HOOK(0x14026b760, gt::world::Manager_b760)
GB_HOOK(0x14026b800, gt::world::Manager_b800)
GB_HOOK(0x14026b890, gt::world::Manager_b890)
GB_HOOK(0x14026b920, gt::world::Manager_b920)
GB_HOOK(0x14026b9c0, gt::world::Manager_b9c0)
GB_HOOK(0x14026ba50, gt::world::Manager_ba50)
GB_HOOK(0x14026bae0, gt::world::Manager_bae0)
GB_HOOK(0x14026bb70, gt::world::Manager_bb70)
GB_HOOK(0x14026bc10, gt::world::Manager_bc10)
GB_HOOK(0x14026bca0, gt::world::Invoke_bca0)
GB_HOOK(0x14026bcb0, gt::world::Invoke_bcb0)
