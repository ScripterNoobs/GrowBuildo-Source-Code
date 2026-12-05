// Batch gt-0372 (index 371): Proton SDK shared/Renderer/SurfaceAnim.cpp.
//   0x1405e01a0  SurfaceAnim::BlitScaledAnim(x, y, frameX, frameY, vScale, alignment, rgba,
//                rotation, vRotationPt, flipX, flipY, pBatcher, CL_Rectf borderPadding)
//   0x1405e09b0  the same function, clone with alignment == ALIGNMENT_UPPER_LEFT
//                propagated (no alignment parameter, GetAlignmentOffset dropped).
// rtRectf::AdjustPosition / rtRectf::Scale are inlined in the original.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_371_types.hpp"

using b371::Rectf;
using b371::Vec2f;

extern "C" {
// Surface::BlitScaledWithRotatePoint(x, y, CL_Vec2f vScale, eAlignment, rgba, rotation,
//                                    CL_Vec2f vRotationPt, RenderBatcher*)
void sub_1405d4650(void* self, float x, float y, const Vec2f* vScale, std::uint32_t alignment,
                   std::uint32_t rgba, float rotation, const Vec2f* vRotationPt, void* pBatcher);
// RenderBatcher::BlitEx(Surface*, rtRectf dst, rtRectf src, unsigned rgba)
void sub_1405df650(void* batcher, void* surf, const Rectf* dst, const Rectf* src, std::uint32_t rgba);
// CL_Vec2f GetAlignmentOffset(const CL_Vec2f& vSize, eAlignment alignment)
Vec2f* sub_1405c0e40(Vec2f* out, const Vec2f* vSize, std::uint32_t alignment);
// LogError(const char* fmt, ...)
void sub_1405c0d60(const char* fmt, ...);
}

