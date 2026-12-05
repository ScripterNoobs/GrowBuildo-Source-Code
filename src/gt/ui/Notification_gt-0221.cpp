// Batch gt-0221 (index 220, 0x140306980 .. 0x140308d20): native notification
// popup construction, its codec/entity/input self-test state machine, a getenv
// string helper, a few std::function managers/invokers of main() lambdas and a
// "xx:xx:xx:xx:xx:xx" hex-byte validator.
//
// Every function was translated from out/cache/text.dis (Hex-Rays dropped the
// LogMsg arguments of the self-test, the float argument of 0x1405f2600, and
// mis-typed several stack values).
//
//   0x140306980  std::string from getenv(name) (empty when unset)
//   0x1403069d0  !App::byte_1e4 (App singleton accessor inlined)
//   0x140306a40  build the "Notification" entity (pic, text, overlay, fade in,
//                OnButtonSelected -> 0x1403051d0, optional sound, departure)
//   0x1403075f0  "Native notification codec/entity/input" self-test, phases 0..9
//                (state in 0x140dee300, phase start tick in 0x140dee304)
//   0x140308ac0  main()::{lambda(bool)#1}-style invoker: *a = 1, *b = arg
//   0x140308ad0  invoker: App byte +0x10ea6
//   0x140308ae0  invoker: (*captured)->vtable[9]()  (App slot 9, void)
//   0x140308af0..0x140308ce0  std::function managers (typeinfo names from RTTI)
//   0x140308d20  validate "xx:xx:xx:xx:xx:xx" (6 hex bytes, not all 0/0xff,
//                unicast first byte)
//
// Layouts (Proton, see gt-0220.cpp): Variant +0x00 type, +0x08 pointer,
// +0x10 value, +0x20 std::string, +0x40 onChanged signal; sizeof 0x48.
// Entity +0x78 VariantDB; EntityComponent +0x40 VariantDB.
// Globals: *0x140d099a0 / *0x140d099b0 = int32 screen width / height.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

#define F(T, B, O) GB_FIELD(T, B, O)

