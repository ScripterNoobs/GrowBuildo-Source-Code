// Batch gt-0385 (index 384): 0x1405ffef0 = Proton CreateCheckbox
// (shared/Entity/EntityUtils.cpp), with SetupAnimEntity(pEnt, 2),
// GetVar("size2d")->GetVector2(), iPhoneMapX/Y and the "_text"+name
// concatenation inlined by LTO.  Callee parameter lists follow the binary
// (.isra clones pass std::string as pointer+length).
//
// Translated from text/chunks/1405ffef0.asm / out/cache/text.dis; the
// Hex-Rays output mis-types the float stack arguments (x, y, fontScale) and
// drops the fontScale argument of MeasureText, CreateTextLabelEntity and
// SetupTextEntity.  Landing pads are reproduced with RAII guards in the same
// cleanup order.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_384_types.hpp"

using gt::enet::RawString;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old); // string::_M_create
void sub_140acf650(RawString* s);                                      // string::_M_dispose
void sub_140ad2260(RawString* s, std::uint64_t n);                     // string::reserve
void* sub_140ad2390(RawString* s, const char* p, std::uint64_t n);     // string::_M_append
void sub_140ad2440(RawString* dst, const RawString* src);              // string::_M_assign
void sub_140075c40(RawString* s, const char* cstr, void* alloc);       // string(const char*, alloc)
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);      // string::_M_construct(p, n)
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error

// original code
void* sub_140008d50();                                                 // GetBaseApp()
void* sub_1405d58c0(void* resman, RawString* name, std::uint32_t one); // ResourceManager::GetSurfaceAnim
void sub_1405d73f0(void* anim);                                        // SurfaceAnim::SetSmoothing(false)
void sub_1405c0d60(const char* fmt, ...);                              // LogError
void* sub_1405f0c40(void* parent, const char* name, std::uint64_t name_len, RawString* file,
                    float x, float y, std::int32_t one);               // CreateOverlayEntity
void* sub_1405f10d0(void* parent, RawString* name, const char* file, std::uint64_t file_len,
                    float x, float y);                                 // CreateOverlayButtonEntity
void* sub_1405e98f0(void* ent, RawString* name);                       // Entity::GetComponentByName
void* sub_1405cfad0(void* vardb, RawString* name);                     // VariantDB::GetVar
void* sub_1405cff00(void* vardb, RawString* name);                     // VariantDB::GetFunction
void sub_140088ca0(void* sig, void* variant);                          // Variant on-changed signal
void sub_14008d190(void* sig, void* varlist);                          // FunctionObject sig_function
void sub_140622750(void* variant);                                     // Variant::~Variant
void sub_1405f4700(void* ent, const float* rect);                      // Remove/SetTouchPaddingEntity
void* sub_14062d8d0(std::uint32_t font_id, void* font_mgr);            // BaseApp::GetFont
void sub_1405c8140(float* out_vec2, void* font, RawString* text, float scale);  // RTFont::MeasureText
void sub_1405f5e80(void* ent, const float* size);                      // EntitySetScaleBySize
void sub_1405ea280(void* ent, std::int32_t frame_x, std::int32_t frame_y);  // AnimateStopEntityAndSetFrame
void sub_1405ffe90();                                                  // OnCheckboxToggle
void sub_1400ab140(void* src_fn, void* dst_fn);                        // boost::function assign
void sub_14008b3b0(gt::world::ConnectionRaw384* out, void* sig, gt::world::SlotRaw384* slot);  // signal::connect
void sub_140001ae0(void* pn);                                          // sp_counted_base::weak_release
void sub_1400040b0(gt::world::SlotRaw384* slot);                       // slot::~slot
void sub_140078310(gt::world::SlotRaw384* slot);                       // tracked vector dtor
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y,
                    RawString* text);                                  // CreateTextLabelEntity
void sub_1405f2600(void* ent, std::uint32_t font_id, float scale);     // SetupTextEntity
}

