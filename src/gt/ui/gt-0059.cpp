// Batch gt-0059 (work/batches.json index 58): gt-app functions
// 0x1400fdec0..0x1401060cf (About page / options menu / chat helpers).
// Translated from the original disassembly (rebuild-asm/text/chunks/1400fb8b0.asm,
// out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// Proton Variant (0x48 bytes): type +0, m_pVoid +8, m_var +0x10, std::string
// +0x20, onChanged signal pointer +0x40 (signal object, slot list at +8).
// Variant types used here: 1 float, 5 uint32, 6 entity.
// VariantDB lives at +0xc8 (200) of the menu objects; sub_1405cfad0 is
// VariantDB::GetVar(name) (creates), sub_1405cf650 GetVarIfExists.
// Entities are 0xf8 bytes (ctor sub_1405ea620, dtor sub_1405f0550), name
// std::string at +0x28, VariantDB at +0x78, component list at +0x40..
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

#define F(T, P, OFF) GB_FIELD(T, P, OFF)

struct RawString {  // std::__cxx11::string
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

using Fn1 = void (*)(void*);
using FnMgr = void (*)(void*, void*, int);

struct VariantRaw {  // proton Variant
    i32 type;          // +0x00
    u8 unknown_4[4];
    void* pvoid;       // +0x08
    u8 data[16];       // +0x10
    RawString str;     // +0x20
    void* sig;         // +0x40
};
static_assert(offsetof(VariantRaw, pvoid) == 0x08);
static_assert(offsetof(VariantRaw, data) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

struct Vec2 {
    float x, y;
};
static_assert(sizeof(Vec2) == 8);

}  // namespace

extern "C" {
// runtime
void* sub_140af2030(u64 size);                                   // operator new
void sub_140af1ff0(void* p, u64 size);                           // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
char* sub_140ad2550(void* str, u64* cap, u64 old);               // string::_M_create
void sub_140ad1160(void* str, const char* s);                    // string::assign(const char*)
void sub_140ad2440(void* dst, const void* src);                  // string::_M_assign
RawString* sub_140ad2390(void* str, const char* s, u64 n);       // string::_M_append
RawString* sub_140acf670(void* str, u64 pos, u64 n1, const char* s, u64 n2);  // _M_replace
[[noreturn]] void sub_140b99a30(const char* what);               // __throw_length_error
[[noreturn]] void sub_140b99940(const char* what);               // __throw_logic_error
void sub_140075c40(void* str, const char* s, void* alloc);       // string(const char*, alloc)
void sub_1400883a0(void* str, const char* s, u64 n);             // string _M_construct(s, n)
void sub_140001770(void* str, u32 v);                            // std::to_string(unsigned)
// app / engine
char* sub_140008d50();                                           // GetApp()
void sub_1400111d0(void* app);                                   // App::App()
void sub_140088ca0(void* slots, void* variant);                  // Variant onChanged(variant)
bool sub_1402ad130(void* p);
u32 sub_1400eeb70();                                             // tick count (ms)
u64 sub_1405d2f40(void* audio, float x, float y, u32 flag);
u64 sub_1405d2c10(void* audio, float x, float y, u32 flag);
u64 sub_1405d0660(void* db, void* filename, u32 flags);           // VariantDB::Save (bool in al)
u64 sub_1405c0d60(const char* fmt, ...);                         // LogMsg
void* sub_1405cf650(void* db, void* name);                       // VariantDB::GetVarIfExists
char* sub_1405cfad0(void* db, void* name);                       // VariantDB::GetVar
void sub_1405fb170(void* str);
char* sub_1405e98f0(void* entity, void* name);                   // GetComponentByName
void sub_1405f5300(void* entity, Vec2* v);
u64 sub_1400f9e70(void* entity);
void sub_1400f98c0(void* self, void* entity);
void sub_1405ea620(void* entity, void* name);                    // Entity::Entity(name)
void sub_1405f0550(void* entity);                                // Entity::~Entity
void sub_14007d7e0(void* unique_ptr_slot);                       // ~unique_ptr<Entity>
void sub_1400f8850(void* vec);                                   // ~vector<pair<string,string>>
void sub_1400f64f0();                                            // std::function invoker
u64* sub_1404683d0(u64* out, void* parent, void* s1, void* s2, void* items, void* name,
                   void* fn);
void sub_1400fdec0(void* self, RawString* key);
// destructor helpers
void sub_1400fa230();
void sub_140101db0(void* self);
void sub_140006e40(void* p);
void sub_140001a90(void* counted);                               // _Sp_counted_base::_M_release
void sub_1405d7700(void* db);                                    // ~VariantDB
void sub_1405c1c30(float fps);
void sub_1405f30f0(void* entity, RawString* text);
void* sub_14030d300();
long lroundf(float);                                             // CRT import
char* sub_1405e9310(void* parent, void* name);                   // GetEntityByName
char* sub_1405f0c40(void* parent, const char* name, u64 len, void* file, float x, u32 a6,
                    u32 a7);
void sub_1405f2f00(void* entity);
void sub_1405fa930(Vec2* out, void* entity);                     // GetSize2D
void sub_1405faaa0(Vec2* out, void* entity);                     // GetPos2D
void sub_1405f5e80(void* entity, Vec2* v);
void sub_1405fac10(Vec2* out, void* entity);
void sub_1405f3c80(void* entity, Vec2* a, Vec2* b, i32 ms, i32 a5, i32 a6);
u64 sub_1405fab70(void* entity, Vec2* v);
char* sub_14062d8d0(u32 id, void* p);
u32 sub_1405f3040(void* entity);
void sub_1405c0e40(Vec2* out, Vec2* in, u32 v);
char* sub_1405f6de0(void* parent, float* rect, u32 a3);
void sub_1400f8280(void* entity, const char* file, u32 a3);
u64 sub_1405e9a20(void* parent, void* child);
char* sub_1405f7ba0(void* parent, RawString* name, float a3, float a4, const char* p, u64 n);
void sub_1405f2600(void* entity, u32 a2, float a3);
void sub_1405f29c0(void* entity, i32 a2);
char* sub_1405cff00(void* db, void* name);                       // FunctionDB GetFunction
void sub_14010ae60();
void sub_1400ab140(void* src_fn, void* dst_fn);                  // boost::function assign
void sub_140088600(void* vec, void* variant);                    // tracked vector push_back
void sub_140088570(void* variant);                               // ~tracked variant
void sub_14008b3b0(void* conn, void* signal, void* slot);        // signal.connect(slot)
void sub_1400040b0(void* slot);                                  // ~slot
void sub_140078310(void* vec);                                   // ~vector<tracked variant>
u8 sub_1405f62e0(void* entity);
void sub_1405ff2f0(void* entity, u32 v);
u8 sub_140102950(void* self);
u64 sub_140102200(void* ent, float pad, float scale, u32 id, u32 a5);
void sub_14010ba20();
int _getpid(void);                                              // CRT import
void sub_140001520(void* out, i32 v);                            // std::to_string(int)
void sub_14030a8b0(void* out);                                   // save directory
void sub_140077ea0(void* out, void* a, void* b);                 // operator+(string, string)
void sub_1405d0ce0(void* db, void* file);                        // VariantDB::Load
u8 sub_140621c50();
void sub_140326730(void* out, void* text);                       // parse hotkeys
void sub_140322160(void* out);                                   // default hotkeys
char* sub_1405cf700(void* db, void* key, void* variant);         // GetVarWithDefault
void sub_140001b10(void* slot, void* p);
void sub_140627e00(void* variant, void* str);                    // Variant::Set(string)
void sub_1401008c0(void* self, void* var);
u32 sub_1402e5240(void* db);
char* sub_1405f7060(void* parent, float x, float y, float w, RawString* file, RawString* right,
                    RawString* mid, RawString* left);                // create slider
void sub_1405e9b50(void* a, void* b);
void sub_1405eb320(void* component);                             // EntityComponent::EntityComponent
char* sub_14062d9c0(void* p);
char* sub_1405f63c0(void* parent, const char* name, u64 len, float x, float y, RawString* text);
void sub_1405f2fa0(void* entity);
char* sub_140623680(void* variant);                              // Variant::GetSigOnChanged
void sub_14010e220(void* src_fn, void* dst_fn);                  // boost::function assign
void sub_14010eac0(void* conn, void* signal, void* slot);        // signal.connect(slot)
void sub_140001ae0(void* pi);                                    // sp_counted_base::weak_release
void sub_1400f9330(void* slot);                                  // ~slot
void sub_1405ed160(void* component);                             // EntityComponent::~EntityComponent
void sub_14010c140();
char* sub_1405f0f30(const char* name, u64 len, void* file);      // create menu entity
void sub_140ae6730(void* node, void* list);                      // _List_node_base::_M_hook
char* sub_1405e92c0(void* entity, void* component);              // Entity::AddComponent
void sub_1406160c0();
void sub_14060f480();
void sub_1403a51a0();
void sub_14060f300();
void sub_1406065a0();
u8 sub_1400041d0(void* app);
u8 sub_140076850(void* str, const char* s);                      // string == cstr
void sub_14008aa10(void* unique_ptr_slot, void* p);              // unique_ptr<Entity>::reset
void sub_14010c180();
void sub_140622750(void* variant);                               // Variant::~Variant
void sub_14032c4b0();
void sub_140103f10(void* self, void* entity);
void sub_1405f1340(void* entity);
u64 sub_1405ed760(void* entity, u8 a2);
i32 sub_1405bf190();
void sub_1405f3ae0(void* entity, u8 a2, u32 a3, u32 a4, i32 a5);
void sub_1404616a0(void* p);
void sub_140616650(void* url);
float* sub_140001db0(void* variant);
void sub_140328ec0(void* self, float v);
void sub_1405ec030(void* entity, void* fn, void* vlist, void* var);
void sub_140328170(void* self);
}

namespace {

// Inlined ~std::string (normal path).
inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Landing pad of a local std::string: _M_dispose on unwind.
struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// std::string(lit) for a literal of known length n (inlined construct).
inline void InitLit(RawString* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    if (n > 15) {
        u64 c = n;
        s->ptr = sub_140ad2550(s, &c, 0);
        s->cap = c;
        std::memcpy(s->ptr, lit, n);
        s->ptr[c] = 0;
        s->len = c;
        return;
    }
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->len = n;
}

// std::string(src, n) where src is the buffer of another std::string: copies
// n + 1 bytes (including the source terminator), as the inlined copy does.
inline void CopyN(RawString* s, const char* src, u64 n) {
    s->ptr = s->buf;
    u64 c = n;
    if (n > 15) {
        s->ptr = sub_140ad2550(s, &c, 0);
        s->cap = c;
    }
    if (c == 0) {
        s->ptr[0] = src[0];
    } else if (c + 1 != 0) {
        std::memcpy(s->ptr, src, c + 1);
    } else {
        s->len = ~0ull;
        return;
    }
    s->len = c;
}

// string(std::move(*src)) into an unconstructed local: the inlined move
// constructor of a std::string returned by reference.
inline void MoveConstruct(RawString* d, RawString* src) {
    d->ptr = d->buf;
    if (src->ptr == src->buf) {
        u32 n = static_cast<u32>(static_cast<u8>(src->len + 1) & 0x3f);
        for (u32 i = 0; i < n; ++i) d->buf[i] = src->buf[i];
    } else {
        d->ptr = src->ptr;
        d->cap = src->cap;
    }
    d->len = src->len;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// libstdc++ basic_string::operator=(basic_string&&) with a dying source.
inline void MoveAssign(RawString* d, RawString* s) {
    if (s->ptr != s->buf) {
        char* old = d->ptr;
        u64 old_cap = d->cap;
        bool d_local = old == d->buf;
        d->len = s->len;
        d->ptr = s->ptr;
        d->cap = s->cap;
        if (!d_local && old != nullptr) {
            s->ptr = old;
            s->cap = old_cap;
        } else {
            s->ptr = s->buf;
        }
    } else {
        u64 n = s->len;
        if (n != 0) {
            if (n == 1)
                d->ptr[0] = s->buf[0];
            else
                std::memcpy(d->ptr, s->buf, n);
            n = s->len;
        }
        d->ptr[n] = 0;
        d->len = n;
    }
    s->ptr[0] = 0;
}

// Variant onChanged
inline void VarChanged(char* var) {
    char* sig = F(char*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
}

// Variant::GetEntity() (inlined): unused -> entity(null) + onChanged.
inline char* VarGetEntity(char* var) {
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 6;
        F(void*, var, 8) = nullptr;
        char* sig = F(char*, var, 0x40);
        if (sig == nullptr) return nullptr;
        sub_140088ca0(F(void*, sig, 8), var);
    }
    return F(char*, var, 8);
}

// Variant::GetUINT32() (inlined)
inline u32 VarGetU32(char* var) {
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 5;
        F(u32, var, 0x10) = 0;
        VarChanged(var);
    }
    return F(u32, var, 0x10);
}

// Variant::GetFloat() (inlined)
inline float VarGetFloat(char* var) {
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 1;
        F(float, var, 0x10) = 0.0f;
        VarChanged(var);
    }
    return F(float, var, 0x10);
}

inline void VarSetU32(char* var, u32 v) {
    F(i32, var, 0) = 5;
    F(u32, var, 0x10) = v;
    VarChanged(var);
}

inline void VarSetFloat(char* var, float v) {
    F(i32, var, 0) = 1;
    F(float, var, 0x10) = v;
    VarChanged(var);
}

// std::string(const char*) inlined (null -> logic_error).
inline void InitCStr(RawString* s, const char* p) {
    s->ptr = s->buf;
    if (p == nullptr) sub_140b99940(GB_GP(const char, 0x140bd5c40));
    u64 n = std::strlen(p);
    u64 c = n;
    if (n > 15) {
        s->ptr = sub_140ad2550(s, &c, 0);
        s->cap = c;
        std::memcpy(s->ptr, p, n);
    } else if (n == 1) {
        s->buf[0] = p[0];
    } else if (n != 0) {
        std::memcpy(s->buf, p, n);
    }
    s->ptr[c] = 0;
    s->len = c;
}

// boost::function destroy (vtable word at fn[0], functor at fn+8).
inline void BoostFnDestroy(u64* fn) {
    u64 vt = fn[0];
    if (vt != 0 && (vt & 1) == 0) {
        FnMgr m = *reinterpret_cast<FnMgr*>(vt & ~1ull);
        if (m != nullptr) m(fn + 1, fn + 1, 2);
    }
}

// sp_counted_base destroy dispatch (slot 3 unless default 0x1400014a0, then slot 1).
inline void SpDestroy(char* pi) {
    char* vt = F(char*, pi, 0);
    void* d = F(void*, vt, 0x18);
    if (d == GB_GP(void, 0x1400014a0))
        F(Fn1, vt, 8)(pi);
    else
        reinterpret_cast<Fn1>(d)(pi);
}

// GetApp() inlined: the App singleton through its .refptr slot.
inline char* AppInline() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        struct Del {
            char* p;
            bool armed = true;
            ~Del() {
                if (armed) sub_140af1ff0(p, 0x115f0);
            }
        } g{app};
        sub_1400111d0(app);
        g.armed = false;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// The "a dialog is in front" test inlined in several About handlers.
inline bool AppDialogBlocks(char* app) {
    if (F(void*, app, 0xd348) != nullptr && F(u8, app, 0xd38a) == 0) return true;
    if (F(void*, app, 0xd428) != nullptr && F(u8, app, 0xd47b) == 0) return true;
    if (F(void*, app, 0xd650) != nullptr && F(u8, app, 0xda5e) == 0) return true;
    return sub_1402ad130(app + 0xbb38);
}

struct PairStr {  // std::pair<std::string, std::string>
    RawString first;
    RawString second;
};
static_assert(sizeof(PairStr) == 0x40);

struct StdFunction {  // std::function<...>: _Any_data, manager, invoker
    void* data[2];
    void (*manager)(void*, void*, int);
    void* invoker;
};
static_assert(sizeof(StdFunction) == 0x20);

}  // namespace

