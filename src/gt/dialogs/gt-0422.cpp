// Batch gt-0422 (index 421): gt-app functions at 0x1406c2580..0x1406c310a.
//
// Teardown and lookup helpers of the "dialog model" (string evidence:
// "dialog model is not reentrant" at 0x140c9b0d5, thrown as std::logic_error
// by 0x1406c3030).  The model is reached through a holder whose first qword
// points at it; +0x140 is the re-entrancy flag.
//
//   0x1406c2580  _Rb_tree::_M_erase for 0x190-byte nodes (tree at model+0x08)
//   0x1406c2670  _Rb_tree::_M_erase for map<string, deque<0x78 elem>> (model+0xc8)
//   0x1406c2930  model reset: flushes the pending tree into the sink at +0xf8,
//                clears every container, frees the owned object at +0xf0
//   0x1406c2f30  map<string, ...>::find with a {data, size} key
//   0x1406c3030  lookup by key + dispatch to 0x1406bdb00 (guarded by +0x140)
//
// Translated from the ida-full Hex-Rays output, cross-checked against
// rebuild-asm/text/chunks/1406b7390.asm and out/cache/text.dis.  Exception
// regions come from the functions' LSDA (.xdata handler data, parsed with
// gb-analysis-scratch/b421_lsda.py):
//   0x1406c2670: handler, empty call-site table      -> noexcept
//   0x1406c2930: 0x1406c29ca (sub_140648050) catch(...) -> clear flag, return;
//                0x1406c2a20..0x1406c2a47 (per-entry handler calls) catch(...)
//                -> continue with the next entry; everything else terminates
//   0x1406c3030: cleanup around sub_1406b7390 clears the flag and resumes;
//                __cxa_free_exception pad around the logic_error constructor.
// Hex-Rays mis-typed the return values of the destructors as double.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_421_types.hpp"

using gt::dialogs::b421::DequeElem78;
using gt::dialogs::b421::DialogModel;
using gt::dialogs::b421::Elem68;
using gt::dialogs::b421::Elem88;
using gt::dialogs::b421::Fn;
using gt::dialogs::b421::KeyView;
using gt::dialogs::b421::Node100;
using gt::dialogs::b421::Node190;
using gt::dialogs::b421::Node48;
using gt::dialogs::b421::Node90;
using gt::dialogs::b421::NodeE0;
using gt::dialogs::b421::Owned60;
using gt::dialogs::b421::PendingEntry;
using gt::dialogs::b421::PendingNode;
using gt::dialogs::b421::RbNode;
using gt::dialogs::b421::Str;
using gt::dialogs::b421::StrMap;
using gt::dialogs::b421::StrMapNode;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
RbNode* sub_140aec260(RbNode* n);                                 // std::_Rb_tree_increment
void sub_140acf650(void* s);                                      // std::string::_M_dispose
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error

// original code
void sub_1402bbac0(void* obj);
void sub_1406c01b0(RbNode* n);       // _M_erase of the map at model+0x38
void sub_1406bfc80(RbNode* n);       // _M_erase of the map at model+0x68
void sub_1406bedb0(RbNode* n);       // _M_erase of the map at model+0x98
void sub_140648050(void* result, void* sink);
std::uint64_t sub_140645fe0(void* sink, void* key, std::uint64_t value);
std::uint64_t sub_1406474b0(void* sink, void* key, std::uint64_t value);
void sub_1406b7390(DialogModel* model);
std::uint64_t sub_1406bdb00(DialogModel** holder, void* value, void* a3, void* a4);
}