namespace gt::world {
namespace {

using BoostMgr = void (*)(void* in, void* out, std::int32_t op);

inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void StrSso(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct VariantGuard {
    VariantRaw384* v;
    bool armed = true;
    ~VariantGuard() {
        if (armed) sub_140622750(v);
    }
};

struct ListGuard {
    VariantListRaw384* l;
    bool armed = true;
    ~ListGuard() {
        if (!armed) return;
        VariantRaw384* p = &l->v[8];
        do {
            --p;
            sub_140622750(p);
        } while (p != &l->v[0]);
    }
};

inline void DestroyTempFunction(BoostFunctionRaw384* f) {
    std::uintptr_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        BoostMgr m = *reinterpret_cast<BoostMgr*>(vt & ~std::uintptr_t(1));
        if (m != nullptr) m(&f->functor, &f->functor, 2);
    }
}

// Landing pad around boost::function assignment into the slot.
struct SlotBuildGuard {
    BoostFunctionRaw384* tmp;
    SlotRaw384* slot;
    bool armed = true;
    ~SlotBuildGuard() {
        if (!armed) return;
        DestroyTempFunction(tmp);
        std::uintptr_t vt = slot->fn_vtable;
        if (vt != 0 && (vt & 1) == 0) {
            BoostMgr m = *reinterpret_cast<BoostMgr*>(vt & ~std::uintptr_t(1));
            if (m != nullptr) m(&slot->fn_functor, &slot->fn_functor, 2);
        }
        sub_140078310(slot);
    }
};

struct SlotGuard {
    SlotRaw384* slot;
    bool armed = true;
    ~SlotGuard() {
        if (armed) sub_1400040b0(slot);
    }
};

inline void VariantInitEmpty(VariantRaw384* v) {
    v->type = 0;
    v->str.p = v->str.buf;
    v->str.n = 0;
    v->str.buf[0] = 0;
    v->sig_on_changed = nullptr;
}

inline void FireChanged(VariantRaw384* v) {
    if (v->sig_on_changed != nullptr)
        sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(v->sig_on_changed) + 0x8), v);
}

}  // namespace