namespace gt::ui {

// ---------------------------------------------------------------------------
// 0x1400fecc0 / 0x1400fed50: audio call at a screen position (vec2 at p),
// muted flag = !App+0x1e4.
u64 PlayAtPosA(const Vec2* p) {
    char* app = AppInline();
    u32 flag = static_cast<u8>(F(u8, app, 0x1e4) ^ 1);
    return sub_1405d2f40(GB_G(void*, 0x140d04a50), p->x, p->y, flag);
}

u64 PlayAtPosB(const Vec2* p) {
    char* app = AppInline();
    u32 flag = static_cast<u8>(F(u8, app, 0x1e4) ^ 1);
    return sub_1405d2c10(GB_G(void*, 0x140d04a50), p->x, p->y, flag);
}

// ---------------------------------------------------------------------------
// 0x140101db0: save the options VariantDB (+0xc8) to the file named at +0x128.
u64 SaveLocalOptions(char* self) {
    u64 ok = sub_1405d0660(self + 0xc8, self + 0x128, 0);
    if (static_cast<u8>(ok) == 0) return sub_1405c0d60(GB_GP(const char, 0x140bd5ca8));  // "Could not save local Options settings"
    return ok;
}

// ---------------------------------------------------------------------------
// 0x140102950: options "window_fullscreen" exists, is uint32 and non-zero.
bool IsWindowFullscreenSet(char* self) {
    RawString name;
    InitLit(&name, "window_fullscreen", 17);
    char* v = static_cast<char*>(sub_1405cf650(self + 0xc8, &name));
    DisposeInline(&name);
    if (v == nullptr || F(i32, v, 0) != 5) return false;
    return F(i32, v, 0x10) != 0;
}

// ---------------------------------------------------------------------------
// 0x140102c10: refresh the menu entities (+0x168, +0x178, +0x180, the vector
// of {entity, id} at +0xb0, +0x170, +0x500).
u64 RefreshMenuEntities(char* self) {
    sub_1400f9e70(F(void*, self, 0x168));
    sub_1400f9e70(F(void*, self, 0x178));
    sub_1400f9e70(F(void*, self, 0x180));
    char** it = F(char**, self, 0xb0);
    char** end = F(char**, self, 0xb8);
    while (end != it) {
        void* e = *it;
        it += 2;
        sub_1400f9e70(e);
    }
    sub_1400f9e70(F(void*, self, 0x170));
    return sub_1400f9e70(F(void*, self, 0x500));
}

// ---------------------------------------------------------------------------
// 0x140102c90: set the scroll position (progress clamped to [0,1]) of the
// current page's "Scroll" component.
void SetPageScroll(char* self, float progress) {
    char* ent;
    if (F(void*, self, 0x500) != nullptr)
        ent = F(char*, self, 0x508);
    else if (F(void*, self, 0x178) != nullptr)
        ent = F(char*, self, 0x1b0);
    else
        ent = F(char*, self, 0x188);
    if (ent == nullptr || F(void*, self, 0x168) == nullptr) return;
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "Scroll", 7);
    name.len = 6;
    char* comp;
    {
        StrGuard g{&name};
        comp = sub_1405e98f0(ent, &name);
        g.armed = false;
    }
    DisposeInline(&name);
    float v = 1.0f;
    F(u64, comp, 0xe8) = 0;
    F(u8, comp, 0x150) = 1;
    if (1.0f > progress) v = progress > 0.0f ? progress : 0.0f;
    Vec2 p{0.0f, v};
    sub_1405f5300(ent, &p);
}

// ---------------------------------------------------------------------------
// 0x140102dd0: sub_1405fb170(std::string(s, n)).
void CallWithString(const char* s, u64 n) {
    RawString str;
    CopyN(&str, s, n);
    StrGuard g{&str};
    sub_1405fb170(&str);
    g.armed = false;
    DisposeInline(&str);
}

// ---------------------------------------------------------------------------
// 0x1401006c0: the entity of VariantList[1] -> store a copy of its name at
// +0x588 and set +0x585.
void StoreClickedEntityName(char* self, char* vlist) {
    char* ent = VarGetEntity(vlist + 0x48);
    RawString tmp;
    CopyN(&tmp, F(char*, ent, 0x28), F(u64, ent, 0x30));
    MoveAssign(reinterpret_cast<RawString*>(self + 0x588), &tmp);
    DisposeInline(&tmp);
    F(u8, self, 0x585) = 1;
}

// ---------------------------------------------------------------------------
// 0x1401008c0: clamp the "target fps" uint32 Variant to [30, 240]; when the
// value was already in range apply it and update the label at +0x540.
void OnTargetFpsChanged(char* self, char* var) {
    u32 v = VarGetU32(var);
    u32 c = v <= 240u ? v : 240u;
    if (c < 30u) c = 30u;
    if (c != VarGetU32(var)) {
        VarSetU32(var, c);
        return;
    }
    sub_140008d50();
    sub_1405c1c30(static_cast<float>(static_cast<i32>(c)));
    if (F(void*, self, 0x168) == nullptr || F(void*, self, 0x540) == nullptr) return;
    RawString num;
    sub_140001770(&num, c);
    StrGuard gnum{&num};
    RawString* r = sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140bd5c00), 12);  // "Target FPS: "
    RawString text;
    MoveConstruct(&text, r);
    {
        StrGuard gt{&text};
        sub_1405f30f0(F(void*, self, 0x540), &text);
        gt.armed = false;
    }
    DisposeInline(&text);
    gnum.armed = false;
    DisposeInline(&num);
}

// ---------------------------------------------------------------------------
// 0x140101df0: returns the stored "parentalpass" Variant string decoded
// with s[i] += 0x9c - i.
RawString* GetParentalPass(RawString* out, char* self) {
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "parentalpass", 13);
    name.len = 12;
    char* v;
    {
        StrGuard g{&name};
        v = sub_1405cfad0(self + 0xc8, &name);
        g.armed = false;
    }
    const char* src = F(char*, v, 0x20);
    u64 n = F(u64, v, 0x28);
    CopyN(out, src, n);
    DisposeInline(&name);
    u64 len = out->len;
    if (len != 0) {
        u32 cnt = static_cast<u32>(len);
        char* p = out->ptr;
        for (u32 i = 0; i < cnt; ++i) p[i] = static_cast<char>(static_cast<u8>(p[i]) + static_cast<u8>(0x9c - i));
    }
    return out;
}

