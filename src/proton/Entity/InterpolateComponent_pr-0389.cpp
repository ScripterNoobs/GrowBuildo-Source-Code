// Batch pr-0389 (batch index 388): Proton shared/Entity/InterpolateComponent.cpp
//
//   0x140603e00  InterpolateComponent::OnDurationChanged(Variant*)
//   0x1406056f0  InterpolateComponent::OnRemove()           (SetEndValue inlined)
//   0x1406057c0  InterpolateComponent::OnUpdate(VariantList*) (Variant::Interpolate inlined)
//   0x140606910  InterpolateComponent::OnVarNameChanged(Variant*)
//   0x140608620  InterpolateComponent::~InterpolateComponent()
//   0x140608650  InterpolateComponent::~InterpolateComponent() (deleting)
//   0x140608690  InterpolateComponent::OnAdd(Entity*)
//
// Translated from the disassembly.  GetTickTimingSystem() is inlined as
// app[0x1d4] (timing != 0) / app[0x1cc]; GetActiveTimingSystem() as
// !app[0x1e4].  The float evaluation order is the binary's.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
void* sub_1405e98f0(void* ent, const gt::enet::RawString* name);   // Entity::GetComponentByName
void sub_1405e9b50(void* ent, void* comp);                         // Entity::RemoveComponentByAddress
std::uint32_t sub_1405c44d0(std::uint32_t a, std::uint32_t b, float pos);  // ColorCombineMix
}

