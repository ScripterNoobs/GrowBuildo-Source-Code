// Batch 382 (pr-0383) pending types: Proton Entity components
// (ArcadeInputComponent, Button2DComponent, BlinkComponent) and EntityUtils
// helpers at 0x1405f9b00..0x1405ff270.  Layouts observed in the assembly.
#pragma once
#include <cstddef>
#include <cstdint>

extern "C" {
void sub_140622750(void* variant);   // Variant::~Variant
}

namespace proton::b382 {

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

// Proton Variant (stride 0x48).  Types used here: 1 float, 3 vector2,
// 4 vector3, 5 uint32, 6 entity.
struct Variant {
    std::int32_t type;               // +0x00 m_type
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawStr str;                      // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (boost::signals2::signal*)
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// Stack VariantList (8 Variants, 0x240 bytes).  The constructor does exactly
// what the inlined Variant() constructors do (type = 0, empty string, no
// signal); the destructor runs ~Variant from the last element to the first,
// on the normal path and on unwind (original landing pads do the same).
struct VList {
    Variant v[8];
    VList() {
        for (int i = 0; i < 8; ++i) {
            v[i].type = 0;
            v[i].str.p = v[i].str.buf;
            v[i].str.n = 0;
            v[i].str.buf[0] = 0;
            v[i].sig_on_changed = nullptr;
        }
    }
    ~VList() {
        for (int i = 7; i >= 0; --i) sub_140622750(&v[i]);
    }
    VList(const VList&) = delete;
    VList& operator=(const VList&) = delete;
};
static_assert(sizeof(VList) == 0x240);

// MoveButtonState (stride 12 inside ArcadeInputComponent::m_buttons).
struct MoveButtonState {
    std::uint8_t is_down;        // +0x00 m_bIsDown
    std::uint8_t pad_01[3];
    std::uint32_t release_timer; // +0x04 m_releaseTimer
    std::uint32_t key_type;      // +0x08 m_keyType
};
static_assert(offsetof(MoveButtonState, release_timer) == 0x04);
static_assert(offsetof(MoveButtonState, key_type) == 0x08);
static_assert(sizeof(MoveButtonState) == 12);

// ArcadeKeyBind (value of a std::list node, node+0x10; node size 0x40).
struct ArcadeKeyBind {
    RawStr name;                         // +0x00 m_name
    std::uint32_t input_keycode;         // +0x20 m_inputkeycode
    std::uint32_t output_keycode;        // +0x24 m_outputkeycode
    std::uint8_t output_as_normal_key;   // +0x28 m_bOutputAsNormalKeyToo
    std::uint8_t pad_29[3];
    std::uint32_t key_modifiers_required;  // +0x2c m_keyModifiersRequired
};
static_assert(offsetof(ArcadeKeyBind, input_keycode) == 0x20);
static_assert(offsetof(ArcadeKeyBind, output_keycode) == 0x24);
static_assert(offsetof(ArcadeKeyBind, output_as_normal_key) == 0x28);
static_assert(offsetof(ArcadeKeyBind, key_modifiers_required) == 0x2c);

struct BindNode {
    BindNode* next;       // +0x00
    BindNode* prev;       // +0x08
    ArcadeKeyBind value;  // +0x10
};
static_assert(offsetof(BindNode, value) == 0x10);
static_assert(sizeof(BindNode) == 0x40);

// ArcadeInputComponent fields used here (EntityComponent base before +0xa0).
struct ArcadeInputComponent {
    std::uint8_t unknown_000[0xa0];
    MoveButtonState buttons[4];       // +0xa0 m_buttons (left, right, up, down)
    BindNode* bindings_next;          // +0xd0 m_bindings (list header next)
    BindNode* bindings_prev;          // +0xd8
    std::uint64_t bindings_size;      // +0xe0
    std::uint32_t* trackball_mode;    // +0xe8 m_pTrackballMode
    float trackball[2];               // +0xf0 m_trackball
    void* custom_signal;              // +0xf8 m_customSignal
};
static_assert(offsetof(ArcadeInputComponent, buttons) == 0xa0);
static_assert(offsetof(ArcadeInputComponent, bindings_next) == 0xd0);
static_assert(offsetof(ArcadeInputComponent, bindings_size) == 0xe0);
static_assert(offsetof(ArcadeInputComponent, trackball_mode) == 0xe8);
static_assert(offsetof(ArcadeInputComponent, trackball) == 0xf0);
static_assert(offsetof(ArcadeInputComponent, custom_signal) == 0xf8);

}  // namespace proton::b382
