// Batch pr-0396 (index 395): Proton shared/Entity/InputTextRenderComponent.cpp
//
//   0x1406261a0  InputTextRenderComponent::OnAdd(Entity*)
//   0x140627e40  InputTextRenderComponent::OnTruncateTextIfNeededChanged(Variant*)
//   0x1406281b0  InputTextRenderComponent::~InputTextRenderComponent()
//   0x14062a030  InputTextRenderComponent::OnScaleChanged(Variant*)       -> OnTextChanged(NULL)
//   0x14062a040  InputTextRenderComponent::OnVisualStyleChanged(Variant*) -> OnTextChanged(NULL)
//   0x14062a050  InputTextRenderComponent::OnFontChanged(Variant*)        -> OnTextChanged(NULL)
//   0x14062ab00  InputTextRenderComponent::OnTouchStart(VariantList*)
//   0x14062b440  InputTextRenderComponent::OnDisabledChanged(Variant*)
//   0x14062b4a0  InputTextRenderComponent::OnVisibilityChanged(Variant*)
//   0x14062c160  InputTextRenderComponent::OnUpdate(VariantList*)
//
// Translated from the assembly (rebuild-asm chunk 140623a30.asm) with Hex-Rays
// and upstream Proton as hints.  Names come from the bind targets registered in
// OnAdd and the upstream source.  Key-string temporaries the original disposes
// with the out-of-line _M_dispose are released with the equivalent inline test.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_395_types.hpp"

extern "C" {
void sub_1405ed160(void* self);                         // EntityComponent::~EntityComponent
void sub_140305160(const char* fmt, ...);               // LogMsg
void sub_140627e00(proton::b395::Variant* v, const proton::b395::RawStr* s);  // Variant::Set(const string&)
void sub_1406297d0(void* self, proton::b395::Variant* v);   // InputTextRenderComponent::OnTextChanged
void sub_14062a060(void* self, void* vlist);            // InputTextRenderComponent::ActivateKeyboard
void sub_14062abe0(void* self, void* vlist);            // InputTextRenderComponent::CloseKeyboard
void sub_140123ac0(void* vlist, proton::b395::Variant* a, proton::b395::Variant* b);  // VariantList(Variant, Variant)
}

