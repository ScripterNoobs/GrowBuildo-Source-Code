// pr-0052: hit test over an entity list (proton-sdk-engine origin; upstream
// file not identified, LTO-merged).
//
// 0x1400eb9b0 (334 bytes): returns the index of the first child entity whose
// rect (pos2d(child) + pos2d(parent) - size.x*0.5, size) contains (x, y), or
// -1. Layout of the owner (offsets from the binary only):
//   +0x28   Entity* parent (position base)
//   +0x30   Entity* children[...] (stride 8)
//   +0x70   int32 child count
//   +0x137d bool disabled -> returns -1
// 0x1405faaa0 / 0x1405fa930 write a 2-float value through the hidden result
// pointer (rcx), entity in rdx (pos2d / size2d style getters).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_1405faaa0(float* out, void* entity);
void* sub_1405fa930(float* out, void* entity);
}

namespace proton {

std::uint64_t sub_1400eb9b0(std::uint8_t* self, float x, float y) {
    if (*reinterpret_cast<std::uint8_t*>(self + 0x137d) != 0)
        return 0xFFFFFFFFu;
    float base[2];
    sub_1405faaa0(base, *reinterpret_cast<void**>(self + 0x28));
    if (*reinterpret_cast<std::int32_t*>(self + 0x70) <= 0)
        return 0xFFFFFFFFu;
    const float base_y = base[1];
    const float base_x = base[0];
    std::int64_t i = 0;
    for (;;) {
        void* child = *reinterpret_cast<void**>(self + 0x30 + i * 8);
        float size[2];
        sub_1405fa930(size, child);
        const float w = size[0];
        float pos[2];
        sub_1405faaa0(pos, child);
        const float half = w * 0.5f;
        float left = pos[0] + base_x;
        left = left - half;
        // comiss + jc: unordered -> not hit
        if (x >= left && (left + w) >= x) {
            const float top = pos[1] + base_y;
            if (y >= top && (top + size[1]) >= y)
                return static_cast<std::uint32_t>(i);
        }
        ++i;
        if (!(*reinterpret_cast<std::int32_t*>(self + 0x70) > static_cast<std::int32_t>(i)))
            return 0xFFFFFFFFu;
    }
}

}  // namespace proton

GB_HOOK(0x1400eb9b0, proton::sub_1400eb9b0)
