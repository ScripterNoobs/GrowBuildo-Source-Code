// Batch pr-0386 (batch index 385): Proton shared/Entity/EntityUtils.cpp
//
//   0x140600b40  OnShowTextMessage(VariantList* pVList)
//
// Translated from the disassembly (rebuild-asm chunk 1405ffef0.asm, line 581);
// Hex-Rays (30 warnings, bogus `double` return) and upstream Proton used as
// hints.  Inlined helpers reproduced as the binary has them: Variant::GetUINT32,
// GetPos2DEntity, SetPos2DEntity (inside ZoomFromPositionEntity),
// Entity::AddEntity, VariantList(Variant(pRect)) and
// sig_function.connect(MoveEntityToTop).  std::string temporaries are raw
// libstdc++ __cxx11 strings disposed with the original _M_dispose (also during
// unwinding, like the original landing pads).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_385_types.hpp"

extern "C" {
void* sub_1400883a0(gt::enet::RawString* s, const char* p, std::uint64_t n);   // string::_M_construct(p, n)
void sub_140088ca0(void* sig_impl, void* variant);                            // Variant onChanged signal call
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y,
                    gt::enet::RawString* text);                               // CreateTextLabelEntity
void sub_1405f2600(void* ent, std::uint32_t font, float scale);               // SetupTextEntity
proton::Vec2Raw385* sub_1405fa930(proton::Vec2Raw385* out, void* ent);        // GetSize2DEntity
void* sub_1405f6de0(void* parent, proton::RectfRaw385* r, std::uint32_t color); // CreateOverlayRectEntity
void sub_1405f2fa0(void* ent);                                                // SetAlignmentEntity(ALIGNMENT_UPPER_CENTER)
void* sub_140af2030(std::uint64_t n);                                         // operator new
void sub_140ae6730(void* node, void* list);                                   // _List_node_base::_M_hook
void sub_1405f1b00(void* ent);                                                // AddFocusIfNeeded
std::int32_t sub_1405bf190();                                                 // GetTiming()
void sub_1405f3ae0(void* ent, std::int32_t recursive, std::int32_t time_ms, std::int32_t delay_ms,
                   std::int32_t timing);                                      // FadeOutEntity
void sub_1405f3f70(void* ent, std::int32_t time_ms, std::int32_t timing);     // KillEntity
proton::VariantRaw385* sub_1405cfad0(void* db, gt::enet::RawString* name);    // VariantDB::GetVar
void* sub_1405ed230(void* ent, gt::enet::RawString* comp_name, gt::enet::RawString* var_name,
                    proton::VariantRaw385* target, std::uint32_t duration_ms,
                    std::int32_t delay_ms, std::int32_t interp_type, std::int32_t on_finish,
                    std::int32_t timing);                                     // SetupInterpolateComponent
void sub_140622750(proton::VariantRaw385* v);                                 // Variant::~Variant
void sub_140ad2440(gt::enet::RawString* dst, const gt::enet::RawString* src); // string::_M_assign
void sub_1405d3900(void* mgr, void* ent, std::int32_t time_ms, gt::enet::RawString* fn,
                   proton::VariantListRaw385* vl, std::int32_t timing);       // MessageManager::CallEntityFunction
void* sub_1405cff00(void* db, gt::enet::RawString* name);                     // VariantDB::GetFunction
void sub_1400ab140(void* src_fn, void* dst_fn);                               // boost::function move-assign
void sub_14008b3b0(void* conn, void* sig_impl, void* slot);                   // signal::connect
void sub_140001ae0(void* pn);                                                 // weak_count release
void sub_1400040b0(void* slot);                                               // slot dtor
void sub_140078310(void* slot);                                               // slot tracked-vector dtor
void sub_140acf650(gt::enet::RawString* s);                                   // string::_M_dispose
void sub_1405f9920(proton::VariantListRaw385* vl);                            // MoveEntityToTop
}