// ---------------------------------------------------------------------------
// 0x1400fe8b0: options menu destructor.
void OptionsMenuDtor(char* self) {
    sub_1400fa230();
    if (F(void*, self, 0x130) != nullptr) {
        sub_140101db0(self);
        if (F(u8, self, 0x581) != 0) ::remove(F(const char*, self, 0x128));
    }
    sub_140006e40(self + 0x5e8);
    char* cnt = F(char*, self, 0x5f0);
    if (cnt != nullptr) {
        if (__atomic_sub_fetch(reinterpret_cast<i32*>(cnt + 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            char* vt = F(char*, cnt, 0);
            void* destroy = F(void*, vt, 0x18);
            if (destroy == GB_GP(void, 0x1400014a0))
                F(Fn1, vt, 8)(cnt);
            else
                reinterpret_cast<void (*)(void*)>(destroy)(cnt);
        }
    }
    DisposeInline(reinterpret_cast<RawString*>(self + 0x5b8));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x588));
    if (F(char*, self, 0x548) != nullptr)
        sub_140af1ff0(F(char*, self, 0x548), static_cast<u64>(F(char*, self, 0x558) - F(char*, self, 0x548)));
    char* e = F(char*, self, 0x500);
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
    if (F(u8, self, 0x328) != 0) {
        DisposeInline(reinterpret_cast<RawString*>(self + 0x4d8));
        if (F(u8, self, 0x4b8) != 0 && F(char*, self, 0x4c0) != nullptr)
            sub_140af1ff0(F(char*, self, 0x4c0),
                          static_cast<u64>(F(char*, self, 0x4d0) - F(char*, self, 0x4c0)));
        for (char* v = self + 0x480; v != self + 0x318; v -= 0x18) {
            char* b = F(char*, v, 0);
            if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, v, 0x10) - b));
        }
    }
    for (char* v = self + 0x328; v != self + 0x1c0;) {
        v -= 0x18;
        char* b = F(char*, v, 0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, v, 0x10) - b));
    }
    static constexpr int kEnts[4] = {0x180, 0x178, 0x170, 0x168};
    for (int off : kEnts) {
        char* x = F(char*, self, off);
        if (x != nullptr) {
            sub_1405f0550(x);
            sub_140af1ff0(x, 0xf8);
        }
    }
    DisposeInline(reinterpret_cast<RawString*>(self + 0x148));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x128));
    sub_1405d7700(self + 0xc8);
    char** end = F(char**, self, 0xb8);
    char** it = F(char**, self, 0xb0);
    if (it != end) {
        do {
            char* x = *it;
            it += 2;
            if (x != nullptr) {
                sub_1405f0550(x);
                sub_140af1ff0(x, 0xf8);
            }
        } while (end != it);
        it = F(char**, self, 0xb0);
    }
    if (it != nullptr)
        sub_140af1ff0(it, static_cast<u64>(F(char*, self, 0xc0) - reinterpret_cast<char*>(it)));
    static constexpr int kFns[5] = {0x90, 0x70, 0x50, 0x30, 0x10};
    for (int off : kFns) {
        auto mgr = F(FnMgr, self, off + 0x10);
        if (mgr != nullptr) mgr(self + off, self + off, 3);
    }
    if (F(void*, self, 8) != nullptr) sub_140001a90(F(void*, self, 8));
}

// ---------------------------------------------------------------------------
// 0x1400fdec0: About page button handler: maps the clicked button name to
// its link entry and opens the "PopUpMenu" URL confirmation.
//   seth/hommel/privacy/terms/eula/forums/twitter/facebook -> entry tables
//   at 0x140bd5a00..0x140bd5ae0 (+0x10 title, +0x18 text).
void AboutOnButton(char* self, RawString* key) {
    if (F(void*, self, 0x28) == nullptr) return;
    char* app = sub_140008d50();
    if (AppDialogBlocks(app)) return;
    if (F(u8, self, 0x70) != 0) return;
    u64 n = key->len;
    if (n == 0) return;
    const char* k = key->ptr;
    char* entry = nullptr;
    if (n == 4) {
        if (std::memcmp(k, "seth", 4) == 0) entry = GB_GP(char, 0x140bd5a00);
        if (std::memcmp(k, "eula", 4) == 0) entry = GB_GP(char, 0x140bd5a80);
    } else if (n == 6) {
        if (std::memcmp(k, "hommel", 6) == 0) entry = GB_GP(char, 0x140bd5a20);
        if (std::memcmp(k, "forums", 6) == 0) entry = GB_GP(char, 0x140bd5aa0);
    } else if (n == 7) {
        if (std::memcmp(k, "privacy", 7) == 0) entry = GB_GP(char, 0x140bd5a40);
        if (std::memcmp(k, "twitter", 7) == 0) entry = GB_GP(char, 0x140bd5ac0);
    } else if (n == 5) {
        if (std::memcmp(k, "terms", 5) != 0) return;
        entry = GB_GP(char, 0x140bd5a60);
    } else if (n == 8) {
        if (memcmp(k, GB_GP(const char, 0x140bd4511), 8) != 0) return;  // "facebook"
        entry = GB_GP(char, 0x140bd5ae0);
    }
    if (entry == nullptr) return;

    sub_1400f98c0(self, F(void*, self, 0x28));

    // push the current popup (unique_ptr moved out of +0x30) with the id at
    // +0x68 onto the vector<{Entity*, int}> at +0x10.
    char* popup = F(char*, self, 0x30);
    if (popup != nullptr) {
        i32 id = F(i32, self, 0x68);
        char* fin = F(char*, self, 0x18);
        F(char*, self, 0x30) = nullptr;
        char* cap = F(char*, self, 0x20);
        if (fin != cap) {
            F(char*, fin, 0) = popup;
            F(i32, fin, 8) = id;
            F(char*, self, 0x18) = fin + 0x10;
        } else {
            struct Up {
                char* p;
                bool armed = true;
                ~Up() {
                    if (armed) sub_14007d7e0(&p);
                }
            } up{popup};
            char* old = F(char*, self, 0x10);
            u64 bytes = static_cast<u64>(fin - old);
            u64 size = static_cast<u64>(static_cast<std::int64_t>(bytes) >> 4);
            if (size == 0x7ffffffffffffffull)
                sub_140b99a30(GB_GP(const char, 0x140bd501d));  // "vector::_M_realloc_append"
            u64 grow = size != 0 ? size : 1;
            u64 ncap = size + grow;
            if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
            ncap <<= 4;
            char* nb = static_cast<char*>(sub_140af2030(ncap));
            up.armed = false;
            F(char*, nb + bytes, 0) = popup;
            F(i32, nb + bytes, 8) = id;
            char* d = nb;
            if (fin != old) {
                char* s = old;
                char* stop = nb + (fin - old);
                do {
                    F(char*, d, 0) = F(char*, s, 0);
                    d += 0x10;
                    s += 0x10;
                    F(i32, d, -8) = F(i32, s, -8);
                } while (d != stop);
            }
            char* nfin = d + 0x10;
            if (old != nullptr) sub_140af1ff0(old, static_cast<u64>(cap - old));
            F(char*, self, 0x10) = nb;
            F(char*, self, 0x18) = nfin;
            F(char*, self, 0x20) = nb + ncap;
        }
    }

    sub_140ad1160(self + 0x78, F(const char*, entry, 0x10));
    F(u8, self, 0x72) = 0;

    {
        char* obj = static_cast<char*>(sub_140af2030(0xf8));
        struct ObjDel {
            char* p;
            bool armed = true;
            ~ObjDel() {
                if (armed) sub_140af1ff0(p, 0xf8);
            }
        } od{obj};
        RawString nm;
        u8 alloc;
        sub_140075c40(&nm, GB_GP(const char, 0x140bd5037), &alloc);  // "PopUpMenu"
        StrGuard gnm{&nm};
        sub_1405ea620(obj, &nm);
        od.armed = false;
        char* old = F(char*, self, 0x30);
        F(char*, self, 0x30) = obj;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
        gnm.armed = false;
        sub_140acf650(&nm);
    }

    StdFunction fn;
    fn.data[1] = nullptr;
    fn.data[0] = self;
    fn.manager = reinterpret_cast<void (*)(void*, void*, int)>(GB_G(void*, 0x140bd5bb8));
    fn.invoker = reinterpret_cast<void*>(&sub_1400f64f0);
    struct FnGuard {
        StdFunction* f;
        bool armed = true;
        ~FnGuard() {
            if (armed && f->manager != nullptr) f->manager(f, f, 3);
        }
    } gfn{&fn};

    RawString ename;
    ename.ptr = ename.buf;
    {
        char* ent = F(char*, self, 0x28);
        sub_1400883a0(&ename, F(const char*, ent, 0x28), F(u64, ent, 0x30));
    }
    StrGuard gename{&ename};

    // initializer_list<pair<string,string>>{{"cancel","`wCancel"},{"url","`wLaunch"}}
    PairStr init[2];
    struct InitGuard {
        PairStr* p;
        int built = 0;  // number of strings constructed
        bool armed = true;
        ~InitGuard() {
            if (!armed) return;
            for (int i = built - 1; i >= 0; --i) {
                RawString* s = (i & 1) ? &p[i >> 1].second : &p[i >> 1].first;
                sub_140acf650(s);
            }
        }
    } ginit{init};
    u8 a6d;
    sub_140075c40(&init[0].first, GB_GP(const char, 0x140bd44e2), &a6d);  // "cancel"
    ginit.built = 1;
    sub_140075c40(&init[0].second, GB_GP(const char, 0x140bd5041), &a6d);  // "`wCancel"
    ginit.built = 2;
    sub_140075c40(&init[1].first, GB_GP(const char, 0x140bd44e9), &a6d);  // "url"
    ginit.built = 3;
    sub_140075c40(&init[1].second, GB_GP(const char, 0x140bd504a), &a6d);  // "`wLaunch"
    ginit.built = 4;

    // vector<pair<string,string>> items(init)
    struct {
        PairStr* begin;
        PairStr* end;
        PairStr* cap;
    } items;
    PairStr* store = static_cast<PairStr*>(sub_140af2030(0x80));
    {
        struct CopyGuard {
            PairStr* store;
            PairStr* cur;
            bool second_done = false;
            bool armed = true;
            ~CopyGuard() {
                if (!armed) return;
                if (second_done) sub_140acf650(&cur->first);
                for (PairStr* q = store; q != cur; ++q) {
                    sub_140acf650(&q->second);
                    sub_140acf650(&q->first);
                }
                sub_140af1ff0(store, 0x80);
            }
        } gcopy{store, store};
        PairStr* d = store;
        PairStr* s = init;
        do {
            gcopy.cur = d;
            gcopy.second_done = false;
            d->first.ptr = d->first.buf;
            sub_1400883a0(&d->first, s->first.ptr, s->first.len);
            gcopy.second_done = true;
            d->second.ptr = d->second.buf;
            sub_1400883a0(&d->second, s->second.ptr, s->second.len);
            ++d;
            ++s;
        } while (d != store + 2);
        gcopy.armed = false;
    }
    PairStr* store_end = store + 2;
    items.begin = store;
    items.end = store_end;
    items.cap = store_end;
    struct ItemsGuard {
        void* v;
        bool armed = true;
        ~ItemsGuard() {
            if (armed) sub_1400f8850(v);
        }
    } gitems{&items};

    RawString title, text;
    u8 a6e, a6f;
    sub_140075c40(&title, F(const char*, entry, 0x10), &a6e);
    StrGuard gtitle{&title};
    sub_140075c40(&text, F(const char*, entry, 0x18), &a6f);
    StrGuard gtext{&text};
    u64 res[3];
    sub_1404683d0(res, F(void*, self, 0x30), &text, &title, &items, &ename, &fn);
    gtext.armed = false;
    sub_140acf650(&text);
    gtitle.armed = false;
    sub_140acf650(&title);
    gitems.armed = false;
    for (PairStr* q = store; q != store_end; ++q) {
        DisposeInline(&q->second);
        DisposeInline(&q->first);
    }
    sub_140af1ff0(store, 0x80);
    ginit.armed = false;
    for (int i = 1; i >= 0; --i) {
        DisposeInline(&init[i].second);
        DisposeInline(&init[i].first);
    }
    gename.armed = false;
    sub_140acf650(&ename);
    gfn.armed = false;
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    F(u64, self, 0x50) = res[2];
    F(u64, self, 0x58) = res[0];
}

// ---------------------------------------------------------------------------
// 0x1400fe6e0: About page "OnButtonClicked": entity name of VariantList[1];
// "Back" requests closing (+0x71) after 500 ms, everything else goes to
// AboutOnButton.
void AboutOnButtonClicked(char* self, char* vlist) {
    char* ent = VarGetEntity(vlist + 0x48);
    RawString name;
    CopyN(&name, F(char*, ent, 0x28), F(u64, ent, 0x30));
    StrGuard g{&name};
    if (name.len == 4 && std::memcmp(name.ptr, "Back", 4) == 0) {
        char* app = sub_140008d50();
        if (!AppDialogBlocks(app) && F(void*, self, 0x28) != nullptr && F(u8, self, 0x70) == 0) {
            if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x60)) > 0x1f3u) F(u8, self, 0x71) = 1;
        }
    } else {
        sub_1400fdec0(self, &name);
    }
    g.armed = false;
    DisposeInline(&name);
}

