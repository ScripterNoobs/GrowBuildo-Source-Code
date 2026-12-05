// Batch pr-0394 (index 393): Proton TouchHandlerArcadeComponent
// (shared/Entity/TouchHandlerArcadeComponent.cpp)
//   0x14061b540 OnAdd(Entity*)                 (UpdateTouchArea inlined)
//   0x14061c1d0 HandleClickMove(CL_Vec2f&, uint32)
//   0x14061ca80 HandleClickEnd(CL_Vec2f&, uint32)   (EndPinchIfNeeded inlined)
//   0x14061d270 ReleaseClick(CL_Vec2f, uint32)       (vPt by reference; EndPinchIfNeeded inlined)
//   0x14061d8f0 HandleClickStart(CL_Vec2f&, uint32)
//   0x14061dd70 HandleClickMoveSecond(CL_Vec2f&, uint32)   (.isra: pt dropped, fingerID in edx)
//   0x14061e3c0 OnInput(VariantList*)          (HandleClickStartSecond / HandleClickEndSecond inlined)
// Translated from rebuild-asm/text/chunks/140617c00.asm (lines 2737..5146).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_393_types.hpp"

using namespace proton::b393;
using Arcade = proton::b393::TouchHandlerArcadeComponent;

extern "C" {
void sub_140614b10(Arcade* self, Variant* v);                                     // UpdateTouchArea
void sub_140615d50(Arcade* self);                                                 // EndPinchIfNeeded
void sub_14061e3c0(Arcade* self, Variant* args);                                  // OnInput
void sub_14061c1d0(Arcade* self, const float* pt, std::uint32_t finger);          // HandleClickMove
void sub_14061ca80(Arcade* self, const float* pt, std::uint32_t finger);          // HandleClickEnd
void sub_14061d270(Arcade* self, const float* pt, std::uint32_t finger);          // ReleaseClick
void sub_14061d8f0(Arcade* self, const float* pt, std::uint32_t finger);          // HandleClickStart
void sub_14061dd70(Arcade* self, std::uint32_t finger);                           // HandleClickMoveSecond
}

namespace proton {
namespace {

// TouchHandlerArcadeComponent::EndPinchIfNeeded(), as inlined.
inline void EndPinchInline(Arcade* self) {
    if (self->is_pinching == 0) return;
    self->is_pinching = 0;
    char* parent = self->h.parent;
    static constexpr char kPinchEnd[] = "OnPinchEnd";
    Key key(kPinchEnd, kPinchEnd + 10);
    void* fo = sub_1405cff00(parent + 0x78, &key.s);
    CallFunction(fo, nullptr);
}

inline void FillArgs4(ArgTemps<4>* a, std::uint32_t flag, std::uint32_t finger, char* parent, const float* pt) {
    ArgU32(&a->t[0], flag);
    ArgU32(&a->t[1], finger);
    ArgPtr(&a->t[2], 6, parent);
    ArgVec2(&a->t[3], pt);
}

}  // namespace

// 0x14061b540: TouchHandlerArcadeComponent::OnAdd.
void TouchHandlerArcadeComponent_OnAdd(Arcade* self, char* ent) {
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
    void* db = self->h.shared_db;
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 1;
        Key key("allowSlideOns");
        self->allow_slide_ons = GetU32(sub_1405cf700(db, &key.s, &d.v));
    }
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        Key key("dontClaimOwnerShip");
        self->dont_claim_ownership = GetU32(sub_1405cf700(db, &key.s, &d.v));
    }
    {
        char* parent = self->h.parent;
        Key key("OnInput");
        void* fo = sub_1405cff00(parent + 0x78, &key.s);
        ConnectFunction(&self->h, fo, reinterpret_cast<void*>(&sub_14061e3c0), 0x140c91650, false);
    }
    ConnectVarChanged(&self->h, "pos2d", reinterpret_cast<void*>(&sub_140614b10), 0x140c91660);
    ConnectVarChanged(&self->h, "size2d", reinterpret_cast<void*>(&sub_140614b10), 0x140c91660);
    ConnectVarChanged(&self->h, "touchPadding", reinterpret_cast<void*>(&sub_140614b10), 0x140c91660);
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        Key key("disabled");
        self->disabled = GetU32(sub_1405cf700(db, &key.s, &d.v));
    }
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

