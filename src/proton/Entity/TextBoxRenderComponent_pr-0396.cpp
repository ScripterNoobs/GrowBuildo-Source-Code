// Batch pr-0396 (index 395): Proton shared/Entity/TextBoxRenderComponent.cpp
//
//   0x140624c00  TextBoxRenderComponent::OnAdd(Entity*)
//   0x1406280c0  TextBoxRenderComponent::TextBoxRenderComponent()
//   0x14062cf30  TextBoxRenderComponent::OnRender(VariantList*)
//
// Translated from the assembly (rebuild-asm chunk 140623a30.asm, lines
// 973..2096, 3661..3713, 10014..) with Hex-Rays (28/4/3 warnings) and upstream
// Proton as hints.  In OnAdd the original inlines slot::track for the
// Variant-signal slots (weak count bumped with a locked add, tracked variant
// pushed with 0x140088600 and destroyed with 0x140088570) but calls the
// out-of-line slot::track (0x140001b10) for the OnRender slot; both are kept.
// The scale2d/OnRender lookups use the pEnt argument (r12), not m_parent.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_395_types.hpp"

extern "C" {
void sub_1405eb320(void* self);       // EntityComponent::EntityComponent
void sub_1405ed160(void* self);       // EntityComponent::~EntityComponent
void sub_140252540(void* member);     // member init at +0xf8
void sub_14023a6f0(void* member);     // member dtor at +0xf8
void sub_14062c640(void* self, const float* pos);  // TextBoxRenderComponent::RenderAsNormal
void sub_140620f50(void* self, const float* pos);  // TextBoxRenderComponent::RenderAs (style 1)
}

namespace proton {

using namespace proton::b395;

namespace {

// GetVar(name)->GetSigOnChanged()->connect(1, bind(cb, this, _1)) with the
// inlined slot::track.
void ConnectVarChanged396b(std::uint8_t* self, void* db, const char* name, void* cb) {
    KeyStr key(name);
    Variant* var = sub_1405cfad0(db, &key.s);
    std::uint8_t* sig = sub_140623680(var);
    alignas(16) std::uint8_t slot[0x40];
    BuildBoundSlot(slot, self, cb, reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c92080)),
                   &sub_14010e220);
    SlotGuard sg{slot, &sub_1400f9330};
    TrackInline(slot, self + 0x8);
    std::int32_t group = 1;
    Conn c;
    sub_1402ef6a0(&c, GB_FIELD(void*, sig, 0x8), &group, slot);
    ConnRelease(&c);
}

}  // namespace