// ---------------------------------------------------------------------------
// 0x140101840: store a slider value (float Variant) into the options DB:
// which 0 sfx_vol, 1 music_vol, 2 graphic_detail (table 0x140b9b110),
// 3 target_fps = lroundf(30 + v*210).  Applies sfx (0) / music (1).
void OptionsSetSliderVar(char* self, char* var, i32 which) {
    float v = VarGetFloat(var);
    char* db = self + 0xc8;
    RawString name;
    if (which == 3) {
        name.ptr = name.buf;
        std::memcpy(name.buf, "target_fps", 11);
        name.len = 10;
        StrGuard g{&name};
        char* t = sub_1405cfad0(db, &name);
        long r = lroundf(30.0f + v * 210.0f);
        F(i32, t, 0) = 5;
        F(i32, t, 0x10) = static_cast<i32>(r);
        VarChanged(t);
        g.armed = false;
        DisposeInline(&name);
        return;
    }
    const char* key = GB_GP(const char* const, 0x140b9b110)[which];
    InitCStr(&name, key);
    {
        StrGuard g{&name};
        char* t = sub_1405cfad0(db, &name);
        VarSetFloat(t, v);
        g.armed = false;
    }
    DisposeInline(&name);
    if (which == 0) {
        F(float, sub_14030d300(), 0x94) = v;
    } else if (which == 1) {
        void* obj = sub_14030d300();
        using SetF = void (*)(void*, float);
        SetF f = GB_VCALL(void(void*, float), obj, 0xc8);
        if (reinterpret_cast<void*>(f) != GB_GP(void, 0x1400014c0)) f(obj, v);
    }
}

// ---------------------------------------------------------------------------
// 0x140101b00: create/position the "SkinSelected" marker over `target`.
u64 PlaceSkinSelectedMarker(char* self, char* target) {
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "SkinSelected", 13);
    name.len = 12;
    char* ent = sub_1405e9310(F(void*, self, 0x190), &name);
    const i32* pw = GB_G(const i32*, 0x140d099a0);
    if (ent == nullptr) {
        float x = static_cast<float>(*pw) * GB_G(float, 0x140bd6940);
        RawString file;
        u8 al;
        sub_140075c40(&file, GB_GP(const char, 0x140bd5c78), &al);  // skin_selected_marker.rttex
        StrGuard gf{&file};
        RawString nm;
        nm.ptr = nm.buf;
        std::memcpy(nm.buf, "SkinSelected", 13);
        nm.len = 12;
        StrGuard gn{&nm};
        ent = sub_1405f0c40(F(void*, self, 0x190), nm.buf, 12, &file, x, 0, 1);
        gn.armed = false;
        DisposeInline(&nm);
        gf.armed = false;
        DisposeInline(&file);
        sub_1405f2f00(ent);
    }
    Vec2 a, b;
    i32 w = *pw;
    bool special = false;
    if (w == 1024) {
        special = *GB_G(const i32*, 0x140d099b0) == 768;
    } else if (w == 768) {
        special = *GB_G(const i32*, 0x140d099b0) == 1024;
    }
    if (special) {
        a = GB_G(Vec2, 0x140bd6920);
        b = GB_G(Vec2, 0x140bd6a08);
    } else {
        Vec2 sz;
        sub_1405fa930(&sz, target);
        const float* k = GB_GP(const float, 0x140bd6930);
        Vec2 t{sz.x * k[0], sz.y * k[1]};
        sub_1405f5e80(ent, &t);
        sub_1405fac10(&t, ent);
        b = t;
        a = Vec2{t.x + t.x, t.y + t.y};
    }
    sub_1405f3c80(ent, &a, &b, 500, 0, 1);
    Vec2 sz2;
    sub_1405fa930(&sz2, target);
    const float* h = GB_GP(const float, 0x140bd6940);
    float sx = sz2.x * h[0];
    float sy = sz2.y * h[1];
    Vec2 pos;
    sub_1405faaa0(&pos, target);
    Vec2 r{pos.x + sx, pos.y + sy};
    return sub_1405fab70(ent, &r);
}

// ---------------------------------------------------------------------------
// 0x140102200: add a "BGRect"<name> background box behind a button entity.
u64 AddButtonBackground(char* ent, float pad, float scale, u32 id, u32 a5) {
    Vec2 size;
    sub_1405fa930(&size, ent);
    float h = size.y;
    char* app = sub_140008d50();
    char* r = sub_14062d8d0(id, app + 0x2c0);
    float f = static_cast<float>(static_cast<i32>(F(std::int16_t, r, 0x12))) * scale;
    u32 q = sub_1405f3040(ent);
    float nh = f > h ? f : h;  // maxss
    size.y = nh;
    Vec2 o;
    sub_1405c0e40(&o, &size, q);
    Vec2 pos;
    sub_1405faaa0(&pos, ent);
    float x3 = (pos.y - o.y) - 0.6f * pad;
    float x0 = (pos.x - o.x) - pad;
    char* parent = F(char*, ent, 0xd0);
    float x2 = ((pad + pad) + size.x) + x0;
    float x1 = ((pad * 1.8f) + nh) + x3;
    alignas(16) float rect[4] = {x0, x3, x2, x1};
    char* bg = sub_1405f6de0(parent, rect, a5);
    sub_1400f8280(bg, GB_GP(const char, 0x140bd5cce), a5);  // "game/gui_box_upwhite.rttex"
    RawString nm;
    nm.ptr = nm.buf;
    sub_1400883a0(&nm, F(const char*, ent, 0x28), F(u64, ent, 0x30));
    StrGuard g1{&nm};
    RawString* rr = sub_140acf670(&nm, 0, 0, GB_GP(const char, 0x140bd5ce9), 6);  // "BGRect"
    RawString t;
    MoveConstruct(&t, rr);
    {
        StrGuard g2{&t};
        sub_140ad2440(bg + 0x28, &t);
        g2.armed = false;
    }
    DisposeInline(&t);
    g1.armed = false;
    DisposeInline(&nm);
    return sub_1405e9a20(parent, bg);
}

