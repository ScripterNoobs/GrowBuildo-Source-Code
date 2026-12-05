// Batch pr-0381 (batch index 380): Proton shared/Entity/EntityUtils.cpp helpers.
//
//   0x1405f30f0  SetTextEntity(ent, text)          (returns void in this build)
//   0x1405f3260  PulsateColorEntity (constprop: color 0xc800ff, 250 ms, void)
//   0x1405f3410  EnableAllButtonsEntity(ent, bRecursive, delayMS, timing)
//   0x1405f3840  FadeEntity(ent, bRecursive, alpha, timeMS) (delay 0, multi=false)
//   0x1405f3ae0  FadeOutEntity(ent, bRecursive, timeMS, delayMS, timing)
//   0x1405f3c80  ScaleEntity(ent, vStart&, vEnd&, timeMS, delayMS, interpType)
//   0x1405f3f70  KillEntity(ent, timeMS, timing)
//   0x1405f4310  ResizeScrollerAfterTextboxChanges(VariantList*)
//   0x1405f4700  SetTouchPaddingEntity(ent, padding&)
//   0x1405f47a0  SetTouchPaddingEntity(ent, CL_Rectf(0,0,0,0)) (constprop)
//
// Translated from the disassembly (rebuild-asm chunk 1405e87e0.asm), Hex-Rays
// and upstream Proton used as hints.  std::string temporaries are raw
// libstdc++ __cxx11 strings disposed with the original _M_dispose (also during
// unwinding, like the original landing pads); Variant/VariantList are the
// Proton layouts (batch_380_types.hpp).  Variant destruction uses the original
// ~Variant (0x140622750); 0x1405f4310 inlines the identical body in the
// original.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_380_types.hpp"

extern "C" {
char* sub_140008d50();                                              // GetApp()
void* sub_1405e98f0(void* ent, gt::enet::RawString* name);          // Entity::GetComponentByName
bool sub_1405e9bd0(void* ent, gt::enet::RawString* name);           // Entity::RemoveComponentByName
proton::VariantRaw380* sub_1405cfad0(void* db, gt::enet::RawString* name);  // VariantDB::GetVar
void sub_140627e00(proton::VariantRaw380* v, const gt::enet::RawString* s); // Variant::Set(string)
void sub_140088ca0(void* sig_impl, void* variant);                  // onChanged signal call
void sub_140622750(proton::VariantRaw380* v);                       // Variant::~Variant
void* sub_1405ed230(void* ent, gt::enet::RawString* comp_name, gt::enet::RawString* var_name,
                    proton::VariantRaw380* target, std::uint32_t duration_ms,
                    std::int32_t delay_ms, std::int32_t interp_type, std::int32_t on_finish,
                    std::int32_t timing);                           // SetupInterpolateComponent
std::int32_t sub_1405bf190();                                       // GetTiming()
void sub_1405d3580(void* mgr, void* comp, std::uint32_t delay_ms, gt::enet::RawString* name,
                   proton::VariantRaw380* v, std::int32_t timing);  // MessageManager::SetComponentVariable
void sub_1405d3900(void* mgr, void* ent, std::int32_t time_ms, gt::enet::RawString* fn,
                   proton::VariantListRaw380* vl, std::int32_t timing);  // MessageManager::CallEntityFunction
void sub_1405eca70(void* ent);                                      // Entity::SetTaggedForDeletion
void sub_1405f22e0(proton::VariantListRaw380* vl);                  // ResizeScrollBounds
void sub_140acf650(gt::enet::RawString* s);                         // basic_string::_M_dispose
void sub_140ad2440(gt::enet::RawString* dst, const gt::enet::RawString* src);  // _M_assign
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // std::string(const char*)
}

