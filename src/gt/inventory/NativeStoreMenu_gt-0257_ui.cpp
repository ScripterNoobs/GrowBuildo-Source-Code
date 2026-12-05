// Batch gt-0257 (batches.json index 256), part 2: the large NativeStoreMenu
// builders / per-frame functions of 0x14039b1d0..0x1403a3950 that the first
// pass deferred (NativeStoreMenu_gt-0257.cpp holds the small helpers).
//
// Translated from the disassembly (objdump -M intel of out/base.exe; the
// Hex-Rays output of these functions drops float arguments of several
// callees, e.g. 0x1405c8140 / 0x1405f2600 / 0x1405c8e10).
//
// Inline libstdc++ sequences (SSO string construction, inline _M_dispose,
// boost::function destroy, boost::detail weak_release) are reproduced as the
// original inlines them; landing pads are mirrored with small RAII guards
// that call the same original destructors.
//
// Proton Variant (0x48 bytes) / VariantList (8 Variants, 0x240 bytes) are
// handled raw (see Var48 below); upstream reference
// third_party/proton/proton-cb6a6d9ea5/shared/util/Variant.h.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
// ---- libc (original import thunks; asm names avoid GCC builtins) --------
std::uint64_t gb257_strlen(const char* s) __asm__("strlen");
void* gb257_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int gb257_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");

// ---- runtime ------------------------------------------------------------
void* sub_140af2030(std::uint64_t size);                                 // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(p, n)
char* sub_140ad2550(CxxString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140acf650(CxxString* s);                                        // _M_dispose
void sub_140ad2440(CxxString* dst, const CxxString* src);                // _M_assign
void sub_140075c40(CxxString* s, const char* lit, void* alloc);          // string(const char*)
void sub_140ae6750(void* node);                                          // _List_node_base::_M_unhook
std::int64_t sub_140acb700();                                            // steady_clock::now (ns)
[[noreturn]] void sub_140b99cb0();                                       // __throw_bad_function_call

// ---- Proton / game ------------------------------------------------------
char* sub_140008d50();                                                   // App singleton
void sub_140088ca0(void* sig_impl, void* variant);                       // Variant onChanged signal
void sub_140622750(void* variant);                                       // Variant::~Variant
void sub_140627e00(void* variant, CxxString* s);                         // Variant::Set(string)
void* sub_1405cfad0(void* vardb, CxxString* name);                       // VariantDB::GetVar
void* sub_1405cff00(void* vardb, CxxString* name);                       // VariantDB::GetFunction
void* sub_1405e98f0(void* entity, CxxString* name);                      // GetComponentByName
void sub_1405ec2b0(void* entity, CxxString* name, void* vlist, CxxString* name2);
void sub_1405f0550(void* entity);                                        // Entity::~Entity
void sub_1405e92c0(void* entity, void* component);                       // Entity::AddComponent
void sub_1405f22e0(void* vlist);
void sub_1405f30f0(void* entity, void* arg);
void* sub_1405e9310(void* entity, void* elem);
void sub_1405f0950(void* entity, CxxString* name, std::int32_t flag);
Vec2f* sub_1405fa930(Vec2f* out, void* entity);
void sub_14008b530(void* p);
void sub_1400057b0(void* counted);
void sub_14039a500(void* self);
void sub_14039c140(void* self);
void sub_140396de0(void* self, void* entity);
void sub_1403995d0(void* self, void* parent, void* elem, Vec2f* a, Vec2f* b, std::int32_t c);
void sub_14028c420(void* p, void* q, std::int32_t r);
char* sub_1405f6de0(void* parent, const float* rect, std::uint32_t color);
void sub_140396960(void* entity, const char* file);
void sub_1406160c0(void* component);
void sub_1406026b0(void* component);
void sub_1405f47c0(void* entity);
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y,
                    CxxString* text);
void sub_1405f2f00(void* entity);
void* sub_14062d8d0(std::int32_t which, void* rm);
Vec2f* sub_1405c8140(Vec2f* out, void* font, CxxString* text, float scale);
void sub_1405f2600(void* entity, std::uint32_t font, float scale);
void sub_1400ab140(void* fn_tmp, void* fn_dst);                          // boost::function assign
void sub_14008b3b0(void* conn_out, void* signal, void* slot);            // signal connect
void sub_1400040b0(void* slot);                                          // slot destructor
void sub_140078310(void* tracked_vec);                                   // tracked-object vector dtor
void sub_1408f72a0(void* src, std::int64_t ms);
void* sub_1408f3a30(void* out_vec, void* src);
void sub_1403a0ff0(void* vec);                                           // vector<0xe0 T> dtor
void sub_1405c51a0(std::uint32_t color, float a, float b, float c, float d);
void* sub_14062d950(void* rm);
void* sub_14062d9c0(void* rm);
void sub_1405c8e10(void* font, float x, float y, CxxString* text, float scale, void* extra);
void sub_1405e9590(void* entity, CxxString* fn);                         // call entity function
std::uint32_t sub_1400eeb70();                                           // current game tick
void sub_1408f3830(void* src, double w, double h);
std::uint8_t sub_1403968a0(void* self);
void sub_140398a50(void* self);
std::uint8_t sub_140398670(void* self, void* arg);
void sub_1403987e0(void* self);
void sub_140006e40(void* p);
void sub_14008aa50(void* p);
void* sub_14030d300();                                                   // AudioManager instance
std::uint32_t sub_1405bf190();
std::uint8_t sub_140076850(const CxxString* s, const char* lit);       // operator==(string, const char*)
void sub_1405e9bd0(void* entity, CxxString* name);
void sub_1405faa00(void* entity, const Vec2f* v);                       // SetSize2DEntity
void sub_1405eec20(void* entity, float x, float y, std::uint32_t ms, std::uint32_t interp);
void sub_1405f1340(void* entity);
void sub_1405f3ae0(void* e, std::int32_t a, std::uint32_t ms, std::int32_t b, std::uint32_t t);
void sub_1405f3f70(void* e, std::uint32_t ms, std::uint32_t t);
void sub_14039d1b0(void* self, std::int32_t keep);
__declspec(dllimport) void __stdcall glGetBooleanv(unsigned int pname, unsigned char* out);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
void sub_1405e3160();                                                    // g_globalBatcher.Flush
void sub_14079add0(void* vec, const void* cmd);                          // vector<0x1c T>::push_back
std::uint32_t sub_1405c4590(std::uint32_t color, std::uint32_t mod, float alpha);  // ColorCombine
void sub_1405db770(void* surf, float x, float y, std::int32_t fx, std::int32_t fy, std::uint32_t color,
                   float rot, const Vec2f* rot_pt);                     // Surface::BlitAnim
void sub_140004310(void* state);                                          // store state block dtor
std::uint8_t sub_140689040(void* data, void* state);                      // parse catalogue
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* e);                                              // __cxa_free_exception
void sub_140ac2970(void* e, const char* what);                            // exception ctor
void sub_140ac2ad0(void* e);                                              // its destructor
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_14007d7e0(void* uptr);                                           // unique_ptr<Entity> dtor
[[noreturn]] void sub_140b99a30(const char* what);                        // __throw_length_error
void sub_1400ab650(void* elem);                                           // 0x70-byte element dtor
void sub_140ad3540(CxxString* dst, CxxString* src);                       // string move assign
void* sub_1406b71b0(void* out, void* src);                                // transition settings copy
void sub_1405ea620(void* entity, CxxString* name);                        // Entity::Entity(string)
void sub_14008aa10(void* uptr, void* entity);                             // unique_ptr<Entity>::reset
Vec2f* sub_1405c3f50(Vec2f* out);                                         // screen size
void* sub_1405f7010(void* parent, const Vec2f* pos, const Vec2f* size, std::uint32_t color);
float sub_1405c4810(float v);
void sub_1405ee3e0(void* entity, std::uint32_t ms, std::int32_t a, std::uint32_t t);
void* sub_1405e9280(void* parent, void* child);                           // Entity::AddEntity
float sub_1405c4730(float v);
float sub_1405c4760(float v);
void sub_1405fab70(void* entity, const Vec2f* v);                         // SetPos2DEntity
void sub_14060f480(void* c);
void sub_1406065a0(void* c);
void sub_1403a51a0(void* c);
void sub_14060f300(void* c);
void sub_1405eb320(void* c);                                              // EntityComponent ctor
void sub_140007050(void* p);
void sub_1405ed160(void* c);                                              // EntityComponent dtor
void* sub_1405f1f50(void* out_rect, void* entity, std::int32_t flag);
void* sub_14079a5d0(void* out, std::int32_t w, std::int32_t h, float width);
void sub_1405f3410(void* entity, std::int32_t a, std::uint32_t ms, std::uint32_t t);
void sub_1403a0e60(void* slot, const void* bound);                        // signals2 slot ctor
void* sub_1400975d0(void* conn_out, void* signal, std::int32_t* group, void* slot);
void sub_140001cf0(void* conn, void* src);                                // connection assign
void sub_140001ae0(void* counted);                                        // weak_release
}

namespace gt::inventory {
namespace {

template <class T>
inline T& At(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}
inline char* Ptr(const void* base, std::uintptr_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// ---- std::string helpers (inline sequences of the original) --------------
inline void StrFree(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}
// SSO literal (n <= 15), stored with immediates by the original.
inline void StrLit(CxxString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    __builtin_memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->length = n;
}
inline void StrEmpty(CxxString* s) {
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}
// std::string(const char*) as inlined: strlen, _M_create for > 15, memcpy
// (single byte stored directly).
inline void StrFromCStr(CxxString* s, const char* p) {
    s->ptr = s->buf;
    std::uint64_t len = gb257_strlen(p);
    std::uint64_t cap = len;
    char* d;
    if (len > 0xf) {
        d = sub_140ad2550(s, &cap, 0);
        s->ptr = d;
        s->capacity = cap;
        gb257_memcpy(d, p, len);
        len = cap;
        d = s->ptr;
    } else if (len == 1) {
        s->buf[0] = *p;
        d = s->buf;
    } else if (len == 0) {
        d = s->buf;
    } else {
        gb257_memcpy(s->buf, p, len);
        d = s->ptr;
    }
    d[len] = 0;
    s->length = len;
}
// Runs _M_dispose on unwind while armed.
struct StrGuard {
    CxxString* s;
    ~StrGuard() {
        if (s) sub_140acf650(s);
    }
};
struct MemGuard {
    void* p;
    std::uint64_t size;
    ~MemGuard() {
        if (p) sub_140af1ff0(p, size);
    }
};

// ---- Proton Variant -------------------------------------------------------
struct Var48 {
    std::int32_t type;          // +0x00 (3 VECTOR2, 6 ENTITY, 8 RECT)
    std::uint8_t unknown_04[4];
    void* pvoid;                // +0x08
    std::uint8_t var[16];       // +0x10
    CxxString str;              // +0x20
    void* sig;                  // +0x40 boost::signal* onChanged
};
static_assert(offsetof(Var48, pvoid) == 0x08);
static_assert(offsetof(Var48, var) == 0x10);
static_assert(offsetof(Var48, str) == 0x20);
static_assert(offsetof(Var48, sig) == 0x40);
static_assert(sizeof(Var48) == 0x48);

inline void VarChanged(Var48* v) {
    if (v->sig != nullptr) sub_140088ca0(At<void*>(v->sig, 8), v);
}
// Variant::operator=(const Variant&) as inlined.
inline void VarAssign(Var48* dst, const Var48* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    __builtin_memcpy(dst->var, src->var, 16);
    sub_140ad2440(&dst->str, &src->str);
    VarChanged(dst);
}
struct VarList {
    Var48 v[8];
};
static_assert(sizeof(VarList) == 0x240);
inline void VarListInit(VarList* l) {
    for (int i = 0; i < 8; ++i) {
        StrEmpty(&l->v[i].str);
        l->v[i].sig = nullptr;
        l->v[i].type = 0;
    }
}
inline void VarListDestroy(VarList* l) {
    for (int i = 7; i >= 0; --i) sub_140622750(&l->v[i]);
}
struct VarListGuard {
    VarList* l;
    ~VarListGuard() {
        if (l) VarListDestroy(l);
    }
};
struct VarGuard {
    void* v;
    ~VarGuard() {
        if (v) sub_140622750(v);
    }
};

// ---- boost helpers -----------------------------------------------------------
inline void BoostFnDestroy(std::uint64_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uint64_t{1});
        if (mgr) mgr(storage, storage, 2);
    }
}
// boost::detail::sp_counted_base::weak_release() as inlined.
inline void WeakRelease(void* pi) {
    if (pi == nullptr) return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(Ptr(pi, 0xc)), 1, __ATOMIC_SEQ_CST) != 0)
        return;
    void** vt = *reinterpret_cast<void***>(pi);
    auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (reinterpret_cast<void*>(destroy) == GB_GP(void, 0x1400014a0))
        reinterpret_cast<void (*)(void*)>(vt[1])(pi);
    else
        destroy(pi);
}

// boost::signals2 slot as built on the stack: tracked-object vector +
// boost::function (vtable word + 3 storage words).
struct Slot {
    std::uint64_t tracked[3];  // +0x00
    std::uint64_t vt;          // +0x18
    std::uint64_t st[3];       // +0x20
};
static_assert(offsetof(Slot, vt) == 0x18);

// Screen size globals (int* stored in .refptr-like slots).
inline std::int32_t* ScreenWPtr() { return GB_G(std::int32_t*, 0x140d099a0); }
inline std::int32_t* ScreenHPtr() { return GB_G(std::int32_t*, 0x140d099b0); }

}  // namespace