namespace gt::ui {
namespace n0221 {
struct Vec2 {
    float x;
    float y;
};
static_assert(sizeof(Vec2) == 8);

struct Str {
    char* p;
    u64 len;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(offsetof(Str, buf) == 0x10);
static_assert(sizeof(Str) == 0x20);

// layout: boost::function (vtable word, bit 0 = trivial manager; 24-byte buffer).
struct BoostFunction {
    std::uintptr_t vtable;  // +0x00
    u64 storage[3];         // +0x08
};
static_assert(sizeof(BoostFunction) == 0x20);

// layout: boost::signals2::slot on the stack (tracked vector +0x00, function +0x18).
struct SignalSlot {
    u64 tracked[3];    // +0x00
    BoostFunction fn;  // +0x18
};
static_assert(offsetof(SignalSlot, fn) == 0x18);

struct Connection {
    void* px;  // +0x00
    void* pn;  // +0x08
};
}  // namespace n0221
}  // namespace gt::ui

using gt::ui::n0221::BoostFunction;
using gt::ui::n0221::Connection;
using gt::ui::n0221::SignalSlot;
using gt::ui::n0221::Str;
using gt::ui::n0221::Vec2;

extern "C" {
char* getenv(const char* name);                                               // CRT import 0x1409e1638
void sub_140075c40(Str* out, const char* s, void* alloc);                     // string(const char*)
void sub_140acf650(Str* s);                                                   // basic_string::_M_dispose
void* sub_1400883a0(Str* s, const char* p, u64 n);                            // string construct from range
char* sub_140ad2550(Str* s, u64* capacity, u64 old_capacity);                 // basic_string::_M_create
void* sub_140af2030(u64 size);                                                // operator new
void sub_140af1ff0(void* p, u64 size);                                        // operator delete(void*, size_t)
void sub_1400111d0(void* app);                                                // App::App
void* sub_140008d50();                                                        // GetApp
u32 sub_1405bf190();
int sub_140305160(const char* fmt, ...);                                      // LogMsg
Str* sub_140302f20(Str* out, Str* in);
void sub_1405ea620(void* ent, Str* name);                                     // Entity::Entity(string)
void sub_140ae6730(void* node, void* list);                                   // _List_node_base::_M_hook
void* sub_1405f0c40(void* parent, const char* name, u64 name_len, Str* file, float x, float y, i32 flag);
void sub_1406160c0(void* comp);
void sub_1406026b0(void* comp);
void* sub_1405e92c0(void* ent, void* comp);                                   // AddComponent
void sub_1405ea4b0(void* ent, Str* s);
Vec2* sub_1405fa930(Vec2* out, void* ent);                                    // GetSize2DEntity
Vec2* sub_1405faaa0(Vec2* out, void* ent);                                    // GetPos2DEntity
void sub_1405fab70(void* ent, Vec2* v);
void sub_1405f1340(void* ent);
void sub_1405f3410(void* ent, i32 a, u32 b, u32 c);
void sub_1405f1b00(void* ent);
void sub_1405f2ba0(u32* font_id, float* scale, float size);
void* sub_1405f6680(void* parent, const char* name, u64 name_len, Vec2* pos, Vec2* size, Str* text,
                    float scale, i32 a8);
void sub_1405f2600(void* ent, u32 font_id, float scale);
void sub_1405f29c0(void* ent, i32 a);
float sub_1405c47e0(float v);
void* sub_1405f7010(void* parent, Vec2* pos, Vec2* size, u32 a4);
void* sub_1405e9a20(void* parent, void* child);                               // AddEntity
char* sub_1405cfad0(void* var_db, Str* name);                                 // VariantDB::GetVar
char* sub_1405cff00(void* var_db, Str* name);                                 // VariantDB::GetFunction
void sub_140088ca0(void* sig_impl, void* variant);                            // Variant onChanged emit
void sub_1405eee10(void* ent, Vec2* v, i32 ms, i32 a4, i32 a5);
void sub_1405ef120(void* ent, Vec2* v, i32 ms);
void sub_1405f3f70(void* ent, i32 ms, i32 delay);
void sub_1400ab140(BoostFunction* fn, BoostFunction* slot_fn);
void sub_14008b3b0(Connection* out, void* signal, SignalSlot* slot);
void sub_140001ae0(void* counted);
void sub_1400040b0(SignalSlot* slot);
void sub_140078310(SignalSlot* slot);
void sub_1403051d0();                                                         // OnButtonSelected handler
void sub_1405d28f0(void* mgr, i32 a2, Str* s, i32 a4, i32 a5);
void* sub_1405e9310(void* ent, Str* name);                                    // Entity::GetEntityByName
void* sub_1405e98f0(void* ent, Str* name);                                    // Entity::GetComponentByName
void sub_140156130(void* self, Str* file, Str* text, Str* extra, u32 flags);
void sub_140305610(void* ent, u32 flag);
void sub_140061ac0(void* app, float x, float y);
void sub_1400ed0b0(void* app, float x, float y);
void* sub_140306a40(Str* file, Str* text, Str* sound);
void sub_140123ac0(void* vlist, void* v0, void* v1);                          // VariantList(Variant, Variant)
void sub_140622750(void* variant);                                            // Variant::~Variant
void sub_14008d190(void* sig, void* vlist);                                   // signal<void(VariantList*)>()
}

namespace gt::ui {
namespace {

// Inline libstdc++ _M_dispose as the original emits it.
inline void InlineDispose(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// A local std::string disposed inline (explicitly on the normal path, by the
// destructor on the exception path).
struct LStr {
    Str s;
    bool live = false;
    void SetEmptyBuf() {
        s.p = s.buf;
        live = true;
    }
    void Dispose() {
        live = false;
        InlineDispose(&s);
    }
    ~LStr() {
        if (live) InlineDispose(&s);
    }
};

// A local std::string built with 0x140075c40 and disposed with 0x140acf650.
struct CStr {
    Str s;
    bool live = false;
    void Make(const char* text) {
        u8 alloc;
        sub_140075c40(&s, text, &alloc);
        live = true;
    }
    void Dispose() {
        live = false;
        sub_140acf650(&s);
    }
    ~CStr() {
        if (live) sub_140acf650(&s);
    }
};

inline void InlineName(Str* s, const char* text, u64 n) {
    s->p = s->buf;
    std::memcpy(s->buf, text, n);
    s->buf[n] = 0;
    s->len = n;
}

struct NewGuard {
    void* p;
    u64 size;
    ~NewGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

using BoostManager = void (*)(void* in, void* out, i32 op);

inline void BoostFunctionDestroy(BoostFunction* f) {
    std::uintptr_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        BoostManager m = *reinterpret_cast<BoostManager*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(f->storage, f->storage, 2);
    }
}

struct SlotPartialGuard {
    BoostFunction* tmp;
    SignalSlot* slot;
    bool armed;
    ~SlotPartialGuard() {
        if (!armed) return;
        BoostFunctionDestroy(tmp);
        BoostFunctionDestroy(&slot->fn);
        sub_140078310(slot);
    }
};

struct SlotFullGuard {
    SignalSlot* slot;
    bool armed;
    ~SlotFullGuard() {
        if (armed) sub_1400040b0(slot);
    }
};

inline i32 ScreenW() { return **GB_GP(i32*, 0x140d099a0); }
inline i32 ScreenH() { return **GB_GP(i32*, 0x140d099b0); }

// VariantDB::GetVar(...).GetVector2().y (type 3 initialised to zero, onChanged emitted).
inline float VarVec2Y(char* v) {
    if (F(i32, v, 0) == 0) {
        F(i32, v, 0) = 3;
        F(u64, v, 0x10) = 0;
        char* sig = F(char*, v, 0x40);
        if (sig == nullptr) return 0.0f;
        sub_140088ca0(F(void*, sig, 8), v);
    }
    return F(float, v, 0x14);
}

// VariantDB::GetVar(...).GetUINT32() initialisation (type 5, onChanged emitted).
// Returns false when the variable was just created without a signal object
// (the original branches away before reading the value).
inline bool VarUint(char* v, u32* out) {
    if (F(i32, v, 0) == 0) {
        F(i32, v, 0) = 5;
        F(u32, v, 0x10) = 0;
        char* sig = F(char*, v, 0x40);
        if (sig == nullptr) return false;
        sub_140088ca0(F(void*, sig, 8), v);
    }
    *out = F(u32, v, 0x10);
    return true;
}

}  // namespace

// 0x140306980: std::string from getenv(name).
Str* GetEnvString(Str* out, const char* name) {
    char* v = getenv(name);
    if (v != nullptr) {
        u8 alloc;
        sub_140075c40(out, v, &alloc);
    } else {
        out->buf[0] = 0;
        out->p = out->buf;
        out->len = 0;
    }
    return out;
}

// 0x1403069d0: GetApp() inlined; returns !app->byte_1e4.
u32 AppNotByte1e4() {
    char* app = *GB_G(char**, 0x140d04b70);
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            NewGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(char**, 0x140d04b70) = app;
    }
    return static_cast<u32>(static_cast<u8>(F(u8, app, 0x1e4) ^ 1));
}

// 0x140306a40: build the native "Notification" popup entity.
void* CreateNotification(Str* file, Str* text, Str* sound) {
    // *file = 0x140302f20(file) (inline move assignment)
    {
        LStr tmp;
        sub_140302f20(&tmp.s, file);
        tmp.live = true;
        char* cur = file->p;
        char* nb = tmp.s.p;
        u64 n = tmp.s.len;
        char* clear;
        if (nb == tmp.s.buf) {
            if (n != 0) {
                if (n == 1)
                    cur[0] = tmp.s.buf[0];
                else
                    std::memcpy(cur, tmp.s.buf, n);
                n = tmp.s.len;
                cur = file->p;
            }
            cur[n] = 0;
            clear = tmp.s.p;
            file->len = n;
        } else if (cur == file->buf) {
            file->p = nb;
            file->len = n;
            file->cap = tmp.s.cap;
            tmp.s.p = tmp.s.buf;
            clear = tmp.s.buf;
        } else {
            u64 old_cap = file->cap;
            file->p = nb;
            file->len = n;
            file->cap = tmp.s.cap;
            if (cur != nullptr) {
                tmp.s.p = cur;
                tmp.s.cap = old_cap;
                clear = cur;
            } else {
                tmp.s.p = tmp.s.buf;
                clear = tmp.s.buf;
            }
        }
        clear[0] = 0;
        tmp.Dispose();
    }

    char* app = static_cast<char*>(sub_140008d50());
    char* ent = static_cast<char*>(sub_140af2030(0xf8));
    {
        NewGuard g{ent, 0xf8};  // landing pad: dispose name, then delete
        LStr name;
        InlineName(&name.s, "Notification", 12);
        name.live = true;
        sub_1405ea620(ent, &name.s);
        g.p = nullptr;
        F(char*, ent, 0xd0) = app + 0x8b8;
        char* node = static_cast<char*>(sub_140af2030(0x18));
        F(char*, node, 0x10) = ent;
        sub_140ae6730(node, app + 0x900);
        F(u64, app, 0x910) += 1;
        name.Dispose();
    }

    char* pic;
    {
        LStr picname;
        InlineName(&picname.s, "NotificationPic", 15);
        picname.live = true;
        {
            LStr fcopy;
            fcopy.SetEmptyBuf();
            sub_1400883a0(&fcopy.s, file->p, file->len);
            LStr ncopy;
            ncopy.SetEmptyBuf();
            sub_1400883a0(&ncopy.s, picname.s.p, picname.s.len);
            pic = static_cast<char*>(sub_1405f0c40(ent, ncopy.s.p, ncopy.s.len, &fcopy.s, 0.0f, 0.0f, 0));
            ncopy.Dispose();
            fcopy.Dispose();
        }
        void* c1 = sub_140af2030(0xd8);
        {
            NewGuard g{c1, 0xd8};
            sub_1406160c0(c1);
            g.p = nullptr;
        }
        sub_1405e92c0(pic, c1);
        void* c2 = sub_140af2030(0x128);
        {
            NewGuard g{c2, 0x128};
            sub_1406026b0(c2);
            g.p = nullptr;
        }
        sub_1405e92c0(pic, c2);
        picname.Dispose();
    }
    {
        LStr fcopy;
        fcopy.SetEmptyBuf();
        sub_1400883a0(&fcopy.s, file->p, file->len);
        sub_1405ea4b0(pic, &fcopy.s);
        fcopy.Dispose();
    }

    Vec2 picsize;
    sub_1405fa930(&picsize, pic);
    float h03 = static_cast<float>(ScreenH()) * 0.3f;
    {
        float w = static_cast<float>(ScreenW());
        Vec2 pos;
        pos.x = w * 0.5f - picsize.x * 0.5f;
        pos.y = h03;
        sub_1405fab70(pic, &pos);
    }
    sub_1405f1340(ent);
    sub_1405f3410(ent, 1, 800, 0);
    sub_1405f1b00(ent);

    float wf = static_cast<float>(ScreenW());
    float hf = static_cast<float>(ScreenH());
    u32 font_id = 0;
    float scale = 1.0f;
    sub_1405f2ba0(&font_id, &scale, 13.0f);

    float ty;
    float tx;
    char* textent;
    {
        LStr tcopy;
        tcopy.SetEmptyBuf();
        sub_1400883a0(&tcopy.s, text->p, text->len);
        ty = 34.0f + picsize.y;
        float sc = scale;
        ty = ty + h03;
        tx = 0.1f * wf;
        float tw = wf * 0.8f;
        LStr tname;
        InlineName(&tname.s, "text", 4);
        tname.live = true;
        Vec2 tsize{tw, hf};
        Vec2 tpos{tx, ty};
        textent = static_cast<char*>(sub_1405f6680(ent, tname.s.buf, 4, &tpos, &tsize, &tcopy.s, sc, 5));
        tname.Dispose();
        tcopy.Dispose();
    }

    sub_1405f2600(textent, font_id, 0.0f);
    sub_1405f29c0(textent, 150);
    float pad_x = static_cast<float>(static_cast<i32>(static_cast<float>(ScreenW()) * 20.0f)) * 0.0009765625f;
    float pad_y = sub_1405c47e0(20.0f);
    float pad2_x = pad_x + pad_x;
    float pad2_y = pad_y + pad_y;
    Vec2 textsize;
    sub_1405fa930(&textsize, textent);
    {
        Vec2 opos{tx - pad_x, ty - pad_y};
        Vec2 osize{pad2_x + textsize.x, pad2_y + textsize.y};
        void* overlay = sub_1405f7010(ent, &opos, &osize, 150);
        sub_1405e9a20(ent, overlay);
    }

    void* db = ent + 0x78;
    {
        i32 h = ScreenH();
        LStr key;
        InlineName(&key.s, "size2d", 6);
        key.live = true;
        char* v = sub_1405cfad0(db, &key.s);
        float sy = VarVec2Y(v);
        key.Dispose();
        Vec2 p;
        F(u32, &p, 0) = 0;
        p.y = -(sy * 0.5f + static_cast<float>(h));
        sub_1405eee10(ent, &p, 800, 1, 0);
    }

    {
        LStr key;
        key.s.p = key.s.buf;
        u64 cap = 16;
        key.s.p = sub_140ad2550(&key.s, &cap, 0);
        key.s.cap = cap;
        key.live = true;
        std::memcpy(key.s.p, GB_GP(const char, 0x140c203f0), 16);  // "OnButtonSelected"
        u64 n = cap;
        key.s.p[n] = 0;
        key.s.len = n;
        char* func = sub_1405cff00(db, &key.s);

        BoostFunction fn;
        fn.storage[0] = reinterpret_cast<u64>(&sub_1403051d0);
        SignalSlot slot;
        slot.tracked[0] = slot.tracked[1] = slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        fn.vtable = reinterpret_cast<std::uintptr_t>(GB_G(char*, 0x140d09590)) | 1;
        {
            SlotPartialGuard pg{&fn, &slot, true};
            sub_1400ab140(&fn, &slot.fn);
            pg.armed = false;
        }
        BoostFunctionDestroy(&fn);
        {
            SlotFullGuard fg{&slot, true};
            Connection& conn = *reinterpret_cast<Connection*>(&fn);
            sub_14008b3b0(&conn, F(void*, func, 0x18), &slot);
            if (conn.pn != nullptr) sub_140001ae0(conn.pn);
            fg.armed = false;
        }
        sub_1400040b0(&slot);
        key.Dispose();
    }

    if (sound->len != 0) {
        LStr scopy;
        scopy.SetEmptyBuf();
        sub_1400883a0(&scopy.s, sound->p, sound->len);
        sub_1405d28f0(GB_G(void*, 0x140d04a50), 13, &scopy.s, 800, 1);
        scopy.Dispose();
    }

    {
        i32 h = ScreenH();
        LStr key;
        {
            u8 alloc;
            sub_140075c40(&key.s, GB_GP(const char, 0x140c1f8ac), &alloc);  // "size2d"
        }
        key.live = true;
        char* v = sub_1405cfad0(db, &key.s);
        float sy = VarVec2Y(v);
        key.Dispose();
        Vec2 p;
        F(u32, &p, 0) = 0;
        p.y = sy * 0.5f + static_cast<float>(h);
        sub_1405ef120(ent, &p, 3300);
    }
    sub_1405f3f70(ent, 3900, 0);
    return ent;
}

namespace {
inline i32& Phase() { return GB_G(i32, 0x140dee300); }
inline u32& PhaseTick() { return GB_G(u32, 0x140dee304); }
inline const char* Msg(u64 va) { return GB_GP(const char, va); }
inline void Fail(i32 phase, u64 msg_va) {
    sub_140305160(Msg(0x140c1f8e8), phase, Msg(msg_va));  // "...FAIL phase%d: %s"
}

// GetComponentByName(ent, comp) -> VariantDB(+0x40) GetVar(var) GetUINT32 init.
// Strings live until the caller disposes them (order 0x100 then 0xb0).
struct CompVar {
    CStr comp;  // rsp+0xb0
    CStr var;   // rsp+0x100
    char* v;
};
inline void LookupCompVar(CompVar* cv, void* ent, u64 comp_va, u64 var_va) {
    cv->comp.Make(Msg(comp_va));
    char* c = static_cast<char*>(sub_1405e98f0(ent, &cv->comp.s));
    cv->var.Make(Msg(var_va));
    cv->v = sub_1405cfad0(c + 0x40, &cv->var.s);
}
inline void DisposeCompVar(CompVar* cv) {
    cv->var.Dispose();
    cv->comp.Dispose();
}

// Find entity child by name (temporary string disposed right after).
inline void* FindChild(void* ent, u64 name_va) {
    CStr n;
    n.Make(Msg(name_va));
    void* r = sub_1405e9310(ent, &n.s);
    n.Dispose();
    return r;
}
}  // namespace

// 0x1403075f0: "Native notification codec/entity/input" self-test.
i32 NotificationSelfTest(char* self) {
    char* app = static_cast<char*>(sub_140008d50());
    u32 now;
    if (sub_1405bf190() != 0)
        now = F(u32, app, 0x1d4);
    else
        now = F(u32, app, 0x1cc);
    void* root = self + 0x8b8;
    void* notif = FindChild(root, 0x140c1f8b3);  // "Notification"
    i32 phase = Phase();

    if (phase == 0) {
        if (notif != nullptr) {
            Fail(0, 0x140c1f8c0);  // "unexpected existing notification"
            return -1;
        }
        {
            CStr e, t, f;
            e.Make(Msg(0x140c1f920));  // ""
            t.Make(Msg(0x140c1f928));  // "`wNotification fixture``: warning text."
            f.Make(Msg(0x140c1f950));  // "interface/atomic_button.rttex"
            sub_140156130(self + 0xdc00, &f.s, &t.s, &e.s, 0);
            f.Dispose();
            t.Dispose();
            e.Dispose();
        }
        char* n = static_cast<char*>(FindChild(root, 0x140c1f8b3));  // "Notification"
        if (n == nullptr) {
            Fail(Phase(), 0x140c1f970);  // "RPC did not construct simple notification"
            return -1;
        }
        void* pic = FindChild(n, 0x140c1f6b9);   // "NotificationPic"
        void* txt = FindChild(n, 0x140c1f6e5);   // "text"
        if (pic == nullptr || txt == nullptr) {
            Fail(Phase(), 0x140c1f99a);  // "simple image/text missing"
            return -1;
        }
        Vec2 size, pos, tpos;
        sub_1405fa930(&size, pic);
        sub_1405faaa0(&pos, pic);
        sub_1405faaa0(&tpos, txt);
        if (0.0f >= size.x || 0.0f >= size.y) {
            Fail(Phase(), 0x140c1f9b8);  // "resolved icon invisible/unloaded"
            return -1;
        }
        {
            float w = static_cast<float>(ScreenW());
            float hx = size.x * 0.5f;
            float d = w * 0.5f - hx;
            bool ok = false;
            if (0.01f > __builtin_fabsf(pos.x - d)) {
                float h03 = static_cast<float>(ScreenH()) * 0.3f;
                if (0.01f > __builtin_fabsf(pos.y - h03)) {
                    float w01 = w * 0.1f;
                    if (0.01f > __builtin_fabsf(tpos.x - w01)) {
                        float ey = (size.y + 34.0f) + h03;
                        if (0.01f > __builtin_fabsf(tpos.y - ey)) ok = true;
                    }
                }
            }
            if (!ok) {
                Fail(Phase(), 0x140c1f9e2);  // "simple image/text geometry"
                return -1;
            }
        }
        u32 val = 0;
        bool have;
        {
            CompVar cv;
            LookupCompVar(&cv, pic, 0x140c1f9d9, 0x140c1f9fd);  // "Button2D" / "disabled"
            have = VarUint(cv.v, &val);
            DisposeCompVar(&cv);
        }
        if (!have || val != 1) {
            Fail(Phase(), 0x140c1fa06);  // "simple entry disabled state"
            return -1;
        }
        Vec2 np;
        sub_1405faaa0(&np, n);
        if (!(np.y >= 0.0f)) {
            sub_140305610(n, 0);
            Phase() += 1;
            PhaseTick() = now;
            return 0;
        }
        Fail(Phase(), 0x140c1fa22);  // "simple entrance offset"
        return -1;
    }

    u32 elapsed = now - PhaseTick();
    switch (phase) {
    case 1: {
        if (elapsed <= 0x225) return 0;
        if (notif == nullptr) {
            Fail(Phase(), 0x140c1fa40);  // "simple button enabled before800ms"
            return -1;
        }
        bool ok;
        {
            CStr picname;
            picname.Make(Msg(0x140c1f6b9));  // "NotificationPic"
            void* pic = sub_1405e9310(notif, &picname.s);
            CompVar cv;
            LookupCompVar(&cv, pic, 0x140c1f9d9, 0x140c1f9fd);  // "Button2D" / "disabled"
            u32 val = 0;
            ok = VarUint(cv.v, &val) && val == 1;
            DisposeCompVar(&cv);
            picname.Dispose();
        }
        if (!ok) {
            Fail(Phase(), 0x140c1fa40);
            return -1;
        }
        Vec2 p;
        sub_1405faaa0(&p, notif);
        i32 ph = Phase();
        if (!(p.y >= 0.0f)) {
            Phase() = ph + 1;
            return 0;
        }
        Fail(ph, 0x140c1fa68);  // "simple entrance did not animate"
        return -1;
    }
    case 2: {
        if (elapsed <= 0x351) return 0;
        if (notif != nullptr) {
            Vec2 p;
            sub_1405faaa0(&p, notif);
            if (0.01f > __builtin_fabsf(p.y)) {
                bool done;
                {
                    CStr picname;
                    picname.Make(Msg(0x140c1f6b9));  // "NotificationPic"
                    void* pic = sub_1405e9310(notif, &picname.s);
                    CompVar cv;
                    LookupCompVar(&cv, pic, 0x140c1f9d9, 0x140c1f9fd);  // "Button2D" / "disabled"
                    u32 val = 0;
                    done = !VarUint(cv.v, &val) || val == 0;
                    DisposeCompVar(&cv);
                    picname.Dispose();
                }
                if (done) {
                    Phase() += 1;
                    return 0;
                }
            }
        }
        Fail(Phase(), 0x140c1fa88);  // "simple entrance completion/enable800"
        return -1;
    }
    case 3: {
        if (elapsed <= 0xd79) return 0;
        if (notif != nullptr) {
            Vec2 p;
            sub_1405faaa0(&p, notif);
            i32 ph = Phase();
            if (!(0.0f >= p.y)) {
                Phase() = ph + 1;
                return 0;
            }
            Fail(ph, 0x140c1faad);  // "simple auto departure3300"
            return -1;
        }
        Fail(phase, 0x140c1faad);
        return -1;
    }
    case 4: {
        if (elapsed <= 0xf6d) return 0;
        if (notif != nullptr) {
            Fail(4, 0x140c1fac7);  // "simple auto deletion3900"
            return -1;
        }
        {
            CStr e, t, f;
            e.Make(Msg(0x140c1f920));  // ""
            t.Make(Msg(0x140c1fae0));  // "`wTip fixture``: typed text."
            f.Make(Msg(0x140c1fb00));  // "interface/tutorial/tut_items.rttex"
            sub_140156130(self + 0xdc00, &f.s, &t.s, &e.s, 0x80000000u);
            f.Dispose();
            t.Dispose();
            e.Dispose();
        }
        char* n = static_cast<char*>(FindChild(root, 0x140c1f8b3));  // "Notification"
        bool ok = false;
        if (n != nullptr) {
            CStr img;
            img.Make(Msg(0x140c1f6a7));  // "NotificationImage"
            if (sub_1405e9310(n, &img.s) != nullptr) {
                CStr tap;
                tap.Make(Msg(0x140c1f7e1));  // "NotificationTap"
                if (sub_1405e9310(n, &tap.s) != nullptr) ok = true;
                tap.Dispose();
            }
            img.Dispose();
        }
        if (!ok) {
            Fail(Phase(), 0x140c1fb38);  // "nonzero tutorial flag did not construct tip"
            return -1;
        }
        u32 val = 0;
        bool have;
        {
            CompVar cv;
            LookupCompVar(&cv, n, 0x140c1fb23, 0x140c1f9fd);  // "TouchHandlerArcade" / "disabled"
            have = VarUint(cv.v, &val);
            DisposeCompVar(&cv);
        }
        if (!have || val != 1) {
            Fail(Phase(), 0x140c1fb64);  // "tip entry disabled state"
            return -1;
        }
        u32 color = 0;
        {
            CStr key;
            key.Make(Msg(0x140c1f82e));  // "color"
            char* v = sub_1405cfad0(n + 0x78, &key.s);
            have = VarUint(v, &color);
            key.Dispose();
        }
        if (!have || color != 0xa0) {
            Fail(Phase(), 0x140c1fb7d);  // "tip shade color"
            return -1;
        }
        sub_140305610(n, 1);
        Phase() += 1;
        PhaseTick() = now;
        return 0;
    }
    case 5: {
        if (elapsed <= 0x3e7) return 0;
        if (notif == nullptr) {
            Fail(phase, 0x140c1fb8d);  // "tip enabled before1300"
            return -1;
        }
        bool enabled;
        {
            CompVar cv;
            LookupCompVar(&cv, notif, 0x140c1fb23, 0x140c1f9fd);  // "TouchHandlerArcade" / "disabled"
            u32 val = 0;
            enabled = VarUint(cv.v, &val) && val == 1;
            DisposeCompVar(&cv);
        }
        if (!enabled) {
            Fail(Phase(), 0x140c1fb8d);
            return -1;
        }
        char* img = static_cast<char*>(FindChild(notif, 0x140c1f6a7));  // "NotificationImage"
        char* txt = static_cast<char*>(FindChild(img, 0x140c1f6d4));    // "NotificationText"
        bool typing = false;
        if (txt != nullptr) {
            CompVar cv;
            LookupCompVar(&cv, txt, 0x140c1f6ea, 0x140c1f6e5);  // "TextBoxRender" / "text"
            typing = F(u64, cv.v, 0x28) != 0;
            DisposeCompVar(&cv);
        }
        if (typing) {
            Phase() += 1;
            return 0;
        }
        Fail(Phase(), 0x140c1fba8);  // "tip text did not start typing after800"
        return -1;
    }
    case 6: {
        if (elapsed <= 0x577) return 0;
        if (notif == nullptr) {
            Fail(phase, 0x140c1fbcf);  // "tip enable1300"
            return -1;
        }
        bool enabled;
        {
            CompVar cv;
            LookupCompVar(&cv, notif, 0x140c1fb23, 0x140c1f9fd);  // "TouchHandlerArcade" / "disabled"
            u32 val = 0;
            enabled = !VarUint(cv.v, &val) || val == 0;
            DisposeCompVar(&cv);
        }
        if (!enabled) {
            Fail(Phase(), 0x140c1fbcf);
            return -1;
        }
        sub_140061ac0(self, 20.0f, 20.0f);
        sub_1400ed0b0(self, 20.0f, 20.0f);
        Phase() += 1;
        PhaseTick() = now;
        return 0;
    }
    case 7: {
        if (elapsed <= 0x63) return 0;
        if (notif == nullptr) {
            Fail(phase, 0x140c1fbe0);  // "real pointer did not dispatch tip close"
            return -1;
        }
        bool closed;
        {
            CompVar cv;
            LookupCompVar(&cv, notif, 0x140c1fb23, 0x140c1f9fd);  // "TouchHandlerArcade" / "disabled"
            u32 val = 0;
            closed = VarUint(cv.v, &val) && val == 1;
            DisposeCompVar(&cv);
        }
        if (closed) {
            Phase() += 1;
            return 0;
        }
        Fail(Phase(), 0x140c1fbe0);
        return -1;
    }
    case 8: {
        if (elapsed <= 0x289) return 0;
        if (notif != nullptr) {
            Fail(8, 0x140c1fc08);  // "tip close600 cleanup"
            return -1;
        }
        char* n;
        {
            CStr e, t, f;
            e.Make(Msg(0x140c1f920));  // ""
            t.Make(Msg(0x140c1fc1d));  // "Callback fixture."
            f.Make(Msg(0x140c1f950));  // "interface/atomic_button.rttex"
            n = static_cast<char*>(sub_140306a40(&f.s, &t.s, &e.s));
            f.Dispose();
            t.Dispose();
            e.Dispose();
        }
        alignas(16) u8 vlist[0x240];  // rsp+0x100: VariantList (8 Variants)
        {
            alignas(16) u8 va[0x48];  // rsp+0x60: Variant type 3
            alignas(16) u8 vb[0x48];  // rsp+0xb0: Variant type 6 (entity)
            F(char*, va, 0x20) = reinterpret_cast<char*>(va + 0x30);
            F(u8, va, 0x30) = 0;
            F(u64, va, 0x28) = 0;
            F(u64, va, 0x40) = 0;
            F(i32, va, 0) = 3;
            F(u64, va, 0x10) = 0;
            F(char*, vb, 0x20) = reinterpret_cast<char*>(vb + 0x30);
            F(u8, vb, 0x30) = 0;
            F(u64, vb, 0x28) = 0;
            F(u64, vb, 0x40) = 0;
            F(i32, vb, 0) = 6;
            F(char*, vb, 8) = n;
            struct VGuard {
                u8* a;
                u8* b;
                ~VGuard() {
                    if (b != nullptr) sub_140622750(b);
                    if (a != nullptr) sub_140622750(a);
                }
            } vg{va, vb};
            sub_140123ac0(vlist, va, vb);
            vg.a = vg.b = nullptr;
            sub_140622750(vb);
            sub_140622750(va);
        }
        struct ListGuard {
            u8* list;
            u8* end;
            ~ListGuard() {
                if (list == nullptr) return;
                while (end != list) {
                    end -= 0x48;
                    sub_140622750(end);
                }
            }
        } lg{vlist, vlist + 0x240};
        {
            CStr key;
            key.Make(Msg(0x140c1fc2f));  // "OnButtonSelected"
            char* fn = sub_1405cff00(n + 0x78, &key.s);
            sub_14008d190(F(void*, fn, 0x18), vlist);
            key.Dispose();
        }
        Phase() += 1;
        PhaseTick() = now;
        lg.list = nullptr;
        for (u8* p = vlist + 0x240; p != vlist;) {
            p -= 0x48;
            sub_140622750(p);
        }
        return 0;
    }
    case 9: {
        if (elapsed <= 0x289) return 0;
        if (notif != nullptr) {
            Fail(9, 0x140c1fc40);  // "simple original root callback600 cleanup"
            return -1;
        }
        sub_140305160(Msg(0x140c1fc70));  // "...: PASS ..."
        Phase() += 1;
        return 1;
    }
    default:
        return 1;
    }
}

// 0x140308ac0: lambda(bool) invoker: *captured[0] = 1, *captured[1] = arg.
u8* Inv_SetFlagAndValue(u8** cap, const u8* arg) {
    u8 v = *arg;
    *cap[0] = 1;
    u8* r = cap[1];
    *r = v;
    return r;
}

// 0x140308ad0: lambda invoker: App byte +0x10ea6.
u32 Inv_AppByte10ea6(char** cap) { return F(u8, *cap, 0x10ea6); }

// 0x140308ae0: lambda invoker: (*captured)->vtable slot 9 (App, void).
void Inv_AppSlot9(void** cap) {
    void* obj = *cap;
    GB_VCALL(void(void*), obj, 0x48)(obj);
}

namespace {
// libstdc++ _Function_handler::_M_manager for a locally stored lambda of
// `copy_bytes` bytes (0 = empty lambda: clone is a no-op).
inline bool StdMgr(void** dest, void* src, i32 op, const void* tinfo, int copy_bytes) {
    if (op == 0) {
        *dest = const_cast<void*>(tinfo);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2 && copy_bytes != 0) {
        std::memcpy(dest, src, static_cast<std::size_t>(copy_bytes));
    }
    return false;
}
}  // namespace

// main()::{lambda()#5}
bool Mgr_Main_L5(void** d, void* s, i32 op) {
    if (op == 0) {
        *d = GB_GP(void, 0x140c23318);
        return false;
    }
    if (op == 1) *d = s;
    return false;
}
// App::VerifyGemRender(std::string const&)::{lambda(bool)#1}
bool Mgr_VerifyGemRender_L1(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c23368), 8); }
// main()::{lambda(bool)#1} (16-byte capture)
bool Mgr_Main_LB1(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c23358), 16); }
// main()::{lambda()#3}
bool Mgr_Main_L3(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c23338), 8); }
// main()::{lambda()#4}
bool Mgr_Main_L4(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c23328), 8); }
// main()::{lambda()#6}
bool Mgr_Main_L6(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c23308), 8); }
// main()::{lambda()#7}
bool Mgr_Main_L7(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c232f8), 8); }
// main()::{lambda()#8}
bool Mgr_Main_L8(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c232e8), 8); }
// main()::{lambda()#9}
bool Mgr_Main_L9(void** d, void* s, i32 op) { return StdMgr(d, s, op, GB_GP(void, 0x140c232d8), 8); }