namespace proton {

using namespace proton::b388;

namespace {

using IC = InterpolateComponent388;

constexpr float FB(std::uint32_t bits) { return __builtin_bit_cast(float, bits); }

inline std::uint32_t TickTiming(char* app, const IC* self) {
    return *self->timingSystem != 0 ? F<std::uint32_t>(app, 0x1d4) : F<std::uint32_t>(app, 0x1cc);
}

// SetEndValue() as inlined in OnRemove / OnUpdate (string freed before use).
inline void SetEndValueInline(IC* self) {
    RawString s;
    StrLong(&s, "set_value_on_finish", 19);
    void* pv = sub_1405cf650(At(self, 0x40), &s);
    StrFree(&s);
    if (pv != nullptr) sub_140627f00(self->var, pv);
}

// Variant::Interpolate(pA, pB, curPos, type) inlined on 'var'.
void InterpolateInline(Variant388* var, Variant388* pA, Variant388* pB, float c, std::uint32_t type) {
    bool asColor = false;
    switch (type) {
    case 0:  // INTERPOLATE_LINEAR
        break;
    case 1:  // INTERPOLATE_SMOOTHSTEP
        c = (c * c) * (3.0f - (c + c));
        break;
    case 2: {  // INTERPOLATE_EASE_TO
        float t = 1.0f - c;
        c = 1.0f - t * t;
        break;
    }
    case 3:  // INTERPOLATE_EASE_FROM
        c = c * c;
        break;
    case 4: {  // INTERPOLATE_EASE_TO_QUARTIC
        float t = 1.0f - c;
        c = 1.0f - ((t * t) * t) * t;
        break;
    }
    case 5:  // INTERPOLATE_EASE_FROM_QUARTIC
        c = c * ((c * c) * c);
        break;
    case 6:  // INTERPOLATE_BOUNCE_TO
        if (FB(0x3eba2e8c) > c) {  // 0.36363637f
            c = c * (7.5625f * c);
        } else if (FB(0x3f3a2e8c) > c) {  // 0.72727275f
            c = c - FB(0x3f0ba2e9);           // 0.54545456f
            c = c * (7.5625f * c) + 0.75f;
        } else if (FB(0x3f68ba2f) > c) {  // 0.90909094f
            c = c - FB(0x3f51745d);           // 0.8181818f
            c = c * (7.5625f * c) + 0.9375f;
        } else {
            c = c - FB(0x3f745d17);           // 0.95454544f
            c = c * (7.5625f * c) + 0.984375f;
        }
        break;
    case 7:  // INTERPOLATE_SMOOTHSTEP_AS_COLOR
        c = (c * c) * (3.0f - (c + c));
        asColor = true;
        break;
    case 8:  // INTERPOLATE_LINEAR_AS_COLOR
        asColor = true;
        break;
    default:
        sub_1405c0d60(GB_GP(const char, 0x140c8f96d));  // "Unknown interpolation type"
        break;
    }

    std::int32_t t = pA->type;
    if (t == 5 && asColor) {
        std::uint32_t b = *VarU32(pB);
        std::uint32_t a = *VarU32(pA);
        std::uint32_t r = sub_1405c44d0(a, b, c);
        F<std::uint32_t>(var->var, 0) = r;
        var->type = 5;
        VarFire(var);
        return;
    }
    switch (t) {
    case 3: {  // TYPE_VECTOR2
        float* bp = VarVec2(pB);
        float b0 = bp[0];
        float b1 = bp[1];
        float a0 = F<float>(pA->var, 0);
        float a1 = F<float>(pA->var, 4);
        float d0 = (b0 - a0) * c;
        float d1 = (b1 - a1) * c;
        float* ap = VarVec2(pA);
        float r0 = ap[0] + d0;
        float r1 = ap[1] + d1;
        var->type = 3;
        F<float>(var->var, 0) = r0;
        F<float>(var->var, 4) = r1;
        VarFire(var);
        return;
    }
    case 1: {  // TYPE_FLOAT
        float a1 = F<float>(pA->var, 0);
        float b = *VarFloat(pB);
        float a2 = *VarFloat(pA);
        var->type = 1;
        F<float>(var->var, 0) = (b - a2) * c + a1;
        VarFire(var);
        return;
    }
    case 5: {  // TYPE_UINT32
        float a1 = static_cast<float>(F<std::uint32_t>(pA->var, 0));
        float b = static_cast<float>(*VarU32(pB));
        float a2 = static_cast<float>(*VarU32(pA));
        float r = (b - a2) * c + a1;
        var->type = 5;
        F<std::uint32_t>(var->var, 0) = static_cast<std::uint32_t>(static_cast<std::int64_t>(r));
        VarFire(var);
        return;
    }
    case 9: {  // TYPE_INT32
        float a1 = static_cast<float>(F<std::int32_t>(pA->var, 0));
        float b = static_cast<float>(*VarI32(pB));
        float a2 = static_cast<float>(*VarI32(pA));
        float r = (b - a2) * c + a1;
        var->type = 9;
        F<std::int32_t>(var->var, 0) = static_cast<std::int32_t>(r);
        VarFire(var);
        return;
    }
    default:
        sub_1405c0d60(GB_GP(const char, 0x140c8f988));  // "Interpolate: Don't handle this combination yet"
        return;
    }
}

}  // namespace

// 0x140603e00
void InterpolateComponent_OnDurationChanged(IC* self)
{
    if (self->var == nullptr) {
        sub_1405c0d60(GB_GP(const char, 0x140c8f910));  // "Must set var_name before setting duration_ms, ..."
        return;
    }
    if (*self->duration == 0) {
        self->active = 0;
        return;
    }
    char* app = sub_140008d50();
    self->startTimeMS = TickTiming(app, self);
    VarAssign(&self->varStartPoint, self->var);
    std::uint32_t* pc = self->playCount;
    self->active = 1;
    *pc = 0;
}

// 0x1406056f0
void InterpolateComponent_OnRemove(IC* self)
{
    if (self->var != nullptr) SetEndValueInline(self);
    sub_1405ece20(self);
}

// 0x1406057c0
void InterpolateComponent_OnUpdate(IC* self)
{
    if (self->active == 0) return;
    Variant388* var = self->var;
    if (var == nullptr || var->type == 0) return;
    Variant388* target = self->varTarget;
    if (target->type == 0) return;

    Variant388* pA;
    Variant388* pB;
    if (self->dirForward != 0) {
        pA = &self->varStartPoint;
        pB = target;
    } else {
        pA = target;
        pB = &self->varStartPoint;
    }

    char* app = sub_140008d50();
    std::uint32_t tick = TickTiming(app, self);
    float pct = static_cast<float>(tick - self->startTimeMS) / static_cast<float>(*self->duration);

    if (pct >= 1.0f) {
        sub_140627f00(self->var, pB);
        std::uint32_t of = *self->onFinish;
        if (of == 2) {  // ON_FINISH_REPEAT
            char* a = sub_140008d50();
            self->startTimeMS = TickTiming(a, self);
            sub_140627f00(self->var, &self->varStartPoint);
            *self->playCount += 1;
            return;
        }
        if (of > 2) {
            if (of == 3) {  // ON_FINISH_STOP
                self->active = 0;
                if (self->var != nullptr) SetEndValueInline(self);
                return;
            }
            sub_1405c0d60(GB_GP(const char, 0x140c8f957));  // "Unknown OnFinish type"
            *self->playCount += 1;
            return;
        }
        if (of == 0) {  // ON_FINISH_DIE
            self->active = 0;
            sub_1405e9b50(F<void*>(self, 0x38), self);
            return;
        }
        // ON_FINISH_BOUNCE
        F<std::uint8_t>(self, 0x120) ^= 1;
        char* a = sub_140008d50();
        self->startTimeMS = TickTiming(a, self);
        *self->playCount += 1;
    }

    std::uint32_t dap = *self->deleteAfterPlayCount;
    if (dap != 0 && *self->playCount >= dap) {
        self->active = 0;
        sub_1405e9b50(F<void*>(self, 0x38), self);
        return;
    }
    InterpolateInline(self->var, pA, pB, pct, *self->interpolateType);
}

// 0x140606910
void InterpolateComponent_OnVarNameChanged(IC* self, Variant388* data)
{
    RawString* cn = self->componentName;
    char* parent = F<char*>(self, 0x38);
    if (cn->n == 0) {
        self->var = static_cast<Variant388*>(sub_1405cfad0(parent + 0x78, &data->str));
        return;
    }
    char* comp = static_cast<char*>(sub_1405e98f0(parent, cn));
    if (comp == nullptr) {
        const char* varName = data->str.p;
        const char* compName = self->componentName->p;
        LStr name;  // GetName() copy
        sub_1400883a0(&name.s, F<const char*>(self, 0x18), F<std::uint64_t>(self, 0x20));
        sub_1405c0d60(GB_GP(const char, 0x140c8f9e0), name.s.p, compName, varName);
        name.release();
        return;
    }
    self->var = static_cast<Variant388*>(sub_1405cfad0(comp + 0x40, &data->str));
    LStr name;
    StrLit(&name.s, "OnDelete", 8);
    char* fo = sub_1405cff00(comp + 0x40, &name.s);
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c90290, GB_GP(void, 0x140602ae0), self, &sub_1400ab140);
    {
        OnUnwind gs{[&] { sub_1400040b0(&slot); }};
        sub_140001b10(&slot, At(self, 0x8));
        std::int32_t group = 1;
        alignas(16) std::uint64_t conn[2];
        sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
        if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
        gs.disarm();
    }
    sub_1400040b0(&slot);
    name.release();
}

