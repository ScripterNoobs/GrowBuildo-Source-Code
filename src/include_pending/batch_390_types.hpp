// batch_390_types.hpp - layouts observed by batch pr-0391 (index 390):
// Proton ScrollComponent, OverlayRenderComponent, RectRenderComponent,
// RenderScissorComponent, ScrollBarRenderComponent and
// SelectButtonWithCustomInputComponent (shared/Entity/*.cpp upstream).
// Pending: to be merged into the owning include/gt/types_<subsystem>.hpp by
// the coordinator.  Offsets are taken from the disassembly of this batch.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace proton::b390 {

// layout: CL_Vec2f.
struct Vec2 {
    float x;  // +0x00
    float y;  // +0x04
};
static_assert(sizeof(Vec2) == 0x08);

// layout: CL_Rectf / rtRectf (left, top, right, bottom).
struct Rectf {
    float left;    // +0x00
    float top;     // +0x04
    float right;   // +0x08
    float bottom;  // +0x0c
};
static_assert(sizeof(Rectf) == 0x10);

// layout: Proton Variant (VariantList stride 0x48).
//   +0x00 m_type (1 float, 3 vec2, 5 uint32), +0x10 m_var, +0x20 m_string,
//   +0x40 m_pSig_onChanged (boost::signal*, impl at +0x08).
struct Variant {
    std::int32_t type;               // +0x00
    std::uint8_t unknown_04[0x0c];   // +0x04
    union {
        float f;
        std::uint32_t u32;
        std::uint64_t u64;
        Vec2 vec;
    };                               // +0x10
    std::uint8_t unknown_18[0x08];   // +0x18
    gt::inventory::CxxString str;    // +0x20
    void* sig;                       // +0x40
};
static_assert(offsetof(Variant, f) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// layout: Proton VariantList (m_variant[]), indices 0..4 used here.
struct VariantList {
    Variant v[5];
};
static_assert(offsetof(VariantList, v[2]) == 0x90);
static_assert(offsetof(VariantList, v[4]) == 0x120);

// layout: TouchTrackInfo (BaseApp touch vector at App+0x9b8, stride 0x28).
struct TouchTrackInfo {
    std::uint8_t handled;            // +0x00 m_bHandled
    std::uint8_t prehandled;         // +0x01 m_bPreHandled
    std::uint8_t is_down;            // +0x02 m_bIsDown
    std::uint8_t unknown_03[0x15];   // +0x03
    void* entity_handled;            // +0x18 m_pEntityThatHandledIt
    void* entity_prehandled;         // +0x20 m_pEntityThatPreHandledIt
};
static_assert(offsetof(TouchTrackInfo, is_down) == 0x02);
static_assert(offsetof(TouchTrackInfo, entity_handled) == 0x18);
static_assert(offsetof(TouchTrackInfo, entity_prehandled) == 0x20);
static_assert(sizeof(TouchTrackInfo) == 0x28);

// layout: SurfaceAnim (operator delete size 0x88).
struct SurfaceAnim {
    std::uint8_t unknown_00[0x18];   // +0x00 (vtable, ...)
    std::uint32_t texture_id;        // +0x18 (2000000000 = none)
    std::uint8_t unknown_1c[0x08];   // +0x1c
    std::int32_t width;              // +0x24
    std::int32_t height;             // +0x28
    std::uint8_t unknown_2c[0x24];   // +0x2c
    void* pending_load;              // +0x50 (non-null counts as loaded)
    std::uint8_t unknown_58[0x1c];   // +0x58
    std::int32_t frames_x;           // +0x74
    std::int32_t frames_y;           // +0x78
    float frame_w;                   // +0x7c
    float frame_h;                   // +0x80
    std::uint8_t unknown_84[0x04];   // +0x84
};
static_assert(offsetof(SurfaceAnim, texture_id) == 0x18);
static_assert(offsetof(SurfaceAnim, width) == 0x24);
static_assert(offsetof(SurfaceAnim, height) == 0x28);
static_assert(offsetof(SurfaceAnim, pending_load) == 0x50);
static_assert(offsetof(SurfaceAnim, frames_x) == 0x74);
static_assert(offsetof(SurfaceAnim, frame_w) == 0x7c);
static_assert(offsetof(SurfaceAnim, frame_h) == 0x80);
static_assert(sizeof(SurfaceAnim) == 0x88);

// layout: EntityComponent head (vtable +0x00, m_name +0x18, m_pParent +0x38).
struct ComponentHead {
    std::uint8_t unknown_00[0x38];   // +0x00
    void* parent;                    // +0x38
    std::uint8_t unknown_40[0x58];   // +0x40
};
static_assert(offsetof(ComponentHead, parent) == 0x38);
static_assert(sizeof(ComponentHead) == 0x98);

// layout: ScrollComponent (operator delete size 0x158).
struct ScrollComponent {
    ComponentHead head;                   // +0x00
    std::uint8_t unknown_98[0x38];        // +0x98
    Vec2 last_touch;                      // +0xd0 m_lastTouchPos
    std::uint8_t unknown_d8[0x08];        // +0xd8
    std::uint32_t* scroll_style;          // +0xe0 m_pScrollStyle (0 momentum, 1 exact)
    Vec2 displacement;                    // +0xe8 m_vecDisplacement
    float* friction;                      // +0xf0 m_pFriction
    std::uint8_t unknown_f8[0x08];        // +0xf8
    float* power_mod;                     // +0x100 m_pPowerMod
    std::uint8_t unknown_108[0x10];       // +0x108
    std::int32_t active_finger;           // +0x118 m_activeFinger
    std::uint8_t unknown_11c[0x04];       // +0x11c
    std::uint32_t* enforce_finger;        // +0x120 m_pEnforceFingerTracking
    std::uint8_t is_scrolling;            // +0x128 m_bIsScrolling
    std::uint8_t unknown_129[0x03];       // +0x129
    Vec2 total_swipe;                     // +0x12c m_vTotalDisplacementOnCurrentSwipe
    float* swipe_detect;                  // +0x138 m_pSwipeDetectDistance
    std::uint32_t* dont_scroll_until_swipe;  // +0x140
    std::uint32_t* eat_all_input;         // +0x148 m_pEatAllInput
    std::uint8_t dragging_by_content;     // +0x150 m_bDraggingByContentEnabled
    std::uint8_t unknown_151[0x07];       // +0x151
};
static_assert(offsetof(ScrollComponent, last_touch) == 0xd0);
static_assert(offsetof(ScrollComponent, scroll_style) == 0xe0);
static_assert(offsetof(ScrollComponent, displacement) == 0xe8);
static_assert(offsetof(ScrollComponent, friction) == 0xf0);
static_assert(offsetof(ScrollComponent, power_mod) == 0x100);
static_assert(offsetof(ScrollComponent, active_finger) == 0x118);
static_assert(offsetof(ScrollComponent, enforce_finger) == 0x120);
static_assert(offsetof(ScrollComponent, is_scrolling) == 0x128);
static_assert(offsetof(ScrollComponent, total_swipe) == 0x12c);
static_assert(offsetof(ScrollComponent, swipe_detect) == 0x138);
static_assert(offsetof(ScrollComponent, dont_scroll_until_swipe) == 0x140);
static_assert(offsetof(ScrollComponent, eat_all_input) == 0x148);
static_assert(offsetof(ScrollComponent, dragging_by_content) == 0x150);
static_assert(sizeof(ScrollComponent) == 0x158);

// layout: OverlayRenderComponent.
struct OverlayRenderComponent {
    ComponentHead head;                   // +0x00
    Vec2* pos;                            // +0x98
    Vec2* size;                           // +0xa0
    Vec2* scale;                          // +0xa8
    std::uint32_t* color;                 // +0xb0
    std::uint32_t* color_mod;             // +0xb8
    float* alpha;                         // +0xc0
    SurfaceAnim* tex;                     // +0xc8
    void* file_name;                      // +0xd0
    std::uint32_t* frame_x;               // +0xd8
    std::uint32_t* frame_y;               // +0xe0
    float* rotation;                      // +0xe8
    Vec2* rotation_center;                // +0xf0
    std::uint8_t delete_surface;          // +0xf8
    std::uint8_t unknown_f9[0x07];        // +0xf9
    std::uint32_t* visible;               // +0x100
    std::uint32_t* flip_x;                // +0x108
    std::uint32_t* flip_y;                // +0x110
    Rectf* border_padding;                // +0x118
};
static_assert(offsetof(OverlayRenderComponent, pos) == 0x98);
static_assert(offsetof(OverlayRenderComponent, size) == 0xa0);
static_assert(offsetof(OverlayRenderComponent, scale) == 0xa8);
static_assert(offsetof(OverlayRenderComponent, color) == 0xb0);
static_assert(offsetof(OverlayRenderComponent, color_mod) == 0xb8);
static_assert(offsetof(OverlayRenderComponent, alpha) == 0xc0);
static_assert(offsetof(OverlayRenderComponent, tex) == 0xc8);
static_assert(offsetof(OverlayRenderComponent, frame_x) == 0xd8);
static_assert(offsetof(OverlayRenderComponent, frame_y) == 0xe0);
static_assert(offsetof(OverlayRenderComponent, rotation) == 0xe8);
static_assert(offsetof(OverlayRenderComponent, rotation_center) == 0xf0);
static_assert(offsetof(OverlayRenderComponent, visible) == 0x100);
static_assert(offsetof(OverlayRenderComponent, flip_x) == 0x108);
static_assert(offsetof(OverlayRenderComponent, flip_y) == 0x110);
static_assert(offsetof(OverlayRenderComponent, border_padding) == 0x118);

// layout: RectRenderComponent (operator delete size 0xf8).
struct RectRenderComponent {
    ComponentHead head;                   // +0x00
    Vec2* pos;                            // +0x98
    Vec2* size;                           // +0xa0
    Vec2* scale;                          // +0xa8
    std::uint32_t* color;                 // +0xb0
    std::uint32_t* color_mod;             // +0xb8
    std::uint32_t* border_color;          // +0xc0
    float* alpha;                         // +0xc8
    std::uint32_t* alignment;             // +0xd0
    float* rotation;                      // +0xd8
    std::uint32_t* visual_style;          // +0xe0 (1 STYLE_3D, 2 STYLE_BORDER_ONLY)
    void* bmp_border_file_name;           // +0xe8
    SurfaceAnim* surf;                    // +0xf0
};
static_assert(offsetof(RectRenderComponent, pos) == 0x98);
static_assert(offsetof(RectRenderComponent, size) == 0xa0);
static_assert(offsetof(RectRenderComponent, color) == 0xb0);
static_assert(offsetof(RectRenderComponent, color_mod) == 0xb8);
static_assert(offsetof(RectRenderComponent, border_color) == 0xc0);
static_assert(offsetof(RectRenderComponent, alpha) == 0xc8);
static_assert(offsetof(RectRenderComponent, rotation) == 0xd8);
static_assert(offsetof(RectRenderComponent, visual_style) == 0xe0);
static_assert(offsetof(RectRenderComponent, surf) == 0xf0);
static_assert(sizeof(RectRenderComponent) == 0xf8);

// layout: RenderScissorComponent (operator delete size 0xd0).
struct RenderScissorComponent {
    ComponentHead head;                   // +0x00
    Vec2* size;                           // +0x98
    Vec2* pos;                            // +0xa0
    std::uint32_t* alignment;             // +0xa8
    std::uint32_t* scissor_mode;          // +0xb0
    Vec2 old_scissor_pos;                 // +0xb8
    Vec2 old_scissor_size;                // +0xc0
    std::uint8_t old_scissor_enabled;     // +0xc8
    std::uint8_t unknown_c9[0x07];        // +0xc9
};
static_assert(offsetof(RenderScissorComponent, size) == 0x98);
static_assert(offsetof(RenderScissorComponent, pos) == 0xa0);
static_assert(offsetof(RenderScissorComponent, old_scissor_pos) == 0xb8);
static_assert(offsetof(RenderScissorComponent, old_scissor_size) == 0xc0);
static_assert(offsetof(RenderScissorComponent, old_scissor_enabled) == 0xc8);
static_assert(sizeof(RenderScissorComponent) == 0xd0);

// layout: ScrollBarRenderComponent (operator delete size 0x100).
struct ScrollBarRenderComponent {
    ComponentHead head;                   // +0x00
    Vec2* pos;                            // +0x98
    Vec2* size;                           // +0xa0
    Vec2* scale;                          // +0xa8
    float* alpha;                         // +0xb0
    Rectf* bounds;                        // +0xb8
    std::uint32_t* color;                 // +0xc0
    std::uint32_t* color_mod;             // +0xc8
    Vec2* progress;                       // +0xd0
    SurfaceAnim* surf;                    // +0xd8
    void* file_name;                      // +0xe0
    std::uint8_t using_scroll_component;  // +0xe8
    std::uint8_t capsule_dragging;        // +0xe9
    std::uint8_t unknown_ea[0x02];        // +0xea
    float drag_start_mouse_y;             // +0xec
    float drag_start_progress_y;          // +0xf0
    std::uint8_t unknown_f4[0x04];        // +0xf4
    ScrollComponent* scroll_comp;         // +0xf8
};
static_assert(offsetof(ScrollBarRenderComponent, alpha) == 0xb0);
static_assert(offsetof(ScrollBarRenderComponent, bounds) == 0xb8);
static_assert(offsetof(ScrollBarRenderComponent, color) == 0xc0);
static_assert(offsetof(ScrollBarRenderComponent, color_mod) == 0xc8);
static_assert(offsetof(ScrollBarRenderComponent, progress) == 0xd0);
static_assert(offsetof(ScrollBarRenderComponent, surf) == 0xd8);
static_assert(offsetof(ScrollBarRenderComponent, using_scroll_component) == 0xe8);
static_assert(offsetof(ScrollBarRenderComponent, capsule_dragging) == 0xe9);
static_assert(offsetof(ScrollBarRenderComponent, drag_start_mouse_y) == 0xec);
static_assert(offsetof(ScrollBarRenderComponent, drag_start_progress_y) == 0xf0);
static_assert(offsetof(ScrollBarRenderComponent, scroll_comp) == 0xf8);
static_assert(sizeof(ScrollBarRenderComponent) == 0x100);

// layout: SelectButtonWithCustomInputComponent (operator delete size 0xb0).
struct SelectButtonWithCustomInputComponent {
    ComponentHead head;                   // +0x00
    gt::inventory::CxxString* keys;       // +0x98 m_pKeys
    std::uint32_t* disabled;              // +0xa0 m_pDisabled
    std::uint32_t* key_code;              // +0xa8 m_pKeyCode
};
static_assert(offsetof(SelectButtonWithCustomInputComponent, keys) == 0x98);
static_assert(offsetof(SelectButtonWithCustomInputComponent, disabled) == 0xa0);
static_assert(offsetof(SelectButtonWithCustomInputComponent, key_code) == 0xa8);
static_assert(sizeof(SelectButtonWithCustomInputComponent) == 0xb0);

}  // namespace proton::b390