// ---------------------------------------------------------------------------
// 0x140102470: create an options button (sub_1405f7ba0), style it, add its
// background and connect "OnButtonSelected" to sub_14010ae60 tracked by the
// weak pointer at `owner`.
char* CreateOptionButton(u64* owner, void* parent, const char* text, const char* name,
                         float a5, float a6, u32 a7, float a8, float a9, u32 a10) {
    RawString s1;
    InitCStr(&s1, name);
    StrGuard g1{&s1};
    RawString s2;
    InitCStr(&s2, text);
    StrGuard g2{&s2};
    char* ent = sub_1405f7ba0(parent, &s2, a5, a6, s1.ptr, s1.len);
    g2.armed = false;
    DisposeInline(&s2);
    g1.armed = false;
    DisposeInline(&s1);
    sub_1405f2600(ent, a7, a8);
    sub_140102200(ent, a9, a8, a7, a10);
    sub_1405f29c0(ent, 150);
    RawString key;
    InitLit(&key, "OnButtonSelected", 16);
    StrGuard gk{&key};
    char* fnc = sub_1405cff00(ent + 0x78, &key);

    alignas(16) u64 fn[4];
    fn[1] = reinterpret_cast<u64>(&sub_14010ae60);
    fn[2] = 0;
    fn[3] = reinterpret_cast<u64>(owner);
    fn[0] = reinterpret_cast<u64>(GB_GP(char, 0x140bd66e0)) | 1;
    alignas(16) u64 slot[8];
    slot[0] = slot[1] = slot[2] = slot[3] = 0;
    {
        struct G {
            u64* fn;
            u64* slot;
            bool armed = true;
            ~G() {
                if (!armed) return;
                BoostFnDestroy(fn);
                BoostFnDestroy(slot + 3);
                sub_140078310(slot);
            }
        } g{fn, slot};
        sub_1400ab140(fn, slot + 3);
        g.armed = false;
    }
    BoostFnDestroy(fn);
    struct SlotGuard {
        u64* slot;
        bool armed = true;
        ~SlotGuard() {
            if (armed) sub_1400040b0(slot);
        }
    } gs{slot};
    u64 wp0 = owner[0];
    u64 wp1 = owner[1];
    if (wp1 != 0) __atomic_add_fetch(reinterpret_cast<i32*>(wp1 + 0xc), 1, __ATOMIC_SEQ_CST);
    struct {
        i32 which;
        u8 pad[4];
        u64 p;
        u64 c;
    } var;
    var.p = wp0;
    var.c = wp1;
    var.which = 0;
    {
        struct VG {
            void* v;
            bool armed = true;
            ~VG() {
                if (armed) sub_140088570(v);
            }
        } gv{&var};
        sub_140088600(slot, &var);
        gv.armed = false;
    }
    sub_140088570(&var);
    u64 conn[2];
    sub_14008b3b0(conn, F(void*, fnc, 0x18), slot);
    char* pi = reinterpret_cast<char*>(conn[1]);
    if (pi != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(pi + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
        SpDestroy(pi);
    gs.armed = false;
    sub_1400040b0(slot);
    gk.armed = false;
    DisposeInline(&key);
    return ent;
}

// ---------------------------------------------------------------------------
// 0x140102a00: set fullscreen flag (+0x582), sync the "check_fullscreen"
// checkbox and optionally store/save "window_fullscreen".
void SetFullscreenOption(char* self, u8 on, u8 save) {
    u32 v = on;
    F(u8, self, 0x582) = on;
    if (F(void*, self, 0x168) != nullptr) {
        RawString nm;
        InitLit(&nm, "check_fullscreen", 16);
        char* e;
        {
            StrGuard g{&nm};
            e = sub_1405e9310(F(void*, self, 0x190), &nm);
            g.armed = false;
        }
        DisposeInline(&nm);
        if (e != nullptr && sub_1405f62e0(e) != on) sub_1405ff2f0(e, on);
    }
    if (save == 0) return;
    if (sub_140102950(self) == on) return;
    RawString nm;
    u8 al;
    sub_140075c40(&nm, GB_GP(const char, 0x140bd6500), &al);  // "window_fullscreen"
    char* var;
    {
        StrGuard g{&nm};
        var = sub_1405cfad0(self + 0xc8, &nm);
        g.armed = false;
    }
    DisposeInline(&nm);
    char* sig = F(char*, var, 0x40);
    if (F(i32, var, 0) == 5) {
        F(u32, var, 0x10) = v;
        if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
    } else {
        F(i32, var, 0) = 0;
        if (sig != nullptr) {
            void* d = F(void*, F(char*, sig, 0), 8);
            if (d == GB_GP(void, 0x14010ba20)) {
                void* cnt = F(void*, sig, 0x10);
                F(void*, sig, 0) = GB_GP(void, 0x140bd6720);
                if (cnt != nullptr) sub_140001a90(cnt);
                sub_140af1ff0(sig, 0x18);
            } else {
                reinterpret_cast<Fn1>(d)(sig);
            }
            F(void*, var, 0x40) = nullptr;
        }
        F(i32, var, 0) = 5;
        F(u32, var, 0x10) = v;
    }
    sub_140101db0(self);
}

// ---------------------------------------------------------------------------
// 0x140105c90: leave the skin page: apply skin, store "sendSkinColor" when
// "changedSkin" is set, save options and start the close animation.
u64 SkinPageApply(char* self) {
    if (F(void*, self, 0x168) == nullptr || F(u8, self, 0x57c) != 0) return 0;
    sub_14032c4b0();
    sub_140103f10(self, F(void*, self, 0x168));
    sub_1400fa230();
    RawString nm;
    nm.ptr = nm.buf;
    std::memcpy(nm.buf, "changedSkin", 12);
    nm.len = 11;
    u32 v;
    {
        StrGuard g{&nm};
        char* var = sub_1405cfad0(F(char*, self, 0x168) + 0x78, &nm);
        v = VarGetU32(var);
        g.armed = false;
    }
    DisposeInline(&nm);
    char* db = self + 0xc8;
    if (v != 0) {
        RawString s;
        u8 al;
        sub_140075c40(&s, GB_GP(const char, 0x140bd5d2d), &al);  // "sendSkinColor"
        {
            StrGuard g{&s};
            char* t = sub_1405cfad0(db, &s);
            VarSetU32(t, 1);
            g.armed = false;
        }
        DisposeInline(&s);
    }
    if (static_cast<u8>(sub_1405d0660(db, self + 0x128, 0)) == 0)
        sub_1405c0d60(GB_GP(const char, 0x140bd5ca8));  // "Could not save local Options settings"
    F(u8, self, 0x57c) = 1;
    F(u32, self, 0x564) = sub_1400eeb70();
    sub_1405f1340(F(void*, self, 0x168));
    if (F(void*, self, 0x170) != nullptr) sub_1405f1340(F(void*, self, 0x170));
    char** it = F(char**, self, 0xb0);
    char** end = F(char**, self, 0xb8);
    while (end != it) {
        void* e = *it;
        it += 2;
        sub_1405f1340(e);
    }
    return sub_1405ed760(F(void*, self, 0x168), 0);
}

// ---------------------------------------------------------------------------
// 0x140105eb0: popup button handler of the page at +0x170: fade it out and,
// for the "url" button, open the URL stored at +0x148.
void PopupOnButtonClicked(char* self, char* vlist) {
    char* ent = VarGetEntity(vlist + 0x48);
    RawString name;
    CopyN(&name, F(char*, ent, 0x28), F(u64, ent, 0x30));
    StrGuard g{&name};
    bool is_url = false;
    if (name.len == 3) {
        i32 diff = 1;
        if (std::memcmp(name.ptr, "ur", 2) == 0 && name.ptr[2] == 'l') diff = 0;
        is_url = diff == 0;
    }
    char* page = F(char*, self, 0x170);
    if (page != nullptr && F(u8, self, 0x57e) == 0) {
        sub_140103f10(self, page);
        F(u8, self, 0x57e) = 1;
        F(u32, self, 0x568) = sub_1400eeb70();
        sub_1405f1340(F(void*, self, 0x1a0));
        i32 t = sub_1405bf190();
        sub_1405f3ae0(F(void*, self, 0x1a0), 1, 300, 0, t);
        sub_1404616a0(F(void*, self, 0x1a8));
        F(void*, self, 0x1a8) = nullptr;
        if (is_url) {
            RawString url;
            url.ptr = url.buf;
            sub_1400883a0(&url, F(const char*, self, 0x148), F(u64, self, 0x150));
            StrGuard gu{&url};
            sub_140616650(&url);
            gu.armed = false;
            DisposeInline(&url);
        }
    }
    g.armed = false;
    DisposeInline(&name);
}

// ---------------------------------------------------------------------------
// 0x1401054f0: touch/input forwarding for the options pages.  `var` is the
// float input-type Variant of the incoming VariantList (list base == var).
void OptionsOnInput(char* self, char* var) {
    i32 n = static_cast<i32>(VarGetFloat(var));
    char* pop = F(char*, self, 0x500);
    bool popup_path;
    if (F(u8, self, 0x51c) != 0) {
        if (pop == nullptr) return;
        popup_path = true;
    } else if (pop != nullptr) {
        popup_path = true;
    } else {
        if (n == 46) return;
        popup_path = false;
    }
    if (popup_path) {
        if (F(u8, self, 0x51d) != 0) return;
        if (F(i32, self, 0x4f8) != 0) return;
        if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x518)) <= 0x1f3u) return;
        if (n == 46) {
            if (F(void*, self, 0x500) == nullptr) return;
            if (F(u8, self, 0x57f) != 0) return;
            float* p = sub_140001db0(var + 0x120);
            sub_140328ec0(self, GB_G(float, 0x140bd6a14) * *p);
            return;
        }
    }
    if (n == 1) F(u8, self, 0x57f) = 0;
    if (F(void*, self, 0x168) == nullptr) return;
    if (F(u8, self, 0x57c) != 0) return;
    if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x560)) <= 0x1f3u) return;
    if (F(void*, self, 0x178) != nullptr) {
        if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x56c)) <= 0x1f3u) return;
    }
    char* target;
    enum { kDefault, kFromPage } mode = kDefault;
    if (n == 2) {
        if (F(u8, self, 0x57f) == 0) return;
        char* app = sub_140008d50();
        if (F(u8, F(char*, app, 0x9b8), 2) == 0) return;
    } else if (n == 0) {
        F(u8, self, 0x57f) = 1;
        mode = kFromPage;
    } else if (n == 1) {
        float* p = sub_140001db0(var + 0x48);
        float m = GB_G(float, 0x140bd6a10);
        if (p[0] == m && p[1] == m) {
            char* t = F(char*, sub_140008d50(), 0x9b8);
            F(u64, t, 0x18) = 0;
            F(u8, t, 0) = 0;
        }
        mode = kFromPage;
    }
    target = F(char*, self, 0x500);
    if (target == nullptr) {
        target = F(char*, self, 0x170);
        bool try_page = (mode == kFromPage) ? (target != nullptr) : (n <= 2 && target != nullptr);
        if (try_page) {
            if (F(u8, self, 0x57e) != 0 &&
                static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x568)) > 0x18fu) {
                try_page = false;
            } else {
                target = F(char*, self, 0x170);
            }
        }
        if (!try_page) {
            target = F(char*, self, 0x178);
            if (target == nullptr) target = F(char*, self, 0x168);
        }
    }
    RawString s1, s2;
    u8 a1, a2;
    sub_140075c40(&s1, GB_GP(const char, 0x140bd5dc9), &a1);  // "pos2d"
    StrGuard g1{&s1};
    sub_140075c40(&s2, GB_GP(const char, 0x140bd5dcf), &a2);  // "OnInput"
    StrGuard g2{&s2};
    sub_1405ec030(target, &s2, var, &s1);
    g2.armed = false;
    sub_140acf650(&s2);
    g1.armed = false;
    sub_140acf650(&s1);
}

// ---------------------------------------------------------------------------
// 0x140105860: "back" handling for the options menu (popup, URL page, skin
// page).
void OptionsOnBack(char* self) {
    char* pop = F(char*, self, 0x500);
    if (F(u8, self, 0x51c) != 0) {
        if (pop == nullptr) return;
    } else if (pop == nullptr) {
        if (F(void*, self, 0x178) != nullptr) {
            if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x56c)) > 0x1f3u) {
                sub_140ad1160(self + 0x588, GB_GP(const char, 0x140bd5dd7));  // "Back"
                F(u8, self, 0x585) = 1;
            }
            return;
        }
        if (F(void*, self, 0x168) == nullptr) return;
        if (F(u8, self, 0x57c) != 0) return;
        if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x560)) <= 0x1f3u) return;
        char* btn = F(char*, self, 0x198);
        u32 disabled;
        {
            RawString s1;
            u8 a1;
            sub_140075c40(&s1, GB_GP(const char, 0x140bd5ddc), &a1);  // "Button2D"
            StrGuard g1{&s1};
            char* comp = sub_1405e98f0(btn, &s1);
            RawString s2;
            u8 a2;
            sub_140075c40(&s2, GB_GP(const char, 0x140bd5de5), &a2);  // "disabled"
            StrGuard g2{&s2};
            char* var = sub_1405cfad0(comp + 0x40, &s2);
            disabled = VarGetU32(var);
            g2.armed = false;
            sub_140acf650(&s2);
            g1.armed = false;
            sub_140acf650(&s1);
        }
        if (disabled != 0) return;
        char* page = F(char*, self, 0x168);
        RawString s;
        u8 al;
        sub_140075c40(&s, GB_GP(const char, 0x140bd5dee), &al);  // "changedSkin"
        {
            StrGuard g{&s};
            char* var = sub_1405cfad0(page + 0x78, &s);
            u32 changed = VarGetU32(var);
            g.armed = false;
            sub_140acf650(&s);
            if (changed != 0) {
                sub_140075c40(&s, GB_GP(const char, 0x140bd5d2d), &al);  // "sendSkinColor"
                StrGuard g2{&s};
                char* t = sub_1405cfad0(self + 0xc8, &s);
                VarSetU32(t, 1);
                g2.armed = false;
                sub_140acf650(&s);
            }
        }
        sub_140101db0(self);
        F(u8, self, 0x57d) = 1;
        return;
    }
    if (F(u8, self, 0x51d) != 0) return;
    if (F(i32, self, 0x4f8) != 0) return;
    if (static_cast<u32>(sub_1400eeb70() - F(u32, self, 0x518)) <= 0x1f3u) return;
    if (F(u8, self, 0x4a0) == 0) {
        if (F(u8, self, 0x4b8) == 0) {
            F(i32, self, 0x4f8) = 2;
            return;
        }
        char* b = F(char*, self, 0x4c0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, self, 0x4d0) - b));
        F(u8, self, 0x4b8) = 0;
    } else {
        if (F(void*, self, 0x500) == nullptr) return;
        if (F(u8, self, 0x51d) != 0) return;
        F(u8, self, 0x4a0) = 0;
        F(u8, self, 0x4b0) = 0;
    }
    F(char, F(char*, self, 0x4d8), 0) = 0;
    F(u64, self, 0x4e0) = 0;
    sub_140328170(self);
}

// ---------------------------------------------------------------------------
// 0x140103f10: release the pointer on `entity`: clear +0x57f, reset the touch
// state of GetApp()+0x9b8, send OnInput(1.0f, vec2(-9999,-9999), 0u) to the
// entity ("pos2d") and reset the touch state again.
void SendPointerRelease(char* self, void* entity) {
    F(u8, self, 0x57f) = 0;
    if (entity == nullptr) return;
    char* touch = F(char*, sub_140008d50(), 0x9b8);
    F(std::uint16_t, touch, 0) = 0;
    F(u64, touch, 0x18) = 0;
    F(u64, touch, 0x20) = 0;

    VariantRaw t0, t1, t2;
    VariantRaw list[8];
    t0.str.ptr = t0.str.buf;
    t0.str.buf[0] = 0;
    t0.str.len = 0;
    t0.sig = nullptr;
    t0.type = 1;
    F(u32, &t0, 0x10) = 0x3f800000u;  // 1.0f
    t1.str.ptr = t1.str.buf;
    t1.str.buf[0] = 0;
    t1.str.len = 0;
    t1.sig = nullptr;
    t1.type = 3;
    F(u64, &t1, 0x10) = 0xc61c4000c61c4000ull;  // vec2(-9999,-9999)
    t2.str.ptr = t2.str.buf;
    t2.str.buf[0] = 0;
    t2.str.len = 0;
    t2.sig = nullptr;
    t2.type = 5;
    F(u32, &t2, 0x10) = 0;
    for (int j = 0; j < 8; ++j) {
        list[j].str.ptr = list[j].str.buf;
        list[j].str.buf[0] = 0;
        list[j].str.len = 0;
        list[j].sig = nullptr;
        if (j != 0) list[j].type = 0;
    }
    struct TempsGuard {
        VariantRaw *a, *b, *c;
        bool armed = true;
        ~TempsGuard() {
            if (!armed) return;
            sub_140622750(c);
            sub_140622750(b);
            sub_140622750(a);
        }
    } tg{&t0, &t1, &t2};
    struct ListGuard {
        VariantRaw* l;
        ~ListGuard() {
            for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
        }
    } lg{list};
    VariantRaw* src[3] = {&t0, &t1, &t2};
    for (int j = 0; j < 3; ++j) {
        list[j].type = src[j]->type;
        list[j].pvoid = src[j]->pvoid;
        std::memcpy(list[j].data, src[j]->data, 16);
        sub_140ad2440(&list[j].str, &src[j]->str);
        if (list[j].sig != nullptr) sub_140088ca0(F(void*, list[j].sig, 8), &list[j]);
    }
    tg.armed = false;
    sub_140622750(&t2);
    sub_140622750(&t1);
    sub_140622750(&t0);

    RawString var, name;
    var.ptr = var.buf;
    std::memcpy(var.buf, "pos2d", 6);
    var.len = 5;
    name.ptr = name.buf;
    std::memcpy(name.buf, "OnInput", 8);
    name.len = 7;
    {
        StrGuard gv{&var};
        StrGuard gn{&name};
        sub_1405ec030(entity, &name, list, &var);
        gn.armed = false;
        gv.armed = false;
    }
    DisposeInline(&name);
    DisposeInline(&var);
    F(u64, touch, 0x18) = 0;
    F(u64, touch, 0x20) = 0;
    F(std::uint16_t, touch, 0) = 0;
}

