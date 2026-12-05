// Batch pr-0394 (index 393): Proton TouchHandlerComponent (shared/Entity/TouchHandlerComponent.cpp)
//   0x140619210 TouchHandlerComponent::OnAdd(Entity*)   (UpdateTouchArea inlined)
//   0x140619cd0 TouchHandlerComponent::HandleClickStart(CL_Vec2f&, uint32)
//   0x14061a430 TouchHandlerComponent::HandleClickMove(CL_Vec2f&, uint32)
//   0x14061ac90 TouchHandlerComponent::HandleClickEnd(CL_Vec2f&, uint32)
//   0x14061b400 TouchHandlerComponent::OnInput(VariantList*)
// Translated from rebuild-asm/text/chunks/140617c00.asm (lines 1041..2736).
// CL_Rectf::contains is inlined in the original as the two-orientation
// comiss sequence; RectContains reproduces it (false on NaN).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_393_types.hpp"

using namespace proton::b393;

extern "C" {
void sub_140614a60(TouchHandlerComponent* self, Variant* v);  // UpdateTouchArea
void sub_14061b400(TouchHandlerComponent* self, Variant* args);  // OnInput
void sub_140619cd0(TouchHandlerComponent* self, const float* pt, std::uint32_t finger);  // HandleClickStart
void sub_14061a430(TouchHandlerComponent* self, const float* pt, std::uint32_t finger);  // HandleClickMove
void sub_14061ac90(TouchHandlerComponent* self, const float* pt, std::uint32_t finger);  // HandleClickEnd
}

