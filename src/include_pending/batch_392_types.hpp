// Batch 392 (pr-0393) pending types: Proton Typer / Underline / Touch* /
// Slider components, WinUtils LaunchURL, CL_Mat4f helpers.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gt/types_enet.hpp>

namespace proton {

// Proton Variant as laid out in the original (stride 0x48 inside VariantList).
struct VariantRaw392 {
    std::int32_t type;               // +0x00 eType (1 float, 3 vector2, 5 uint32, 6 entity)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    gt::enet::RawString str;         // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged
};
static_assert(offsetof(VariantRaw392, type) == 0x00);
static_assert(offsetof(VariantRaw392, pvoid) == 0x08);
static_assert(offsetof(VariantRaw392, var) == 0x10);
static_assert(offsetof(VariantRaw392, str) == 0x20);
static_assert(offsetof(VariantRaw392, sig_on_changed) == 0x40);
static_assert(sizeof(VariantRaw392) == 0x48);

struct Vec2Raw392 { float x, y; };
struct Vec3Raw392 { float x, y, z; };
// CL_Mat4f: 16 floats, row/column order as stored by ClanLib.
struct Mat4Raw392 { float m[16]; };
static_assert(sizeof(Mat4Raw392) == 0x40);

// Component offsets used (layout: EntityComponent):
//   +0x08 boost::signals::trackable, +0x18 std::string m_name,
//   +0x38 Entity* m_parent, +0x40 VariantDB m_sharedDB.
// Entity: +0x78 VariantDB m_sharedDB.  FunctionObject: +0x18 signal impl.
//
// TyperComponent: +0x98 uint32* m_pMode, +0xa0 uint32* m_pUpdateSpeedMS,
//   +0xa8 uint32 m_timer, +0xac int m_curPos, +0xb0 uint32* m_pPaused,
//   +0xb8 std::string* m_pText, +0xc0 int m_timerToAddMS.
// UnderlineRenderComponent: +0x98 CL_Vec2f* m_pPos2d, +0xa0 CL_Vec2f* m_pSize2d,
//   +0xa8 uint32* m_pColor, +0xb0 uint32* m_pColorMod, +0xb8 float* m_pAlpha,
//   +0xd0 float* m_pRotation.
// SliderComponent: +0x98 pos2d, +0xa0 size2d, +0xa8 alpha, +0xb0 color,
//   +0xb8 colorMod, +0xc8 progress, +0xd0 vertical, +0xd8 sliderButton,
//   +0xe0 m_pClickStartPos (CL_Vec2f), +0xe8 bool m_sliderButtonSelected.

}  // namespace proton
