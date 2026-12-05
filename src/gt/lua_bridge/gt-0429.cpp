// Batch gt-0429 (index 428): gt-app functions in 0x1406e8100..0x1406f28dd
// (client Lua scripting, ClientLuaSession::Implementation).
//
//   0x1406e8fc0  gt::lua::Value (std::variant) copy-assignment visitor:
//                *self->target = src, per source alternative (jump table on
//                the source index byte at +0x30, 0..6, anything else = valueless)
//   0x1406f0da0  builds the Lua host/package runtime (8-byte object, ctor
//                sub_14070baa0) with a copy of the 0x90-byte config at +0x20
//                and seven std::function hooks; replaces the old one at +0xc8,
//                clears +0x220
//
// Translated from text/chunks/1406e8100.asm.  The other five functions of the
// batch are listed as skipped in the manifest.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_428_types.hpp"

using gt::lua_bridge::LuaValue428;
using gt::lua_bridge::LuaValueMap428;
using gt::lua_bridge::LuaValueVec428;
using gt::lua_bridge::RbNode428;
using gt::lua_bridge::RbReuseOrAlloc428;
using gt::lua_bridge::StdFunction428;
using gt::lua_bridge::Str428;
using gt::lua_bridge::LuaEvent428;
using gt::lua_bridge::OptLuaEvent428;
using gt::lua_bridge::LuaPair428;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140ad2440(void* dst, const void* src);                  // std::string::_M_assign
// original code
void sub_140633600(LuaValue428* v);                              // Value: destroy active alternative
void sub_140634010(LuaValue428* dst, const LuaValue428* src);    // Value: copy-construct
void sub_1400883a0(void* str, const char* p, std::uint64_t n);   // std::string construct(p, n)
void sub_1406f4190(void* self, LuaValue428* tmp);                // *self->target = std::move(tmp)
RbNode428* sub_140633bd0(RbNode428* src_root, RbNode428* parent);  // _Rb_tree::_M_copy<_Alloc_node>
RbNode428* sub_1406fc010(RbNode428* src_root, RbNode428* parent, RbReuseOrAlloc428* gen);  // _M_copy<_Reuse_or_alloc_node>
void sub_1406336a0(RbNode428* root);                             // _Rb_tree::_M_erase
// 0x1406f0da0
void sub_14070baa0(void* obj, void* config, StdFunction428* hook0, StdFunction428* hooks);
void sub_1407092c0(void* obj);                                   // destructor of that object
void sub_1406ddcd0(StdFunction428* hooks);                       // destroys the 6 std::function hooks
// std::function managers / invokers of the ClientLuaSession hook lambdas
void sub_1406f2900();
void sub_1406f2980();
void sub_1406f29c0();
void sub_1406f2a00();
void sub_1406f2a40();
void sub_1406f2a80();
void sub_1406f33e0();
void sub_1406f3440();
void sub_1406f4040();
void sub_1406f4050();
void sub_1406f4070();
void sub_1406f4090();
}

extern "C" {
[[noreturn]] void sub_140b71110();                                 // throws "basic_string: construction from null"
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void sub_140acf650(void* str);                                     // std::string::_M_dispose
void sub_140ad27c0(void* dst, const void* src);                    // std::string copy-construct
void sub_140158c50(void* str, const char* p, std::uint64_t n);     // std::string(p, n)
bool sub_140089620(void* a, void* key);
bool sub_1406c3800(void* reg, void* key, void* out);
bool sub_140679d40(void* reg, void* key, void* out);
void sub_140075c40(void* str, const char* s, void* alloc);         // std::string(const char*)
void sub_140632e20(gt::lua_bridge::LuaPair428* pair, const char* key, LuaValue428* v);  // pair(key, std::move(v))
void sub_1406348f0(LuaValueMap428* map, void* init_list);          // map(initializer_list)
void sub_140633660(gt::lua_bridge::LuaPair428* pair);              // ~pair
void sub_140633200(LuaValue428* dst, LuaValue428* src);            // Value move-construct
}