namespace proton {

// 0x140619210: TouchHandlerComponent::OnAdd.
void TouchHandlerComponent_OnAdd(TouchHandlerComponent* self, char* ent) {
    self->h.parent = ent;  // EntityComponent::OnAdd
    {
        Key key("touchOver");
        self->touch_over = sub_1405cfad0(ent + 0x78, &key.s);
    }
    {
        char* parent = self->h.parent;
        Key key("pos2d");
        self->pos2d = GetVec2(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        Key key("size2d");
        self->size2d = GetVec2(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        Key key("alignment");
        self->alignment = GetU32(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        VarTemp d(8);
        __builtin_memcpy(d.v.var, GB_GP(char, 0x140c91860), 16);  // CL_Rectf(20, 5, 20, 15)
        Key key("touchPadding");
        self->touch_padding = GetRect(sub_1405cf700(parent + 0x78, &key.s, &d.v));
    }
    {
        char* parent = self->h.parent;
        Key key("ignoreTouchesOutsideRect");
        self->ignore_outside_rect = GetU32(sub_1405cfad0(parent + 0x78, &key.s));
    }
    {
        char* parent = self->h.parent;
        Key key("OnInput");
        void* fo = sub_1405cff00(parent + 0x78, &key.s);
        ConnectFunction(&self->h, fo, reinterpret_cast<void*>(&sub_14061b400), 0x140c916c0, false);
    }
    ConnectVarChanged(&self->h, "pos2d", reinterpret_cast<void*>(&sub_140614a60), 0x140c916d0);
    ConnectVarChanged(&self->h, "size2d", reinterpret_cast<void*>(&sub_140614a60), 0x140c916d0);
    ConnectVarChanged(&self->h, "touchPadding", reinterpret_cast<void*>(&sub_140614a60), 0x140c916d0);
    // UpdateTouchArea(NULL), inlined
    float* pos = self->pos2d;
    float* size = self->size2d;
    float x = pos[0];
    float y = pos[1];
    float r = size[0] + x;
    float b = size[1] + y;
    self->touch_area[0] = x;
    self->touch_area[1] = y;
    self->touch_area[2] = r;
    self->touch_area[3] = b;
    float* pad = self->touch_padding;
    float l2 = x - pad[0];
    float t2 = y - pad[1];
    float r2 = r + pad[2];
    float b2 = b + pad[3];
    self->h.parent = ent;  // EntityComponent::OnAdd (again)
    self->touch_area[0] = l2;
    self->touch_area[1] = t2;
    self->touch_area[2] = r2;
    self->touch_area[3] = b2;
}

// 0x140619cd0: TouchHandlerComponent::HandleClickStart.
void TouchHandlerComponent_HandleClickStart(TouchHandlerComponent* self, const float* pt, std::uint32_t finger) {
    if (*GetU32(self->touch_over) != 0) return;
    if (!RectContains(self->touch_area, pt[0], pt[1])) return;
    SetU32(self->touch_over, 1);
    ArgTemps<4> a;
    ArgU32(&a.t[0], 1);
    ArgU32(&a.t[1], finger);
    ArgPtr(&a.t[2], 6, self->h.parent);
    ArgVec2(&a.t[3], pt);
    VList list;
    list.InitDefault();
    AssignList(&list, &a);  // VariantList vList(pt, GetParent(), fingerID, uint32(true))
    a.Destroy();
    {
        char* parent = self->h.parent;
        Key key("OnTouchStart");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
    }
    {
        char* parent = self->h.parent;
        Key key("OnOverStart");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
    }
    list.Destroy();
}

// 0x14061a430: TouchHandlerComponent::HandleClickMove.
void TouchHandlerComponent_HandleClickMove(TouchHandlerComponent* self, const float* pt, std::uint32_t finger) {
    if (*self->ignore_outside_rect != 0) {
        if (!RectContains(self->touch_area, pt[0], pt[1])) return;
    }
    if (*GetU32(self->touch_over) != 0) {
        if (RectContains(self->touch_area, pt[0], pt[1])) {
            void* fo;
            {
                char* parent = self->h.parent;
                Key key("OnOverMove");
                fo = sub_1405cfe50(parent + 0x78, &key.s);
                key.ReleaseOOL();
            }
            if (fo == nullptr) return;
            ArgTemps<4> a;
            ArgU32(&a.t[0], 1);
            ArgU32(&a.t[1], finger);
            ArgPtr(&a.t[2], 6, self->h.parent);
            ArgVec2(&a.t[3], pt);
            VList list;
            sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
            list.live = true;
            a.Destroy();
            CallFunction(fo, &list);
            list.Destroy();
        } else {
            SetU32(self->touch_over, 0);
            ArgTemps<4> a;
            ArgU32(&a.t[0], 0);
            ArgU32(&a.t[1], finger);
            ArgPtr(&a.t[2], 6, self->h.parent);
            ArgVec2(&a.t[3], pt);
            VList list;
            sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
            list.live = true;
            a.Destroy();
            {
                char* parent = self->h.parent;
                Key key("OnOverEnd");
                CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
            }
            list.Destroy();
        }
        return;
    }
    if (!RectContains(self->touch_area, pt[0], pt[1])) return;
    SetU32(self->touch_over, 1);
    ArgTemps<4> a;
    ArgU32(&a.t[0], 1);
    ArgU32(&a.t[1], finger);
    ArgPtr(&a.t[2], 6, self->h.parent);
    ArgVec2(&a.t[3], pt);
    VList list;
    sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
    list.live = true;
    a.Destroy();
    {
        char* parent = self->h.parent;
        Key key("OnOverStart");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
        key.ReleaseOOL();
    }
    list.Destroy();
}

// 0x14061ac90: TouchHandlerComponent::HandleClickEnd.
void TouchHandlerComponent_HandleClickEnd(TouchHandlerComponent* self, const float* pt, std::uint32_t finger) {
    if (*GetU32(self->touch_over) == 0) return;
    bool contains = RectContains(self->touch_area, pt[0], pt[1]);
    if (!contains) {
        if (*self->ignore_outside_rect != 0) return;
    }
    SetU32(self->touch_over, 0);
    ArgTemps<4> a;
    ArgU32(&a.t[0], contains ? 1u : 0u);
    ArgU32(&a.t[1], finger);
    ArgPtr(&a.t[2], 6, self->h.parent);
    ArgVec2(&a.t[3], pt);
    VList list;
    list.InitDefault();
    AssignList(&list, &a);  // VariantList vList(pt, GetParent(), fingerID, uint32(contains))
    a.Destroy();
    {
        char* parent = self->h.parent;
        Key key("OnOverEnd", 9);
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
    }
    if (contains) {
        char* parent = self->h.parent;
        Key key("OnTouchEnd");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
    }
    list.Destroy();
}

// 0x14061b400: TouchHandlerComponent::OnInput.
void TouchHandlerComponent_OnInput(TouchHandlerComponent* self, Variant* args) {
    float pt[2];
    __builtin_memcpy(pt, GetVec2(&args[1]), 8);
    std::uint32_t finger = 0;
    if (args[2].type == 5) finger = GB_FIELD(std::uint32_t, args[2].var, 0);
    switch (static_cast<std::int32_t>(*GetFloat(&args[0]))) {
    case 0:
        sub_140619cd0(self, pt, finger);
        return;
    case 1:
        sub_14061ac90(self, pt, finger);
        return;
    case 2:
        sub_14061a430(self, pt, finger);
        return;
    default:
        return;
    }
}

}  // namespace proton

GB_HOOK(0x140619210, proton::TouchHandlerComponent_OnAdd)
GB_HOOK(0x140619cd0, proton::TouchHandlerComponent_HandleClickStart)
GB_HOOK(0x14061a430, proton::TouchHandlerComponent_HandleClickMove)
GB_HOOK(0x14061ac90, proton::TouchHandlerComponent_HandleClickEnd)
GB_HOOK(0x14061b400, proton::TouchHandlerComponent_OnInput)