namespace {
// One hex digit; returns -1 when not [0-9a-fA-F].
inline int HexNibble(u8 c) {
    if (static_cast<u8>(c - 0x30) <= 9) return static_cast<signed char>(c - 0x30);
    if (static_cast<u8>(c - 0x61) <= 5) return static_cast<signed char>(c - 0x57);
    if (static_cast<u8>(c - 0x41) <= 5) return static_cast<signed char>(c - 0x37);
    return -1;
}
}  // namespace

// 0x140308d20: "xx:xx:xx:xx:xx:xx" -> 6 bytes; valid when every pair is hex,
// separated by ':', the byte sum is neither 0 nor 6*0xff, the first byte is
// even, and not (sum == 2 && first == 2).
bool ValidHexColonBytes6(const char* s) {
    u8 out[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    u32 sum = 0;
    const char* last = s + 15;
    u8* w = out;
    for (;;) {
        int hi = HexNibble(static_cast<u8>(s[0]));
        if (hi < 0) return false;
        int lo = HexNibble(static_cast<u8>(s[1]));
        if (lo < 0) return false;
        if (s == last) {
            u32 total = static_cast<u8>((hi << 4) | lo) + sum;
            if (!(total != 0 && total != 0x5fa)) return false;
            u8 first = out[0];
            if ((first & 1) != 0) return false;
            return total != 2 || first != 2;
        }
        s += 3;
        if (s[-1] != ':') return false;
        u8 b = static_cast<u8>((hi << 4) | lo);
        *w++ = b;
        sum += b;
    }
}

}  // namespace gt::ui