namespace gt::lua_bridge {

namespace {

inline void ValueDestroyRange(LuaValue428* first, LuaValue428* last) {
    for (; first != last; ++first)
        if (first->index != 0xff) sub_140633600(first);
}

// std::__uninitialized_copy_a over Values with the _UninitDestroyGuard of the
// original (destroys what was constructed when a copy throws).
inline LuaValue428* ValueUninitCopy(const LuaValue428* first, const LuaValue428* last,
                                    LuaValue428* out) {
    LuaValue428* const start = out;
    try {
        for (; first != last; ++first, ++out) sub_140634010(out, first);
    } catch (...) {
        ValueDestroyRange(start, out);
        throw;
    }
    return out;
}

}  // namespace

// ---------------------------------------------------------------- 0x1406e8fc0
// self: lambda capture, +0x00 = Value* target.
void ValueCopyAssignVisit(LuaValue428** self, const LuaValue428* src) {
    switch (static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int8_t>(src->index)))) {
    case 0: {  // monostate
        LuaValue428* t = *self;
        std::uint8_t idx = t->index;
        if (idx != 0) {
            if (idx != 0xff) sub_140633600(t);
            t->index = 0;
        }
        return;
    }
    case 1: {  // bool
        LuaValue428* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 1) {
            t->storage[0] = src->storage[0];
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        std::uint8_t b = src->storage[0];
        t->index = 1;
        t->storage[0] = b;
        return;
    }
    case 2: {  // int64
        LuaValue428* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 2) {
            std::memcpy(t->storage, src->storage, 8);
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        std::uint64_t v;
        std::memcpy(&v, src->storage, 8);
        t->index = 2;
        std::memcpy(t->storage, &v, 8);
        return;
    }
    case 3: {  // double
        LuaValue428* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 3) {
            double d;
            std::memcpy(&d, src->storage, 8);
            std::memcpy(t->storage, &d, 8);
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        double d;
        std::memcpy(&d, src->storage, 8);
        t->index = 3;
        std::memcpy(t->storage, &d, 8);
        return;
    }
    case 4: {  // std::string
        LuaValue428* t = *self;
        if (t->index == 4) {
            sub_140ad2440(t, src);  // tail call
            return;
        }
        LuaValue428 tmp;
        void* sso = &tmp.storage[0x10];
        std::memcpy(tmp.storage, &sso, 8);
        const char* p;
        std::uint64_t n;
        std::memcpy(&p, src->storage, 8);
        std::memcpy(&n, src->storage + 8, 8);
        sub_1400883a0(&tmp, p, n);
        tmp.index = 4;
        LuaValue428* cap = t;
        sub_1406f4190(&cap, &tmp);
        if (tmp.index != 0xff) sub_140633600(&tmp);
        return;
    }
    case 5: {  // std::vector<Value>
        LuaValue428* t = *self;
        LuaValueVec428* tv = reinterpret_cast<LuaValueVec428*>(t->storage);
        const LuaValueVec428* sv = reinterpret_cast<const LuaValueVec428*>(src->storage);
        if (t->index != 5) {
            const LuaValue428* sb = sv->begin;
            const LuaValue428* se = sv->end;
            std::uint64_t bytes = reinterpret_cast<const std::uint8_t*>(se) -
                                  reinterpret_cast<const std::uint8_t*>(sb);
            LuaValue428* nb = nullptr;
            if (bytes != 0) nb = static_cast<LuaValue428*>(sub_140af2030(bytes));
            LuaValue428 tmp;
            LuaValueVec428* tvec = reinterpret_cast<LuaValueVec428*>(tmp.storage);
            tvec->begin = nb;
            tvec->end = nb;
            tvec->cap = reinterpret_cast<LuaValue428*>(reinterpret_cast<std::uint8_t*>(nb) + bytes);
            try {
                tvec->end = ValueUninitCopy(sb, se, nb);
            } catch (...) {
                if (nb != nullptr)
                    sub_140af1ff0(nb, reinterpret_cast<std::uint8_t*>(tvec->cap) -
                                          reinterpret_cast<std::uint8_t*>(nb));
                throw;
            }
            tmp.index = 5;
            LuaValue428* cap = t;
            sub_1406f4190(&cap, &tmp);
            if (tmp.index != 0xff) sub_140633600(&tmp);
            return;
        }
        if (reinterpret_cast<const LuaValue428*>(src) == t) return;
        LuaValue428* tb = tv->begin;
        const LuaValue428* sb = sv->begin;
        const LuaValue428* se = sv->end;
        std::uint64_t n = reinterpret_cast<const std::uint8_t*>(se) -
                          reinterpret_cast<const std::uint8_t*>(sb);
        LuaValue428* new_end;
        if (static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(tv->cap) -
                                       reinterpret_cast<std::uint8_t*>(tb)) < n) {
            LuaValue428* nb = static_cast<LuaValue428*>(sub_140af2030(n));
            try {
                ValueUninitCopy(sb, se, nb);
            } catch (...) {
                sub_140af1ff0(nb, n);
                throw;
            }
            ValueDestroyRange(tv->begin, tv->end);
            LuaValue428* ob = tv->begin;
            if (ob != nullptr)
                sub_140af1ff0(ob, reinterpret_cast<std::uint8_t*>(tv->cap) -
                                      reinterpret_cast<std::uint8_t*>(ob));
            tv->begin = nb;
            tv->cap = reinterpret_cast<LuaValue428*>(reinterpret_cast<std::uint8_t*>(nb) + n);
            new_end = reinterpret_cast<LuaValue428*>(reinterpret_cast<std::uint8_t*>(nb) + n);
        } else {
            LuaValue428* te = tv->end;
            std::uint64_t size = reinterpret_cast<std::uint8_t*>(te) - reinterpret_cast<std::uint8_t*>(tb);
            if (size < n) {
                const LuaValue428* mid = reinterpret_cast<const LuaValue428*>(
                    reinterpret_cast<const std::uint8_t*>(sb) + size);
                LuaValue428* d = tb;
                for (const LuaValue428* s = sb; s != mid; ++s, ++d) {
                    LuaValue428* cap = d;
                    ValueCopyAssignVisit(&cap, s);
                }
                te = tv->end;
                tb = tv->begin;
                se = sv->end;
                mid = reinterpret_cast<const LuaValue428*>(
                    reinterpret_cast<const std::uint8_t*>(sv->begin) +
                    (reinterpret_cast<std::uint8_t*>(te) - reinterpret_cast<std::uint8_t*>(tb)));
                ValueUninitCopy(mid, se, te);
                new_end = reinterpret_cast<LuaValue428*>(reinterpret_cast<std::uint8_t*>(tv->begin) + n);
            } else {
                LuaValue428* d = tb;
                for (const LuaValue428* s = sb; s != se; ++s, ++d) {
                    LuaValue428* cap = d;
                    ValueCopyAssignVisit(&cap, s);
                }
                ValueDestroyRange(d, te);
                new_end = reinterpret_cast<LuaValue428*>(reinterpret_cast<std::uint8_t*>(tv->begin) + n);
            }
        }
        tv->end = new_end;
        return;
    }
    case 6: {  // std::map
        LuaValue428* t = *self;
        const LuaValueMap428* sm = reinterpret_cast<const LuaValueMap428*>(src->storage);
        if (t->index == 6) {
            if (reinterpret_cast<const LuaValue428*>(src) == t) return;
            LuaValueMap428* tm = reinterpret_cast<LuaValueMap428*>(t->storage);
            RbNode428* header = &tm->header;
            RbReuseOrAlloc428 gen;
            gen.root = tm->header.parent;
            gen.nodes = tm->header.right;
            gen.tree = tm;
            if (gen.root != nullptr) {
                RbNode428* l = gen.nodes->left;
                gen.root->parent = nullptr;
                if (l != nullptr) gen.nodes = l;
            } else {
                gen.nodes = nullptr;
            }
            tm->header.parent = nullptr;
            tm->header.left = header;
            tm->header.right = header;
            tm->count = 0;
            if (sm->header.parent != nullptr) {
                RbNode428* root = sub_1406fc010(sm->header.parent, header, &gen);
                RbNode428* x = root;
                RbNode428* m;
                do { m = x; x = x->left; } while (x != nullptr);
                tm->header.left = m;
                x = root;
                do { m = x; x = x->right; } while (x != nullptr);
                tm->header.right = m;
                tm->header.parent = root;
                tm->count = sm->count;
            }
            if (gen.root != nullptr) sub_1406336a0(gen.root);
            return;
        }
        LuaValue428 tmp;
        LuaValueMap428* nm = reinterpret_cast<LuaValueMap428*>(tmp.storage);
        nm->header.color = 0;
        nm->header.parent = nullptr;
        nm->header.left = &nm->header;
        nm->header.right = &nm->header;
        nm->count = 0;
        if (sm->header.parent != nullptr) {
            RbNode428* root = sub_140633bd0(sm->header.parent, &nm->header);
            RbNode428* x = root;
            RbNode428* m;
            do { m = x; x = x->left; } while (x != nullptr);
            nm->header.left = m;
            x = root;
            do { m = x; x = x->right; } while (x != nullptr);
            nm->header.right = m;
            nm->header.parent = root;
            nm->count = sm->count;
        }
        tmp.index = 6;
        LuaValue428* cap = t;
        sub_1406f4190(&cap, &tmp);
        if (tmp.index != 0xff) sub_140633600(&tmp);
        return;
    }
    default: {  // valueless
        LuaValue428* t = *self;
        if (t->index != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        return;
    }
    }
}