// ---------------------------------------------------------------------------
// 0x1401044c0: options page link buttons (support/privacy/terms/eula): open
// the "PopUpMenu" URL confirmation (entry tables 0x140bd6620..0x140bd6680:
// +0 url, +0x10 text, +0x18 title).
void OptionsOnLinkButton(char* self, RawString* key) {
    if (F(void*, self, 0x168) == nullptr || F(u8, self, 0x51c) != 0) return;
    char* entry = F(char*, self, 0x500);
    if (entry != nullptr) return;
    if (sub_1400041d0(sub_140008d50()) != 0) return;
    if (F(u8, self, 0x57c) != 0) return;
    char* tbl = GB_GP(char, 0x140bd6620);
    if (sub_140076850(key, GB_GP(const char, 0x140bd5d6d)) != 0) entry = tbl;         // "support"
    if (sub_140076850(key, GB_GP(const char, 0x140bd5d75)) != 0) entry = tbl + 0x20;  // "privacy"
    if (sub_140076850(key, GB_GP(const char, 0x140bd5d7d)) != 0) {                    // "terms"
        u8 eula = sub_140076850(key, GB_GP(const char, 0x140bd5d83));
        entry = eula != 0 ? tbl + 0x60 : tbl + 0x40;
    } else if (sub_140076850(key, GB_GP(const char, 0x140bd5d83)) != 0) {            // "eula"
        entry = tbl + 0x60;
    } else if (entry == nullptr) {
        return;
    }
    sub_140103f10(self, F(void*, self, 0x168));

    char* popup = F(char*, self, 0x170);
    if (popup != nullptr) {
        u32 id = F(u32, self, 0x568);
        char* fin = F(char*, self, 0xb8);
        F(char*, self, 0x170) = nullptr;
        if (fin != F(char*, self, 0xc0)) {
            F(char*, fin, 0) = popup;
            F(u32, fin, 8) = id;
            F(char*, self, 0xb8) = fin + 0x10;
        } else {
            struct Up {
                char* p;
                bool armed = true;
                ~Up() {
                    if (armed) sub_14007d7e0(&p);
                }
            } up{popup};
            char* old = F(char*, self, 0xb0);
            u64 bytes = static_cast<u64>(fin - old);
            u64 size = static_cast<u64>(static_cast<std::int64_t>(bytes) >> 4);
            if (size == 0x7ffffffffffffffull)
                sub_140b99a30(GB_GP(const char, 0x140bd5d88));  // "vector::_M_realloc_append"
            u64 ncap = size + (size != 0 ? size : 1);
            if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
            ncap <<= 4;
            char* nb = static_cast<char*>(sub_140af2030(ncap));
            up.armed = false;
            F(u32, nb + bytes, 8) = id;
            F(char*, nb + bytes, 0) = popup;
            char* d = nb;
            for (char* s = old; s != fin; s += 0x10, d += 0x10) {
                F(char*, d, 0) = F(char*, s, 0);
                u32 v = F(u32, s, 8);
                F(char*, s, 0) = nullptr;
                F(u32, d, 8) = v;
                sub_14007d7e0(s);
            }
            char* nfin = d + 0x10;
            if (old != nullptr) sub_140af1ff0(old, static_cast<u64>(F(char*, self, 0xc0) - old));
            F(char*, self, 0xb0) = nb;
            F(char*, self, 0xb8) = nfin;
            F(char*, self, 0xc0) = nb + ncap;
        }
        char* moved = nullptr;
        sub_14007d7e0(&moved);
    }

    sub_140ad1160(self + 0x148, F(const char*, entry, 0x18));
    F(u8, self, 0x57e) = 0;
    {
        char* obj = static_cast<char*>(sub_140af2030(0xf8));
        struct ObjDel {
            char* p;
            bool armed = true;
            ~ObjDel() {
                if (armed) sub_140af1ff0(p, 0xf8);
            }
        } od{obj};
        RawString nm;
        u8 alloc;
        sub_140075c40(&nm, GB_GP(const char, 0x140bd5da2), &alloc);  // "PopUpMenu"
        StrGuard gnm{&nm};
        sub_1405ea620(obj, &nm);
        od.armed = false;
        sub_14008aa10(self + 0x170, obj);
        gnm.armed = false;
        sub_140acf650(&nm);
    }

    StdFunction fn;
    fn.data[1] = nullptr;
    fn.data[0] = self;
    fn.manager = reinterpret_cast<void (*)(void*, void*, int)>(GB_G(void*, 0x140bd69c0));
    fn.invoker = reinterpret_cast<void*>(&sub_14010c180);
    struct FnGuard {
        StdFunction* f;
        bool armed = true;
        ~FnGuard() {
            if (armed && f->manager != nullptr) f->manager(f, f, 3);
        }
    } gfn{&fn};

    RawString url;
    u8 a6c;
    sub_140075c40(&url, F(const char*, entry, 0), &a6c);
    StrGuard gurl{&url};

    PairStr init[2];
    struct InitGuard {
        PairStr* p;
        int built = 0;
        bool armed = true;
        ~InitGuard() {
            if (!armed) return;
            for (int i = built - 1; i >= 0; --i) {
                RawString* s = (i & 1) ? &p[i >> 1].second : &p[i >> 1].first;
                sub_140acf650(s);
            }
        }
    } ginit{init};
    u8 a6d;
    sub_140075c40(&init[0].first, GB_GP(const char, 0x140bd5dac), &a6d);  // "cancel"
    ginit.built = 1;
    sub_140075c40(&init[0].second, GB_GP(const char, 0x140bd5db3), &a6d);  // "`wCancel"
    ginit.built = 2;
    sub_140075c40(&init[1].first, GB_GP(const char, 0x140bd5dbc), &a6d);  // "url"
    ginit.built = 3;
    sub_140075c40(&init[1].second, GB_GP(const char, 0x140bd5dc0), &a6d);  // "`wLaunch"
    ginit.built = 4;

    struct {
        PairStr* begin;
        PairStr* end;
        PairStr* cap;
    } items;
    PairStr* store = static_cast<PairStr*>(sub_140af2030(0x80));
    {
        struct CopyGuard {
            PairStr* store;
            PairStr* cur;
            bool second_done = false;
            bool armed = true;
            ~CopyGuard() {
                if (!armed) return;
                if (second_done) sub_140acf650(&cur->first);
                for (PairStr* q = store; q != cur; ++q) {
                    sub_140acf650(&q->second);
                    sub_140acf650(&q->first);
                }
                sub_140af1ff0(store, 0x80);
            }
        } gcopy{store, store};
        for (int i = 0; i < 2; ++i) {
            gcopy.cur = store + i;
            gcopy.second_done = false;
            CopyN(&store[i].first, init[i].first.ptr, init[i].first.len);
            gcopy.second_done = true;
            CopyN(&store[i].second, init[i].second.ptr, init[i].second.len);
        }
        gcopy.armed = false;
    }
    PairStr* store_end = store + 2;
    items.begin = store;
    items.end = store_end;
    items.cap = store_end;
    struct ItemsGuard {
        void* v;
        bool armed = true;
        ~ItemsGuard() {
            if (armed) sub_1400f8850(v);
        }
    } gitems{&items};

    RawString title, text;
    u8 a6e, a6f;
    sub_140075c40(&title, F(const char*, entry, 0x18), &a6e);
    StrGuard gtitle{&title};
    sub_140075c40(&text, F(const char*, entry, 0x10), &a6f);
    StrGuard gtext{&text};
    u64 res[3];
    sub_1404683d0(res, F(void*, self, 0x170), &text, &title, &items, &url, &fn);
    gtext.armed = false;
    sub_140acf650(&text);
    gtitle.armed = false;
    sub_140acf650(&title);
    gitems.armed = false;
    sub_1400f8850(&items);
    ginit.armed = false;
    for (int i = 1; i >= 0; --i) {
        sub_140acf650(&init[i].second);
        sub_140acf650(&init[i].first);
    }
    gurl.armed = false;
    sub_140acf650(&url);
    gfn.armed = false;
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    F(u64, self, 0x1a0) = res[2];
    F(u64, self, 0x1a8) = res[0];
}

// ---------------------------------------------------------------------------
// 0x140104e60: create the menu background "generic_menu" entity `name` with
// a "scroll" child (*scroll_out) holding scroll components and a
// "scroll_child" (*child_out).  Returns the menu entity.
namespace {

// Entity::AddEntity inlined: parent link, std::list node, ++count.
inline void AddChildInline(char* parent, char* child) {
    F(char*, child, 0xd0) = parent;
    char* node = static_cast<char*>(sub_140af2030(0x18));
    F(char*, node, 0x10) = child;
    sub_140ae6730(node, parent + 0x48);
    F(u64, parent, 0x58) += 1;
}

// new Entity(name) (0xf8 bytes) with the landing pad deleting it.
inline char* NewEntity(RawString* name) {
    char* e = static_cast<char*>(sub_140af2030(0xf8));
    struct Del {
        char* p;
        bool armed = true;
        ~Del() {
            if (armed) sub_140af1ff0(p, 0xf8);
        }
    } g{e};
    sub_1405ea620(e, name);
    g.armed = false;
    return e;
}

// new Component (size, ctor) + Entity::AddComponent.
inline char* AddComponentNew(char* ent, u64 size, void (*ctor)(void*)) {
    char* c = static_cast<char*>(sub_140af2030(size));
    struct Del {
        char* p;
        u64 n;
        bool armed = true;
        ~Del() {
            if (armed) sub_140af1ff0(p, n);
        }
    } g{c, size};
    ctor(c);
    g.armed = false;
    return sub_1405e92c0(ent, c);
}

inline void SetShortName(RawString* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n + 1);
    s->len = n;
}

}  // namespace

