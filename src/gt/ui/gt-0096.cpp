// Batch gt-0096 (work/batches.json index 95): gt-app functions
// 0x1401837b0..0x14018d290 (world-select / start menu object and helpers).
// Translated from the original disassembly (rebuild-asm/text/chunks/140181a40.asm,
// out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// Menu object (opaque, accessed by offset):
//   +0x80  VariantDB* (shared prefs, "lastworld")
//   +0x88  root Entity* of the menu
//   +0x108 Entity* (popup anchor)
//   +0x23c byte  "closing" flag
//   +0x250/+0x254/+0x258 counters
// Entities are 0xf8 bytes (dtor sub_1405f0550), name std::string at +0x28,
// child std::list at +0x48, VariantDB at +0x78.
// std::function<> locals are 0x20 bytes: functor storage (16), manager,
// invoker; the lambdas here capture the menu `this` (plus 8 zero bytes).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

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

using Fn1 = void (*)(void*);
using FnMgr = void (*)(void*, void*, int);

}  // namespace

extern "C" {
// runtime
void* sub_140af2030(u64 size);                                   // operator new
void sub_140af1ff0(void* p, u64 size);                           // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
char* sub_140ad2550(void* str, u64* cap, u64 old);               // string::_M_create
void sub_140ad2440(void* dst, const void* src);                  // string::_M_assign
// engine
char* sub_140008d50();                                           // GetApp()
void sub_140088ca0(void* slots, void* variant);                  // Variant onChanged(variant)
char* sub_1405cfad0(void* db, void* name);                       // VariantDB::GetVar
char* sub_1405e9310(void* parent, void* name);                   // GetEntityByName
void sub_1405f3410(void* ent, i32 a, i32 b, u32 c);
u32 sub_1405bf190();
void sub_1405f3ae0(void* ent, i32 a2, i32 a3, i32 a4, u32 a5);
void sub_1405f3f70(void* ent, i32 a2, u32 a3);
void sub_1405fa930(Vec2* out, void* entity);                     // GetSize2D
void sub_1405faaa0(Vec2* out, void* entity);                     // GetPos2D
u32 sub_1405f3040(void* entity);
void sub_1405c0e40(Vec2* out, Vec2* in, u32 v);
char* sub_140116440(void* p);
void sub_14074ab80(void* p, void* fns);
void sub_140183450(void* self);
// lambda invokers / managers (std::function internals of this file's lambdas)
void sub_14018fd30(void* fn, u8* a, i32* b, i32* c, float* d);
void sub_14018fd90(void* fn);
void sub_140198a10(void* fn, u8* a, i32* b);
void sub_14018f380(void* d, void* s, int op);
void sub_14018f3c0(void* d, void* s, int op);
void sub_14018f400(void* d, void* s, int op);
void sub_14018f440();
void sub_14018f4a0();
void sub_14018fda0();
void sub_14018fd10();
void sub_14018ff20();
void sub_14018f460(void* d, void* s, int op);
void sub_14018f4c0(void* d, void* s, int op);
void sub_14018f500(void* d, void* s, int op);
void sub_14018f540(void* d, void* s, int op);
void sub_14018f580(void* d, void* s, int op);
void sub_14018f5c0();
void sub_14018f620();
void sub_14018fe60();
void sub_14018fd20();
void sub_14018ff30();
void sub_14018ff40(void* fn, RawString* s);
void sub_140198ab0(void* fn, u8* a, i32* b, i32* c);
void sub_14018f5e0(void* d, void* s, int op);
void sub_14018f640(void* d, void* s, int op);
void sub_14018f680(void* d, void* s, int op);
void sub_14018f6c0(void* d, void* s, int op);
void sub_14018f700(void* d, void* s, int op);
void sub_14018f740(void* d, void* s, int op);
void sub_14018f780(void* d, void* s, int op);
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void sub_140001a90(void* ctrl);                                  // sp_counted_base::release
void sub_1400014a0(void* ctrl);                                  // sp_counted_base::destroy (default)
void sub_140077ce0(void* ctrl);                                  // _M_release_last_use_cold
void sub_140006e40(void* p);
void sub_1405f0840(void* list, void* entity);
void sub_1405f0550(void* entity);                                // Entity::~Entity
void sub_140ae6750(void* node);                                  // _List_node_base::_M_unhook
void sub_140749740(void* out, void* name);
void sub_14018d290(void* self, void* name);
void sub_14018cb00(void* self);
void sub_14018a000(void* self, u32 flag, RawString* world);
RawString* sub_140ad2390(void* str, const char* s, u64 n);       // _M_append
RawString* sub_140acf670(void* str, u64 pos, u64 n1, const char* s, u64 n2);  // _M_replace
[[noreturn]] void sub_140b99a30(const char* what);               // __throw_length_error
void sub_140ad2260(void* str, u64 n);                            // string::reserve
void sub_140001520(void* out, i32 v);                            // std::to_string(int)
void sub_1405c79c0(void* ctx, float* out_rect, const char* text, u64 len, float scale);
char* sub_14017f400(void* self, void* name, const char* text, u64 len, Vec2* pos, i32 a6, float scale);
char* sub_14017f070(void* self, void* btn, void* name, float a4, u32 a5, u32 a6, float a7);
u32 sub_14075f4c0(void* rng, u32 lo, i32 hi);
float sub_14075f560(void* rng, float lo, float hi);
void sub_1405edd80(void* ent, float a2, u32 a3);
void sub_1405ee3e0(void* ent, i32 a2, i32 a3, u32 a4);
void sub_140001e00(void* p);
void sub_1401853f0(void* self);
void sub_140627e00(void* var, void* str);                        // Variant::Set(string)
char* sub_1405cf700(void* db, void* key, void* var);             // VariantDB::GetVarWithDefault
void sub_140622750(void* var);                                   // Variant::~Variant
void sub_1400859a0(void* vec);                                   // ~vector<entry 0x50>
void sub_1400883a0(void* str, const char* s, u64 n);             // string _M_construct(s, n)
void sub_140075c40(void* str, const char* s, void* alloc);       // string(const char*, alloc)
void sub_1405ec030(void* entity, void* fn, void* var, void* name);
void sub_14074a940(void* out);
void sub_1405f30f0(void* entity, void* text);                    // set text
u32 sub_140076850(const void* str, const char* s);               // string == const char* (al)
char* sub_1405e98f0(void* entity, void* name);                   // GetComponentByName
u64 sub_140a3ab00(void* str, i32 ch, u64 pos);                   // string::find(char, pos)
void sub_140408940(void* out);
void sub_140821370(void* p);
void sub_1401bc670(void* p);
void sub_140190250(void* vec, void* val);                        // vector<shared_ptr>::_M_realloc_insert
void sub_14074a800(void* out, const void* src);
void sub_14074af70(void* name, void* fn);
u8 sub_140089620(const void* a, const void* b);                  // string ==
void sub_140ad25d0(void* str, u64 pos, u64 len1, const char* s, u64 len2);  // _M_mutate
i32 sub_140158f90(const char* p, u64 n, u64 pos, u64 n1, const char* s);   // compare
void sub_140a3af40(void* out, void* str, u64 pos, u64 n);         // substr
u32 sub_1400eeb70();                                             // tick count (ms)
void sub_14018f300(void* d, void* s, int op);
void sub_14018fcf0();
void sub_14018f340(void* d, void* s, int op);
void sub_14018fd00();
void sub_140184660(void* self, void* arg2, void* target);
void sub_140184b70(void* self, void* target);
void sub_1401865d0(void* self, void* name, i32 mode);
void sub_140188f00(void* self, void* s);
void* sub_140af2030(u64 size);
void sub_1405ea620(void* entity, void* name);                    // Entity::Entity(name)
void sub_140ae6730(void* node, void* pos);                       // _List_node_base::_M_hook
void sub_1400aaf90(void* src, void* dst);                        // boost::function assign
void sub_14008a020(void* out, void* signal, void* slot);         // signal.connect(slot)
void sub_140001cf0(void* conn, void* src);                       // connection assign
void sub_140001ae0(void* pi);                                    // weak_release
void sub_140003e80(void* slot);                                  // ~slot
void sub_140078310(void* vec);                                   // ~vector<tracked variant>
void sub_14008c2e0(void* pi);                                    // weak_release (landing pads)
void sub_140186fb0(void* self);
float sub_1405c47e0(float v);                                    // iPhoneMapY
char* sub_1405f63c0(void* parent, const char* name, u64 len, float x, float y, RawString* text);
void sub_1405f2ba0(u32* out_a, float* out_b, float v);
void sub_1405f2600(void* entity, u32 a2, float a3);
void sub_1405f48b0(void* ent, i32 a, i32 b, i32 c, RawString* s);
char* sub_1405f7010(void* parent, Vec2* pos, Vec2* size, i32 v);
u64 sub_1405e9a20(void* parent, void* child);
void sub_1405ee5e0(void* ent, i32 ms, i32 a3, float a4, u32 t);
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

// SSO literal (n <= 15) into a local string.
inline void InitSso(RawString* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->len = n;
}

inline void VarChanged(char* var) {
    char* sig = F(char*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
}

// std::function<> object: destroyed through its manager (op 3 = destroy).
struct StdFn {
    void* cap0;
    void* cap1;
    FnMgr mgr;
    void* inv;
    ~StdFn() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(StdFn) == 0x20);

template <class Sig>
inline Sig Inv(const StdFn& f) {
    return reinterpret_cast<Sig>(f.inv);
}

// Result of sub_140749740 / the menu's "selected world" at +0x138 (0x40 bytes):
// name string, flag byte, vector of 0x50-byte records (two strings each).
struct WorldEntry {
    RawString name;  // +0x00
    u8 flag;         // +0x20
    u8 unknown_21[7];
    char* vbegin;    // +0x28
    char* vend;      // +0x30
    char* vcap;      // +0x38
};
static_assert(offsetof(WorldEntry, flag) == 0x20);
static_assert(offsetof(WorldEntry, vbegin) == 0x28);
static_assert(sizeof(WorldEntry) == 0x40);

// Inlined ~vector of 0x50-byte records (strings at +0 and +0x20).
inline void DestroyRecs50(char* b, char* e, char* cap) {
    for (char* it = b; it != e; it += 0x50) {
        DisposeInline(reinterpret_cast<RawString*>(it + 0x20));
        DisposeInline(reinterpret_cast<RawString*>(it));
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(cap - b));
}

// Landing pad of a local WorldEntry: ~vector (sub_1400859a0) then ~string.
struct EntryGuard {
    WorldEntry* e;
    bool armed = true;
    ~EntryGuard() {
        if (armed) {
            sub_1400859a0(&e->vbegin);
            sub_140acf650(&e->name);
        }
    }
};

// Normal-path destructor of a local WorldEntry.
inline void EntryDestroy(WorldEntry* e) {
    char* b = e->vbegin;
    char* en = e->vend;
    if (en != b) {
        for (char* it = b; it != en; it += 0x50) {
            DisposeInline(reinterpret_cast<RawString*>(it + 0x20));
            DisposeInline(reinterpret_cast<RawString*>(it));
        }
        b = e->vbegin;
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(e->vcap - b));
    DisposeInline(&e->name);
}

// libstdc++ basic_string move-assignment (inlined form used here).
inline void StrMoveAssign(RawString* d, RawString* s) {
    char* dp = d->ptr;
    if (dp == d->buf) {
        if (s->ptr != s->buf) {
            d->ptr = s->ptr;
            d->len = s->len;
            d->cap = s->cap;
            s->ptr = s->buf;
            s->buf[0] = 0;
            s->len = 0;
            return;
        }
    } else if (s->ptr != s->buf) {
        u64 old_cap = d->cap;
        d->ptr = s->ptr;
        d->len = s->len;
        d->cap = s->cap;
        if (dp != nullptr) {
            s->ptr = dp;
            s->cap = old_cap;
        } else {
            s->ptr = s->buf;
        }
        s->ptr[0] = 0;
        s->len = 0;
        return;
    }
    u64 n = s->len;
    if (n != 0) {
        if (n == 1)
            dp[0] = s->buf[0];
        else
            std::memcpy(dp, s->buf, n);
        n = s->len;
        dp = d->ptr;
    }
    dp[n] = 0;
    d->len = n;
    s->ptr[0] = 0;
    s->len = 0;
}

// *(WorldEntry*)(self + 0x138) = std::move(*src) (inlined in 0x140183d00 and
// 0x14018d290): string, flag, then the vector swap with old-record destruction.
inline void EntryMoveInto(char* self, WorldEntry* src) {
    WorldEntry* d = reinterpret_cast<WorldEntry*>(self + 0x138);
    StrMoveAssign(&d->name, &src->name);
    d->flag = src->flag;
    char* ob = d->vbegin;
    char* oe = d->vend;
    char* oc = d->vcap;
    d->vbegin = src->vbegin;
    d->vend = src->vend;
    d->vcap = src->vcap;
    src->vcap = nullptr;
    src->vbegin = nullptr;
    src->vend = nullptr;
    DestroyRecs50(ob, oe, oc);
}

// Inlined sp_counted_base weak release at +0xc with destroy dispatch.
inline void SpWeakRelease(char* pi) {
    if (pi != nullptr && __atomic_sub_fetch(&F(i32, pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        char* vt = F(char*, pi, 0);
        void* d = F(void*, vt, 0x18);
        if (d == GB_GP(void, 0x1400014a0))
            F(Fn1, vt, 8)(pi);
        else
            reinterpret_cast<Fn1>(d)(pi);
    }
}

// delete Entity (unique_ptr<Entity> reset).
inline void DeleteEntity(char* e) {
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}

// Two temporary strings ("pos2d", "OnInput") and sub_1405ec030(target, ...).
inline void SendOnInput(char* target, char* var) {
    RawString pos, fn;
    u8 a1, a2;
    sub_140075c40(&pos, GB_GP(const char, 0x140be602d), &a1);
    StrGuard pg{&pos};
    sub_140075c40(&fn, GB_GP(const char, 0x140be6033), &a2);
    StrGuard fg{&fn};
    sub_1405ec030(target, &fn, var, &pos);
    fg.armed = false;
    DisposeInline(&fn);
    pg.armed = false;
    DisposeInline(&pos);
}

// db->GetVar(std::string(lit)) = *(string*)val   (Variant::Set(string)).
inline void StoreStringVar(char* db, const char* lit_orig, void* val) {
    RawString tmp;
    u8 alloc;
    sub_140075c40(&tmp, lit_orig, &alloc);
    StrGuard tg{&tmp};
    char* v = sub_1405cfad0(db, &tmp);
    sub_140627e00(v, val);
    tg.armed = false;
    DisposeInline(&tmp);
}

}  // namespace

namespace gt::ui {

// 0x1401837b0: destructor of the world-select menu object.
void sub_1401837b0(char* self) {
    sub_140183450(self);
    char** p90 = F(char**, self, 0x90);
    if (p90 != nullptr && *p90 != nullptr) {
        char* app = sub_140008d50();
        sub_1405f0840(app + 0x8b8, *F(char**, self, 0x90));
    }
    void* c98 = F(void*, self, 0x98);
    F(void*, self, 0x90) = nullptr;
    F(void*, self, 0x98) = nullptr;
    if (c98 != nullptr) sub_1400057b0(c98);
    {
        char* it = F(char*, self, 0xa0);
        char* end = F(char*, self, 0xa8);
        for (; end != it; it += 0x10) {
            if (*F(char**, it, 0) == nullptr) continue;
            char* app = sub_140008d50();
            char* head = app + 0x900;
            char* node = F(char*, app, 0x900);
            if (head == node) continue;
            char* ent = *F(char**, it, 0);
            while (ent != F(char*, node, 0x10)) {
                node = F(char*, node, 0);
                if (head == node) goto next;
            }
            F(u64, app, 0x910) -= 1;
            sub_140ae6750(node);
            sub_140af1ff0(node, 0x18);
            if (ent != nullptr) DeleteEntity(ent);
        next:;
        }
    }
    sub_140006e40(self + 0x2a0);
    SpWeakRelease(F(char*, self, 0x2a8));
    if (F(char*, self, 0x288) != nullptr) DeleteEntity(F(char*, self, 0x288));
    sub_140006e40(self + 0x278);
    SpWeakRelease(F(char*, self, 0x280));
    sub_140006e40(self + 0x268);
    SpWeakRelease(F(char*, self, 0x270));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x1f8));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x1d8));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x1b8));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x198));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x178));
    {
        char* end = F(char*, self, 0x168);
        char* b = F(char*, self, 0x160);
        if (end != b) {
            for (char* it = b; it != end; it += 0x50) {
                DisposeInline(reinterpret_cast<RawString*>(it + 0x20));
                DisposeInline(reinterpret_cast<RawString*>(it));
            }
            b = F(char*, self, 0x160);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, self, 0x170) - b));
    }
    DisposeInline(reinterpret_cast<RawString*>(self + 0x138));
    {
        char* b = F(char*, self, 0x120);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, self, 0x130) - b));
    }
    {
        char* end = F(char*, self, 0xe8);
        char* it = F(char*, self, 0xe0);
        if (end != it) {
            for (; it != end; it += 0x10) {
                char* e = F(char*, it, 0);
                if (e != nullptr) DeleteEntity(e);
            }
            it = F(char*, self, 0xe0);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(F(char*, self, 0xf0) - it));
    }
    DisposeInline(reinterpret_cast<RawString*>(self + 0xc0));
    {
        char* end = F(char*, self, 0xa8);
        char* it = F(char*, self, 0xa0);
        if (end != it) {
            for (; it != end; it += 0x10) {
                char* ctrl = F(char*, it, 8);
                if (ctrl == nullptr) continue;
                if (F(u64, ctrl, 8) == 0x100000001ull) {
                    F(u64, ctrl, 8) = 0;
                    F(Fn1, F(char*, ctrl, 0), 0x10)(ctrl);
                    F(Fn1, F(char*, ctrl, 0), 0x18)(ctrl);
                } else if (__atomic_sub_fetch(&F(i32, ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
                    sub_140077ce0(ctrl);
                }
            }
            it = F(char*, self, 0xa0);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(F(char*, self, 0xb0) - it));
    }
    if (F(void*, self, 0x98) != nullptr) sub_1400057b0(F(void*, self, 0x98));
    if (F(char*, self, 0x88) != nullptr) DeleteEntity(F(char*, self, 0x88));
    {
        char* vt = *GB_GP(char*, 0x140d08c20);
        void* c = F(void*, self, 0x78);
        F(char*, self, 0x68) = vt + 0x10;
        if (c != nullptr) sub_140001a90(c);
    }
    if (F(FnMgr, self, 0x58) != nullptr) F(FnMgr, self, 0x58)(self + 0x48, self + 0x48, 3);
    if (F(FnMgr, self, 0x38) != nullptr) F(FnMgr, self, 0x38)(self + 0x28, self + 0x28, 3);
    {
        char* vt = *GB_GP(char*, 0x140d08af0);
        void* c = F(void*, self, 0x20);
        F(char*, self, 0x10) = vt + 0x10;
        if (c != nullptr) sub_140001a90(c);
    }
    if (F(void*, self, 8) != nullptr) sub_140001a90(F(void*, self, 8));
}

// 0x140183d00: select world `name` (rebuilds the menu unless it is up and open).
void sub_140183d00(char* self, void* name, u8 flag) {
    WorldEntry e;
    sub_140749740(&e, name);
    EntryGuard eg{&e};
    if (F(char*, self, 0x88) != nullptr && F(u8, self, 0x23c) == 0) {
        ::sub_14018d290(self, name);
        eg.armed = false;
        EntryDestroy(&e);
        return;
    }
    if (F(char*, self, 0x288) != nullptr) {
        sub_140183450(self);
        sub_14018cb00(self);
        sub_140006e40(self + 0x2a0);
        char* old = F(char*, self, 0x288);
        F(u8, self, 0x2b8) = 0;
        F(u64, self, 0x298) = 0;
        F(u64, self, 0x288) = 0;
        F(u64, self, 0x290) = 0;
        if (old != nullptr) DeleteEntity(old);
    }
    F(u64, self, 0x2b0) += 1;
    F(u8, self, 0x2b9) = 0;
    sub_140183450(self);
    sub_14018cb00(self);
    sub_140006e40(self + 0x268);
    {
        char* old = F(char*, self, 0x88);
        F(char*, self, 0x88) = nullptr;
        if (old != nullptr) DeleteEntity(old);
    }
    {
        char* b = F(char*, self, 0x120);
        if (F(char*, self, 0x128) != b) F(char*, self, 0x128) = b;
    }
    char** p90 = F(char**, self, 0x90);
    if (p90 != nullptr && *p90 != nullptr) {
        char* app = sub_140008d50();
        sub_1405f0840(app + 0x8b8, *F(char**, self, 0x90));
    }
    void* c98 = F(void*, self, 0x98);
    F(void*, self, 0x90) = nullptr;
    F(void*, self, 0x98) = nullptr;
    if (c98 != nullptr) sub_1400057b0(c98);
    F(u8, self, 0x241) = 0;
    sub_140ad2440(self + 0x178, name);
    EntryMoveInto(self, &e);

    RawString world;
    {
        RawString start;
        InitSso(&start, "START", 5);
        StrGuard sg{&start};
        char* db = F(char*, self, 0x80);
        alignas(16) u8 var[0x48];
        F(i32, var, 0) = 0;
        RawString* vs = reinterpret_cast<RawString*>(var + 0x20);
        vs->ptr = vs->buf;
        vs->buf[0] = 0;
        vs->len = 0;
        F(void*, var, 0x40) = nullptr;
        struct VarGuard {
            u8* v;
            bool full = false;
            bool armed = true;
            ~VarGuard() {
                if (!armed) return;
                if (full)
                    sub_140622750(v);
                else
                    sub_140acf650(v + 0x20);
            }
        } vg{var};
        sub_140627e00(var, &start);
        vg.full = true;
        RawString key;
        InitSso(&key, "lastworld", 9);
        StrGuard kg{&key};
        char* v = sub_1405cf700(db, &key, var);
        const char* sp = F(const char*, v, 0x20);
        u64 sn = F(u64, v, 0x28);
        world.ptr = world.buf;
        sub_1400883a0(&world, sp, sn);
        kg.armed = false;
        DisposeInline(&key);
        vg.armed = false;
        sub_140622750(var);
        sg.armed = false;
        DisposeInline(&start);
    }
    StrGuard wg{&world};
    sub_14018a000(self, flag, &world);
    if (F(u8, self, 0x158) != 0)
        StoreStringVar(F(char*, self, 0x80), GB_GP(const char, 0x140be5df2), self + 0x138);
    wg.armed = false;
    DisposeInline(&world);
    eg.armed = false;
    EntryDestroy(&e);
}

// 0x14018d290: select world `name` while the menu is open.
void sub_14018d290(char* self, void* name) {
    WorldEntry e;
    sub_140749740(&e, name);
    EntryGuard eg{&e};
    if (F(char*, self, 0x88) != nullptr && F(u8, self, 0x23c) == 0) {
        sub_14018cb00(self);
        sub_140ad2440(self + 0x178, name);
        EntryMoveInto(self, &e);
        sub_1401853f0(self);
        F(u64, self, 0x2b0) += 1;
        if (F(u8, self, 0x158) != 0)
            StoreStringVar(F(char*, self, 0x80), GB_GP(const char, 0x140be62ad), self + 0x138);
    }
    eg.armed = false;
    EntryDestroy(&e);
}

// 0x140185120: forward an input variant to the "DialogParent" children / the
// open popup / the menu root via sub_1405ec030(target, "OnInput", var, "pos2d").
void sub_140185120(char* self, char* var) {
    i32 v = F(i32, var, 0);
    char* root;
    if (v == 0) {
        F(i32, var, 0) = 1;
        F(float, var, 0x10) = 0.0f;
        char* sig = F(char*, var, 0x40);
        if (sig == nullptr) goto check;
        sub_140088ca0(F(void*, sig, 8), var);
    }
    v = static_cast<i32>(F(float, var, 0x10));
    if (v == 1) {
        F(u8, self, 0x23e) = 0;
    } else if (v == 0x2e) {
        return;
    }
check:
    root = F(char*, self, 0x88);
    if (root == nullptr || F(u8, self, 0x23c) != 0) return;
    if (F(u8, self, 0x2ba) != 0 && F(char*, self, 0x288) == nullptr) return;
    if (v == 2) {
        if (F(u8, self, 0x23e) == 0) return;
        char* app = sub_140008d50();
        if (F(u8, F(char*, app, 0x9b8), 2) == 0) return;
        root = F(char*, self, 0x88);
    } else if (v == 0) {
        F(u8, self, 0x23e) = 1;
    }
    {
        char* target = F(char*, self, 0x288);
        if (target == nullptr) {
            SendOnInput(root, var);
            return;
        }
        if (F(u8, self, 0x2b8) != 0) {
            SendOnInput(target, var);
            return;
        }
    }
    char* head = root + 0x48;
    for (char* node = F(char*, root, 0x48); node != head; node = F(char*, node, 0)) {
        char* ent = F(char*, node, 0x10);
        RawString nm;
        nm.ptr = nm.buf;
        sub_1400883a0(&nm, F(const char*, ent, 0x28), F(u64, ent, 0x30));
        bool match = nm.len == 12 && std::memcmp(nm.ptr, "DialogParent", 12) == 0;
        DisposeInline(&nm);
        if (match) SendOnInput(ent, var);
    }
}

// 0x140184400: runs the three close-transition lambdas when the root entity
// is alive and the menu is not closing (counter +0x258 bumped first).
void sub_140184400(char* self) {
    char* root = F(char*, self, 0x88);
    if (root != nullptr && F(u8, self, 0x23c) == 0) F(i32, self, 0x258) += 1;
    StdFn f1{self, nullptr, &sub_14018f380, reinterpret_cast<void*>(&sub_14018fd30)};
    StdFn f2{self, nullptr, &sub_14018f3c0, reinterpret_cast<void*>(&sub_14018fd90)};
    StdFn f3{self, nullptr, &sub_14018f400, reinterpret_cast<void*>(&sub_140198a10)};
    if (root != nullptr && F(u8, self, 0x23c) == 0) {
        u8 b = 1;
        i32 ms = 300;
        i32 z = 0;
        float one = 1.0f;
        sub_14018fd30(&f1, &b, &ms, &z, &one);
        if (f2.mgr != nullptr) Inv<void (*)(void*)>(f2)(&f2);
        if (f3.mgr != nullptr) {
            u8 b2 = 1;
            i32 z2 = 0;
            Inv<void (*)(void*, u8*, i32*)>(f3)(&f3, &b2, &z2);
        }
    }
}

// 0x140184660: build the seven start-transition callbacks, hand them to
// sub_14074ab80, then invoke callback 6 with "Start" and callback 7 with
// (true, 300, 0).
void sub_140184660(char* self, void* arg2, void* target) {
    sub_140183450(self);
    F(i32, self, 0x250) += 1;
    StdFn fns[7] = {
        {self, nullptr, &sub_14018f5e0, reinterpret_cast<void*>(&sub_14018f5c0)},
        {self, nullptr, &sub_14018f640, reinterpret_cast<void*>(&sub_14018f620)},
        {self, nullptr, &sub_14018f680, reinterpret_cast<void*>(&sub_14018fe60)},
        {self, nullptr, &sub_14018f6c0, reinterpret_cast<void*>(&sub_14018fd20)},
        {self, nullptr, &sub_14018f700, reinterpret_cast<void*>(&sub_14018ff30)},
        {self, nullptr, &sub_14018f740, reinterpret_cast<void*>(&sub_14018ff40)},
        {arg2, nullptr, &sub_14018f780, reinterpret_cast<void*>(&sub_140198ab0)},
    };
    sub_14074ab80(target, fns);
    if (fns[5].mgr != nullptr) {
        RawString s;
        InitSso(&s, "Start", 5);
        StrGuard g{&s};
        Inv<void (*)(void*, RawString*)>(fns[5])(&fns[5], &s);
        g.armed = false;
        DisposeInline(&s);
    }
    if (fns[6].mgr != nullptr) {
        u8 b = 1;
        i32 ms = 300;
        i32 z = 0;
        Inv<void (*)(void*, u8*, i32*, i32*)>(fns[6])(&fns[6], &b, &ms, &z);
    }
}

// 0x140184a70: destructor of a record with three strings (+8, +0x28, +0x48)
// and a vector (+0x78) of 0x70-byte entries holding three strings.
void sub_140184a70(char* self) {
    char* end = F(char*, self, 0x80);
    char* it = F(char*, self, 0x78);
    if (end != it) {
        do {
            DisposeInline(reinterpret_cast<RawString*>(it + 0x40));
            DisposeInline(reinterpret_cast<RawString*>(it + 0x20));
            DisposeInline(reinterpret_cast<RawString*>(it));
            it += 0x70;
        } while (end != it);
        it = F(char*, self, 0x78);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(F(char*, self, 0x88) - it));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x48));
    DisposeInline(reinterpret_cast<RawString*>(self + 0x28));
    DisposeInline(reinterpret_cast<RawString*>(self + 8));
}

