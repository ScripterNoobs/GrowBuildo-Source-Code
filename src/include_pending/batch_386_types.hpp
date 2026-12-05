// batch_386_types.hpp - layouts observed by batch gt-0387 (index 386):
// Proton ArcadeInputComponent::AddKeyBinding, Button2DComponent
// PerformClick/OnTouchEnd/OnTouchStart, free AddKeyBinding helper.
// Pending: to be merged into the owning include/gt/types_<subsystem>.hpp by
// the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::ui::b386 {

// layout: Proton Variant (0x48 bytes, VariantList stride 0x48).
//   +0x00 m_type (1 float, 2 string, 3 vec2, 5 uint32, 6 entity, 8 rect),
//   +0x08 m_pVoid, +0x10 m_var, +0x20 m_string, +0x40 m_pSig_onChanged
//   (fired as sub_140088ca0(*(sig + 8), variant)).
struct Variant {
    std::int32_t type;                 // +0x00
    std::uint8_t unknown_04[4];        // +0x04
    void* pvoid;                       // +0x08
    std::uint8_t var[16];              // +0x10
    gt::inventory::CxxString str;      // +0x20
    void* sig;                         // +0x40
};
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// layout: Proton VariantList, 8 variants (destructor loop of 0x1406025b0
// walks 0x240 bytes in 0x48 steps).
struct VariantList {
    Variant v[8];
};
static_assert(sizeof(VariantList) == 0x240);

// layout: Proton TouchTrackInfo (stride 40, BaseApp+0x9b8 array of 12).
struct TouchTrackInfo {
    std::uint8_t handled;              // +0x00 m_bHandled
    std::uint8_t unknown_01[0x17];
    void* handled_by;                  // +0x18 m_pEntityThatHandledIt
    std::uint8_t unknown_20[8];
};
static_assert(offsetof(TouchTrackInfo, handled_by) == 0x18);
static_assert(sizeof(TouchTrackInfo) == 40);

// layout: std::list<ArcadeKeyBind> node (allocation size 0x40).
struct ArcadeKeyBindNode {
    void* next;                        // +0x00
    void* prev;                        // +0x08
    gt::inventory::CxxString name;     // +0x10 m_name
    std::uint32_t inputkeycode;        // +0x30
    std::uint32_t outputkeycode;       // +0x34
    std::uint8_t output_as_normal_key; // +0x38
    std::uint8_t unknown_39[3];
    std::uint32_t modifiers_required;  // +0x3c
};
static_assert(offsetof(ArcadeKeyBindNode, name) == 0x10);
static_assert(offsetof(ArcadeKeyBindNode, inputkeycode) == 0x30);
static_assert(offsetof(ArcadeKeyBindNode, outputkeycode) == 0x34);
static_assert(offsetof(ArcadeKeyBindNode, output_as_normal_key) == 0x38);
static_assert(offsetof(ArcadeKeyBindNode, modifiers_required) == 0x3c);
static_assert(sizeof(ArcadeKeyBindNode) == 0x40);

// layout: ArcadeInputComponent (partial): std::list<ArcadeKeyBind> at +0xd0
// (sentinel 16 bytes, size_t count +0xe0).
struct ArcadeInputComponent {
    std::uint8_t unknown_00[0xd0];
    std::uint8_t bindings[0x10];       // +0xd0 list sentinel
    std::uint64_t binding_count;       // +0xe0
};
static_assert(offsetof(ArcadeInputComponent, bindings) == 0xd0);
static_assert(offsetof(ArcadeInputComponent, binding_count) == 0xe0);

// layout: Button2DComponent (partial, upstream member order).
struct Button2DComponent {
    std::uint8_t unknown_00[0x38];
    void* parent;                      // +0x38 m_pParent (Entity*)
    std::uint8_t unknown_40[0x58];
    float alpha_save;                  // +0x98 m_alphaSave
    std::uint8_t scale2d_save[8];      // +0x9c m_scale2dSave (CL_Vec2f)
    std::uint8_t touch_padding_save[16]; // +0xa4 m_touchPaddingSave (CL_Rectf)
    std::uint8_t unknown_b4[4];
    gt::inventory::CxxString* on_click_audio_file; // +0xb8
    std::uint32_t* disabled;           // +0xc0
    std::uint32_t repeat_timer;        // +0xc8
    std::uint8_t unknown_cc[4];
    std::uint32_t* repeat_delay_ms;    // +0xd0
    std::uint32_t* visual_style;       // +0xd8
    std::uint32_t* button_style;       // +0xe0
    void* file_name;                   // +0xe8
    void* over_file_name;              // +0xf0
    std::uint32_t* touch_over;         // +0xf8
    float* alpha;                      // +0x100
    std::uint8_t* scale2d;             // +0x108 (CL_Vec2f*)
    std::uint8_t* touch_padding;       // +0x110 (CL_Rectf*)
    std::uint32_t* visible;            // +0x118
    std::uint8_t pressed;              // +0x120
};
static_assert(offsetof(Button2DComponent, parent) == 0x38);
static_assert(offsetof(Button2DComponent, alpha_save) == 0x98);
static_assert(offsetof(Button2DComponent, scale2d_save) == 0x9c);
static_assert(offsetof(Button2DComponent, touch_padding_save) == 0xa4);
static_assert(offsetof(Button2DComponent, on_click_audio_file) == 0xb8);
static_assert(offsetof(Button2DComponent, disabled) == 0xc0);
static_assert(offsetof(Button2DComponent, repeat_timer) == 0xc8);
static_assert(offsetof(Button2DComponent, repeat_delay_ms) == 0xd0);
static_assert(offsetof(Button2DComponent, visual_style) == 0xd8);
static_assert(offsetof(Button2DComponent, button_style) == 0xe0);
static_assert(offsetof(Button2DComponent, alpha) == 0x100);
static_assert(offsetof(Button2DComponent, scale2d) == 0x108);
static_assert(offsetof(Button2DComponent, touch_padding) == 0x110);
static_assert(offsetof(Button2DComponent, visible) == 0x118);
static_assert(offsetof(Button2DComponent, pressed) == 0x120);

}  // namespace gt::ui::b386