// ---------------------------------------------------------------- 0x1406f0da0
// session: ClientLuaSession::Implementation (config at +0x20..+0xb0, runtime
// pointer at +0xc8, +0x220 qword, +0x22b flag).
namespace {
inline void FnDestroy(StdFunction428* f) {
    if (f->manager != nullptr)
        reinterpret_cast<void (*)(StdFunction428*, StdFunction428*, int)>(f->manager)(f, f, 3);
}
inline void FnSet(StdFunction428* f, void* cap, void (*mgr)(), void (*inv)()) {
    f->functor[0] = cap;
    f->functor[1] = nullptr;
    f->manager = reinterpret_cast<void*>(mgr);
    f->invoker = reinterpret_cast<void*>(inv);
}
}  // namespace

void BuildLuaRuntime(std::uint8_t* session) {
    void* obj = sub_140af2030(8);
    StdFunction428 hooks[6];
    std::memset(&hooks[4], 0, sizeof(StdFunction428));
    std::memset(&hooks[5], 0, sizeof(StdFunction428));
    StdFunction428 hook0;
    std::uint8_t config[0x90];
    if (session[0x22b] != 0) FnSet(&hooks[4], session, sub_1406f2980, sub_1406f3440);
    FnSet(&hook0, session, sub_1406f2900, sub_1406f33e0);
    FnSet(&hooks[0], session, sub_1406f29c0, sub_1406f4040);
    FnSet(&hooks[1], session, sub_1406f2a00, sub_1406f4050);
    FnSet(&hooks[2], session, sub_1406f2a40, sub_1406f4070);
    FnSet(&hooks[3], session, sub_1406f2a80, sub_1406f4090);
    std::memcpy(config, session + 0x20, 0x90);
    try {
        sub_14070baa0(obj, config, &hook0, hooks);
    } catch (...) {
        FnDestroy(&hook0);
        sub_1406ddcd0(hooks);
        sub_140af1ff0(obj, 8);
        throw;
    }
    void* old;
    std::memcpy(&old, session + 0xc8, 8);
    std::memcpy(session + 0xc8, &obj, 8);
    if (old != nullptr) {
        sub_1407092c0(old);
        sub_140af1ff0(old, 8);
    }
    FnDestroy(&hook0);
    FnDestroy(&hooks[5]);
    FnDestroy(&hooks[4]);
    FnDestroy(&hooks[3]);
    FnDestroy(&hooks[2]);
    FnDestroy(&hooks[1]);
    FnDestroy(&hooks[0]);
    std::uint64_t zero = 0;
    std::memcpy(session + 0x220, &zero, 8);
}


