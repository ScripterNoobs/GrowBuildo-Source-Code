// Batch pr-0057 (index 56): Proton SDK engine functions 0x1400fa230..0x1400fb8af
// ("menus / HUD / GUI components"), translated from the original disassembly
// (out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// None of these match an upstream Proton function 1:1 (the closest relatives
// are shared/Entity/SliderComponent.cpp, Button2DComponent.cpp and
// InputTextRenderComponent.cpp), so the file is "unknown" and the functions
// keep their sub_<va> names.
//
//   0x1400fa230  sends OnUpdate + "InputTextRender"/CloseKeyboard to the global
//                entity at *0x140d09970 with an empty 8-entry VariantList, then
//                calls 0x1405c3fb0(0).
//   0x1400fa5c0  slider-like component OnAdd(Entity* parent): caches the
//                "sliderButton" entity, connects "progress" OnChanged
//                (0x1400f7c80) and the parent's OnInput (0x1400fabf0), then places
//                the button at progress * size.x.
//   0x1400fabf0  that component's OnInput(VariantList*): touch-drag of the button.
//   0x1400fb290  button-like component OnInput(VariantList*): forwards the input
//                to one of two entities via 0x1405ec030 ("OnInput", "pos2d").
//   0x1400fb4a0  same component, update tick (sets +0x71 after 500 ms when no
//                modal UI is up).
//   0x1400fb620  same component, activates the +0x28 entity.
//   0x1400fb6b0  same component, activates the +0x30 entity (opens the URL
//                stored at +0x78 when the clicked entity is named "url").
//
// Layouts used through GB_FIELD-style access (no shared owner yet):
//   Variant (0x48): +0x00 type (1 float, 3 vec2, 5 uint32, 6 entity, 8 rect),
//                   +0x08 entity pointer, +0x10 value, +0x20 std::string,
//                   +0x40 on-changed signal holder (signal object at +0x08).
//   VariantList: Variant[8] (Get(n) = +0x48 * n).
//   Entity: +0x28 std::string name, +0x78 VariantDB (vars), component +0x40 VariantDB.
//   FunctionObject (GetFunction result): signal at +0x18.
//   BaseApp (0x140008d50()): +0x9b8 touch array (TouchTrackInfo, stride 40,
//                12 entries; +0x00 handled flag, +0x18 entity that handled it).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_inventory.hpp>

using gt::enet::RawString;
using gt::inventory::Vec2f;

