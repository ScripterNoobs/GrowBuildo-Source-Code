// Batch 395 (pr-0396) pending types and shared inline helpers for
//   src_pending/proton/Entity/TextRenderComponent_pr-0396.cpp
//   src_pending/proton/Entity/TextBoxRenderComponent_pr-0396.cpp
//   src_pending/proton/Entity/InputTextRenderComponent_pr-0396.cpp
//   src_pending/proton/util/Variant_pr-0396.cpp
//   src_pending/proton/Ad/AdProviderFlurry_pr-0396.cpp
//   src_pending/proton/Audio/unknown_pr-0396.cpp
//
// Layouts follow the GCC 16 __cxx11 libstdc++ ABI of the original image.  Only
// bytes touched by converted code are named.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

namespace proton::b395 {

using RawStr = gt::enet::RawString;

// Proton Variant (stride 0x48 inside VariantList).
struct Variant {
    std::int32_t type;               // +0x00 m_type
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid / m_pEnt / m_pComp
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawStr str;                      // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// boost::function<...> temporary {vtable|trivial-bit, storage[3]}.
struct BFn {
    std::uintptr_t vt;
    std::uint64_t st[3];
};
static_assert(sizeof(BFn) == 0x20);

// signals2::connection {px, pn}
struct Conn {
    void* px;
    void* pn;
};

// boost::variant<weak_ptr<trackable_pointee>, weak_ptr<void>, foreign_void_weak_ptr>
// as built inline by slot::track(const trackable&): which + weak_ptr {px, pn}.
struct TrackedVariant {
    std::int32_t which;   // +0x00
    std::uint32_t pad_04; // +0x04
    void* px;             // +0x08
    void* pn;             // +0x10
    std::uint8_t unknown_18[8];
};
static_assert(offsetof(TrackedVariant, px) == 0x08);
static_assert(offsetof(TrackedVariant, pn) == 0x10);

// boost::bind(&C::f, this[, _1]) storage as passed to the slot constructors
// 0x140620c30 / 0x140620dc0: {member fn ptr, this-adjust, object}.
struct BindMF {
    void* fn;
    std::uint64_t adj;
    void* obj;
};

}  // namespace proton::b395

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void sub_140acf650(proton::b395::RawStr* s);                                 // basic_string::_M_dispose
void sub_140075c40(proton::b395::RawStr* s, const char* lit, void* alloc);   // string(const char*, const alloc&)
void sub_140ad2440(proton::b395::RawStr* dst, const proton::b395::RawStr* src);  // basic_string::_M_assign
void* sub_1400883a0(proton::b395::RawStr* s, const char* p, std::uint64_t n);    // string::_M_construct(p, n)
proton::b395::Variant* sub_1405cfad0(void* db, proton::b395::RawStr* name);  // VariantDB::GetVar
proton::b395::Variant* sub_1405cf700(void* db, proton::b395::RawStr* name,
                                     proton::b395::Variant* def);            // VariantDB::GetVarWithDefault
std::uint8_t* sub_1405cff00(void* db, proton::b395::RawStr* name);           // VariantDB::GetFunction
void sub_140622750(proton::b395::Variant* v);                                // Variant::~Variant
void sub_140088ca0(void* sig_impl, proton::b395::Variant* v);                // signal<void(Variant*)> call
void sub_14008d190(void* sig_impl, void* vlist);                             // signal<void(VariantList*)> call
std::uint8_t* sub_140623680(proton::b395::Variant* v);                       // Variant::GetSigOnChanged
void sub_140001ae0(void* pn);                                                // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                              // slot<void(VariantList*)>::~slot
void sub_1400f9330(void* slot);                                              // slot<void(Variant*)>::~slot
void sub_140078310(void* slot);                                              // slot tracked-objects vector dtor
void sub_14010e220(void* src_fn, void* dst_fn);                              // function1<void,Variant*> assign
void sub_1400ab140(void* src_fn, void* dst_fn);                              // function1<void,VariantList*> assign
void sub_140001b10(void* slot, void* trackable);                             // slot::track(const trackable&)
void sub_140088600(void* slot, proton::b395::TrackedVariant* tv);            // tracked-objects push_back
void sub_140088570(proton::b395::TrackedVariant* tv);                        // tracked variant dtor
void sub_1402ef6a0(proton::b395::Conn* c, void* impl, const std::int32_t* group, void* slot);  // signal<void(Variant*)>::connect(group, slot)
void sub_1400972d0(proton::b395::Conn* c, void* impl, const std::int32_t* group, void* slot);  // signal<void(VariantList*)>::connect(group, slot)
void sub_140097750(proton::b395::Conn* c, void* impl, const std::int32_t* group, void* slot);  // signal<void(VariantList*)>::connect(group, slot)
void sub_140620c30(void* slot, const proton::b395::BindMF* b);               // slot<void(VariantList*)>(bind_t)
void sub_140620dc0(void* slot, const proton::b395::BindMF* b);               // slot<void(Variant*)>(bind_t)
std::uint8_t* sub_140008d50();                                               // GetBaseApp()
void sub_14062da20(void* parent);                                            // EntityComponent::OnAdd (.isra: parent only)
}

