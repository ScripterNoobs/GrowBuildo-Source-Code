// Batch gt-0097 (work/batches.json index 96): gt-app functions
// 0x14018d670..0x14018f340 (world-select / start menu object, continued from
// gt-0096).  Translated from out/cache/text.dis with the ida-full Hex-Rays
// output as a guide.
//
// Menu object (opaque, accessed by offset; see gt-0096):
//   +0x88  root Entity* of the menu       +0xf8  Entity* (world name text source)
//   +0xe0  vector<{Entity*, ...}> (16-byte elements)
//   +0x234 u32 timer (GetTick)            +0x23c byte "closing"  +0x23d byte
//   +0x241 byte                           +0x268/+0x270 boost::signals2::connection
//   +0x288 Entity* "LuaWorldSelectMenu"   +0x290 Entity* (panel)  +0x298 Entity* (text input)
//   +0x2a0 boost::signals2::connection (text "onChanged")
//   +0x2b8 byte filter mode               +0x2b9 byte
// Variants are Proton Variant (0x48 bytes): +0 type, +0x10 m_var,
// +0x20 std::string, +0x40 change signal.  VariantList = 8 Variants.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using i16 = std::int16_t;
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

struct Vec2 {
    float x, y;
};
static_assert(sizeof(Vec2) == 8);

struct VariantRaw {
    u8 b[0x48];
};
struct alignas(16) VariantListRaw {
    VariantRaw v[8];
};
static_assert(sizeof(VariantListRaw) == 0x240);

}  // namespace

extern "C" {
// runtime
void* sub_140af2030(u64 size);                       // operator new
void sub_140af1ff0(void* p, u64 size);               // operator delete(void*, size_t)
void sub_140acf650(void* str);                       // string::_M_dispose
char* sub_140ad2550(void* str, u64* cap, u64 old);   // string::_M_create
void sub_140ad2440(void* dst, const void* src);      // string::_M_assign
void* sub_140ad0f30(void* str, const char* s, u64 n);  // string::_M_append
void sub_140ad27c0(void* dst, void* src);            // string(string&&)
void sub_140075c40(void* str, const char* s, void* alloc);  // string(const char*)
void sub_1400883a0(void* str, const char* s, u64 n);  // string::_M_construct(s, s+n)
bool sub_140076850(void* str, const char* s);        // string == const char*
// boost
void sub_140001a90(void* pi);                        // sp_counted_base::release()
void sub_140001ae0(void* pi);                        // sp_counted_base::weak_release()
void sub_140001bd0(void* lock);                      // ~garbage_collecting_lock
void sub_140b6df20(void* buf);                       // ~auto_buffer<shared_ptr<void>,10>
void sub_1400888e0(void* body, void* lock);          // connection_body_base::dec_slot_refcount
void sub_140006e40(void* conn);                      // connection::disconnect()
void sub_140001cf0(void* dst, void* src);            // connection assign (weak_ptr)
void sub_14010e220(void* fn, void* dst_fn);          // slot function from boost::function
void sub_14010eac0(void* conn_out, void* sig, void* slot);  // signal::connect
void sub_1400f9330(void* slot);                      // ~slot
void sub_140078310(void* vec);                       // ~vector<tracked variant>
// engine
char* sub_140008d50();                               // GetApp()
void sub_140088ca0(void* slots, void* variant);      // Variant onChanged(variant)
char* sub_1405cfad0(void* db, void* name);           // VariantDB::GetVar
char* sub_1405cff00(void* db, void* name);           // VariantDB::GetFunction
void sub_14008d190(void* sig, void* list);           // signal<void(VariantList*)> invoke
void sub_140622750(void* var);                       // Variant::~Variant
void sub_140627e00(void* var, void* value);          // Variant::Set
char* sub_140623680(void* var);                      // Variant::GetSigOnChanged
float* sub_140001db0(void* var);                     // Variant::GetVector2
void sub_1400072b0(void* list, void* v0, void* v1, void* v2);  // VariantList(v0, v1, v2)
void sub_1405f0550(void* entity);                    // Entity::~Entity
void sub_1405ea620(void* entity, void* name);        // Entity::Entity(name)
void sub_14008aa10(void* slot, void* entity);
void sub_1405f0840(void* parent, void* child);
void sub_1405f1340(void* entity);
void sub_1405ed760(void* entity, i32 v);
u32 sub_1400eeb70();                                 // GetTick
char* sub_140116440(void* entity);
void sub_1405fab70(void* entity, Vec2* v);
void sub_1405faa00(void* entity, Vec2* v);
void sub_1405fa930(Vec2* out, void* entity);         // GetSize2D
char* sub_1405f7010(void* parent, Vec2* pos, Vec2* size, u32 color);
char* sub_1405f69d0(void* parent, const char* name, u64 name_len, float f4, i32 i5, RawString* text,
                    float w, float h);
void sub_1405eb320(void* comp);                      // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                      // EntityComponent::~EntityComponent
void sub_1405e92c0(void* entity, void* comp);        // Entity::AddComponent
char* sub_1405e98f0(void* entity, void* name);       // Entity::GetComponentByName
bool sub_14063d270(void* obj, void* key, void* out_pair);
char* sub_14062d8d0(u32 font, void* fonts);
void sub_1405c8180(Vec2* out, void* font, void* text);
void sub_1405f2600(void* entity, u32 font, float scale);
void sub_140305160(const char* fmt, ...);            // log
void sub_140123d00(void* entity);
void sub_1405c0d60(const char* fmt, ...);            // log
void sub_140ae6750(void* node);                      // _List_node_base::_M_unhook
void sub_140ae6730(void* node, void* pos);           // _List_node_base::_M_hook
// menu (gt-0096)
void sub_140183450(void* self);
void sub_14018cb00(void* self);
void sub_140186fb0(void* self);
void sub_140185120(void* self, void* list);
void sub_140189160(void* self, void* strings);
void sub_14018e420(void* self);
}