namespace proton {

using namespace proton::b395;

namespace {

// GetFunction(name)->sig_function.connect(1, bind(cb, this, _1)) with the
// slot built by 0x140620c30.
void ConnectFunction396c(std::uint8_t* self, void* db, const char* name, void* cb, bool use_72d0) {
    KeyStr key(name);
    std::uint8_t* fobj = sub_1405cff00(db, &key.s);
    BindMF b{cb, 0, self};
    alignas(16) std::uint8_t slot[0x48];
    sub_140620c30(slot, &b);
    SlotGuard sg{slot, &sub_1400040b0};
    std::int32_t group = 1;
    Conn c;
    if (use_72d0) {
        sub_1400972d0(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
    } else {
        sub_140097750(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
    }
    ConnRelease(&c);
}

// GetVar(name)->GetSigOnChanged()->connect(1, bind(cb, this, _1)) with the
// slot built by 0x140620dc0.
void ConnectVarChanged396c(std::uint8_t* self, void* db, const char* name, void* cb) {
    KeyStr key(name);
    Variant* var = sub_1405cfad0(db, &key.s);
    std::uint8_t* sig = sub_140623680(var);
    BindMF b{cb, 0, self};
    alignas(16) std::uint8_t slot[0x48];
    sub_140620dc0(slot, &b);
    SlotGuard sg{slot, &sub_1400f9330};
    std::int32_t group = 1;
    Conn c;
    sub_1402ef6a0(&c, GB_FIELD(void*, sig, 0x8), &group, slot);
    ConnRelease(&c);
}

// BaseApp signal connect(1, bind(cb, this, _1)); impl pointer at app+impl_off.
void ConnectAppSignal396c(std::uint8_t* self, std::uint64_t impl_off, void* cb) {
    std::uint8_t* app = sub_140008d50();
    BindMF b{cb, 0, self};
    alignas(16) std::uint8_t slot[0x48];
    sub_140620c30(slot, &b);
    SlotGuard sg{slot, &sub_1400040b0};
    std::int32_t group = 1;
    Conn c;
    sub_1400972d0(&c, GB_FIELD(void*, app, impl_off), &group, slot);
    ConnRelease(&c);
}

inline std::uint8_t* Parent(std::uint8_t* self) { return GB_FIELD(std::uint8_t*, self, 0x38); }

void GetVec2(std::uint8_t* self, void* db, const char* name, std::uint64_t off) {
    KeyStr key(name);
    Variant* v = sub_1405cfad0(db, &key.s);
    EnsureVec2(v);
    GB_FIELD(void*, self, off) = v->var;
}
void Get32(std::uint8_t* self, void* db, const char* name, std::int32_t type, std::uint64_t off) {
    KeyStr key(name);
    Variant* v = sub_1405cfad0(db, &key.s);
    Ensure32(v, type);
    GB_FIELD(void*, self, off) = v->var;
}
void GetVec2Def(std::uint8_t* self, void* db, const char* name, std::uint64_t defv, std::uint64_t off) {
    VarTemp d(3);
    GB_FIELD(std::uint64_t, d.v.var, 0) = defv;
    KeyStr key(name);
    Variant* v = sub_1405cf700(db, &key.s, &d.v);
    EnsureVec2(v);
    GB_FIELD(void*, self, off) = v->var;
}
void Get32Def(std::uint8_t* self, void* db, const char* name, std::int32_t type, std::uint32_t defv,
              std::uint64_t off) {
    VarTemp d(type);
    GB_FIELD(std::uint32_t, d.v.var, 0) = defv;
    KeyStr key(name);
    Variant* v = sub_1405cf700(db, &key.s, &d.v);
    Ensure32(v, type);
    GB_FIELD(void*, self, off) = v->var;
}

}  // namespace

// 0x1406261a0: InputTextRenderComponent::OnAdd(Entity* pEnt)
void InputTextRenderComponent_OnAdd(std::uint8_t* self, std::uint8_t* pEnt) {
    GB_FIELD(std::uint8_t*, self, 0x38) = pEnt;
    sub_14062da20(pEnt);
    std::uint8_t* db = self + 0x40;
    GetVec2(self, Parent(self) + 0x78, "pos2d", 0x98);
    GetVec2(self, Parent(self) + 0x78, "size2d", 0xa8);
    GetVec2Def(self, Parent(self) + 0x78, "scale2d", 0x3f8000003f800000ull, 0xe0);
    Get32(self, Parent(self) + 0x78, "alignment", 5, 0xe8);
    Get32Def(self, Parent(self) + 0x78, "color", 5, 0xffffffffu, 0xb8);
    Get32Def(self, Parent(self) + 0x78, "colorMod", 5, 0xffffffffu, 0xc0);
    Get32Def(self, Parent(self) + 0x78, "alpha", 1, 0x3f800000u, 0xc8);
    ConnectFunction396c(self, Parent(self) + 0x78, "OnTouchEnd", GB_GP(void, 0x14061f680), false);
    ConnectFunction396c(self, Parent(self) + 0x78, "OnTouchStart", GB_GP(void, 0x14062ab00), false);
    ConnectFunction396c(self, Parent(self) + 0x78, "OnInput", GB_GP(void, 0x14062b500), false);
    ConnectFunction396c(self, Parent(self) + 0x78, "OnLosingNativeGUIFocus", GB_GP(void, 0x140629110),
                        false);
    ConnectFunction396c(self, db, "ActivateKeyboard", GB_GP(void, 0x14062a060), false);
    ConnectFunction396c(self, db, "CloseKeyboard", GB_GP(void, 0x14062abe0), false);
    Get32Def(self, Parent(self) + 0x78, "visible", 5, 1, 0x138);
    Get32Def(self, db, "getFocusOnEnter", 5, 0, 0x140);
    ConnectVarChanged396c(self, Parent(self) + 0x78, "visible", GB_GP(void, 0x14062b4a0));
    Get32(self, db, "hasFocus", 5, 0x108);
    Get32Def(self, db, "disabled", 5, 0, 0x120);
    ConnectVarChanged396c(self, db, "disabled", GB_GP(void, 0x14062b440));
    Get32Def(self, db, "visualStyle", 5, 0, 0xf8);
    ConnectVarChanged396c(self, db, "visualStyle", GB_GP(void, 0x14062a040));
    GetVec2(self, db, "textSize2d", 0xb0);
    GetVec2Def(self, db, "textOffsetPos2d", 0x4040000040400000ull, 0xa0);  // (3.0f, 3.0f)
    Get32Def(self, db, "cursorColor", 5, 0x89b5d1ffu, 0x100);
    Get32Def(self, db, "inputLengthMax", 5, 10, 0x110);
    Get32Def(self, db, "borderColor", 5, 0xffffffffu, 0x118);
    Get32Def(self, db, "inputType", 5, 0, 0x128);
    Get32Def(self, db, "filtering", 5, 0, 0x130);
    Get32Def(self, db, "truncateTextIfNeeded", 5, 0, 0x148);
    ConnectVarChanged396c(self, db, "truncateTextIfNeeded", GB_GP(void, 0x140627e40));
    {
        KeyStr key("text");
        Variant* v = sub_1405cfad0(db, &key.s);
        GB_FIELD(void*, self, 0xd0) = &v->str;
    }
    ConnectVarChanged396c(self, db, "text", GB_GP(void, 0x1406297d0));
    {
        KeyStr key("placeHolderText");
        Variant* v = sub_1405cfad0(db, &key.s);
        GB_FIELD(void*, self, 0xd8) = &v->str;
    }
    Get32Def(self, db, "font", 5, 0, 0xf0);
    ConnectVarChanged396c(self, db, "font", GB_GP(void, 0x14062a050));
    ConnectVarChanged396c(self, Parent(self) + 0x78, "scale2d", GB_GP(void, 0x14062a030));
    ConnectFunction396c(self, Parent(self) + 0x78, "OnRender", GB_GP(void, 0x140621850), true);
    ConnectFunction396c(self, Parent(self) + 0x78, "OnUpdate", GB_GP(void, 0x14062c160), true);
    ConnectAppSignal396c(self, 0xb8, GB_GP(void, 0x140620b50));  // OnEnterForeground
    ConnectAppSignal396c(self, 0xa0, GB_GP(void, 0x1406232e0));  // OnEnterBackground
}

// 0x140627e40: InputTextRenderComponent::OnTruncateTextIfNeededChanged(Variant*)
void InputTextRenderComponent_OnTruncateTextIfNeededChanged(std::uint8_t* self, Variant* v) {
    Ensure32(v, 5);
    if (GB_FIELD(std::uint32_t, v->var, 0) == 0) return;
    KeyStr key("text", 4);
    Variant* t = sub_1405cfad0(self + 0x40, &key.s);
    sub_140627e00(t, GB_FIELD(RawStr*, self, 0xd0));
}

// 0x1406281b0: InputTextRenderComponent::~InputTextRenderComponent()
void InputTextRenderComponent_Dtor(std::uint8_t* self) {
    GB_FIELD(char*, self, 0x0) = GB_G(char*, 0x140d07f30) + 0x10;
    void* focus = *GB_G(void**, 0x140d09970);   // entity with native UI focus
    if (GB_FIELD(void*, self, 0x38) == focus) {
        KeyStr key("CloseKeyboard", 13);
        std::uint8_t* fobj = sub_1405cff00(self + 0x40, &key.s);
        sub_14008d190(GB_FIELD(void*, fobj, 0x18), nullptr);
    } else if (*GB_G(std::uint8_t*, 0x140d099c0) != 0) {
        sub_140305160(GB_GP(const char, 0x140c91948));
        // "Keyboard is active, but proton isn't closing it because it doesn't
        //  look like this InputTextRenderComponent has focus."
    }
    DisposeStr(reinterpret_cast<RawStr*>(self + 0x150));
    sub_1405ed160(self);
}

// 0x14062a030 / 0x14062a040 / 0x14062a050
void InputTextRenderComponent_OnScaleChanged(void* self, Variant*) { sub_1406297d0(self, nullptr); }
void InputTextRenderComponent_OnVisualStyleChanged(void* self, Variant*) { sub_1406297d0(self, nullptr); }
void InputTextRenderComponent_OnFontChanged(void* self, Variant*) { sub_1406297d0(self, nullptr); }

// 0x14062ab00: InputTextRenderComponent::OnTouchStart(VariantList* pVList)
void InputTextRenderComponent_OnTouchStart(std::uint8_t* self, Variant* vlist) {
    if (*GB_FIELD(std::uint32_t*, self, 0x138) == 0) return;   // *m_pVisible
    std::uint8_t* app = sub_140008d50();
    Variant* v2 = &vlist[2];
    Ensure32(v2, 5);
    std::int64_t idx = GB_FIELD(std::int32_t, v2->var, 0);
    std::uint8_t* touch;
    if (static_cast<std::int32_t>(idx) > 11) {
        touch = GB_FIELD(std::uint8_t*, app, 0x9b8) + 0x1b8;
    } else {
        touch = GB_FIELD(std::uint8_t*, app, 0x9b8) + idx * 40;
    }
    if (touch[0] != 0) return;                                   // already handled
    touch[0] = 1;
    GB_FIELD(void*, touch, 0x18) = GB_FIELD(void*, self, 0x38);  // handled by our entity
    if (*GB_FIELD(std::uint32_t*, self, 0x120) == 0) {           // *m_pDisabled
        sub_14062a060(self, nullptr);                             // ActivateKeyboard(NULL)
    }
}

// 0x14062b440: InputTextRenderComponent::OnDisabledChanged(Variant*)
void InputTextRenderComponent_OnDisabledChanged(void* self, Variant* v) {
    Ensure32(v, 5);
    if (GB_FIELD(std::uint32_t, v->var, 0) == 1) sub_14062abe0(self, nullptr);
}

// 0x14062b4a0: InputTextRenderComponent::OnVisibilityChanged(Variant*)
void InputTextRenderComponent_OnVisibilityChanged(void* self, Variant* v) {
    Ensure32(v, 5);
    if (GB_FIELD(std::uint32_t, v->var, 0) == 0) sub_14062abe0(self, nullptr);
}

namespace {
struct StrCopy396 {
    RawStr s;
    StrCopy396(const char* p, std::uint64_t n) {
        s.p = s.buf;
        sub_1400883a0(&s, p, n);
    }
    ~StrCopy396() { DisposeStr(&s); }
    StrCopy396(const StrCopy396&) = delete;
    StrCopy396& operator=(const StrCopy396&) = delete;
};

// VariantList as built by 0x140123ac0 (eight Variants, 0x240 bytes); the
// original destroys the elements back to front.
struct VList396 {
    alignas(16) std::uint8_t raw[0x240];
    ~VList396() {
        Variant* p = reinterpret_cast<Variant*>(raw + 0x240);
        do {
            --p;
            sub_140622750(p);
        } while (p != reinterpret_cast<Variant*>(raw));
    }
};

// GetFunction("OnChar")->sig_function(&VariantList(Variant(this), Variant(uint32 c)))
void SendOnChar(std::uint8_t* self, std::uint32_t c) {
    VList396 vl;
    {
        VarTemp v2(5);
        GB_FIELD(std::uint32_t, v2.v.var, 0) = c;
        VarTemp v1(7);
        v1.v.pvoid = self;
        sub_140123ac0(vl.raw, &v1.v, &v2.v);
    }
    KeyStr key("OnChar");
    std::uint8_t* fobj = sub_1405cff00(self + 0x40, &key.s);
    sub_14008d190(GB_FIELD(void*, fobj, 0x18), vl.raw);
}
}  // namespace

// 0x14062c160: InputTextRenderComponent::OnUpdate(VariantList*)
void InputTextRenderComponent_OnUpdate(std::uint8_t* self, void* /*pVList*/) {
    if (*GB_FIELD(std::uint32_t*, self, 0x108) == 0) return;   // *m_pHasFocus
    // copy of the platform's last keyboard string (std::string at 0x140df0c80)
    StrCopy396 input(GB_G(char*, 0x140df0c80), GB_G(std::uint64_t, 0x140df0c88));
    RawStr* text = GB_FIELD(RawStr*, self, 0xd0);   // m_pText
    std::uint64_t n = input.s.n;
    std::uint64_t tn = text->n;
    bool setText;
    if (tn == n) {
        setText = !(tn == 0 || std::memcmp(text->p, input.s.p, tn) == 0);
    } else {
        if (tn >= n) {
            SendOnChar(self, 8);   // backspace
        } else {
            std::int32_t ch = static_cast<signed char>(input.s.p[n - 1]);
            SendOnChar(self, static_cast<std::uint32_t>(ch));
        }
        setText = true;
    }
    if (setText) {
        KeyStr key("text");
        Variant* v = sub_1405cfad0(self + 0x40, &key.s);
        sub_140627e00(v, &input.s);
    }
    if (*GB_G(std::uint8_t*, 0x140d099c0) == 0) {
        {
            KeyStr key("hasFocus");
            Variant* v = sub_1405cfad0(self + 0x40, &key.s);
            void* sig = v->sig_on_changed;
            v->type = 5;
            GB_FIELD(std::uint32_t, v->var, 0) = 0;
            if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
        }
        {
            KeyStr key("CloseKeyboard");
            std::uint8_t* fobj = sub_1405cff00(self + 0x40, &key.s);
            sub_14008d190(GB_FIELD(void*, fobj, 0x18), nullptr);
        }
    }
}

}  // namespace proton

GB_HOOK(0x14062c160, proton::InputTextRenderComponent_OnUpdate)
GB_HOOK(0x1406261a0, proton::InputTextRenderComponent_OnAdd)
GB_HOOK(0x140627e40, proton::InputTextRenderComponent_OnTruncateTextIfNeededChanged)
GB_HOOK(0x1406281b0, proton::InputTextRenderComponent_Dtor)
GB_HOOK(0x14062a030, proton::InputTextRenderComponent_OnScaleChanged)
GB_HOOK(0x14062a040, proton::InputTextRenderComponent_OnVisualStyleChanged)
GB_HOOK(0x14062a050, proton::InputTextRenderComponent_OnFontChanged)
GB_HOOK(0x14062ab00, proton::InputTextRenderComponent_OnTouchStart)
GB_HOOK(0x14062b440, proton::InputTextRenderComponent_OnDisabledChanged)
GB_HOOK(0x14062b4a0, proton::InputTextRenderComponent_OnVisibilityChanged)