// Entity* CreateCheckbox(Entity* pBG, string name, string text, float x, float y,
//                        bool bChecked, eFont fontID, float fontScale, bool unclickable)
void* CreateCheckbox(void* pBG, RawString* name, RawString* text, float x, float y, bool bChecked,
                     std::uint32_t fontID, float fontScale, bool unclickable) {
    char* app = static_cast<char*>(sub_140008d50());

    // GetResourceManager()->GetSurfaceAnim("interface/checkbox.rttex")
    void* anim;
    {
        RawString s;
        StrGuard g{&s};
        s.p = s.buf;
        std::uint64_t cap = 0x18;
        s.p = sub_140ad2550(&s, &cap, 0);
        s.cap = cap;
        std::memcpy(s.p, "interface/checkbox.rttex", 0x18);
        s.p[cap] = 0;
        s.n = cap;
        anim = sub_1405d58c0(app + 0x810, &s, 1);
        g.armed = false;
        StrDispose(&s);
    }
    if (anim != nullptr)
        sub_1405d73f0(anim);
    else
        sub_1405c0d60(GB_GP(const char, 0x140c8f330));

    void* pEnt;
    {
        std::uint8_t alloc;
        RawString file;
        sub_140075c40(&file, GB_GP(const char, 0x140c8f3a1), &alloc);
        StrGuard gfile{&file};
        RawString nm;
        nm.p = nm.buf;
        sub_1400883a0(&nm, name->p, name->n);
        StrGuard gnm{&nm};
        if (unclickable)
            pEnt = sub_1405f0c40(pBG, nm.p, nm.n, &file, x, y, 1);
        else
            pEnt = sub_1405f10d0(pBG, &nm, file.p, file.n, x, y);
        gnm.armed = false;
        StrDispose(&nm);
        gfile.armed = false;
        StrDispose(&file);
    }
    char* ent = static_cast<char*>(pEnt);

    // SetupAnimEntity(pEnt, 2)
    void* comp;
    {
        RawString s;
        StrGuard g{&s};
        StrSso(&s, "OverlayRender", 13);
        comp = sub_1405e98f0(pEnt, &s);
        g.armed = false;
        StrDispose(&s);
    }
    if (comp != nullptr) {
        VariantRaw384 v1;  // Variant(uint32(1))  (framesY)
        VariantRaw384 v2;  // Variant(uint32(2))  (framesX)
        VariantListRaw384 list;
        v1.str.p = v1.str.buf;
        v1.str.n = 0;
        v1.str.buf[0] = 0;
        v1.sig_on_changed = nullptr;
        v1.type = 5;
        *reinterpret_cast<std::uint32_t*>(v1.var) = 1;
        v2.str.p = v2.str.buf;
        v2.str.n = 0;
        v2.str.buf[0] = 0;
        v2.sig_on_changed = nullptr;
        v2.type = 5;
        *reinterpret_cast<std::uint32_t*>(v2.var) = 2;
        VariantGuard gv1{&v1};
        VariantGuard gv2{&v2};
        for (int i = 0; i < 8; ++i) VariantInitEmpty(&list.v[i]);
        ListGuard gl{&list};

        // m_variant[0] = v2
        list.v[0].type = 5;
        list.v[0].pvoid = v2.pvoid;
        std::memcpy(list.v[0].var, v2.var, 16);
        sub_140ad2440(&list.v[0].str, &v2.str);
        FireChanged(&list.v[0]);
        // m_variant[1] = v1
        list.v[1].type = v1.type;
        list.v[1].pvoid = v1.pvoid;
        std::memcpy(list.v[1].var, v1.var, 16);
        sub_140ad2440(&list.v[1].str, &v1.str);
        FireChanged(&list.v[1]);

        gv2.armed = false;
        sub_140622750(&v2);
        gv1.armed = false;
        sub_140622750(&v1);

        std::uint8_t alloc;
        RawString fn;
        sub_140075c40(&fn, GB_GP(const char, 0x140c8f3ba), &alloc);
        {
            StrGuard gfn{&fn};
            char* fo = static_cast<char*>(sub_1405cff00(static_cast<char*>(comp) + 0x40, &fn));
            sub_14008d190(*reinterpret_cast<void**>(fo + 0x18), &list);
            gfn.armed = false;
            StrDispose(&fn);
        }
        gl.armed = false;
        VariantRaw384* p = &list.v[8];
        do {
            --p;
            sub_140622750(p);
        } while (p != &list.v[0]);
    }

    // pEnt->GetVar("checked")->Set(uint32(bChecked))
    {
        RawString s;
        StrGuard g{&s};
        StrSso(&s, "checked", 7);
        VariantRaw384* v = static_cast<VariantRaw384*>(sub_1405cfad0(ent + 0x78, &s));
        v->type = 5;
        *reinterpret_cast<std::uint32_t*>(v->var) = static_cast<std::uint32_t>(bChecked);
        FireChanged(v);
        g.armed = false;
        StrDispose(&s);
    }

    {
        alignas(16) float r[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        sub_1405f4700(pEnt, r);  // RemovePaddingEntity
    }
    {
        const float c = GB_G(float, 0x140c8f880);  // 5.0f
        alignas(16) float r[4] = {c, c, c, c};
        sub_1405f4700(pEnt, r);  // SetTouchPaddingEntity(CL_Rectf(5,5,5,5))
    }

    // GetBaseApp()->GetFont(fontID)->MeasureText("W", fontScale).y
    float letterHeight;
    {
        char* app2 = static_cast<char*>(sub_140008d50());
        void* font = sub_14062d8d0(fontID, app2 + 0x2c0);
        RawString s;
        StrGuard g{&s};
        s.p = s.buf;
        s.buf[0] = 'W';
        s.buf[1] = 0;
        s.n = 1;
        alignas(8) float sz[2];
        sub_1405c8140(sz, font, &s, fontScale);
        letterHeight = sz[1];
        g.armed = false;
        StrDispose(&s);
    }
    {
        float h2 = letterHeight + letterHeight;
        alignas(16) float sz[2] = {h2, h2};
        sub_1405f5e80(pEnt, sz);
    }

    if (bChecked) sub_1405ea280(pEnt, 1, 0);

    if (!unclickable) {
        // pEnt->GetFunction("OnButtonSelected")->sig_function.connect(&OnCheckboxToggle)
        std::uint8_t alloc;
        RawString fname;
        sub_140075c40(&fname, GB_GP(const char, 0x140c8f3c4), &alloc);
        StrGuard gfname{&fname};
        char* fo = static_cast<char*>(sub_1405cff00(ent + 0x78, &fname));
        BoostFunctionRaw384 tmp;
        tmp.functor[0] = reinterpret_cast<void*>(&sub_1405ffe90);
        SlotRaw384 slot;
        slot.tracked[0] = nullptr;
        slot.tracked[1] = nullptr;
        slot.tracked[2] = nullptr;
        slot.fn_vtable = 0;
        tmp.vtable = GB_G(std::uintptr_t, 0x140d09590) | 1;
        {
            SlotBuildGuard gb{&tmp, &slot};
            sub_1400ab140(&tmp, &slot.fn_vtable);
            gb.armed = false;
        }
        DestroyTempFunction(&tmp);
        {
            SlotGuard gs{&slot};
            ConnectionRaw384 conn;
            sub_14008b3b0(&conn, *reinterpret_cast<void**>(fo + 0x18), &slot);
            if (conn.pn != nullptr) sub_140001ae0(conn.pn);
            gs.armed = false;
        }
        sub_1400040b0(&slot);
        gfname.armed = false;
        StrDispose(&fname);
    }

    // CL_Vec2f vImageSize = pEnt->GetVar("size2d")->GetVector2();
    float imageX;
    {
        RawString s;
        StrGuard g{&s};
        StrSso(&s, "size2d", 6);
        VariantRaw384* v = static_cast<VariantRaw384*>(sub_1405cfad0(ent + 0x78, &s));
        if (v->type == 0) {
            void* sig = v->sig_on_changed;
            v->type = 3;
            std::memset(v->var, 0, 8);
            if (sig == nullptr) {
                imageX = 0.0f;
            } else {
                sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 0x8), v);
                imageX = *reinterpret_cast<float*>(v->var);
            }
        } else {
            imageX = *reinterpret_cast<float*>(v->var);
        }
        g.armed = false;
        StrDispose(&s);
    }

    // CreateTextLabelEntity(pEnt, "_text"+name, vImageSize.x+iPhoneMapX(8), iPhoneMapY(3), text)
    RawString txt;
    txt.p = txt.buf;
    sub_1400883a0(&txt, text->p, text->n);
    StrGuard gtxt{&txt};
    std::uint64_t nlen = name->n;
    RawString full;
    full.p = full.buf;
    full.buf[0] = 0;
    const char* nptr = name->p;
    full.n = 0;
    float my = static_cast<float>(
                   static_cast<std::int32_t>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) *
                                             GB_G(float, 0x140c8f884))) /
               GB_G(float, 0x140c8f888);
    float mx = static_cast<float>(
                   static_cast<std::int32_t>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) *
                                             GB_G(float, 0x140c8f88c))) /
               GB_G(float, 0x140c8f890);
    float tx = imageX + mx;
    StrGuard gfull{&full};
    sub_140ad2260(&full, nlen + 5);
    if (full.n + 0x8000000000000006ull <= 4) sub_140b99a30(GB_GP(const char, 0x140c8f3d5));
    sub_140ad2390(&full, GB_GP(const char, 0x140c8f3ea), 5);
    if (0x7ffffffffffffffeull - full.n < nlen) sub_140b99a30(GB_GP(const char, 0x140c8f3d5));
    sub_140ad2390(&full, nptr, nlen);
    void* pTextEnt = sub_1405f63c0(pEnt, full.p, full.n, tx, my, &txt);
    gfull.armed = false;
    StrDispose(&full);
    gtxt.armed = false;
    StrDispose(&txt);

    sub_1405f2600(pTextEnt, fontID, fontScale);  // SetupTextEntity(pTextEnt, fontID, fontScale)
    return pEnt;
}

}  // namespace gt::world

GB_HOOK(0x1405ffef0, gt::world::CreateCheckbox)