extern "C" {
void sub_140088ca0(void* sig, void* variant);                 // signal(Variant*) on change
void* sub_1405cfad0(void* db, void* name);                    // VariantDB::GetVar
void* sub_1405cf700(void* db, void* name, void* def);         // VariantDB::GetVarWithDefault
void* sub_1405cff00(void* db, void* name);                    // VariantDB::GetFunction
void sub_14008d190(void* sig, void* vlist);                   // signal(VariantList*)
void* sub_1405e98f0(void* ent, void* name);                   // Entity::GetComponentByName
void sub_1405c3fb0(int v);
void sub_140622750(void* variant);                            // Variant::~Variant
void sub_140af1ff0(void* p, std::uint64_t n);                 // operator delete(void*, size_t)
void sub_140acf650(void* s);                                  // std::string::_M_dispose
void sub_140075c40(void* s, const char* lit, void* alloc);    // std::string(const char*, alloc)
void* sub_140ad2550(void* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create

void* sub_140623680(void* variant);                           // Variant::GetSigOnChanged
void sub_14010e220(void* src_fn, void* dst_fn);               // boost::function move/assign
void sub_1400ab140(void* src_fn, void* dst_fn);               // boost::function move/assign
void sub_140001b10(void* slot, void* trackable);              // slot.track(...)
void sub_14010eac0(void* out_conn, void* signal, void* slot);           // signal.connect(slot)
void sub_140097750(void* out_conn, void* signal, int* group, void* slot);  // connect(group, slot)
void sub_1400f9330(void* slot);                               // ~slot (Variant* signature)
void sub_1400040b0(void* slot);                               // ~slot (VariantList* signature)
void sub_140078310(void* tracked_vec);                        // ~vector<tracked variant>
void sub_1400014a0(void* counted);                            // sp_counted_base::destroy (default)
void sub_1400f7c80();                                         // bound: OnProgressChanged
void sub_1400fabf0();                                         // bound: OnInput (this batch)
void sub_1405faaa0(void* out, void* ent);                     // GetPos2DEntity
void sub_1405fa930(void* out, void* ent);                     // GetSize2DEntity
void sub_1405fab70(void* ent, void* pos);                     // SetPos2DEntity
char* sub_140008d50();                                        // GetApp
int sub_1405f3040(void* ent);                                 // GetAlignment2DEntity
void sub_1405c0e40(void* out, void* size, int alignment);     // GetAlignmentOffset
std::uint32_t sub_1400eeb70();                                // GetTick
void sub_1405ec030(void* ent, void* fn_name, void* vlist, void* var_name);
std::uint8_t sub_1402ad130(void* p);
void sub_1400f98c0(void* self);
void sub_1405f1340(void* ent);
void sub_1405ed760(void* ent, int v);
int sub_1405bf190();
void sub_1405f3ae0(void* ent, int a, int b, int c, int d);
void sub_1404616a0(void* p);
void sub_1400883a0(void* s, void* a, void* b);
void sub_140616650(void* s);
}

namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* P(void* base, std::uintptr_t off) { return static_cast<char*>(base) + off; }

// Inline std::string construction from a literal (SSO, original stores the
// bytes with immediate moves).
inline void InitLit(RawString* s, const char* lit, std::size_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}
// Inlined ~std::string (normal path).
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Landing pad of a local std::string: _M_dispose on unwind only.
struct StrUnwind {
    RawString* s;
    bool armed;
    ~StrUnwind() {
        if (armed) sub_140acf650(s);
    }
};
// Landing pad of a local Variant: ~Variant on unwind only.
struct VariantUnwind {
    void* v;
    bool armed;
    ~VariantUnwind() {
        if (armed) sub_140622750(v);
    }
};

// Inline boost::function destructor (vtable at +0, functor storage at +8):
// a non-trivial manager is called with destroy_functor_tag (2).
inline void BoostFnDestroy(void* fn) {
    std::uintptr_t vt = F<std::uintptr_t>(fn, 0);
    if (vt == 0 || (vt & 1) != 0) return;
    using Mgr = void (*)(void*, void*, int);
    Mgr m = *reinterpret_cast<Mgr*>(vt & ~static_cast<std::uintptr_t>(1));
    if (m != nullptr) m(P(fn, 8), P(fn, 8), 2);
}
struct BoostFnUnwind {
    void* fn;
    bool armed;
    ~BoostFnUnwind() {
        if (armed) BoostFnDestroy(fn);
    }
};

// Landing pads of a local boost::signals2 slot: before it is complete the
// pads destroy its function and tracked vector by hand, afterwards they call
// the out-of-line slot destructor.
struct SlotUnwind {
    void* slot;
    void (*full_dtor)(void*);
    int stage;  // 0 = disarmed, 1 = partial, 2 = full
    ~SlotUnwind() {
        if (stage == 1) {
            BoostFnDestroy(P(slot, 0x18));
            sub_140078310(slot);
        } else if (stage == 2) {
            full_dtor(slot);
        }
    }
};

// ~boost::signals2::connection: weak_ptr release of the connection body.
inline void WeakRelease(void* pn) {
    if (pn == nullptr) return;
    if (__atomic_sub_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    void** vt = F<void**>(pn, 0);
    using Fn = void (*)(void*);
    Fn destroy = reinterpret_cast<Fn>(vt[3]);
    if (destroy == &sub_1400014a0)
        reinterpret_cast<Fn>(vt[1])(pn);
    else
        destroy(pn);
}

// Default-constructed Variant (type 0, empty string, no signal).
inline void VariantInitEmpty(void* v) {
    F<std::int32_t>(v, 0) = 0;
    RawString* s = reinterpret_cast<RawString*>(P(v, 0x20));
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
    F<void*>(v, 0x40) = nullptr;
}

// The 8-entry VariantList of 0x1400fa230; its Variants are destroyed back to
// front on both the normal and the unwind path.
struct VariantList8 {
    alignas(16) std::uint8_t v[8 * 0x48];
    ~VariantList8() {
        std::uint8_t* p = v + 8 * 0x48;
        do {
            p -= 0x48;
            sub_140622750(p);
        } while (p != v);
    }
};

}  // namespace

namespace proton {

// ---------------------------------------------------------------------------
// 0x1400fa230
void sub_1400fa230() {
    void* ent = **GB_GP(void**, 0x140d09970);
    if (ent == nullptr) return;

    VariantList8 vl;
    for (int i = 0; i < 8; ++i) VariantInitEmpty(vl.v + 0x48 * i);

    RawString s40;
    InitLit(&s40, "OnUpdate", 8);
    {
        StrUnwind g40{&s40, true};
        void* fn = sub_1405cff00(P(ent, 0x78), &s40);
        sub_14008d190(F<void*>(fn, 0x18), vl.v);
        g40.armed = false;
    }
    DisposeInline(&s40);

    RawString s20;
    InitLit(&s20, "InputTextRender", 15);
    {
        StrUnwind g40{&s40, true};
        StrUnwind g20{&s20, true};
        void* comp = sub_1405e98f0(ent, &s20);
        InitLit(&s40, "CloseKeyboard", 13);
        void* fn = sub_1405cff00(P(comp, 0x40), &s40);
        sub_14008d190(F<void*>(fn, 0x18), vl.v);
        g40.armed = false;
        g20.armed = false;
    }
    DisposeInline(&s40);
    DisposeInline(&s20);

    sub_1405c3fb0(0);
}

// ---------------------------------------------------------------------------
// 0x1400fa5c0  OnAdd(this, Entity* parent)
void sub_1400fa5c0(void* self, void* parent) {
    F<void*>(self, 0x38) = parent;
    void* parent_vars = P(parent, 0x78);

    // m_pSliderButton = parent->GetVar("sliderButton")->GetEntity()
    {
        RawString s;
        InitLit(&s, "sliderButton", 12);
        void* e;
        {
            StrUnwind g{&s, true};
            void* v = sub_1405cfad0(parent_vars, &s);
            if (F<std::int32_t>(v, 0) == 0) {
                F<std::int32_t>(v, 0) = 6;
                F<void*>(v, 8) = nullptr;
                void* sig = F<void*>(v, 0x40);
                if (sig == nullptr) {
                    e = nullptr;
                    goto have_entity;
                }
                sub_140088ca0(F<void*>(sig, 8), v);
            }
            e = F<void*>(v, 8);
        have_entity:
            g.armed = false;
        }
        F<void*>(self, 0x98) = e;
        DisposeInline(&s);
    }

    // GetVarWithDefault("progress", Variant(0.0f))->GetSigOnChanged()->connect(
    //     boost::bind(&C::OnProgressChanged, this, _1))
    {
        alignas(16) std::uint8_t var[0x48];
        RawString* vs = reinterpret_cast<RawString*>(var + 0x20);
        vs->buf[0] = 0;
        vs->p = vs->buf;
        vs->n = 0;
        F<void*>(var, 0x40) = nullptr;
        F<std::int32_t>(var, 0) = 1;
        F<std::int32_t>(var, 0x10) = 0;
        VariantUnwind gv{var, true};

        RawString s;
        InitLit(&s, "progress", 8);
        StrUnwind gs{&s, true};

        void* pv = sub_1405cf700(P(self, 0x40), &s, var);
        void* sigholder = sub_140623680(pv);

        alignas(16) std::uint8_t fn[0x20];
        F<void*>(fn, 0x10) = nullptr;
        F<void*>(fn, 0x08) = reinterpret_cast<void*>(&sub_1400f7c80);
        F<void*>(fn, 0x18) = self;
        alignas(16) std::uint8_t slot[0x38];
        F<std::uintptr_t>(fn, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140bd5760)) | 1;
        std::memset(slot, 0, 0x20);
        SlotUnwind gslot{slot, &sub_1400f9330, 1};
        BoostFnUnwind gfn{fn, true};

        sub_14010e220(fn, slot + 0x18);
        gfn.armed = false;
        BoostFnDestroy(fn);

        sub_140001b10(slot, P(self, 8));
        alignas(16) std::uint8_t conn[0x10];
        sub_14010eac0(conn, F<void*>(sigholder, 8), slot);
        gslot.stage = 2;
        WeakRelease(F<void*>(conn, 8));
        gslot.stage = 0;
        sub_1400f9330(slot);

        gs.armed = false;
        DisposeInline(&s);
        gv.armed = false;
        sub_140622750(var);
    }

    // parent->GetFunction("OnInput")->sig_function.connect(1,
    //     boost::bind(&C::OnInput, this, _1))
    {
        RawString s;
        InitLit(&s, "OnInput", 7);
        StrUnwind gs{&s, true};
        void* fo = sub_1405cff00(parent_vars, &s);

        alignas(16) std::uint8_t fn[0x20];
        F<void*>(fn, 0x08) = reinterpret_cast<void*>(&sub_1400fabf0);
        F<void*>(fn, 0x18) = self;
        F<void*>(fn, 0x10) = nullptr;
        F<std::uintptr_t>(fn, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140bd5770)) | 1;
        alignas(16) std::uint8_t slot[0x38];
        std::memset(slot, 0, 0x20);
        SlotUnwind gslot{slot, &sub_1400040b0, 1};
        BoostFnUnwind gfn{fn, true};

        sub_1400ab140(fn, slot + 0x18);
        gfn.armed = false;
        BoostFnDestroy(fn);

        sub_140001b10(slot, P(self, 8));
        int group = 1;
        alignas(16) std::uint8_t conn[0x10];
        sub_140097750(conn, F<void*>(fo, 0x18), &group, slot);
        gslot.stage = 2;
        WeakRelease(F<void*>(conn, 8));
        gslot.stage = 0;
        sub_1400040b0(slot);

        gs.armed = false;
        DisposeInline(&s);
    }

    // SetSliderPosition: button.pos2d.x = progress * parent.size2d.x
    {
        RawString s;
        InitLit(&s, "progress", 8);
        StrUnwind gs{&s, true};
        void* v = sub_1405cfad0(P(self, 0x40), &s);
        Vec2f pos;
        sub_1405faaa0(&pos, F<void*>(self, 0x98));
        Vec2f size;
        sub_1405fa930(&size, F<void*>(self, 0x38));
        float sx = size.x;
        float progress;
        if (F<std::int32_t>(v, 0) == 0) {
            void* sig = F<void*>(v, 0x40);
            F<std::int32_t>(v, 0) = 1;
            F<std::int32_t>(v, 0x10) = 0;
            if (sig == nullptr) {
                progress = 0.0f;
                goto have_progress;
            }
            sub_140088ca0(F<void*>(sig, 8), v);
        }
        progress = F<float>(v, 0x10);
    have_progress:
        pos.x = progress * sx;
        sub_1405fab70(F<void*>(self, 0x98), &pos);
        gs.armed = false;
        DisposeInline(&s);
    }
}