// 0x14061c1d0: TouchHandlerArcadeComponent::HandleClickMove.
void TouchHandlerArcadeComponent_HandleClickMove(Arcade* self, const float* pt, std::uint32_t finger) {
    char* app = sub_140008d50();
    TouchTrackInfo* touch = GetTouch(app, static_cast<std::int32_t>(finger));
    if (self->active_finger == static_cast<std::int32_t>(finger)) {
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
            FillArgs4(&a, 1, finger, self->h.parent, pt);
            VList list;
            sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
            list.live = true;
            a.Destroy();
            CallFunction(fo, &list);
            list.Destroy();
            return;
        }
        SetU32(self->touch_over, 0);
        ArgTemps<4> a;
        FillArgs4(&a, 0, finger, self->h.parent, pt);
        VList list;
        sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
        list.live = true;
        a.Destroy();
        {
            char* parent = self->h.parent;
            Key key("OnOverEnd");
            CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
            key.ReleaseOOL();
        }
        self->active_finger = -1;
        self->second_finger = -1;
        sub_140615d50(self);  // EndPinchIfNeeded
        if (*self->dont_claim_ownership == 0) {
            touch->entity_handled = nullptr;  // SetWasHandled(false)
            touch->was_handled = 0;
        }
        list.Destroy();
        return;
    }
    if (*self->allow_slide_ons == 0) return;
    if (!RectContains(self->touch_area, pt[0], pt[1])) return;
    SetU32(self->touch_over, 1);
    ArgTemps<4> a;
    FillArgs4(&a, 1, finger, self->h.parent, pt);
    VList list;
    sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
    list.live = true;
    a.Destroy();
    if (*self->dont_claim_ownership == 0) {
        char* parent = self->h.parent;
        touch->was_handled = 1;  // SetWasHandled(true, GetParent())
        touch->entity_handled = parent;
    }
    self->active_finger = static_cast<std::int32_t>(finger);
    {
        char* parent = self->h.parent;
        Key key("OnTouchStart");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
        key.ReleaseOOL();
    }
    {
        char* parent = self->h.parent;
        Key key("OnOverStart");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
        key.ReleaseOOL();
    }
    list.Destroy();
}

// 0x14061ca80: TouchHandlerArcadeComponent::HandleClickEnd.
void TouchHandlerArcadeComponent_HandleClickEnd(Arcade* self, const float* pt, std::uint32_t finger) {
    char* app = sub_140008d50();
    TouchTrackInfo* touch = GetTouch(app, static_cast<std::int32_t>(finger));
    if (self->active_finger != static_cast<std::int32_t>(finger)) return;
    bool contains = RectContains(self->touch_area, pt[0], pt[1]);
    SetU32(self->touch_over, 0);
    ArgTemps<4> a;
    FillArgs4(&a, contains ? 1u : 0u, finger, self->h.parent, pt);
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
    self->active_finger = -1;
    self->second_finger = -1;
    EndPinchInline(self);
    if (*self->dont_claim_ownership == 0) {
        touch->entity_handled = nullptr;  // SetWasHandled(false)
        touch->was_handled = 0;
    }
    list.Destroy();
}

// 0x14061d270: TouchHandlerArcadeComponent::ReleaseClick.
void TouchHandlerArcadeComponent_ReleaseClick(Arcade* self, const float* pt, std::uint32_t finger) {
    SetU32(self->touch_over, 0);
    ArgTemps<4> a;
    FillArgs4(&a, 0, finger, self->h.parent, pt);
    VList list;
    list.InitDefault();
    AssignList(&list, &a);  // VariantList vList(vPt, GetParent(), fingerID, uint32(false))
    a.Destroy();
    {
        char* parent = self->h.parent;
        Key key("OnOverEnd", 9);
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
    }
    self->active_finger = -1;
    self->second_finger = -1;
    EndPinchInline(self);
    list.Destroy();
}

