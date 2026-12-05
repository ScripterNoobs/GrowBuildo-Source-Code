// Batch pr-0393 (batch index 392): Proton shared/Entity/SliderComponent.cpp
//
//   0x1406171c0  SliderComponent::OnAdd(Entity* pEnt)
//
// Translated from the disassembly (rebuild-asm chunk 14060bdd0.asm, line 9862);
// Hex-Rays (18 warnings) and upstream Proton used as hints.  Inlined:
// EntityComponent::OnAdd (m_parent store), the Variant(...) default temporaries,
// Variant::GetVector2/GetUINT32/GetFloat/GetEntity, and the two
// boost::signals connects (boost::bind(&SliderComponent::X, this, _1) stored as a
// trivially-copyable boost::function, slot.track(this), signal.connect).  The
// guards reproduce the original landing pads (key string, Variant temporary,
// boost::function temporary, partially built slot, complete slot).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_392_types.hpp"

extern "C" {
void sub_140acf650(gt::enet::RawString* s);                                   // string::_M_dispose
void sub_140075c40(gt::enet::RawString* s, const char* p, const void* alloc); // string(const char*, alloc)
proton::VariantRaw392* sub_1405cfad0(void* db, gt::enet::RawString* name);    // VariantDB::GetVar
proton::VariantRaw392* sub_1405cf700(void* db, gt::enet::RawString* name,
                                     proton::VariantRaw392* def);             // VariantDB::GetVarWithDefault
void sub_140622750(proton::VariantRaw392* v);                                 // Variant::~Variant
void sub_140088ca0(void* sig_impl, void* variant);                            // Variant onChanged signal call
void* sub_140623680(proton::VariantRaw392* v);                                // Variant::GetSigOnChanged
void* sub_1405cff00(void* db, gt::enet::RawString* name);                     // VariantDB::GetFunction
void sub_14010e220(void* src_fn, void* dst_fn);                               // boost::function<void(Variant*)> move-assign
void sub_1400ab140(void* src_fn, void* dst_fn);                               // boost::function<void(VariantList*)> move-assign
void sub_140001b10(void* slot, void* trackable);                              // slot::track(trackable)
void sub_14010eac0(void* conn, void* sig_impl, void* slot);                   // signal<void(Variant*)>::connect
void sub_140097750(void* conn, void* sig_impl, const std::int32_t* group, void* slot); // signal<void(VariantList*)>::connect(group, slot)
void sub_140001ae0(void* pn);                                                 // connection weak_count release
void sub_1400f9330(void* slot);                                               // slot<void(Variant*)>::~slot
void sub_1400040b0(void* slot);                                               // slot<void(VariantList*)>::~slot
void sub_140078310(void* slot);                                               // slot tracked-vector dtor
void sub_140614e10();                                                         // SliderComponent::OnProgressChanged
void sub_1406152a0();                                                         // SliderComponent::OnInput
}