// ===========================================================================
// 0x14039b1d0: builds one store button: overlay rect from closure
// {+0 owner, +8 Entity** parent, +0x10 int[2] pos, +0x18 int[2] size,
// +0x20 ctx} scaled by d[0..3], names it, adds two components, adds a
// "label" text entity (font 0 or 1 chosen so the text fits) and connects
// "OnButtonSelected" to a heap lambda {owner, ctx, a5, name}.
void BuildButton_14039b1d0(char* cl, const char* name, const char* text, const double* d,
                           std::int32_t a5) {
    const std::int32_t* sz = At<std::int32_t*>(cl, 0x18);
    float sx = static_cast<float>(static_cast<double>(sz[0]) * d[2]);
    float sy = static_cast<float>(static_cast<double>(sz[1]) * d[3]);
    const std::int32_t* pos = At<std::int32_t*>(cl, 0x10);
    float py = static_cast<float>(static_cast<double>(pos[1]) * d[1]);
    float px = static_cast<float>(static_cast<double>(pos[0]) * d[0]);
    alignas(16) float rect[4];
    rect[0] = px;
    rect[1] = py;
    rect[2] = sx + px;
    rect[3] = sy + py;
    char* ent = sub_1405f6de0(*At<void**>(cl, 8), rect, 0xccb887ffu);

    {
        CxxString s;
        StrFromCStr(&s, name);
        StrGuard g{&s};
        sub_140ad2440(reinterpret_cast<CxxString*>(ent + 0x28), &s);
        g.s = nullptr;
        StrFree(&s);
    }
    sub_140396960(ent, GB_GP(const char, 0x140c360c9));  // "game/gui_box_upwhite.rttex"
    {
        void* c = sub_140af2030(0xd8);
        MemGuard mg{c, 0xd8};
        sub_1406160c0(c);
        mg.p = nullptr;
        sub_1405e92c0(ent, c);
    }
    {
        void* c = sub_140af2030(0x128);
        MemGuard mg{c, 0x128};
        sub_1406026b0(c);
        mg.p = nullptr;
        sub_1405e92c0(ent, c);
    }
    sub_1405f47c0(ent);

    void* label;
    {
        CxxString t;
        StrFromCStr(&t, text);
        StrGuard gt_{&t};
        float y = static_cast<float>(static_cast<double>(*ScreenHPtr()) * d[3] *
                                     GB_G(double, 0x140c36860));
        CxxString nm;
        StrLit(&nm, "label", 5);
        StrGuard gn{&nm};
        float x = static_cast<float>(static_cast<double>(*ScreenWPtr()) * d[2] *
                                     GB_G(double, 0x140c36868));
        label = sub_1405f63c0(ent, nm.ptr, 5, x, y, &t);
        gn.s = nullptr;
        StrFree(&nm);
        gt_.s = nullptr;
        StrFree(&t);
    }
    sub_1405f2f00(label);

    const float one = GB_G(float, 0x140c368c0);
    float w = static_cast<float>(static_cast<double>(*ScreenWPtr()) * d[2] -
                                 GB_G(double, 0x140c36870));
    float avail = (one < w) ? w : one;
    std::uint32_t font;
    float scale;
    {
        CxxString t;
        StrFromCStr(&t, text);
        StrGuard gt_{&t};
        char* app = sub_140008d50();
        void* f0 = sub_14062d8d0(0, app + 0x2c0);
        Vec2f m0;
        sub_1405c8140(&m0, f0, &t, GB_G(float, 0x140c368c0));
        scale = avail / m0.x;
        if (one >= scale) {
            font = 0;
        } else {
            app = sub_140008d50();
            void* f1 = sub_14062d8d0(1, app + 0x2c0);
            Vec2f m1;
            sub_1405c8140(&m1, f1, &t, GB_G(float, 0x140c368c0));
            scale = avail / m1.x;
            font = 1;
        }
        gt_.s = nullptr;
        StrFree(&t);
    }
    sub_1405f2600(label, font, scale);

    CxxString ev;
    ev.ptr = ev.buf;
    std::uint64_t cap = 0x10;
    char* evp = sub_140ad2550(&ev, &cap, 0);
    ev.ptr = evp;
    ev.capacity = cap;
    __builtin_memcpy(evp, GB_GP(const char, 0x140c36850), 16);  // "OnButtonSelected"
    ev.ptr[cap] = 0;
    ev.length = cap;
    StrGuard gev{&ev};

    void* fo = sub_1405cff00(ent + 0x78, &ev);
    void* owner = At<void*>(cl, 0);
    void* ctx = At<void*>(cl, 0x20);
    Slot slot;
    slot.tracked[0] = 0;
    slot.tracked[1] = 0;
    slot.tracked[2] = 0;
    slot.vt = 0;
    char* lam = static_cast<char*>(sub_140af2030(0x20));
    At<void*>(lam, 0) = owner;
    At<void*>(lam, 8) = ctx;
    At<std::int32_t>(lam, 0x10) = a5;
    At<const char*>(lam, 0x18) = name;
    {
        struct {
            std::uint64_t vt;
            std::uint64_t st[3];
        } tmp;
        tmp.st[0] = reinterpret_cast<std::uint64_t>(lam);
        tmp.vt = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c366a0));
        struct AssignGuard {
            decltype(tmp)* t;
            Slot* s;
            ~AssignGuard() {
                if (!t) return;
                BoostFnDestroy(t->vt, t->st);
                BoostFnDestroy(s->vt, s->st);
                sub_140078310(s);
            }
        } ag{&tmp, &slot};
        sub_1400ab140(&tmp, &slot.vt);
        ag.t = nullptr;
        BoostFnDestroy(tmp.vt, tmp.st);
    }
    {
        struct SlotGuard {
            Slot* s;
            ~SlotGuard() {
                if (s) sub_1400040b0(s);
            }
        } sg{&slot};
        void* conn[2];
        sub_14008b3b0(conn, At<void*>(fo, 0x18), &slot);
        sg.s = nullptr;
        WeakRelease(conn[1]);
    }
    sub_1400040b0(&slot);
    gev.s = nullptr;
    StrFree(&ev);
}

// ===========================================================================
// 0x14039b980: per-frame update of the store menu.  When the presentation is
// ready (+0x389) it hands the parsed layout to the std::function at +0x110
// (bad_function_call when empty) or, if the layout cannot be shown, draws
// the "Shop presentation unavailable" notice; otherwise it fires "OnRender"
// with pos2d (0,0) on every child entity and on the root.
void Update_14039b980(char* self) {
    if (At<std::uint8_t>(self, 0x389) == 0) {
        alignas(16) Var48 v;  // Variant(CL_Vec2f(0, 0)); +0x08/+0x18 left unwritten
        At<std::uint64_t>(v.var, 0) = 0;
        StrEmpty(&v.str);
        v.sig = nullptr;
        v.type = 3;
        alignas(16) VarList vl;
        VarGuard vg{&v};
        VarListInit(&vl);
        VarListGuard lg{&vl};
        vl.v[0].type = 3;
        __builtin_memcpy(&vl.v[0].pvoid, &v.pvoid, 8);  // unwritten stack word
        __builtin_memcpy(vl.v[0].var, v.var, 16);
        sub_140ad2440(&vl.v[0].str, &v.str);
        VarChanged(&vl.v[0]);
        vg.v = nullptr;
        sub_140622750(&v);

        char* it = At<char*>(self, 0x1e8);
        char* end = At<char*>(self, 0x1f0);
        for (; end != it; it += 0x10) {
            CxxString a;
            CxxString n;
            StrLit(&a, "pos2d", 5);
            StrLit(&n, "OnRender", 8);
            StrGuard ga{&a};
            StrGuard gn{&n};
            sub_1405ec2b0(At<void*>(it, 0), &n, &vl, &a);
            gn.s = nullptr;
            StrFree(&n);
            ga.s = nullptr;
            StrFree(&a);
        }
        void* root = At<void*>(self, 0x178);
        if (root == nullptr) root = At<void*>(self, 0x170);
        if (root != nullptr) {
            CxxString a;
            CxxString n;
            char alloc;
            sub_140075c40(&a, GB_GP(const char, 0x140c35fe1), &alloc);  // "pos2d"
            StrGuard ga{&a};
            sub_140075c40(&n, GB_GP(const char, 0x140c36121), &alloc);  // "OnRender"
            StrGuard gn{&n};
            sub_1405ec2b0(root, &n, &vl, &a);
            gn.s = nullptr;
            StrFree(&n);
            ga.s = nullptr;
            StrFree(&a);
        }
        lg.l = nullptr;
        VarListDestroy(&vl);
        return;
    }

    std::int64_t ms = sub_140acb700() / 1000000;
    void* root = At<void*>(self, 0x170);
    char* src = At<char*>(self, 0x1c0);
    if (src != nullptr && At<void*>(self, 0x1c8) != nullptr && At<void*>(self, 0x120) != nullptr) {
        if (root != nullptr && At<std::uint8_t>(self, 0x3c0) == 0 &&
            !(At<double>(src, 0x138) > 0.0) && At<std::uint8_t>(src, 0x1a8) == 0) {
            sub_1408f72a0(src, ms);
            At<std::uint8_t>(src, 0x1a8) = 1;
        } else {
            sub_1408f72a0(src, ms);
        }
        alignas(16) std::uint8_t vec[0x18];
        sub_1408f3a30(vec, At<void*>(self, 0x1c0));
        struct VecGuard {
            void* v;
            ~VecGuard() {
                if (v) sub_1403a0ff0(v);
            }
        } vgd{vec};
        void* arg = At<void*>(self, 0x1c8);
        if (At<void*>(self, 0x120) == nullptr) sub_140b99cb0();
        At<void (*)(void*, void*, void*)>(self, 0x128)(self + 0x110, arg, vec);
        vgd.v = nullptr;
        sub_1403a0ff0(vec);
        return;
    }
    if (root == nullptr) return;
    if (At<std::uint8_t>(self, 0x3c0) != 0) return;
    if (static_cast<std::uint64_t>(ms) < At<std::uint64_t>(self, 0x1e0)) return;

    std::int32_t* wp = ScreenWPtr();
    const float one = GB_G(float, 0x140c368c0);
    float x3 = GB_G(float, 0x140c36878);
    float x0 = static_cast<float>(*wp) - GB_G(float, 0x140c3687c);
    if (x3 > x0) x3 = (one < x0) ? x0 : one;
    sub_1405c51a0(0x241c11ebu, GB_G(float, 0x140c36884), GB_G(float, 0x140c36880), x3, 64.0f);

    char* app = sub_140008d50();
    void* font = sub_14062d950(app + 0x2c0);
    sub_1405c8e10(font, GB_G(float, 0x140c36888), GB_G(float, 0x140c36884),
                  reinterpret_cast<CxxString*>(self + 0x368), one, nullptr);

    char alloc;
    {
        app = sub_140008d50();
        void* f2 = sub_14062d9c0(app + 0x2c0);
        CxxString t;
        sub_140075c40(&t, GB_GP(const char, 0x140c360e8), &alloc);
        StrGuard g{&t};
        sub_1405c8e10(f2, GB_G(float, 0x140c36890), GB_G(float, 0x140c3688c), &t, 0.7f, nullptr);
        g.s = nullptr;
        sub_140acf650(&t);
    }
    {
        app = sub_140008d50();
        void* f3 = sub_14062d950(app + 0x2c0);
        CxxString t;
        sub_140075c40(&t, GB_GP(const char, 0x140c3611f), &alloc);  // "X"
        StrGuard g{&t};
        float xx = static_cast<float>(*wp) - GB_G(float, 0x140c36894);
        sub_1405c8e10(f3, xx, GB_G(float, 0x140c36898), &t, one, nullptr);
        g.s = nullptr;
        sub_140acf650(&t);
    }
}

// ===========================================================================
// 0x14039c140: rebuilds the item list of the store page: clears the
// std::list<Entity*> at page+0x48 (deleting the entities), lays out every
// item (0xc0-byte records at +0x310) with sub_1403995d0, copies the search
// text, resets "embed_data", re-targets the scroll component and shrinks
// its "boundsRect" bottom by 13.
void RebuildItems_14039c140(char* self) {
    char* page = At<char*>(self, 0x2c0);
    char* head = page + 0x48;
    char* node = At<char*>(page, 0x48);
    if (node != head) {
        do {
            void* val = At<void*>(node, 0x10);
            char* cur = node;
            node = At<char*>(node, 0);
            At<std::uint64_t>(page, 0x58) -= 1;
            sub_140ae6750(cur);
            sub_140af1ff0(cur, 0x18);
            if (val != nullptr) {
                sub_1405f0550(val);
                sub_140af1ff0(val, 0xf8);
            }
        } while (node != head);
        node = At<char*>(page, 0x48);
        while (node != head) {
            char* cur = node;
            node = At<char*>(node, 0);
            sub_140af1ff0(cur, 0x18);
        }
    }
    At<char*>(page, 0x50) = head;
    void* holder = At<void*>(self, 0x2b0);
    At<char*>(page, 0x48) = head;
    At<std::uint64_t>(page, 0x58) = 0;
    Vec2f cell;
    cell.x = 5.0f;
    cell.y = 5.0f;
    Vec2f off;
    sub_1405fa930(&off, holder);
    char* it = At<char*>(self, 0x310);
    char* end = At<char*>(self, 0x318);
    if (it != end) {
        float y = off.x - GB_G(float, 0x140c3689c);
        do {
            void* p = At<void*>(self, 0x2c0);
            char* e = it;
            it += 0xc0;
            off.x = y;
            sub_1403995d0(self, p, e, &cell, &off, 0);
        } while (end != it);
    }
    if (At<std::uint8_t>(self, 0x388) != 0) {
        void* arg = self + 0x328;
        if (At<void*>(self, 0x2c8) != nullptr) sub_1405f30f0(At<void*>(self, 0x2c8), arg);
        if (At<void*>(self, 0x188) != nullptr) sub_1405f30f0(At<void*>(self, 0x188), arg);
    }
    sub_140ad2440(reinterpret_cast<CxxString*>(self + 0x2f0),
                  reinterpret_cast<CxxString*>(self + 0x348));

    // One 0x48-byte stack slot is used first as std::string and then as the
    // Variant whose (unwritten) value bytes still hold that string's buffer.
    alignas(16) std::uint8_t raw[0x48];
    CxxString* s = reinterpret_cast<CxxString*>(raw);
    {
        StrLit(s, "embed_data", 10);
        StrGuard gs{s};
        void* var = sub_1405cfad0(At<char*>(self, 0x2c0) + 0x78, s);
        CxxString e;
        StrEmpty(&e);
        StrGuard ge{&e};
        sub_140627e00(var, &e);
        ge.s = nullptr;
        StrFree(&e);
        gs.s = nullptr;
        StrFree(s);
    }

    Var48* v = reinterpret_cast<Var48*>(raw);
    void* root = At<void*>(self, 0x2b8);
    StrEmpty(&v->str);
    v->sig = nullptr;
    v->type = 6;
    v->pvoid = root;
    alignas(16) VarList vl;
    VarListInit(&vl);
    VarListGuard lg{&vl};
    {
        VarGuard vg{v};
        vl.v[0].type = 6;
        vl.v[0].pvoid = root;
        __builtin_memcpy(vl.v[0].var, v->var, 16);
        sub_140ad2440(&vl.v[0].str, &v->str);
        VarChanged(&vl.v[0]);
        vg.v = nullptr;
    }
    sub_140622750(v);
    sub_1405f22e0(&vl);

    char* scroll;
    {
        StrLit(s, "Scroll", 6);
        StrGuard gs{s};
        scroll = static_cast<char*>(sub_1405e98f0(At<void*>(self, 0x2b8), s));
        gs.s = nullptr;
        StrFree(s);
    }
    char* db = scroll + 0x40;
    float r0, r1, r2, r3;
    {
        StrLit(s, "boundsRect", 10);
        StrGuard gs{s};
        Var48* b = static_cast<Var48*>(sub_1405cfad0(db, s));
        if (b->type == 0) {
            b->type = 8;
            __builtin_memset(b->var, 0, 16);
            VarChanged(b);
        }
        r0 = At<float>(b->var, 0);
        r1 = At<float>(b->var, 4);
        r2 = At<float>(b->var, 8);
        r3 = At<float>(b->var, 0xc);
        gs.s = nullptr;
        StrFree(s);
    }
    {
        StrLit(s, "boundsRect", 10);
        StrGuard gs{s};
        r1 = r1 - GB_G(float, 0x140c368a0);
        Var48* b = static_cast<Var48*>(sub_1405cfad0(db, s));
        b->type = 8;
        At<float>(b->var, 0) = r0;
        At<float>(b->var, 4) = r1;
        At<float>(b->var, 8) = r2;
        At<float>(b->var, 0xc) = r3;
        VarChanged(b);
        gs.s = nullptr;
        StrFree(s);
    }
    sub_14028c420(At<void*>(self, 0x2c0), self + 0x210, 0);
    lg.l = nullptr;
    VarListDestroy(&vl);
}

