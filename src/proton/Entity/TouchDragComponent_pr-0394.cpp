// Batch pr-0394 (index 393): Proton TouchDragComponent (shared/Entity/TouchDragComponent.cpp)
//   0x140617c00 TouchDragComponent::EndDrag(int fingerID, CL_Vec2f pt)   (pt by reference)
//   0x140618140 TouchDragComponent::OnAdd(Entity*)
//   0x140618b60 TouchDragComponent::OnInput(VariantList*)   (SetPosition inlined)
// Translated from rebuild-asm/text/chunks/140617c00.asm (lines 5..1040) with
// Hex-Rays and upstream Proton as hints.  VariantList temporaries, keys and
// signals2 slots are reproduced with RAII guards that call the same original
// destructors in the same order as the original landing pads.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_393_types.hpp"

using namespace proton::b393;

extern "C" {
void sub_140617c00(TouchDragComponent* self, std::int32_t finger_id, const float* pt);  // EndDrag
void sub_140618b60(TouchDragComponent* self, Variant* args);                           // OnInput
}

namespace proton {

// 0x140617c00: TouchDragComponent::EndDrag.
void TouchDragComponent_EndDrag(TouchDragComponent* self, std::int32_t finger_id, const float* pt) {
    if (self->active_finger_id != finger_id) return;
    ArgTemps<3> a;
    ArgU32(&a.t[0], static_cast<std::uint32_t>(finger_id));
    ArgPtr(&a.t[1], 6, self->h.parent);
    ArgVec2(&a.t[2], pt);
    VList list;
    list.InitDefault();
    AssignList(&list, &a);  // VariantList vList(pt, GetParent(), uint32(fingerID))
    a.Destroy();
    {
        char* parent = self->h.parent;
        Key key("OnOverEnd");
        void* fo = sub_1405cff00(parent + 0x78, &key.s);
        CallFunction(fo, &list);
    }
    self->active_finger_id = -1;
    list.Destroy();
}

// 0x140618140: TouchDragComponent::OnAdd.
void TouchDragComponent_OnAdd(TouchDragComponent* self, char* ent) {
    self->h.parent = ent;  // EntityComponent::OnAdd
    GB_FIELD(std::uint64_t, self->last_pos, 0) = 0xbf800000bf800000ull;  // m_lastPos = (-1, -1)
    void* db = self->h.shared_db;
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        Key key("disabled", 8);
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        self->disabled = GetU32(v);
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        Key key("visualStyle", 11);
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        self->visual_style = GetU32(v);
    }
    {
        Key key("OnTouchDragUpdate", 17);
        self->on_touch_drag_update = sub_1405cff00(db, &key.s);
    }
    {
        char* parent = self->h.parent;
        Key key("pos2d", 5);
        Variant* v = sub_1405cfad0(parent + 0x78, &key.s);
        self->pos2d = GetVec2(v);
    }
    {
        char* parent = self->h.parent;
        Key key("size2d", 6);
        Variant* v = sub_1405cfad0(parent + 0x78, &key.s);
        self->size2d = GetVec2(v);
    }
    {
        Key key("swapXAndY", 9);
        Variant* v = sub_1405cfad0(db, &key.s);
        self->swap_x_and_y = GetU32(v);
    }
    {
        Key key("reverseX");
        Variant* v = sub_1405cfad0(db, &key.s);
        self->reverse_x = GetU32(v);
    }
    {
        Key key("reverseY");
        Variant* v = sub_1405cfad0(db, &key.s);
        self->reverse_y = GetU32(v);
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        Key key("disabled");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        self->disabled = GetU32(v);
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        Key key("limitedToThisFingerID");
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        self->limited_to_finger_id = GetU32(v);
    }
    {
        char* parent = self->h.parent;
        VarTemp d(8);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0;  // CL_Rectf()
        GB_FIELD(std::uint64_t, d.v.var, 8) = 0;
        Key key("touchPadding");
        Variant* v = sub_1405cf700(parent + 0x78, &key.s, &d.v);
        self->touch_padding = GetRect(v);
    }
    {
        char* parent = self->h.parent;
        Key key("OnInput");
        void* fo = sub_1405cff00(parent + 0x78, &key.s);
        ConnectFunction(&self->h, fo, reinterpret_cast<void*>(&sub_140618b60), 0x140c91720, false);
    }
}

