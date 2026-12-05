// batch pr-0370 (index 369) - Proton SDK Renderer/SurfaceAnim.cpp (cb6a6d9ea5).
//
//   0x1405db770  SurfaceAnim::BlitAnim(x, y, frameX, frameY, rgba, rotationDegrees,
//                vRotationPt)
//
// Hex-Rays failed on the float argument registers; translated from the
// assembly.  vRotationPt arrives by invisible reference and is copied to a
// local before the virtual Blit (slot 0x18) / BlitEx (slot 0x20) call, which
// take rtRectf by reference.  The products/sums are commutative single-precision
// operations, so their operand order does not change the results.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_369_types.hpp"

namespace proton {

using BlitFn = void (*)(SurfaceAnim*, float, float, std::uint32_t, float, const Vec2f*);
using BlitExFn = void (*)(SurfaceAnim*, const Rectf*, const Rectf*, std::uint32_t, float, const Vec2f*);

// 0x1405db770
void SurfaceAnim_BlitAnim(SurfaceAnim* self, float x, float y, std::int32_t frameX, std::int32_t frameY,
                          std::uint32_t rgba, float rotationDegrees, const Vec2f* vRotationPt) {
    float fw = self->m_frameWidth;
    float fh = self->m_frameHeight;
    if (static_cast<float>(self->m_originalWidth) == fw && static_cast<float>(self->m_originalHeight) == fh) {
        Vec2f vRot = *vRotationPt;
        GB_VCALL(void(SurfaceAnim*, float, float, std::uint32_t, float, const Vec2f*), self, 0x18)(
            self, x, y, rgba, rotationDegrees, &vRot);  // Blit
        return;
    }
    Vec2f vRot = *vRotationPt;
    Rectf src;
    src.left = static_cast<float>(frameX) * fw;
    src.top = static_cast<float>(frameY) * fh;
    src.right = fw + src.left;
    src.bottom = fh + src.top;
    Rectf dst;
    dst.left = x;
    dst.top = y;
    dst.right = x + fw;
    dst.bottom = y + fh;
    GB_VCALL(void(SurfaceAnim*, const Rectf*, const Rectf*, std::uint32_t, float, const Vec2f*), self, 0x20)(
        self, &dst, &src, rgba, rotationDegrees, &vRot);  // BlitEx
}

}  // namespace proton

GB_HOOK(0x1405db770, proton::SurfaceAnim_BlitAnim)