// ===========================================================================
// 0x14039d1b0: closes the open item dialog / preview of the store menu and,
// unless `keep`, rebuilds the item list and re-selects the item whose name
// matches the current selection (+0x2d0).
void CloseItem_14039d1b0(char* self, std::uint8_t keep) {
    char* p = At<char*>(self, 0x1c0);
    if (p != nullptr) {
        At<std::uint64_t>(p, 0x1b0) = 0;
        At<std::uint64_t>(p, 0x1b8) = 0;
        At<std::uint16_t>(p, 0x1aa) = 0;
        At<std::uint64_t>(p, 0x188) = 0;
        At<char*>(self, 0x1c0) = nullptr;
        sub_14008b530(p);
        sub_140af1ff0(p, 0x1c0);
        void* c = At<void*>(self, 0x1d0);
        At<std::uint64_t>(self, 0x1c8) = 0;
        At<std::uint64_t>(self, 0x1d0) = 0;
        if (c != nullptr) sub_1400057b0(c);
        At<std::int32_t>(self, 0x1d8) = -1;
    }
    if (At<std::uint8_t>(self, 0x1bd) == 1 && keep == 0) {
        char* b = At<char*>(self, 0x3a8);
        char* e = At<char*>(self, 0x3b0);
        if (e != b) {
            for (char* q = b; q != e; q += 0x70) {
                StrFree(reinterpret_cast<CxxString*>(q + 0x48));
                StrFree(reinterpret_cast<CxxString*>(q + 0x28));
                StrFree(reinterpret_cast<CxxString*>(q + 0x08));
            }
            At<char*>(self, 0x3b0) = b;
        }
        At<std::uint8_t>(self, 0x1bd) = 0;
    }
    char* dlg = At<char*>(self, 0x178);
    if (dlg == nullptr) return;
    At<std::uint64_t>(self, 0x1a8) += 1;
    At<char*>(self, 0x178) = nullptr;
    sub_1405f0550(dlg);
    sub_140af1ff0(dlg, 0xf8);
    char* root = At<char*>(self, 0x170);
    At<std::uint64_t>(self, 0x1b0) = 0;
    At<std::uint32_t>(self, 0x1b8) = 0;
    At<std::uint64_t>(self, 0x180) = 0;
    At<std::uint64_t>(self, 0x188) = 0;
    At<std::uint64_t>(self, 0x198) = 0;
    At<std::uint64_t>(self, 0x1a0) = 0;
    if (root == nullptr) return;
    if (At<std::uint8_t>(self, 0x3c0) != 0) return;
    if (keep == 0 && At<std::uint8_t>(self, 0x389) == 0) {
        At<std::uint64_t>(self, 0x2c8) = 0;
        char alloc;
        {
            CxxString t;
            sub_140075c40(&t, GB_GP(const char, 0x140c3608a), &alloc);  // "TextBG"
            StrGuard g{&t};
            sub_1405f0950(root, &t, 0);
            g.s = nullptr;
            sub_140acf650(&t);
        }
        {
            void* r = At<void*>(self, 0x170);
            CxxString t;
            sub_140075c40(&t, GB_GP(const char, 0x140c360c0), &alloc);  // "ButtonBG"
            StrGuard g{&t};
            sub_1405f0950(r, &t, 0);
            g.s = nullptr;
            sub_140acf650(&t);
        }
        sub_14039a500(self);
        sub_14039c140(self);
        if (At<void*>(self, 0x170) == nullptr) return;
        if (At<std::uint8_t>(self, 0x3c0) != 0) return;
    }
    char* page = At<char*>(self, 0x2c0);
    if (page == nullptr) return;
    char* it = At<char*>(self, 0x310);
    char* end = At<char*>(self, 0x318);
    if (it == end) return;
    std::uint64_t len = At<std::uint64_t>(self, 0x2d8);
    const char* sel = At<const char*>(self, 0x2d0);
    for (;; it += 0xc0) {
        if (end == it) return;
        if (At<std::uint64_t>(it, 8) != len) continue;
        if (len == 0) break;
        if (gb257_memcmp(At<const void*>(it, 0), sel, len) == 0) break;
    }
    if (At<std::int32_t>(it, 0x88) == 0) return;
    void* w = sub_1405e9310(page, it);
    if (w == nullptr) return;
    sub_140396de0(self, w);
}

// ===========================================================================
// 0x14039c890: OnUpdate tick of the store menu.  Calls "OnUpdate" on the
// timed children (vector<{unique Entity*, u32 start, u32 duration}> at
// +0x1e8), removes the expired ones (std::remove_if + erase, inlined), ticks
// the presentation source at +0x1c0, consumes one queued command from its
// std::deque and finally closes the presentation after a timeout.
namespace {
struct TimedChild {
    char* ent;            // +0x00 (owning, Entity of 0xf8 bytes)
    std::uint32_t start;  // +0x08
    std::uint32_t dur;    // +0x0c
};
static_assert(sizeof(TimedChild) == 0x10);
inline void DeleteEntity(char* e) {
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}
}  // namespace

void Tick_14039c890(char* self) {
    {
        TimedChild* it = At<TimedChild*>(self, 0x1e8);
        TimedChild* end = At<TimedChild*>(self, 0x1f0);
        for (; end != it; ++it) {
            CxxString s;
            StrLit(&s, "OnUpdate", 8);
            StrGuard g{&s};
            sub_1405e9590(it->ent, &s);
            g.s = nullptr;
            StrFree(&s);
        }
    }
    {
        TimedChild* end = At<TimedChild*>(self, 0x1f0);
        TimedChild* first = At<TimedChild*>(self, 0x1e8);
        // std::find_if with the tick getter (0x1400eeb70) inlined
        for (; first != end; ++first) {
            char* a = sub_140008d50();
            char* b = sub_140008d50();
            std::uint32_t now = At<std::uint8_t>(b, 0x1e4) != 0 ? At<std::uint32_t>(a, 0x1cc)
                                                                 : At<std::uint32_t>(a, 0x1d4);
            if (now - first->start >= first->dur) break;
        }
        if (end != first) {
            for (TimedChild* i = first + 1; end != i; ++i) {
                std::uint32_t now = sub_1400eeb70();
                if (now - i->start >= i->dur) continue;
                char* moved = i->ent;
                i->ent = nullptr;
                char* old = first->ent;
                first->ent = moved;
                if (old != nullptr) DeleteEntity(old);
                first->start = i->start;
                first->dur = i->dur;
                ++first;
            }
            if (end != first) {
                // vector::erase(first, end)
                TimedChild* vend = At<TimedChild*>(self, 0x1f0);
                if (end != vend) {
                    TimedChild* d = first;
                    for (TimedChild* i = end; i != vend; ++i, ++d) {
                        char* moved = i->ent;
                        i->ent = nullptr;
                        char* old = d->ent;
                        d->ent = moved;
                        if (old != nullptr) DeleteEntity(old);
                        d->start = i->start;
                        d->dur = i->dur;
                    }
                    vend = At<TimedChild*>(self, 0x1f0);
                    first = reinterpret_cast<TimedChild*>(reinterpret_cast<char*>(first) +
                                                          (reinterpret_cast<char*>(vend) -
                                                           reinterpret_cast<char*>(end)));
                }
                if (first != vend) {
                    for (TimedChild* i = first; i != vend; ++i)
                        if (i->ent != nullptr) DeleteEntity(i->ent);
                    At<TimedChild*>(self, 0x1f0) = first;
                }
            }
        }
    }
    char alloc;
    static constexpr std::uintptr_t kRoots[2] = {0x170, 0x178};
    for (std::uintptr_t off : kRoots) {
        void* root = At<void*>(self, off);
        if (root == nullptr) continue;
        CxxString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c3612a), &alloc);  // "OnUpdate"
        StrGuard g{&s};
        sub_1405e9590(root, &s);
        g.s = nullptr;
        StrFree(&s);
    }

    std::uint8_t closing;
    char* src = At<char*>(self, 0x1c0);
    if (src == nullptr) {
        closing = At<std::uint8_t>(self, 0x3c0);
    } else {
        double w = static_cast<double>(static_cast<float>(*ScreenWPtr()));
        double h = static_cast<double>(static_cast<float>(*ScreenHPtr()));
        sub_1408f3830(src, w, h);
        if (At<void*>(self, 0x160) != nullptr) {
            char* s2 = At<char*>(self, 0x1c0);
            At<void*>(s2, 0x198) = At<void* (*)(void*)>(self, 0x168)(self + 0x150);
        }
        std::uint8_t ready = 0;
        if (At<void*>(self, 0x170) != nullptr && At<std::uint8_t>(self, 0x3c0) == 0) {
            char* cur = At<char*>(self, 0x1c8);
            if (cur != nullptr && At<std::uint64_t>(cur, 8) == At<std::uint64_t>(self, 0x190))
                ready = sub_1403968a0(self);
        }
        char* q = At<char*>(self, 0x1c0);
        if (ready == 0) {
            At<std::int32_t>(self, 0x1d8) = -1;
            // std::deque<24-byte T> at q+0x98: clear()
            std::uint64_t s_cur = At<std::uint64_t>(q, 0xa8);
            std::uint64_t s_first = At<std::uint64_t>(q, 0xb0);
            std::uint64_t s_last = At<std::uint64_t>(q, 0xb8);
            std::uint64_t s_node = At<std::uint64_t>(q, 0xc0);
            At<std::uint16_t>(q, 0x1aa) = 0;
            char** f_node = At<char**>(q, 0xe0);
            At<std::uint64_t>(q, 0x188) = 0;
            At<std::uint64_t>(q, 0x1b0) = 0;
            At<std::uint64_t>(q, 0x1b8) = 0;
            for (char** n = reinterpret_cast<char**>(s_node) + 1; n < f_node + 1; ++n)
                sub_140af1ff0(*n, 0x1f8);
            At<std::uint64_t>(q, 0xc8) = s_cur;
            At<std::uint64_t>(q, 0xd0) = s_first;
            At<std::uint64_t>(q, 0xd8) = s_last;
            At<std::uint64_t>(q, 0xe0) = s_node;
        }
        char* tick_src = At<char*>(self, 0x1c0);
        At<std::uint8_t>(q, 0x1a9) = ready;
        std::int64_t ms = sub_140acb700() / 1000000;
        sub_1408f72a0(tick_src, ms);

        char* dq = At<char*>(self, 0x1c0);
        char* cur = At<char*>(dq, 0xa8);
        if (At<char*>(dq, 0xc8) == cur) {
            closing = At<std::uint8_t>(self, 0x3c0);
        } else {
            std::uint32_t kind = At<std::uint32_t>(cur, 0);
            void* arg = At<void*>(cur, 8);
            std::uint64_t id = At<std::uint64_t>(cur, 0x10);
            // pop_front
            if (cur == At<char*>(dq, 0xb8) - 0x18) {
                sub_140af1ff0(At<void*>(dq, 0xb0), 0x1f8);
                char** node = At<char**>(dq, 0xc0);
                char* nf = node[1];
                At<char**>(dq, 0xc0) = node + 1;
                At<char*>(dq, 0xb0) = nf;
                At<char*>(dq, 0xb8) = nf + 0x1f8;
                cur = nf;
            } else {
                cur += 0x18;
            }
            At<char*>(dq, 0xa8) = cur;

            closing = At<std::uint8_t>(self, 0x3c0);
            if (At<void*>(self, 0x170) != nullptr && closing == 0) {
                if (sub_1403968a0(self) != 0 && id == At<std::uint64_t>(self, 0x190)) {
                    if (kind == 1) {
                        sub_140398a50(self);
                    } else if (kind != 2) {
                        if (sub_140398670(self, arg) != 0) sub_1403987e0(self);
                    } else if (At<void*>(self, 0x140) != nullptr) {
                        std::int64_t t = sub_140acb700();
                        void* a1 = arg;
                        std::int64_t a4 = t / 1000000;
                        void* p3 = At<char*>(self, 0x1c0) + 0xe8;
                        void* p1 = At<void*>(self, 0x1c8);
                        if (At<void*>(self, 0x140) == nullptr) sub_140b99cb0();
                        At<void (*)(void*, void*, void**, void*, std::int64_t*)>(self, 0x148)(
                            self + 0x130, p1, &a1, p3, &a4);
                    }
                }
                closing = At<std::uint8_t>(self, 0x3c0);
            }
        }
    }
    if (closing == 0) return;
    if (sub_1400eeb70() - At<std::uint32_t>(self, 0x3c4) < At<std::uint32_t>(self, 0x2a8)) return;
    sub_140006e40(self + 0x3c8);
    char* p = At<char*>(self, 0x1c0);
    At<char*>(self, 0x1c0) = nullptr;
    if (p != nullptr) {
        sub_14008b530(p);
        sub_140af1ff0(p, 0x1c0);
    }
    void* c = At<void*>(self, 0x1d0);
    At<std::uint64_t>(self, 0x1c8) = 0;
    At<std::uint64_t>(self, 0x1d0) = 0;
    if (c != nullptr) sub_1400057b0(c);
    sub_14008aa50(self + 0x170);
    char* b = At<char*>(self, 0x3a8);
    char* e = At<char*>(self, 0x3b0);
    At<std::uint8_t>(self, 0x3c0) = 0;
    At<std::uint64_t>(self, 0x2b0) = 0;
    At<std::uint64_t>(self, 0x2b8) = 0;
    At<std::uint64_t>(self, 0x2c0) = 0;
    At<std::uint64_t>(self, 0x2c8) = 0;
    if (b != e) {
        for (char* q = b; q != e; q += 0x70) {
            StrFree(reinterpret_cast<CxxString*>(q + 0x48));
            StrFree(reinterpret_cast<CxxString*>(q + 0x28));
            StrFree(reinterpret_cast<CxxString*>(q + 0x08));
        }
        At<char*>(self, 0x3b0) = b;
    }
}