namespace gt::ui {

namespace {

inline const char* Lit(u64 va) { return GB_GP(const char, va); }

// Local std::string built with string(const char*) and disposed with
// _M_dispose (also on unwind while `live`).
struct LStr {
    RawString s;
    bool live = false;
    void Make(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
        live = true;
    }
    void Dispose() {
        live = false;
        sub_140acf650(&s);
    }
    ~LStr() {
        if (live) sub_140acf650(&s);
    }
};

inline void VarSetU32(char* var, u32 v) {
    void* sig = F(void*, var, 0x40);
    F(i32, var, 0) = 5;
    F(u32, var, 0x10) = v;
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
}

inline void VarInitEmpty(u8* var) {
    F(u8*, var, 0x20) = var + 0x30;
    F(u64, var, 0x28) = 0;
    F(u8, var, 0x30) = 0;
    F(u64, var, 0x40) = 0;
}

// Destroys a VariantList's 8 Variants from the end (normal path and unwind).
struct ListGuard {
    VariantListRaw* l;
    bool live = true;
    void Destroy() {
        live = false;
        u8* p = l->v[8 - 1].b + 0x48;
        do {
            p -= 0x48;
            sub_140622750(p);
        } while (p != l->v[0].b);
    }
    ~ListGuard() {
        if (live) Destroy();
    }
};

// Three temporaries passed to VariantList(v0, v1, v2).
struct Temps3Guard {
    u8* a;
    u8* b;
    u8* c;
    bool live = true;
    void Destroy() {
        live = false;
        sub_140622750(c);
        sub_140622750(b);
        sub_140622750(a);
    }
    ~Temps3Guard() {
        if (live) Destroy();
    }
};

inline u32 SwapColor(u32 v) {
    v = __builtin_bswap32(v);
    return (v << 8) | (v >> 24);
}

// ---------------------------------------------------- boost helpers (gt-0004)

inline void BoostDestroy(void* pi) {
    auto destroy = GB_VCALL(void(void*), pi, 0x18);
    if (destroy == GB_FNP(void(void*), 0x1400014a0)) {
        GB_VCALL(void(void*), pi, 0x08)(pi);
    } else {
        destroy(pi);
    }
}

inline void BoostRelease(void* pi) {
    if (__atomic_sub_fetch(&F(i32, pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        if (__atomic_sub_fetch(&F(i32, pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) BoostDestroy(pi);
    }
}

struct GcLock {
    u8 storage[0xa0];
    u64 capacity;  // +0xa0
    char* buffer;  // +0xa8
    u64 size;      // +0xb0
    void* mutex;   // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

struct GcLockGuard {
    GcLock* lock;
    int state;
    ~GcLockGuard() {
        if (state == 1) {
            if (lock->buffer != nullptr) sub_140b6df20(lock);
        } else if (state == 2) {
            sub_140001bd0(lock);
        }
    }
};

inline void GcLockBufferDestroy(GcLock* lk) {
    char* buf = lk->buffer;
    if (buf == nullptr) return;
    if (lk->size != 0) {
        char* const stop = buf - 0x10;
        char* p = buf + (lk->size - 1) * 0x10;
        if (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p)) {
            do {
                void* pi = F(void*, p, 8);
                if (pi != nullptr) BoostRelease(pi);
                p -= 0x10;
            } while (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p));
            buf = lk->buffer;
        }
    }
    if (lk->capacity > 10) sub_140af1ff0(buf, lk->capacity << 4);
}

inline void UnlockAndDestroyNx(GcLock* lk) noexcept {
    void* m = lk->mutex;
    GB_VCALL(void(void*), m, 0x20)(m);
    GcLockBufferDestroy(lk);
}

inline void BoostReleaseNx(void* pi) noexcept { BoostRelease(pi); }

struct BoostReleaseGuard {
    void* pi;
    bool active;
    ~BoostReleaseGuard() {
        if (active) sub_140001a90(pi);
    }
};

// boost::function vtable pointer at fn+0: bit 0 = trivially copyable;
// manager (vtable+0) op 2 = destroy, called on the functor at fn+8.
inline void BoostFunctionDestroy(u8* fn) {
    u64 vt = F(u64, fn, 0);
    if (vt == 0 || (vt & 1) != 0) return;
    using Mgr = void (*)(void*, void*, int);
    Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ull);
    if (m != nullptr) m(fn + 8, fn + 8, 2);
}

// Send a VariantList(float f, Vector2(0), uint32 code) to sub_140185120.
void SendInput(char* self, float f, u32 code) {
    alignas(16) u8 v0[0x48];
    alignas(16) u8 v1[0x48];
    alignas(16) u8 v2[0x48];
    VarInitEmpty(v0);
    F(i32, v0, 0) = 1;
    F(float, v0, 0x10) = f;
    VarInitEmpty(v1);
    F(i32, v1, 0) = 3;
    F(u64, v1, 0x10) = 0;
    VarInitEmpty(v2);
    F(i32, v2, 0) = 5;
    F(u32, v2, 0x10) = code;
    VariantListRaw list;
    {
        Temps3Guard tg{v0, v1, v2};
        sub_1400072b0(&list, v0, v1, v2);
        tg.Destroy();
    }
    ListGuard lg{&list};
    sub_140185120(self, &list);
    lg.Destroy();
}

}  // namespace

// 0x14018d670: create / update / remove the "LuaWorldSelectMenu" world-name
// input panel.  Returns the menu entity (+0x288).
void* WorldSelect_UpdateNameInput(char* self, u8 enable, u8 filter_mode, char* info, void** owner) {
    char* menu = F(char*, self, 0x288);
    if (F(char*, self, 0x88) == nullptr || (static_cast<u8>(F(u8, self, 0x23c) ^ 1) & enable) == 0) {
        if (menu != nullptr) {
            sub_140183450(self);
            sub_14018cb00(self);
            sub_140006e40(self + 0x2a0);
            menu = F(char*, self, 0x288);
            F(u64, self, 0x298) = 0;
            F(u8, self, 0x2b8) = 0;
            F(u64, self, 0x288) = 0;
            F(u64, self, 0x290) = 0;
            if (menu != nullptr) {
                sub_1405f0550(menu);
                sub_140af1ff0(menu, 0xf8);
                menu = nullptr;
            }
        }
        return menu;
    }

    if (menu == nullptr) {
        sub_140183450(self);
        sub_14018cb00(self);
        void* ent = sub_140af2030(0xf8);
        struct DelGuard {
            void* p;
            bool live;
            ~DelGuard() {
                if (live) sub_140af1ff0(p, 0xf8);
            }
        } dg{ent, true};
        {
            LStr name;
            name.Make(Lit(0x140be62b7));  // "LuaWorldSelectMenu"
            sub_1405ea620(ent, &name.s);
            sub_14008aa10(self + 0x288, ent);
            dg.live = false;
            name.Dispose();
        }
    }
    if (F(u8, self, 0x2b8) == 1 && filter_mode == 0) {
        sub_140183450(self);
        sub_14018cb00(self);
    }
    F(u8, self, 0x2b8) = filter_mode;
    char* input = F(char*, self, 0x298);
    if (info == nullptr) {
        if (input != nullptr) {
            sub_140183450(self);
            sub_140006e40(self + 0x2a0);
            sub_1405f0840(F(void*, self, 0x288), F(void*, self, 0x290));
            F(u64, self, 0x290) = 0;
            F(u64, self, 0x298) = 0;
        }
        return F(void*, self, 0x288);
    }

    const float sx = static_cast<float>(*GB_G(i32*, 0x140d099a0));
    const float sy = static_cast<float>(*GB_G(i32*, 0x140d099b0));
    Vec2 pos;   // rsp+0x70
    Vec2 size;  // rsp+0x78
    size.x = static_cast<float>(F(double, info, 0x100)) * sx;
    size.y = static_cast<float>(F(double, info, 0x108)) * sy;
    pos.x = sx * static_cast<float>(F(double, info, 0xf0));
    pos.y = sy * static_cast<float>(F(double, info, 0xf8));
    const float w = size.x;
    const float h = size.y;

    if (input == nullptr) {
        Vec2 p2 = pos;
        Vec2 s2 = size;
        F(char*, self, 0x290) = sub_1405f7010(F(void*, self, 0x288), &p2, &s2, SwapColor(F(u32, info, 0x120)));
        {
            char* src = sub_140116440(F(void*, self, 0xf8));
            LStr key;
            key.Make(Lit(0x140be60b7));  // "text"
            char* v = sub_1405cfad0(src + 0x40, &key.s);
            LStr text;
            text.s.ptr = text.s.buf;
            sub_1400883a0(&text.s, F(const char*, v, 0x20), F(u64, v, 0x28));
            text.live = true;
            LStr name;
            name.Make(Lit(0x140be62ca));  // "LuaWorldName"
            F(char*, self, 0x298) =
                sub_1405f69d0(F(void*, self, 0x290), name.s.ptr, name.s.len, 0.0f, 0, &text.s, w, h);
            name.Dispose();
            text.Dispose();
            key.Dispose();
        }
        {
            LStr fn_name;
            fn_name.Make(Lit(0x140be6033));  // "OnInput"
            char* target = F(char*, self, 0x298);
            char* comp = static_cast<char*>(sub_140af2030(0xa8));
            struct CompGuard {
                char* c;
                int state;  // 1 = operator delete only, 2 = ~EntityComponent + delete
                ~CompGuard() {
                    if (state == 2) sub_1405ed160(c);
                    if (state != 0) sub_140af1ff0(c, 0xa8);
                }
            } cg{comp, 1};
            sub_1405eb320(comp);
            cg.state = 2;
            F(const void*, comp, 0) = GB_GP(const void, 0x140be65e0);  // FilterInputComponent vtable
            {
                LStr s;
                s.Make(Lit(0x140be62d7));  // "Filter"
                sub_140ad2440(comp + 0x18, &s.s);
                s.Dispose();
            }
            {
                LStr s;
                s.Make(Lit(0x140be62de));  // "functionName"
                char* v = sub_1405cfad0(comp + 0x40, &s.s);
                sub_140627e00(v, &fn_name.s);
                s.Dispose();
            }
            {
                LStr s;
                s.Make(Lit(0x140be62eb));  // "filterSetting"
                VarSetU32(sub_1405cfad0(comp + 0x40, &s.s), 0);
                s.Dispose();
            }
            sub_1405e92c0(target, comp);
            cg.state = 0;
            fn_name.Dispose();
        }
        char* tc = sub_140116440(F(void*, self, 0x298));
        char* db = tc + 0x40;
        {
            LStr s;
            s.Make(Lit(0x140be61e1));  // "borderColor"
            VarSetU32(sub_1405cfad0(db, &s.s), 0);
            s.Dispose();
        }
        {
            LStr s;
            s.Make(Lit(0x140be61ed));  // "filtering"
            VarSetU32(sub_1405cfad0(db, &s.s), 1);
            s.Dispose();
        }
        {
            LStr s;
            s.Make(Lit(0x140be61f7));  // "inputLengthMax"
            VarSetU32(sub_1405cfad0(db, &s.s), 0x20);
            s.Dispose();
        }
        {
            LStr key;
            key.Make(Lit(0x140be60b7));  // "text"
            char* sig = sub_140623680(sub_1405cfad0(db, &key.s));
            // boost::function0 bound to this menu (static vtable, trivially copyable)
            alignas(16) u8 fn[0x20];
            alignas(16) u8 slot[0x40];
            F(u64, slot, 0) = 0;
            F(u64, slot, 8) = 0;
            F(u64, slot, 0x10) = 0;
            F(u64, slot, 0x18) = 0;
            F(char*, fn, 8) = self;
            F(u64, fn, 0) = reinterpret_cast<u64>(GB_GP(char, 0x140be6600)) | 1;
            {
                struct SlotCtorGuard {
                    u8* fn;
                    u8* slot;
                    bool live;
                    ~SlotCtorGuard() {
                        if (!live) return;
                        BoostFunctionDestroy(fn);
                        BoostFunctionDestroy(slot + 0x18);
                        sub_140078310(slot);
                    }
                } scg{fn, slot, true};
                sub_14010e220(fn, slot + 0x18);
                scg.live = false;
            }
            BoostFunctionDestroy(fn);
            struct SlotGuard {
                u8* slot;
                bool live;
                ~SlotGuard() {
                    if (live) sub_1400f9330(slot);
                }
            } sg{slot, true};
            sub_14010eac0(fn, F(void*, sig, 8), slot);
            sg.live = false;
            sub_140006e40(self + 0x2a0);
            sub_140001cf0(self + 0x2a0, fn);
            if (F(void*, fn, 8) != nullptr) sub_140001ae0(F(void*, fn, 8));
            sub_1400f9330(slot);
            key.Dispose();
        }
    }

    sub_1405fab70(F(void*, self, 0x290), &pos);
    sub_1405faa00(F(void*, self, 0x290), &size);
    {
        char* panel = F(char*, self, 0x290);
        LStr s;
        s.Make(Lit(0x140be62f9));  // "color"
        VarSetU32(sub_1405cfad0(panel + 0x78, &s.s), SwapColor(F(u32, info, 0x120)));
        s.Dispose();
    }
    {
        char* in = F(char*, self, 0x298);
        LStr s;
        s.Make(Lit(0x140be62f9));  // "color"
        VarSetU32(sub_1405cfad0(in + 0x78, &s.s), SwapColor(F(u32, info, 0x11c)));
        s.Dispose();
    }
    char* tc = sub_140116440(F(void*, self, 0x298));
    u32 font_id = static_cast<u8>(sub_140076850(info + 0x128, Lit(0x140be62ff)));  // "large"
    if (F(u64, info, 0x148) != 0) {
        void* obj = *owner;
        if (obj != nullptr) {
            alignas(16) u64 pr[2] = {0, 0};
            if (sub_14063d270(obj, info + 0x150, pr)) {
                char** gp = GB_G(char**, 0x140d04f10);
                char* g = *gp;
                if (g != nullptr) {
                    char* m = F(char*, g, 0);
                    if (pr[1] == F(u64, m, 0xd8)) {
                        char* node = F(char*, m, 0x60);
                        if (node != nullptr) {
                            char* const header = m + 0x58;
                            char* best = header;
                            const u64 key = pr[0];
                            do {
                                char* l = F(char*, node, 0x10);
                                char* r = F(char*, node, 0x18);
                                if (F(u64, node, 0x20) < key) {
                                    node = r;
                                } else {
                                    best = node;
                                    node = l;
                                }
                            } while (node != nullptr);
                            if (best != header) {
                                u32 nv = static_cast<u32>(key * 3 + 0xfffd) + font_id;
                                if (key < F(u64, best, 0x20)) nv = font_id;
                                font_id = nv;
                            }
                        }
                    }
                }
            }
        }
    }
    char* app = sub_140008d50();
    char* font = sub_14062d8d0(font_id, app + 0x2c0);
    float lh;
    i16 fh = F(i16, font, 0x12);
    if (fh <= 1)
        lh = 1.0f;
    else
        lh = static_cast<float>(static_cast<i32>(fh));
    float measured;
    {
        LStr s;
        s.Make(Lit(0x140be60b7));  // "text"
        char* v = sub_1405cfad0(tc + 0x40, &s.s);
        Vec2 ext;
        sub_1405c8180(&ext, font, v + 0x20);
        measured = (1.0f < ext.x) ? ext.x : 1.0f;
        s.Dispose();
    }
    float t1 = (h - 6.0f) / lh;
    float t0 = w / (6.0f + measured);
    t1 = (t1 < 2.0f) ? t1 : 2.0f;
    float sc = (t0 < t1) ? t0 : t1;

    {
        LStr fs;
        fs.Make(Lit(0x140be6305));  // "font"
        char* fv = sub_1405cfad0(tc + 0x40, &fs.s);
        u32 cur;
        if (F(i32, fv, 0) != 0) {
            cur = F(u32, fv, 0x10);
        } else {
            void* sig = F(void*, fv, 0x40);
            F(i32, fv, 0) = 5;
            F(u32, fv, 0x10) = 0;
            cur = 0;
            if (sig != nullptr) {
                sub_140088ca0(F(void*, sig, 8), fv);
                cur = F(u32, fv, 0x10);
            }
        }
        const float scale = (0.001f < sc) ? sc : 0.001f;
        bool same = false;
        if (font_id == cur) {
            char* in = F(char*, self, 0x298);
            LStr s2;
            s2.Make(Lit(0x140be630a));  // "scale2d"
            float* p = sub_140001db0(sub_1405cfad0(in + 0x78, &s2.s));
            same = (scale == *p);
            s2.Dispose();
        }
        fs.Dispose();
        if (!same) sub_1405f2600(F(void*, self, 0x298), font_id, scale);
    }

    Vec2 cur_size;
    sub_1405fa930(&cur_size, F(void*, self, 0x298));
    if (!(w == cur_size.x) || !(h == cur_size.y)) sub_1405faa00(F(void*, self, 0x298), &size);

    u32 setting;
    if (F(u8, info, 0x125) != 0) {
        setting = 0;
        if (filter_mode != 0) goto have_setting;
    }
    setting = 1;
    sub_140183450(self);
have_setting:
    {
        LStr on_input;
        on_input.Make(Lit(0x140be6033));  // "OnInput"
        char* in = F(char*, self, 0x298);
        char* comp;
        {
            LStr pre;
            pre.Make(Lit(0x140be6312));  // "FilterComp"
            void* app_s = sub_140ad0f30(&pre.s, on_input.s.ptr, on_input.s.len);
            LStr full;
            sub_140ad27c0(&full.s, app_s);
            full.live = true;
            comp = sub_1405e98f0(in, &full.s);
            full.Dispose();
            pre.Dispose();
        }
        if (comp != nullptr) {
            LStr s;
            s.Make(Lit(0x140be62eb));  // "filterSetting"
            VarSetU32(sub_1405cfad0(comp + 0x40, &s.s), setting);
            s.Dispose();
        } else {
            sub_140305160(Lit(0x140be631d), on_input.s.ptr);  // "Warning: Can't find filter %s"
        }
        on_input.Dispose();
    }
    return F(void*, self, 0x288);
}

// 0x14018e420: start the "WorldSelectDeleting" close of the world-select menu.
void WorldSelect_BeginDelete(char* self) {
    if (F(void*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    sub_140183450(self);
    sub_14018cb00(self);
    sub_140186fb0(self);
    const bool has = F(void*, self, 0x288) != nullptr;
    F(u8, self, 0x2b9) = has;
    if (has) {
        sub_140183450(self);
        sub_14018cb00(self);
        sub_140006e40(self + 0x2a0);
        char* menu = F(char*, self, 0x288);
        F(u64, self, 0x298) = 0;
        F(u8, self, 0x2b8) = 0;
        F(u64, self, 0x288) = 0;
        F(u64, self, 0x290) = 0;
        if (menu != nullptr) {
            sub_1405f0550(menu);
            sub_140af1ff0(menu, 0xf8);
        }
    }
    F(u8, self, 0x23c) = 1;
    F(u8, self, 0x241) = 1;
    u32 t = sub_1400eeb70();
    char* root = F(char*, self, 0x88);
    F(u32, self, 0x234) = t;
    sub_1405f1340(root);
    sub_1405ed760(F(void*, self, 0x88), 0);
    char* r = F(char*, self, 0x88);
    LStr tmp;
    u64 cap = 0x13;
    tmp.s.ptr = tmp.s.buf;
    char* p = sub_140ad2550(&tmp.s, &cap, 0);
    tmp.s.ptr = p;
    tmp.s.cap = cap;
    std::memcpy(p, "WorldSelectDeleting", 0x13);
    tmp.s.ptr[cap] = 0;
    tmp.s.len = cap;
    tmp.live = true;
    sub_140ad2440(r + 0x28, &tmp.s);
    tmp.live = false;
    if (tmp.s.ptr != tmp.s.buf) sub_140af1ff0(tmp.s.ptr, tmp.s.cap + 1);
}

// 0x14018e5a0: forward an input event (string payload) as
// VariantList(float 8.0, Vector2(0), Variant(payload)) when the focused
// entity is the global focus entity.
void WorldSelect_ForwardInput(char* self, void* payload) {
    char* focus;
    if (F(void*, self, 0x288) != nullptr)
        focus = F(char*, self, 0x298);
    else
        focus = F(char*, self, 0xf8);
    if (F(void*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0 || focus == nullptr) return;
    if (focus != *GB_G(char**, 0x140d09970)) return;

    alignas(16) u8 v0[0x48];
    alignas(16) u8 v1[0x48];
    alignas(16) u8 v2[0x48];
    VarInitEmpty(v0);
    F(i32, v0, 0) = 1;
    F(float, v0, 0x10) = 8.0f;
    VarInitEmpty(v1);
    F(i32, v1, 0) = 3;
    F(u64, v1, 0x10) = 0;
    VarInitEmpty(v2);
    F(i32, v2, 0) = 0;
    VariantListRaw list;
    {
        struct G {
            u8* a;
            u8* b;
            u8* c;
            int state;  // 1: c only has its string; 2: c is a full Variant
            ~G() {
                if (state == 0) return;
                if (state == 1)
                    sub_140acf650(c + 0x20);
                else
                    sub_140622750(c);
                sub_140622750(b);
                sub_140622750(a);
            }
        } g{v0, v1, v2, 1};
        sub_140627e00(v2, payload);
        g.state = 2;
        sub_1400072b0(&list, v0, v1, v2);
        g.state = 0;
        sub_140622750(v2);
        sub_140622750(v1);
        sub_140622750(v0);
    }
    ListGuard lg{&list};
    sub_140185120(self, &list);
    lg.Destroy();
}

// 0x14018e7f0: key handling of the world-select menu.
void WorldSelect_OnKey(char* self, i32 key) {
    if (F(void*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    char* g;
    bool esc;
    if (F(void*, self, 0x288) != nullptr) {
        char* in = F(char*, self, 0x298);
        if (in != nullptr) {
            g = *GB_G(char**, 0x140d09970);
            if (in == g) goto focused;
        }
        esc = key == 0x1b;
        if (F(u8, self, 0x2b8) != 0) {
            if (key == 0x1b) {
                F(u8, self, 0x23d) = 1;
                return;
            }
            if (key != 0xd && !esc) return;
            if (key == 8) {
                SendInput(self, 6.0f, 8);
                return;
            }
            SendInput(self, 6.0f, 0xd);
            return;
        }
    } else {
        char* src = F(char*, self, 0xf8);
        if (src != nullptr) {
            g = *GB_G(char**, 0x140d09970);
            if (src == g) goto focused;
        }
        esc = key == 0x1b;
    }
    if (key != 0xd && !esc) return;
    if (key == 8) {
        SendInput(self, 6.0f, 8);
        return;
    }
    if (key == 0x1b) {
        SendInput(self, 6.0f, 500000);
        return;
    }
    SendInput(self, 6.0f, 0xd);
    return;

focused: {
    VariantListRaw list;
    for (int i = 0; i < 8; ++i) {
        u8* e = list.v[i].b;
        F(i32, e, 0) = 0;
        VarInitEmpty(e);
    }
    {
        ListGuard lg{&list};
        {
            LStr s;
            s.Make(Lit(0x140be6266));  // "OnUpdate"
            char* fn = sub_1405cff00(g + 0x78, &s.s);
            sub_14008d190(F(void*, fn, 0x18), &list);
            s.Dispose();
        }
        lg.Destroy();
    }
    if (key == 0x1b) {
        sub_140183450(self);
        return;
    }
    if (F(void*, self, 0x288) != nullptr && F(u8, self, 0x2b8) != 0) {
        if (key == 0x40000058 || key == 0xd) {
            struct Pair {
                RawString a;
                RawString b;
            } pr;
            static_assert(sizeof(Pair) == 0x40);
            struct PairGuard {
                Pair* p;
                int state;  // 1: a, 2: a+b
                ~PairGuard() {
                    if (state == 2) sub_140acf650(&p->b);
                    if (state != 0) sub_140acf650(&p->a);
                }
            } pg{&pr, 0};
            char alloc;
            sub_140075c40(&pr.a, Lit(0x140be612d), &alloc);  // "join"
            pr.b.ptr = pr.b.buf;
            pr.b.buf[0] = 0;
            pr.b.len = 0;
            pg.state = 2;
            sub_140189160(self, &pr);
            pg.state = 0;
            sub_140acf650(&pr.b);
            sub_140acf650(&pr.a);
            return;
        }
    } else {
        if (key == 0xd) {
            SendInput(self, 6.0f, 0xd);
            return;
        }
    }
    if (key != 8) return;
    SendInput(self, 6.0f, 8);
}
}

// 0x14018ee10: close the menu: begin delete, disconnect the connection at
// +0x268 (boost::signals2::connection::disconnect inlined), clear flags.
void WorldSelect_Close(char* self) {
    sub_14018e420(self);
    void* pi = F(void*, self, 0x270);
    if (pi != nullptr) {
        i32* use = &F(i32, pi, 8);
        i32 v = *reinterpret_cast<volatile i32*>(use);
        bool locked = false;
        while (v != 0) {
            if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                locked = v != 0;
                break;
            }
        }
        if (locked) {
            void* body = F(void*, self, 0x268);
            if (body == nullptr) {
                sub_140001a90(pi);
            } else {
                {
                    BoostReleaseGuard rg{pi, true};
                    GcLock lk;
                    lk.mutex = body;
                    lk.buffer = reinterpret_cast<char*>(lk.storage);
                    lk.capacity = 10;
                    lk.size = 0;
                    {
                        GcLockGuard guard{&lk, 1};
                        GB_VCALL(void(void*), body, 0x18)(body);  // lock
                        guard.state = 2;
                        if (F(u8, body, 0x18) != 0) {
                            F(u8, body, 0x18) = 0;
                            sub_1400888e0(body, &lk);
                        }
                        guard.state = 0;
                    }
                    UnlockAndDestroyNx(&lk);
                    rg.active = false;
                }
                BoostReleaseNx(pi);
            }
        }
    }
    F(u8, self, 0x241) = 0;
    F(u8, self, 0x23d) = 0;
}

// 0x14018f040: refresh draw order of the menu's entities; move the panel
// (+0x290) to the end of the menu's child list; raise "DialogParent" children.
void WorldSelect_RaiseEntities(char* self) {
    {
        char** it = F(char**, self, 0xe0);
        char** end = F(char**, self, 0xe8);
        while (end != it) {
            char* e = *it;
            it += 2;
            sub_140123d00(e);
        }
    }
    char* menu = F(char*, self, 0x288);
    if (menu == nullptr) {
        if (F(u8, self, 0x2b9) != 0) return;
        sub_140123d00(F(void*, self, 0x88));
        return;
    }
    char* panel = F(char*, self, 0x290);
    if (panel != nullptr && panel != F(char*, F(char*, menu, 0x50), 0x10)) {
        char* const head = menu + 0x48;
        char* n = F(char*, menu, 0x48);
        while (n != head && F(char*, n, 0x10) != panel) n = F(char*, n, 0);
        if (n == head) {
            sub_1405c0d60(Lit(0x140be6340));  // "Unable to find entity to remove"
        } else {
            F(u64, menu, 0x58) -= 1;
            sub_140ae6750(n);
            sub_140af1ff0(n, 0x18);
            char* nn = static_cast<char*>(sub_140af2030(0x18));
            F(char*, nn, 0x10) = panel;
            sub_140ae6730(nn, head);
            F(u64, menu, 0x58) += 1;
        }
        menu = F(char*, self, 0x288);
    }
    sub_140123d00(menu);
    char* root = F(char*, self, 0x88);
    char* const head = root + 0x48;
    for (char* n = F(char*, root, 0x48); head != n; n = F(char*, n, 0)) {
        char* child = F(char*, n, 0x10);
        RawString name;
        name.ptr = name.buf;
        u64 len = F(u64, child, 0x30);
        const char* src = F(const char*, child, 0x28);
        u64 cap = len;
        char* dst = name.buf;
        if (len > 0xf) {
            dst = sub_140ad2550(&name, &cap, 0);
            name.ptr = dst;
            name.cap = cap;
        }
        if (cap == 0)
            *dst = *src;
        else
            std::memcpy(dst, src, cap + 1);  // 0x1409e1470 = memcpy
        name.len = cap;
        const bool hit = cap == 0xc && F(u64, name.ptr, 0) == 0x6150676f6c616944ull &&  // "DialogPa"
                         F(u32, name.ptr, 8) == 0x746e6572u;                            // "rent"
        if (name.ptr != name.buf) sub_140af1ff0(name.ptr, name.cap + 1);
        if (hit) sub_140123d00(child);
    }
}

// 0x14018f280: raise the entities referenced by the vector at +0xa0 and +0x90.
void WorldSelect_RaiseRefs(char* self) {
    char** it = F(char**, self, 0xa0);
    char** end = F(char**, self, 0xa8);
    for (; end != it; it += 2) {
        char** ref = reinterpret_cast<char**>(*it);
        if (ref != nullptr && *ref != nullptr) sub_140123d00(*ref);
    }
    char** ref = F(char**, self, 0x90);
    if (ref != nullptr && *ref != nullptr) sub_140123d00(*ref);
}

// 0x14018f300 / 0x14018f340: std::function _M_manager of two empty, locally
// stored lambdas (op 0 = type_info, 1 = functor pointer, 2 = clone).
u64 LambdaManager_14018f300(void** dst, void** src, i32 op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140be7d90);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

u64 LambdaManager_14018f340(void** dst, void** src, i32 op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140be7d80);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

}  // namespace gt::ui

GB_HOOK(0x14018d670, gt::ui::WorldSelect_UpdateNameInput)
GB_HOOK(0x14018e420, gt::ui::WorldSelect_BeginDelete)
GB_HOOK(0x14018e5a0, gt::ui::WorldSelect_ForwardInput)
GB_HOOK(0x14018e7f0, gt::ui::WorldSelect_OnKey)
GB_HOOK(0x14018ee10, gt::ui::WorldSelect_Close)
GB_HOOK(0x14018f040, gt::ui::WorldSelect_RaiseEntities)
GB_HOOK(0x14018f280, gt::ui::WorldSelect_RaiseRefs)
GB_HOOK(0x14018f300, gt::ui::LambdaManager_14018f300)
GB_HOOK(0x14018f340, gt::ui::LambdaManager_14018f340)
