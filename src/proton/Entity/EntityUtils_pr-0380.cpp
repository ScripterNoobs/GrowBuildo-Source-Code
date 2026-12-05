// Batch pr-0380 (batch index 379): Proton shared/Entity/EntityUtils.cpp.
//
//   0x1405ed230  SetupInterpolateComponent(ent, compName, varName, target, durationMS, delayMS, interp, onFinish, timing)
//   0x1405ed760  SlideScreen(ent, bIn)                  (constprop: 500 ms, delay 0, void)
//   0x1405eda80  SlideScreenVertical(ent, bIn)          (constprop: 500 ms, delay 0, void)
//   0x1405edd80  OneTimeBobEntity(ent, bob, durationMS) (constprop: delay 0)
//   0x1405ee060  BobEntity(ent, bob, delay, durationOfEachBobMS)
//   0x1405ee3e0  FadeInEntity(ent, timeMS, delayMS, timing)       (non-recursive, target 1.0)
//   0x1405ee5e0  FadeInEntity(ent, timeMS, delayMS, target, timing) (recursive clone)
//   0x1405ee820  FadeInEntity(ent, bRecursive, timeMS, delayMS, target, timing)
//   0x1405eea60  MorphToVec2Entity(ent, targetVar, &vTarget, speedMS, interp, delayMS)
//   0x1405eec20  MorphToSizeEntity(ent, x, y, speedMS, interp)    (delay 0)
//   0x1405eecb0  ZoomToPositionOffsetEntity(ent, &offset, speedMS, interp) (delay 0)
//   0x1405eee10  ZoomFromPositionEntity(ent, &vPos, speedMS, interp, delayMS)
//   0x1405ef120  ZoomToPositionEntityMulti(ent, &vPos, delayMS)   (600 ms, interp 3)
//   0x1405f0c40  CreateOverlayEntity(parent, name(p,n), fileName, x, y, bAddBasePath)
//   0x1405f0f30  CreateOverlayEntity(name(p,n), fileName)         (no parent, pos 0,0)
//   0x1405f10d0  CreateOverlayButtonEntity(parent, name, fileName(p,n), x, y)
//   0x1405f1340  DisableAllButtonsEntity(ent)                     (recursive clone)
//   0x1405f16a0  DisableAllButtonsEntity(ent, bRecursive)
//   0x1405f1a00  SetButtonRepeatDelayMS(ent, delayMS)
//   0x1405f1b00  AddFocusIfNeeded(ent)                            (constprop)
//   0x1405f1f50  MeasureEntityAndChildren(ent, bFirst)            (CL_Rectf by hidden pointer)
//   0x1405f22e0  ResizeScrollBounds(VariantList*)
//   0x1405f2600  SetupTextEntity(ent, fontID, scale)
//   0x1405f29c0  SetTextShadowColor(ent, color)
//   0x1405f2ba0  GetFontAndScaleToFitThisLinesPerScreenY(&font, &scale, lines)
//   0x1405f2cb0  EnforceMinimumFontLineToScreenRatio(font, scale, ratio)
//   0x1405f2d90  sub_1405f2d90(minLines)  (font 1 scale clamp)
//   0x1405f2e60  SetAlignmentEntity(ent, align)
//   0x1405f2f00  SetAlignmentEntity(ent, 1)                       (constprop)
//   0x1405f2fa0  SetAlignmentEntity(ent, 5)                       (constprop)
//   0x1405f3040  GetAlignmentEntity(ent)
//
// Translated from the disassembly (rebuild-asm chunk 1405e87e0.asm); Hex-Rays
// and upstream Proton used as hints.  Return types follow the binary: the
// constprop clones that end with ~Variant leave no meaningful rax and are void.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_379_types.hpp"

using gt::enet::RawString;

extern "C" {
char* sub_140008d50();                                                   // GetApp()
std::int32_t sub_1405bf190();                                            // GetTiming()
void* sub_1405cf650(void* db, const RawString* name);                    // VariantDB::GetVarIfExists
void* sub_1405e98f0(void* ent, const RawString* name);                   // Entity::GetComponentByName
void* sub_1405e9790(void* ent, const RawString* name, bool also_parents);  // Entity::GetComponentByName(.., true)
void* sub_1405e9310(void* ent, const RawString* name);                   // Entity::GetEntityByName
void* sub_1405e92c0(void* ent, void* comp);                              // Entity::AddComponent
void sub_1405eb320(void* comp);                                          // EntityComponent::EntityComponent
void sub_1405ea620(void* ent, RawString* name);                          // Entity::Entity(string)
void sub_1405ed160(void* comp);                                          // EntityComponent::~EntityComponent
void sub_140627e00(void* v, const RawString* s);                         // Variant::Set(const string&)
void sub_140627f00(void* v, const void* other);                          // Variant::Set(const Variant&)
void sub_1405d3580(void* mgr, void* comp, std::uint32_t delay_ms, RawString* name, void* v,
                   std::int32_t timing);                                 // MessageManager::SetComponentVariable
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);        // basic_string::_M_construct(p, n)
void sub_140ad2260(RawString* s, std::uint64_t n);                       // basic_string::reserve
void sub_140ad2390(RawString* s, const char* p, std::uint64_t n);        // basic_string::_M_append
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
void* sub_1405faaa0(proton::Vec2f379* out, void* ent);                   // GetPos2DEntity
void sub_140ae6730(void* node, void* head);                              // _List_node_base::_M_hook
void sub_1406071a0(void* comp);                                          // OverlayRenderComponent::OverlayRenderComponent
void sub_1406160c0(void* comp);                                          // (0xd8-byte component) ctor
void sub_1406026b0(void* comp);                                          // (0x128-byte component) ctor
void* sub_1405c0e40(proton::Vec2f379* out, const proton::Vec2f379* size, std::uint32_t align);  // GetAlignmentOffset
void sub_1405c0d60(const char* fmt, ...);                                // LogError
char* sub_14062d8d0(std::uint32_t font, char* font_mgr);                 // GetFont (out of line)

