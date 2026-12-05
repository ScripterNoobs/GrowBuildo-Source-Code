// Batch pr-0394 (index 393): Proton TyperComponent::OnAdd and
// UnderlineRenderComponent::OnAdd (shared/Entity/TyperComponent.cpp,
// shared/Entity/UnderlineRenderComponent.cpp).
//   0x14061e760 TyperComponent::OnAdd(Entity*)
//   0x14061ed60 UnderlineRenderComponent::OnAdd(Entity*)
// Translated from rebuild-asm/text/chunks/140617c00.asm (lines 5147..5869).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_393_types.hpp"

using namespace proton::b393;

extern "C" {
void sub_140616c60(TyperComponent* self, void* vlist);            // TyperComponent::OnUpdate
void sub_140615e00(UnderlineRenderComponent* self, void* vlist);  // UnderlineRenderComponent::OnRender
}

namespace proton {

// 0x14061e760: TyperComponent::OnAdd.
void TyperComponent_OnAdd(TyperComponent* self, char* ent) {
    self->h.parent = ent;  // EntityComponent::OnAdd
    void* db = self->h.shared_db;
    {
        Key dots("...", 3);
        VarTemp d(0);
        sub_140627e00(&d.v, &dots.s);  // Variant("...")
        Key key("text", 4);
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        self->text = &v->str;  // GetString()
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 1;  // MODE_REPEAT
        Key key("mode", 4);
        self->mode = GetU32(sub_1405cf700(db, &key.s, &d.v));
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 350;
        Key key("speedMS", 7);
        self->update_speed_ms = GetU32(sub_1405cf700(db, &key.s, &d.v));
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        Key key("paused", 6);
        self->paused = GetU32(sub_1405cf700(db, &key.s, &d.v));
    }
    self->cur_pos = 0;
    char* app = sub_140008d50();
    self->timer = GB_FIELD(std::uint32_t, app, 0x1cc);  // GetBaseApp()->GetTick()
    {
        Key key("OnUpdate", 8);
        void* fo = sub_1405cff00(self->h.parent + 0x78, &key.s);
        ConnectFunction(&self->h, fo, reinterpret_cast<void*>(&sub_140616c60), 0x140c91620, true);
    }
}

// 0x14061ed60: UnderlineRenderComponent::OnAdd.
void UnderlineRenderComponent_OnAdd(UnderlineRenderComponent* self, char* ent) {
    self->h.parent = ent;  // EntityComponent::OnAdd
    {
        Key key("pos2d", 5);
        self->pos2d = GetVec2(sub_1405cfad0(ent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        Key key("size2d", 6);
        self->size2d = GetVec2(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        VarTemp d(3);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0x3f8000003f800000ull;  // (1.0f, 1.0f)
        Key key("scale2d", 7);
        self->scale2d = GetVec2(sub_1405cf700(parent + 0x78, &key.s, &d.v));
    }
    {
        char* parent = self->h.parent;
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;  // MAKE_RGBA(255,255,255,255)
        Key key("color", 5);
        self->color = GetU32(sub_1405cf700(parent + 0x78, &key.s, &d.v));
    }
    {
        char* parent = self->h.parent;
        Key key("alignment", 9);
        self->alignment = GetU32(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        Key key("colorMod", 8);
        self->color_mod = GetU32(sub_1405cf700(parent + 0x78, &key.s, &d.v));
    }
    {
        char* parent = self->h.parent;
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x3f800000u;  // 1.0f
        Key key("alpha", 5);
        self->alpha = GetFloat(sub_1405cf700(parent + 0x78, &key.s, &d.v));
    }
    {
        char* parent = self->h.parent;
        Key key("rotation", 8);
        self->rotation = GetFloat(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        Key key("OnRender", 8);
        void* fo = sub_1405cff00(parent + 0x78, &key.s);
        ConnectFunction(&self->h, fo, reinterpret_cast<void*>(&sub_140615e00), 0x140c91600, false);
    }
}

}  // namespace proton

GB_HOOK(0x14061e760, proton::TyperComponent_OnAdd)
GB_HOOK(0x14061ed60, proton::UnderlineRenderComponent_OnAdd)