char* CreateScrollMenu(const char* name, char** scroll_out, char** child_out) {
    RawString file;
    InitLit(&file, "interface/large/generic_menu.rttex", 34);
    char* menu;
    {
        StrGuard gf{&file};
        RawString nm;
        u8 al;
        sub_140075c40(&nm, name, &al);
        StrGuard gn{&nm};
        menu = sub_1405f0f30(nm.ptr, nm.len, &file);
        gn.armed = false;
        DisposeInline(&nm);
        gf.armed = false;
    }
    DisposeInline(&file);
    const i32* pw = GB_G(const i32*, 0x140d099a0);
    const i32* ph = GB_G(const i32*, 0x140d099b0);
    Vec2 screen{static_cast<float>(*pw), static_cast<float>(*ph)};
    sub_1405f5e80(menu, &screen);

    RawString s;
    SetShortName(&s, "scroll", 6);
    char* scroll;
    {
        StrGuard g{&s};
        scroll = NewEntity(&s);
        AddChildInline(menu, scroll);
        *scroll_out = scroll;
        g.armed = false;
    }
    DisposeInline(&s);
    scroll = *scroll_out;

    const float* k = GB_GP(const float, 0x140bd69c8);  // (2, 10)
    const float* d = GB_GP(const float, 0x140bd6a00);  // (480, 320)
    SetShortName(&s, "pos2d", 5);
    {
        StrGuard g{&s};
        char* v = sub_1405cfad0(scroll + 0x78, &s);
        float wx = static_cast<float>(*pw);
        float wy = static_cast<float>(*ph);
        F(i32, v, 0) = 3;
        F(float, v, 0x10) = static_cast<float>(static_cast<i32>((wx * k[0]) / d[0]));
        F(float, v, 0x14) = static_cast<float>(static_cast<i32>((wy * k[1]) / d[1]));
        VarChanged(v);
        g.armed = false;
    }
    DisposeInline(&s);

    SetShortName(&s, "size2d", 6);
    {
        StrGuard g{&s};
        char* v = sub_1405cfad0(*scroll_out + 0x78, &s);
        float wx = static_cast<float>(*pw);
        float wy = static_cast<float>(*ph);
        F(i32, v, 0) = 3;
        float mx = static_cast<float>(static_cast<i32>((wx * k[0]) / d[0]));
        float my = static_cast<float>(static_cast<i32>((wy * k[1]) / d[1]));
        float hy = wy - static_cast<float>(static_cast<i32>(GB_G(float, 0x140bd69d0) * wy)) /
                            GB_G(float, 0x140bd6a04);
        F(float, v, 0x10) = wx - mx;
        F(float, v, 0x14) = hy - my;
        VarChanged(v);
        g.armed = false;
    }
    DisposeInline(&s);

    AddComponentNew(*scroll_out, 0xd8, reinterpret_cast<void (*)(void*)>(&sub_1406160c0));

    SetShortName(&s, "color", 5);
    {
        StrGuard g{&s};
        char* v = sub_1405cfad0(*scroll_out + 0x78, &s);
        VarSetU32(v, 0xffe1a4ffu);
        g.armed = false;
    }
    DisposeInline(&s);

    char* comp = AddComponentNew(*scroll_out, 0x158, reinterpret_cast<void (*)(void*)>(&sub_14060f480));
    SetShortName(&s, "fingerTracking", 14);
    {
        StrGuard g{&s};
        char* v = sub_1405cfad0(comp + 0x40, &s);
        VarSetU32(v, 1);
        g.armed = false;
    }
    DisposeInline(&s);

    AddComponentNew(*scroll_out, 0xe0, reinterpret_cast<void (*)(void*)>(&sub_1403a51a0));

    char* parent = *scroll_out;
    SetShortName(&s, "scroll_child", 12);
    {
        StrGuard g{&s};
        char* child = NewEntity(&s);
        AddChildInline(parent, child);
        *child_out = child;
        g.armed = false;
    }
    DisposeInline(&s);

    AddComponentNew(*scroll_out, 0xd0, reinterpret_cast<void (*)(void*)>(&sub_14060f300));
    AddComponentNew(*scroll_out, 0xc0, reinterpret_cast<void (*)(void*)>(&sub_1406065a0));
    return menu;
}

// ---------------------------------------------------------------------------
// 0x140100b20: options "touch control size" slider (75%..125%) at (x, y):
// slider entity, "Slider" component (std::function -> sub_14010b460 manager /
// sub_14010c140 invoker), "progress" var, label and onChanged connection.
// Returns the next y.
namespace {

// to_string(v) + "%" as inlined (length check, _M_append, move out).
inline void PercentString(RawString* tmp, RawString* out, u32 v) {
    sub_140001770(tmp, v);
    if (tmp->len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
    RawString* r = sub_140ad2390(tmp, GB_GP(const char, 0x140bd5c22), 1);  // "%"
    MoveConstruct(out, r);
}

}  // namespace

float AddTouchSizeSlider(char* self, float x, float y) {
    i32 H = *GB_G(const i32*, 0x140d099b0);
    const i32* pw = GB_G(const i32*, 0x140d099a0);
    float v8 = static_cast<float>(static_cast<i32>(static_cast<float>(H) * 20.0f)) / 320.0f;
    float v9;
    if (*pw > 480 || H > 480)
        v9 = v8 + 40.5625f;
    else
        v9 = v8 + 20.0f;
    float ny = y + v9;
    u32 cur = sub_1402e5240(self + 0xc8);
    float w = static_cast<float>(static_cast<i32>(static_cast<float>(*GB_G(const i32*, 0x140d099a0)) * 360.0f)) /
              480.0f;

    char* slider_ent;
    {
        RawString s0, s1, s2, s3, s4, s5;
        sub_140001770(&s0, 125);
        StrGuard g0{&s0};
        if (s0.len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
        MoveConstruct(&s1, sub_140ad2390(&s0, GB_GP(const char, 0x140bd5c22), 1));
        StrGuard g1{&s1};
        s2.ptr = s2.buf;
        s2.buf[0] = 0;
        s2.len = 0;
        StrGuard g2{&s2};
        sub_140001770(&s3, 75);
        StrGuard g3{&s3};
        if (s3.len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
        MoveConstruct(&s4, sub_140ad2390(&s3, GB_GP(const char, 0x140bd5c22), 1));
        StrGuard g4{&s4};
        InitLit(&s5, "interface/slider_button.rttex", 29);
        StrGuard g5{&s5};
        slider_ent = sub_1405f7060(F(void*, self, 0x190), x, ny, w, &s5, &s4, &s2, &s1);
        g5.armed = g4.armed = g3.armed = g2.armed = g1.armed = g0.armed = false;
        DisposeInline(&s5);
        DisposeInline(&s4);
        DisposeInline(&s3);
        DisposeInline(&s2);
        DisposeInline(&s1);
        DisposeInline(&s0);
    }
    char* sl = F(char*, slider_ent, 0x38);
    sub_1405e9b50(sl, slider_ent);
    {
        RawString s;
        InitLit(&s, "touch_movement_scale", 20);
        StrGuard g{&s};
        sub_140ad2440(sl + 0x28, &s);
        g.armed = false;
        DisposeInline(&s);
    }

    char* comp = static_cast<char*>(sub_140af2030(0xc8));
    StdFunction fn;
    fn.data[0] = self;
    fn.data[1] = nullptr;
    fn.manager = reinterpret_cast<void (*)(void*, void*, int)>(GB_G(void*, 0x140bd6910));
    fn.invoker = reinterpret_cast<void*>(&sub_14010c140);
    struct FnGuard {
        StdFunction* f;
        bool armed = true;
        ~FnGuard() {
            if (armed && f->manager != nullptr) f->manager(f, f, 3);
        }
    } gfn{&fn};
    {
        struct Del {
            char* p;
            bool armed = true;
            ~Del() {
                if (armed) sub_140af1ff0(p, 0xc8);
            }
        } gdel{comp};
        sub_1405eb320(comp);
        F(void*, comp, 0x98) = nullptr;
        F(void*, comp, 0) = GB_GP(void, 0x140bd66b0);
        F(void*, comp, 0xb0) = nullptr;
        F(void*, comp, 0xb8) = fn.invoker;
        F(u64, comp, 0xa0) = 0;
        F(u64, comp, 0xa8) = 0;
        if (fn.manager != nullptr) {
            F(void*, comp, 0xb0) = reinterpret_cast<void*>(fn.manager);
            F(void*, comp, 0xa0) = fn.data[0];
            F(void*, comp, 0xa8) = fn.data[1];
            fn.manager = nullptr;
            fn.invoker = nullptr;
        }
        F(u8, comp, 0xc0) = 0;
        F(u32, comp, 0xc4) = 0;
        struct Partial {
            char* c;
            bool armed = true;
            ~Partial() {
                if (!armed) return;
                FnMgr m = F(FnMgr, c, 0xb0);
                if (m != nullptr) m(c + 0xa0, c + 0xa0, 3);
                sub_1405ed160(c);
            }
        } gp{comp};
        RawString s;
        s.ptr = s.buf;
        std::memcpy(s.buf, "Slider", 7);
        s.len = 6;
        StrGuard g{&s};
        sub_140ad2440(comp + 0x18, &s);
        g.armed = false;
        DisposeInline(&s);
        gp.armed = false;
        gdel.armed = false;
    }
    char* c2 = sub_1405e92c0(sl, comp);
    gfn.armed = false;
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);

    char* var;
    {
        RawString s;
        s.ptr = s.buf;
        std::memcpy(s.buf, "progress", 9);
        s.len = 8;
        StrGuard g{&s};
        var = sub_1405cfad0(c2 + 0x40, &s);
        g.armed = false;
        DisposeInline(&s);
    }
    F(i32, var, 0) = 1;
    F(float, var, 0x10) = static_cast<float>(static_cast<i32>(cur - 75)) / 50.0f;
    VarChanged(var);

    char* app = sub_140008d50();
    char* r = sub_14062d9c0(app + 0x2c0);
    float h = static_cast<float>(static_cast<i32>(F(std::int16_t, r, 0x12)));
    float d;
    if (*GB_G(const i32*, 0x140d099a0) > 480 || *GB_G(const i32*, 0x140d099b0) > 480)
        d = 30.421875f + h;
    else
        d = 15.0f + h;
    float y2 = ny - d;

    char* label;
    {
        RawString s3, s4, s2, s5;
        sub_140001770(&s3, cur);
        StrGuard g3{&s3};
        MoveConstruct(&s4, sub_140acf670(&s3, 0, 0, GB_GP(const char, 0x140bd5c24), 20));  // "Touch control size: "
        StrGuard g4{&s4};
        if (s4.len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
        MoveConstruct(&s2, sub_140ad2390(&s4, GB_GP(const char, 0x140bd5c22), 1));
        StrGuard g2{&s2};
        float lx = w * GB_G(float, 0x140bd6940) + x;
        InitLit(&s5, "touch_movement_scale_label", 26);
        StrGuard g5{&s5};
        label = sub_1405f63c0(F(void*, self, 0x190), s5.ptr, s5.len, lx, y2, &s2);
        g5.armed = g2.armed = g4.armed = g3.armed = false;
        DisposeInline(&s5);
        DisposeInline(&s2);
        DisposeInline(&s4);
        DisposeInline(&s3);
    }
    sub_1405f2fa0(label);
    char* sig = sub_140623680(var);

    alignas(16) u64 bfn[4];
    bfn[0] = reinterpret_cast<u64>(GB_GP(char, 0x140bd66d0)) | 1;
    bfn[1] = reinterpret_cast<u64>(self);
    bfn[2] = reinterpret_cast<u64>(label);
    alignas(16) u64 slot[8];
    slot[0] = slot[1] = slot[2] = slot[3] = 0;
    {
        struct G {
            u64* fn;
            u64* slot;
            bool armed = true;
            ~G() {
                if (!armed) return;
                BoostFnDestroy(fn);
                BoostFnDestroy(slot + 3);
                sub_140078310(slot);
            }
        } g{bfn, slot};
        sub_14010e220(bfn, slot + 3);
        g.armed = false;
    }
    BoostFnDestroy(bfn);
    {
        struct SlotGuard {
            u64* slot;
            bool armed = true;
            ~SlotGuard() {
                if (armed) sub_1400f9330(slot);
            }
        } gs{slot};
        u64 conn[2];
        sub_14010eac0(conn, F(void*, sig, 8), slot);
        if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
        gs.armed = false;
    }
    sub_1400f9330(slot);
    return ny + v9;
}

// ---------------------------------------------------------------------------
// 0x140102eb0: options menu: choose the options file (save.dat, or a
// temporary "growbuildo-options-check-<pid>.dat" in check mode), load the
// VariantDB, apply desktop hotkeys and register all option defaults.
namespace {

// Variant temporary (type, m_var low dword) with an empty string.
inline void InitTempVariant(VariantRaw* v, i32 type, u32 value) {
    v->str.ptr = v->str.buf;
    v->str.buf[0] = 0;
    v->str.len = 0;
    v->sig = nullptr;
    v->type = type;
    F(u32, v, 0x10) = value;
}

// db.GetVarWithDefault(key, v) for a cstr key; disposes key and ~Variant(v).
inline char* DefaultVar(char* db, const char* key, VariantRaw* v, bool lit_ctor) {
    struct VG {
        VariantRaw* v;
        bool armed = true;
        ~VG() {
            if (armed) sub_140622750(v);
        }
    } gv{v};
    RawString k;
    if (lit_ctor) {
        u8 al;
        sub_140075c40(&k, key, &al);
    } else {
        InitCStr(&k, key);
    }
    char* r;
    {
        StrGuard g{&k};
        r = sub_1405cf700(db, &k, v);
        g.armed = false;
    }
    DisposeInline(&k);
    gv.armed = false;
    sub_140622750(v);
    return r;
}

}  // namespace

void OptionsMenuLoad(char* self, u8 check_mode) {
    F(u8, self, 0x581) = check_mode;
    RawString s70, sb0, s90, s50, s30, sd0;
    bool own_save = false;
    if (check_mode != 0) {
        i32 pid = _getpid();
        sub_140001520(&s70, pid);
        sub_14030a8b0(&sb0);
        if (sb0.len - 0x7fffffffffffffe6ull <= 0x18) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
        MoveConstruct(&s90, sub_140ad2390(&sb0, GB_GP(const char, 0x140bd5cf0), 25));  // "growbuildo-options-check-"
        sub_140077ea0(&s50, &s90, &s70);
        if (s50.len - 0x7ffffffffffffffbull <= 3) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
        MoveConstruct(&s30, sub_140ad2390(&s50, GB_GP(const char, 0x140bd5d0a), 4));  // ".dat"
    } else {
        sub_14030a8b0(&sd0);
        if (sd0.len - 0x7ffffffffffffff7ull <= 7) sub_140b99a30(GB_GP(const char, 0x140bd5c0d));
        MoveConstruct(&s30, sub_140ad2390(&sd0, GB_GP(const char, 0x140bd5d0f), 8));  // "save.dat"
        own_save = true;
    }
    RawString* file = reinterpret_cast<RawString*>(self + 0x128);
    MoveAssign(file, &s30);
    DisposeInline(&s30);
    if (own_save) sub_140acf650(&sd0);
    if (check_mode != 0) {
        sub_140acf650(&s50);
        sub_140acf650(&s90);
        sub_140acf650(&sb0);
        sub_140acf650(&s70);
        ::remove(file->ptr);
    }
    char* db = self + 0xc8;
    sub_1405d0ce0(db, file);

    if (sub_140621c50() != 0) {
        RawString k;
        u8 al;
        sub_140075c40(&k, GB_GP(const char, 0x140bd66f0), &al);  // "desktop_hotkeys"
        char* v;
        {
            StrGuard g{&k};
            v = static_cast<char*>(sub_1405cf650(db, &k));
            g.armed = false;
        }
        sub_140acf650(&k);
        alignas(16) u8 hk[0x168];  // 15 x std::vector
        if (v != nullptr && F(i32, v, 0) == 2)
            sub_140326730(hk, v + 0x20);
        else
            sub_140322160(hk);
        char* dst = self + 0x1c0;
        for (u8* src = hk; src != hk + 0x168; src += 0x18, dst += 0x18) {
            u64 b = F(u64, src, 0), e = F(u64, src, 8), c = F(u64, src, 0x10);
            F(u64, src, 0) = 0;
            F(u64, src, 8) = 0;
            char* old = F(char*, dst, 0);
            char* oldcap = F(char*, dst, 0x10);
            F(u64, src, 0x10) = 0;
            F(u64, dst, 0x10) = c;
            F(u64, dst, 0) = b;
            F(u64, dst, 8) = e;
            if (old != nullptr) sub_140af1ff0(old, static_cast<u64>(oldcap - old));
        }
        for (u8* p = hk + 0x168; p != hk;) {
            p -= 0x18;
            char* b = F(char*, p, 0);
            if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, p, 0x10) - b));
        }
    }