namespace gt::dialogs {

namespace {

// Inline std::string destructor as emitted by the original.
inline void DisposeStr(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inline std::function destructor: _M_manager(&f, &f, __destroy_functor).
inline void DestroyFn(Fn* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

inline void DestroyElem78(DequeElem78* e) {
    DestroyFn(&e->fn_50);
    DisposeStr(&e->str_30);
    DisposeStr(&e->str_10);
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Cleanup pad of 0x1406c3030: clears the re-entrancy flag when
// sub_1406b7390 unwinds.
struct BusyGuard {
    DialogModel* m;
    ~BusyGuard() {
        if (m != nullptr) m->busy = 0;
    }
};

}  // namespace

// 0x1406c2580: _Rb_tree::_M_erase for the 0x190-byte nodes.
void EraseNode190(Node190* x) {
    while (x != nullptr) {
        EraseNode190(reinterpret_cast<Node190*>(x->base.right));
        std::uint8_t* vb = x->vec_begin;
        Node190* next = reinterpret_cast<Node190*>(x->base.left);
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(x->vec_eos - vb));
        sub_1402bbac0(x->obj_158);
        DisposeStr(&x->str_f8);
        DisposeStr(&x->str_d8);
        sub_1402bbac0(x->obj_80);
        DisposeStr(&x->str_58);
        DisposeStr(&x->str_38);
        sub_140af1ff0(x, 0x190);
        x = next;
    }
}

// 0x1406c2670: _Rb_tree::_M_erase for map<string, deque<DequeElem78>>.
void EraseNode90(Node90* x) noexcept {
    while (x != nullptr) {
        EraseNode90(reinterpret_cast<Node90*>(x->base.right));
        Node90* y = x;
        DequeElem78** finish_node = y->finish_node;
        DequeElem78* finish_cur = y->finish_cur;
        DequeElem78* finish_first = y->finish_first;
        x = reinterpret_cast<Node90*>(y->base.left);
        DequeElem78* cur = y->start_cur;
        DequeElem78* start_last = y->start_last;
        DequeElem78** start_node = y->start_node;

        // full deque nodes (4 elements, 0x1e0 bytes) between start and finish
        for (DequeElem78** n = start_node + 1; n < finish_node; ++n) {
            DequeElem78* e = *n;
            DequeElem78* end = reinterpret_cast<DequeElem78*>(
                reinterpret_cast<std::uint8_t*>(*n) + 0x1e0);
            do {
                DestroyElem78(e);
                ++e;
            } while (e != end);
        }
        if (finish_node == start_node) {
            for (; finish_cur != cur; ++cur) DestroyElem78(cur);
        } else {
            for (; start_last != cur; ++cur) DestroyElem78(cur);
            for (; finish_cur != finish_first; ++finish_first) DestroyElem78(finish_first);
        }

        if (y->map != nullptr) {
            DequeElem78** n = y->start_node;
            DequeElem78** stop = y->finish_node + 1;
            for (; n < stop; ++n) sub_140af1ff0(*n, 0x1e0);
            sub_140af1ff0(y->map, y->map_size * 8);
        }
        DisposeStr(&y->key);
        sub_140af1ff0(y, 0x90);
    }
}

// 0x1406c2930: dialog model reset.  Flushes the pending entries of every
// node in the tree at +0x08 into the sink at +0xf8 (when there is one),
// then clears all containers and frees the owned object at +0xf0.
void ResetDialogModel(DialogModel** holder) noexcept {
    DialogModel* m = *holder;
    if (m->busy != 0) return;

    void* sink = m->sink_f8;
    m->busy = 1;
    RbNode* hdr = &m->pending.node;
    RbNode* node = m->pending.node.left;   // leftmost (+0x18)

    bool run = true;   // false: tree empty, go straight to the clearing
    if (sink != nullptr) {
        if (node == hdr) {
            run = false;
        } else {
            RbNode* c = node;
            bool found = true;
            while (reinterpret_cast<PendingNode*>(c)->pend_end ==
                   reinterpret_cast<PendingNode*>(c)->pend_begin) {
                c = sub_140aec260(c);
                if (c == hdr) {
                    found = false;
                    break;
                }
            }
            if (found && hdr != c) {
                alignas(16) std::uint8_t result[0xc8];
                bool failed = false;
                try {
                    sub_140648050(result, sink);
                } catch (...) {
                    failed = true;
                }
                if (failed) {
                    (*holder)->busy = 0;
                    return;
                }
                m = *holder;
                node = m->pending.node.left;
                hdr = &m->pending.node;
                if (hdr == node) run = false;
            }
        }
    } else if (hdr == node) {
        run = false;
    }

    if (run) {
        for (;;) {
            PendingNode* pn = reinterpret_cast<PendingNode*>(node);
            if (m->sink_f8 == nullptr) {
                // no sink: drop the remaining pending entries
                do {
                    pn = reinterpret_cast<PendingNode*>(node);
                    PendingEntry* b = pn->pend_begin;
                    if (pn->pend_end != b) pn->pend_end = b;
                    node = sub_140aec260(node);
                } while (hdr != node);
                break;
            }
            PendingEntry* e = pn->pend_begin;
            PendingEntry* end = pn->pend_end;
            if (e != end) {
                void* key = pn->key_38;
                for (; e != end; ++e) {
                    try {
                        if (e->flag_10 != 0)
                            sub_140645fe0(m->sink_f8, key, e->value_08);
                        else
                            sub_1406474b0(m->sink_f8, key, e->value_08);
                    } catch (...) {
                    }
                }
                PendingEntry* b = pn->pend_begin;
                if (b != pn->pend_end) pn->pend_end = b;
            }
            node = sub_140aec260(node);
            if (node == hdr) break;
        }
    }

    // tree at +0x08 (0x190-byte nodes)
    EraseNode190(reinterpret_cast<Node190*>(m->pending.node.parent));
    Node48* n48 = reinterpret_cast<Node48*>(m->map_38.node.parent);
    m->pending.node.left = hdr;
    m->pending.node.parent = nullptr;
    m->pending.node.right = hdr;
    m->pending.count = 0;
    while (n48 != nullptr) {
        Node48* y = n48;
        sub_1406c01b0(n48->base.right);
        n48 = reinterpret_cast<Node48*>(n48->base.left);
        DisposeStr(&y->str_20);
        sub_140af1ff0(y, 0x48);
    }

    // map at +0x38
    NodeE0* ne0 = reinterpret_cast<NodeE0*>(m->map_68.node.parent);
    m->map_38.node.parent = nullptr;
    m->map_38.node.left = &m->map_38.node;
    m->map_38.node.right = &m->map_38.node;
    m->map_38.count = 0;
    while (ne0 != nullptr) {
        NodeE0* y = ne0;
        sub_1406bfc80(ne0->base.right);
        ne0 = reinterpret_cast<NodeE0*>(ne0->base.left);
        DisposeStr(&y->str_78);
        DisposeStr(&y->str_58);
        DisposeStr(&y->str_28);
        sub_140af1ff0(y, 0xe0);
    }

    // map at +0x68
    Node100* n100 = reinterpret_cast<Node100*>(m->map_98.node.parent);
    m->map_68.node.parent = nullptr;
    m->map_68.node.left = &m->map_68.node;
    m->map_68.node.right = &m->map_68.node;
    m->map_68.count = 0;
    while (n100 != nullptr) {
        Node100* y = n100;
        sub_1406bedb0(n100->base.right);
        Elem88* vend = y->vec_end;
        Elem88* v = y->vec_begin;
        n100 = reinterpret_cast<Node100*>(n100->base.left);
        if (vend != v) {
            do {
                DisposeStr(&v->str_60);
                DisposeStr(&v->str_40);
                DisposeStr(&v->str_20);
                DisposeStr(&v->str_00);
                ++v;
            } while (vend != v);
            v = y->vec_begin;
        }
        if (v != nullptr)
            sub_140af1ff0(v, static_cast<std::uint64_t>(
                                 reinterpret_cast<std::uint8_t*>(y->vec_eos) -
                                 reinterpret_cast<std::uint8_t*>(v)));
        DisposeStr(&y->str_c0);
        DisposeStr(&y->str_a0);
        DisposeStr(&y->str_80);
        DisposeStr(&y->str_58);
        DisposeStr(&y->str_38);
        sub_140af1ff0(y, 0x100);
    }

    // map at +0x98
    Node90* n90 = reinterpret_cast<Node90*>(m->map_c8.node.parent);
    m->map_98.node.parent = nullptr;
    m->map_98.node.left = &m->map_98.node;
    m->map_98.node.right = &m->map_98.node;
    m->map_98.count = 0;
    EraseNode90(n90);

    // map at +0xc8, owned object at +0xf0
    Owned60* o = m->owned_f0;
    m->map_c8.node.parent = nullptr;
    m->map_c8.node.left = &m->map_c8.node;
    m->map_c8.node.right = &m->map_c8.node;
    m->map_c8.count = 0;
    m->owned_f0 = nullptr;
    if (o != nullptr) {
        DestroyFn(&o->fn_40);
        Elem68* vend = o->vec_end;
        Elem68* v = o->vec_begin;
        if (vend != v) {
            do {
                DisposeStr(&v->str_40);
                DisposeStr(&v->str_20);
                DisposeStr(&v->str_00);
                ++v;
            } while (vend != v);
            v = o->vec_begin;
        }
        if (v != nullptr)
            sub_140af1ff0(v, static_cast<std::uint64_t>(
                                 reinterpret_cast<std::uint8_t*>(o->vec_eos) -
                                 reinterpret_cast<std::uint8_t*>(v)));
        sub_140acf650(o);
        sub_140af1ff0(o, 0x60);
    }
    std::memset(m->zero_130, 0, sizeof m->zero_130);
    (*holder)->busy = 0;
}

// 0x1406c2f30: std::map<std::string, ...>::find(key) with a {data, size} key.
StrMapNode* FindByKey(StrMap* map, const char* kp, std::uint64_t kn) {
    RbNode* hdr = &map->header.node;
    RbNode* x = map->header.node.parent;
    if (x == nullptr) return reinterpret_cast<StrMapNode*>(hdr);

    RbNode* y = hdr;
    do {
        StrMapNode* xn = reinterpret_cast<StrMapNode*>(x);
        std::uint64_t nn = xn->key_n;
        std::uint64_t len = kn <= nn ? kn : nn;
        int c = 0;
        if (len != 0) c = std::memcmp(xn->key_p, kp, len);
        bool not_less;
        if (c != 0) {
            not_less = c >= 0;
        } else {
            std::int64_t d = static_cast<std::int64_t>(nn - kn);
            if (d > 0x7fffffff)
                not_less = true;
            else if (d < -0x80000000LL)
                not_less = false;
            else
                not_less = static_cast<std::int32_t>(d) >= 0;
        }
        if (not_less) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    } while (x != nullptr);

    if (hdr == y) return reinterpret_cast<StrMapNode*>(y);
    StrMapNode* yn = reinterpret_cast<StrMapNode*>(y);
    std::uint64_t nn = yn->key_n;
    std::uint64_t len = kn <= nn ? kn : nn;
    int c = 0;
    if (len != 0) c = std::memcmp(kp, yn->key_p, len);
    if (c == 0) {
        std::int64_t d = static_cast<std::int64_t>(kn - nn);
        if (d > 0x7fffffff) return yn;
        if (d < -0x80000000LL) return reinterpret_cast<StrMapNode*>(hdr);
        c = static_cast<std::int32_t>(d);
    }
    return c >= 0 ? yn : reinterpret_cast<StrMapNode*>(hdr);
}

// 0x1406c3030: looks the key up in the map at model+0x30 and forwards the
// mapped value to 0x1406bdb00; 0 when absent.  Not re-entrant.
std::uint64_t DispatchByKey(DialogModel** holder, const KeyView* key, void* a3, void* a4) {
    DialogModel* m = *holder;
    if (m->busy != 0) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            // "dialog model is not reentrant"
            sub_140aa5ba0(e, GB_GP(const char, 0x140c9b0d5));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    m->busy = 1;
    {
        BusyGuard g{m};
        sub_1406b7390(m);
        g.m = nullptr;
    }
    StrMapNode* n = FindByKey(reinterpret_cast<StrMap*>(reinterpret_cast<std::uint8_t*>(m) + 0x30),
                              key->p, key->n);
    if (reinterpret_cast<std::uint8_t*>(n) == reinterpret_cast<std::uint8_t*>(m) + 0x38) {
        m->busy = 0;
        return 0;
    }
    void* v = n->value;
    m->busy = 0;
    return sub_1406bdb00(holder, v, a3, a4);
}

}  // namespace gt::dialogs

GB_HOOK(0x1406c2580, gt::dialogs::EraseNode190)
GB_HOOK(0x1406c2670, gt::dialogs::EraseNode90)
GB_HOOK(0x1406c2930, gt::dialogs::ResetDialogModel)
GB_HOOK(0x1406c2f30, gt::dialogs::FindByKey)
GB_HOOK(0x1406c3030, gt::dialogs::DispatchByKey)