// ---------------------------------------------------------------- 0x1406ef510
// std::optional<LuaEvent> poll for one dialog/UI key.  Three sources, in
// order: the store banner (session +0xf8 object, flags +0xd8..+0x320),
// dialog actions (+0xe8 registry via 0x1406c3800) and UI events (+0xd8
// registry via 0x140679d40).  Each builds a std::map<string, Value>
// payload from an initializer list of pairs.
namespace {

inline void StrInit(Str428* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}
inline void StrDispose(Str428* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
// Inlined std::string move-construct (dst storage is raw); src reset.
inline void StrMove(Str428* dst, Str428* src) {
    std::uint64_t n = src->n;
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::memcpy(dst->buf, src->buf, n + 1);
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->n = n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

struct StrGuard428 {
    Str428* s;
    bool armed;
    ~StrGuard428() {
        if (armed) StrDispose(s);
    }
};
struct ValueGuard428 {
    LuaValue428* v;
    ~ValueGuard428() {
        if (v->index != 0xff) sub_140633600(v);
    }
};
struct PairsGuard428 {
    LuaPair428* base;
    int count;
    ~PairsGuard428() {
        while (count > 0) sub_140633660(&base[--count]);
    }
};

inline void EventInit(LuaEvent428* ev, const char* name, bool const68_b0) {
    std::memset(static_cast<void*>(ev), 0, sizeof(*ev));
    std::memcpy(ev->const_58, GB_GP(std::uint8_t, 0x140c9d890), 16);
    if (!const68_b0)
        std::memcpy(ev->const_68, GB_GP(std::uint8_t, 0x140c9d8a0), 16);
    else
        std::memcpy(ev->const_68, GB_GP(std::uint8_t, 0x140c9d8b0), 16);
    std::uint8_t alloc;
    sub_140075c40(&ev->name, name, &alloc);
}

// map(initializer_list{pairs, n}) moved into ev->payload (index 6), the
// event moved into *out (engaged), then the temporaries destroyed.
inline void EventFinish(OptLuaEvent428* out, LuaEvent428* ev, LuaPair428* pairs, int n,
                        std::uint64_t value_78, PairsGuard428* pg) {
    LuaValueMap428 tmp;
    struct {
        LuaPair428* p;
        std::uint64_t n;
    } il{pairs, static_cast<std::uint64_t>(n)};
    sub_1406348f0(&tmp, &il);
    LuaValueMap428* dm = reinterpret_cast<LuaValueMap428*>(ev->payload.storage);
    if (tmp.header.parent != nullptr) {
        dm->header.color = tmp.header.color;
        dm->header.parent = tmp.header.parent;
        dm->header.left = tmp.header.left;
        dm->header.right = tmp.header.right;
        tmp.header.parent->parent = &dm->header;
        dm->count = tmp.count;
        tmp.count = 0;
        tmp.header.parent = nullptr;
        tmp.header.left = &tmp.header;
        tmp.header.right = &tmp.header;
    } else {
        dm->header.color = 0;
        dm->header.parent = nullptr;
        dm->header.left = &dm->header;
        dm->header.right = &dm->header;
        dm->count = 0;
    }
    ev->payload.index = 6;
    ev->value_78 = value_78;
    LuaEvent428* o = &out->ev;
    StrMove(&o->name, &ev->name);
    o->payload.index = 0xff;
    sub_140633200(&o->payload, &ev->payload);
    std::uint8_t idx = ev->payload.index;
    out->engaged = 1;
    std::memcpy(o->const_58, ev->const_58, 16);
    o->payload.index = idx;
    o->value_78 = ev->value_78;
    std::memcpy(o->const_68, ev->const_68, 16);
    if (idx != 0xff) sub_140633600(&ev->payload);
    StrDispose(&ev->name);
    sub_1406336a0(tmp.header.parent);
    pg->count = 0;
    for (int i = n; i > 0;) sub_140633660(&pairs[--i]);
}

inline void ValueSetInt(LuaValue428* v, std::uint64_t x) {
    v->index = 2;
    std::memcpy(v->storage, &x, 8);
}

}  // namespace

OptLuaEvent428* PollLuaUiEvent(OptLuaEvent428* out, std::uint8_t** session, const std::uint64_t* key) {
    const char* const data = reinterpret_cast<const char*>(key[1]);
    const std::uint64_t len = key[0];
    void** const banner_holder = *reinterpret_cast<void***>(*session + 0xf8);

    std::uint64_t banner_hr[2] = {0, 0};  // handle, revision
    std::uint64_t banner_78 = 0;
    Str428 action;
    Str428 tab;
    StrInit(&action);
    StrInit(&tab);
    StrGuard428 g_action{&action, true};
    StrGuard428 g_tab{&tab, true};

    if (data == nullptr && len != 0) sub_140b71110();

    // key string (inlined std::string(p, n)); shares storage with the pairs
    alignas(16) std::uint8_t pair_area[4 * sizeof(LuaPair428)];
    Str428* ks = reinterpret_cast<Str428*>(pair_area);
    LuaPair428* pairs = reinterpret_cast<LuaPair428*>(pair_area);
    ks->p = ks->buf;
    {
        std::uint64_t c = len;
        if (len > 0xf) {
            ks->p = sub_140ad2550(ks, &c, 0);
            ks->cap = c;
            std::memcpy(ks->p, data, len);
        } else if (len == 1) {
            ks->buf[0] = *data;
        } else if (len != 0) {
            std::memcpy(ks->buf, data, len);
        }
        ks->p[c] = 0;
        ks->n = c;
    }
    StrGuard428 g_key{ks, true};

    std::uint8_t* const b = static_cast<std::uint8_t*>(*banner_holder);
    if (b[0xd8] != 0 && b[0xd9] == 0 && b[0xda] != 0 &&
        *reinterpret_cast<std::uint64_t*>(b + 0xf0) != 0 && b[0xdc] != 0 && b[0x1e0] != 0 &&
        b[0x320] != 0 && sub_140089620(b + 0x110, ks)) {
        // ---- store banner ----
        banner_78 = *reinterpret_cast<std::uint64_t*>(b + 0x2d8);
        std::memcpy(banner_hr, b + 0x2c8, 16);
        sub_140ad2440(&action, b + 0x2e0);
        sub_140ad2440(&tab, b + 0x300);
        b[0x320] = 0;
        g_key.armed = false;
        StrDispose(ks);

        LuaEvent428 ev;
        EventInit(&ev, GB_GP(const char, 0x140c9d2a3), false);  // "client.store_banner"
        StrGuard428 g_ev{&ev.name, true};
        LuaValue428 v1, v2, v3, v4;
        v1.index = 0xff;
        v2.index = 0xff;
        v3.index = 0xff;
        v4.index = 0xff;
        ValueGuard428 g1{&v1}, g2{&v2}, g3{&v3}, g4{&v4};
        PairsGuard428 pg{pairs, 0};
        StrMove(reinterpret_cast<Str428*>(v1.storage), &action);
        v1.index = 4;
        sub_140632e20(&pairs[0], GB_GP(const char, 0x140c9d2b7), &v1);  // "action"
        pg.count = 1;
        StrMove(reinterpret_cast<Str428*>(v2.storage), &tab);
        v2.index = 4;
        sub_140632e20(&pairs[1], GB_GP(const char, 0x140c9d2be), &v2);  // "tab"
        pg.count = 2;
        ValueSetInt(&v3, banner_hr[0]);
        sub_140632e20(&pairs[2], GB_GP(const char, 0x140c9d2c2), &v3);  // "handle"
        pg.count = 3;
        ValueSetInt(&v4, banner_hr[1]);
        sub_140632e20(&pairs[3], GB_GP(const char, 0x140c9d2c9), &v4);  // "revision"
        pg.count = 4;
        g_ev.armed = false;
        EventFinish(out, &ev, pairs, 4, banner_78, &pg);
        // ~v4 .. ~v1 run via the guards (original order), then ~tab, ~action
        return out;
    }
    g_key.armed = false;
    StrDispose(ks);

    // ---- dialog action (+0xe8) ----
    struct {
        std::uint64_t insertion;  // +0x00
        std::uint64_t value_08;   // +0x08
        Str428 dialog;            // +0x10
        Str428 id;                // +0x30
    } da;
    da.insertion = 0;
    da.value_08 = 0;
    StrInit(&da.dialog);
    StrInit(&da.id);
    StrGuard428 g_dialog{&da.dialog, true};
    StrGuard428 g_id{&da.id, true};
    void* const dreg = *reinterpret_cast<void**>(*session + 0xe8);
    sub_140158c50(ks, data, len);
    g_key.armed = true;
    bool found = sub_1406c3800(dreg, ks, &da);
    g_key.armed = false;
    StrDispose(ks);
    if (found) {
        LuaEvent428 ev;
        EventInit(&ev, GB_GP(const char, 0x140c9d2d2), false);  // "client.dialog_action"
        StrGuard428 g_ev{&ev.name, true};
        LuaValue428 v1, v2, v3;
        v1.index = 0xff;
        v2.index = 0xff;
        v3.index = 0xff;
        ValueGuard428 g1{&v1}, g2{&v2}, g3{&v3};
        PairsGuard428 pg{pairs, 0};
        ValueSetInt(&v1, da.insertion);
        sub_140632e20(&pairs[0], GB_GP(const char, 0x140c9d2e7), &v1);  // "insertion"
        pg.count = 1;
        sub_140ad27c0(v2.storage, &da.dialog);
        v2.index = 4;
        sub_140632e20(&pairs[1], GB_GP(const char, 0x140c9d2f1), &v2);  // "dialog"
        pg.count = 2;
        sub_140ad27c0(v3.storage, &da.id);
        v3.index = 4;
        sub_140632e20(&pairs[2], GB_GP(const char, 0x140c9d2f8), &v3);  // "id"
        pg.count = 3;
        g_ev.armed = false;
        EventFinish(out, &ev, pairs, 3, da.value_08, &pg);
        return out;
    }

    // ---- UI event (+0xd8, optional registry) ----
    void* const ureg = *reinterpret_cast<void**>(*session + 0xd8);
    if (ureg == nullptr) {
        std::memset(static_cast<void*>(out), 0, sizeof(*out));
        return out;
    }
    struct {
        std::uint64_t handle;     // +0x00
        std::uint64_t scope;      // +0x08
        Str428 event;             // +0x10
    } ue;
    ue.handle = 0;
    ue.scope = 0;
    StrInit(&ue.event);
    struct UeGuard {
        Str428* s;
        ~UeGuard() { sub_140acf650(s); }
    } g_ue{&ue.event};
    sub_140158c50(ks, data, len);
    g_key.armed = true;
    found = sub_140679d40(ureg, ks, &ue);
    g_key.armed = false;
    sub_140acf650(ks);
    if (!found) {
        std::memset(static_cast<void*>(out), 0, sizeof(*out));
        return out;
    }
    LuaEvent428 ev;
    EventInit(&ev, GB_GP(const char, 0x140c9d2fb), true);  // "client.ui"
    StrGuard428 g_ev{&ev.name, true};
    LuaValue428 v1, v2, v3;
    v1.index = 0xff;
    v2.index = 0xff;
    v3.index = 0xff;
    ValueGuard428 g1{&v1}, g2{&v2}, g3{&v3};
    PairsGuard428 pg{pairs, 0};
    ValueSetInt(&v1, ue.handle);
    sub_140632e20(&pairs[0], GB_GP(const char, 0x140c9d2c2), &v1);  // "handle"
    pg.count = 1;
    ValueSetInt(&v2, ue.scope);
    sub_140632e20(&pairs[1], GB_GP(const char, 0x140c9d305), &v2);  // "scope"
    pg.count = 2;
    {
        Str428* vs = reinterpret_cast<Str428*>(v3.storage);
        vs->p = vs->buf;
        sub_1400883a0(vs, ue.event.p, ue.event.n);
        v3.index = 4;
    }
    sub_140632e20(&pairs[2], GB_GP(const char, 0x140c9d30b), &v3);  // "event"
    pg.count = 3;
    g_ev.armed = false;
    EventFinish(out, &ev, pairs, 3, ue.scope, &pg);
    return out;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1406e8fc0, gt::lua_bridge::ValueCopyAssignVisit)
GB_HOOK(0x1406f0da0, gt::lua_bridge::BuildLuaRuntime)
GB_HOOK(0x1406ef510, gt::lua_bridge::PollLuaUiEvent)