// ---------------------------------------------------------------------------
// 0x1400fabf0  OnInput(this, VariantList*)
void sub_1400fabf0(void* self, void* vl) {
    // message type = int(Get(0).GetFloat())
    std::uint32_t msg;
    if (F<std::int32_t>(vl, 0) == 0) {
        void* sig = F<void*>(vl, 0x40);
        F<std::int32_t>(vl, 0) = 1;
        F<std::int32_t>(vl, 0x10) = 0;
        if (sig == nullptr) {
            msg = 0;
            goto have_msg;
        }
        sub_140088ca0(F<void*>(sig, 8), vl);
    }
    msg = static_cast<std::uint32_t>(static_cast<std::int32_t>(F<float>(vl, 0x10)));
    if (msg > 2) return;
have_msg:

    // pt = Get(1).GetVector2()
    float tx, ty;
    if (F<std::int32_t>(vl, 0x48) != 0) {
        ty = F<float>(vl, 0x5c);
        tx = F<float>(vl, 0x58);
    } else {
        void* sig = F<void*>(vl, 0x88);
        F<std::int32_t>(vl, 0x48) = 3;
        F<std::uint64_t>(vl, 0x58) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), P(vl, 0x48));
            ty = F<float>(vl, 0x5c);
            tx = F<float>(vl, 0x58);
        } else {
            tx = 0.0f;
            ty = 0.0f;
        }
    }

    char* app = sub_140008d50();

    // pTouch = GetBaseApp()->GetTouch(Get(2).GetUINT32())
    char* touch;
    if (F<std::int32_t>(vl, 0x90) == 0) {
        void* sig = F<void*>(vl, 0xd0);
        F<std::int32_t>(vl, 0x90) = 5;
        F<std::int32_t>(vl, 0xa0) = 0;
        if (sig == nullptr) {
            touch = F<char*>(app, 0x9b8) + 0;
            goto have_touch;
        }
        sub_140088ca0(F<void*>(sig, 8), P(vl, 0x90));
    }
    {
        std::int64_t idx = F<std::int32_t>(vl, 0xa0);
        if (idx > 11)
            touch = F<char*>(app, 0x9b8) + 0x1b8;
        else
            touch = F<char*>(app, 0x9b8) + idx * 40;
    }