namespace proton::b395 {

using ManagerFn = void (*)(void* in, void* out, std::int32_t op);

inline void FireChanged(Variant* v) {
    void* sig = v->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Key string: std::string(const char*) temporary.
struct KeyStr {
    RawStr s;
    explicit KeyStr(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    // inline SSO construction (the original stores the bytes directly)
    KeyStr(const char* lit, std::uint64_t n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n);
        s.buf[n] = 0;
        s.n = n;
    }
    ~KeyStr() { DisposeStr(&s); }
    KeyStr(const KeyStr&) = delete;
    KeyStr& operator=(const KeyStr&) = delete;
};

// Temporary Variant passed as the GetVarWithDefault default.
struct VarTemp {
    Variant v;
    explicit VarTemp(std::int32_t type) {
        v.str.p = v.str.buf;
        v.str.buf[0] = 0;
        v.str.n = 0;
        v.sig_on_changed = nullptr;
        v.type = type;
    }
    ~VarTemp() { sub_140622750(&v); }
    VarTemp(const VarTemp&) = delete;
    VarTemp& operator=(const VarTemp&) = delete;
};

// Variant::GetUINT32()/GetFloat(): unset -> type with 32-bit zero, fire.
inline void Ensure32(Variant* v, std::int32_t type) {
    if (v->type == 0) {
        v->type = type;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        FireChanged(v);
    }
}
// Variant::GetVector2(): unset -> type 3 with (0,0), fire.
inline void EnsureVec2(Variant* v) {
    if (v->type == 0) {
        v->type = 3;
        GB_FIELD(std::uint64_t, v->var, 0) = 0;
        FireChanged(v);
    }
}

struct SlotGuard {
    void* slot;
    void (*dtor)(void*);
    ~SlotGuard() { dtor(slot); }
};

inline void BFnDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        ManagerFn m = *reinterpret_cast<ManagerFn*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(storage, storage, 2);
    }
}

struct TmpFnGuard {
    BFn* fn;
    bool armed;
    ~TmpFnGuard() {
        if (armed) BFnDestroy(fn->vt, fn->st);
    }
};

// slot under construction: on unwind destroy its function and tracked vector.
struct PartialSlotGuard {
    std::uint8_t* slot;
    bool armed;
    ~PartialSlotGuard() {
        if (!armed) return;
        BFnDestroy(GB_FIELD(std::uintptr_t, slot, 0x18), slot + 0x20);
        sub_140078310(slot);
    }
};

struct TrackedVariantGuard {
    TrackedVariant* tv;
    ~TrackedVariantGuard() { sub_140088570(tv); }
};

inline void ConnRelease(Conn* c) {
    if (c->pn != nullptr) sub_140001ae0(c->pn);
}

// slot(boost::bind(cb, self, _1)) built in place: zeroed 0x20-byte head, the
// function assigned at +0x18 from a temporary carrying the stored-functor
// vtable `fn_vt` (trivial bit set).
inline void BuildBoundSlot(std::uint8_t* slot, void* self, void* cb, std::uintptr_t fn_vt,
                           void (*assign)(void*, void*)) {
    BFn tmp;
    tmp.st[1] = 0;
    tmp.st[0] = reinterpret_cast<std::uint64_t>(cb);
    tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.vt = fn_vt | 1;
    std::memset(slot, 0, 0x20);
    {
        PartialSlotGuard pg{slot, true};
        TmpFnGuard tg{&tmp, true};
        assign(&tmp, slot + 0x18);
        tg.armed = false;
        pg.armed = false;
    }
    BFnDestroy(tmp.vt, tmp.st);
}

// slot::track(const trackable&) as inlined: copy the trackable's weak_ptr
// (self+0x8), bump the weak count, push it, destroy the temporary.
inline void TrackInline(std::uint8_t* slot, std::uint8_t* trackable) {
    TrackedVariant tv;
    void* px = GB_FIELD(void*, trackable, 0x0);
    void* pn = GB_FIELD(void*, trackable, 0x8);
    if (pn != nullptr) __atomic_fetch_add(&GB_FIELD(std::int32_t, pn, 0xc), 1, __ATOMIC_SEQ_CST);
    tv.px = px;
    tv.pn = pn;
    tv.which = 0;
    TrackedVariantGuard g{&tv};
    sub_140088600(slot, &tv);
}

}  // namespace proton::b395

namespace proton::b395 {

// Proton OSMessage (shared/BaseApp.h), 0x88 bytes = std::deque<OSMessage>
// element stride; BaseApp::m_OSMessages lives at BaseApp +0x7b8 (finish.cur
// at +0x7e8, finish.last at +0x7f8).  Fields +0x04..+0x1b, +0x40 and +0x44
// are copied but never set by this batch (left indeterminate, as in the
// original).
struct OSMessage {
    std::int32_t type;          // +0x00 m_type
    std::uint32_t unknown_04;   // +0x04 (copied with +0x00 as a qword)
    std::uint8_t unknown_08[16];// +0x08 m_x/m_y/m_sizeX/m_sizeY
    float f18;                  // +0x18 m_fontSize
    std::uint32_t unknown_1c;   // +0x1c (not copied)
    RawStr s20;                 // +0x20 m_string
    std::int32_t i40;           // +0x40 m_parm1
    std::uint8_t b44;           // +0x44 m_fullscreen
    std::uint8_t unknown_45[3]; // +0x45 (not copied)
    RawStr s48;                 // +0x48 m_string2
    RawStr s68;                 // +0x68 m_string3
};
static_assert(sizeof(OSMessage) == 0x88);
static_assert(offsetof(OSMessage, f18) == 0x18);
static_assert(offsetof(OSMessage, s20) == 0x20);
static_assert(offsetof(OSMessage, i40) == 0x40);
static_assert(offsetof(OSMessage, b44) == 0x44);
static_assert(offsetof(OSMessage, s48) == 0x48);
static_assert(offsetof(OSMessage, s68) == 0x68);

}  // namespace proton::b395
