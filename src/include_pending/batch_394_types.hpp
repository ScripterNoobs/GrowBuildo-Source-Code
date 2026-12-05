// Batch 394 (pr-0395) pending types: Proton TextRenderComponent /
// TextBoxRenderComponent / InputTextRenderComponent, Variant, VariantList,
// boost::function buffers used by the bound member callbacks.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gt/types_enet.hpp>

namespace proton {

// Proton Variant as laid out in the original (stride 0x48 inside VariantList).
struct VariantRaw394 {
    std::int32_t type;               // +0x00 eType (0 unused, 1 float, 3 vector2, 5 uint32, 6 entity, 7 component)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    gt::enet::RawString str;         // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (boost::signal*)
};
static_assert(offsetof(VariantRaw394, type) == 0x00);
static_assert(offsetof(VariantRaw394, pvoid) == 0x08);
static_assert(offsetof(VariantRaw394, var) == 0x10);
static_assert(offsetof(VariantRaw394, str) == 0x20);
static_assert(offsetof(VariantRaw394, sig_on_changed) == 0x40);
static_assert(sizeof(VariantRaw394) == 0x48);

// VariantList: C_MAX_VARIANT_LIST_PARMS (7) Variants, 0x1f8 bytes (stack frames).
struct VariantListRaw394 {
    VariantRaw394 v[7];
};
static_assert(sizeof(VariantListRaw394) == 0x1f8);

// rtRectf (left, top, right, bottom).
struct RectfRaw394 {
    float left, top, right, bottom;
};
static_assert(sizeof(RectfRaw394) == 0x10);

// boost::detail::function::function_buffer (3 pointers in this build).
struct FunctionBufferRaw394 {
    void* w[3];
};
static_assert(sizeof(FunctionBufferRaw394) == 0x18);

// boost::function1<...> stored inline: tagged manager-table pointer + buffer.
struct BoostFunctionRaw394 {
    std::uintptr_t vtable; // bit 0 set: trivially copyable/destructible functor
    FunctionBufferRaw394 functor;
};
static_assert(sizeof(BoostFunctionRaw394) == 0x20);

// boost::shared_ptr control block (sp_counted_base).
struct SpCountedRaw394 {
    void** vtbl;            // +0x00
    std::int32_t use_count; // +0x08
    std::int32_t weak_count;// +0x0c
};
static_assert(offsetof(SpCountedRaw394, use_count) == 0x08);
static_assert(offsetof(SpCountedRaw394, weak_count) == 0x0c);

// boost::variant<weak_ptr<void>, signals::detail::bound_object, ...> as used
// by slot<>::slot(): which_ + 16 byte storage.
struct TrackedVariantRaw394 {
    std::int32_t which; // +0x00
    std::uint32_t pad_04;
    void* a;            // +0x08 weak_ptr px / foreign object
    void* b;            // +0x10 weak_ptr pn
};
static_assert(offsetof(TrackedVariantRaw394, a) == 0x08);
static_assert(offsetof(TrackedVariantRaw394, b) == 0x10);

// std::deque<std::string> as embedded in TextBoxRenderComponent (+0xf8).
struct StringDequeRaw394 {
    gt::enet::RawString** map; // +0x00
    std::uint64_t map_size;    // +0x08
    gt::enet::RawString* start_cur;   // +0x10
    gt::enet::RawString* start_first; // +0x18
    gt::enet::RawString* start_last;  // +0x20
    gt::enet::RawString** start_node; // +0x28
    gt::enet::RawString* finish_cur;  // +0x30
    gt::enet::RawString* finish_first;// +0x38
    gt::enet::RawString* finish_last; // +0x40
    gt::enet::RawString** finish_node;// +0x48
};
static_assert(sizeof(StringDequeRaw394) == 0x50);

// Component offsets used (layout: EntityComponent): +0x38 Entity* m_parent,
// +0x40 VariantDB m_sharedDB.  Entity: +0x78 VariantDB.  FunctionObject: +0x18 signal.
//
// TextRenderComponent: +0x98 pos2d, +0xa0 size2d, +0xb8 alpha, +0xc0 std::string* m_pText,
//   +0xc8 float* m_pScale (fontScale), +0xd8 uint32* m_pFontID.
// TextBoxRenderComponent: +0xa0 CL_Vec2f* m_pSize2d, +0xa8 CL_Vec2f* m_pEnclosedSize2d,
//   +0xc8 m_pText, +0xe0 uint32* m_pFontID, +0xf8 deque<string> m_lines,
//   +0x148 float* m_pFontScale, +0x150 uint32 m_typeTimer, +0x158 uint32* m_pTimingSystem,
//   +0x160 m_lastLineRendered, +0x164 m_lastCharRendered.  sizeof 0x178.
// InputTextRenderComponent: +0x98 pos2d, +0xa0 textOffsetPos2d, +0xa8 size2d,
//   +0xb0 textSize2d, +0xb8 color, +0xc0 colorMod, +0xc8 alpha, +0xd8 placeholder text,
//   +0xe0 scale2d, +0xf0 fontID, +0x100 cursorColor, +0x108 hasFocus,
//   +0x118 borderColor, +0x120 disabled, +0x138 visible, +0x150 std::string m_displayText.
//   sizeof 0x170.

}  // namespace proton