// ===========================================================================
// 0x14039eef0: closes the store menu (fade-out of the root, "ic_size2d"
// shrink animation configured by the transition settings at +0x238
// "none"/"linear"/"smooth", fade of "ButtonBG"/"Darken", close callbacks and
// the "audio/dialog_close.wav" sound).  With a presentation active (+0x389)
// it only drains the presentation's queue and fires the callbacks.
namespace {
// AudioManager vtable slot 0x20 (Play) unless it is the no-op 0x1405c0240.
inline void PlayCloseSound(bool direct_dispose) {
    void* am = sub_14030d300();
    auto play = *reinterpret_cast<void (**)(void*, CxxString*, std::uint64_t, std::uint64_t,
                                             std::uint32_t, std::uint32_t)>(
        *reinterpret_cast<char**>(am) + 0x20);
    CxxString s;
    char alloc;
    sub_140075c40(&s, GB_GP(const char, 0x140c36205), &alloc);  // "audio/dialog_close.wav"
    StrGuard g{&s};
    if (reinterpret_cast<void*>(play) != GB_GP(void, 0x1405c0240)) play(am, &s, 0, 0, 1, 0);
    g.s = nullptr;
    if (direct_dispose)
        sub_140acf650(&s);
    else
        StrFree(&s);
}
inline void FadeNamedChild(char* self, const char* lit, std::int32_t ms) {
    std::uint32_t t = sub_1405bf190();
    void* root = At<void*>(self, 0x170);
    CxxString s;
    char alloc;
    sub_140075c40(&s, lit, &alloc);
    StrGuard g{&s};
    void* e = sub_1405e9310(root, &s);
    if (e != nullptr) {
        sub_1405f3ae0(e, 1, ms, 0, t);
        sub_1405f3f70(e, ms, t);
    }
    g.s = nullptr;
    StrFree(&s);
}
}  // namespace

void Close_14039eef0(char* self) {
    if (At<void*>(self, 0x170) == nullptr) return;
    if (At<std::uint8_t>(self, 0x3c0) != 0) return;
    std::uint8_t presenting = At<std::uint8_t>(self, 0x389);
    At<std::uint8_t>(self, 0x3c0) = 1;
    if (presenting == 0) {
        sub_14039d1b0(self, 0);
        std::uint64_t gen = At<std::uint64_t>(self, 0x190);
        At<std::uint8_t>(self, 0x3c0) = 0;
        if (gen != ~std::uint64_t{0}) At<std::uint64_t>(self, 0x190) = gen + 1;
        if (At<void*>(self, 0xa0) != nullptr) At<void (*)(void*)>(self, 0xa8)(self + 0x90);
        {
            char* holder = At<char*>(self, 0x2b0);
            CxxString s;
            char alloc;
            sub_140075c40(&s, GB_GP(const char, 0x140c3621c), &alloc);  // "StoreMenuClosing"
            StrGuard g{&s};
            sub_140ad2440(reinterpret_cast<CxxString*>(holder + 0x28), &s);
            g.s = nullptr;
            StrFree(&s);
        }
        std::uint32_t timeout;
        std::uint32_t interp;
        std::uint32_t ms;
        if (At<std::uint8_t>(self, 0x211) == 0) {
            timeout = 0x1f5;
            interp = 3;
            ms = 0x1c2;
        } else {
            CxxString* mode = reinterpret_cast<CxxString*>(self + 0x238);
            if (sub_140076850(mode, GB_GP(const char, 0x140c361ba)) != 0) {  // "none"
                timeout = 1;
                ms = 0;
            } else {
                ms = At<std::uint32_t>(self, 0x25c);
                timeout = ms + 1;
            }
            interp = 0;
            if (sub_140076850(mode, GB_GP(const char, 0x140c361ee)) == 0) {  // "linear"
                std::uint8_t sm = sub_140076850(mode, GB_GP(const char, 0x140c361f5));  // "smooth"
                interp = (sm == 0 ? 2u : 0u) + 1;
            }
        }
        At<std::uint32_t>(self, 0x2a8) = timeout;
        {
            void* holder = At<void*>(self, 0x2b0);
            CxxString s;
            char alloc;
            sub_140075c40(&s, GB_GP(const char, 0x140c3622d), &alloc);  // "ic_size2d"
            StrGuard g{&s};
            sub_1405e9bd0(holder, &s);
            g.s = nullptr;
            StrFree(&s);
        }
        Vec2f cur;
        sub_1405fa930(&cur, At<void*>(self, 0x2b0));
        Vec2f target;
        target.x = cur.x;
        target.y = GB_G(float, 0x140c368d0);
        void* holder = At<void*>(self, 0x2b0);
        if (ms == 0)
            sub_1405faa00(holder, &target);
        else
            sub_1405eec20(holder, target.x, target.y, ms, interp);
        if (At<void*>(self, 0x80) != nullptr) {
            std::int32_t arg = 0;
            At<void (*)(void*, std::int32_t*)>(self, 0x88)(self + 0x70, &arg);
        }
        PlayCloseSound(false);
        sub_1405f1340(At<void*>(self, 0x170));
        FadeNamedChild(self, GB_GP(const char, 0x140c360c0), ms);  // "ButtonBG"
        FadeNamedChild(self, GB_GP(const char, 0x140c361a9), ms);  // "Darken"
        At<std::uint8_t>(self, 0x3c0) = 1;
        At<std::uint32_t>(self, 0x3c4) = sub_1400eeb70();
        if (At<void*>(self, 0x60) != nullptr) {
            std::uint8_t arg = 0;
            At<void (*)(void*, std::uint8_t*)>(self, 0x68)(self + 0x50, &arg);
        }
        return;
    }

    std::uint64_t gen = At<std::uint64_t>(self, 0x190);
    if (gen != ~std::uint64_t{0}) At<std::uint64_t>(self, 0x190) = gen + 1;
    char* src = At<char*>(self, 0x1c0);
    if (src != nullptr) {
        std::int64_t now_ms = sub_140acb700() / 1000000;
        sub_1408f72a0(src, now_ms);
        // presentation command deque (src+0x98): clear()
        std::uint64_t s_cur = At<std::uint64_t>(src, 0xa8);
        std::uint64_t s_first = At<std::uint64_t>(src, 0xb0);
        std::uint64_t s_last = At<std::uint64_t>(src, 0xb8);
        std::uint64_t s_node = At<std::uint64_t>(src, 0xc0);
        At<std::uint16_t>(src, 0x1aa) = 0;
        char** f_node = At<char**>(src, 0xe0);
        At<std::uint8_t>(src, 0x1a8) = 0;
        At<std::uint64_t>(src, 0x1b0) = 0;
        At<std::uint64_t>(src, 0x1b8) = 0;
        At<std::uint64_t>(src, 0x188) = 0;
        for (char** n = reinterpret_cast<char**>(s_node) + 1; n < f_node + 1; ++n)
            sub_140af1ff0(*n, 0x1f8);
        At<std::uint64_t>(src, 0xc8) = s_cur;
        At<std::uint64_t>(src, 0xd0) = s_first;
        At<std::uint64_t>(src, 0xd8) = s_last;
        At<std::uint64_t>(src, 0xe0) = s_node;
    }
    char* item = At<char*>(self, 0x1c8);
    std::uint32_t timeout = 1;
    At<std::int32_t>(self, 0x1d8) = -1;
    if (item != nullptr) timeout = At<std::uint32_t>(item, 0x144);
    At<std::uint32_t>(self, 0x2a8) = timeout;
    At<std::uint32_t>(self, 0x3c4) = sub_1400eeb70();
    if (At<void*>(self, 0xa0) != nullptr) At<void (*)(void*)>(self, 0xa8)(self + 0x90);
    if (At<void*>(self, 0x80) != nullptr) {
        std::int32_t arg = 0;
        At<void (*)(void*, std::int32_t*)>(self, 0x88)(self + 0x70, &arg);
    }
    if (At<void*>(self, 0x60) != nullptr) {
        std::uint8_t arg = 0;
        At<void (*)(void*, std::uint8_t*)>(self, 0x68)(self + 0x50, &arg);
    }
    PlayCloseSound(true);
}

// ===========================================================================
// 0x14039f4c0: destroys the menu content and resets the store state block
// at +0x310 to a default-constructed value (move assignment inlined):
// items vector<0xc0 T>, strings +0x328 / +0x348 / +0x368 ("SHOP"),
// flags u16 +0x388, vector<0x48 T> +0x390.
namespace {
// basic_string::operator=(basic_string&&) as inlined by the original.
inline void StrMoveAssign(CxxString* dst, CxxString* src) {
    if (src->ptr == src->buf) {
        std::uint64_t n = src->length;
        if (n != 0) {
            if (n == 1)
                dst->ptr[0] = src->buf[0];
            else
                gb257_memcpy(dst->ptr, src->ptr, n);
        }
        dst->ptr[n] = 0;
        dst->length = n;
    } else {
        char* data = nullptr;
        std::uint64_t cap = 0;
        if (dst->ptr != dst->buf) {
            data = dst->ptr;
            cap = dst->capacity;
        }
        dst->ptr = src->ptr;
        dst->length = src->length;
        dst->capacity = src->capacity;
        if (data != nullptr) {
            src->ptr = data;
            src->capacity = cap;
        } else {
            src->ptr = src->buf;
        }
    }
    src->ptr[0] = 0;
    src->length = 0;
}
// element destructors of the two vectors of the state block
inline void DestroyItemRange(char* b, char* e) {
    for (char* q = b; q != e; q += 0xc0) {
        StrFree(reinterpret_cast<CxxString*>(q + 0x98));
        StrFree(reinterpret_cast<CxxString*>(q + 0x60));
        StrFree(reinterpret_cast<CxxString*>(q + 0x40));
        StrFree(reinterpret_cast<CxxString*>(q + 0x20));
        StrFree(reinterpret_cast<CxxString*>(q + 0x00));
    }
}
inline void DestroyPairRange(char* b, char* e) {
    for (char* q = b; q != e; q += 0x48) {
        StrFree(reinterpret_cast<CxxString*>(q + 0x20));
        StrFree(reinterpret_cast<CxxString*>(q + 0x00));
    }
}
}  // namespace