// 0x14061d8f0: TouchHandlerArcadeComponent::HandleClickStart.
void TouchHandlerArcadeComponent_HandleClickStart(Arcade* self, const float* pt, std::uint32_t finger) {
    if (*GetU32(self->touch_over) != 0) {
        sub_140305160("Ignoring click start because we're already 'down'.  Shouldn't be possible really.");
        return;
    }
    if (!RectContains(self->touch_area, pt[0], pt[1])) return;
    char* app = sub_140008d50();
    TouchTrackInfo* touch = GetTouch(app, static_cast<std::int32_t>(finger));
    std::uint32_t dont_claim = *self->dont_claim_ownership;
    if (dont_claim == 1) {
        if (self->active_finger != static_cast<std::int32_t>(finger)) goto claimed;
        {
            float c[2];
            __builtin_memcpy(c, pt, 8);
            sub_14061d270(self, c, finger);  // ReleaseClick(pt, fingerID)
        }
        dont_claim = *self->dont_claim_ownership;
    }
    if (dont_claim == 0) {
        touch->was_handled = 1;  // SetWasHandled(true, GetParent())
        touch->entity_handled = self->h.parent;
    }
claimed:
    self->active_finger = static_cast<std::int32_t>(finger);
    SetU32(self->touch_over, 1);
    ArgTemps<4> a;
    FillArgs4(&a, 1, finger, self->h.parent, pt);
    VList list;
    sub_14028f100(&list, &a.t[3], &a.t[2], &a.t[1], &a.t[0]);
    list.live = true;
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

// 0x14061dd70: TouchHandlerArcadeComponent::HandleClickMoveSecond.
void TouchHandlerArcadeComponent_HandleClickMoveSecond(Arcade* self, std::uint32_t finger) {
    if (self->second_finger != static_cast<std::int32_t>(finger)) return;
    char* app = sub_140008d50();
    TouchTrackInfo* touch = GetTouch(app, static_cast<std::int32_t>(finger));
    float ody = self->finger_start_pos[1] - self->second_finger_start_pos[1];
    float odx = self->finger_start_pos[0] - self->second_finger_start_pos[0];
    float tx = touch->pos_x;
    float ty = touch->pos_y;
    float ody2 = ody * ody;
    float original_dist = __builtin_sqrtf(odx * odx + ody2);
    char* app2 = sub_140008d50();
    TouchTrackInfo* active = GetTouch(app2, self->active_finger);
    float ny = active->pos_y - ty;
    float nx = active->pos_x - tx;
    float ny2 = ny * ny;
    float nx2 = nx * nx;
    float sy = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float new_dist = __builtin_sqrtf(nx2 + ny2);
    sy = sy * sy;
    float diff = original_dist - new_dist;
    float sx = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    sx = sx * sx;
    float screen_len = __builtin_sqrtf(sx + sy);  // GetScreenSize().length()
    float final_mod = diff / screen_len;
    if (self->is_pinching == 0) {
        if (!(__builtin_fabsf(final_mod) > GB_G(float, 0x140c91880))) return;  // C_PERCENT_OF_PINCH_TO_DETECT_IT
        self->is_pinching = 1;
        char* parent = self->h.parent;
        Key key("OnPinchStart");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), nullptr);
        key.ReleaseOOL();
    }
    ArgTemps<2> a;
    ArgFloat(&a.t[0], -final_mod);
    ArgPtr(&a.t[1], 6, self->h.parent);
    VList list;
    list.InitDefault();
    AssignList(&list, &a);  // VariantList vList(GetParent(), -finalMod)
    a.Destroy();
    {
        char* parent = self->h.parent;
        Key key("OnPinchMod");
        CallFunction(sub_1405cff00(parent + 0x78, &key.s), &list);
    }
    __builtin_memcpy(self->second_finger_start_pos, &touch->pos_x, 8);
    char* app3 = sub_140008d50();
    TouchTrackInfo* active2 = GetTouch(app3, self->active_finger);
    __builtin_memcpy(self->finger_start_pos, &active2->pos_x, 8);
    list.Destroy();
}

