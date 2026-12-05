// Batch pr-0396 (index 395): Proton shared/Entity/TextRenderComponent.cpp
//
//   0x140623a30  TextRenderComponent::OnAdd(Entity*)
//   0x1406280a0  EntityComponent-derived destructor (vtable via 0x140d07ed0)
//
// Translated from the assembly (rebuild-asm chunk 140623a30.asm, lines 5..972,
// 3654..3660) with Hex-Rays (23 warnings) and upstream Proton as hints.
// Temporary key strings, default Variants and signals2 slots are released by
// RAII guards running the same original destructors as the landing pads.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_395_types.hpp"

extern "C" void sub_1405ed160(void* self);  // EntityComponent::~EntityComponent

namespace proton {

using namespace proton::b395;

namespace {

// GetVar(name)->GetSigOnChanged()->connect(1, bind(cb, this, _1)); slot tracked
// via the out-of-line slot::track.
void ConnectVarChanged396a(std::uint8_t* self, void* db, const char* name, void* cb) {
    KeyStr key(name);
    Variant* var = sub_1405cfad0(db, &key.s);
    std::uint8_t* sig = sub_140623680(var);
    alignas(16) std::uint8_t slot[0x40];
    BuildBoundSlot(slot, self, cb, reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c920f0)),
                   &sub_14010e220);
    SlotGuard sg{slot, &sub_1400f9330};
    sub_140001b10(slot, self + 0x8);
    std::int32_t group = 1;
    Conn c;
    sub_1402ef6a0(&c, GB_FIELD(void*, sig, 0x8), &group, slot);
    ConnRelease(&c);
}

}  // namespace

// 0x140623a30: TextRenderComponent::OnAdd(Entity* pEnt)
void TextRenderComponent_OnAdd(std::uint8_t* self, std::uint8_t* parent) {
    GB_FIELD(std::uint8_t*, self, 0x38) = parent;
    sub_14062da20(parent);
    std::uint8_t* db = self + 0x40;
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("pos2d");
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0x98) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("size2d");
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0xa0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(3);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0x3f8000003f800000ull;  // (1.0f, 1.0f)
        KeyStr key("scale2d");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureVec2(v);
        GB_FIELD(void*, self, 0xc8) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("rotation");
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        Ensure32(v, 1);
        GB_FIELD(void*, self, 0xf0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("alignment");
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xd0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        KeyStr key("color");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xa8) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        KeyStr key("colorMod");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xb0) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x3f800000u;  // 1.0f
        KeyStr key("alpha");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 1);
        GB_FIELD(void*, self, 0xb8) = v->var;
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 1;
        KeyStr key("visible");
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xf8) = v->var;
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("disabled");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0x100) = v->var;
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("shadowColor");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0x108) = v->var;
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("backgroundColor");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0x110) = v->var;
    }
    {
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x41000000u;  // 8.0f
        KeyStr key("effectPower");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 1);
        GB_FIELD(void*, self, 0xe8) = v->var;
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("style");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xe0) = v->var;
    }
    {
        KeyStr key("text");
        Variant* v = sub_1405cfad0(db, &key.s);
        GB_FIELD(void*, self, 0xc0) = &v->str;
    }
    ConnectVarChanged396a(self, db, "text", GB_GP(void, 0x1406200d0));   // OnTextChanged
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key("font");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        Ensure32(v, 5);
        GB_FIELD(void*, self, 0xd8) = v->var;
    }
    ConnectVarChanged396a(self, db, "font", GB_GP(void, 0x1406201d0));   // OnFontChanged
    ConnectVarChanged396a(self, GB_FIELD(std::uint8_t*, self, 0x38) + 0x78, "scale2d",
                          GB_GP(void, 0x1406201c0));                       // OnScaleChanged
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x38);
        KeyStr key("OnRender");
        std::uint8_t* fobj = sub_1405cff00(p + 0x78, &key.s);
        alignas(16) std::uint8_t slot[0x40];
        BuildBoundSlot(slot, self, GB_GP(void, 0x140620210),               // OnRender
                       reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c92100)), &sub_1400ab140);
        SlotGuard sg{slot, &sub_1400040b0};
        sub_140001b10(slot, self + 0x8);
        std::int32_t group = 1;
        Conn c;
        sub_1400972d0(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
        ConnRelease(&c);
    }
}

// 0x1406280a0: destructor of an EntityComponent subclass whose vtable is reached
// through the pointer slot 0x140d07ed0 (+0x10).
void EntityComponentSub_Dtor_1406280a0(void* self) {
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d07ed0) + 0x10;
    sub_1405ed160(self);
}

}  // namespace proton

GB_HOOK(0x140623a30, proton::TextRenderComponent_OnAdd)
GB_HOOK(0x1406280a0, proton::EntityComponentSub_Dtor_1406280a0)
