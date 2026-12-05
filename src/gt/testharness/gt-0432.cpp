// Batch gt-0432 (index 431): gt-app functions at 0x1406fe2c0..0x1406ff6be.
//
// Translated from the disassembly (rebuild-asm chunk 1406f40c0.asm and
// out/cache/text.dis) with the ida-full Hex-Rays output as a hint.  Contents:
//   * 0x1406fe2c0  font-model subscriber release ("font model is not
//     reentrant"): drops expired / matching weak_ptr subscribers and erases
//     the matching entries of the two string-keyed maps;
//   * 0x1406fe780  atexit destructor of the static std::set<std::string>;
//   * 0x1406fe7e0  function-local static std::set<std::string> of Lua
//     capability names (log, net.send, net.receive, ...; table 0x140c9eac0);
//   * 0x1406feb70  Lua package release (clears the package holder, notifies
//     the release callback, moves/destroys the optional strings);
//   * 0x1406ff040  Lua package retirement ("native package retirement hook
//     failed" error record on callback exception).
// Exceptions go through the original runtime; landing pads are reproduced
// with RAII guards / catch(...) in the original order.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_431_types.hpp"

using gt::b431::ErrorRecord;
using gt::b431::FontMapNode;
using gt::b431::FontModel;
using gt::b431::FontModelClosure;
using gt::b431::InsertPos;
using gt::b431::LuaPackage;
using gt::b431::NameView;
using gt::b431::PkgEntry;
using gt::b431::PkgHolder;
using gt::b431::RawString;
using gt::b431::RbHeader;
using gt::b431::RbNode;
using gt::b431::RetireOwner;
using gt::b431::SpCounted;
using gt::b431::StrSet;
using gt::b431::StrSetNode;
using gt::b431::WeakRef;

// CRT imports (bound to the original import thunks); asm labels keep GCC
// from applying builtin semantics.
extern "C" int gb431_memcmp(const void* a, const void* b, std::size_t n) __asm__("memcmp");
extern "C" void* gb431_memcpy(void* d, const void* s, std::size_t n) __asm__("memcpy");
extern "C" std::size_t gb431_strlen(const char* s) __asm__("strlen");

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                       // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                               // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                       // __cxa_allocate_exception
void sub_140af2410(void* obj);                                                 // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
int sub_140af2500(void* guard);                                                // __cxa_guard_acquire
void sub_140af2630(void* guard);                                               // __cxa_guard_release
void sub_140af2480(void* guard);                                               // __cxa_guard_abort
void sub_140aa5ba0(void* self, const char* what);                              // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                                // std::logic_error::~logic_error
[[noreturn]] void sub_140b99940(const char* what);                             // std::__throw_logic_error
RbNode* sub_140aec260(RbNode* x);                                              // _Rb_tree_increment
RbNode* sub_140aec890(RbNode* z, RbNode* header);                              // _Rb_tree_rebalance_for_erase
void sub_140aecde0(bool left, RbNode* x, RbNode* p, RbNode* header);           // _Rb_tree_insert_and_rebalance
char* sub_140ad2550(RawString* self, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
void sub_1400883a0(RawString* self, const char* p, std::uint64_t n);           // basic_string::_M_construct
void sub_140acf650(RawString* self);                                           // basic_string::_M_dispose
void sub_140ad27c0(RawString* self, RawString* src);                           // basic_string(basic_string&&)
void sub_140ad3540(RawString* self, RawString* src);                           // basic_string::operator=(&&)
int sub_140001460(void (*fn)());                                               // atexit
// shared_ptr counted base
void sub_1400057b0(SpCounted* pi);                                             // _Sp_counted_base::_M_release
void sub_140077ce0(SpCounted* pi);                                             // _M_release_last_use (cold)
// application
void sub_14008c280(RbNode* x);                                                 // set<string>::_M_erase
void sub_1406fe780();                                                          // set<string> atexit dtor
void sub_14016dbe0(InsertPos* res, StrSet* set, const char* p, std::uint64_t n);  // _M_get_insert_unique_pos
int sub_14017e280(const char* ap, std::uint64_t an, const char* bp, std::uint64_t bn);  // string compare
void sub_14097f7d0(RbNode* x);                                                 // package tree _M_erase
void sub_140633530(void* v);                                                   // variant alt 5 destroy
void sub_1406336a0(void* v);                                                   // variant alt 6 destroy
void sub_140633600(void* v);                                                   // variant reset
void sub_14070df90(PkgHolder* holder, RbNode* x);                              // holder map _M_erase
void sub_140936360(void** host, std::uint64_t handle);                         // release handle
void sub_140075c40(RawString* self, const char* s, void* alloc);               // string(const char*, alloc)
void sub_140b8246c(void* vec, ErrorRecord* rec);                               // vector<ErrorRecord> push
void sub_140b81e3a(ErrorRecord* rec);                                          // ErrorRecord dtor
}

