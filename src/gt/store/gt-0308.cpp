// Batch gt-0308 (index 307): gt-app functions at 0x140486eb0 .. 0x14048dc40.
//
// Pre-conversion pass. Translated from text/chunks/140486eb0.asm and the
// ida-full Hex-Rays output. The batch belongs to the custom-store self-test
// harness (strings "custom-store-banner-*", "custom-store-confirmation",
// "popup native screenshot written", ...):
//   * container helpers inlined from libstdc++ (vector realloc-append of a
//     0xe0-byte record, uninitialized copy of a 0x80-byte record, the move
//     assignment of a 0x158-byte harness object, a two shared_ptr release),
//   * synthetic touch injection: writes the App touch-state slot at
//     App+0x9b8 (+0x28 per finger) and sends a three-entry Proton VariantList
//     (TYPE_FLOAT 1 = released?0/1, TYPE_VECTOR2 3 = position, TYPE_UINT32 5 =
//     finger) through the signal at App+0x10,
//   * a tap helper (down + up) and a wait loop that pumps the App update.
//
// Left for a dedicated pass (see manifest): the BMP screenshot writer
// 0x140489f40 (inline std::ofstream with original vtables) and the three
// large state machines 0x140487ab0, 0x14048ba10, 0x14048dc40.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_307_types.hpp"

using gt::store::b307::ElemE0;
using gt::store::b307::Elem98;
using gt::store::b307::Obj158;
using gt::store::b307::RawStr;
using gt::store::b307::RawVec;
using gt::store::b307::Rec80;
using gt::store::b307::Variant48;
using gt::store::b307::VecE0;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // string::_M_create
void sub_140ad2440(void* dst, const void* src);                          // string::_M_assign
void sub_140acf650(void* str);                                           // string::~basic_string
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
void sub_140077ce0(void* ctrl);                                          // _Sp_counted_base::_M_release_last_use_cold

// original code
void sub_1400111d0(void* app);                       // App constructor (0x115f0 bytes)
char* sub_140008d50();                               // GetApp()
void sub_140622750(void* variant);                   // Variant::~Variant
void sub_140088ca0(void* sig, void* variant);        // Variant onChanged emit
void sub_14008d190(void* sig, void* variants);       // signal(VariantList*)
void sub_140b6f1c4(void* rec);                       // Rec80 destructor
void sub_1404858c0(void* out_vec2, void* a, void* b);
std::uint64_t sub_1403c2700(void* p);
void sub_1402c4260();
std::int64_t sub_140acb700();
void sub_140aa6080(std::uint64_t a, std::uint64_t b);
void sub_14048b330(float x, float y, std::uint8_t down, std::int32_t finger);  // InjectTouchFinger (this file)
void sub_1405d1960(void* p);
void sub_1405d8400(void* p);
}