    VariantRaw v;
    const char* const* names = GB_GP(const char* const, 0x140b9b110);  // sfx_vol, music_vol, graphic_detail
    for (int i = 0; i < 3; ++i) {
        InitTempVariant(&v, 1, 0x3f800000u);  // 1.0f
        DefaultVar(db, names[i], &v, false);
    }
    InitTempVariant(&v, 5, 60);
    F(char*, self, 0x120) = DefaultVar(db, GB_GP(const char, 0x140bd5d18), &v, true);  // "target_fps"

    char* sig = sub_140623680(F(void*, self, 0x120));
    {
        alignas(16) u64 bfn[4];
        bfn[0] = reinterpret_cast<u64>(GB_GP(char, 0x140bd6700)) | 1;
        bfn[1] = reinterpret_cast<u64>(GB_GP(char, 0x1401008c0));
        bfn[2] = 0;
        bfn[3] = reinterpret_cast<u64>(self);
        alignas(16) u64 slot[8];
        slot[0] = slot[1] = slot[2] = slot[3] = 0;
        {
            struct G {
                u64* fn;
                u64* slot;
                bool armed = true;
                ~G() {
                    if (!armed) return;
                    BoostFnDestroy(fn);
                    BoostFnDestroy(slot + 3);
                    sub_140078310(slot);
                }
            } g{bfn, slot};
            sub_14010e220(bfn, slot + 3);
            g.armed = false;
        }
        BoostFnDestroy(bfn);
        struct SlotGuard {
            u64* slot;
            bool armed = true;
            ~SlotGuard() {
                if (armed) sub_1400f9330(slot);
            }
        } gs{slot};
        sub_140001b10(slot, self);
        u64 conn[2];
        sub_14010eac0(conn, F(void*, sig, 8), slot);
        if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
        gs.armed = false;
        sub_1400f9330(slot);
    }
    sub_1401008c0(self, F(void*, self, 0x120));

    for (char* e = GB_GP(char, 0x140bd6820); e != GB_GP(char, 0x140bd68a0); e += 0x20) {
        InitTempVariant(&v, 5, 0);
        DefaultVar(db, F(const char*, e, 0x10), &v, false);
    }
    InitTempVariant(&v, 5, 0);
    DefaultVar(db, GB_GP(const char, 0x140bd5d23), &v, true);  // "skinColor"
    InitTempVariant(&v, 5, 0);
    DefaultVar(db, GB_GP(const char, 0x140bd5d2d), &v, true);  // "sendSkinColor"
    InitTempVariant(&v, 5, 1);
    DefaultVar(db, GB_GP(const char, 0x140bd5d3b), &v, true);  // "swearFilter"
    InitTempVariant(&v, 5, 0);
    DefaultVar(db, GB_GP(const char, 0x140bd5d47), &v, true);  // "Client"

    {
        RawString empty;
        empty.ptr = empty.buf;
        empty.buf[0] = 0;
        empty.len = 0;
        StrGuard ge{&empty};
        v.str.ptr = v.str.buf;
        v.str.buf[0] = 0;
        v.str.len = 0;
        v.type = 0;
        v.sig = nullptr;
        sub_140627e00(&v, &empty);
        DefaultVar(db, GB_GP(const char, 0x140bd5d4e), &v, true);  // "parentalpass"
        ge.armed = false;
        DisposeInline(&empty);
    }

    u32 tms = sub_1402e5240(db);
    {
        RawString k;
        u8 al;
        sub_140075c40(&k, GB_GP(const char, 0x140bd6740), &al);  // "touch_movement_scale"
        char* var;
        {
            StrGuard g{&k};
            var = sub_1405cfad0(db, &k);
            g.armed = false;
        }
        DisposeInline(&k);
        char* s = F(char*, var, 0x40);
        if (F(i32, var, 0) == 5) {
            F(u32, var, 0x10) = tms;
            if (s != nullptr) sub_140088ca0(F(void*, s, 8), var);
        } else {
            F(i32, var, 0) = 0;
            if (s != nullptr) {
                void* d = F(void*, F(char*, s, 0), 8);
                if (d == GB_GP(void, 0x14010ba20)) {
                    void* cnt = F(void*, s, 0x10);
                    F(void*, s, 0) = GB_GP(void, 0x140bd6720);
                    if (cnt != nullptr) sub_140001a90(cnt);
                    sub_140af1ff0(s, 0x18);
                } else {
                    reinterpret_cast<Fn1>(d)(s);
                }
                F(void*, var, 0x40) = nullptr;
            }
            F(i32, var, 0) = 5;
            F(u32, var, 0x10) = tms;
        }
    }
    {
        char* audio = static_cast<char*>(sub_14030d300());
        RawString k;
        u8 al;
        sub_140075c40(&k, GB_GP(const char, 0x140bd5d5b), &al);  // "sfx_vol"
        {
            StrGuard g{&k};
            char* var = sub_1405cfad0(db, &k);
            F(float, audio, 0x94) = VarGetFloat(var);
            g.armed = false;
        }
        DisposeInline(&k);
    }
    {
        void* audio = sub_14030d300();
        using SetF = void (*)(void*, float);
        SetF f = GB_VCALL(void(void*, float), audio, 0xc8);
        RawString k;
        u8 al;
        sub_140075c40(&k, GB_GP(const char, 0x140bd5d63), &al);  // "music_vol"
        {
            StrGuard g{&k};
            char* var = sub_1405cfad0(db, &k);
            float val = VarGetFloat(var);
            if (reinterpret_cast<void*>(f) != GB_GP(void, 0x1400014c0)) f(audio, val);
            g.armed = false;
        }
        DisposeInline(&k);
    }
}

}  // namespace gt::ui

GB_HOOK(0x1400fecc0, gt::ui::PlayAtPosA)
GB_HOOK(0x1400fed50, gt::ui::PlayAtPosB)
GB_HOOK(0x140101db0, gt::ui::SaveLocalOptions)
GB_HOOK(0x140102950, gt::ui::IsWindowFullscreenSet)
GB_HOOK(0x140102c10, gt::ui::RefreshMenuEntities)
GB_HOOK(0x140102c90, gt::ui::SetPageScroll)
GB_HOOK(0x140102dd0, gt::ui::CallWithString)
GB_HOOK(0x1401006c0, gt::ui::StoreClickedEntityName)
GB_HOOK(0x1401008c0, gt::ui::OnTargetFpsChanged)
GB_HOOK(0x140101df0, gt::ui::GetParentalPass)
GB_HOOK(0x1400fe8b0, gt::ui::OptionsMenuDtor)
GB_HOOK(0x1400fdec0, gt::ui::AboutOnButton)
GB_HOOK(0x1400fe6e0, gt::ui::AboutOnButtonClicked)
GB_HOOK(0x140101840, gt::ui::OptionsSetSliderVar)
GB_HOOK(0x140101b00, gt::ui::PlaceSkinSelectedMarker)
GB_HOOK(0x140102200, gt::ui::AddButtonBackground)
GB_HOOK(0x140102470, gt::ui::CreateOptionButton)
GB_HOOK(0x140102a00, gt::ui::SetFullscreenOption)
GB_HOOK(0x140105c90, gt::ui::SkinPageApply)
GB_HOOK(0x140105eb0, gt::ui::PopupOnButtonClicked)
GB_HOOK(0x1401054f0, gt::ui::OptionsOnInput)
GB_HOOK(0x140105860, gt::ui::OptionsOnBack)
GB_HOOK(0x140103f10, gt::ui::SendPointerRelease)
GB_HOOK(0x1401044c0, gt::ui::OptionsOnLinkButton)
GB_HOOK(0x140104e60, gt::ui::CreateScrollMenu)
GB_HOOK(0x140100b20, gt::ui::AddTouchSizeSlider)
GB_HOOK(0x140102eb0, gt::ui::OptionsMenuLoad)