void Reset_14039f4c0(char* self) {
    At<std::uint8_t>(self, 0x3c0) = 1;
    sub_14039d1b0(self, 0);
    std::uint64_t gen = At<std::uint64_t>(self, 0x190);
    if (gen != ~std::uint64_t{0}) At<std::uint64_t>(self, 0x190) = gen + 1;
    sub_140006e40(self + 0x3c8);
    char* root = At<char*>(self, 0x170);
    At<char*>(self, 0x170) = nullptr;
    if (root != nullptr) DeleteEntity(root);
    {
        TimedChild* b = At<TimedChild*>(self, 0x1e8);
        TimedChild* e = At<TimedChild*>(self, 0x1f0);
        if (b != e) {
            for (TimedChild* i = b; i != e; ++i)
                if (i->ent != nullptr) DeleteEntity(i->ent);
            At<TimedChild*>(self, 0x1f0) = b;
        }
    }
    {
        char* b = At<char*>(self, 0x3a8);
        char* e = At<char*>(self, 0x3b0);
        At<std::uint8_t>(self, 0x3c0) = 0;
        At<std::uint64_t>(self, 0x2b0) = 0;
        At<std::uint64_t>(self, 0x2b8) = 0;
        At<std::uint64_t>(self, 0x2c0) = 0;
        At<std::uint64_t>(self, 0x2c8) = 0;
        if (b != e) {
            for (char* q = b; q != e; q += 0x70) {
                StrFree(reinterpret_cast<CxxString*>(q + 0x48));
                StrFree(reinterpret_cast<CxxString*>(q + 0x28));
                StrFree(reinterpret_cast<CxxString*>(q + 0x08));
            }
            At<char*>(self, 0x3b0) = b;
        }
    }

    // default-constructed state block (temporary)
    char* t_items[3] = {nullptr, nullptr, nullptr};
    CxxString t_s1;
    CxxString t_s2;
    CxxString t_s3;
    StrEmpty(&t_s1);
    __builtin_memset(t_s1.buf, 0, 16);
    StrEmpty(&t_s2);
    __builtin_memset(t_s2.buf, 0, 16);
    __builtin_memset(t_s3.buf, 0, 16);
    t_s3.ptr = t_s3.buf;
    __builtin_memcpy(t_s3.buf, "SHOP", 4);
    t_s3.length = 4;
    std::uint16_t t_flags = 0;
    char* t_pairs[3] = {nullptr, nullptr, nullptr};

    // items = std::move(tmp.items)
    {
        char* ob = At<char*>(self, 0x310);
        char* oe = At<char*>(self, 0x318);
        char* oc = At<char*>(self, 0x320);
        At<char*>(self, 0x320) = t_items[2];
        At<char*>(self, 0x310) = t_items[0];
        At<char*>(self, 0x318) = t_items[1];
        DestroyItemRange(ob, oe);
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    StrMoveAssign(reinterpret_cast<CxxString*>(self + 0x328), &t_s1);
    StrMoveAssign(reinterpret_cast<CxxString*>(self + 0x348), &t_s2);
    StrMoveAssign(reinterpret_cast<CxxString*>(self + 0x368), &t_s3);
    At<std::uint16_t>(self, 0x388) = t_flags;
    // pairs = std::move(tmp.pairs)
    {
        char* ob = At<char*>(self, 0x390);
        char* oe = At<char*>(self, 0x398);
        char* oc = At<char*>(self, 0x3a0);
        At<char*>(self, 0x390) = t_pairs[0];
        At<char*>(self, 0x398) = t_pairs[1];
        At<char*>(self, 0x3a0) = t_pairs[2];
        t_pairs[0] = nullptr;
        t_pairs[1] = nullptr;
        t_pairs[2] = nullptr;
        DestroyPairRange(ob, oe);
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    // ~tmp
    DestroyPairRange(t_pairs[0], t_pairs[1]);
    if (t_pairs[0] != nullptr)
        sub_140af1ff0(t_pairs[0], static_cast<std::uint64_t>(t_pairs[2] - t_pairs[0]));
    StrFree(&t_s3);
    StrFree(&t_s2);
    StrFree(&t_s1);
    DestroyItemRange(t_items[0], t_items[1]);
    if (t_items[0] != nullptr)
        sub_140af1ff0(t_items[0], static_cast<std::uint64_t>(t_items[2] - t_items[0]));
}

// ===========================================================================
// 0x1403a0550: ScrollBarRenderComponent::OnRender(VariantList*) of this
// build (cf. third_party/proton/.../Entity/ScrollBarRenderComponent.cpp):
// the capsule/rect draws are first collected as 0x1c-byte commands in a
// std::vector (push_back 0x14079add0) and then executed with the combined
// color.  Members: +0x98 pos2d*, +0xa0 size2d*, +0xa8 progress2d*,
// +0xb0 boundsRect*, +0xb8 alpha*, +0xc0 color*, +0xc8 colorMod*,
// +0xd0 Surface*, +0xd8 bool usingScrollComponent.
namespace {
struct ScrollCmd {
    std::int32_t type;  // 0 SetupAnim(p, q), 1 BlitAnim(x0, y0, p, q), 2 filled rect
    float x0;           // +0x04
    float y0;           // +0x08
    float x1;           // +0x0c
    float y1;           // +0x10
    std::int32_t p;     // +0x14
    std::int32_t q;     // +0x18
};
static_assert(sizeof(ScrollCmd) == 0x1c);
struct ScrollCmdVec {
    ScrollCmd* b;
    ScrollCmd* e;
    ScrollCmd* c;
};
}  // namespace

void ScrollBarOnRender_1403a0550(char* self, Var48* vlist) {
    if (!(static_cast<double>(*At<float*>(self, 0xb8)) > GB_G(double, 0x140c37270))) return;
    std::uint8_t scissor = 0;
    glGetBooleanv(0xc11, &scissor);
    if (scissor != 0) {
        sub_1405e3160();
        glDisable(0xc11);
    }
    char* surf = At<char*>(self, 0xd0);
    if (surf == nullptr) return;
    const float alpha = *At<float*>(self, 0xb8);
    const std::uint32_t color_mod = *At<std::uint32_t*>(self, 0xc8);
    const std::uint32_t color_base = *At<std::uint32_t*>(self, 0xc0);
    float px;
    float py;
    if (vlist->type == 0) {
        vlist->type = 3;
        At<std::uint64_t>(vlist->var, 0) = 0;
        if (vlist->sig != nullptr) {
            sub_140088ca0(At<void*>(vlist->sig, 8), vlist);
            px = At<float>(vlist->var, 0);
            py = At<float>(vlist->var, 4);
            surf = At<char*>(self, 0xd0);
        } else {
            py = 0.0f;
            px = 0.0f;
        }
    } else {
        px = At<float>(vlist->var, 0);
        py = At<float>(vlist->var, 4);
    }
    const Vec2f* pos = At<Vec2f*>(self, 0x98);
    const float pos_x = pos->x;
    const float pos_y = pos->y;
    const float fw = static_cast<float>(At<std::int32_t>(surf, 0x24));
    const Vec2f* size = At<Vec2f*>(self, 0xa0);
    const float size_x = size->x;
    const float size_y = size->y;
    const float fh = static_cast<float>(At<std::int32_t>(surf, 0x28));
    const Vec2f* prog = At<Vec2f*>(self, 0xa8);
    const float prog_x = prog->x;
    const float* rect = At<float*>(self, 0xb0);
    const float width = rect[2] - rect[0];
    const float height = rect[3] - rect[1];
    const std::int32_t screen_h = *ScreenHPtr();
    const std::uint8_t using_scroll = At<std::uint8_t>(self, 0xd8);
    const float one = GB_G(float, 0x140c37278);

    ScrollCmdVec vec{nullptr, nullptr, nullptr};
    struct VecGuard {
        ScrollCmdVec* v;
        ~VecGuard() {
            if (v && v->b) sub_140af1ff0(v->b, reinterpret_cast<char*>(v->c) - reinterpret_cast<char*>(v->b));
        }
    } vg{&vec};
    ScrollCmd cmd;

    // contentAreaRatio tests (the "+1" test only without a Scroll component)
    bool vertical = false;
    float ratio = 0.0f;
    if (!(using_scroll == 0 && size_y + one > height)) {
        ratio = (height + size_y) / size_y;
        vertical = ratio > one;
    }
    // vertical bar
    if (vertical) {
        const float half = GB_G(float, 0x140c37360);
        const float prog_y = prog->y;
        const float cap_h = fh * half;
        const std::int32_t screen_w = *ScreenWPtr();
        cmd.type = 0;
        cmd.x0 = 0.0f;
        cmd.y0 = 0.0f;
        cmd.x1 = 0.0f;
        cmd.y1 = 0.0f;
        cmd.p = 1;
        cmd.q = 2;
        sub_14079add0(&vec, &cmd);
        float a = cap_h + cap_h;
        float b = size_y / ratio;
        float bh = (a > b) ? a : b;
        float y = (py + pos_y) + 0.0f;
        float x = (px + pos_x) + size_x;
        float sw = static_cast<float>(screen_w);
        if (x >= sw) {
            std::int32_t m = static_cast<std::int32_t>(sw * GB_G(float, 0x140c3727c));
            x = x - (static_cast<float>(m) * GB_G(float, 0x140c37280) + fw);
        }
        y = (size_y - bh) * prog_y + y;
        cmd.type = 1;
        cmd.x1 = 0.0f;
        cmd.y1 = 0.0f;
        cmd.p = 0;
        cmd.q = 0;
        cmd.x0 = x;
        cmd.y0 = y;
        sub_14079add0(&vec, &cmd);
        float y1 = y + cap_h;
        float bh2 = bh + cap_h * GB_G(float, 0x140c3728c);
        cmd.p = 0;
        cmd.type = 1;
        cmd.x1 = 0.0f;
        cmd.y1 = 0.0f;
        cmd.q = 1;
        cmd.x0 = x;
        cmd.y0 = y1 + bh2;
        sub_14079add0(&vec, &cmd);
        cmd.x0 = x;
        cmd.y0 = y1;
        cmd.type = 2;
        cmd.p = 0;
        cmd.q = 0;
        cmd.x1 = x + fw;
        cmd.y1 = y1 + bh2;
        sub_14079add0(&vec, &cmd);
    }
    bool horizontal = false;
    float ratio2 = 0.0f;
    if (!(using_scroll == 0 && size_x + one > width)) {
        ratio2 = (size_x + width) / size_x;
        horizontal = ratio2 > one;
    }
    if (horizontal) {
        const float half = GB_G(float, 0x140c37360);
        const float cap_w = half * fw;
        cmd.type = 0;
        cmd.x0 = 0.0f;
        cmd.y0 = 0.0f;
        cmd.x1 = 0.0f;
        cmd.y1 = 0.0f;
        cmd.p = 2;
        cmd.q = 1;
        sub_14079add0(&vec, &cmd);
        float a = cap_w + cap_w;
        float b = size_x / ratio2;
        float bw = (a > b) ? a : b;
        float x = (px + pos_x) + 0.0f;
        float sh = static_cast<float>(screen_h);
        float y = (py + pos_y) + size_y;
        if (y >= sh) {
            std::int32_t m = static_cast<std::int32_t>(sh * GB_G(float, 0x140c37284));
            y = y - (static_cast<float>(m) / GB_G(float, 0x140c37288) + fh);
        }
        x = (size_x - bw) * prog_x + x;
        cmd.type = 1;
        cmd.x1 = 0.0f;
        cmd.y1 = 0.0f;
        cmd.p = 0;
        cmd.q = 0;
        cmd.x0 = x;
        cmd.y0 = y;
        sub_14079add0(&vec, &cmd);
        float x1 = x + cap_w;
        float bw2 = bw + GB_G(float, 0x140c3728c) * cap_w;
        cmd.p = 1;
        cmd.type = 1;
        cmd.x1 = 0.0f;
        cmd.y1 = 0.0f;
        cmd.q = 0;
        cmd.x0 = x1 + bw2;
        cmd.y0 = y;
        sub_14079add0(&vec, &cmd);
        cmd.x0 = x1;
        cmd.y0 = y;
        cmd.type = 2;
        cmd.p = 0;
        cmd.q = 0;
        cmd.x1 = x1 + bw2;
        cmd.y1 = y + fh;
        sub_14079add0(&vec, &cmd);
    }
    if (vec.b != vec.e) {
        std::uint32_t color = sub_1405c4590(color_base, color_mod, alpha);
        for (ScrollCmd* c = vec.b; c != vec.e; ++c) {
            if (c->type == 0) {
                char* s = At<char*>(self, 0xd0);
                std::int32_t fx = c->p;
                std::int32_t fy = c->q;
                At<std::int32_t>(s, 0x74) = fx;
                At<std::int32_t>(s, 0x78) = fy;
                std::int32_t w = At<std::int32_t>(s, 0x24) / fx;
                std::int32_t h = At<std::int32_t>(s, 0x28) / fy;
                At<float>(s, 0x7c) = static_cast<float>(w);
                At<float>(s, 0x80) = static_cast<float>(h);
                continue;
            }
            float y0 = c->y0;
            float x0 = c->x0;
            if (c->type == 1) {
                Vec2f rot_pt;
                rot_pt.x = 0.0f;
                rot_pt.y = 0.0f;
                sub_1405db770(At<void*>(self, 0xd0), x0, y0, c->p, c->q, color, 0.0f, &rot_pt);
            } else {
                float h = c->y1 - y0;
                float w = c->x1 - x0;
                sub_1405c51a0(color, x0, y0, w, h);
            }
        }
    }
    vg.v = nullptr;
    if (vec.b != nullptr) sub_140af1ff0(vec.b, reinterpret_cast<char*>(vec.c) - reinterpret_cast<char*>(vec.b));
    if (scissor != 0) {
        sub_1405e3160();
        glEnable(0xc11);
    }
}

// ===========================================================================
// 0x14039d4f0: NativeStoreMenu "set catalogue" entry: parses the store
// payload (0x140689040) into a local state block, recycles the old menu
// (fading root moved into the timed-children vector), installs the new
// state (+0x310..+0x3a8), and either builds the store dialog
// ("StoreContainer" / "Darken" / "StoreMenu" / "scroll" / "scroll_child",
// DialogFrameClip + DialogViewportFollow components, open animation and
// "audio/dialog_open.wav") or the presentation container.  Returns the
// parse result (or the presentation flag).
namespace {
// local state block (0x98 bytes) filled by the parser 0x140689040
struct StoreState {
    char* items[3];       // +0x00 vector<0xc0 T>
    CxxString s1;         // +0x18
    CxxString s2;         // +0x38
    CxxString s3;         // +0x58 ("SHOP")
    std::uint16_t flags;  // +0x78 (hi byte: presentation)
    std::uint8_t unknown_7a[6];
    char* pairs[3];       // +0x80 vector<0x48 T>
};
static_assert(offsetof(StoreState, s1) == 0x18);
static_assert(offsetof(StoreState, s3) == 0x58);
static_assert(offsetof(StoreState, flags) == 0x78);
static_assert(offsetof(StoreState, pairs) == 0x80);
static_assert(sizeof(StoreState) == 0x98);

// transition settings (0x90 bytes) as returned by 0x1406b71b0 and copied to
// self+0x210
struct StoreTransition {
    std::uint16_t flags;          // +0x00
    std::uint8_t unknown_02[6];
    CxxString mode;               // +0x08 ("none"/"linear"/"smooth"/"ease_out"/...)
    CxxString mode2;              // +0x28
    std::uint64_t ms;             // +0x48 (lo: open ms, hi: close ms)
    std::uint64_t q50;            // +0x50
    std::uint8_t b58;             // +0x58
    std::uint8_t unknown_59[3];
    std::uint8_t r5c[16];         // +0x5c
    std::uint8_t r6c[16];         // +0x6c
    std::uint32_t u7c;            // +0x7c
    std::uint8_t b80;             // +0x80
    std::uint8_t unknown_81[7];
    double d88;                   // +0x88
};
static_assert(offsetof(StoreTransition, mode) == 0x08);
static_assert(offsetof(StoreTransition, mode2) == 0x28);
static_assert(offsetof(StoreTransition, ms) == 0x48);
static_assert(offsetof(StoreTransition, b58) == 0x58);
static_assert(offsetof(StoreTransition, r5c) == 0x5c);
static_assert(offsetof(StoreTransition, u7c) == 0x7c);
static_assert(offsetof(StoreTransition, b80) == 0x80);
static_assert(offsetof(StoreTransition, d88) == 0x88);
static_assert(sizeof(StoreTransition) == 0x90);

struct StoreStateGuard {
    StoreState* s;
    ~StoreStateGuard() {
        if (s) sub_140004310(s);
    }
};

inline void DestroyStoreStateInline(StoreState* s) {
    DestroyPairRange(s->pairs[0], s->pairs[1]);
    if (s->pairs[0] != nullptr)
        sub_140af1ff0(s->pairs[0], static_cast<std::uint64_t>(s->pairs[2] - s->pairs[0]));
    StrFree(&s->s3);
    StrFree(&s->s2);
    StrFree(&s->s1);
    DestroyItemRange(s->items[0], s->items[1]);
    if (s->items[0] != nullptr)
        sub_140af1ff0(s->items[0], static_cast<std::uint64_t>(s->items[2] - s->items[0]));
}

// new T(size) + ctor + Entity::AddComponent(parent, T)
inline void AddNewComponent(void* parent, std::uint64_t size, void (*ctor)(void*)) {
    void* c = sub_140af2030(size);
    MemGuard mg{c, size};
    ctor(c);
    mg.p = nullptr;
    sub_1405e92c0(parent, c);
}
// new Entity(name) (0xf8 bytes); `then(e)` runs before the name string is
// disposed, as in the original.
template <class F>
inline void NewEntity(const char* lit, F then) {
    char* e = static_cast<char*>(sub_140af2030(0xf8));
    MemGuard mg{e, 0xf8};
    CxxString s;
    char alloc;
    sub_140075c40(&s, lit, &alloc);
    StrGuard g{&s};
    sub_1405ea620(e, &s);
    then(e);
    mg.p = nullptr;
    g.s = nullptr;
    sub_140acf650(&s);
}
inline void RenameEntity(char* e, const char* lit) {
    CxxString s;
    char alloc;
    sub_140075c40(&s, lit, &alloc);
    StrGuard g{&s};
    sub_140ad2440(reinterpret_cast<CxxString*>(e + 0x28), &s);
    g.s = nullptr;
    sub_140acf650(&s);
}
inline void PlaySound(const char* lit) {
    void* am = sub_14030d300();
    auto play = *reinterpret_cast<void (**)(void*, CxxString*, std::uint64_t, std::uint64_t,
                                             std::uint32_t, std::uint32_t)>(
        *reinterpret_cast<char**>(am) + 0x20);
    CxxString s;
    char alloc;
    sub_140075c40(&s, lit, &alloc);
    StrGuard g{&s};
    if (reinterpret_cast<void*>(play) != GB_GP(void, 0x1405c0240)) play(am, &s, 0, 0, 1, 0);
    g.s = nullptr;
    sub_140acf650(&s);
}
// Connects boost::bind(&NativeStoreMenu::<0x140398cc0>, self) to the app
// signal at app+0x10 (group 0) and stores the connection at self+0x3c8.
inline void ConnectAppSignal(char* self) {
    char* app = sub_140008d50();
    std::uint64_t bound[3];
    bound[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140398cc0));
    bound[1] = 0;
    bound[2] = reinterpret_cast<std::uint64_t>(self);
    alignas(16) std::uint8_t slot[0x40];
    sub_1403a0e60(slot, bound);
    struct SlotGuard {
        void* s;
        ~SlotGuard() {
            if (s) sub_1400040b0(s);
        }
    } sg{slot};
    std::int32_t group = 0;
    void* conn[2];
    sub_1400975d0(conn, At<void*>(app, 0x10), &group, slot);
    sub_140006e40(self + 0x3c8);
    sub_140001cf0(self + 0x3c8, conn);
    if (conn[1] != nullptr) sub_140001ae0(conn[1]);
    sg.s = nullptr;
    sub_1400040b0(slot);
}
// DialogFrameClip / DialogViewportFollow style component: EntityComponent
// with a custom vtable (via refptr slot), +0x98 target entity, +0xa0 data,
// +0xa8/+0xb8 zeroed members, name at +0x18.
inline char* NewDialogComponent(std::uint64_t size, std::uint64_t vt_slot, void* target) {
    char* c = static_cast<char*>(sub_140af2030(size));
    MemGuard mg{c, size};
    sub_1405eb320(c);
    mg.p = nullptr;
    At<void*>(c, 0x98) = target;
    At<char*>(c, 0) = *GB_GP(char*, vt_slot) + 0x10;
    return c;
}
}  // namespace

bool SetCatalogue_14039d4f0(char* self, void* data) {
    StoreState st;
    st.items[0] = nullptr;
    st.items[1] = nullptr;
    st.items[2] = nullptr;
    StrEmpty(&st.s1);
    StrEmpty(&st.s2);
    char alloc;
    sub_140075c40(&st.s3, GB_GP(const char, 0x140c36133), &alloc);  // "SHOP"
    st.pairs[2] = nullptr;
    st.flags = 0;
    st.pairs[0] = nullptr;
    st.pairs[1] = nullptr;
    StoreStateGuard sgd{&st};

    std::uint8_t ok = sub_140689040(data, &st);
    std::uint8_t result = ok;
    if (ok != 0) {
        if (At<std::uint64_t>(self, 0x190) == ~std::uint64_t{0}) {
            void* e = sub_140af2120(16);
            struct ExcGuard {
                void* e;
                ~ExcGuard() {
                    if (e) sub_140af2410(e);
                }
            } eg{e};
            sub_140ac2970(e, GB_GP(const char, 0x140c36138));  // "store catalogue revision exhausted"
            eg.e = nullptr;
            sub_140af2760(e, GB_G(void*, 0x140d06a90), &sub_140ac2ad0);
        }
        std::uint8_t present = static_cast<std::uint8_t>(st.flags >> 8);
        std::uint8_t r12;
        bool clear_selection = false;
        if (At<void*>(self, 0x170) != nullptr && At<std::uint8_t>(self, 0x3c0) == 0 &&
            At<std::uint8_t>(self, 0x389) == present) {
            // same mode, menu alive
            if (present == 0) {
                sub_14039d1b0(self, 0);
            } else {
                char* q = At<char*>(self, 0x1c0);
                if (q != nullptr) {
                    std::uint64_t s_cur = At<std::uint64_t>(q, 0xa8);
                    std::uint64_t s_first = At<std::uint64_t>(q, 0xb0);
                    std::uint64_t s_last = At<std::uint64_t>(q, 0xb8);
                    std::uint64_t s_node = At<std::uint64_t>(q, 0xc0);
                    char** f_node = At<char**>(q, 0xe0);
                    At<std::uint64_t>(q, 0x188) = 0;
                    At<std::uint16_t>(q, 0x1aa) = 0;
                    At<std::uint64_t>(q, 0x1b0) = 0;
                    At<std::uint64_t>(q, 0x1b8) = 0;
                    for (char** n = reinterpret_cast<char**>(s_node) + 1; n < f_node + 1; ++n)
                        sub_140af1ff0(*n, 0x1f8);
                    At<std::uint8_t>(q, 0x1a9) = 0;
                    At<std::uint64_t>(q, 0xc8) = s_cur;
                    At<std::uint64_t>(q, 0xd0) = s_first;
                    At<std::uint64_t>(q, 0xd8) = s_last;
                    At<std::uint64_t>(q, 0xe0) = s_node;
                }
                std::uint8_t had = At<std::uint8_t>(self, 0x1bd);
                At<std::int32_t>(self, 0x1d8) = -1;
                if (had != 0) {
                    char* b = At<char*>(self, 0x3a8);
                    char* e = At<char*>(self, 0x3b0);
                    if (b != e) {
                        for (char* p = b; p != e; p += 0x70) sub_1400ab650(p);
                        At<char*>(self, 0x3b0) = b;
                    }
                    At<std::uint64_t>(self, 0x190) += 1;
                    At<std::uint8_t>(self, 0x1bd) = 0;
                    r12 = 0;
                    goto install;
                }
            }
            At<std::uint64_t>(self, 0x190) += 1;
            r12 = 0;
        } else {
            sub_14039d1b0(self, 0);
            At<std::uint64_t>(self, 0x190) += 1;
            sub_140006e40(self + 0x3c8);
            char* old = At<char*>(self, 0x170);
            if (old != nullptr) {
                std::uint32_t t_start = At<std::uint32_t>(self, 0x3c4);
                std::uint32_t t_dur = At<std::uint32_t>(self, 0x2a8);
                At<char*>(self, 0x170) = nullptr;
                TimedChild* end = At<TimedChild*>(self, 0x1f0);
                TimedChild* cap = At<TimedChild*>(self, 0x1f8);
                if (end != cap) {
                    end->ent = old;
                    end->start = t_start;
                    end->dur = t_dur;
                    At<TimedChild*>(self, 0x1f0) = end + 1;
                } else {
                    // vector<TimedChild>::_M_realloc_append
                    TimedChild* begin = At<TimedChild*>(self, 0x1e8);
                    std::uint64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
                    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 4);
                    if (n == 0x7ffffffffffffffull)
                        sub_140b99a30(GB_GP(const char, 0x140c3615b));  // "vector::_M_realloc_append"
                    std::uint64_t grow = n != 0 ? n : 1;
                    std::uint64_t ncap = n + grow;
                    if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
                    std::uint64_t nbytes = ncap << 4;
                    char* p = static_cast<char*>(sub_140af2030(nbytes));
                    TimedChild* slot = reinterpret_cast<TimedChild*>(p + bytes);
                    slot->ent = old;
                    slot->start = t_start;
                    slot->dur = t_dur;
                    TimedChild* d = reinterpret_cast<TimedChild*>(p);
                    for (TimedChild* i = begin; i != end; ++i, ++d) {
                        d->ent = i->ent;
                        std::uint32_t s0 = i->start;
                        std::uint32_t s1 = i->dur;
                        i->ent = nullptr;
                        d->start = s0;
                        d->dur = s1;
                        sub_14007d7e0(i);
                    }
                    TimedChild* nend = d + 1;
                    if (begin != nullptr)
                        sub_140af1ff0(begin, static_cast<std::uint64_t>(
                                                 At<char*>(self, 0x1f8) - reinterpret_cast<char*>(begin)));
                    At<char*>(self, 0x1e8) = p;
                    At<TimedChild*>(self, 0x1f0) = nend;
                    At<char*>(self, 0x1f8) = p + nbytes;
                }
                void* moved = nullptr;
                sub_14007d7e0(&moved);
            }
            {
                char* b = At<char*>(self, 0x3a8);
                char* e = At<char*>(self, 0x3b0);
                At<std::uint8_t>(self, 0x3c0) = 0;
                if (e != b) {
                    for (char* q = b; q != e; q += 0x70) {
                        StrFree(reinterpret_cast<CxxString*>(q + 0x48));
                        StrFree(reinterpret_cast<CxxString*>(q + 0x28));
                        StrFree(reinterpret_cast<CxxString*>(q + 0x08));
                    }
                    At<char*>(self, 0x3b0) = b;
                }
            }
            r12 = ok;
            clear_selection = true;
        }
    install:
        if (clear_selection) {
            At<char*>(self, 0x2d0)[0] = 0;
            At<std::uint64_t>(self, 0x2d8) = 0;
        }
        At<char*>(self, 0x2f0)[0] = 0;
        At<std::uint64_t>(self, 0x2f8) = 0;
        {
            char* ob = At<char*>(self, 0x310);
            char* oe = At<char*>(self, 0x318);
            char* oc = At<char*>(self, 0x320);
            At<char*>(self, 0x320) = st.items[2];
            st.items[2] = nullptr;
            At<char*>(self, 0x310) = st.items[0];
            At<char*>(self, 0x318) = st.items[1];
            st.items[0] = nullptr;
            st.items[1] = nullptr;
            DestroyItemRange(ob, oe);
            if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
        }
        sub_140ad3540(reinterpret_cast<CxxString*>(self + 0x328), &st.s1);
        sub_140ad3540(reinterpret_cast<CxxString*>(self + 0x348), &st.s2);
        sub_140ad3540(reinterpret_cast<CxxString*>(self + 0x368), &st.s3);
        {
            char* nb = st.pairs[0];
            char* ne = st.pairs[1];
            st.pairs[0] = nullptr;
            st.pairs[1] = nullptr;
            char* ob = At<char*>(self, 0x390);
            char* oe = At<char*>(self, 0x398);
            At<std::uint16_t>(self, 0x388) = st.flags;
            char* oc = At<char*>(self, 0x3a0);
            At<char*>(self, 0x390) = nb;
            At<char*>(self, 0x398) = ne;
            At<char*>(self, 0x3a0) = st.pairs[2];
            st.pairs[2] = nullptr;
            DestroyPairRange(ob, oe);
            if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
        }

        std::uint8_t presenting = At<std::uint8_t>(self, 0x389);
        if (presenting != 0) {
            if (r12 == 0 && At<void*>(self, 0x170) != nullptr) {
                At<std::uint64_t>(self, 0x2b0) = 0;
                At<std::uint64_t>(self, 0x2b8) = 0;
                At<std::uint64_t>(self, 0x2c0) = 0;
                At<std::uint64_t>(self, 0x2c8) = 0;
                result = presenting;
            } else {
                sub_140006e40(self + 0x3c8);
                NewEntity(GB_GP(const char, 0x140c36175),  // "StoreContainer"
                          [&](char* e) { sub_14008aa10(self + 0x170, e); });
                ConnectAppSignal(self);
                At<std::uint64_t>(self, 0x2b0) = 0;
                At<std::uint64_t>(self, 0x2b8) = 0;
                At<std::uint64_t>(self, 0x2c0) = 0;
                At<std::uint64_t>(self, 0x2c8) = 0;
                if (r12 == 0) {
                    result = presenting;
                } else {
                    At<std::uint32_t>(self, 0x2a4) = 0;
                    At<std::uint32_t>(self, 0x2a0) = sub_1400eeb70();
                    std::int64_t now_ms = sub_140acb700() / 1000000;
                    At<std::int64_t>(self, 0x1e0) = now_ms + 0x2ee;
                    if (At<void*>(self, 0x40) != nullptr) {
                        std::uint8_t a = 0;
                        At<void (*)(void*, std::uint8_t*)>(self, 0x48)(self + 0x30, &a);
                    }
                    if (At<void*>(self, 0x80) != nullptr) {
                        std::int32_t a = 2;
                        At<void (*)(void*, std::int32_t*)>(self, 0x88)(self + 0x70, &a);
                    }
                    PlaySound(GB_GP(const char, 0x140c36184));  // "audio/dialog_open.wav"
                    result = r12;
                }
            }
        } else {
            if (r12 == 0) {
                sub_14039c140(self);
            } else {
                // ---- build the store dialog ---------------------------------
                StoreTransition tr;
                void* tsrc = At<void*>(self, 0x200);
                if (tsrc != nullptr) {
                    sub_1406b71b0(&tr, tsrc);
                } else {
                    __builtin_memset(&tr, 0, sizeof(tr));
                    tr.ms = 0x1f4000003e8ull;
                    char a1;
                    sub_140075c40(&tr.mode, GB_GP(const char, 0x140c3619a), &a1);  // "bounce"
                    StrGuard gm{&tr.mode};
                    sub_140075c40(&tr.mode2, GB_GP(const char, 0x140c361a1), &a1);  // "ease_in"
                    gm.s = nullptr;
                }
                {
                    StrGuard g1{&tr.mode};
                    StrGuard g2{&tr.mode2};
                    At<std::uint16_t>(self, 0x210) = tr.flags;
                    sub_140ad3540(reinterpret_cast<CxxString*>(self + 0x218), &tr.mode);
                    sub_140ad3540(reinterpret_cast<CxxString*>(self + 0x238), &tr.mode2);
                    At<std::uint64_t>(self, 0x258) = tr.ms;
                    __builtin_memcpy(self + 0x26c, tr.r5c, 16);
                    At<std::uint64_t>(self, 0x260) = tr.q50;
                    __builtin_memcpy(self + 0x27c, tr.r6c, 16);
                    At<std::uint8_t>(self, 0x268) = tr.b58;
                    At<double>(self, 0x298) = tr.d88;
                    At<std::uint32_t>(self, 0x28c) = tr.u7c;
                    At<std::uint8_t>(self, 0x290) = tr.b80;
                    g2.s = nullptr;
                    sub_140acf650(&tr.mode2);
                    g1.s = nullptr;
                    sub_140acf650(&tr.mode);
                }
                CxxString* mode = reinterpret_cast<CxxString*>(self + 0x218);
                At<std::uint32_t>(self, 0x2a0) = sub_1400eeb70();
                At<std::uint64_t>(self, 0x2a4) = 0x1f500000000ull;
                if (At<void*>(self, 0x40) != nullptr) {
                    std::uint8_t a = 0;
                    At<void (*)(void*, std::uint8_t*)>(self, 0x48)(self + 0x30, &a);
                }
                if (At<void*>(self, 0x80) != nullptr) {
                    std::int32_t a = 2;
                    At<void (*)(void*, std::int32_t*)>(self, 0x88)(self + 0x70, &a);
                }
                NewEntity(GB_GP(const char, 0x140c36175),  // "StoreContainer"
                          [&](char* e) { sub_14008aa10(self + 0x170, e); });

                Vec2f scr;
                sub_1405c3f50(&scr);
                Vec2f zero_pos;
                At<std::uint64_t>(&zero_pos, 0) = 0;
                char* dark = static_cast<char*>(sub_1405f7010(At<void*>(self, 0x170), &zero_pos, &scr, 0x28));
                RenameEntity(dark, GB_GP(const char, 0x140c361a9));  // "Darken"

                float f0 = sub_1405c4810(GB_G(float, 0x140c36844));
                float sw = static_cast<float>(*ScreenWPtr());
                float sh = static_cast<float>(*ScreenHPtr());
                float w = GB_G(float, 0x140c368a4) * sw;
                float h = ((GB_G(float, 0x140c368a8) * f0) + sh) + (sh * GB_G(float, 0x140c368ac));
                Vec2f dpos;
                dpos.x = w;
                dpos.y = h;
                Vec2f dsize;
                dsize.x = f0;
                dsize.y = GB_G(float, 0x140c368b0) * f0;
                char* dlg = static_cast<char*>(sub_1405f7010(At<void*>(self, 0x170), &dpos, &dsize, 0x9f7d27d2u));
                At<char*>(self, 0x2b0) = dlg;
                RenameEntity(dlg, GB_GP(const char, 0x140c361b0));  // "StoreMenu"
                sub_140396960(At<void*>(self, 0x2b0), GB_GP(const char, 0x140c360a7));  // "game/gui_box_white.rttex"

                if (At<std::uint8_t>(self, 0x210) == 0) {
                    std::uint32_t t = sub_1405bf190();
                    sub_1405ee3e0(At<void*>(self, 0x2b0), 0x1f4, 1, t);
                } else if (sub_140076850(mode, GB_GP(const char, 0x140c361ba)) == 0) {  // "none"
                    std::uint32_t t = sub_1405bf190();
                    sub_1405ee3e0(At<void*>(self, 0x2b0), At<std::uint32_t>(self, 0x258), 1, t);
                }

                {
                    void* parent = At<void*>(self, 0x2b0);
                    NewEntity(GB_GP(const char, 0x140c361bf),  // "scroll"
                              [&](char* e) { At<void*>(self, 0x2b8) = sub_1405e9280(parent, e); });
                }
                const float k5 = GB_G(float, 0x140c36828);
                {
                    float a = sub_1405c4730(k5);
                    float b = sub_1405c4760(k5);
                    Vec2f p;
                    p.x = b + GB_G(float, 0x140c368c0);
                    p.y = a + GB_G(float, 0x140c368c4);
                    sub_1405fab70(At<void*>(self, 0x2b8), &p);
                }
                {
                    float a = sub_1405c4730(k5);
                    float sy = h - (a + a);
                    float b = sub_1405c4760(k5);
                    float sx = w - (GB_G(float, 0x140c36844) + (b + b));
                    Vec2f s;
                    s.x = sx;
                    s.y = sy;
                    sub_1405faa00(At<void*>(self, 0x2b8), &s);
                }
                AddNewComponent(At<void*>(self, 0x2b8), 0xd8, &sub_1406160c0);
                {
                    char* sc = At<char*>(self, 0x2b8);
                    CxxString s;
                    sub_140075c40(&s, GB_GP(const char, 0x140c361c6), &alloc);  // "color"
                    StrGuard g{&s};
                    Var48* v = static_cast<Var48*>(sub_1405cfad0(sc + 0x78, &s));
                    v->type = 5;
                    At<std::uint32_t>(v->var, 0) = 0xffe1a4ffu;
                    VarChanged(v);
                    g.s = nullptr;
                    sub_140acf650(&s);
                }
                AddNewComponent(At<void*>(self, 0x2b8), 0x158, &sub_14060f480);
                AddNewComponent(At<void*>(self, 0x2b8), 0xc0, &sub_1406065a0);
                AddNewComponent(At<void*>(self, 0x2b8), 0xe0, &sub_1403a51a0);
                {
                    void* parent = At<void*>(self, 0x2b8);
                    NewEntity(GB_GP(const char, 0x140c361cc),  // "scroll_child"
                              [&](char* e) { At<void*>(self, 0x2c0) = sub_1405e9280(parent, e); });
                }
                AddNewComponent(At<void*>(self, 0x2b8), 0xd0, &sub_14060f300);

                float clip = At<std::uint8_t>(self, 0x290) == 0
                                 ? GB_G(float, 0x140c368c0)
                                 : static_cast<float>(At<double>(self, 0x298));
                {
                    void* child = At<void*>(self, 0x2c0);
                    void* target = At<void*>(self, 0x2b0);
                    char* c = static_cast<char*>(sub_140af2030(0xd0));
                    MemGuard mg{c, 0xd0};
                    sub_1405eb320(c);
                    char* vt = *GB_GP(char*, 0x140d080e0) + 0x10;
                    At<void*>(c, 0x98) = target;
                    At<std::uint16_t>(c, 0xc8) = 0;
                    At<std::uint64_t>(c, 0xa8) = 0;
                    At<std::uint64_t>(c, 0xb0) = 0;
                    At<char*>(c, 0) = vt;
                    At<float>(c, 0xa0) = clip;
                    At<std::uint64_t>(c, 0xb8) = 0;
                    At<std::uint64_t>(c, 0xc0) = 0;
                    struct CompGuard {
                        char* c;
                        ~CompGuard() {
                            if (!c) return;
                            sub_140007050(c + 0xa8);
                            sub_1405ed160(c);
                        }
                    } cg{c};
                    CxxString s;
                    StrLit(&s, "DialogFrameClip", 15);
                    StrGuard g{&s};
                    sub_140ad2440(reinterpret_cast<CxxString*>(c + 0x18), &s);
                    g.s = nullptr;
                    StrFree(&s);
                    cg.c = nullptr;
                    mg.p = nullptr;
                    sub_1405e92c0(child, c);
                }
                sub_14039a500(self);
                sub_14039c140(self);

                float r[4];
                sub_1405f1f50(r, At<void*>(self, 0x2c0), 0);
                alignas(16) std::uint8_t lay[0x100];
                std::int32_t lw = *ScreenWPtr();
                std::int32_t lh = *ScreenHPtr();
                sub_14079a5d0(lay, lw, lh, r[2] - r[0]);
                {
                    Vec2f v;
                    __builtin_memcpy(&v, lay + 0x08, 8);
                    sub_1405faa00(At<void*>(self, 0x2b0), &v);
                }
                {
                    Vec2f v;
                    __builtin_memcpy(&v, lay + 0x18, 8);
                    sub_1405faa00(At<void*>(self, 0x2b8), &v);
                }
                Vec2f end_pos;
                __builtin_memcpy(&end_pos, lay + 0x60, 8);
                Vec2f start_pos;
                __builtin_memcpy(&start_pos, lay + 0x68, 8);
                {
                    void* scroll = At<void*>(self, 0x2b8);
                    void* target = At<void*>(self, 0x2b0);
                    char* c = static_cast<char*>(sub_140af2030(0xc8));
                    MemGuard mg{c, 0xc8};
                    float dx = end_pos.x - start_pos.x;
                    float dy = end_pos.y - start_pos.y;
                    sub_1405eb320(c);
                    char* vt = *GB_GP(char*, 0x140d081c0) + 0x10;
                    At<void*>(c, 0x98) = target;
                    At<std::uint64_t>(c, 0xa8) = 0;
                    At<std::uint64_t>(c, 0xb0) = 0;
                    At<float>(c, 0xa0) = dx;
                    At<float>(c, 0xa4) = dy;
                    At<char*>(c, 0) = vt;
                    At<std::uint64_t>(c, 0xb8) = 0;
                    At<std::uint64_t>(c, 0xc0) = 0;
                    struct CompGuard {
                        char* c;
                        ~CompGuard() {
                            if (!c) return;
                            sub_140007050(c + 0xb8);
                            sub_140007050(c + 0xa8);
                            sub_1405ed160(c);
                        }
                    } cg{c};
                    CxxString s;
                    sub_140075c40(&s, GB_GP(const char, 0x140c361d9), &alloc);  // "DialogViewportFollow"
                    StrGuard g{&s};
                    sub_140ad2440(reinterpret_cast<CxxString*>(c + 0x18), &s);
                    g.s = nullptr;
                    sub_140acf650(&s);
                    cg.c = nullptr;
                    mg.p = nullptr;
                    sub_1405e92c0(scroll, c);
                }
                void* dlgp = At<void*>(self, 0x2b0);
                if (At<std::uint8_t>(self, 0x210) == 0) {
                    sub_1405eec20(dlgp, end_pos.x, end_pos.y, 1000, 6);
                } else {
                    std::uint32_t close_ms =
                        sub_140076850(mode, GB_GP(const char, 0x140c361ba)) != 0 ? 0u  // "none"
                                                                              : At<std::uint32_t>(self, 0x258);
                    At<std::uint32_t>(self, 0x2a4) = close_ms;
                    if (sub_140076850(mode, GB_GP(const char, 0x140c361ba)) != 0) {
                        sub_1405faa00(dlgp, &end_pos);
                    } else {
                        std::uint32_t interp;
                        if (sub_140076850(mode, GB_GP(const char, 0x140c361ee)) != 0) {  // "linear"
                            interp = 0;
                        } else if (sub_140076850(mode, GB_GP(const char, 0x140c361f5)) != 0) {  // "smooth"
                            interp = 1;
                        } else {
                            std::uint8_t eo = sub_140076850(mode, GB_GP(const char, 0x140c361fc));  // "ease_out"
                            interp = (eo == 0 ? 4u : 0u) + 2;
                        }
                        sub_1405eec20(dlgp, end_pos.x, end_pos.y, At<std::uint32_t>(self, 0x258), interp);
                    }
                    if (At<std::uint32_t>(self, 0x2a4) != 0) {
                        sub_1405f1340(At<void*>(self, 0x170));
                        std::uint32_t t = sub_1405bf190();
                        sub_1405f3410(At<void*>(self, 0x170), 1, At<std::uint32_t>(self, 0x2a4), t);
                    }
                }
                PlaySound(GB_GP(const char, 0x140c36184));  // "audio/dialog_open.wav"
                ConnectAppSignal(self);
            }

            // ---- restore the previous selection --------------------------------
            std::uint64_t len = At<std::uint64_t>(self, 0x2d8);
            if (len != 0) {
                char* it = At<char*>(self, 0x310);
                char* end = At<char*>(self, 0x318);
                CxxString* sel = reinterpret_cast<CxxString*>(self + 0x2d0);
                bool clear = true;
                char* sel_ptr;
                if (it != end) {
                    sel_ptr = At<char*>(self, 0x2d0);
                    for (; it != end; it += 0xc0) {
                        if (At<std::uint64_t>(it, 8) != len) continue;
                        if (gb257_memcmp(At<const void*>(it, 0), sel_ptr, len) == 0) break;
                    }
                    if (it != end) {
                        void* w = sub_1405e9310(At<void*>(self, 0x2c0), sel);
                        if (w != nullptr) {
                            clear = false;
                            if (At<std::int32_t>(it, 0x88) != 0) sub_140396de0(self, w);
                        }
                    } else {
                        sub_1405e9310(At<void*>(self, 0x2c0), sel);
                    }
                } else {
                    sub_1405e9310(At<void*>(self, 0x2c0), sel);
                    sel_ptr = At<char*>(self, 0x2d0);
                }
                if (clear) {
                    sel_ptr[0] = 0;
                    At<std::uint64_t>(self, 0x2d8) = 0;
                }
            }
            sub_14028c420(At<void*>(self, 0x2b0), self + 0x210, 1);
            sub_14028c420(At<void*>(self, 0x170), self + 0x210, 0);
        }
    }
    sgd.s = nullptr;
    DestroyStoreStateInline(&st);
    return result != 0;
}

