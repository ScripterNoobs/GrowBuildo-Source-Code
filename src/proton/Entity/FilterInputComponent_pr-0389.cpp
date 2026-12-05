// Batch pr-0389 (batch index 388): Proton shared/Entity/FilterInputComponent.cpp
//
//   0x140603830  FilterInputComponent::FilterOnInput(VariantList*)
//   0x1406065a0  FilterInputComponent::FilterInputComponent()
//   0x140607c20  FilterInputComponent::OnAdd(Entity*)
//
// Translated from the disassembly (Hex-Rays hints only).  The binary's mode
// handling differs from current upstream in the message-type tests (it is
// reproduced as compiled: "(int)f <= 2" or "((int)f & ~2) == 0").
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
// CL_Rectf(l, t, r, b).contains(CL_Vec2f(x, y)) (by-value floats)
bool sub_14010e040(float l, float t, float r, float b, float x, float y);
// GetAlignmentOffset(const CL_Vec2f& size, eAlignment) -> CL_Vec2f (hidden result)
float* sub_1405c0e40(float* out, const void* size, std::uint32_t alignment);
}

namespace proton {

using namespace proton::b388;

namespace {

inline void SetFilter(Variant388* v, std::uint32_t x) { VarSetU32(v, x); }

}  // namespace

// 0x140603830
void FilterInputComponent_FilterOnInput(FilterInputComponent388* self, VariantList388* vl)
{
    Variant388* filter = &vl->v[3];
    if (*VarU32(filter) == 1) return;  // FILTER_REFUSE_ALL

    std::uint32_t mode = *self->mode;
    switch (mode) {
    case 0: {  // MODE_CLIP_INPUT_TO_ABSOLUTE_CLIP_RECT
        float f = *VarFloat(&vl->v[0]);
        if (static_cast<std::uint32_t>(static_cast<std::int32_t>(f)) > 2) return;
        float* pt = reinterpret_cast<float*>(sub_140001db0(&vl->v[1]));
        float* r = self->clipRect;
        if (!sub_14010e040(r[0], r[1], r[2], r[3], pt[0], pt[1])) SetFilter(filter, 1);
        return;
    }
    case 1: {  // MODE_CLIP_INPUT_TO_SIZE
        float f = *VarFloat(&vl->v[0]);
        if ((static_cast<std::int32_t>(f) & ~2) != 0) return;
        float* p = reinterpret_cast<float*>(sub_140001db0(&vl->v[1]));
        float px = p[0];
        float py = p[1];
        Vec2f388* size = self->size2d;
        float off[2];
        sub_1405c0e40(off, size, *self->alignment);
        Vec2f388* pos = self->pos2d;
        float x = px + off[0];
        float y = py + off[1];
        float l = pos->x;
        float t = pos->y;
        float rr = size->x + l;
        float bb = t + size->y;
        if (!sub_14010e040(l, t, rr, bb, x, y)) SetFilter(filter, 1);
        return;
    }
    case 2:  // MODE_DISABLE_INPUT_ALL
        SetFilter(filter, 1);
        return;
    case 3:  // MODE_DISABLE_INPUT_CHILDREN
        SetFilter(filter, 2);
        return;
    case 4:  // MODE_IDLE
        return;
    case 5: {  // MODE_CLIP_INPUT_TO_ABSOLUTE_CLIP_RECT_AND_DISABLE_INPUT_CHILDREN
        float f = *VarFloat(&vl->v[0]);
        if (static_cast<std::uint32_t>(static_cast<std::int32_t>(f)) <= 2) {
            float* pt = reinterpret_cast<float*>(sub_140001db0(&vl->v[1]));
            float* r = self->clipRect;
            if (!sub_14010e040(r[0], r[1], r[2], r[3], pt[0], pt[1])) {
                SetFilter(filter, 1);
                return;
            }
        }
        SetFilter(filter, 2);
        return;
    }
    case 6: {  // MODE_IGNORE_ABSOLUTE_CLIP_RECT
        float f = *VarFloat(&vl->v[0]);
        if (static_cast<std::uint32_t>(static_cast<std::int32_t>(f)) > 2) return;
        float* pt = reinterpret_cast<float*>(sub_140001db0(&vl->v[1]));
        float* r = self->clipRect;
        if (sub_14010e040(r[0], r[1], r[2], r[3], pt[0], pt[1])) SetFilter(filter, 1);
        return;
    }
    case 7: {  // MODE_CLIP_INPUT_TO_SIZE_STRICT
        float f = *VarFloat(&vl->v[0]);
        if (static_cast<std::uint32_t>(static_cast<std::int32_t>(f)) > 2) return;
        float* p = reinterpret_cast<float*>(sub_140001db0(&vl->v[1]));
        float px = p[0];
        float py = p[1];
        Vec2f388* size = self->size2d;
        float off[2];
        sub_1405c0e40(off, size, *self->alignment);
        Vec2f388* pos = self->pos2d;
        float x = px + off[0];
        float y = py + off[1];
        float l = pos->x;
        float t = pos->y;
        float rr = size->x + l;
        float bb = t + size->y;
        if (!sub_14010e040(l, t, rr, bb, x, y)) SetFilter(filter, 1);
        return;
    }
    case 8: {  // MODE_CLIP_INPUT_TO_CLIP_RECT
        float f = *VarFloat(&vl->v[0]);
        if (static_cast<std::uint32_t>(static_cast<std::int32_t>(f)) > 2) return;
        float* p = reinterpret_cast<float*>(sub_140001db0(&vl->v[1]));
        float px = p[0];
        float py = p[1];
        float* r = self->clipRect;
        float wh[2];
        wh[0] = r[2] - r[0];
        wh[1] = r[3] - r[1];
        float off[2];
        sub_1405c0e40(off, wh, *self->alignment);
        Vec2f388* pos = self->pos2d;
        float x = px + off[0];
        float y = py + off[1];
        float l = pos->x;
        float t = pos->y;
        float rr = wh[0] + l;
        float bb = wh[1] + t;
        if (!sub_14010e040(l, t, rr, bb, x, y)) SetFilter(filter, 1);
        return;
    }
    default:
        sub_1405c0d60(GB_GP(const char, 0x140c8f8c0), mode);  // "FilterInputComponent: Unknown mode %d"
        return;
    }
}

// 0x1406065a0
void FilterInputComponent_ctor(void* self)
{
    sub_1405eb320(self);
    F<const void*>(self, 0) = GB_GP(char, 0x140c90330);
    OnUnwind g{[&] { sub_1405ed160(self); }};
    LStr name;
    StrLit(&name.s, "FilterInput", 11);
    sub_140ad2440(reinterpret_cast<RawString*>(At(self, 0x18)), &name.s);
    name.release();
    g.disarm();
}

// 0x140607c20
void FilterInputComponent_OnAdd(FilterInputComponent388* self, char* ent)
{
    F<char*>(self, 0x38) = ent;
    F<std::int32_t>(ent, 0xdc) += 1;  // Entity::OnFilterAdd()

    {
        LStr name;
        StrLit(&name.s, "FilterOnInput", 13);
        char* fo = sub_1405cff00(ent + 0x78, &name.s);
        Slot388 slot;
        SlotBuildFn(&slot, 0x140c90310, GB_GP(void, 0x140603830), self, &sub_1400ab140);
        {
            OnUnwind gs{[&] { sub_1400040b0(&slot); }};
            sub_140001b10(&slot, At(self, 0x8));
            std::int32_t group = 1;
            alignas(16) std::uint64_t conn[2];
            sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
            if (void* pn = reinterpret_cast<void*>(conn[1])) WeakRelease(pn, GB_GP(char, 0x1400014a0));
            gs.disarm();
        }
        sub_1400040b0(&slot);
        name.release();
    }
    {
        LStr name;
        StrLit(&name.s, "pos2d", 5);
        Variant388* v = static_cast<Variant388*>(sub_1405cfad0(F<char*>(self, 0x38) + 0x78, &name.s));
        self->pos2d = reinterpret_cast<Vec2f388*>(VarVec2(v));
        name.release();
    }
    {
        LStr name;
        StrLit(&name.s, "size2d", 6);
        Variant388* v = static_cast<Variant388*>(sub_1405cfad0(F<char*>(self, 0x38) + 0x78, &name.s));
        self->size2d = reinterpret_cast<Vec2f388*>(VarVec2(v));
        name.release();
    }
    {
        LStr name;
        StrLit(&name.s, "alignment", 9);
        Variant388* v = static_cast<Variant388*>(sub_1405cfad0(F<char*>(self, 0x38) + 0x78, &name.s));
        self->alignment = VarU32(v);
        name.release();
    }
    {
        Variant388 def;
        VarTempInit(&def, 5, 1);  // uint32(MODE_CLIP_INPUT_TO_SIZE)
        OnUnwind gd{[&] { sub_140622750(&def); }};
        {
            LStr name;
            StrLit(&name.s, "mode", 4);
            Variant388* v = static_cast<Variant388*>(sub_1405cf700(At(self, 0x40), &name.s, &def));
            self->mode = VarU32(v);
            name.release();
        }
        gd.disarm();
        sub_140622750(&def);
    }
    {
        LStr name;
        StrLit(&name.s, "clipRect", 8);
        Variant388* v = static_cast<Variant388*>(sub_1405cfad0(At(self, 0x40), &name.s));
        self->clipRect = VarRect(v);
        name.release();
    }
}

}  // namespace proton

GB_HOOK(0x140603830, proton::FilterInputComponent_FilterOnInput)
GB_HOOK(0x1406065a0, proton::FilterInputComponent_ctor)
GB_HOOK(0x140607c20, proton::FilterInputComponent_OnAdd)