GB_HOOK(0x140306980, gt::ui::GetEnvString)
GB_HOOK(0x1403069d0, gt::ui::AppNotByte1e4)
GB_HOOK(0x140306a40, gt::ui::CreateNotification)
GB_HOOK(0x1403075f0, gt::ui::NotificationSelfTest)
GB_HOOK(0x140308ac0, gt::ui::Inv_SetFlagAndValue)
GB_HOOK(0x140308ad0, gt::ui::Inv_AppByte10ea6)
GB_HOOK(0x140308ae0, gt::ui::Inv_AppSlot9)
GB_HOOK(0x140308af0, gt::ui::Mgr_Main_L5)
GB_HOOK(0x140308b20, gt::ui::Mgr_VerifyGemRender_L1)
GB_HOOK(0x140308b60, gt::ui::Mgr_Main_LB1)
GB_HOOK(0x140308ba0, gt::ui::Mgr_Main_L3)
GB_HOOK(0x140308be0, gt::ui::Mgr_Main_L4)
GB_HOOK(0x140308c20, gt::ui::Mgr_Main_L6)
GB_HOOK(0x140308c60, gt::ui::Mgr_Main_L7)
GB_HOOK(0x140308ca0, gt::ui::Mgr_Main_L8)
GB_HOOK(0x140308ce0, gt::ui::Mgr_Main_L9)
GB_HOOK(0x140308d20, gt::ui::ValidHexColonBytes6)