namespace proton {

using gt::enet::RawString;

namespace {

using FnManager = void (*)(void* dst, void* src, int op);

struct LocalStr385 {
    RawString s;
    LocalStr385() { s.p = s.buf; }
    ~LocalStr385() { sub_140acf650(&s); }
    LocalStr385(const LocalStr385&) = delete;
    LocalStr385& operator=(const LocalStr385&) = delete;
};

inline void SetShort(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

inline void InitVariant(VariantRaw385* v, std::int32_t type) {
    v->type = type;
    v->str.p = v->str.buf;
    v->str.buf[0] = 0;
    v->str.n = 0;
    v->sig_on_changed = nullptr;
}

inline void SignalIfAny(VariantRaw385* v, void* sig) {
    if (sig != nullptr) sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
}

struct LocalVariant385 {
    VariantRaw385 v;
    bool live = true;
    ~LocalVariant385() { if (live) sub_140622750(&v); }
    void release() { live = false; sub_140622750(&v); }
};

struct LocalVariantList385 {
    VariantListRaw385 l;
    ~LocalVariantList385() {
        for (int i = 7; i >= 0; --i) sub_140622750(&l.v[i]);
    }
};

template <typename T>
inline T& At(void* p, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

}  // namespace

// 0x140600b40: OnShowTextMessage(VariantList*)
void OnShowTextMessage(VariantListRaw385* pVList) {
    // string msg = pVList->Get(0).GetString();
    LocalStr385 msg;
    sub_1400883a0(&msg.s, pVList->v[0].str.p, pVList->v[0].str.n);

    // int timeMS = pVList->Get(1).GetUINT32();
    VariantRaw385* v1 = &pVList->v[1];
    std::int32_t timeMS;
    if (v1->type == 0) {
        void* sig = v1->sig_on_changed;
        v1->type = 5;
        At<std::uint32_t>(v1->var, 0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v1);
            timeMS = At<std::int32_t>(v1->var, 0);
        } else {
            timeMS = 0;
        }
    } else {
        timeMS = At<std::int32_t>(v1->var, 0);
    }

    // Entity *pEnt = CreateTextLabelEntity(NULL, "", 0, 0, msg);
    void* pEnt;
    {
        LocalStr385 text;
        sub_1400883a0(&text.s, msg.s.p, msg.s.n);
        LocalStr385 name;
        name.s.buf[0] = 0;
        name.s.n = 0;
        pEnt = sub_1405f63c0(nullptr, name.s.p, 0, 0.0f, 0.0f, &text.s);
    }

    // SetupTextEntity(pEnt, FONT_LARGE, 0.66f);
    sub_1405f2600(pEnt, 1, GB_G(float, 0x140c8f8b0));

    // CreateOverlayRectEntity(NULL, GetScreenSize()/2, GetSize2DEntity(pEnt), MAKE_RGBA(0,0,0,170))
    Vec2Raw385 size;
    sub_1405fa930(&size, pEnt);
    const float half = GB_G(float, 0x140c8f830);
    float hy = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * half;
    float hx = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * half;
    RectfRaw385 rect;
    rect.left = hx;
    rect.top = hy;
    rect.right = size.x + hx;
    rect.bottom = size.y + hy;
    void* pRect = sub_1405f6de0(nullptr, &rect, 0xaa);

    // SetAlignmentEntity(pRect, ALIGNMENT_UPPER_CENTER);
    sub_1405f2fa0(pRect);

    // pRect->AddEntity(pEnt);
    At<void*>(pEnt, 0xd0) = pRect;
    void* node = sub_140af2030(0x18);
    At<void*>(node, 0x10) = pEnt;
    sub_140ae6730(node, static_cast<char*>(pRect) + 0x48);
    At<std::uint64_t>(pRect, 0x58) += 1;

    sub_1405f1b00(pRect);   // AddFocusIfNeeded(pRect)

    std::int32_t timing = sub_1405bf190();
    sub_1405f3ae0(pRect, 1, 1000, timeMS, timing);   // FadeOutAndKillEntity(pRect, true, 1000, timeMS)
    sub_1405f3f70(pRect, timeMS + 1000, timing);

    // ZoomFromPositionEntity(pRect, CL_Vec2f(GetScreenSizeXf()/2, GetScreenSizeYf()), 600);
    void* db = static_cast<char*>(pRect) + 0x78;
    float posx, posy;
    std::int32_t sy, sx;
    {
        LocalStr385 key;
        SetShort(&key.s, "pos2d", 5);
        sy = *GB_G(std::int32_t*, 0x140d099b0);
        sx = *GB_G(std::int32_t*, 0x140d099a0);
        VariantRaw385* v = sub_1405cfad0(db, &key.s);
        if (v->type == 0) {
            void* sig = v->sig_on_changed;
            v->type = 3;
            At<std::uint64_t>(v->var, 0) = 0;
            if (sig != nullptr) {
                sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
                posx = At<float>(v->var, 0);
                posy = At<float>(v->var, 4);
            } else {
                posx = 0.0f;
                posy = 0.0f;
            }
        } else {
            posx = At<float>(v->var, 0);
            posy = At<float>(v->var, 4);
        }
    }
    {
        float nx = static_cast<float>(sx) * GB_G(float, 0x140c8f830);
        float ny = static_cast<float>(sy);
        LocalStr385 key;
        SetShort(&key.s, "pos2d", 5);
        VariantRaw385* v = sub_1405cfad0(db, &key.s);
        void* sig = v->sig_on_changed;
        v->type = 3;
        At<float>(v->var, 0) = nx;
        At<float>(v->var, 4) = ny;
        SignalIfAny(v, sig);
    }
    {
        std::int32_t timing2 = sub_1405bf190();
        LocalVariant385 target;
        InitVariant(&target.v, 3);
        LocalStr385 var_name;
        SetShort(&var_name.s, "pos2d", 5);
        LocalStr385 comp_name;
        SetShort(&comp_name.s, "ic_pos", 6);
        At<float>(target.v.var, 0) = posx;
        At<float>(target.v.var, 4) = posy;
        sub_1405ed230(pRect, &comp_name.s, &var_name.s, &target.v, 600, 0, 1, 0, timing2);
    }

    // VariantList v(pRect);
    LocalVariantList385 vl;
    {
        LocalVariant385 tmp;
        InitVariant(&tmp.v, 6);
        tmp.v.pvoid = pRect;
        for (int i = 0; i < 8; ++i) InitVariant(&vl.l.v[i], 0);
        VariantRaw385* d = &vl.l.v[0];
        d->type = 6;
        d->pvoid = pRect;
        std::memcpy(d->var, tmp.v.var, 16);
        sub_140ad2440(&d->str, &tmp.v.str);
        SignalIfAny(d, d->sig_on_changed);
        tmp.release();
    }

    // GetMessageManager()->CallEntityFunction(pRect, timeMS+1, "MoveToTop", &v, TIMER_SYSTEM);
    {
        LocalStr385 fn;
        SetShort(&fn.s, "MoveToTop", 9);
        sub_1405d3900(GB_G(void*, 0x140d04a50), pRect, timeMS + 1, &fn.s, &vl.l, 0);
    }

    // pRect->GetFunction("MoveToTop")->sig_function.connect(MoveEntityToTop);
    LocalStr385 fn2;
    SetShort(&fn2.s, "MoveToTop", 9);
    void* fo = sub_1405cff00(db, &fn2.s);

    // signals2 slot (tracked-object vector zeroed, boost::function at +0x18).
    alignas(16) std::uint64_t slot[10];
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    struct SlotGuard {
        std::uint64_t* s;
        int phase;  // 1: function being assigned, 2: complete slot
        ~SlotGuard() {
            if (phase == 2) {
                sub_1400040b0(s);
            } else if (phase == 1) {
                std::uint64_t vt = s[3];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(s + 4, s + 4, 2);
                }
                sub_140078310(s);
            }
        }
    } g_slot{slot, 1};
    {
        // boost::function<void(VariantList*)> holding the plain function pointer
        // (trivial manager: vtable pointer | 1).
        alignas(16) std::uint64_t f[2];
        f[1] = reinterpret_cast<std::uint64_t>(&::sub_1405f9920);
        f[0] = GB_G(std::uint64_t, 0x140d09590) | 1;
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                std::uint64_t vt = f[0];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(f + 1, f + 1, 2);
                }
            }
        } g_fn{f};
        sub_1400ab140(f, slot + 3);
    }
    g_slot.phase = 2;
    {
        alignas(16) std::uint64_t conn[2];
        sub_14008b3b0(conn, At<void*>(fo, 0x18), slot);
        if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
    }
    g_slot.phase = 0;
    sub_1400040b0(slot);
}

}  // namespace proton

GB_HOOK(0x140600b40, proton::OnShowTextMessage)