have_touch:

    Vec2f pos;
    sub_1405faaa0(&pos, F<void*>(self, 0x38));

    if (msg != 0) {
        if (F<std::uint8_t>(self, 0xc0) == 0) return;
        if (F<void*>(self, 0x38) != F<void*>(touch, 0x18)) {
            if (msg == 1) F<std::uint8_t>(self, 0xc0) = 0;
            return;
        }
        Vec2f bpos;
        sub_1405faaa0(&bpos, F<void*>(self, 0x98));
        float bx = bpos.x;
        float last = F<float>(self, 0xc4);
        Vec2f size;
        sub_1405fa930(&size, F<void*>(self, 0x38));
        float w = size.x;

        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140bd4ad2), &alloc);  // "progress"
        StrUnwind gs{&s, true};
        void* v = sub_1405cfad0(P(self, 0x40), &s);
        float out;
        if (w > 0.0f) {
            float r = ((bx + tx) - last) / w;
            out = 1.0f;
            if (1.0f > r) out = (r > 0.0f) ? r : 0.0f;
        } else {
            out = 0.0f;
        }
        void* sig = F<void*>(v, 0x40);
        F<std::int32_t>(v, 0) = 1;
        F<float>(v, 0x10) = out;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
        gs.armed = false;
        sub_140acf650(&s);

        F<float>(self, 0xc4) = tx;
        if (msg != 1) return;
        F<std::uint8_t>(self, 0xc0) = 0;
        if (F<std::uint64_t>(self, 0xb0) == 0) return;
        // std::function<void()> at +0xa0: invoker(&functor)
        F<void (*)(void*)>(self, 0xb8)(P(self, 0xa0));
        return;
    }

    // GUI_CLICK_START
    F<std::uint8_t>(self, 0xc0) = 0;
    if (F<std::uint8_t>(touch, 0) != 0) return;

    void* btn = F<void*>(self, 0x98);
    Vec2f size;
    sub_1405fa930(&size, btn);
    int align = sub_1405f3040(F<void*>(self, 0x98));
    Vec2f off;
    sub_1405c0e40(&off, &size, align);
    Vec2f bpos;
    sub_1405faaa0(&bpos, F<void*>(self, 0x98));

    // Variant(CL_Rectf(20, 5, 20, 15)) default for "touchPadding"
    alignas(16) std::uint8_t var[0x48];
    RawString* vs = reinterpret_cast<RawString*>(var + 0x20);
    vs->p = vs->buf;
    vs->buf[0] = 0;
    vs->n = 0;
    F<void*>(var, 0x40) = nullptr;
    F<std::int32_t>(var, 0) = 8;
    std::memcpy(var + 0x10, GB_GP(const std::uint8_t, 0x140bd5b90), 16);
    VariantUnwind gv{var, true};

    float padL, padT, padR, padB;
    {
        void* btn2 = F<void*>(self, 0x98);
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140bd4ac5), &alloc);  // "touchPadding"
        StrUnwind gs{&s, true};
        void* v = sub_1405cf700(P(btn2, 0x78), &s, var);
        if (F<std::int32_t>(v, 0) != 0) {
            padL = F<float>(v, 0x10);
            padT = F<float>(v, 0x14);
            padB = F<float>(v, 0x1c);
            padR = F<float>(v, 0x18);
        } else {
            void* sig = F<void*>(v, 0x40);
            F<std::int32_t>(v, 0) = 8;
            std::memset(P(v, 0x10), 0, 16);
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), v);
                padL = F<float>(v, 0x10);
                padT = F<float>(v, 0x14);
                padR = F<float>(v, 0x18);
                padB = F<float>(v, 0x1c);
            } else {
                padR = 0.0f;
                padB = 0.0f;
                padT = 0.0f;
                padL = 0.0f;
            }
        }
        gs.armed = false;
        DisposeInline(&s);
    }

    float base_x = (bpos.x + pos.x) - off.x;
    float right_base = size.x + base_x;
    gv.armed = false;
    sub_140622750(var);

    float left = base_x - padL;
    float right = right_base + padR;
    if (!((tx >= left && right >= tx) || (left >= tx && tx >= right))) return;

    float base_y = (bpos.y + pos.y) - off.y;
    float top = base_y - padT;
    float bottom = (base_y + size.y) + padB;
    if (!((ty >= top && bottom >= ty) || (top >= ty && ty >= bottom))) return;

    F<std::uint8_t>(self, 0xc0) = 1;
    F<float>(self, 0xc4) = tx;
    F<void*>(touch, 0x18) = F<void*>(self, 0x38);
    F<std::uint8_t>(touch, 0) = 1;
}