// 0x14061e3c0: TouchHandlerArcadeComponent::OnInput.
void TouchHandlerArcadeComponent_OnInput(Arcade* self, Variant* args) {
    float pt[2];
    __builtin_memcpy(pt, GetVec2(&args[1]), 8);
    if (args[2].type != 5) return;
    std::uint32_t finger = GB_FIELD(std::uint32_t, args[2].var, 0);
    if (static_cast<std::uint32_t>(static_cast<std::int32_t>(*GetFloat(&args[0]))) > 2) return;

    char* app = sub_140008d50();
    TouchTrackInfo* touch = GetTouch(app, static_cast<std::int32_t>(finger));
    if ((touch->was_handled != 0 && touch->entity_handled != self->h.parent) || touch->was_pre_handled != 0) {
        if (*self->dont_claim_ownership == 1 && self->active_finger == static_cast<std::int32_t>(finger)) {
            float c[2];
            __builtin_memcpy(c, pt, 8);
            sub_14061d270(self, c, finger);  // ReleaseClick(pt, fingerID)
        }
        return;
    }

    std::int32_t active = self->active_finger;
    if (active == static_cast<std::int32_t>(finger) || active == -1) {
        switch (static_cast<std::int32_t>(*GetFloat(&args[0]))) {
        case 0:
            if (*self->disabled != 0) return;
            sub_14061d8f0(self, pt, finger);
            return;
        case 1:
            sub_14061ca80(self, pt, finger);
            return;
        case 2:
            if (*self->disabled != 0) return;
            sub_14061c1d0(self, pt, finger);
            return;
        default:
            return;
        }
    }

    switch (static_cast<std::int32_t>(*GetFloat(&args[0]))) {
    case 0: {  // HandleClickStartSecond(pt, fingerID), inlined
        if (*self->disabled != 0) return;
        if (self->second_finger != -1) {
            sub_140305160("Ignoring finger, already tracking two");
            return;
        }
        const float* r = self->touch_area;
        if (!sub_14010e040(r[0], r[2], r[1], r[3], pt[0], pt[1])) return;
        char* app2 = sub_140008d50();
        self->second_finger = static_cast<std::int32_t>(finger);
        TouchTrackInfo* t2 = GetTouch(app2, static_cast<std::int32_t>(finger));
        __builtin_memcpy(self->second_finger_start_pos, &t2->pos_x, 8);
        char* app3 = sub_140008d50();
        TouchTrackInfo* t3 = GetTouch(app3, self->active_finger);
        __builtin_memcpy(self->finger_start_pos, &t3->pos_x, 8);
        return;
    }
    case 1:  // HandleClickEndSecond(pt, fingerID), inlined
        if (static_cast<std::int32_t>(finger) != self->second_finger) return;
        self->second_finger = -1;
        sub_140615d50(self);  // EndPinchIfNeeded
        return;
    case 2:
        if (*self->disabled != 0) return;
        sub_14061dd70(self, finger);
        return;
    default:
        return;
    }
}

}  // namespace proton

GB_HOOK(0x14061b540, proton::TouchHandlerArcadeComponent_OnAdd)
GB_HOOK(0x14061c1d0, proton::TouchHandlerArcadeComponent_HandleClickMove)
GB_HOOK(0x14061ca80, proton::TouchHandlerArcadeComponent_HandleClickEnd)
GB_HOOK(0x14061d270, proton::TouchHandlerArcadeComponent_ReleaseClick)
GB_HOOK(0x14061d8f0, proton::TouchHandlerArcadeComponent_HandleClickStart)
GB_HOOK(0x14061dd70, proton::TouchHandlerArcadeComponent_HandleClickMoveSecond)
GB_HOOK(0x14061e3c0, proton::TouchHandlerArcadeComponent_OnInput)