namespace {

struct ExcFreeGuard {
    void* obj;
    bool on = true;
    ~ExcFreeGuard() {
        if (on) sub_140af2410(obj);
    }
};

struct StrDisposeGuard {
    RawString* s;
    bool on = true;
    ~StrDisposeGuard() {
        if (on) sub_140acf650(s);
    }
};

inline bool IsLocal(const RawString* s) { return s->p == s->buf; }

inline void DisposeInline(RawString* s) {
    if (!IsLocal(s)) sub_140af1ff0(s->p, s->cap + 1);
}

// Inlined _Sp_counted_base::_M_release (fast path for use == weak == 1).
inline void ReleaseInline(SpCounted* pi) {
    if (*reinterpret_cast<volatile std::uint64_t*>(&pi->use) == 0x100000001ull) {
        *reinterpret_cast<volatile std::uint64_t*>(&pi->use) = 0;
        GB_VCALL(void(SpCounted*), pi, 0x10)(pi);
        GB_VCALL(void(SpCounted*), pi, 0x18)(pi);
    } else if (__atomic_sub_fetch(&pi->use, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(pi);
    }
}

inline void WeakReleaseInline(SpCounted* pi) {
    if (pi != nullptr && __atomic_sub_fetch(&pi->weak, 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(SpCounted*), pi, 0x18)(pi);
}

}  // namespace

namespace gt::testharness {

// ---------------------------------------------------------------------------
// 0x1406fe2c0
namespace {

bool EraseFontMapMatches(RbHeader* h, const FontModelClosure* c) {
    bool changed = false;
    RbNode* hdr = &h->node;
    RbNode* x = h->node.left;
    while (x != hdr) {
        FontMapNode* n = reinterpret_cast<FontMapNode*>(x);
        std::uint64_t kn = n->key.n;
        if (kn != c->key_n || (kn != 0 && gb431_memcmp(n->key.p, c->key_p, kn) != 0)) {
            x = sub_140aec260(x);
            continue;
        }
        RbNode* next = sub_140aec260(x);
        FontMapNode* y = reinterpret_cast<FontMapNode*>(sub_140aec890(x, hdr));
        if (y->value_pi != nullptr) ReleaseInline(y->value_pi);
        DisposeInline(&y->key);
        x = next;
        changed = true;
        sub_140af1ff0(y, 0x60);
        h->count -= 1;
    }
    return changed;
}

}  // namespace

void FontModelReleaseSubscribers(FontModelClosure** pc) {
    FontModelClosure* c = *pc;
    FontModel* m = *c->model_ref;
    bool changed = m->busy != 0;
    if (changed) {
        void* e = sub_140af2120(0x10);
        {
            ExcFreeGuard g{e};
            sub_140aa5ba0(e, GB_GP(const char, 0x140c9de9a));  // "font model is not reentrant"
            g.on = false;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    m->busy = 1;

    WeakRef* it = m->subs_begin;
    while (it != m->subs_end) {
        SpCounted* pi = it->pi;
        if (pi != nullptr) {
            // weak_ptr::lock (_M_add_ref_lock_nothrow)
            std::int32_t cnt = *reinterpret_cast<volatile std::int32_t*>(&pi->use);
            for (;;) {
                if (cnt == 0) {
                    pi = nullptr;
                    break;
                }
                if (__atomic_compare_exchange_n(&pi->use, &cnt, cnt + 1, false, __ATOMIC_ACQ_REL,
                                                __ATOMIC_RELAXED))
                    break;
            }
            if (pi != nullptr) {
                if (cnt == 0x7fffffff) __builtin_trap();
                if (*reinterpret_cast<volatile std::int32_t*>(&pi->use) != 0) {
                    char* obj = static_cast<char*>(it->px);
                    if (obj != nullptr) {
                        std::uint64_t n = GB_FIELD(std::uint64_t, obj, 0x28);
                        if (n == c->key_n &&
                            (n == 0 || gb431_memcmp(GB_FIELD(const char*, obj, 0x20), c->key_p, n) == 0) &&
                            GB_FIELD(std::uint8_t, obj, 0xb0) == 0) {
                            GB_FIELD(std::uint8_t, obj, 0xb0) = 1;
                            changed = true;
                        }
                        ++it;
                        ReleaseInline(pi);
                        continue;
                    }
                }
            }
        }
        // vector<weak_ptr>::erase(it)
        WeakRef* end = m->subs_end;
        WeakRef* p = it + 1;
        if (end != p) {
            do {
                WeakRef v = *p;
                SpCounted* old = p[-1].pi;
                p->px = nullptr;
                p->pi = nullptr;
                p[-1] = v;
                WeakReleaseInline(old);
                ++p;
            } while (end != p);
            p = m->subs_end;
        }
        SpCounted* last = p[-1].pi;
        m->subs_end = p - 1;
        WeakReleaseInline(last);
        if (pi != nullptr) sub_1400057b0(pi);
    }

    if (EraseFontMapMatches(&m->map_a8, c)) changed = true;
    if (EraseFontMapMatches(&m->map_78, c)) changed = true;
    if (changed) {
        std::uint64_t g = m->generation;
        if (g != ~0ull) m->generation = g + 1;
    }
    m->busy = 0;
}

// ---------------------------------------------------------------------------
// 0x1406fe780: atexit destructor of the static set<string> at 0x140df0e40.
void LuaCapabilityNamesDtor() {
    RbNode* x = GB_G(RbNode*, 0x140df0e50);
    while (x != nullptr) {
        StrSetNode* n = reinterpret_cast<StrSetNode*>(x);
        sub_14008c280(x->right);
        x = x->left;
        DisposeInline(&n->value);
        sub_140af1ff0(n, 0x40);
    }
}

// ---------------------------------------------------------------------------
// 0x1406fe7e0: static const std::set<std::string> names{ <10 table entries> }
namespace {

struct GuardAbort {
    void* guard;
    bool on = true;
    ~GuardAbort() {
        if (on) sub_140af2480(guard);
    }
};

struct InitStrings {
    RawString* arr;
    std::uint64_t count = 0;
    ~InitStrings() {
        RawString* s = arr + count;
        while (s != arr) {
            --s;
            sub_140acf650(s);
        }
    }
};

struct SetEraseGuard {
    bool on = true;
    ~SetEraseGuard() {
        if (on) sub_14008c280(GB_G(RbNode*, 0x140df0e50));
    }
};

}  // namespace

StrSet* LuaCapabilityNames() {
    StrSet* set = GB_GP(StrSet, 0x140df0e40);
    void* guard = GB_GP(std::uint8_t, 0x140df0e20);
    if (GB_G(std::uint8_t, 0x140df0e20) != 0) return set;
    if (sub_140af2500(guard) == 0) return set;

    GuardAbort ga{guard};
    RawString arr[10];
    InitStrings ag{arr};
    const char* const* tbl = GB_GP(const char* const, 0x140c9eac0);
    for (int i = 0; i < 10; ++i) {
        RawString* s = &arr[i];
        const char* src = tbl[i];
        char* p = s->buf;
        s->p = p;
        if (src == nullptr)
            sub_140b99940(GB_GP(const char, 0x140c9e660));  // "basic_string: construction from null is not valid"
        std::uint64_t len = gb431_strlen(src);
        std::uint64_t cap = len;
        if (len > 0xf) {
            p = sub_140ad2550(s, &cap, 0);
            s->p = p;
            s->cap = cap;
            gb431_memcpy(p, src, len);
            len = cap;
            p = s->p;
        } else if (len == 1) {
            s->buf[0] = src[0];
        } else if (len != 0) {
            gb431_memcpy(p, src, len);
            len = cap;
            p = s->p;
        }
        p[len] = 0;
        s->n = len;
        ag.count = static_cast<std::uint64_t>(i) + 1;
    }

    RbNode* hdr = &set->hdr.node;
    set->hdr.node.color = 0;
    set->hdr.node.right = hdr;
    set->hdr.count = 0;
    set->hdr.node.parent = nullptr;
    set->hdr.node.left = hdr;
    SetEraseGuard sg;

    std::uint64_t cnt = 0;
    for (RawString* s = arr; s != arr + 10; ++s) {
        const char* kp = s->p;
        std::uint64_t kn = s->n;
        RbNode* x = nullptr;
        RbNode* par = nullptr;
        bool generic = true;
        if (cnt != 0) {
            StrSetNode* r = reinterpret_cast<StrSetNode*>(set->hdr.node.right);
            std::uint64_t rn = r->value.n;
            std::uint64_t m = kn <= rn ? kn : rn;
            bool lt;
            int cr = 0;
            if (m != 0) cr = gb431_memcmp(r->value.p, kp, m);
            if (cr != 0) {
                lt = cr < 0;
            } else {
                std::int64_t d = static_cast<std::int64_t>(rn - kn);
                if (d > 0x7fffffffll)
                    lt = false;
                else if (d < -0x80000000ll)
                    lt = true;
                else
                    lt = static_cast<std::int32_t>(d) < 0;
            }
            if (lt) {
                generic = false;
                par = &r->base;
            }
        }
        if (generic) {
            InsertPos ip;
            sub_14016dbe0(&ip, set, kp, kn);
            x = ip.x;
            par = ip.p;
            if (par == nullptr) continue;
        }
        bool left = x != nullptr || par == hdr;
        if (!left) {
            StrSetNode* pn = reinterpret_cast<StrSetNode*>(par);
            left = (static_cast<std::uint32_t>(sub_14017e280(kp, kn, pn->value.p, pn->value.n)) >> 31) != 0;
        }
        StrSetNode* node = static_cast<StrSetNode*>(sub_140af2030(0x40));
        node->value.p = node->value.buf;
        try {
            sub_1400883a0(&node->value, kp, kn);
        } catch (...) {
            sub_140af1ff0(node, 0x40);
            throw;
        }
        sub_140aecde0(left, &node->base, par, hdr);
        cnt = ++set->hdr.count;
    }

    sub_140001460(&sub_1406fe780);
    sub_140af2630(guard);
    sg.on = false;
    ga.on = false;
    ag.count = 0;
    RawString* s = arr + 10;
    do {
        --s;
        DisposeInline(s);
    } while (s != arr);
    return set;
}

}  // namespace gt::testharness

namespace gt::lua_bridge {

namespace {

inline char* N(RbNode* x) { return reinterpret_cast<char*>(x); }

// Package tree (nodes 0x130 bytes, value variant at +0xc0, index at +0xf0)
// with the alternatives destroyed inline (0x1406feb70).
void ClearPkgTreeInline(RbNode* x) {
    while (x != nullptr) {
        char* n = N(x);
        sub_14097f7d0(x->right);
        std::int64_t tag = GB_FIELD(std::int8_t, n, 0xf0);
        x = x->left;
        if (static_cast<std::int8_t>(tag) != -1 && static_cast<std::uint64_t>(tag) > 3) {
            if (tag == 5) {
                sub_140633530(n + 0xc0);
            } else if (tag == 6) {
                sub_1406336a0(GB_FIELD(void*, n, 0xd0));
            } else if (GB_FIELD(char*, n, 0xc0) != n + 0xd0) {
                sub_140af1ff0(GB_FIELD(char*, n, 0xc0), GB_FIELD(std::uint64_t, n, 0xd0) + 1);
            }
        }
        if (GB_FIELD(char*, n, 0x50) != n + 0x60)
            sub_140af1ff0(GB_FIELD(char*, n, 0x50), GB_FIELD(std::uint64_t, n, 0x60) + 1);
        sub_140af1ff0(n, 0x130);
    }
}

// Same tree with variant reset through 0x140633600 (0x1406ff040).
void ClearPkgTreeReset(RbNode* x) {
    while (x != nullptr) {
        char* n = N(x);
        sub_14097f7d0(x->right);
        x = x->left;
        if (GB_FIELD(std::uint8_t, n, 0xf0) != 0xff) sub_140633600(n + 0xc0);
        if (GB_FIELD(char*, n, 0x50) != n + 0x60)
            sub_140af1ff0(GB_FIELD(char*, n, 0x50), GB_FIELD(std::uint64_t, n, 0x60) + 1);
        sub_140af1ff0(n, 0x130);
    }
}

inline void ResetTree(RbHeader* h) {
    h->node.parent = nullptr;
    h->node.left = &h->node;
    h->node.right = &h->node;
    h->count = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1406feb70
void sub_1406feb70(RetireOwner* owner, LuaPackage* pkg, std::uint8_t keep) {
    PkgHolder* holder = pkg->holder_1c0;
    RbNode* hdr = &holder->hdr.node;
    for (RbNode* it = holder->hdr.node.left; hdr != it; it = sub_140aec260(it)) {
        PkgEntry* e = *GB_FIELD(PkgEntry**, it, 0x28);
        RbNode* x = e->tree_88.node.parent;
        e->state_e0 = 0x100;
        ClearPkgTreeInline(x);
        x = e->tree_b8.node.parent;
        ResetTree(&e->tree_88);
        ClearPkgTreeInline(x);
        e->flag_78 = 0;
        ResetTree(&e->tree_b8);
    }
    RbNode* x = holder->hdr.node.parent;
    while (x != nullptr) {
        RbNode* n = x;
        sub_14070df90(holder, x->right);
        PkgEntry** up = GB_FIELD(PkgEntry**, n, 0x28);
        x = x->left;
        if (up != nullptr) {
            PkgEntry* e = *up;
            if (e != nullptr) {
                sub_14097f7d0(e->tree_b8.node.parent);
                sub_14097f7d0(e->tree_88.node.parent);
                sub_140acf650(&e->s_40);
                DisposeInline(&e->s_20);
                sub_140af1ff0(e, 0xe8);
            }
            sub_140af1ff0(up, 8);
        }
        sub_140af1ff0(n, 0x58);
    }
    holder->hdr.node.parent = nullptr;
    holder->hdr.count = 0;
    holder->value_30 = 0;
    std::uint64_t handle = pkg->handle_f8;
    holder->hdr.node.left = hdr;
    holder->hdr.node.right = hdr;
    if (handle != 0) {
        void** host = pkg->host_e8;
        if (GB_FIELD(std::int32_t, *host, 0x5f8) == 1) {
            if (owner->on_release_d0.manager != nullptr) {
                std::uint64_t hv = handle;
                NameView v{pkg->name.n, pkg->name.p};
                reinterpret_cast<void (*)(void*, NameView*, std::uint64_t*)>(owner->on_release_d0.invoker)(
                    &owner->on_release_d0, &v, &hv);
            }
            sub_140936360(pkg->host_e8, pkg->handle_f8);
        }
    }
    pkg->handle_f8 = 0;
    std::uint8_t s108 = pkg->opt_108_set;
    if (keep == 0) {
        if (s108 != 0) {
            pkg->opt_108_set = 0;
            DisposeInline(&pkg->opt_108);
        }
        if (pkg->opt_138_set != 0) {
            pkg->opt_138_set = 0;
            sub_140acf650(&pkg->opt_138);
        }
        return;
    }
    if (s108 == 0) return;
    std::uint64_t v100 = pkg->value_100;
    std::uint8_t s138 = pkg->opt_138_set;
    pkg->value_130 = v100;
    if (s138 == 0) {
        sub_140ad27c0(&pkg->opt_138, &pkg->opt_108);
        pkg->opt_138_set = 1;
    } else {
        sub_140ad3540(&pkg->opt_138, &pkg->opt_108);
    }
    if (pkg->opt_108_set == 0) return;
    pkg->opt_108_set = 0;
    DisposeInline(&pkg->opt_108);
}

// ---------------------------------------------------------------------------
// 0x1406ff040
namespace {

// Element of the package deque (0x80 bytes, 4 per 0x200-byte node).
void DestroyDequeElemReset(char* e) {
    if (GB_FIELD(std::uint8_t, e, 0x50) != 0xff) sub_140633600(e + 0x20);
    if (GB_FIELD(char*, e, 0) != e + 0x10)
        sub_140af1ff0(GB_FIELD(char*, e, 0), GB_FIELD(std::uint64_t, e, 0x10) + 1);
}

void DestroyDequeElemInline(char* e) {
    std::int64_t tag = GB_FIELD(std::int8_t, e, 0x50);
    if (static_cast<std::int8_t>(tag) != -1 && static_cast<std::uint64_t>(tag) > 3) {
        if (tag == 5) {
            char* end = GB_FIELD(char*, e, 0x28);
            char* p = GB_FIELD(char*, e, 0x20);
            while (end != p) {
                if (GB_FIELD(std::uint8_t, p, 0x30) != 0xff) {
                    char* q = p;
                    p += 0x38;
                    sub_140633600(q);
                } else {
                    p += 0x38;
                }
            }
            p = GB_FIELD(char*, e, 0x20);
            if (p != nullptr)
                sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, e, 0x30) - p));
        } else if (tag == 6) {
            sub_1406336a0(GB_FIELD(void*, e, 0x30));
        } else if (GB_FIELD(char*, e, 0x20) != e + 0x30) {
            sub_140af1ff0(GB_FIELD(char*, e, 0x20), GB_FIELD(std::uint64_t, e, 0x30) + 1);
        }
    }
    if (GB_FIELD(char*, e, 0) != e + 0x10)
        sub_140af1ff0(GB_FIELD(char*, e, 0), GB_FIELD(std::uint64_t, e, 0x10) + 1);
}

struct RecordGuard {
    ErrorRecord* rec;
    bool on = true;
    ~RecordGuard() {
        if (on) sub_140b81e3a(rec);
    }
};

}  // namespace

void RetireNativePackage(RetireOwner* owner, LuaPackage* pkg) {
    if (pkg->retired_f2 != 0) return;
    void* s_last = pkg->dq_start[2];
    char** s_node = static_cast<char**>(pkg->dq_start[3]);
    char* f_cur = static_cast<char*>(pkg->dq_finish[0]);
    pkg->retired_f2 = 1;
    void* s_cur = pkg->dq_start[0];
    void* s_first = pkg->dq_start[1];
    char* f_first = static_cast<char*>(pkg->dq_finish[1]);
    char** f_node = static_cast<char**>(pkg->dq_finish[3]);
    char* cur = static_cast<char*>(s_cur);
    char** nodes = s_node + 1;

    // deque::_M_destroy_data_aux(begin(), end())
    if (nodes < f_node) {
        for (char** np = nodes; np < f_node; ++np) {
            char* e = *np;
            char* stop = e + 0x200;
            do {
                DestroyDequeElemInline(e);
                e += 0x80;
            } while (e != stop);
        }
        goto two_ranges;
    }
    if (f_node == s_node) {
        for (; f_cur != cur; cur += 0x80) DestroyDequeElemReset(cur);
    } else {
    two_ranges:
        for (char* last = static_cast<char*>(s_last); cur != last; cur += 0x80) DestroyDequeElemReset(cur);
        for (; f_cur != f_first; f_first += 0x80) DestroyDequeElemReset(f_first);
    }
    // _M_destroy_nodes(start.node + 1, finish.node + 1)
    {
        char** stop = static_cast<char**>(pkg->dq_finish[3]) + 1;
        for (char** np = nodes; np < stop; ++np) sub_140af1ff0(*np, 0x200);
    }
    PkgHolder* holder = pkg->holder_1c0;
    pkg->dq_finish[0] = s_cur;
    pkg->dq_finish[1] = s_first;
    pkg->dq_finish[2] = s_last;
    pkg->dq_finish[3] = s_node;

    RbNode* hdr = &holder->hdr.node;
    for (RbNode* it = holder->hdr.node.left; hdr != it; it = sub_140aec260(it)) {
        PkgEntry* e = *GB_FIELD(PkgEntry**, it, 0x28);
        RbNode* x = e->tree_88.node.parent;
        e->state_e0 = 0x100;
        ClearPkgTreeReset(x);
        x = e->tree_b8.node.parent;
        ResetTree(&e->tree_88);
        ClearPkgTreeReset(x);
        e->flag_78 = 0;
        ResetTree(&e->tree_b8);
    }
    RbNode* x = holder->hdr.node.parent;
    if (x != nullptr) {
        do {
            RbNode* n = x;
            sub_14070df90(holder, x->right);
            PkgEntry** up = GB_FIELD(PkgEntry**, n, 0x28);
            x = x->left;
            if (up != nullptr) {
                PkgEntry* e = *up;
                if (e != nullptr) {
                    sub_14097f7d0(e->tree_b8.node.parent);
                    sub_14097f7d0(e->tree_88.node.parent);
                    sub_140acf650(&e->s_40);
                    sub_140acf650(&e->s_20);
                    sub_140af1ff0(e, 0xe8);
                }
                sub_140af1ff0(up, 8);
            }
            sub_140af1ff0(n, 0x58);
        } while (x != nullptr);
        holder->hdr.node.parent = nullptr;
    }
    holder->hdr.node.left = hdr;
    holder->hdr.node.right = hdr;
    holder->hdr.count = 0;
    holder->value_30 = 0;

    if (owner->on_retire_f0.manager == nullptr) return;
    NameView v{pkg->name.n, pkg->name.p};
    try {
        reinterpret_cast<void (*)(void*, NameView*)>(owner->on_retire_f0.invoker)(&owner->on_retire_f0, &v);
    } catch (...) {
        try {
            ErrorRecord rec;
            char alloc_a, alloc_b;
            rec.s[0].p = rec.s[0].buf;
            sub_1400883a0(&rec.s[0], pkg->name.p, pkg->name.n);
            StrDisposeGuard g0{&rec.s[0]};
            rec.s[1].p = rec.s[1].buf;
            sub_1400883a0(&rec.s[1], pkg->source.p, pkg->source.n);
            StrDisposeGuard g1{&rec.s[1]};
            sub_140075c40(&rec.s[2], GB_GP(const char, 0x140c9e692), &alloc_a);  // "cleanup"
            StrDisposeGuard g2{&rec.s[2]};
            // "native package retirement hook failed"
            sub_140075c40(&rec.s[3], GB_GP(const char, 0x140c9e6a0), &alloc_b);
            g2.on = false;
            g1.on = false;
            g0.on = false;
            RecordGuard rg{&rec};
            sub_140b8246c(owner->errors_210, &rec);
            rg.on = false;
            sub_140b81e3a(&rec);
        } catch (...) {
        }
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1406fe2c0, gt::testharness::FontModelReleaseSubscribers)
GB_HOOK(0x1406fe780, gt::testharness::LuaCapabilityNamesDtor)
GB_HOOK(0x1406fe7e0, gt::testharness::LuaCapabilityNames)
GB_HOOK(0x1406feb70, gt::lua_bridge::sub_1406feb70)
GB_HOOK(0x1406ff040, gt::lua_bridge::RetireNativePackage)