// ---------------------------------------------------------------------------
// 0x1400fb290  OnInput(this, VariantList*)
void sub_1400fb290(void* self, void* vl) {
    std::int32_t msg;
    if (F<std::int32_t>(vl, 0) == 0) {
        void* sig = F<void*>(vl, 0x40);
        F<std::int32_t>(vl, 0) = 1;
        F<std::int32_t>(vl, 0x10) = 0;
        if (sig == nullptr) {
            msg = 0;
            goto check;
        }
        sub_140088ca0(F<void*>(sig, 8), vl);
    }
    msg = static_cast<std::int32_t>(F<float>(vl, 0x10));
    if (msg == 46) return;
    if (msg == 1) F<std::uint8_t>(self, 0x73) = 0;
check:
    if (F<void*>(self, 0x28) == nullptr) return;
    if (F<std::uint8_t>(self, 0x70) != 0) return;
    if (static_cast<std::uint32_t>(sub_1400eeb70() - F<std::uint32_t>(self, 0x60)) <= 0x1f3) return;

    void* target;
    if (msg == 2) {
        if (F<std::uint8_t>(self, 0x73) == 0) return;
        char* app = sub_140008d50();
        if (F<std::uint8_t>(F<char*>(app, 0x9b8), 2) == 0) return;
        if (F<void*>(self, 0x30) == nullptr) {
            target = F<void*>(self, 0x28);
        } else if (F<std::uint8_t>(self, 0x72) == 0) {
            target = F<void*>(self, 0x30);
        } else if (static_cast<std::uint32_t>(sub_1400eeb70() - F<std::uint32_t>(self, 0x68)) > 0x18f) {
            target = F<void*>(self, 0x28);
        } else {
            target = F<void*>(self, 0x30);
        }
    } else {
        void* t30 = F<void*>(self, 0x30);
        if (msg > 2 || t30 == nullptr) {
            target = F<void*>(self, 0x28);
        } else if (F<std::uint8_t>(self, 0x72) == 0) {
            target = t30;
        } else if (static_cast<std::uint32_t>(sub_1400eeb70() - F<std::uint32_t>(self, 0x68)) > 0x18f) {
            target = F<void*>(self, 0x28);
        } else {
            target = F<void*>(self, 0x30);
        }
        if (msg == 0) F<std::uint8_t>(self, 0x73) = 1;
    }

    RawString s_var;
    char a1;
    sub_140075c40(&s_var, GB_GP(const char, 0x140bd4adb), &a1);  // "pos2d"
    StrUnwind g_var{&s_var, true};
    RawString s_fn;
    char a2;
    sub_140075c40(&s_fn, GB_GP(const char, 0x140bd4ae1), &a2);   // "OnInput"
    StrUnwind g_fn{&s_fn, true};
    sub_1405ec030(target, &s_fn, vl, &s_var);
    g_fn.armed = false;
    g_var.armed = false;
    DisposeInline(&s_fn);
    DisposeInline(&s_var);
}

