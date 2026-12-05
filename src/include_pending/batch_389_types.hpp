// Batch 389 (pr-0390) pending types: Proton LogDisplayComponent,
// ScrollComponent and OverlayRenderComponent pieces at 0x140609e50..0x14060bdc4.
// Layouts observed in the assembly (rebuild-asm/text/chunks/1405ffef0.asm).
#pragma once
#include <cstddef>
#include <cstdint>

namespace proton::b389 {

// libstdc++ __cxx11 std::string as laid out in the original.
struct RawStr {
    char* p;                 // +0x00
    std::uint64_t n;         // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(RawStr, p) == 0x00);
static_assert(offsetof(RawStr, n) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// Proton Variant (stride 0x48 in a VariantList).  Types used here:
// 1 float, 3 vector2, 5 uint32.
struct Variant {
    std::int32_t type;               // +0x00 m_type
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawStr str;                      // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (impl pointer at +0x8)
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// std::deque<std::string> as used by Console::m_log (32-byte elements,
// 16 per 512-byte node).  Only the fields the code reads are named.
struct ConsoleLog {
    std::uint8_t unknown_00[0x38];
    RawStr* start_cur;     // +0x38
    RawStr* start_first;   // +0x40
    RawStr* start_last;    // +0x48
    RawStr** start_node;   // +0x50
    RawStr* finish_cur;    // +0x58
    RawStr* finish_first;  // +0x60
    RawStr* finish_last;   // +0x68
    RawStr** finish_node;  // +0x70
};
static_assert(offsetof(ConsoleLog, start_cur) == 0x38);
static_assert(offsetof(ConsoleLog, start_first) == 0x40);
static_assert(offsetof(ConsoleLog, start_last) == 0x48);
static_assert(offsetof(ConsoleLog, start_node) == 0x50);
static_assert(offsetof(ConsoleLog, finish_cur) == 0x58);
static_assert(offsetof(ConsoleLog, finish_first) == 0x60);
static_assert(offsetof(ConsoleLog, finish_node) == 0x70);

// Proton LogDisplayComponent (shared/Entity/LogDisplayComponent.h).
struct LogDisplayComponent {
    void* vtable;                       // +0x00
    std::uint8_t trackable[0x30];       // +0x08 boost::signals2::trackable / weak self
    void* parent;                       // +0x38 m_parent (Entity*)
    std::uint8_t shared_db[0x58];       // +0x40 VariantDB (size not proven)
    float* pos2d;                       // +0x98 m_pPos2d
    float* size2d;                      // +0xa0 m_pSize2d
    std::uint32_t* font_id;             // +0xa8 m_pFontID
    float* scale2d;                     // +0xb0 m_pScale2d
    std::uint32_t* color;               // +0xb8 m_pColor
    std::uint32_t* color_mod;           // +0xc0 m_pColorMod
    float* alpha;                       // +0xc8 m_pAlpha
    std::uint32_t* alignment;           // +0xd0 m_pAlignment
    float* rotation;                    // +0xd8 m_pRotation
    float* font_scale;                  // +0xe0 m_pFontScale
    std::uint32_t* enable_scrolling;    // +0xe8 m_pEnableScrolling
    ConsoleLog* active_console;         // +0xf0 m_pActiveConsole
    std::uint8_t unknown_f8[0x10];      // +0xf8
    std::uint8_t is_dragging_look;      // +0x108 m_bIsDraggingLook
    std::uint8_t unknown_109[3];
    float cur_line;                     // +0x10c m_curLine
    std::uint8_t unknown_110[8];
    RawStr* text;                       // +0x118 m_pText
    std::uint8_t unknown_120[8];
    float* friction;                    // +0x128 m_pFriction
    float* max_scroll_speed;            // +0x130 m_pMaxScrollSpeed
    float* power_mod;                   // +0x138 m_pPowerMod
};
static_assert(offsetof(LogDisplayComponent, trackable) == 0x08);
static_assert(offsetof(LogDisplayComponent, parent) == 0x38);
static_assert(offsetof(LogDisplayComponent, shared_db) == 0x40);
static_assert(offsetof(LogDisplayComponent, pos2d) == 0x98);
static_assert(offsetof(LogDisplayComponent, size2d) == 0xa0);
static_assert(offsetof(LogDisplayComponent, font_id) == 0xa8);
static_assert(offsetof(LogDisplayComponent, scale2d) == 0xb0);
static_assert(offsetof(LogDisplayComponent, color) == 0xb8);
static_assert(offsetof(LogDisplayComponent, color_mod) == 0xc0);
static_assert(offsetof(LogDisplayComponent, alpha) == 0xc8);
static_assert(offsetof(LogDisplayComponent, alignment) == 0xd0);
static_assert(offsetof(LogDisplayComponent, rotation) == 0xd8);
static_assert(offsetof(LogDisplayComponent, font_scale) == 0xe0);
static_assert(offsetof(LogDisplayComponent, enable_scrolling) == 0xe8);
static_assert(offsetof(LogDisplayComponent, active_console) == 0xf0);
static_assert(offsetof(LogDisplayComponent, is_dragging_look) == 0x108);
static_assert(offsetof(LogDisplayComponent, cur_line) == 0x10c);
static_assert(offsetof(LogDisplayComponent, text) == 0x118);
static_assert(offsetof(LogDisplayComponent, friction) == 0x128);
static_assert(offsetof(LogDisplayComponent, max_scroll_speed) == 0x130);
static_assert(offsetof(LogDisplayComponent, power_mod) == 0x138);

// Proton ScrollComponent (shared/Entity/ScrollComponent.h), fields used here.
struct ScrollComponent {
    void* vtable;                       // +0x00
    std::uint8_t unknown_08[0x30];
    void* parent;                       // +0x38 m_parent (Entity*)
    std::uint8_t unknown_40[0x98];
    float* bounds_rect;                 // +0xd8 m_pBoundsRect (left, top, right, bottom)
    std::uint8_t unknown_e0[0x28];
    float child_pos_x;                  // +0x108 m_vecChildPos.x
    float child_pos_y;                  // +0x10c m_vecChildPos.y
    Variant* progress_var;              // +0x110 m_progressVar
    std::uint8_t unknown_118[0x38];
    std::uint8_t flag_150;              // +0x150 (tested against a zero displacement)
};
static_assert(offsetof(ScrollComponent, parent) == 0x38);
static_assert(offsetof(ScrollComponent, bounds_rect) == 0xd8);
static_assert(offsetof(ScrollComponent, child_pos_x) == 0x108);
static_assert(offsetof(ScrollComponent, child_pos_y) == 0x10c);
static_assert(offsetof(ScrollComponent, progress_var) == 0x110);
static_assert(offsetof(ScrollComponent, flag_150) == 0x150);

// SurfaceAnim fields written by OverlayRenderComponent::SetupAnim (inlined
// SurfaceAnim::SetupAnim).
struct SurfaceAnimView {
    std::uint8_t unknown_00[0x24];
    std::int32_t original_width;        // +0x24
    std::int32_t original_height;       // +0x28
    std::uint8_t unknown_2c[0x48];
    std::int32_t frames_x;              // +0x74
    std::int32_t frames_y;              // +0x78
    float frame_width;                  // +0x7c
    float frame_height;                 // +0x80
};
static_assert(offsetof(SurfaceAnimView, original_width) == 0x24);
static_assert(offsetof(SurfaceAnimView, original_height) == 0x28);
static_assert(offsetof(SurfaceAnimView, frames_x) == 0x74);
static_assert(offsetof(SurfaceAnimView, frames_y) == 0x78);
static_assert(offsetof(SurfaceAnimView, frame_width) == 0x7c);
static_assert(offsetof(SurfaceAnimView, frame_height) == 0x80);

}  // namespace proton::b389