// 0x140618b60: TouchDragComponent::OnInput.
void TouchDragComponent_OnInput(TouchDragComponent* self, Variant* args) {
    float pt[2];
    __builtin_memcpy(pt, GetVec2(&args[1]), 8);
    std::uint32_t finger = 0;
    if (args[2].type == 5) finger = GB_FIELD(std::uint32_t, args[2].var, 0);
    std::int32_t limited = static_cast<std::int32_t>(*self->limited_to_finger_id);
    if (limited != -1 && limited != static_cast<std::int32_t>(finger)) return;

    switch (static_cast<std::int32_t>(*GetFloat(&args[0]))) {
    case 0: {  // MESSAGE_TYPE_GUI_CLICK_START
        if (*self->disabled != 0) return;
        float* pos = self->pos2d;
        float* size = self->size2d;
        float* pad = self->touch_padding;
        float px = pos[0];
        float py = pos[1];
        float left = px - pad[0];
        float right = (px + size[0]) + pad[2];
        float bottom = (size[1] + py) + pad[3];
        float top = py - pad[1];
        if (!sub_14010e040(left, right, top, bottom, pt[0], pt[1])) return;
        if (self->active_finger_id != -1) return;
        char* app = sub_140008d50();
        std::uint32_t idx = *GetU32(&args[2]);
        TouchTrackInfo* touch = GetTouch(app, static_cast<std::int32_t>(idx));
        if (touch->was_handled != 0) return;
        touch->was_handled = 1;  // SetWasHandled(true)
        touch->entity_handled = nullptr;
        ArgTemps<3> a;
        ArgU32(&a.t[0], finger);
        ArgPtr(&a.t[1], 6, self->h.parent);
        ArgVec2(&a.t[2], pt);
        VList list;
        sub_1400072b0(&list, &a.t[2], &a.t[1], &a.t[0]);  // VariantList(pt, GetParent(), fingerID)
        list.live = true;
        a.Destroy();
        {
            char* parent = self->h.parent;
            Key key("OnOverStart");
            void* fo = sub_1405cff00(parent + 0x78, &key.s);
            CallFunction(fo, &list);
            key.ReleaseOOL();
        }
        __builtin_memcpy(self->last_pos, pt, 8);
        self->active_finger_id = static_cast<std::int32_t>(finger);
        list.Destroy();
        return;
    }
    case 1: {  // MESSAGE_TYPE_GUI_CLICK_END
        float c[2];
        __builtin_memcpy(c, pt, 8);
        sub_140617c00(self, static_cast<std::int32_t>(finger), c);
        return;
    }
    case 2: {  // MESSAGE_TYPE_GUI_CLICK_MOVE
        if (*self->disabled != 0) {
            float c[2];
            __builtin_memcpy(c, pt, 8);
            sub_140617c00(self, static_cast<std::int32_t>(finger), c);
            return;
        }
        if (self->active_finger_id != static_cast<std::int32_t>(finger)) return;
        // SetPosition(fingerID, pt), inlined
        float dy = pt[1] - self->last_pos[1];
        float dx = pt[0] - self->last_pos[0];
        __builtin_memcpy(self->last_pos, pt, 8);
        float vx;
        float vy;
        if (*self->swap_x_and_y != 0) {
            vx = dy;
            vy = dx;
        } else {
            vx = dx;
            vy = dy;
        }
        if (*self->reverse_x != 0) vx = -vx;
        if (*self->reverse_y != 0) vy = -vy;
        float v[2] = {vx, vy};
        ArgTemps<3> a;
        ArgU32(&a.t[0], finger);
        ArgVec2(&a.t[1], v);
        ArgPtr(&a.t[2], 7, self);
        VList list;
        sub_1400072b0(&list, &a.t[2], &a.t[1], &a.t[0]);  // VariantList(this, vPos, fingerID)
        list.live = true;
        a.Destroy();
        CallFunction(self->on_touch_drag_update, &list);
        list.Destroy();
        return;
    }
    default:
        return;
    }
}

}  // namespace proton

GB_HOOK(0x140617c00, proton::TouchDragComponent_EndDrag)
GB_HOOK(0x140618140, proton::TouchDragComponent_OnAdd)
GB_HOOK(0x140618b60, proton::TouchDragComponent_OnInput)