// ---------------------------------------------------------------------------
// 0x1400fb4a0  OnUpdate(this)
void sub_1400fb4a0(void* self) {
    char* app = sub_140008d50();
    if (F<void*>(app, 0xd348) != nullptr && F<std::uint8_t>(app, 0xd38a) == 0) return;
    if (F<void*>(app, 0xd428) != nullptr && F<std::uint8_t>(app, 0xd47b) == 0) return;
    if (F<void*>(app, 0xd650) != nullptr && F<std::uint8_t>(app, 0xda5e) == 0) return;
    if (F<void*>(app, 0xbdb8) != nullptr && F<std::uint8_t>(app, 0xbe58) == 0) return;

    void** end = F<void**>(app, 0xbd60);
    void** it = F<void**>(app, 0xbd58);
    for (; it != end; ++it) {
        if (sub_1402ad130(*it) != 0) return;
    }

    if (F<void*>(self, 0x28) == nullptr) return;
    if (F<std::uint8_t>(self, 0x70) != 0) return;
    if (static_cast<std::uint32_t>(sub_1400eeb70() - F<std::uint32_t>(self, 0x60)) > 0x1f3)
        F<std::uint8_t>(self, 0x71) = 1;
}

// ---------------------------------------------------------------------------
// 0x1400fb620
void sub_1400fb620(void* self) {
    if (F<void*>(self, 0x28) == nullptr) return;
    if (F<std::uint8_t>(self, 0x70) != 0) return;
    sub_1400f98c0(self);
    F<std::uint8_t>(self, 0x70) = 1;
    F<std::uint32_t>(self, 0x64) = sub_1400eeb70();
    sub_1405f1340(F<void*>(self, 0x28));
    if (F<void*>(self, 0x30) != nullptr) sub_1405f1340(F<void*>(self, 0x30));
    void** it = F<void**>(self, 0x10);
    void** end = F<void**>(self, 0x18);
    while (end != it) {
        void* e = *it;
        it += 2;  // 16-byte elements, entity pointer first
        sub_1405f1340(e);
    }
    sub_1405ed760(F<void*>(self, 0x28), 0);
}