// 0x140624c00: TextBoxRenderComponent::OnAdd(Entity* pEnt)
void TextBoxRenderComponent_OnAdd(std::uint8_t* self, std::uint8_t* pEnt) {
    GB_FIELD(std::uint8_t*, self, 0x38) = pEnt;
    sub_14062da20(pEnt);
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("pos2d");
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0x98) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(3);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0x4348000043960000ull;  // (300.0f, 200.0f)
        KeyStr key("size2d");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0xa0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(3);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0;
        KeyStr key("enclosedSize2d");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0xa8) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(3);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0x3f8000003f800000ull;  // (1.0f, 1.0f)
        KeyStr key("scale2d");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0xd0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("alignment");
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xd8) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        KeyStr key("color");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xb0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        KeyStr key("colorMod");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xb8) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x3f800000u;  // 1.0f
        KeyStr key("alpha");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 1);
        GB_FIELD(void*, self, 0xc0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        std::uint8_t paused = GB_FIELD(std::uint8_t, sub_140008d50(), 0x1e4);
        VarTemp d(5);
        // GetBaseApp()->GetActiveTimingSystem()
        GB_FIELD(std::uint32_t, d.v.var, 0) = static_cast<std::uint8_t>(paused ^ 1);
        KeyStr key("timingSystem");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0x158) = v->var;
    }
    std::uint8_t* db = self + 0x40;
    {
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x3f800000u;  // 1.0f
        KeyStr key("fontScale");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 1);
        GB_FIELD(void*, self, 0x148) = v->var;
    }
    {
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x41f00000u;  // 30.0f
        KeyStr key("effectPower");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 1);
        GB_FIELD(void*, self, 0xf0) = v->var;
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("style");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xe8) = v->var;
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("textAlignment");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0x168) = v->var;
    }
    ConnectVarChanged396b(self, db, "textAlignment", GB_GP(void, 0x14061f630));  // OnTextAlignmentChanged
    {
        KeyStr key("text");
        Variant* v = sub_1405cfad0(db, &key.s);
        GB_FIELD(void*, self, 0xc8) = &v->str;
    }
    ConnectVarChanged396b(self, db, "text", GB_GP(void, 0x140622a30));           // OnTextChanged
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("font");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xe0) = v->var;
    }
    ConnectVarChanged396b(self, db, "font", GB_GP(void, 0x1406232d0));           // OnFontChanged
    std::uint8_t* entDb = pEnt + 0x78;
    ConnectVarChanged396b(self, entDb, "scale2d", GB_GP(void, 0x1406232c0));     // OnScaleChanged
    {
        KeyStr key("OnRender");
        std::uint8_t* fobj = sub_1405cff00(entDb, &key.s);
        alignas(16) std::uint8_t slot[0x40];
        BuildBoundSlot(slot, self, GB_GP(void, 0x14062cf30),                     // OnRender
                       reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c92090)), &sub_1400ab140);
        SlotGuard sg{slot, &sub_1400040b0};
        sub_140001b10(slot, self + 0x8);
        std::int32_t group = 1;
        Conn c;
        sub_1400972d0(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
        ConnRelease(&c);
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("shadowColor");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0x170) = v->var;
    }
}

namespace {
struct CtorUnwind396 {
    std::uint8_t* self;
    bool member_live;
    bool armed;
    ~CtorUnwind396() {
        if (!armed) return;
        if (member_live) sub_14023a6f0(self + 0xf8);
        sub_1405ed160(self);
    }
};
}  // namespace

// 0x1406280c0: TextBoxRenderComponent::TextBoxRenderComponent()
void TextBoxRenderComponent_Ctor(std::uint8_t* self) {
    sub_1405eb320(self);
    CtorUnwind396 g{self, false, true};
    GB_FIELD(std::uint64_t, self, 0xf8) = 0;
    GB_FIELD(char*, self, 0x0) = GB_GP(char, 0x140c920b0);
    GB_FIELD(std::uint64_t, self, 0x100) = 0;
    std::memset(self + 0x108, 0, 0x40);
    sub_140252540(self + 0xf8);
    g.member_live = true;
    {
        KeyStr name("TextBoxRender", 13);
        sub_140ad2440(reinterpret_cast<RawStr*>(self + 0x18), &name.s);  // SetName
    }
    g.armed = false;
}

// 0x14062cf30: TextBoxRenderComponent::OnRender(VariantList* pVList)
void TextBoxRenderComponent_OnRender(std::uint8_t* self, Variant* vlist) {
    float alpha = *GB_FIELD(float*, self, 0xc0);
    if (!(alpha <= 0.0f)) {   // comiss 0, alpha; jnc -> skip (NaN proceeds)
        const float* pos = GB_FIELD(float*, self, 0x98);
        Variant* v0 = &vlist[0];
        EnsureVec2(v0);
        float px = pos[0];
        float py = pos[1];
        float vx = GB_FIELD(float, v0->var, 0);
        float vy = GB_FIELD(float, v0->var, 4);
        float fin[2];
        fin[0] = px + vx;
        fin[1] = py + vy;
        std::uint32_t style = *GB_FIELD(std::uint32_t*, self, 0xe8);
        if (style == 0) {
            sub_14062c640(self, fin);
        } else if (style == 1) {
            sub_140620f50(self, fin);
        }
    }
}

}  // namespace proton

GB_HOOK(0x140624c00, proton::TextBoxRenderComponent_OnAdd)
GB_HOOK(0x1406280c0, proton::TextBoxRenderComponent_Ctor)
GB_HOOK(0x14062cf30, proton::TextBoxRenderComponent_OnRender)