namespace gt::store {
namespace {

struct DeleteGuard {
    void* p;
    std::uint64_t size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

// Lazily constructed application singleton (pointer variable reached through
// the .refptr slot at 0x140d04b70).
inline char* App() {
    void** slot = GB_G(void**, 0x140d04b70);
    char* app = static_cast<char*>(*slot);
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *slot = app;
    }
    return app;
}

// _Sp_counted_base::_M_release (combined use/weak count fast path).
inline void ReleaseCtrl(void* ctrl) {
    if (*reinterpret_cast<std::uint64_t*>(static_cast<char*>(ctrl) + 8) == 0x100000001ull) {
        *reinterpret_cast<std::uint64_t*>(static_cast<char*>(ctrl) + 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1,
                                  __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// basic_string move construction (inline libstdc++ form).
inline void MoveConstructStr(RawStr* d, RawStr* s) {
    d->p = d->buf;
    if (s->p == s->buf) {
        std::memcpy(d->buf, s->buf, static_cast<std::uint32_t>(s->len + 1));
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->len = s->len;
}

// basic_string copy construction (inline libstdc++ form, 0x140487840).
inline void CopyConstructStr(RawStr* d, const RawStr* s) {
    d->p = d->buf;
    const char* src = s->p;
    std::uint64_t n = s->len;
    char* dp = d->buf;
    if (n > 0xf) {
        dp = sub_140ad2550(d, &n, 0);
        d->p = dp;
        d->cap = n;
    }
    std::uint64_t len;
    if (n == 0) {
        dp[0] = src[0];
        len = n;
    } else {
        len = ~0ull;
        if (n + 1 != 0) {
            std::memcpy(dp, src, n + 1);
            len = n;
        }
    }
    d->len = len;
}

// basic_string move assignment (inline libstdc++ form, 0x14048a710).
inline void MoveAssignStr(void* dobj, RawStr* d, void* sobj, RawStr* s) {
    char* dp = d->p;
    char* sp = s->p;
    char* term;
    bool copy = false;
    if (dp == d->buf) {
        if (sp != s->buf) {
            d->p = sp;
            d->len = s->len;
            d->cap = s->cap;
            s->p = s->buf;
            term = s->buf;
        } else {
            copy = true;
        }
    } else if (sp != s->buf) {
        std::uint64_t old_cap = d->cap;
        d->p = sp;
        d->len = s->len;
        d->cap = s->cap;
        if (dp != nullptr) {
            s->p = dp;
            s->cap = old_cap;
            term = dp;
        } else {
            s->p = s->buf;
            term = s->buf;
        }
    } else {
        copy = true;
    }
    if (copy) {
        if (sobj == dobj) {
            term = s->buf;
        } else {
            std::uint64_t n = s->len;
            if (n != 0) {
                if (n == 1)
                    dp[0] = s->buf[0];
                else
                    std::memcpy(dp, s->buf, static_cast<std::uint32_t>(n));
                dp = d->p;
                n = s->len;
            }
            dp[n] = 0;
            term = s->p;
            d->len = n;
        }
    }
    term[0] = 0;
    s->len = 0;
}

inline void MoveAssignVec(RawVec* d, RawVec* s) {
    std::uint8_t* old_begin = d->begin;
    std::uint8_t* old_cap = d->cap;
    d->begin = s->begin;
    d->end = s->end;
    d->cap = s->cap;
    s->begin = nullptr;
    s->end = nullptr;
    s->cap = nullptr;
    if (old_begin != nullptr) sub_140af1ff0(old_begin, static_cast<std::uint64_t>(old_cap - old_begin));
}

inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Variant::operator= as inlined in the touch helpers: data copy, string
// assign, then onChanged on the destination.
inline void AssignVariant(Variant48* dst, const Variant48* src) {
    dst->type = src->type;
    dst->ptr8 = src->ptr8;
    std::memcpy(dst->data10, src->data10, 16);
    sub_140ad2440(&dst->str, &src->str);
    if (dst->sig != nullptr) sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(dst->sig) + 8), dst);
}

inline void InitVariantEmpty(Variant48* v) {
    v->str.p = v->str.buf;
    v->str.len = 0;
    v->str.buf[0] = 0;
    v->sig = nullptr;
}

// Shared body of 0x14048ae20 / 0x14048b330.
inline void InjectTouch(float x, float y, std::uint8_t down, std::uint64_t state_off, std::int32_t finger) {
    char* app = sub_140008d50();
    char* st = *reinterpret_cast<char**>(app + 0x9b8) + state_off;
    std::uint64_t old_xy;
    std::memcpy(&old_xy, st + 4, 8);
    float xy[2] = {x, y};
    std::memcpy(st + 4, xy, 8);
    std::memcpy(st + 0xc, &old_xy, 8);
    float released;
    if (down != 0) {
        *reinterpret_cast<std::uint16_t*>(st) = 0;
        std::memset(st + 0x18, 0, 16);
        released = 0.0f;
    } else {
        const float m1 = GB_G(float, 0x140c63420);  // -1.0f
        float four[4] = {m1, m1, m1, m1};
        std::memcpy(st + 4, four, 16);
        released = GB_G(float, 0x140c63348);        // 1.0f
    }
    st[2] = static_cast<char>(down);

    Variant48 t30, t80, td0;
    Variant48 list[8];
    InitVariantEmpty(&t30);
    t30.type = 1;
    std::memcpy(t30.data10, &released, 4);
    InitVariantEmpty(&t80);
    t80.type = 3;
    std::memcpy(t80.data10, xy, 8);
    InitVariantEmpty(&td0);
    td0.type = 5;
    std::memcpy(td0.data10, &finger, 4);
    for (int j = 0; j < 8; ++j) {
        InitVariantEmpty(&list[j]);
        if (j >= 3) list[j].type = 0;
    }

    struct TempsGuard {
        Variant48* a;
        Variant48* b;
        Variant48* c;
        bool armed = true;
        ~TempsGuard() {
            if (armed) {
                sub_140622750(c);
                sub_140622750(b);
                sub_140622750(a);
            }
        }
    } tg{&t30, &t80, &td0};
    struct ListGuard {
        Variant48* l;
        bool armed = true;
        ~ListGuard() {
            if (armed)
                for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
        }
    } lg{list};

    AssignVariant(&list[0], &t30);
    AssignVariant(&list[1], &t80);
    AssignVariant(&list[2], &td0);
    tg.armed = false;
    sub_140622750(&td0);
    sub_140622750(&t80);
    sub_140622750(&t30);
    char* app2 = sub_140008d50();
    sub_14008d190(*reinterpret_cast<void**>(app2 + 0x10), list);
    lg.armed = false;
    for (int j = 7; j >= 0; --j) sub_140622750(&list[j]);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140486eb0: std::vector<ElemE0>::_M_realloc_append(ElemE0&&).
void VecE0_ReallocAppend(VecE0* v, ElemE0* x) {
    ElemE0* old_end = v->end;
    ElemE0* old_begin = v->begin;
    const std::int64_t bytes =
        reinterpret_cast<char*>(old_end) - reinterpret_cast<char*>(old_begin);
    const std::uint64_t n = static_cast<std::uint64_t>(bytes >> 5) * 0x6db6db6db6db6db7ull;
    if (n == 0x92492492492492ull) sub_140b99a30(GB_GP(const char, 0x140c61206));  // "vector::_M_realloc_append"
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t cap = grow + n;
    if (cap > 0x92492492492492ull) cap = 0x92492492492492ull;
    const std::uint64_t alloc_bytes = cap * 0xe0;
    char* mem = static_cast<char*>(sub_140af2030(alloc_bytes));
    ElemE0* nb = reinterpret_cast<ElemE0*>(mem);

    // construct the new element (moved from *x)
    ElemE0* ne = reinterpret_cast<ElemE0*>(mem + bytes);
    ne->i0 = x->i0;
    std::memcpy(ne->b8, x->b8, 0x60);
    ne->b68 = x->b68;
    std::memcpy(ne->b70, x->b70, 16);
    ne->q80 = x->q80;
    ne->i88 = x->i88;
    ne->i8c = x->i8c;
    ne->q90 = x->q90;
    ne->i98 = x->i98;
    MoveConstructStr(&ne->sa0, &x->sa0);
    x->sa0.p = x->sa0.buf;
    x->sa0.buf[0] = 0;
    x->sa0.len = 0;
    MoveConstructStr(&ne->sc0, &x->sc0);
    x->sc0.p = x->sc0.buf;
    x->sc0.buf[0] = 0;
    x->sc0.len = 0;

    // relocate the old elements
    ElemE0* d = nb;
    for (ElemE0* s = old_begin; s != old_end; ++s, ++d) {
        d->i0 = s->i0;
        std::memcpy(d->b8, s->b8, 0x60);
        d->b68 = s->b68;
        std::memcpy(d->b70, s->b70, 16);
        d->q80 = s->q80;
        d->i88 = s->i88;
        d->i8c = s->i8c;
        d->q90 = s->q90;
        d->i98 = s->i98;
        MoveConstructStr(&d->sa0, &s->sa0);
        s->sa0.p = s->sa0.buf;
        s->sa0.buf[0] = 0;
        s->sa0.len = 0;
        MoveConstructStr(&d->sc0, &s->sc0);
        DisposeStr(&s->sa0);
    }
    ElemE0* new_end = d + 1;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                           reinterpret_cast<char*>(old_begin)));
    v->begin = nb;
    v->end = new_end;
    v->cap = reinterpret_cast<ElemE0*>(mem + alloc_bytes);
}

// ---------------------------------------------------------------------------
// 0x140487840: std::__uninitialized_copy<Rec80>(first, last, out).
Rec80* Rec80_UninitCopy(const Rec80* first, const Rec80* last, Rec80* out) {
    if (first == last) return out;
    struct Guard {
        Rec80* begin;
        Rec80* cur;
        RawStr* built[2];
        int nbuilt = 0;
        bool armed = true;
        ~Guard() {
            if (!armed) return;
            for (int i = nbuilt - 1; i >= 0; --i) sub_140acf650(built[i]);
            for (Rec80* p = begin; p != cur; ++p) sub_140b6f1c4(p);
        }
    } g{out, out, {nullptr, nullptr}};
    const Rec80* s = first;
    Rec80* d = out;
    do {
        g.cur = d;
        g.nbuilt = 0;
        d->q0 = s->q0;
        CopyConstructStr(&d->s8, &s->s8);
        g.built[0] = &d->s8;
        g.nbuilt = 1;
        CopyConstructStr(&d->s28, &s->s28);
        g.built[1] = &d->s28;
        g.nbuilt = 2;
        CopyConstructStr(&d->s48, &s->s48);
        d->i68 = s->i68;
        d->q70 = s->q70;
        d->i78 = s->i78;
        ++s;
        ++d;
    } while (last != s);
    g.armed = false;
    return d;
}

// ---------------------------------------------------------------------------
// 0x14048a710: Obj158 move assignment (*d = std::move(*s)).
void Obj158_MoveAssign(Obj158* d, Obj158* s) {
    std::memcpy(d->head, s->head, 0x98);
    MoveAssignVec(&d->v98, &s->v98);
    d->bb0 = s->bb0;
    MoveAssignStr(d, &d->sb8, s, &s->sb8);
    d->qd8 = s->qd8;
    d->qe0 = s->qe0;
    d->qe8 = s->qe8;
    d->qf0 = s->qf0;
    MoveAssignVec(&d->vf8, &s->vf8);
    MoveAssignVec(&d->v110, &s->v110);

    Elem98* ob = d->v128_begin;
    Elem98* oe = d->v128_end;
    Elem98* oc = d->v128_cap;
    d->v128_begin = s->v128_begin;
    d->v128_end = s->v128_end;
    d->v128_cap = s->v128_cap;
    s->v128_begin = nullptr;
    s->v128_end = nullptr;
    s->v128_cap = nullptr;
    for (Elem98* e = ob; e != oe; ++e) {
        DisposeStr(&e->s78);
        DisposeStr(&e->s58);
        DisposeStr(&e->s20);
        DisposeStr(&e->s0);
    }
    if (ob != nullptr)
        sub_140af1ff0(ob, static_cast<std::uint64_t>(reinterpret_cast<char*>(oc) - reinterpret_cast<char*>(ob)));

    d->i140 = s->i140;
    d->i144 = s->i144;
    void* nsp = s->sp148;
    void* nctrl = s->ctrl150;
    s->sp148 = nullptr;
    s->ctrl150 = nullptr;
    void* old_ctrl = d->ctrl150;
    d->sp148 = nsp;
    d->ctrl150 = nctrl;
    if (old_ctrl != nullptr) ReleaseCtrl(old_ctrl);
}

// ---------------------------------------------------------------------------
// 0x14048ad30: release the shared_ptr control blocks at +0x28 and +0x18.
void ReleaseSharedPair(void* self) {
    void* c28 = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x28);
    if (c28 != nullptr) ReleaseCtrl(c28);
    void* c18 = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x18);
    if (c18 != nullptr) ReleaseCtrl(c18);
}

// ---------------------------------------------------------------------------
// 0x14048ae20: inject a touch event for finger 0.
void InjectTouchFinger0(float x, float y, std::uint8_t down) {
    InjectTouch(x, y, down, 0, 0);
}

// 0x14048b330: inject a touch event for a finger (state slot +0x28 when finger != 0).
void InjectTouchFinger(float x, float y, std::uint8_t down, std::int32_t finger) {
    const std::uint64_t off =
        (0ull - static_cast<std::uint64_t>(static_cast<std::uint32_t>(finger))) & 0x28ull;
    InjectTouch(x, y, down, off, finger);
}

// ---------------------------------------------------------------------------
// 0x14048b850: tap (down + up for finger 0) at the position from sub_1404858c0,
// then pump once.
std::uint64_t TapAt(void* a1, void* a2) {
    float pos[2];
    sub_1404858c0(pos, a1, a2);
    const float x = pos[0];
    const float y = pos[1];
    sub_14048b330(x, y, 1, 0);
    sub_14048b330(x, y, 0, 0);
    return sub_1403c2700(a1);
}

// ---------------------------------------------------------------------------
// 0x14048b8c0: reset the finger-0 touch state slot; returns the slot.
void* ResetTouchState0() {
    sub_1402c4260();
    char* app = App();
    char* st = *reinterpret_cast<char**>(app + 0x9b8);
    const float m1 = GB_G(float, 0x140c63420);  // -1.0f
    float four[4] = {m1, m1, m1, m1};
    std::memcpy(st + 4, four, 16);
    st[2] = 0;
    *reinterpret_cast<std::uint16_t*>(st) = 0;
    std::memset(st + 0x18, 0, 16);
    return st;
}

// ---------------------------------------------------------------------------
// 0x14048b950: pump the App for 280000000 clock units (sleeping 4000000 per step).
std::uint64_t PumpFor280M(void* a1) {
    const std::int64_t deadline = sub_140acb700() + 280000000;
    void* r12 = GB_G(void*, 0x140d04a50);  // .refptr -> 0x140dec280
    do {
        char* app = App();
        sub_1405d1960(app + 0x1c0);
        sub_1405d8400(r12);
        sub_1403c2700(a1);
        sub_140aa6080(0, 4000000);
    } while (deadline > sub_140acb700());
    return sub_1403c2700(a1);
}

}  // namespace gt::store

GB_HOOK(0x140486eb0, gt::store::VecE0_ReallocAppend)
GB_HOOK(0x140487840, gt::store::Rec80_UninitCopy)
GB_HOOK(0x14048a710, gt::store::Obj158_MoveAssign)
GB_HOOK(0x14048ad30, gt::store::ReleaseSharedPair)
GB_HOOK(0x14048ae20, gt::store::InjectTouchFinger0)
GB_HOOK(0x14048b330, gt::store::InjectTouchFinger)
GB_HOOK(0x14048b850, gt::store::TapAt)
GB_HOOK(0x14048b8c0, gt::store::ResetTouchState0)
GB_HOOK(0x14048b950, gt::store::PumpFor280M)