// ---------------------------------------------------------------------------
// 0x1400fb6b0  (this, VariantList*)
void sub_1400fb6b0(void* self, void* vl) {
    // Get(1).GetEntity()
    char* ent;
    if (F<std::int32_t>(vl, 0x48) == 0) {
        F<std::int32_t>(vl, 0x48) = 6;
        F<std::uint64_t>(vl, 0x50) = 0;
        void* sig = F<void*>(vl, 0x88);
        if (sig == nullptr) {
            ent = nullptr;
            goto have_ent;
        }
        sub_140088ca0(F<void*>(sig, 8), P(vl, 0x48));
    }
    ent = F<char*>(vl, 0x50);
have_ent:

    // std::string name = ent->GetName();  (inline copy constructor)
    RawString s;
    {
        std::uint64_t len = F<std::uint64_t>(ent, 0x30);
        const char* src = F<const char*>(ent, 0x28);
        s.p = s.buf;
        std::uint64_t cap = len;
        if (len > 0xf) {
            s.p = static_cast<char*>(sub_140ad2550(&s, &cap, 0));
            s.cap = cap;
        }
        // (The binary also has a branch for cap + 1 == 0; _M_create throws
        // before such a length can be reached, so it is unreachable.)
        if (cap == 0)
            s.p[0] = src[0];
        else
            std::memcpy(s.p, src, cap + 1);  // memcpy import thunk 0x1409e1470
        s.n = cap;
    }
    StrUnwind gs{&s, true};

    bool is_url = false;
    if (s.n == 3) is_url = (F<std::uint16_t>(s.p, 0) == 0x7275 && s.p[2] == 'l');  // "url"

    if (F<void*>(self, 0x30) != nullptr && F<std::uint8_t>(self, 0x72) == 0) {
        sub_1400f98c0(self);
        F<std::uint8_t>(self, 0x72) = 1;
        F<std::uint32_t>(self, 0x68) = sub_1400eeb70();
        sub_1405f1340(F<void*>(self, 0x50));
        int a = sub_1405bf190();
        sub_1405f3ae0(F<void*>(self, 0x50), 1, 300, 0, a);
        sub_1404616a0(F<void*>(self, 0x58));
        F<void*>(self, 0x58) = nullptr;
        if (is_url) {
            RawString t;
            t.p = t.buf;
            StrUnwind gt_{&t, true};
            sub_1400883a0(&t, F<void*>(self, 0x78), F<void*>(self, 0x80));
            sub_140616650(&t);
            gt_.armed = false;
            DisposeInline(&t);
        }
    }
    gs.armed = false;
    DisposeInline(&s);
}

}  // namespace proton

GB_HOOK(0x1400fa230, proton::sub_1400fa230)
GB_HOOK(0x1400fa5c0, proton::sub_1400fa5c0)
GB_HOOK(0x1400fabf0, proton::sub_1400fabf0)
GB_HOOK(0x1400fb290, proton::sub_1400fb290)
GB_HOOK(0x1400fb4a0, proton::sub_1400fb4a0)
GB_HOOK(0x1400fb620, proton::sub_1400fb620)
GB_HOOK(0x1400fb6b0, proton::sub_1400fb6b0)