// 0x140608620
void InterpolateComponent_dtor(IC* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07f10) + 0x10;
    sub_140622750(&self->varStartPoint);
    sub_1405ed160(self);
}

// 0x140608650
void InterpolateComponent_deleting_dtor(IC* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07f10) + 0x10;
    sub_140622750(&self->varStartPoint);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x148);
}

namespace {

// string(const char*) through the original constructor (literal by address).
struct CStr {
    LStr l;
    explicit CStr(std::uint64_t lit_va) {
        l.live = false;
        unsigned char alloc;
        sub_140075c40(&l.s, GB_GP(const char, lit_va), &alloc);
        l.live = true;
    }
};

inline void* OwnVar(IC* self, std::uint64_t lit_va) {
    CStr s(lit_va);
    void* v = sub_1405cfad0(At(self, 0x40), &s.l.s);
    s.l.release();
    return v;
}

inline std::uint32_t* OwnVarWithDefaultU32(IC* self, std::uint64_t lit_va, std::uint32_t defValue) {
    Variant388 def;
    VarTempInit(&def, 5, defValue);
    OnUnwind gd{[&] { sub_140622750(&def); }};
    std::uint32_t* r;
    {
        CStr s(lit_va);
        Variant388* v = static_cast<Variant388*>(sub_1405cf700(At(self, 0x40), &s.l.s, &def));
        r = VarU32(v);
        s.l.release();
    }
    gd.disarm();
    sub_140622750(&def);
    return r;
}

// GetVar(name)->GetSigOnChanged()->connect(1, bind(mf, this, _1))
inline void ConnectVarChanged(IC* self, std::uint64_t lit_va, std::uint64_t mf_va) {
    CStr s(lit_va);
    void* v = sub_1405cfad0(At(self, 0x40), &s.l.s);
    char* sig = static_cast<char*>(sub_140623680(v));
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c90280, GB_GP(void, mf_va), self, &sub_14010e220);
    {
        OnUnwind gs{[&] { sub_1400f9330(&slot); }};
        sub_140001b10(&slot, At(self, 0x8));
        std::int32_t group = 1;
        alignas(16) std::uint64_t conn[2];
        sub_1402ef6a0(conn, F<void*>(sig, 0x8), &group, &slot);
        if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
        gs.disarm();
    }
    sub_1400f9330(&slot);
    s.l.release();
}

}  // namespace