namespace proton {

// rtRectf::Scale(eAlignment, CL_Vec2f) as inlined.
static inline void RectScale(Rectf& rc, std::uint32_t alignment, float sx, float sy) {
    sx -= 1.0f;
    sy -= 1.0f;
    float changeX = (rc.right - rc.left) * sx;
    float changeY = (rc.bottom - rc.top) * sy;
    switch (alignment) {
        case 1:  // ALIGNMENT_CENTER
            changeX = changeX * 0.5f;
            changeY = changeY * 0.5f;
            rc.left -= changeX;
            rc.right += changeX;
            rc.top -= changeY;
            rc.bottom += changeY;
            break;
        case 0:  // ALIGNMENT_UPPER_LEFT
            rc.right += changeX;
            rc.bottom += changeY;
            break;
        case 3:  // ALIGNMENT_UPPER_RIGHT
            rc.left -= changeX;
            rc.bottom += changeY;
            break;
        case 2:  // ALIGNMENT_DOWN_CENTER
            rc.left -= changeX * 0.5f;
            rc.right += changeX * 0.5f;
            rc.top -= changeY;
            break;
        case 5:  // ALIGNMENT_UPPER_CENTER
            rc.left -= changeX * 0.5f;
            rc.right += changeX * 0.5f;
            rc.bottom += changeY;
            break;
        case 4:  // ALIGNMENT_DOWN_LEFT
            rc.right += changeX;
            rc.top -= changeY;
            break;
        case 7:  // ALIGNMENT_DOWN_RIGHT
            rc.left -= changeX;
            rc.top -= changeY;
            break;
        case 6:  // ALIGNMENT_LEFT_CENTER
            rc.right += changeX;
            rc.top -= changeY * 0.5f;
            rc.bottom += changeY * 0.5f;
            break;
        case 8:  // ALIGNMENT_RIGHT_CENTER
            rc.left -= changeX;
            rc.top -= changeY * 0.5f;
            rc.bottom += changeY * 0.5f;
            break;
        default:
            sub_1405c0d60(GB_GP(const char, 0x140c8df8a));  // "Unknown alignment"
            break;
    }
}

static inline void BlitScaledAnimImpl(void* self, float x, float y, std::int32_t frameX,
                                      std::int32_t frameY, const Vec2f* pScale,
                                      std::uint32_t alignment, std::uint32_t rgba, float rotation,
                                      const Vec2f* pRotPt, bool flipX, bool flipY, void* pBatcher,
                                      const Rectf* pPadding) {
    const Vec2f vScale = *pScale;
    if (vScale.x == 0.0f && vScale.y == 0.0f) return;

    const float frameW = b371::AnimFrameWidth(self);
    const float frameH = b371::AnimFrameHeight(self);
    const Rectf pad = *pPadding;

    if (frameW == static_cast<float>(b371::SurfWidth(self)) &&
        frameH == static_cast<float>(b371::SurfHeight(self)) && !flipX && !flipY &&
        pad.left == 0.0f && pad.top == 0.0f && pad.right == 0.0f && pad.bottom == 0.0f) {
        Vec2f scaleCopy = vScale;
        Vec2f rotCopy = *pRotPt;
        sub_1405d4650(self, x, y, &scaleCopy, alignment, rgba, rotation, &rotCopy, pBatcher);
        return;
    }

    Rectf src;
    src.left = static_cast<float>(frameX) * frameW + pad.left;
    src.top = static_cast<float>(frameY) * frameH + pad.top;
    src.right = (static_cast<float>(frameX) * frameW + frameW) - pad.right;
    src.bottom = (static_cast<float>(frameY) * frameH + frameH) - pad.bottom;

    if (flipX) {
        const float t = src.left;
        src.left = src.right;
        src.right = t;
    }
    if (flipY) {
        const float t = src.top;
        src.top = src.bottom;
        src.bottom = t;
    }

    Vec2f vStart{x, y};
    if (alignment != 0) {
        Vec2f size{frameW, frameH};
        Vec2f off;
        sub_1405c0e40(&off, &size, alignment);
        vStart.x = vStart.x - off.x;
        vStart.y = vStart.y - off.y;
    }

    Rectf dst{0.0f, 0.0f, frameW, frameH};
    dst.left = dst.left + vStart.x;
    dst.top = dst.top + vStart.y;
    dst.right = dst.right + vStart.x;
    dst.bottom = dst.bottom + vStart.y;
    RectScale(dst, alignment, vScale.x, vScale.y);

    if (pBatcher != nullptr && rotation == 0.0f) {
        Rectf dstCopy = dst;
        Rectf srcCopy = src;
        sub_1405df650(pBatcher, self, &dstCopy, &srcCopy, rgba);
    } else {
        Rectf dstCopy = dst;
        Rectf srcCopy = src;
        Vec2f rotCopy = *pRotPt;
        // virtual Surface::BlitEx(rtRectf dst, rtRectf src, unsigned rgba, float rotation, CL_Vec2f vRotationPt)
        GB_VCALL(void(void*, Rectf*, Rectf*, std::uint32_t, float, Vec2f*), self, 0x20)(
            self, &dstCopy, &srcCopy, rgba, rotation, &rotCopy);
    }
}

// 0x1405e01a0
void SurfaceAnim_BlitScaledAnim(void* self, float x, float y, std::int32_t frameX,
                                std::int32_t frameY, const Vec2f* vScale, std::uint32_t alignment,
                                std::uint32_t rgba, float rotation, const Vec2f* vRotationPt,
                                bool flipX, bool flipY, void* pBatcher, const Rectf* borderPadding) {
    BlitScaledAnimImpl(self, x, y, frameX, frameY, vScale, alignment, rgba, rotation, vRotationPt,
                       flipX, flipY, pBatcher, borderPadding);
}

// 0x1405e09b0  (alignment == ALIGNMENT_UPPER_LEFT clone)
void SurfaceAnim_BlitScaledAnim_UpperLeft(void* self, float x, float y, std::int32_t frameX,
                                          std::int32_t frameY, const Vec2f* vScale,
                                          std::uint32_t rgba, float rotation,
                                          const Vec2f* vRotationPt, bool flipX, bool flipY,
                                          void* pBatcher, const Rectf* borderPadding) {
    BlitScaledAnimImpl(self, x, y, frameX, frameY, vScale, 0, rgba, rotation, vRotationPt, flipX,
                       flipY, pBatcher, borderPadding);
}

}  // namespace proton

GB_HOOK(0x1405e01a0, proton::SurfaceAnim_BlitScaledAnim)
GB_HOOK(0x1405e09b0, proton::SurfaceAnim_BlitScaledAnim_UpperLeft)