// ===========================================================================
// 0x1403a1090: std::vector<T>::emplace_back(T&&) (returns void), T = 0x70
// bytes {int32 +0, string +0x08, string +0x28, string +0x48, int32 +0x68}
// with the _M_realloc_append path inlined (relocation by move).
namespace {
// basic_string move construction as inlined (copies len+1 bytes from a
// local buffer, steals heap storage otherwise).
inline void StrMoveConstruct(CxxString* dst, CxxString* src) {
    dst->ptr = dst->buf;
    if (src->ptr == src->buf) {
        gb257_memcpy(dst->buf, src->buf, src->length + 1);
    } else {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    }
    dst->length = src->length;
}
inline void StrResetMovedFrom(CxxString* s) {
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->length = 0;
}
inline void Elem70MoveConstruct(char* d, char* s) {
    At<std::int32_t>(d, 0) = At<std::int32_t>(s, 0);
    StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x08), reinterpret_cast<CxxString*>(s + 0x08));
    StrResetMovedFrom(reinterpret_cast<CxxString*>(s + 0x08));
    StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x28), reinterpret_cast<CxxString*>(s + 0x28));
    StrResetMovedFrom(reinterpret_cast<CxxString*>(s + 0x28));
    StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x48), reinterpret_cast<CxxString*>(s + 0x48));
    StrResetMovedFrom(reinterpret_cast<CxxString*>(s + 0x48));
    At<std::int32_t>(d, 0x68) = At<std::int32_t>(s, 0x68);
}
}  // namespace