// 0x140608690
void InterpolateComponent_OnAdd(IC* self, char* ent)
{
    F<char*>(self, 0x38) = ent;
    {
        char* app = sub_140008d50();
        Variant388 def;
        VarTempInit(&def, 5, static_cast<std::uint32_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
        OnUnwind gd{[&] { sub_140622750(&def); }};
        {
            LStr name;
            StrLit(&name.s, "timingSystem", 12);
            Variant388* v = static_cast<Variant388*>(sub_1405cf700(At(self, 0x40), &name.s, &def));
            self->timingSystem = VarU32(v);
            name.release();
        }
        gd.disarm();
        sub_140622750(&def);
    }
    self->varName = reinterpret_cast<RawString*>(static_cast<char*>(OwnVar(self, 0x140c8fa75)) + 0x20);  // "var_name"
    self->duration = VarU32(static_cast<Variant388*>(OwnVar(self, 0x140c8fa7e)));               // "duration_ms"
    self->deleteAfterPlayCount = VarU32(static_cast<Variant388*>(OwnVar(self, 0x140c8fa8a)));   // "deleteAfterPlayCount"
    self->playCount = VarU32(static_cast<Variant388*>(OwnVar(self, 0x140c8fa9f)));              // "playCount"
    self->onFinish = OwnVarWithDefaultU32(self, 0x140c8faa9, 0);         // "on_finish", ON_FINISH_DIE
    self->interpolateType = OwnVarWithDefaultU32(self, 0x140c8fab3, 0);  // "interpolation", INTERPOLATE_LINEAR
    self->varTarget = static_cast<Variant388*>(OwnVar(self, 0x140c8fac1));  // "target"
    self->componentName =
        reinterpret_cast<RawString*>(static_cast<char*>(OwnVar(self, 0x140c8fac8)) + 0x20);  // "component_name"

    ConnectVarChanged(self, 0x140c8fa75, 0x140606910);  // "var_name" -> OnVarNameChanged
    ConnectVarChanged(self, 0x140c8fa7e, 0x140603e00);  // "duration_ms" -> OnDurationChanged

    // GetParent()->GetFunction("OnUpdate")->sig_function.connect(1, bind(&OnUpdate, this, _1))
    char* parent = F<char*>(self, 0x38);
    CStr s(0x140c8fad7);
    char* fo = sub_1405cff00(parent + 0x78, &s.l.s);
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c90290, GB_GP(void, 0x1406057c0), self, &sub_1400ab140);
    {
        OnUnwind gs{[&] { sub_1400040b0(&slot); }};
        sub_140001b10(&slot, At(self, 0x8));
        std::int32_t group = 1;
        alignas(16) std::uint64_t conn[2];
        sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
        if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
        gs.disarm();
    }
    sub_1400040b0(&slot);
    s.l.release();
}

}  // namespace proton

GB_HOOK(0x140603e00, proton::InterpolateComponent_OnDurationChanged)
GB_HOOK(0x1406056f0, proton::InterpolateComponent_OnRemove)
GB_HOOK(0x1406057c0, proton::InterpolateComponent_OnUpdate)
GB_HOOK(0x140606910, proton::InterpolateComponent_OnVarNameChanged)
GB_HOOK(0x140608620, proton::InterpolateComponent_dtor)
GB_HOOK(0x140608650, proton::InterpolateComponent_deleting_dtor)
GB_HOOK(0x140608690, proton::InterpolateComponent_OnAdd)