namespace proton {

using gt::enet::RawString;

namespace {

using FnManager = void (*)(void* dst, void* src, int op);

struct LocalStr392S {
    RawString s;
    LocalStr392S() { s.p = s.buf; }
    ~LocalStr392S() { sub_140acf650(&s); }
    LocalStr392S(const LocalStr392S&) = delete;
    LocalStr392S& operator=(const LocalStr392S&) = delete;
};

struct LocalVariant392S {
    VariantRaw392 v;
    ~LocalVariant392S() { sub_140622750(&v); }
};

inline void SetShort(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

inline void InitVariant(VariantRaw392* v, std::int32_t type) {
    v->str.p = v->str.buf;
    v->str.buf[0] = 0;
    v->str.n = 0;
    v->sig_on_changed = nullptr;
    v->type = type;
}

template <typename T>
inline T& At(void* p, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

inline void CallSig(void* sig, VariantRaw392* v) {
    sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
}

// Lazily typed Variant value pointer (GetVector2 / GetUINT32 / GetFloat):
// type 0 becomes `type` with a zero value of `width` bytes, then onChanged fires.
inline void* TypedValue(VariantRaw392* r, std::int32_t type, bool qword) {
    if (r->type == 0) {
        r->type = type;
        if (qword)
            At<std::uint64_t>(r->var, 0) = 0;
        else
            At<std::uint32_t>(r->var, 0) = 0;
        void* sig = r->sig_on_changed;
        if (sig != nullptr) CallSig(sig, r);
    }
    return r->var;
}

inline void DestroyFn(std::uint64_t* f) {
    std::uint64_t vt = f[0];
    if (vt != 0 && (vt & 1) == 0) {
        FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
        if (m != nullptr) m(f + 1, f + 1, 2);
    }
}

// slot layout: [0..2] tracked-object vector, [3] boost::function vtable, [4..] storage.
struct SlotGuard392 {
    std::uint64_t* s;
    void (*full_dtor)(void*);
    int phase;   // 1: function being assigned, 2: complete slot, 0: done
    ~SlotGuard392() {
        if (phase == 2) {
            full_dtor(s);
        } else if (phase == 1) {
            DestroyFn(s + 3);
            sub_140078310(s);
        }
    }
};

struct FnGuard392 {
    std::uint64_t* f;
    ~FnGuard392() { DestroyFn(f); }
};

}  // namespace

// 0x1406171c0
void SliderComponent_OnAdd(void* self, void* pEnt) {
    At<void*>(self, 0x38) = pEnt;                 // EntityComponent::OnAdd
    At<std::uint64_t>(self, 0xe0) = 0;            // m_pClickStartPos = CL_Vec2f(0,0)
    At<std::uint8_t>(self, 0xe8) = 0;             // m_sliderButtonSelected

    {   // m_pPos2d = &GetParent()->GetVar("pos2d")->GetVector2();
        LocalStr392S key;
        SetShort(&key.s, "pos2d", 5);
        VariantRaw392* r = sub_1405cfad0(static_cast<char*>(pEnt) + 0x78, &key.s);
        At<void*>(self, 0x98) = TypedValue(r, 3, true);
    }
    {   // m_pSize2d
        void* parent = At<void*>(self, 0x38);
        LocalStr392S key;
        SetShort(&key.s, "size2d", 6);
        VariantRaw392* r = sub_1405cfad0(static_cast<char*>(parent) + 0x78, &key.s);
        At<void*>(self, 0xa0) = TypedValue(r, 3, true);
    }
    {   // m_pColor
        void* parent = At<void*>(self, 0x38);
        LocalVariant392S dv;
        InitVariant(&dv.v, 5);
        At<std::uint32_t>(dv.v.var, 0) = 0xffffffffu;
        LocalStr392S key;
        SetShort(&key.s, "color", 5);
        VariantRaw392* r = sub_1405cf700(static_cast<char*>(parent) + 0x78, &key.s, &dv.v);
        At<void*>(self, 0xb0) = TypedValue(r, 5, false);
    }
    {   // m_pColorMod
        LocalVariant392S dv;
        LocalStr392S key;
        SetShort(&key.s, "colorMod", 8);
        void* parent = At<void*>(self, 0x38);
        InitVariant(&dv.v, 5);
        At<std::uint32_t>(dv.v.var, 0) = 0xffffffffu;
        VariantRaw392* r = sub_1405cf700(static_cast<char*>(parent) + 0x78, &key.s, &dv.v);
        At<void*>(self, 0xb8) = TypedValue(r, 5, false);
    }
    {   // m_pAlpha
        void* parent = At<void*>(self, 0x38);
        LocalVariant392S dv;
        InitVariant(&dv.v, 1);
        At<float>(dv.v.var, 0) = 1.0f;
        char alloc;
        LocalStr392S key;
        sub_140075c40(&key.s, GB_GP(const char, 0x140c90f24), &alloc);   // "alpha"
        VariantRaw392* r = sub_1405cf700(static_cast<char*>(parent) + 0x78, &key.s, &dv.v);
        At<void*>(self, 0xa8) = TypedValue(r, 1, false);
    }
    {   // m_pSliderButton = GetVarWithDefault("sliderButton", (Entity*)NULL)->GetEntity();
        void* parent = At<void*>(self, 0x38);
        LocalVariant392S dv;
        InitVariant(&dv.v, 6);
        dv.v.pvoid = nullptr;
        char alloc;
        LocalStr392S key;
        sub_140075c40(&key.s, GB_GP(const char, 0x140c90e60), &alloc);   // "sliderButton"
        VariantRaw392* r = sub_1405cf700(static_cast<char*>(parent) + 0x78, &key.s, &dv.v);
        void* ent;
        if (r->type == 0) {
            void* sig = r->sig_on_changed;
            r->type = 6;
            r->pvoid = nullptr;
            if (sig != nullptr) {
                CallSig(sig, r);
                ent = r->pvoid;
            } else {
                ent = sig;
            }
        } else {
            ent = r->pvoid;
        }
        At<void*>(self, 0xd8) = ent;
    }
    void* ownDb = static_cast<char*>(self) + 0x40;
    {   // m_pProgress
        LocalVariant392S dv;
        InitVariant(&dv.v, 1);
        At<float>(dv.v.var, 0) = 0.0f;
        char alloc;
        LocalStr392S key;
        sub_140075c40(&key.s, GB_GP(const char, 0x140c90f2a), &alloc);   // "progress"
        VariantRaw392* r = sub_1405cf700(ownDb, &key.s, &dv.v);
        At<void*>(self, 0xc8) = TypedValue(r, 1, false);
    }
    {   // m_pVertical
        LocalVariant392S dv;
        InitVariant(&dv.v, 5);
        At<std::uint32_t>(dv.v.var, 0) = 0;
        char alloc;
        LocalStr392S key;
        sub_140075c40(&key.s, GB_GP(const char, 0x140c90f33), &alloc);   // "vertical"
        VariantRaw392* r = sub_1405cf700(ownDb, &key.s, &dv.v);
        At<void*>(self, 0xd0) = TypedValue(r, 5, false);
    }

    void* trackable = static_cast<char*>(self) + 8;

    {   // GetVar("progress")->GetSigOnChanged()->connect(bind(&OnProgressChanged, this, _1));
        char alloc;
        LocalStr392S key;
        sub_140075c40(&key.s, GB_GP(const char, 0x140c90f2a), &alloc);   // "progress"
        VariantRaw392* v = sub_1405cfad0(ownDb, &key.s);
        void* sig = sub_140623680(v);

        alignas(16) std::uint64_t slot[10];
        slot[0] = 0;
        slot[1] = 0;
        slot[2] = 0;
        slot[3] = 0;
        SlotGuard392 g_slot{slot, &sub_1400f9330, 1};
        {
            alignas(16) std::uint64_t f[4];
            f[2] = 0;
            f[1] = reinterpret_cast<std::uint64_t>(&::sub_140614e10);
            f[3] = reinterpret_cast<std::uint64_t>(self);
            f[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c91780)) | 1;
            FnGuard392 g_fn{f};
            sub_14010e220(f, slot + 3);
        }
        g_slot.phase = 2;
        sub_140001b10(slot, trackable);
        {
            alignas(16) std::uint64_t conn[2];
            sub_14010eac0(conn, *reinterpret_cast<void**>(static_cast<char*>(sig) + 8), slot);
            if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
        }
        g_slot.phase = 0;
        sub_1400f9330(slot);
    }
    {   // GetParent()->GetFunction("OnInput")->sig_function.connect(1, bind(&OnInput, this, _1));
        void* parent = At<void*>(self, 0x38);
        char alloc;
        LocalStr392S key;
        sub_140075c40(&key.s, GB_GP(const char, 0x140c90f3c), &alloc);   // "OnInput"
        void* fo = sub_1405cff00(static_cast<char*>(parent) + 0x78, &key.s);

        alignas(16) std::uint64_t slot[10];
        slot[0] = 0;
        slot[1] = 0;
        slot[2] = 0;
        slot[3] = 0;
        SlotGuard392 g_slot{slot, &sub_1400040b0, 1};
        {
            alignas(16) std::uint64_t f[4];
            f[2] = 0;
            f[1] = reinterpret_cast<std::uint64_t>(&::sub_1406152a0);
            f[3] = reinterpret_cast<std::uint64_t>(self);
            f[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c91790)) | 1;
            FnGuard392 g_fn{f};
            sub_1400ab140(f, slot + 3);
        }
        g_slot.phase = 2;
        sub_140001b10(slot, trackable);
        {
            alignas(16) std::uint64_t conn[2];
            std::int32_t group = 1;
            sub_140097750(conn, At<void*>(fo, 0x18), &group, slot);
            if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
        }
        g_slot.phase = 0;
        sub_1400040b0(slot);
    }
}

}  // namespace proton

GB_HOOK(0x1406171c0, proton::SliderComponent_OnAdd)