void EmplaceBack70_1403a1090(char** vec, char* x) {
    char* end = vec[1];
    if (end != vec[2]) {
        Elem70MoveConstruct(end, x);
        vec[1] += 0x70;
        return;
    }
    char* begin = vec[0];
    std::uint64_t bytes = static_cast<std::uint64_t>(end - begin);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 4) *
                      0x6db6db6db6db6db7ull;
    const std::uint64_t kMax = 0x124924924924924ull;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140c36917));  // "vector::_M_realloc_append"
    std::uint64_t ncap = n + (n != 0 ? n : 1);
    if (ncap > kMax) ncap = kMax;
    std::uint64_t nbytes = ncap * 0x70;
    char* p = static_cast<char*>(sub_140af2030(nbytes));
    Elem70MoveConstruct(p + bytes, x);
    char* d = p;
    for (char* s = begin; s != end; s += 0x70, d += 0x70) {
        At<std::int32_t>(d, 0) = At<std::int32_t>(s, 0);
        StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x08), reinterpret_cast<CxxString*>(s + 0x08));
        StrResetMovedFrom(reinterpret_cast<CxxString*>(s + 0x08));
        StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x28), reinterpret_cast<CxxString*>(s + 0x28));
        StrResetMovedFrom(reinterpret_cast<CxxString*>(s + 0x28));
        StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x48), reinterpret_cast<CxxString*>(s + 0x48));
        At<std::int32_t>(d, 0x68) = At<std::int32_t>(s, 0x68);
        StrFree(reinterpret_cast<CxxString*>(s + 0x28));
        StrFree(reinterpret_cast<CxxString*>(s + 0x08));
    }
    char* nend = d + 0x70;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(vec[2] - begin));
    vec[0] = p;
    vec[1] = nend;
    vec[2] = p + nbytes;
}