void* sub_1405ed230(void* ent, const RawString* comp_name, const RawString* var_name, const void* target,
                    std::int32_t duration_ms, std::int32_t delay_ms, std::int32_t interp,
                    std::int32_t on_finish, std::int32_t timing);        // SetupInterpolateComponent
void sub_1405ee5e0(void* ent, std::int32_t time_ms, std::int32_t delay_ms, float target,
                   std::int32_t timing);                                 // FadeInEntity (recursive)
void sub_1405eea60(void* ent, const RawString* target_var, const proton::Vec2f379* target,
                   std::uint32_t speed_ms, std::int32_t interp, std::int32_t delay_ms);  // MorphToVec2Entity
void* sub_1405f0c40(void* parent, const char* name_p, std::uint64_t name_n, const RawString* file_name,
                    float x, float y, bool add_base_path);               // CreateOverlayEntity
void sub_1405f1340(void* ent);                                           // DisableAllButtonsEntity (recursive)
proton::Rectf379* sub_1405f1f50(proton::Rectf379* out, void* ent, bool first);  // MeasureEntityAndChildren
}

namespace proton {

using namespace b379;

namespace {

inline void* DB(Entity379* e) { return e->shared_db; }
inline void* CompDB(void* comp) { return static_cast<char*>(comp) + 0x40; }

// GetMessageManager(): value of the original slot.
inline void* MessageManager() { return GB_G(void*, 0x140d04a50); }

// GetScreenSizeX()/GetScreenSizeY(): ints reached through the original
// pointer slots.
inline std::int32_t* ScreenX() { return GB_G(std::int32_t*, 0x140d099a0); }
inline std::int32_t* ScreenY() { return GB_G(std::int32_t*, 0x140d099b0); }

// Timing argument computed from the app object (inlined by the original).
inline std::int32_t AppTiming() {
    std::uint8_t b = static_cast<std::uint8_t>(sub_140008d50()[0x1e4]);
    return static_cast<std::uint8_t>(b ^ 1);
}

// Inlined font lookup used by the font-fit helpers: publishes the font table
// and count through the original slots, asks the optional resolver, otherwise
// indexes the table (stride 0x1a8, 3 entries, out of range -> entry 0).
using FontResolver = char* (*)(std::uint32_t idx, char* table, std::int32_t count, void* ctx);
inline char* InlineGetFont(std::uint32_t idx, char* table) {
    *GB_G(char**, 0x140d04f40) = table;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    FontResolver fn = *GB_G(FontResolver*, 0x140d04f50);
    if (fn != nullptr) {
        void* ctx = *GB_G(void**, 0x140d04ea0);
        char* r = fn(idx, table, 3, ctx);
        if (r != nullptr) return r;
    }
    char* r = table + static_cast<std::uint64_t>(idx) * 0x1a8;
    if (idx >= 3) r = table;
    return r;
}

inline std::int16_t LineHeight(const char* font) {
    std::int16_t h;
    std::memcpy(&h, font + 0x12, 2);
    return h;
}

// Component allocation guard: before the base ctor finished only the memory
// is freed; afterwards ~EntityComponent runs first (original landing pads).
struct CompGuard {
    void* p;
    std::uint64_t size;
    bool constructed;
    ~CompGuard() {
        if (p == nullptr) return;
        if (constructed) sub_1405ed160(p);
        sub_140af1ff0(p, size);
    }
};

void SetDisabled(void* comp) {
    LStr s;
    Short(s, "disabled", 8);
    SetU32(GetVar(CompDB(comp), s), 1);
}

// Body shared by both DisableAllButtonsEntity clones.
void DisableButtonsOf(Entity379* ent) {
    void* comp;
    {
        LStr s;
        Short(s, "Button2D", 8);
        comp = sub_1405e98f0(ent, &s.s);
    }
    if (comp == nullptr) {
        {
            LStr s;
            FromLit(s, 0x140c8ec80);  // "TouchDrag"
            comp = sub_1405e98f0(ent, &s.s);
        }
        if (comp == nullptr) {
            LStr s;
            FromLit(s, 0x140c8ec8a);  // "EmitVirtualKey"
            comp = sub_1405e98f0(ent, &s.s);
        }
    }
    if (comp != nullptr) SetDisabled(comp);
    {
        LStr s;
        Long(s, "TouchHandlerArcade", 18);
        comp = sub_1405e98f0(ent, &s.s);
    }
    if (comp != nullptr) SetDisabled(comp);
    {
        LStr s;
        Short(s, "EmitVirtualKey", 14);
        comp = sub_1405e98f0(ent, &s.s);
    }
    if (comp != nullptr) SetDisabled(comp);
}

// Shared body of the three FadeInEntity clones: alpha = 0, then interpolate.
void FadeInBody(Entity379* ent, std::int32_t time_ms, std::int32_t delay_ms, float target,
                std::int32_t timing) {
    {
        LStr s;
        Short(s, "alpha", 5);
        SetFloat(GetVar(DB(ent), s), 0.0f);
    }
    LVar v(1);
    std::memcpy(v.v.var, &target, 4);
    LStr var_name;
    Short(var_name, "alpha", 5);
    LStr comp_name;
    Empty(comp_name);
    sub_1405ed230(ent, &comp_name.s, &var_name.s, &v.v, time_ms, delay_ms, 1, 0, timing);
}

}  // namespace

// 0x1405ed230
void* SetupInterpolateComponent(Entity379* ent, const RawString* comp_name, const RawString* var_name,
                                const Variant379* target, std::int32_t duration_ms, std::int32_t delay_ms,
                                std::int32_t interp, std::int32_t on_finish, std::int32_t timing) {
    char* comp = static_cast<char*>(sub_1405cf650(DB(ent), var_name));
    if (comp == nullptr) return nullptr;

    if (comp_name->n == 0 || (comp = static_cast<char*>(sub_1405e98f0(ent, comp_name))) == nullptr) {
        // new InterpolateComponent (inlined ctor)
        char* nc = static_cast<char*>(sub_140af2030(0x148));
        CompGuard g{nc, 0x148, false};
        sub_1405eb320(nc);
        GB_FIELD(std::uint8_t, nc, 0xd8) = 0;
        GB_FIELD(void*, nc, 0x0) = GB_GP(char, 0x140c8eb70);
        GB_FIELD(char*, nc, 0xc8) = nc + 0xd8;
        GB_FIELD(std::uint64_t, nc, 0xd0) = 0;
        GB_FIELD(std::int32_t, nc, 0xa8) = 0;   // m_var.m_type = TYPE_UNUSED
        GB_FIELD(void*, nc, 0xe8) = nullptr;     // m_var.m_pSig_onChanged
        g.constructed = true;
        {
            struct VarGuard {  // ~Variant(m_var) before ~EntityComponent on unwind
                char* c;
                ~VarGuard() {
                    if (c != nullptr) sub_140622750(c + 0xa8);
                }
            } vg{nc};
            {
                LStr name;
                FromLit(name, 0x140c8e840);  // "Interpolate"
                sub_140ad2440(reinterpret_cast<RawString*>(nc + 0x18), &name.s);
            }
            GB_FIELD(std::uint8_t, nc, 0x108) = 0;
            GB_FIELD(std::uint8_t, nc, 0x120) = 1;
            std::memset(nc + 0x98, 0, 16);
            vg.c = nullptr;
        }
        g.p = nullptr;
        comp = static_cast<char*>(sub_1405e92c0(ent, nc));
        if (comp_name->n != 0) {
            LStr copy;
            sub_1400883a0(&copy.s, comp_name->p, comp_name->n);
            sub_140ad2440(reinterpret_cast<RawString*>(comp + 0x18), &copy.s);
        }
    }

    void* db = CompDB(comp);
    {
        LStr s;
        Short(s, "var_name", 8);
        sub_140627e00(GetVar(db, s), var_name);
    }
    {
        LStr s;
        Short(s, "timingSystem", 12);
        SetU32(GetVar(db, s), static_cast<std::uint32_t>(timing));
    }
    {
        LStr s;
        Short(s, "target", 6);
        sub_140627f00(GetVar(db, s), target);
    }
    {
        LStr s;
        Short(s, "interpolation", 13);
        SetU32(GetVar(db, s), static_cast<std::uint32_t>(interp));
    }
    {
        LStr s;
        Short(s, "on_finish", 9);
        SetU32(GetVar(db, s), static_cast<std::uint32_t>(on_finish));
    }
    if (delay_ms != 0) {
        LVar v(5);
        std::uint32_t d = static_cast<std::uint32_t>(duration_ms);
        std::memcpy(v.v.var, &d, 4);
        LStr name;
        FromLit(name, 0x140c8e84c);  // "duration_ms"
        sub_1405d3580(MessageManager(), comp, static_cast<std::uint32_t>(delay_ms), &name.s, &v.v, timing);
    } else {
        LStr name;
        FromLit(name, 0x140c8e84c);  // "duration_ms"
        SetU32(GetVar(db, name), static_cast<std::uint32_t>(duration_ms));
    }
    return comp;
}

// 0x1405ed760
void SlideScreen(Entity379* ent, bool in) {
    Vec2f379 v;
    {
        LStr s;
        Short(s, "pos2d", 5);
        v = GetVec2(GetVar(DB(ent), s));
    }
    if (in) {
        LStr s;
        Short(s, "pos2d", 5);
        Variant379* p = GetVar(DB(ent), s);
        std::int32_t sx = *ScreenX();
        Vec2f379 n{static_cast<float>(-sx) + v.x, v.y};
        SetVec2(p, n);
    } else {
        v.x = v.x + static_cast<float>(*ScreenX());
    }
    std::int32_t timing = sub_1405bf190();
    LVar t(3);
    std::memcpy(t.v.var, &v, 8);
    LStr var_name;
    Short(var_name, "pos2d", 5);
    LStr comp_name;
    Empty(comp_name);
    sub_1405ed230(ent, &comp_name.s, &var_name.s, &t.v, 500, 0, 1, 0, timing);
}

// 0x1405eda80
void SlideScreenVertical(Entity379* ent, bool in) {
    float x;
    {
        LStr s;
        Short(s, "pos2d", 5);
        x = GetVec2(GetVar(DB(ent), s)).x;
    }
    float y;
    if (in) {
        LStr s;
        Short(s, "pos2d", 5);
        Variant379* p = GetVar(DB(ent), s);
        Vec2f379 n{x, -static_cast<float>(*ScreenY())};
        SetVec2(p, n);
        y = 0.0f;
    } else {
        y = static_cast<float>(*ScreenY());
    }
    Vec2f379 v{x, y};
    std::int32_t timing = sub_1405bf190();
    LVar t(3);
    std::memcpy(t.v.var, &v, 8);
    LStr var_name;
    Short(var_name, "pos2d", 5);
    LStr comp_name;
    Empty(comp_name);
    sub_1405ed230(ent, &comp_name.s, &var_name.s, &t.v, 500, 0, 1, 0, timing);
}

// 0x1405edd80
void OneTimeBobEntity(Entity379* ent, float bob, std::int32_t duration_ms) {
    if (ent == nullptr) return;
    Vec2f379 pos;
    sub_1405faaa0(&pos, ent);
    float y = bob + pos.y;
    std::int32_t timing = sub_1405bf190();
    void* comp;
    {
        LVar t(3);
        Vec2f379 v{pos.x, y};
        std::memcpy(t.v.var, &v, 8);
        LStr var_name;
        Short(var_name, "pos2d", 5);
        LStr comp_name;
        Short(comp_name, "ic_bob", 6);
        comp = sub_1405ed230(ent, &comp_name.s, &var_name.s, &t.v, duration_ms, 0, 1, 1, timing);
    }
    LStr s;
    Long(s, "set_value_on_finish", 19);
    Variant379* v = GetVar(CompDB(comp), s);
    Vec2f379 p2;
    sub_1405faaa0(&p2, ent);
    v->type = 3;
    std::memcpy(v->var, &p2, 8);
    Signal(v);
}

// 0x1405ee060
void BobEntity(Entity379* ent, float bob, std::int32_t delay_ms, std::int32_t duration_ms) {
    {
        LStr s;
        Short(s, "ic_bob", 6);
        if (sub_1405e98f0(ent, &s.s) != nullptr) return;
    }
    Vec2f379 pos;
    {
        LStr s;
        FromLit(s, 0x140c8e814);  // "pos2d"
        pos = GetVec2(GetVar(DB(ent), s));
    }
    float y = pos.y + bob;
    std::int32_t timing = sub_1405bf190();
    void* comp;
    {
        LVar t(3);
        Vec2f379 v{pos.x, y};
        std::memcpy(t.v.var, &v, 8);
        LStr var_name;
        FromLit(var_name, 0x140c8e814);  // "pos2d"
        LStr comp_name;
        FromLit(comp_name, 0x140c8e858);  // "ic_bob"
        comp = sub_1405ed230(ent, &comp_name.s, &var_name.s, &t.v, duration_ms, delay_ms, 1, 1, timing);
    }
    LStr s;
    FromLit(s, 0x140c8e85f);  // "deleteAfterPlayCount"
    SetU32(GetVar(CompDB(comp), s), 2);
}

// 0x1405ee3e0
void FadeInEntity_Constprop(Entity379* ent, std::int32_t time_ms, std::int32_t delay_ms, std::int32_t timing) {
    FadeInBody(ent, time_ms, delay_ms, 1.0f, timing);
}

// 0x1405ee5e0
void FadeInEntity_Recursive(Entity379* ent, std::int32_t time_ms, std::int32_t delay_ms, float target,
                            std::int32_t timing) {
    FadeInBody(ent, time_ms, delay_ms, target, timing);
    ListNode379* head = reinterpret_cast<ListNode379*>(&ent->children);
    for (ListNode379* n = head->next; n != head; n = n->next)
        sub_1405ee5e0(n->value, time_ms, delay_ms, target, timing);
}

// 0x1405ee820
void FadeInEntity(Entity379* ent, bool recursive, std::int32_t time_ms, std::int32_t delay_ms, float target,
                  std::int32_t timing) {
    FadeInBody(ent, time_ms, delay_ms, target, timing);
    if (recursive) {
        ListNode379* head = reinterpret_cast<ListNode379*>(&ent->children);
        for (ListNode379* n = head->next; n != head; n = n->next)
            sub_1405ee5e0(n->value, time_ms, delay_ms, target, timing);
    }
}

// 0x1405eea60
void MorphToVec2Entity(Entity379* ent, const RawString* target_var, const Vec2f379* target,
                       std::uint32_t speed_ms, std::int32_t interp, std::int32_t delay_ms) {
    std::int32_t timing = AppTiming();
    const char* var_p = target_var->p;
    std::uint64_t var_n = target_var->n;
    LVar t(3);
    std::memcpy(t.v.var, target, 8);
    LStr name;  // "ic_" + targetVar
    Empty(name);
    sub_140ad2260(&name.s, var_n + 3);
    if (name.s.n - 0x7ffffffffffffffcull <= 2) sub_140b99a30(GB_GP(const char, 0x140c8e874));
    sub_140ad2390(&name.s, GB_GP(const char, 0x140c8e889), 3);  // "ic_"
    if (0x7ffffffffffffffeull - name.s.n < var_n) sub_140b99a30(GB_GP(const char, 0x140c8e874));
    sub_140ad2390(&name.s, var_p, var_n);
    sub_1405ed230(ent, &name.s, target_var, &t.v, static_cast<std::int32_t>(speed_ms), delay_ms, interp, 0,
                  timing);
}

// 0x1405eec20
void MorphToSizeEntity(Entity379* ent, float x, float y, std::uint32_t speed_ms, std::int32_t interp) {
    LStr s;
    Short(s, "size2d", 6);
    Vec2f379 v{x, y};
    sub_1405eea60(ent, &s.s, &v, speed_ms, interp, 0);
}

// 0x1405eecb0
void ZoomToPositionOffsetEntity(Entity379* ent, const Vec2f379* offset, std::uint32_t speed_ms,
                                std::int32_t interp) {
    LStr s;
    Short(s, "pos2d", 5);
    Vec2f379 pos = GetVec2(GetVar(DB(ent), s));
    Vec2f379 t{offset->x + pos.x, offset->y + pos.y};
    LStr s2;
    Short(s2, "pos2d", 5);
    sub_1405eea60(ent, &s2.s, &t, speed_ms, interp, 0);
}

// 0x1405eee10
void ZoomFromPositionEntity(Entity379* ent, const Vec2f379* pos_from, std::uint32_t speed_ms,
                            std::int32_t interp, std::int32_t delay_ms) {
    Vec2f379 end;
    {
        LStr s;
        Short(s, "pos2d", 5);
        end = GetVec2(GetVar(DB(ent), s));
    }
    {
        LStr s;
        Short(s, "pos2d", 5);
        Variant379* p = GetVar(DB(ent), s);
        Vec2f379 n{pos_from->x + end.x, pos_from->y + end.y};
        SetVec2(p, n);
    }
    std::int32_t timing = sub_1405bf190();
    LVar t(3);
    std::memcpy(t.v.var, &end, 8);
    LStr var_name;
    Short(var_name, "pos2d", 5);
    LStr comp_name;
    Short(comp_name, "ic_pos", 6);
    sub_1405ed230(ent, &comp_name.s, &var_name.s, &t.v, static_cast<std::int32_t>(speed_ms), delay_ms, interp, 0,
                  timing);
}

// 0x1405ef120
void ZoomToPositionEntityMulti(Entity379* ent, const Vec2f379* pos, std::int32_t delay_ms) {
    std::int32_t timing = AppTiming();
    void* comp;
    {
        LVar t(3);
        std::memcpy(t.v.var, pos, 8);
        LStr var_name;
        Short(var_name, "pos2d", 5);
        LStr comp_name;
        Empty(comp_name);
        comp = sub_1405ed230(ent, &comp_name.s, &var_name.s, &t.v, 600, delay_ms, 3, 0, timing);
    }
    LStr s;
    Short(s, "ic_pos_multi", 12);
    sub_140ad2440(reinterpret_cast<RawString*>(static_cast<char*>(comp) + 0x18), &s.s);
}

// 0x1405f0c40
Entity379* CreateOverlayEntity(Entity379* parent, const char* name_p, std::uint64_t name_n,
                               const RawString* file_name, float x, float y, bool add_base_path) {
    Entity379* ent;
    {
        char* mem = static_cast<char*>(sub_140af2030(0xf8));
        LStr name;
        {
            AllocGuard g{mem, 0xf8};
            sub_1400883a0(&name.s, name_p, name_n);
            sub_1405ea620(mem, &name.s);
            g.p = nullptr;
        }
        ent = reinterpret_cast<Entity379*>(mem);
        if (parent != nullptr) {
            // parent->AddEntity(ent) inlined
            ent->parent = parent;
            ListNode379* node = static_cast<ListNode379*>(sub_140af2030(0x18));
            node->value = ent;
            sub_140ae6730(node, &parent->children);
            parent->children.size += 1;
        }
    }
    char* oc = static_cast<char*>(sub_140af2030(0x120));
    {
        AllocGuard g{oc, 0x120};
        sub_1406071a0(oc);
        g.p = nullptr;
    }
    void* db = CompDB(sub_1405e92c0(ent, oc));
    if (!add_base_path) {
        LStr s;
        Short(s, "dontAddBasePath", 15);
        SetU32(GetVar(db, s), 1);
    }
    {
        LStr s;
        Short(s, "fileName", 8);
        sub_140627e00(GetVar(db, s), file_name);
    }
    {
        LStr s;
        Short(s, "pos2d", 5);
        SetVec2(GetVar(DB(ent), s), Vec2f379{x, y});
    }
    return ent;
}

// 0x1405f0f30
Entity379* CreateOverlayEntityNoParent(const char* name_p, std::uint64_t name_n, const RawString* file_name) {
    char* mem = static_cast<char*>(sub_140af2030(0xf8));
    {
        AllocGuard g{mem, 0xf8};
        LStr name;
        sub_1400883a0(&name.s, name_p, name_n);
        sub_1405ea620(mem, &name.s);
        g.p = nullptr;
    }
    Entity379* ent = reinterpret_cast<Entity379*>(mem);
    char* oc = static_cast<char*>(sub_140af2030(0x120));
    {
        AllocGuard g{oc, 0x120};
        sub_1406071a0(oc);
        g.p = nullptr;
    }
    void* comp = sub_1405e92c0(ent, oc);
    {
        LStr s;
        Short(s, "fileName", 8);
        sub_140627e00(GetVar(CompDB(comp), s), file_name);
    }
    {
        LStr s;
        Short(s, "pos2d", 5);
        SetVec2(GetVar(DB(ent), s), Vec2f379{0.0f, 0.0f});
    }
    return ent;
}

// 0x1405f10d0
Entity379* CreateOverlayButtonEntity(Entity379* parent, const RawString* name, const char* file_p,
                                     std::uint64_t file_n, float x, float y) {
    void* ent;
    {
        LStr file;
        CopyFrom(file, file_p, file_n);
        LStr nm;
        CopyFrom(nm, name->p, name->n);
        ent = sub_1405f0c40(parent, nm.s.p, nm.s.n, &file.s, x, y, true);
    }
    char* b = static_cast<char*>(sub_140af2030(0xd8));
    {
        AllocGuard g{b, 0xd8};
        sub_1406160c0(b);
        g.p = nullptr;
    }
    sub_1405e92c0(ent, b);
    char* t = static_cast<char*>(sub_140af2030(0x128));
    {
        AllocGuard g{t, 0x128};
        sub_1406026b0(t);
        g.p = nullptr;
    }
    sub_1405e92c0(ent, t);
    return static_cast<Entity379*>(ent);
}

// 0x1405f1340
void DisableAllButtonsEntity_Recursive(Entity379* ent) {
    DisableButtonsOf(ent);
    ListNode379* head = reinterpret_cast<ListNode379*>(&ent->children);
    for (ListNode379* n = head->next; n != head; n = n->next) sub_1405f1340(n->value);
}

// 0x1405f16a0
void DisableAllButtonsEntity(Entity379* ent, bool recursive) {
    DisableButtonsOf(ent);
    if (recursive) {
        ListNode379* head = reinterpret_cast<ListNode379*>(&ent->children);
        for (ListNode379* n = head->next; n != head; n = n->next) sub_1405f1340(n->value);
    }
}

// 0x1405f1a00
void SetButtonRepeatDelayMS(Entity379* ent, std::uint32_t delay_ms) {
    void* comp;
    {
        LStr s;
        Short(s, "Button2D", 8);
        comp = sub_1405e98f0(ent, &s.s);
    }
    if (comp != nullptr) {
        LStr s;
        Short(s, "repeatDelayMS", 13);
        SetU32(GetVar(CompDB(comp), s), delay_ms);
    }
}

namespace {

// new FocusXComponent (inlined ctor: base ctor, vtable, name) + priority, then AddComponent.
void AddFocusComponent(Entity379* ent, std::uint64_t size, std::uint64_t vtbl_va, std::uint64_t name_va) {
    char* c = static_cast<char*>(sub_140af2030(size));
    CompGuard g{c, size, false};
    sub_1405eb320(c);
    g.constructed = true;
    GB_FIELD(void*, c, 0x0) = GB_GP(char, vtbl_va);
    {
        LStr s;
        FromLit(s, name_va);
        sub_140ad2440(reinterpret_cast<RawString*>(c + 0x18), &s.s);
    }
    {
        LStr s;
        FromLit(s, 0x140c8eca5);  // "priority"
        SetI32(GetVar(CompDB(c), s), 1);
    }
    g.p = nullptr;
    sub_1405e92c0(ent, c);
}

}  // namespace

// 0x1405f1b00
void AddFocusIfNeeded(Entity379* ent) {
    void* c;
    {
        LStr s;
        Short(s, "FocusUpdate", 11);
        c = sub_1405e9790(ent, &s.s, true);
    }
    if (c == nullptr) AddFocusComponent(ent, 0x98, 0x140c8f0c0, 0x140c8ec99);  // FocusUpdateComponent
    {
        LStr s;
        Short(s, "FocusRender", 11);
        c = sub_1405e9790(ent, &s.s, true);
    }
    if (c == nullptr) AddFocusComponent(ent, 0xa0, 0x140c8f090, 0x140c8ecae);  // FocusRenderComponent
    {
        LStr s;
        Short(s, "FocusInput", 10);
        c = sub_1405e9790(ent, &s.s, true);
    }
    if (c == nullptr) AddFocusComponent(ent, 0x98, 0x140c8f060, 0x140c8ecba);  // FocusInputComponent
}

// 0x1405f1f50
Rectf379* MeasureEntityAndChildren(Rectf379* out, Entity379* ent, bool first) {
    Vec2f379 size;
    {
        LStr s;
        Short(s, "size2d", 6);
        size = GetVec2(GetVar(DB(ent), s));
    }
    Vec2f379 pos;
    {
        LStr s;
        Short(s, "pos2d", 5);
        pos = GetVec2(GetVar(DB(ent), s));
    }
    std::uint32_t align;
    {
        LStr s;
        Short(s, "alignment", 9);
        align = GetU32(GetVar(DB(ent), s));
    }
    float l = pos.x, t = pos.y, r = pos.x, b = pos.y;
    if (align != 0) {
        Vec2f379 off;
        sub_1405c0e40(&off, &size, align);
        l = l - off.x;
        t = t - off.y;
        r = r - off.x;
        b = b - off.y;
    }
    if (first) {
        out->left = 0.0f;
        out->top = 0.0f;
        out->right = size.x;
        out->bottom = size.y;
    } else {
        out->left = l + 0.0f;
        out->top = t + 0.0f;
        out->right = r + size.x;
        out->bottom = b + size.y;
    }
    ListNode379* head = reinterpret_cast<ListNode379*>(&ent->children);
    for (ListNode379* n = head->next; n != head; n = n->next) {
        Rectf379 c;
        sub_1405f1f50(&c, n->value, false);
        float R = out->right;
        float L = out->left;
        float B = out->bottom;
        float T = out->top;
        if (R - L == 0.0f && B - T == 0.0f) {
            *out = c;
        } else {
            T = (T < c.top) ? T : c.top;          // minss
            R = (R > c.right) ? R : c.right;      // maxss
            L = (L < c.left) ? L : c.left;        // minss
            B = (B > c.bottom) ? B : c.bottom;    // maxss
            out->left = L;
            out->top = T;
            out->right = R;
            out->bottom = B;
        }
    }
    return out;
}

// 0x1405f22e0
void ResizeScrollBounds(Variant379* vlist) {
    Variant379* v0 = &vlist[0];
    if (v0->type == 0) {
        v0->type = 6;
        v0->pvoid = nullptr;
        Signal(v0);
    }
    void* ent = v0->pvoid;
    LStr s;
    Short(s, "scroll", 6);
    Entity379* scroll = static_cast<Entity379*>(sub_1405e9310(ent, &s.s));
    if (scroll == nullptr) {
        sub_1405c0d60(GB_GP(const char, 0x140c8ecc8));
        return;
    }
    Short(s, "scroll_child", 12);
    void* child = sub_1405e9310(scroll, &s.s);
    if (child == nullptr) {
        sub_1405c0d60(GB_GP(const char, 0x140c8ed1e));  // "huh"
        return;
    }
    Vec2f379 sz;
    {
        LStr s2;
        Short(s2, "size2d", 6);
        sz = GetVec2(GetVar(DB(scroll), s2));
    }
    Rectf379 r;
    sub_1405f1f50(&r, child, true);
    float y = sz.y - (r.bottom - r.top);
    float xr = sz.x - (r.right - r.left);
    float x = (0.0f < xr) ? 0.0f : xr;  // minss
    LStr sc;
    Short(sc, "Scroll", 6);
    void* comp = sub_1405e98f0(scroll, &sc.s);
    LStr br;
    Short(br, "boundsRect", 10);
    Variant379* v = GetVar(CompDB(comp), br);
    v->type = 8;
    Rectf379 rect{x, y, 0.0f, 0.0f};
    std::memcpy(v->var, &rect, 16);
    Signal(v);
}

// 0x1405f2600
void SetupTextEntity(Entity379* ent, std::int32_t font, float scale) {
    Vec2f379 scale2{scale, scale};
    void* comp;
    {
        LStr s;
        Short(s, "TextRender", 10);
        comp = sub_1405e98f0(ent, &s.s);
    }
    void* db;
    if (comp != nullptr) {
        if (scale != 0.0f) {
            LStr s;
            FromLit(s, 0x140c8ed22);  // "scale2d"
            SetVec2(GetVar(DB(ent), s), scale2);
        }
        db = CompDB(comp);
    } else {
        {
            LStr s;
            FromLit(s, 0x140c8ed2a);  // "TextBoxRender"
            comp = sub_1405e98f0(ent, &s.s);
        }
        if (comp == nullptr) {
            LStr s;
            FromLit(s, 0x140c8ed42);  // "LogDisplay"
            comp = sub_1405e98f0(ent, &s.s);
        }
        if (comp != nullptr) {
            db = CompDB(comp);
            if (scale != 0.0f) {
                LStr s;
                FromLit(s, 0x140c8ed38);  // "fontScale"
                SetFloat(GetVar(db, s), scale);
            }
        } else {
            {
                LStr s;
                FromLit(s, 0x140c8ed4d);  // "InputTextRender"
                comp = sub_1405e98f0(ent, &s.s);
            }
            if (comp == nullptr) return;
            if (scale != 0.0f) {
                LStr s;
                FromLit(s, 0x140c8ed22);  // "scale2d"
                SetVec2(GetVar(DB(ent), s), scale2);
            }
            db = CompDB(comp);
        }
    }
    LStr s;
    Short(s, "font", 4);
    SetU32(GetVar(db, s), static_cast<std::uint32_t>(font));
}

// 0x1405f29c0
void SetTextShadowColor(Entity379* ent, std::uint32_t color) {
    void* comp;
    {
        LStr s;
        Short(s, "TextRender", 10);
        comp = sub_1405e98f0(ent, &s.s);
    }
    if (comp == nullptr) {
        {
            LStr s;
            FromLit(s, 0x140c8ed2a);  // "TextBoxRender"
            comp = sub_1405e98f0(ent, &s.s);
        }
        if (comp == nullptr) {
            {
                LStr s;
                FromLit(s, 0x140c8ed42);  // "LogDisplay"
                comp = sub_1405e98f0(ent, &s.s);
            }
            if (comp == nullptr) {
                LStr s;
                FromLit(s, 0x140c8ed4d);  // "InputTextRender"
                comp = sub_1405e98f0(ent, &s.s);
            }
        }
    }
    if (comp != nullptr) {
        LStr s;
        Short(s, "shadowColor", 11);
        SetU32(GetVar(CompDB(comp), s), color);
    }
}

// 0x1405f2ba0
void GetFontAndScaleToFitThisLinesPerScreenY(std::int32_t* font_out, float* scale_out, float lines) {
    *font_out = 0;
    char* app = sub_140008d50();
    std::uint32_t idx = static_cast<std::uint32_t>(*font_out);
    char* font = InlineGetFont(idx, app + 0x2c0);
    std::int32_t* sy = ScreenY();
    float v = (static_cast<float>(*sy) / lines) / static_cast<float>(LineHeight(font));
    *scale_out = v;
    if (!(1.0f >= v)) {
        *font_out = 1;
        char* app2 = sub_140008d50();
        char* f1 = sub_14062d8d0(static_cast<std::uint32_t>(*font_out), app2 + 0x2c0);
        *scale_out = (static_cast<float>(*sy) / lines) / static_cast<float>(LineHeight(f1));
    }
}

// 0x1405f2cb0
float EnforceMinimumFontLineToScreenRatio(std::uint32_t font, float scale, float ratio) {
    float sy = static_cast<float>(*ScreenY());
    char* app = sub_140008d50();
    char* f = InlineGetFont(font, app + 0x2c0);
    float v = sy / (static_cast<float>(LineHeight(f)) * scale);
    if (ratio > v) scale = v / ratio;
    return scale;
}

// 0x1405f2d90
float sub_1405f2d90(float min_lines) {
    float sy = static_cast<float>(*ScreenY());
    char* app = sub_140008d50();
    char* f = InlineGetFont(1, app + 0x2c0);
    float v = sy / static_cast<float>(LineHeight(f));
    if (min_lines > v) return v / min_lines;
    return GB_G(float, 0x140c8f1b8);  // 1.0f
}

// 0x1405f2e60
void SetAlignmentEntity(Entity379* ent, std::int32_t align) {
    LStr s;
    Short(s, "alignment", 9);
    SetU32(GetVar(DB(ent), s), static_cast<std::uint32_t>(align));
}

// 0x1405f2f00
void SetAlignmentEntity_1(Entity379* ent) {
    LStr s;
    Short(s, "alignment", 9);
    SetU32(GetVar(DB(ent), s), 1);
}

// 0x1405f2fa0
void SetAlignmentEntity_5(Entity379* ent) {
    LStr s;
    Short(s, "alignment", 9);
    SetU32(GetVar(DB(ent), s), 5);
}

// 0x1405f3040
std::uint32_t GetAlignmentEntity(Entity379* ent) {
    LStr s;
    Short(s, "alignment", 9);
    return GetU32(GetVar(DB(ent), s));
}

}  // namespace proton