// 0x140184b70: hand five callbacks capturing `self` to sub_14074ab80.
void sub_140184b70(char* self, void* target) {
    StdFn fns[5] = {
        {self, nullptr, &sub_14018f460, reinterpret_cast<void*>(&sub_14018f440)},
        {self, nullptr, &sub_14018f4c0, reinterpret_cast<void*>(&sub_14018f4a0)},
        {self, nullptr, &sub_14018f500, reinterpret_cast<void*>(&sub_14018fda0)},
        {self, nullptr, &sub_14018f540, reinterpret_cast<void*>(&sub_14018fd10)},
        {self, nullptr, &sub_14018f580, reinterpret_cast<void*>(&sub_14018ff20)},
    };
    sub_14074ab80(target, fns);
}

// 0x140184dd0: fade the menu root out and the "WorldFader" child in.
void sub_140184dd0(char* self) {
    if (F(char*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    u32 t = sub_1405bf190();
    sub_1405f3410(F(char*, self, 0x88), 1, 0, t);
    RawString s;  // SSO, never needs disposing
    InitSso(&s, "WorldFader", 10);
    char* fader = sub_1405e9310(F(char*, self, 0x88), &s);
    if (fader == nullptr) return;
    char* other = F(char*, fader, 0xd0);
    u32 t2 = sub_1405bf190();
    sub_1405f3ae0(fader, 0, 400, 500, t2);
    sub_1405f3f70(fader, 900, t2);
    u32 t3 = sub_1405bf190();
    sub_1405f3f70(other, 900, t3);
}

// 0x140184ec0: "alpha" float of the "WorldFader" child, -1 when absent.
float sub_140184ec0(char* self) {
    char* root = F(char*, self, 0x88);
    if (root == nullptr) return -1.0f;
    RawString s;
    InitSso(&s, "WorldFader", 10);
    char* fader = sub_1405e9310(root, &s);
    if (fader == nullptr) return -1.0f;
    StrGuard g{&s};
    InitSso(&s, "alpha", 5);
    char* var = sub_1405cfad0(fader + 0x78, &s);
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 1;
        F(float, var, 0x10) = 0.0f;
        VarChanged(var);
    }
    float r = F(float, var, 0x10);
    g.armed = false;
    DisposeInline(&s);
    return r;
}

// 0x140184fe0: number of root children named "DialogParent".
u32 sub_140184fe0(char* self) {
    char* root = F(char*, self, 0x88);
    if (root == nullptr) return 0;
    char* head = root + 0x48;
    char* node = F(char*, root, 0x48);
    u32 count = 0;
    while (node != head) {
        char* ent = F(char*, node, 0x10);
        RawString s;
        s.ptr = s.buf;
        const char* src = F(const char*, ent, 0x28);
        u64 n = F(u64, ent, 0x30);
        u64 c = n;
        char* dst = s.buf;
        if (n > 15) {
            dst = sub_140ad2550(&s, &c, 0);
            s.ptr = dst;
            s.cap = c;
        }
        if (c == 0) {
            dst[0] = src[0];
        } else {
            if (c + 1 == 0) return 0;
            std::memcpy(dst, src, c + 1);
        }
        s.len = c;
        if (c == 12 && std::memcmp(s.ptr, "DialogParent", 12) == 0) ++count;
        DisposeInline(&s);
        node = F(char*, node, 0);
    }
    return count;
}

// 0x140186a10: centre of the +0x108 entity (size * 0.5 + pos), or (-1,-1).
Vec2* sub_140186a10(Vec2* out, char* self) {
    char* ent = F(char*, self, 0x108);
    if (ent == nullptr) {
        out->x = -1.0f;
        out->y = -1.0f;
        return out;
    }
    Vec2 size, pos;
    sub_1405fa930(&size, ent);
    float hx = size.x * 0.5f;
    float hy = size.y * 0.5f;
    sub_1405faaa0(&pos, F(char*, self, 0x108));
    out->x = hx + pos.x;
    out->y = hy + pos.y;
    return out;
}

// 0x140186aa0: sub_1405f3410(entity +0x108, 1, 0, !app->flag_1e4).
void sub_140186aa0(char* self) {
    if (F(char*, self, 0x108) == nullptr) return;
    char* app = sub_140008d50();
    sub_1405f3410(F(char*, self, 0x108), 1, 0, static_cast<u32>(F(u8, app, 0x1e4) ^ 1));
}

// 0x1401871a0: centre of an entity taking its alignment into account.
Vec2* sub_1401871a0(Vec2* out, char* ent) {
    Vec2 size;
    sub_1405fa930(&size, ent);
    float hx = size.x * 0.5f;
    float hy = size.y * 0.5f;
    u32 align = sub_1405f3040(ent);
    Vec2 size2, off, pos;
    sub_1405fa930(&size2, ent);
    sub_1405c0e40(&off, &size2, align);
    sub_1405faaa0(&pos, ent);
    out->x = (pos.x - off.x) + hx;
    out->y = (pos.y - off.y) + hy;
    return out;
}

// 0x140189be0: set the "text" variant (string) of sub_140116440(obj).
void sub_140189be0(void* obj, const RawString* text) {
    if (obj == nullptr) return;
    char* c = sub_140116440(obj);
    RawString s;
    InitSso(&s, "text", 4);
    StrGuard g{&s};
    char* var = sub_1405cfad0(c + 0x40, &s);
    F(i32, var, 0) = 2;
    sub_140ad2440(var + 0x20, text);
    VarChanged(var);
    g.armed = false;
    DisposeInline(&s);
}

// 0x1401865d0: refresh the button labels ("Enter World" / "Create World").
void sub_1401865d0(char* self, RawString* name, i32 mode) {
    if (F(char*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    {
        RawString t;
        sub_14074a940(&t);
        StrGuard g{&t};
        sub_1405f30f0(F(char*, self, 0x100), &t);
        g.armed = false;
        DisposeInline(&t);
    }
    RawString low;
    low.ptr = low.buf;
    sub_1400883a0(&low, name->ptr, name->len);
    StrGuard lg{&low};
    for (char* p = low.ptr; p != low.ptr + low.len; ++p) {
        u8 c = static_cast<u8>(*p);
        if (static_cast<u8>(c - 0x41) <= 0x19) *p = static_cast<char>(c + 0x20);
    }
    const char* lit;
    u64 n;
    if (mode == 1 && name->len != 0 &&
        static_cast<u8>(sub_140076850(&low, GB_GP(const char, 0x140be60a0))) == 0) {
        n = 12;
        lit = GB_GP(const char, 0x140be6087);  // "Create World"
    } else {
        n = 11;
        lit = GB_GP(const char, 0x140be6094);  // "Enter World"
    }
    RawString lbl;
    lbl.ptr = lbl.buf;
    for (u32 i = 0; i < static_cast<u32>(n & 0x3f); ++i) lbl.buf[i] = lit[i];
    lbl.ptr[n] = 0;
    lbl.len = n;
    {
        StrGuard g{&lbl};
        sub_1405f30f0(F(char*, self, 0x108), &lbl);
        g.armed = false;
    }
    DisposeInline(&lbl);
    F(u8, self, 0x240) = 1;
    lg.armed = false;
    DisposeInline(&low);
}

namespace {
// Variant::GetUINT32() of db[name] (inlined), with the temporary key string.
inline u32 ButtonDisabled(char* entity) {
    RawString k;
    InitSso(&k, "Button2D", 8);
    StrGuard kg{&k};
    char* comp = sub_1405e98f0(entity, &k);
    RawString d;
    InitSso(&d, "disabled", 8);
    StrGuard dg{&d};
    char* var = sub_1405cfad0(comp + 0x40, &d);
    u32 v = F(u32, var, 0);
    if (v == 0) {
        F(i32, var, 0) = 5;
        F(u32, var, 0x10) = 0;
        char* sig = F(char*, var, 0x40);
        if (sig != nullptr) {
            sub_140088ca0(F(void*, sig, 8), var);
            v = F(u32, var, 0x10);
        }
    } else {
        v = F(u32, var, 0x10);
    }
    dg.armed = false;
    DisposeInline(&d);
    kg.armed = false;
    DisposeInline(&k);
    return v;
}

inline u32 VarGetU32(char* var) {
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 5;
        F(u32, var, 0x10) = 0;
        VarChanged(var);
    }
    return F(u32, var, 0x10);
}
}  // namespace

// 0x1401867b0: true when both buttons (+0x108, +0x118) and every entry of the
// 0x30-stride list at +0x120 have a non-zero Button2D "disabled" value.
u32 sub_1401867b0(char* self) {
    if (F(char*, self, 0x88) == nullptr) return 0;
    char* pair[2] = {F(char*, self, 0x108), F(char*, self, 0x118)};
    for (int i = 0; i < 2; ++i)
        if (ButtonDisabled(pair[i]) == 0) return 0;
    char* it = F(char*, self, 0x120);
    char* end = F(char*, self, 0x128);
    for (; end != it; it += 0x30)
        if (ButtonDisabled(F(char*, it, 0)) == 0) return 0;
    return 1;
}

// 0x140186af0: "loadingtext" entity shows a completed "Entering world..."
// typer line.  The returned eax keeps the original's register reuse: the
// upper 24 bits of the entity pointer survive the `sete bl` on the early
// path, the last path returns sub_140076850's eax.
u32 sub_140186af0(char* self) {
    char** p = F(char**, self, 0x90);
    if (p == nullptr) {
        char* e = F(char*, self, 0xa8);
        if (e == F(char*, self, 0xa0)) return 0;
        p = F(char**, e, -0x10);
    }
    char* root = *p;
    if (root == nullptr) return 0;
    RawString k;
    InitSso(&k, "loadingtext", 11);
    char* lt = sub_1405e9310(root, &k);
    if (lt == nullptr) return 0;
    u64 rbx = reinterpret_cast<u64>(lt);
    u8 alloc[1];
    char* typer;
    char* tr;
    {
        sub_140075c40(&k, GB_GP(const char, 0x140be60a6), alloc);
        StrGuard g{&k};
        typer = sub_1405e98f0(lt, &k);
        g.armed = false;
        DisposeInline(&k);
    }
    {
        sub_140075c40(&k, GB_GP(const char, 0x140be60ac), alloc);
        StrGuard g{&k};
        tr = sub_1405e98f0(lt, &k);
        g.armed = false;
        DisposeInline(&k);
    }
    rbx = (rbx & ~0xffull) | static_cast<u64>(typer == nullptr || tr == nullptr);
    if ((rbx & 0xff) != 0) return 0;
    RawString txt;
    {
        sub_140075c40(&k, GB_GP(const char, 0x140be60b7), alloc);
        StrGuard g{&k};
        char* var = sub_1405cfad0(tr + 0x40, &k);
        txt.ptr = txt.buf;
        sub_1400883a0(&txt, F(const char*, var, 0x20), F(u64, var, 0x28));
        g.armed = false;
        DisposeInline(&k);
    }
    StrGuard tg{&txt};
    RawString lit;
    sub_140075c40(&lit, GB_GP(const char, 0x140be60bc), &k);
    StrGuard litg{&lit};
    u64 ll = lit.len;
    u64 tl = txt.len;
    u64 m = tl < ll ? tl : ll;
    i64 d;
    bool go = true;
    if (m != 0) {
        if (std::memcmp(txt.ptr, lit.ptr, m) != 0) {
            go = false;
        } else {
            d = static_cast<i64>(m - ll);
            if (d > 0x7fffffff) go = false;
        }
    } else {
        d = -static_cast<i64>(ll);
    }
    if (go && d >= -0x80000000ll && static_cast<i32>(d) == 0 && ll + 3 >= tl) {
        if (sub_140a3ab00(&txt, 0x2e, ll) == ~0ull) {
            char* db = typer + 0x40;
            RawString ks;
            u8 a1;
            sub_140075c40(&ks, GB_GP(const char, 0x140be60cb), &a1);
            StrGuard ksg{&ks};
            char* vs = sub_1405cfad0(db, &ks);
            if (VarGetU32(vs) == 300) {
                RawString km;
                u8 a2;
                sub_140075c40(&km, GB_GP(const char, 0x140be60d3), &a2);
                StrGuard kmg{&km};
                char* vm = sub_1405cfad0(db, &km);
                if (VarGetU32(vm) == 1) {
                    RawString kt;
                    u8 a3;
                    sub_140075c40(&kt, GB_GP(const char, 0x140be60b7), &a3);
                    StrGuard ktg{&kt};
                    char* vt = sub_1405cfad0(db, &kt);
                    rbx = sub_140076850(vt + 0x20, GB_GP(const char, 0x140be603b));
                    ktg.armed = false;
                    sub_140acf650(&kt);
                }
                kmg.armed = false;
                sub_140acf650(&km);
            }
            ksg.armed = false;
            sub_140acf650(&ks);
        }
    }
    litg.armed = false;
    DisposeInline(&lit);
    tg.armed = false;
    DisposeInline(&txt);
    return static_cast<u32>(rbx);
}

// 0x140186fb0: run the deferred UI callbacks, then move the +0x90 shared_ptr
// into the vector at +0xa0 when its entity is named "AboutToBeDeleted".
void sub_140186fb0(char* self) {
    {
        alignas(16) u8 buf[0xa0];
        sub_140408940(buf);
        struct Guard {
            u8* b;
            bool armed = true;
            ~Guard() {
                if (armed) sub_1401bc670(b);
            }
        } g{buf};
        sub_140821370(buf);
        g.armed = false;
        for (int i = 4; i >= 0; --i) {
            u8* f = buf + i * 0x20;
            FnMgr m = F(FnMgr, f, 0x10);
            if (m != nullptr) m(f, f, 3);
        }
    }
    char** p = F(char**, self, 0x90);
    if (p == nullptr) return;
    char* ent = *p;
    if (ent == nullptr) return;
    RawString n;
    n.ptr = n.buf;
    sub_1400883a0(&n, F(const char*, ent, 0x28), F(u64, ent, 0x30));
    if (n.len != 16 || std::memcmp(n.ptr, "AboutToBeDeleted", 16) != 0) {
        DisposeInline(&n);
        return;
    }
    DisposeInline(&n);
    struct SpPair {
        void* p;
        void* ctrl;
    } sp{F(void*, self, 0x90), F(void*, self, 0x98)};
    F(void*, self, 0x90) = nullptr;
    F(void*, self, 0x98) = nullptr;
    SpPair* end = F(SpPair*, self, 0xa8);
    if (end != F(SpPair*, self, 0xb0)) {
        *end = sp;
        F(SpPair*, self, 0xa8) = end + 1;
        return;
    }
    struct Rel {
        SpPair* s;
        ~Rel() {
            if (s->ctrl != nullptr) sub_1400057b0(s->ctrl);
        }
    } rel{&sp};
    sub_140190250(self + 0xa0, &sp);
}

// 0x140188f00: set the "text" of the +0x298 label and of the +0xf8 label
// (the latter with "truncateTextIfNe..." temporarily 0).
void sub_140188f00(char* self, RawString* s) {
    char* lbl = F(char*, self, 0x298);
    if (lbl != nullptr) {
        char* c = sub_140116440(lbl);
        RawString k;
        InitSso(&k, "text", 4);
        char* v = sub_1405cfad0(c + 0x40, &k);
        u64 n = F(u64, v, 0x28);
        bool differs = n != s->len || (n != 0 && std::memcmp(F(char*, v, 0x20), s->ptr, n) != 0);
        DisposeInline(&k);
        if (differs) {
            c = sub_140116440(F(char*, self, 0x298));
            InitSso(&k, "text", 4);
            StrGuard g{&k};
            v = sub_1405cfad0(c + 0x40, &k);
            sub_140627e00(v, s);
            g.armed = false;
            DisposeInline(&k);
        }
    }
    char* c = sub_140116440(F(char*, self, 0xf8));
    char* db = c + 0x40;
    RawString k;
    InitSso(&k, "text", 4);
    char* vtext = sub_1405cfad0(db, &k);
    DisposeInline(&k);
    u64 n = F(u64, vtext, 0x28);
    if (n == s->len) {
        if (n == 0) return;
        if (std::memcmp(F(char*, vtext, 0x20), s->ptr, n) == 0) return;
    }
    u8 alloc;
    sub_140075c40(&k, GB_GP(const char, 0x140be6108), &alloc);
    char* vt;
    {
        StrGuard g{&k};
        vt = sub_1405cfad0(db, &k);
        if (F(i32, vt, 0) == 0) {
            F(i32, vt, 0) = 5;
            F(u32, vt, 0x10) = 0;
            VarChanged(vt);
        }
        g.armed = false;
    }
    DisposeInline(&k);
    u32 saved = F(u32, vt, 0x10);
    F(u32, vt, 0x10) = 0;
    sub_140627e00(vtext, s);
    F(u32, vt, 0x10) = saved;
}

// 0x140189160: menu command dispatcher (pair<string cmd, string arg>).
void sub_140189160(char* self, char* cmd) {
    if (F(char*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    RawString* c = reinterpret_cast<RawString*>(cmd);
    RawString* arg = reinterpret_cast<RawString*>(cmd + 0x20);
    if (c->len == 8) {
        if (std::memcmp(c->ptr, "set_name", 8) == 0) {
            sub_140183450(self);
            ::sub_140188f00(self, arg);
            return;
        }
    } else if (c->len == 4 && std::memcmp(c->ptr, "back", 4) == 0) {
        F(u8, self, 0x23d) = 1;
        return;
    }
    if (F(void*, self, 0x90) != nullptr) return;
    if (static_cast<u8>(sub_140076850(cmd, GB_GP(const char, 0x140be611d))) != 0) {
        char* end = F(char*, self, 0x168);
        char* it = F(char*, self, 0x160);
        for (; it != end; it += 0x50) {
            if (F(u8, it, 0x4c) == 0) continue;
            u64 n = F(u64, it, 0x28);
            if (n != arg->len) continue;
            if (n == 0 || std::memcmp(F(char*, it, 0x20), arg->ptr, n) == 0) break;
        }
        if (it == end) return;
        F(i32, self, 0x24c) += 1;
        StdFn fn{self, nullptr, &sub_14018f300, reinterpret_cast<void*>(&sub_14018fcf0)};
        sub_14074af70(it + 0x20, &fn);
        return;
    }
    if (static_cast<u8>(sub_140076850(cmd, GB_GP(const char, 0x140be612d))) == 0) return;
    RawString s;
    if (arg->len != 0) {
        s.ptr = s.buf;
        sub_1400883a0(&s, arg->ptr, arg->len);
    } else {
        char* cc = sub_140116440(F(char*, self, 0xf8));
        RawString k;
        u8 alloc;
        sub_140075c40(&k, GB_GP(const char, 0x140be60b7), &alloc);
        StrGuard kg{&k};
        char* v = sub_1405cfad0(cc + 0x40, &k);
        sub_14074a800(&s, v + 0x20);
        kg.armed = false;
        sub_140acf650(&k);
    }
    StrGuard sg{&s};
    if (s.len != 0 && s.len <= 0x20) {
        RawString t;
        t.ptr = t.buf;
        t.buf[0] = 0;
        t.len = 0;
        StrGuard tg{&t};
        char* e = s.ptr + s.len;
        for (char* q = s.ptr; q != e; ++q) {
            u8 ch = static_cast<u8>(*q);
            if (static_cast<u8>((ch & 0xdf) - 0x41) > 0x19 && static_cast<u8>(ch - 0x30) > 9) continue;
            u64 sz = t.len;
            u64 cap = t.ptr != t.buf ? t.cap : 15;
            if (cap < sz + 1) sub_140ad25d0(&t, sz, 0, nullptr, 1);
            t.ptr[sz] = static_cast<char>(ch);
            t.ptr[sz + 1] = 0;
            t.len = sz + 1;
        }
        u8 eq = sub_140089620(&t, &s);
        tg.armed = false;
        sub_140acf650(&t);
        if (eq != 0) {
            sub_140183450(self);
            F(i32, self, 0x250) += 1;
            ::sub_140184b70(self, &s);
        }
    }
    sg.armed = false;
    sub_140acf650(&s);
}

// 0x140189860: button click handler of the menu (entity variant at ev+0x48).
void sub_140189860(char* self, char* ev) {
    if (F(char*, self, 0x288) != nullptr) return;
    if (F(char*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    char* ent;
    if (F(i32, ev, 0x48) == 0) {
        char* sig = F(char*, ev, 0x88);
        F(i32, ev, 0x48) = 6;
        F(void*, ev, 0x50) = nullptr;
        ent = sig;
        if (sig != nullptr) {
            sub_140088ca0(F(void*, sig, 8), ev + 0x48);
            ent = F(char*, ev, 0x50);
        }
    } else {
        ent = F(char*, ev, 0x50);
    }
    RawString n;
    n.ptr = n.buf;
    sub_1400883a0(&n, F(const char*, ent, 0x28), F(u64, ent, 0x30));
    StrGuard ng{&n};
    if (n.len == 4 && std::memcmp(n.ptr, "Back", 4) == 0) {
        if (F(char*, self, 0x88) != nullptr && F(u8, self, 0x23c) == 0) F(u8, self, 0x23d) = 1;
        ng.armed = false;
        DisposeInline(&n);
        return;
    }
    if (static_cast<u8>(sub_140076850(&n, GB_GP(const char, 0x140be6132))) != 0) {
        sub_140183450(self);
        char* cc = sub_140116440(F(char*, self, 0xf8));
        RawString k;
        u8 alloc;
        sub_140075c40(&k, GB_GP(const char, 0x140be60b7), &alloc);
        StrGuard kg{&k};
        char* v = sub_1405cfad0(cc + 0x40, &k);
        ::sub_140184660(self, ent, v + 0x20);
        kg.armed = false;
        sub_140acf650(&k);
        ng.armed = false;
        DisposeInline(&n);
        return;
    }
    if (sub_140158f90(n.ptr, n.len, 0, 7, GB_GP(const char, 0x140be6065)) != 0) {
        ng.armed = false;
        DisposeInline(&n);
        return;
    }
    RawString sub;
    sub_140a3af40(&sub, &n, 7, ~0ull);
    {
        StrGuard sg{&sub};
        if (sub.len != 0 && sub.ptr[0] == '_') {
            F(i32, self, 0x24c) += 1;
            StdFn fn{self, nullptr, &sub_14018f340, reinterpret_cast<void*>(&sub_14018fd00)};
            sub_14074af70(&sub, &fn);
        } else {
            ::sub_140184660(self, ent, &sub);
        }
        sg.armed = false;
    }
    sub_140acf650(&sub);
    ng.armed = false;
    sub_140acf650(&n);
}

// 0x140189c90: name typed into the world-name field (a2 + 0x20).
void sub_140189c90(char* self, char* a2) {
    RawString* src = reinterpret_cast<RawString*>(a2 + 0x20);
    {
        RawString t;
        sub_14074a800(&t, src);
        StrMoveAssign(reinterpret_cast<RawString*>(self + 0x198), &t);
        DisposeInline(&t);
    }
    u32 now = sub_1400eeb70();
    RawString u;
    sub_14074a800(&u, src);
    StrGuard ug{&u};
    if (F(u64, self, 0x1e0) == u.len &&
        (u.len == 0 || std::memcmp(u.ptr, F(char*, self, 0x1d8), u.len) == 0)) {
        ug.armed = false;
        DisposeInline(&u);
        return;
    }
    sub_140ad2440(self + 0x1f8, &u);
    int mode;
    {
        RawString low;
        low.ptr = low.buf;
        sub_1400883a0(&low, u.ptr, u.len);
        StrGuard lg{&low};
        for (char* p = low.ptr; p != low.ptr + low.len; ++p) {
            u8 c = static_cast<u8>(*p);
            if (static_cast<u8>(c - 0x41) <= 0x19) *p = static_cast<char>(c + 0x20);
        }
        if (u.len == 0 || (low.len == 5 && std::memcmp(low.ptr, "start", 5) == 0)) {
            F(u8, self, 0x220) = 0;
            F(u32, self, 0x218) = now;
            sub_140ad2440(self + 0x1d8, &u);
            mode = 2;
        } else {
            F(u32, self, 0x21c) = now + 2000;
            mode = 1;
        }
        lg.armed = false;
        DisposeInline(&low);
    }
    ug.armed = false;
    DisposeInline(&u);
    if (mode == 1) {
        RawString c;
        sub_140075c40(&c, GB_GP(const char, 0x140be6138), &u);
        StrGuard cg{&c};
        sub_1405f30f0(F(char*, self, 0x100), &c);
        cg.armed = false;
        DisposeInline(&c);
        return;
    }
    F(i32, self, 0x228) = -1;
    ::sub_1401865d0(self, self + 0x1d8, -1);
}

namespace {
// Variant() (inlined): type 0, empty string, no signal; pvoid/data untouched.
inline void VarInitEmpty(u8* v) {
    F(i32, v, 0) = 0;
    RawString* s = reinterpret_cast<RawString*>(v + 0x20);
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->len = 0;
    F(void*, v, 0x40) = nullptr;
}

// Variant::operator=(const Variant&) (inlined).
inline void VarAssign(u8* dst, u8* src) {
    F(i32, dst, 0) = F(i32, src, 0);
    std::memcpy(dst + 0x10, src + 0x10, 16);
    F(u64, dst, 8) = F(u64, src, 8);
    sub_140ad2440(dst + 0x20, src + 0x20);
    char* sig = F(char*, dst, 0x40);
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), dst);
}

struct VarDtor {
    u8* v;
    bool armed = true;
    ~VarDtor() {
        if (armed) sub_140622750(v);
    }
};

// Inlined boost sp_counted_base weak add_ref (ud2 when the count was -1).
inline void WeakAdd(char* pi) {
    if (__atomic_add_fetch(&F(i32, pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) __builtin_trap();
}

// Inlined boost sp_counted_base weak_release (destroy through vtable +0x18).
inline void WeakSub(char* pi) {
    if (__atomic_sub_fetch(&F(i32, pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        F(Fn1, F(char*, pi, 0), 0x18)(pi);
}

// boost::function destroy through a manager word that may carry the
// "trivially copyable" low bit.
inline void BoostFnDestroy(u64 vt, void* functor) {
    if (vt != 0 && (vt & 1) == 0) {
        FnMgr m = *reinterpret_cast<FnMgr*>(vt & ~1ull);
        if (m != nullptr) m(functor, functor, 2);
    }
}
}  // namespace

// 0x14018cb00: send an empty "OnInput" (type 1, pos (-10000,-10000), 0) to the
// popup / menu root and reset the app input state at +0x9b8.
void sub_14018cb00(char* self) {
    F(u8, self, 0x23e) = 0;
    if (F(char*, self, 0x88) == nullptr) return;
    alignas(16) u8 v0[0x48];
    alignas(16) u8 v1[0x48];
    alignas(16) u8 v2[0x48];
    VarInitEmpty(v0);
    F(i32, v0, 0) = 1;
    F(float, v0, 0x10) = 1.0f;
    VarInitEmpty(v1);
    F(i32, v1, 0) = 3;
    F(u64, v1, 0x10) = 0xc61c4000c61c4000ull;  // (-10000, -10000)
    VarInitEmpty(v2);
    F(i32, v2, 0) = 5;
    F(u32, v2, 0x10) = 0;
    VarDtor d0{v0};
    VarDtor d1{v1};
    VarDtor d2{v2};
    alignas(16) u8 list[6 * 0x48];
    for (int i = 0; i < 6; ++i) VarInitEmpty(list + i * 0x48);
    struct ListDtor {
        u8* l;
        ~ListDtor() {
            for (int i = 5; i >= 0; --i) sub_140622750(l + i * 0x48);
        }
    } ld{list};
    VarAssign(list + 0 * 0x48, v0);
    VarAssign(list + 1 * 0x48, v1);
    VarAssign(list + 2 * 0x48, v2);
    d2.armed = false;
    sub_140622750(v2);
    d1.armed = false;
    sub_140622750(v1);
    d0.armed = false;
    sub_140622750(v0);
    char* target = F(char*, self, 0x288);
    if (target == nullptr) target = F(char*, self, 0x88);
    RawString pos, fn;
    InitSso(&pos, "pos2d", 5);
    InitSso(&fn, "OnInput", 7);
    {
        StrGuard pg{&pos};
        StrGuard fg{&fn};
        sub_1405ec030(target, &fn, list, &pos);
        fg.armed = false;
        pg.armed = false;
    }
    DisposeInline(&fn);
    DisposeInline(&pos);
    char* in = F(char*, sub_140008d50(), 0x9b8);
    F(u64, in, 0x18) = 0;
    F(u8, in, 0) = 0;
    in = F(char*, sub_140008d50(), 0x9b8);
    F(u8, in, 1) = 0;
    F(u64, in, 0x20) = 0;
}

// 0x14018d0d0: close the open menu and re-open the world list for the text of
// the +0xf8 field.
void sub_14018d0d0(char* self) {
    if (F(char*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return;
    sub_140183450(self);
    char* c = sub_140116440(F(char*, self, 0xf8));
    RawString k;
    InitSso(&k, "text", 4);
    RawString txt;
    {
        StrGuard kg{&k};
        char* v = sub_1405cfad0(c + 0x40, &k);
        txt.ptr = txt.buf;
        sub_1400883a0(&txt, F(const char*, v, 0x20), F(u64, v, 0x28));
        kg.armed = false;
    }
    DisposeInline(&k);
    StrGuard tg{&txt};
    ::sub_14018cb00(self);
    sub_140006e40(self + 0x268);
    sub_140006e40(self + 0x278);
    {
        char* old = F(char*, self, 0x88);
        F(char*, self, 0x88) = nullptr;
        if (old != nullptr) DeleteEntity(old);
    }
    {
        char* b = F(char*, self, 0x120);
        if (b != F(char*, self, 0x128)) F(char*, self, 0x128) = b;
    }
    char** p90 = F(char**, self, 0x90);
    if (p90 != nullptr && *p90 != nullptr) {
        char* app = sub_140008d50();
        sub_1405f0840(app + 0x8b8, *F(char**, self, 0x90));
    }
    void* c98 = F(void*, self, 0x98);
    F(void*, self, 0x90) = nullptr;
    F(void*, self, 0x98) = nullptr;
    if (c98 != nullptr) sub_1400057b0(c98);
    sub_14018a000(self, 0, &txt);
    if (F(char*, self, 0x288) != nullptr) ::sub_140188f00(self, &txt);
    tg.armed = false;
    DisposeInline(&txt);
}

// 0x14018c3c0: create the "LoadingMessage" overlay with the "loadingtext"
// label ("..." typer) for world `name`, connected to its entity signal.
void sub_14018c3c0(char* self, RawString* name) {
    ::sub_140186fb0(self);
    {
        char* cb = static_cast<char*>(sub_140af2030(0x28));
        void* old = F(void*, self, 0x98);
        F(u64, cb, 8) = 0x100000001ull;
        F(void*, cb, 0) = GB_GP(char, 0x140be6560);
        F(u64, cb, 0x20) = 0;
        F(char*, self, 0x90) = cb + 0x10;
        F(char*, self, 0x98) = cb;
        F(u64, cb, 0x10) = 0;
        F(u64, cb, 0x18) = 0;
        if (old != nullptr) sub_1400057b0(old);
    }
    {
        char* app = sub_140008d50();
        char* ent = static_cast<char*>(sub_140af2030(0xf8));
        RawString s;
        InitSso(&s, "LoadingMessage", 14);
        {
            struct G {
                RawString* s;
                char* e;
                bool del = true;
                bool armed = true;
                ~G() {
                    if (!armed) return;
                    sub_140acf650(s);
                    if (del) sub_140af1ff0(e, 0xf8);
                }
            } g{&s, ent};
            sub_1405ea620(ent, &s);
            g.del = false;
            F(char*, ent, 0xd0) = app + 0x8b8;
            char* node = static_cast<char*>(sub_140af2030(0x18));
            F(char*, node, 0x10) = ent;
            sub_140ae6730(node, app + 0x900);
            g.armed = false;
        }
        F(u64, app, 0x910) += 1;
        *F(char**, self, 0x90) = ent;
        DisposeInline(&s);
    }
    char** sp = F(char**, self, 0x90);
    char* pi = F(char*, self, 0x98);
    // boost slot/connection locals (original frame +0x50 .. +0x8f)
    struct Loc {
        u64 fnvt;       // +0x50
        void* f0;       // +0x58
        void* f1;       // +0x60
        u64 pad68;      // +0x68
        u8 slot[0x20];  // +0x70 (tracked vector + function at +0x88)
    } L;
    static_assert(offsetof(Loc, slot) == 0x20);
    char* r15;
    if (pi == nullptr) {
        r15 = *sp;
        L.f0 = sp;
        L.f1 = nullptr;
        L.fnvt = reinterpret_cast<u64>(GB_GP(char, 0x140be6590));
        std::memset(L.slot, 0, sizeof(L.slot));
        sub_1400aaf90(&L.fnvt, L.slot + 0x18);
        BoostFnDestroy(L.fnvt, &L.f0);
    } else {
        WeakAdd(pi);
        r15 = *F(char**, self, 0x90);
        WeakAdd(pi);
        std::memset(L.slot, 0, sizeof(L.slot));
        WeakAdd(pi);
        WeakAdd(pi);
        WeakAdd(pi);
        L.fnvt = 0;
        WeakAdd(pi);
        WeakAdd(pi);
        WeakAdd(pi);
        WeakAdd(pi);
        L.f0 = sp;
        L.f1 = pi;
        WeakAdd(pi);
        WeakSub(pi);
        WeakSub(pi);
        WeakSub(pi);
        L.fnvt = reinterpret_cast<u64>(GB_GP(char, 0x140be6590));
        WeakSub(pi);
        WeakSub(pi);
        sub_1400aaf90(&L.fnvt, L.slot + 0x18);
        BoostFnDestroy(L.fnvt, &L.f0);
        WeakSub(pi);
        WeakSub(pi);
    }
    sub_14008a020(&L.fnvt, F(void*, r15, 0x18), L.slot);
    {
        char* conn = F(char*, self, 0x90) + 8;
        sub_140006e40(conn);
        sub_140001cf0(conn, &L.fnvt);
    }
    if (L.f0 != nullptr) sub_140001ae0(L.f0);
    sub_140003e80(L.slot);
    if (pi != nullptr) WeakSub(pi);

    struct PiGuard {
        char* pi;
        bool armed = true;
        ~PiGuard() {
            if (armed && pi != nullptr) sub_14008c2e0(pi);
        }
    } pg{pi};
    RawString cp;
    cp.ptr = cp.buf;
    sub_1400883a0(&cp, name->ptr, name->len);
    char* lbl;
    {
        StrGuard cg{&cp};
        float y = sub_1405c47e0(400.0f);
        i32 g = **GB_GP(i32*, 0x140d099a0);
        float x = static_cast<float>(static_cast<i32>(static_cast<float>(g) * 400.0f)) * 0.0009765625f;
        RawString nm;
        nm.ptr = nm.buf;
        std::memcpy(nm.buf, "loadingtext", 11);
        nm.buf[11] = 0;
        nm.len = 11;
        StrGuard ng{&nm};
        lbl = sub_1405f63c0(*F(char**, self, 0x90), nm.buf, 11, x, y, &cp);
        ng.armed = false;
        DisposeInline(&nm);
        cg.armed = false;
    }
    DisposeInline(&cp);
    u32 fa;
    float fb;
    sub_1405f2ba0(&fa, &fb, 24.0f);
    sub_1405f2600(lbl, fa, fb);
    Vec2 pos, size;
    sub_1405faaa0(&pos, lbl);
    sub_1405fa930(&size, lbl);
    {
        RawString dots;
        InitSso(&dots, "...", 3);
        StrGuard dg{&dots};
        sub_1405f48b0(lbl, 0, 300, 1, &dots);
        dg.armed = false;
        DisposeInline(&dots);
    }
    {
        float gf = static_cast<float>(**GB_GP(i32*, 0x140d099a0));
        i32 ia = static_cast<i32>(20.0f * gf);
        i32 ib = static_cast<i32>(gf * 30.0f);
        float a = static_cast<float>(ia) * 0.0009765625f;
        float b = static_cast<float>(ib) * 0.0009765625f;
        float a2 = a + a;
        Vec2 dims;
        dims.x = (b + a2) + size.x;
        dims.y = a2 + size.y;
        Vec2 p;
        p.x = pos.x - a;
        p.y = pos.y - a;
        char* bg = sub_1405f7010(*F(char**, self, 0x90), &p, &dims, 0xa0);
        sub_1405e9a20(*F(char**, self, 0x90), bg);
    }
    u32 t = sub_1405bf190();
    sub_1405ee5e0(*F(char**, self, 0x90), 500, 0, 1.0f, t);
    pg.armed = false;
    if (pi != nullptr) WeakSub(pi);
}

namespace {
// x86 maxss semantics: a > b ? a : b (NaN -> b).
inline float MaxSS(float a, float b) { return a > b ? a : b; }

// Context-resolver hook at 0x140dec448..0x140dec460 (kind 3, mode 1) used to
// pick the font object; falls back to app + 0x468.
using ResolveFn = char* (*)(i32, void*, i32, void*);
inline char* ResolveFont() {
    char* app = sub_140008d50();
    GB_G(void*, 0x140dec460) = app + 0x2c0;
    GB_G(i32, 0x140dec458) = 3;
    ResolveFn fn = GB_G(ResolveFn, 0x140dec450);
    if (fn != nullptr) {
        char* r = fn(1, app + 0x2c0, 3, GB_G(void*, 0x140dec448));
        if (r != nullptr) return r;
    }
    return app + 0x468;
}

// std::string(std::move(*src)) into an unconstructed local.
inline void MoveConstruct(RawString* d, RawString* src) {
    d->ptr = d->buf;
    if (src->ptr == src->buf) {
        u32 n = static_cast<u32>((src->len + 1) & 0x3f);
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

// Button record pushed to the vector at +0x120 (0x30 bytes).
struct BtnRec {
    char* btn;     // +0x00
    char* bg;      // +0x08
    Vec2 pos;      // +0x10
    float f18;     // +0x18
    u32 u1c;       // +0x1c
    u32 u20;       // +0x20
    u32 u24;       // +0x24
    u8 flag;       // +0x28
    u8 unknown_29[7];
};
static_assert(offsetof(BtnRec, f18) == 0x18);
static_assert(offsetof(BtnRec, flag) == 0x28);
static_assert(sizeof(BtnRec) == 0x30);

// Field-wise store as the original does (padding bytes untouched).
inline void BtnStore(char* d, char* btn, char* bg, Vec2 pos, float f18, u32 u1c, u32 a, u32 b, u8 fl) {
    F(char*, d, 0) = btn;
    F(Vec2, d, 0x10) = pos;
    F(char*, d, 8) = bg;
    F(float, d, 0x18) = f18;
    F(u32, d, 0x1c) = u1c;
    F(u32, d, 0x20) = a;
    F(u32, d, 0x24) = b;
    F(u8, d, 0x28) = fl;
}
}  // namespace

// 0x1401853f0: (re)build the world-category buttons from the records at
// +0x160 (0x50 stride: name +0, category +0x20, count +0x40, width +0x44,
// style +0x48, flag +0x4c, line-break +0x4d).
void sub_1401853f0(char* self) {
    {
        char* it = F(char*, self, 0x120);
        char* e = F(char*, self, 0x128);
        if (e != it) {
            for (; it != e; it += 0x30) {
                sub_1405f0840(F(char*, self, 0x88), F(void*, it, 0));
                sub_1405f0840(F(char*, self, 0x88), F(void*, it, 8));
            }
            char* b = F(char*, self, 0x120);
            if (b != F(char*, self, 0x128)) F(char*, self, 0x128) = b;
        }
    }
    i32 g = GB_G(i32, 0x140dec2b8);
    Vec2 p, s;
    sub_1405faaa0(&p, F(char*, self, 0xf8));
    float py = p.y;
    sub_1405fa930(&s, F(char*, self, 0xf8));
    float sy = s.y;
    i32 w = GB_G(i32, 0x140dec2bc);
    float wmul = w <= 0x59f ? 1.0f : 1.8f;
    char* end = F(char*, self, 0x168);
    char* rec = F(char*, self, 0x160);
    if (end == rec) return;
    float fg = static_cast<float>(g);
    float y9 = sy * 1.7f + py;
    i32 t25 = static_cast<i32>(25.0f * fg);
    float x12 = static_cast<float>(t25) * 0.0009765625f;
    float x11 = fg + x12;
    float x10 = x12;
    for (;;) {
        float lim = 11.6f;
        if (F(u8, rec, 0x4c) != 0 && !(w > 0x140)) lim = 12.6f;
        float scale = static_cast<float>(w);
        {
            char* font = ResolveFont();
            scale = scale / static_cast<float>(F(std::int16_t, font, 0x12));
        }
        if (lim > scale)
            scale = scale / lim;
        else
            scale = 1.0f;
        float rw = F(float, rec, 0x44) * wmul;
        F(float, self, 0x22c) = MaxSS(rw, F(float, self, 0x22c));
        char* font2 = ResolveFont();
        float m = F(float, self, 0x22c);
        i32 fs2 = F(std::int16_t, font2, 0x12);
        RawString lbl;
        if (F(u8, rec, 0x4c) != 0) {
            lbl.ptr = lbl.buf;
            sub_1400883a0(&lbl, F(const char*, rec, 0), F(u64, rec, 8));
        } else {
            RawString s90;
            u64 n = F(u64, rec, 8);
            if (n <= 0xd) {
                s90.ptr = s90.buf;
                sub_1400883a0(&s90, F(const char*, rec, 0), n);
            } else {
                RawString f0;
                const char* rp = F(const char*, rec, 0);
                f0.ptr = f0.buf;
                std::memcpy(f0.buf, rp, 8);
                std::memcpy(f0.buf + 8, rp + 8, 2);
                f0.buf[10] = 0;
                f0.len = 10;
                StrGuard fg0{&f0};
                RawString* r = sub_140ad2390(&f0, GB_GP(const char, 0x140be603b), 3);
                MoveConstruct(&s90, r);
                fg0.armed = false;
                DisposeInline(&f0);
            }
            StrGuard g90{&s90};
            i32 cnt = F(i32, rec, 0x40);
            if (cnt != 0) {
                const char* pre;
                const char* suf;
                u64 sufn;
                u32 v;
                if (cnt > 0) {
                    v = static_cast<u32>(cnt);
                    pre = GB_GP(const char, 0x140be603f);  // " (`w"
                    suf = GB_GP(const char, 0x140be6059);  // "``)"
                    sufn = 3;
                } else {
                    v = cnt == static_cast<i32>(0x80000000u) ? 0x80000000u : static_cast<u32>(-cnt);
                    pre = GB_GP(const char, 0x140be605d);  // " `9#"
                    suf = GB_GP(const char, 0x140be6062);  // "``"
                    sufn = 2;
                }
                RawString b0;
                sub_140001520(&b0, static_cast<i32>(v));
                StrGuard gb0{&b0};
                RawString* r = sub_140acf670(&b0, 0, 0, pre, 4);
                RawString d0;
                MoveConstruct(&d0, r);
                StrGuard gd0{&d0};
                if (cnt > 0) {
                    if (d0.len + 0x8000000000000004ull <= 2) sub_140b99a30(GB_GP(const char, 0x140be6044));
                } else {
                    if (d0.len + 0x8000000000000003ull <= 1) sub_140b99a30(GB_GP(const char, 0x140be6044));
                }
                r = sub_140ad2390(&d0, suf, sufn);
                RawString f0;
                MoveConstruct(&f0, r);
                StrGuard gf0{&f0};
                if (0x7ffffffffffffffeull - s90.len < f0.len) sub_140b99a30(GB_GP(const char, 0x140be6044));
                sub_140ad2390(&s90, f0.ptr, f0.len);
                gf0.armed = false;
                DisposeInline(&f0);
                gd0.armed = false;
                DisposeInline(&d0);
                gb0.armed = false;
                DisposeInline(&b0);
            }
            g90.armed = false;
            lbl.ptr = lbl.buf;
            u64 ln = s90.len;
            if (s90.ptr != s90.buf) {
                lbl.ptr = s90.ptr;
                lbl.cap = s90.cap;
            } else {
                u32 c = static_cast<u32>((ln + 1) & 0x3f);
                for (u32 i = 0; i < c; ++i) lbl.buf[i] = s90.buf[i];
            }
            lbl.len = ln;
        }
        StrGuard lg{&lbl};
        char* font3 = ResolveFont();
        float hm = m * scale;
        float sc = scale * rw;
        hm = hm * static_cast<float>(fs2);
        float rect[4];
        sub_1405c79c0(font3, rect, lbl.ptr, static_cast<u64>(static_cast<u32>(lbl.len)), sc);
        float width = rect[2] - rect[0];
        Vec2 bp;
        sub_1405faaa0(&bp, F(char*, self, 0x118));
        float h = hm * 1.2f + 14.0f;
        float w1 = 0.4f * h + 14.0f;
        u8 fl = F(u8, rec, 0x4c);
        u8 brk = F(u8, rec, 0x4d);
        float cand = (x10 + w1) + width;
        float v2;
        if (cand > x11) {
            y9 = y9 + h;
            v2 = rw;
            x10 = x12;
        } else {
            v2 = MaxSS(rw, F(float, self, 0x22c));
        }
        F(float, self, 0x22c) = v2;
        if (fl != 0 || !((h + y9) > bp.y)) {
            Vec2 pos;
            if (brk != 0) {
                F(float, self, 0x22c) = rw;
                pos.x = x10;
                pos.y = y9;
                x10 = x12;
                y9 = y9 + h;
            } else {
                float t = width + w1;
                pos.x = x10;
                pos.y = y9;
                x10 = x10 + t;
            }
            u64 rl = F(u64, rec, 0x28);
            const char* rp = F(const char*, rec, 0x20);
            char* btn;
            {
                RawString nm;
                nm.ptr = nm.buf;
                nm.buf[0] = 0;
                nm.len = 0;
                StrGuard ng{&nm};
                sub_140ad2260(&nm, rl + 7);
                if (nm.len + 0x8000000000000008ull <= 6) sub_140b99a30(GB_GP(const char, 0x140be6044));
                sub_140ad2390(&nm, GB_GP(const char, 0x140be6065), 7);
                if (0x7ffffffffffffffeull - nm.len < rl) sub_140b99a30(GB_GP(const char, 0x140be6044));
                sub_140ad2390(&nm, rp, rl);
                Vec2 posv = pos;
                btn = sub_14017f400(self, &nm, lbl.ptr, lbl.len, &posv, 1, sc);
                ng.armed = false;
                DisposeInline(&nm);
            }
            char* bg;
            {
                RawString bn;
                InitSso(&bn, "buttonbg|", 9);
                StrGuard bg_{&bn};
                bg = sub_14017f070(self, btn, &bn, 10.0f, F(u32, rec, 0x48), 1, sc);
                bg_.armed = false;
                DisposeInline(&bn);
            }
            u8 flag = F(u8, rec, 0x4c);
            u32 a, b, c50;
            float r6;
            if (flag != 0) {
                b = 1;
                c50 = 0;
                a = 400;
                r6 = 0.0f;
            } else {
                alignas(16) u8 rng[0x80];
                std::memset(rng, 0, sizeof(rng));
                {
                    struct RG {
                        u8* r;
                        bool armed = true;
                        ~RG() {
                            if (!armed) return;
                            sub_140001e00(r + 0x20);
                            FnMgr m0 = F(FnMgr, r, 0x10);
                            if (m0 != nullptr) m0(r, r, 3);
                        }
                    } rg{rng};
                    a = sub_14075f4c0(rng + 0x20, 600, 1500);
                    b = sub_14075f4c0(rng + 0x20, 500, 1600);
                    r6 = sub_14075f560(rng + 0x20, 1.0f, 4.0f);
                    c50 = sub_14075f4c0(rng + 0x20, 500, 1500);
                    rg.armed = false;
                }
                for (int i = 3; i >= 0; --i) {
                    u8* f = rng + i * 0x20;
                    FnMgr mg = F(FnMgr, f, 0x10);
                    if (mg != nullptr) mg(f, f, 3);
                }
                sub_1405edd80(btn, r6, c50);
            }
            u32 t = sub_1405bf190();
            sub_1405ee3e0(btn, static_cast<i32>(a), static_cast<i32>(b), t);
            if (F(u8, rec, 0x4c) == 0) sub_1405edd80(bg, r6, c50);
            t = sub_1405bf190();
            sub_1405ee3e0(bg, static_cast<i32>(a), static_cast<i32>(b), t);
            char* e = F(char*, self, 0x128);
            char* capp = F(char*, self, 0x130);
            if (e != capp) {
                BtnStore(e, btn, bg, pos, r6, c50, a, b, flag);
                F(char*, self, 0x128) = e + 0x30;
            } else {
                char* ob = F(char*, self, 0x120);
                u64 bytes = static_cast<u64>(e - ob);
                u64 n = static_cast<u64>(static_cast<i64>(bytes) >> 4) * 0xaaaaaaaaaaaaaaabull;
                if (n == 0x2aaaaaaaaaaaaaaull) sub_140b99a30(GB_GP(const char, 0x140be606d));
                u64 grow = n != 0 ? n : 1;
                u64 nn = n + grow;
                if (nn > 0x2aaaaaaaaaaaaaaull) nn = 0x2aaaaaaaaaaaaaaull;
                u64 nbytes = nn * 0x30;
                char* nb = static_cast<char*>(sub_140af2030(nbytes));
                BtnStore(nb + bytes, btn, bg, pos, r6, c50, a, b, flag);
                char* dst;
                if (e == ob) {
                    dst = nb;
                } else {
                    char* d = nb;
                    for (char* q = ob; q != e; q += 0x30, d += 0x30) {
                        std::memcpy(d, q, 16);
                        std::memcpy(d + 0x10, q + 0x10, 8);
                        std::memcpy(d + 0x1c, q + 0x1c, 8);
                        std::memcpy(d + 0x18, q + 0x18, 4);
                        std::memcpy(d + 0x24, q + 0x24, 4);
                        d[0x28] = q[0x28];
                    }
                    u64 q = ((static_cast<u64>(e - 0x30 - ob) >> 4) * 0xaaaaaaaaaaaaaabull) & 0xfffffffffffffffull;
                    dst = nb + (q * 3 + 3) * 16;
                }
                dst += 0x30;
                if (ob != nullptr) sub_140af1ff0(ob, static_cast<u64>(capp - ob));
                F(char*, self, 0x120) = nb;
                F(char*, self, 0x128) = dst;
                F(char*, self, 0x130) = nb + nbytes;
            }
        }
        lg.armed = false;
        DisposeInline(&lbl);
        rec += 0x50;
        if (end == rec) return;
        w = GB_G(i32, 0x140dec2bc);
    }
}

}  // namespace gt::ui

GB_HOOK(0x1401837b0, gt::ui::sub_1401837b0)
GB_HOOK(0x140183d00, gt::ui::sub_140183d00)
GB_HOOK(0x14018d290, gt::ui::sub_14018d290)
GB_HOOK(0x140185120, gt::ui::sub_140185120)
GB_HOOK(0x140184400, gt::ui::sub_140184400)
GB_HOOK(0x140184660, gt::ui::sub_140184660)
GB_HOOK(0x140184a70, gt::ui::sub_140184a70)
GB_HOOK(0x140184b70, gt::ui::sub_140184b70)
GB_HOOK(0x140184dd0, gt::ui::sub_140184dd0)
GB_HOOK(0x140184ec0, gt::ui::sub_140184ec0)
GB_HOOK(0x140184fe0, gt::ui::sub_140184fe0)
GB_HOOK(0x140186a10, gt::ui::sub_140186a10)
GB_HOOK(0x140186aa0, gt::ui::sub_140186aa0)
GB_HOOK(0x1401871a0, gt::ui::sub_1401871a0)
GB_HOOK(0x140189be0, gt::ui::sub_140189be0)
GB_HOOK(0x1401865d0, gt::ui::sub_1401865d0)
GB_HOOK(0x1401867b0, gt::ui::sub_1401867b0)
GB_HOOK(0x140186af0, gt::ui::sub_140186af0)
GB_HOOK(0x140186fb0, gt::ui::sub_140186fb0)
GB_HOOK(0x140188f00, gt::ui::sub_140188f00)
GB_HOOK(0x140189160, gt::ui::sub_140189160)
GB_HOOK(0x140189860, gt::ui::sub_140189860)
GB_HOOK(0x140189c90, gt::ui::sub_140189c90)
GB_HOOK(0x14018cb00, gt::ui::sub_14018cb00)
GB_HOOK(0x14018d0d0, gt::ui::sub_14018d0d0)
GB_HOOK(0x14018c3c0, gt::ui::sub_14018c3c0)
GB_HOOK(0x1401853f0, gt::ui::sub_1401853f0)