namespace proton {

using gt::enet::RawString;

namespace {

#define Lit(VA) GB_GP(const char, VA)

// GetMessageManager(): global pointer slot read by the original.
inline void* MessageManager() { return GB_G(void*, 0x140d04a50); }

// std::string local, starts as the SSO buffer, disposed with the original
// _M_dispose at scope end (also during unwinding).
struct LocalStr {
    RawString s;
    LocalStr() { s.p = s.buf; }
    ~LocalStr() { sub_140acf650(&s); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Inlined SSO construction of a short literal (n < 16).
inline void SetShort(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

// Variant() as inlined by the original: type set, empty string, no signal.
inline void InitVariant(VariantRaw380* v, std::int32_t type) {
    v->type = type;
    v->str.p = v->str.buf;
    v->str.buf[0] = 0;
    v->str.n = 0;
    v->sig_on_changed = nullptr;
}

// Local Variant destroyed with the original ~Variant; release() destroys it
// early (the original calls the destructor before later calls).
struct LocalVariant {
    VariantRaw380 v;
    bool live = true;
    ~LocalVariant() { if (live) sub_140622750(&v); }
    void release() { live = false; sub_140622750(&v); }
};

struct LocalVariantList {
    VariantListRaw380 l;
    ~LocalVariantList() {
        for (int i = 7; i >= 0; --i) sub_140622750(&l.v[i]);
    }
};

// Variant::Set(...) inlined: read the signal, store, then signal if any.
inline void SignalIfAny(VariantRaw380* v, void* sig) {
    if (sig != nullptr) sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
}

// VariantList v(Variant(ent)) as inlined: temporary Variant(Entity*), 8
// default Variants, m_variant[0] = temp (operator= inlined), ~temp.
inline void BuildEntityVariantList(LocalVariant* tmp, LocalVariantList* vl, void* ent) {
    InitVariant(&tmp->v, 6);
    tmp->v.pvoid = ent;
    for (int i = 0; i < 8; ++i) InitVariant(&vl->l.v[i], 0);
    VariantRaw380* d = &vl->l.v[0];
    d->type = 6;
    d->pvoid = ent;
    std::memcpy(d->var, tmp->v.var, 16);
    sub_140ad2440(&d->str, &tmp->v.str);
    SignalIfAny(d, d->sig_on_changed);
    tmp->release();
}

inline ListNodeRaw380* ChildrenHead(void* ent) {
    return reinterpret_cast<ListNodeRaw380*>(static_cast<char*>(ent) + 0x48);
}

inline void* VarDB(void* p, std::uintptr_t off) { return static_cast<char*>(p) + off; }

// "disabled" = uint32(0), now or scheduled (EnableAllButtonsEntity body).
inline void EnableComp(void* comp, std::uint32_t delay_ms, std::int32_t timing) {
    if (delay_ms != 0) {
        LocalVariant var;
        InitVariant(&var.v, 5);
        *reinterpret_cast<std::uint32_t*>(var.v.var) = 0;
        LocalStr name;
        std::uint8_t alloc;
        sub_140075c40(&name.s, Lit(0x140c8ed5d), &alloc);  // "disabled"
        sub_1405d3580(MessageManager(), comp, delay_ms, &name.s, &var.v, timing);
    } else {
        LocalStr name;
        std::uint8_t alloc;
        sub_140075c40(&name.s, Lit(0x140c8ed5d), &alloc);  // "disabled"
        VariantRaw380* v = sub_1405cfad0(VarDB(comp, 0x40), &name.s);
        void* sig = v->sig_on_changed;
        v->type = 5;
        *reinterpret_cast<std::uint32_t*>(v->var) = 0;
        SignalIfAny(v, sig);
    }
}

}  // namespace

// 0x1405f30f0
void SetTextEntity(void* ent, const RawString* text) {
    if (ent == nullptr) return;
    void* comp;
    {
        LocalStr n;
        SetShort(&n.s, "TextRender", 10);
        comp = sub_1405e98f0(ent, &n.s);
    }
    if (comp == nullptr) {
        {
            LocalStr n;
            std::uint8_t alloc;
            sub_140075c40(&n.s, Lit(0x140c8ed2a), &alloc);  // "TextBoxRender"
            comp = sub_1405e98f0(ent, &n.s);
        }
        if (comp == nullptr) {
            {
                LocalStr n;
                std::uint8_t alloc;
                sub_140075c40(&n.s, Lit(0x140c8ed4d), &alloc);  // "InputTextRender"
                comp = sub_1405e98f0(ent, &n.s);
            }
            if (comp == nullptr) return;
        }
    }
    LocalStr n;
    SetShort(&n.s, "text", 4);
    VariantRaw380* v = sub_1405cfad0(VarDB(comp, 0x40), &n.s);
    sub_140627e00(v, text);
}

// 0x1405f3260 (constprop clone: color 0xc800ff, pulsateSpeedMS 250)
void PulsateColorEntity(void* ent, bool recursive) {
    std::uint8_t b = static_cast<std::uint8_t>(sub_140008d50()[0x1e4]);
    {
        LocalVariant var;
        InitVariant(&var.v, 5);
        *reinterpret_cast<std::uint32_t*>(var.v.var) = 0xc800ffu;
        LocalStr var_name;
        SetShort(&var_name.s, "colorMod", 8);
        LocalStr comp_name;
        SetShort(&comp_name.s, "ColorModIC", 10);
        sub_1405ed230(ent, &comp_name.s, &var_name.s, &var.v, 250, 0, 7, 1,
                      static_cast<std::int32_t>(static_cast<std::uint8_t>(b ^ 1)));
    }
    if (!recursive) return;
    ListNodeRaw380* head = ChildrenHead(ent);
    for (ListNodeRaw380* n = head->next; n != head; n = n->next) PulsateColorEntity(n->value, true);
}

// 0x1405f3410
void EnableAllButtonsEntity(void* ent, bool recursive, std::uint32_t delay_ms, std::int32_t timing) {
    void* comp;
    {
        LocalStr n;
        SetShort(&n.s, "Button2D", 8);
        comp = sub_1405e98f0(ent, &n.s);
    }
    if (comp == nullptr) {
        {
            LocalStr n;
            std::uint8_t alloc;
            sub_140075c40(&n.s, Lit(0x140c8ec80), &alloc);  // "TouchDrag"
            comp = sub_1405e98f0(ent, &n.s);
        }
        if (comp == nullptr) {
            LocalStr n;
            std::uint8_t alloc;
            sub_140075c40(&n.s, Lit(0x140c8ec8a), &alloc);  // "EmitVirtualKey"
            comp = sub_1405e98f0(ent, &n.s);
        }
    }
    if (comp != nullptr) EnableComp(comp, delay_ms, timing);

    {
        LocalStr n;
        std::uint64_t len = 0x12;
        char* p = sub_140ad2550(&n.s, &len, 0);
        n.s.p = p;
        n.s.cap = len;
        std::memcpy(p, "TouchHandlerArcade", 18);
        n.s.p[len] = 0;
        n.s.n = len;
        comp = sub_1405e98f0(ent, &n.s);
    }
    if (comp != nullptr) EnableComp(comp, delay_ms, timing);

    if (!recursive) return;
    ListNodeRaw380* head = ChildrenHead(ent);
    for (ListNodeRaw380* n = head->next; n != head; n = n->next)
        EnableAllButtonsEntity(n->value, true, delay_ms, timing);
}

// 0x1405f3840 (delayBeforeFadingMS 0, bAllowMultipleFadesActiveAtOnce false)
void FadeEntity(void* ent, bool recursive, float alpha, std::uint32_t time_ms) {
    bool removed;
    do {
        LocalStr n;
        SetShort(&n.s, "ic_fade", 7);
        removed = sub_1405e9bd0(ent, &n.s);
    } while (removed);
    std::int32_t timing = sub_1405bf190();
    void* comp;
    {
        LocalVariant var;
        InitVariant(&var.v, 1);
        std::memcpy(var.v.var, &alpha, 4);
        LocalStr var_name;
        SetShort(&var_name.s, "alpha", 5);
        LocalStr comp_name;
        SetShort(&comp_name.s, "", 0);
        comp = sub_1405ed230(ent, &comp_name.s, &var_name.s, &var.v, time_ms, 0, 1, 0, timing);
    }
    if (comp != nullptr) {
        LocalStr n;
        SetShort(&n.s, "ic_fade", 7);
        sub_140ad2440(reinterpret_cast<RawString*>(static_cast<char*>(comp) + 0x18), &n.s);
    }
    if (!recursive) return;
    ListNodeRaw380* head = ChildrenHead(ent);
    for (ListNodeRaw380* n = head->next; n != head; n = n->next) FadeEntity(n->value, true, alpha, time_ms);
}

// 0x1405f3ae0
void FadeOutEntity(void* ent, bool recursive, std::uint32_t time_ms, std::int32_t delay_ms,
                   std::int32_t timing) {
    {
        LocalVariant var;
        InitVariant(&var.v, 1);
        *reinterpret_cast<std::uint32_t*>(var.v.var) = 0;  // 0.0f
        LocalStr var_name;
        SetShort(&var_name.s, "alpha", 5);
        LocalStr comp_name;
        SetShort(&comp_name.s, "", 0);
        sub_1405ed230(ent, &comp_name.s, &var_name.s, &var.v, time_ms, delay_ms, 1, 0, timing);
    }
    if (!recursive) return;
    ListNodeRaw380* head = ChildrenHead(ent);
    for (ListNodeRaw380* n = head->next; n != head; n = n->next)
        FadeOutEntity(n->value, true, time_ms, delay_ms, timing);
}

// 0x1405f3c80
void ScaleEntity(void* ent, const float* v_start, const std::uint64_t* v_end, std::uint32_t time_ms,
                 std::int32_t delay_ms, std::int32_t interp_type) {
    {
        LocalStr n;
        SetShort(&n.s, "ic_scale", 8);
        sub_1405e9bd0(ent, &n.s);
    }
    if (!(v_start[0] == -1.0f && v_start[1] == -1.0f)) {
        LocalStr n;
        SetShort(&n.s, "scale2d", 7);
        VariantRaw380* v = sub_1405cfad0(VarDB(ent, 0x78), &n.s);
        v->type = 3;
        std::memcpy(v->var, v_start, 8);
        SignalIfAny(v, v->sig_on_changed);
    }
    std::int32_t timing = sub_1405bf190();
    void* comp;
    {
        LocalVariant var;
        InitVariant(&var.v, 3);
        std::memcpy(var.v.var, v_end, 8);
        LocalStr var_name;
        SetShort(&var_name.s, "scale2d", 7);
        LocalStr comp_name;
        SetShort(&comp_name.s, "", 0);
        comp = sub_1405ed230(ent, &comp_name.s, &var_name.s, &var.v, time_ms, delay_ms, interp_type, 0,
                             timing);
    }
    LocalStr n;
    SetShort(&n.s, "ic_scale", 8);
    sub_140ad2440(reinterpret_cast<RawString*>(static_cast<char*>(comp) + 0x18), &n.s);
}

// 0x1405f3f70
void KillEntity(void* ent, std::int32_t time_ms, std::int32_t timing) {
    if (ent == nullptr) return;
    if (time_ms == 0) {
        sub_1405eca70(ent);
        return;
    }
    LocalVariant tmp;
    LocalVariantList vl;
    BuildEntityVariantList(&tmp, &vl, ent);
    LocalStr fn;
    SetShort(&fn.s, "OnDelete", 8);
    sub_1405d3900(MessageManager(), ent, time_ms, &fn.s, &vl.l, timing);
}

// 0x1405f4310
void ResizeScrollerAfterTextboxChanges(VariantListRaw380* vlist) {
    VariantRaw380* v0 = &vlist->v[0];
    // Variant::GetEntity(): an unused Variant becomes a null entity first.
    if (v0->type == 0) {
        void* sig = v0->sig_on_changed;
        v0->type = 6;
        v0->pvoid = nullptr;
        SignalIfAny(v0, sig);
    }
    char* e = static_cast<char*>(v0->pvoid);
    char* parent = *reinterpret_cast<char**>(e + 0xd0);
    void* grandparent = *reinterpret_cast<void**>(parent + 0xd0);
    LocalVariant tmp;
    LocalVariantList vl;
    BuildEntityVariantList(&tmp, &vl, grandparent);
    sub_1405f22e0(&vl.l);
}

// 0x1405f4700
void SetTouchPaddingEntity(void* ent, const std::uint8_t* padding /* CL_Rectf, 16 bytes */) {
    LocalStr n;
    SetShort(&n.s, "touchPadding", 12);
    VariantRaw380* v = sub_1405cfad0(VarDB(ent, 0x78), &n.s);
    std::uint8_t r[16];
    std::memcpy(r, padding, 16);
    void* sig = v->sig_on_changed;
    v->type = 8;
    std::memcpy(v->var, r, 16);
    SignalIfAny(v, sig);
}

// 0x1405f47a0
void SetTouchPaddingEntityZero(void* ent) {
    alignas(16) std::uint8_t zero[16] = {};
    SetTouchPaddingEntity(ent, zero);
}

}  // namespace proton

GB_HOOK(0x1405f30f0, proton::SetTextEntity)
GB_HOOK(0x1405f3260, proton::PulsateColorEntity)
GB_HOOK(0x1405f3410, proton::EnableAllButtonsEntity)
GB_HOOK(0x1405f3840, proton::FadeEntity)
GB_HOOK(0x1405f3ae0, proton::FadeOutEntity)
GB_HOOK(0x1405f3c80, proton::ScaleEntity)
GB_HOOK(0x1405f3f70, proton::KillEntity)
GB_HOOK(0x1405f4310, proton::ResizeScrollerAfterTextboxChanges)
GB_HOOK(0x1405f4700, proton::SetTouchPaddingEntity)
GB_HOOK(0x1405f47a0, proton::SetTouchPaddingEntityZero)