// ===========================================================================
// 0x1403a25e0: std::vector<T>::_M_realloc_append(T&&), T = 0x48 bytes
// {string +0x00, string +0x20, int32 +0x40} (relocation by move).
void ReallocAppend48_1403a25e0(char** vec, char* x) {
    char* end = vec[1];
    char* begin = vec[0];
    std::uint64_t bytes = static_cast<std::uint64_t>(end - begin);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 3) *
                      0x8e38e38e38e38e39ull;
    const std::uint64_t kMax = 0x1c71c71c71c71c7ull;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140c36917));  // "vector::_M_realloc_append"
    std::uint64_t ncap = n + (n != 0 ? n : 1);
    if (ncap > kMax) ncap = kMax;
    std::uint64_t nbytes = ncap * 0x48;
    char* p = static_cast<char*>(sub_140af2030(nbytes));
    char* slot = p + bytes;
    StrMoveConstruct(reinterpret_cast<CxxString*>(slot), reinterpret_cast<CxxString*>(x));
    StrResetMovedFrom(reinterpret_cast<CxxString*>(x));
    StrMoveConstruct(reinterpret_cast<CxxString*>(slot + 0x20), reinterpret_cast<CxxString*>(x + 0x20));
    StrResetMovedFrom(reinterpret_cast<CxxString*>(x + 0x20));
    At<std::int32_t>(slot, 0x40) = At<std::int32_t>(x, 0x40);
    char* d = p;
    for (char* s = begin; s != end; s += 0x48, d += 0x48) {
        StrMoveConstruct(reinterpret_cast<CxxString*>(d), reinterpret_cast<CxxString*>(s));
        StrResetMovedFrom(reinterpret_cast<CxxString*>(s));
        StrMoveConstruct(reinterpret_cast<CxxString*>(d + 0x20), reinterpret_cast<CxxString*>(s + 0x20));
        At<std::int32_t>(d, 0x40) = At<std::int32_t>(s, 0x40);
        StrFree(reinterpret_cast<CxxString*>(s));
    }
    char* nend = d + 0x48;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(vec[2] - begin));
    vec[0] = p;
    vec[1] = nend;
    vec[2] = p + nbytes;
}

// ===========================================================================
// 0x1403a2dd0 / 0x1403a3950: std::vector<T>::_M_realloc_append(T&&)
// (relocation by move) for
//   T80 = {u64 +0, string +0x08, string +0x28, string +0x48, int32 +0x68,
//          u64 +0x70, int32 +0x78} (0x80 bytes)
//   T70 = {string +0x00, string +0x20, u64 +0x40, string +0x48, u8 +0x68}
//          (0x70 bytes)
namespace {
inline CxxString* S(char* p, std::uintptr_t off) { return reinterpret_cast<CxxString*>(p + off); }
}  // namespace

void ReallocAppend80_1403a2dd0(char** vec, char* x) {
    char* end = vec[1];
    char* begin = vec[0];
    std::uint64_t bytes = static_cast<std::uint64_t>(end - begin);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 7);
    const std::uint64_t kMax = 0xffffffffffffffull;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140c36917));  // "vector::_M_realloc_append"
    std::uint64_t ncap = n + (n != 0 ? n : 1);
    if (ncap > kMax) ncap = kMax;
    std::uint64_t nbytes = ncap << 7;
    char* p = static_cast<char*>(sub_140af2030(nbytes));
    char* slot = p + bytes;
    At<std::uint64_t>(slot, 0) = At<std::uint64_t>(x, 0);
    StrMoveConstruct(S(slot, 0x08), S(x, 0x08));
    StrResetMovedFrom(S(x, 0x08));
    StrMoveConstruct(S(slot, 0x28), S(x, 0x28));
    StrResetMovedFrom(S(x, 0x28));
    StrMoveConstruct(S(slot, 0x48), S(x, 0x48));
    At<std::int32_t>(slot, 0x68) = At<std::int32_t>(x, 0x68);
    StrResetMovedFrom(S(x, 0x48));
    At<std::uint64_t>(slot, 0x70) = At<std::uint64_t>(x, 0x70);
    At<std::int32_t>(slot, 0x78) = At<std::int32_t>(x, 0x78);
    char* d = p;
    for (char* s = begin; s != end; s += 0x80, d += 0x80) {
        At<std::uint64_t>(d, 0) = At<std::uint64_t>(s, 0);
        StrMoveConstruct(S(d, 0x08), S(s, 0x08));
        StrResetMovedFrom(S(s, 0x08));
        StrMoveConstruct(S(d, 0x28), S(s, 0x28));
        StrResetMovedFrom(S(s, 0x28));
        StrMoveConstruct(S(d, 0x48), S(s, 0x48));
        At<std::int32_t>(d, 0x68) = At<std::int32_t>(s, 0x68);
        At<std::uint64_t>(d, 0x70) = At<std::uint64_t>(s, 0x70);
        At<std::int32_t>(d, 0x78) = At<std::int32_t>(s, 0x78);
        StrFree(S(s, 0x28));
        StrFree(S(s, 0x08));
    }
    char* nend = d + 0x80;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(vec[2] - begin));
    vec[0] = p;
    vec[1] = nend;
    vec[2] = p + nbytes;
}

void ReallocAppend70b_1403a3950(char** vec, char* x) {
    char* end = vec[1];
    char* begin = vec[0];
    std::uint64_t bytes = static_cast<std::uint64_t>(end - begin);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 4) *
                      0x6db6db6db6db6db7ull;
    const std::uint64_t kMax = 0x124924924924924ull;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140c36917));  // "vector::_M_realloc_append"
    std::uint64_t ncap = n + (n != 0 ? n : 1);
    if (ncap > kMax) ncap = kMax;
    std::uint64_t nbytes = ncap * 0x70;
    char* p = static_cast<char*>(sub_140af2030(nbytes));
    char* slot = p + bytes;
    StrMoveConstruct(S(slot, 0x00), S(x, 0x00));
    StrResetMovedFrom(S(x, 0x00));
    StrMoveConstruct(S(slot, 0x20), S(x, 0x20));
    StrResetMovedFrom(S(x, 0x20));
    At<std::uint64_t>(slot, 0x40) = At<std::uint64_t>(x, 0x40);
    StrMoveConstruct(S(slot, 0x48), S(x, 0x48));
    StrResetMovedFrom(S(x, 0x48));
    At<std::uint8_t>(slot, 0x68) = At<std::uint8_t>(x, 0x68);
    char* d = p;
    for (char* s = begin; s != end; s += 0x70, d += 0x70) {
        StrMoveConstruct(S(d, 0x00), S(s, 0x00));
        StrResetMovedFrom(S(s, 0x00));
        StrMoveConstruct(S(d, 0x20), S(s, 0x20));
        StrResetMovedFrom(S(s, 0x20));
        At<std::uint64_t>(d, 0x40) = At<std::uint64_t>(s, 0x40);
        StrMoveConstruct(S(d, 0x48), S(s, 0x48));
        At<std::uint8_t>(d, 0x68) = At<std::uint8_t>(s, 0x68);
        StrFree(S(s, 0x20));
        StrFree(S(s, 0x00));
    }
    char* nend = d + 0x70;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(vec[2] - begin));
    vec[0] = p;
    vec[1] = nend;
    vec[2] = p + nbytes;
}

// ===========================================================================
// 0x14039fed0 / 0x14039ff10 / 0x14039ff30 / 0x14039ff50:
// boost::detail::function::void_function_obj_invoker1<bind_t<void,
// mf1<void, C, A*>, list2<value<C*>, arg<1>>>, void, A*>::invoke for
//   NativeStoreMenu(VariantList*), gt::ScrollBarRenderComponent(VariantList*),
//   gt::ScrollBarRenderComponent(Variant*), NativePurchaseMenu(VariantList*)
// (typeinfo names of the matching managers).  The bound functor is stored in
// place: {pmf ptr, pmf adj, C*}; Itanium member-pointer call, tail call in
// the original.
namespace {
inline void InvokeBoundMf1(const std::uint64_t* buf, void* a0) {
    std::uint64_t fn = buf[0];
    char* obj = reinterpret_cast<char*>(buf[1] + buf[2]);
    if (fn & 1) fn = *reinterpret_cast<const std::uint64_t*>(*reinterpret_cast<char**>(obj) + fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(obj, a0);
}
}  // namespace

void Invoke_14039fed0(const std::uint64_t* buf, void* a0) { InvokeBoundMf1(buf, a0); }
void Invoke_14039ff10(const std::uint64_t* buf, void* a0) { InvokeBoundMf1(buf, a0); }
void Invoke_14039ff30(const std::uint64_t* buf, void* a0) { InvokeBoundMf1(buf, a0); }
void Invoke_14039ff50(const std::uint64_t* buf, void* a0) { InvokeBoundMf1(buf, a0); }

// 0x14039fef0 / 0x14039ff00: empty functions (single `ret`); not hooked: the
// entries are too small to patch (build --check).
void Nop_14039fef0() {}
void Nop_14039ff00() {}

}  // namespace gt::inventory

GB_HOOK(0x14039b1d0, gt::inventory::BuildButton_14039b1d0)
GB_HOOK(0x14039b980, gt::inventory::Update_14039b980)
GB_HOOK(0x14039c140, gt::inventory::RebuildItems_14039c140)
GB_HOOK(0x14039d1b0, gt::inventory::CloseItem_14039d1b0)
GB_HOOK(0x14039c890, gt::inventory::Tick_14039c890)
GB_HOOK(0x14039eef0, gt::inventory::Close_14039eef0)
GB_HOOK(0x14039f4c0, gt::inventory::Reset_14039f4c0)
GB_HOOK(0x1403a0550, gt::inventory::ScrollBarOnRender_1403a0550)
GB_HOOK(0x14039d4f0, gt::inventory::SetCatalogue_14039d4f0)
GB_HOOK(0x1403a1090, gt::inventory::EmplaceBack70_1403a1090)
GB_HOOK(0x1403a25e0, gt::inventory::ReallocAppend48_1403a25e0)
GB_HOOK(0x1403a2dd0, gt::inventory::ReallocAppend80_1403a2dd0)
GB_HOOK(0x1403a3950, gt::inventory::ReallocAppend70b_1403a3950)
GB_HOOK(0x14039fed0, gt::inventory::Invoke_14039fed0)
GB_HOOK(0x14039ff10, gt::inventory::Invoke_14039ff10)
GB_HOOK(0x14039ff30, gt::inventory::Invoke_14039ff30)
GB_HOOK(0x14039ff50, gt::inventory::Invoke_14039ff50)