GB_HOOK(0x1405ed230, proton::SetupInterpolateComponent)
GB_HOOK(0x1405ed760, proton::SlideScreen)
GB_HOOK(0x1405eda80, proton::SlideScreenVertical)
GB_HOOK(0x1405edd80, proton::OneTimeBobEntity)
GB_HOOK(0x1405ee060, proton::BobEntity)
GB_HOOK(0x1405ee3e0, proton::FadeInEntity_Constprop)
GB_HOOK(0x1405ee5e0, proton::FadeInEntity_Recursive)
GB_HOOK(0x1405ee820, proton::FadeInEntity)
GB_HOOK(0x1405eea60, proton::MorphToVec2Entity)
GB_HOOK(0x1405eec20, proton::MorphToSizeEntity)
GB_HOOK(0x1405eecb0, proton::ZoomToPositionOffsetEntity)
GB_HOOK(0x1405eee10, proton::ZoomFromPositionEntity)
GB_HOOK(0x1405ef120, proton::ZoomToPositionEntityMulti)
GB_HOOK(0x1405f0c40, proton::CreateOverlayEntity)
GB_HOOK(0x1405f0f30, proton::CreateOverlayEntityNoParent)
GB_HOOK(0x1405f10d0, proton::CreateOverlayButtonEntity)
GB_HOOK(0x1405f1340, proton::DisableAllButtonsEntity_Recursive)
GB_HOOK(0x1405f16a0, proton::DisableAllButtonsEntity)
GB_HOOK(0x1405f1a00, proton::SetButtonRepeatDelayMS)
GB_HOOK(0x1405f1b00, proton::AddFocusIfNeeded)
GB_HOOK(0x1405f1f50, proton::MeasureEntityAndChildren)
GB_HOOK(0x1405f22e0, proton::ResizeScrollBounds)
GB_HOOK(0x1405f2600, proton::SetupTextEntity)
GB_HOOK(0x1405f29c0, proton::SetTextShadowColor)
GB_HOOK(0x1405f2ba0, proton::GetFontAndScaleToFitThisLinesPerScreenY)
GB_HOOK(0x1405f2cb0, proton::EnforceMinimumFontLineToScreenRatio)
GB_HOOK(0x1405f2d90, proton::sub_1405f2d90)
GB_HOOK(0x1405f2e60, proton::SetAlignmentEntity)
GB_HOOK(0x1405f2f00, proton::SetAlignmentEntity_1)
GB_HOOK(0x1405f2fa0, proton::SetAlignmentEntity_5)
GB_HOOK(0x1405f3040, proton::GetAlignmentEntity)
