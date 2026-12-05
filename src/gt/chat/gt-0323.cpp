// Batch gt-0323 (work/batches.json index 322): 0x1404e2fc0 .. 0x1404e3df7.
//
// Four std::function invokers of lambdas that capture a weak_ptr to a
// friends/chat owner object plus three 64-bit values (key, id, extra):
// each locks the weak_ptr, looks the key up in a std::map<u64, ...> of the
// owner, and forwards to an owner method; the third and fourth build the
// local "friends"/"after" query object passed to 0x1404dc8d0.  Exceptions
// thrown by the forwarded calls are caught (const std::exception& -> what(),
// catch(...) -> fixed string 0x140c6c220) and reported through 0x1404d8ec0.
// The fifth function is the _M_dispose of a shared_ptr whose 0xb8-byte
// payload holds a map<u64, node(0x80)>, two boost weak counts and two
// std shared counts.
//
// Translated from out/cache/text.dis; landing pads and catch clauses follow
// the original LSDA (type table entry 1 -> std::exception typeinfo
// 0x140ba6cc0, entry 2 -> catch-all), decoded with
// gb-analysis-scratch/b322/lsda2.py.
#include <cstddef>
#include <cstdint>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_322_types.hpp"

// catch (const std::exception&): linkonce replica of
// __cxxabiv1::__class_type_info's vtable (slots point at the ORIGINAL
// members), same as src/gt/testharness/gt-0239.cpp; libsupc++ compares
// type_info by name, so the handler matches the original typeinfo.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

using gt::chat::b322::FriendsQuery;
using gt::chat::b322::RawString;
using gt::chat::b322::WeakCapture;

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, alloc)
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                  // _M_release_last_use_cold

// original code
void sub_1404dcb70(void* owner, std::uint64_t key, std::uint64_t id, void* arg);
std::uint8_t sub_1404dc8d0(void* owner, void* entry, FriendsQuery* q);
void sub_1404c1210(void* p);                                     // dtor of FriendsQuery+0x48 part
void sub_1404d8ec0(void* owner, const char* msg);                // report error text
void sub_140088ca0(void* p, void* state);
void* sub_140008d50();                                           // App singleton
void sub_1406796c0(void* p, std::uint64_t key, std::uint64_t id, std::uint64_t extra);
void sub_140679a50(void* p, std::uint64_t key, std::uint64_t id, std::uint64_t extra);
std::uint8_t* sub_14067e9c0(void* map, std::uint64_t k0, std::uint64_t k1);  // map find
void sub_140672250(void* owner, std::uint64_t key);
void sub_1404dd0c0(void* node);                                  // _Rb_tree::_M_erase
void sub_140006e40(void* p);
}

namespace gt::chat {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + off);
}

// weak_ptr::lock() on the control block (use count at +8); false when the
// use count was already zero.
inline bool LockWeak(u8* ctrl) {
    i32* uc = &F<i32>(ctrl, 8);
    i32 cur = *reinterpret_cast<volatile i32*>(uc);
    for (;;) {
        if (cur == 0) return false;
        if (__atomic_compare_exchange_n(uc, &cur, cur + 1, false, __ATOMIC_ACQ_REL,
                                        __ATOMIC_RELAXED))
            break;
    }
    if (cur == 0x7fffffff) __builtin_trap();
    return true;
}

// _Sp_counted_base::_M_release (combined use/weak count fast path).
inline void ReleaseShared(u8* ctrl) {
    if (F<u64>(ctrl, 8) == 0x100000001ull) {
        F<u64>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<i32>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::map<u64, ...>::lower_bound on a header at `header` (root at +8,
// node key at +0x20); returns the node or nullptr when absent.
inline u8* FindNode(u8* header, u64 key) {
    u8* x = F<u8*>(header, 8);
    if (x == nullptr) return nullptr;
    u8* y = header;
    do {
        if (F<u64>(x, 0x20) < key) {
            x = F<u8*>(x, 0x18);
        } else {
            y = x;
            x = F<u8*>(x, 0x10);
        }
    } while (x != nullptr);
    if (y == header || key < F<u64>(y, 0x20)) return nullptr;
    return y;
}

// Unwinding out of the shared_ptr-holding call in 0x1404e2fc0.
struct SharedGuard {
    u8* ctrl;
    ~SharedGuard() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

// Unwinding out of the two tag-string constructors.
struct TagCtorGuard {
    FriendsQuery* q;
    int stage;  // 0: building "friends", 1: building "after", 2: done
    ~TagCtorGuard() {
        if (stage < 2) {
            if (stage == 1) sub_140acf650(&q->tag_a8);
            sub_140acf650(&q->str_88);
            sub_140acf650(&q->str_60);
            sub_140acf650(&q->str_28);
        }
    }
};

// Unwinding out of 0x1404dc8d0 (before the catch handlers run).
struct QueryGuard {
    FriendsQuery* q;
    bool armed;
    ~QueryGuard() {
        if (armed) {
            sub_1404c1210(&q->value_48);
            sub_140acf650(&q->str_28);
        }
    }
};

// Builds the query (first part, tag strings, second part) exactly as the
// original stack initialisation of 0x1404e30a0 / 0x1404e37a0.
inline void BuildQuery(FriendsQuery* q) {
    q->str_28.p = q->str_28.buf;
    q->str_60.p = q->str_60.buf;
    q->value_20 = 0;
    q->str_28.buf[0] = 0;
    q->str_28.n = 0;
    q->value_48 = 0;
    q->value_50 = 0;
    q->value_58 = 0;
    q->str_60.buf[0] = 0;
    q->str_60.n = 0;
    q->value_80 = 0;
    q->str_88.p = q->str_88.buf;
    q->str_88.buf[0] = 0;
    q->str_88.n = 0;
    for (int i = 0; i < 32; ++i) q->zero_00[i] = 0;

    char alloc;
    {
        TagCtorGuard g{q, 0};
        sub_140075c40(&q->tag_a8, GB_GP(const char, 0x140c6bfcc), &alloc);  // "friends"
        g.stage = 1;
        sub_140075c40(&q->tag_c8, GB_GP(const char, 0x140c6bfd4), &alloc);  // "after"
        g.stage = 2;
    }

    q->flag_100 = 0;
    q->flag_fc = 1;
    q->flag_fd = 1;
    q->flag_1a4 = 0;
    q->value_e8 = 0;
    q->value_f0 = GB_G(u64, 0x140c6c748);
    q->value_f8 = -1;
    q->value_158 = 0;
    q->value_1a0 = 0;
    q->value_1a8 = 0;
    for (int i = 0; i < 0x50; ++i) q->zero_108[i] = 0;
    for (int i = 0; i < 0x40; ++i) q->zero_160[i] = 0;
}

inline void DisposeQueryInline(FriendsQuery* q) {
    DisposeInline(&q->tag_c8);
    DisposeInline(&q->tag_a8);
    DisposeInline(&q->str_88);
    DisposeInline(&q->str_60);
    DisposeInline(&q->str_28);
}

// Common predicate of 0x1404e30a0 / 0x1404e37a0: owner+0x90 enabled, the
// captured id equals owner+0x88, entry flags +0x70/+0x71 set and
// 0x1404dc8d0 accepts the entry (result then is query byte +0xfd).
inline u8 EvaluateQuery(u8* owner, u8* node, u64 id, FriendsQuery* q) {
    u8 ok = F<u8>(owner, 0x90);
    QueryGuard qg{q, true};
    if (ok != 0) {
        ok = 0;
        if (id == F<u64>(owner, 0x88)) {
            ok = F<u8>(node, 0x70);
            if (ok != 0) {
                ok = F<u8>(node, 0x71);
                if (ok != 0) {
                    u8 r = sub_1404dc8d0(owner, node + 0x28, q);
                    ok = q->flag_fd;
                    if (r == 0) ok = r;
                }
            }
        }
    }
    qg.armed = false;
    return ok;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1404e2fc0: lock the captured weak_ptr and forward (key, id, arg) to
// 0x1404dcb70 on the owner.
void sub_1404e2fc0(WeakCapture** fn, void* arg) {
    WeakCapture* c = *fn;
    u8* ctrl = c->ctrl;
    if (ctrl == nullptr || !LockWeak(ctrl)) return;
    if (F<i32>(ctrl, 8) != 0 && c->obj != nullptr) {
        SharedGuard g{ctrl};
        sub_1404dcb70(c->obj, c->v10, c->v18, arg);
        g.ctrl = nullptr;
    }
    ReleaseShared(ctrl);
}

// ---------------------------------------------------------------------------
// 0x1404e30a0: entry lookup in owner map +0x60; when the friends query
// passes, advance the state block of `arg` (+0x90/+0xa0/+0xd0) and, when the
// App table entry (App+0x9b8, stride 40) matches the entry id at +0x78,
// call 0x1406796c0 on *owner.
void sub_1404e30a0(WeakCapture** fn, u8* arg) {
    WeakCapture* c = *fn;
    u8* ctrl = c->ctrl;
    if (ctrl == nullptr || !LockWeak(ctrl)) return;
    if (F<i32>(ctrl, 8) != 0) {
        u8* owner = static_cast<u8*>(c->obj);
        if (owner != nullptr) {
            u8* node = FindNode(owner + 0x60, c->v10);
            if (node != nullptr && arg != nullptr) {
                u64 id = c->v18;
                FriendsQuery q;
                BuildQuery(&q);
                try {
                    u8 ok = EvaluateQuery(owner, node, id, &q);
                    DisposeQueryInline(&q);
                    if (ok != 0) {
                        u32 st = F<u32>(arg, 0x90);
                        bool in_range = true;
                        if (st == 0) {
                            void* p = F<void*>(arg, 0xd0);
                            F<u32>(arg, 0x90) = 5;
                            F<u32>(arg, 0xa0) = 0;
                            if (p != nullptr) {
                                sub_140088ca0(F<void*>(p, 8), arg + 0x90);
                                st = F<u32>(arg, 0xa0);
                                in_range = st <= 0xb;
                            }
                        } else {
                            st = F<u32>(arg, 0xa0);
                            in_range = st <= 0xb;
                        }
                        if (in_range) {
                            u8* tbl = F<u8*>(sub_140008d50(), 0x9b8);
                            u8* e = tbl + static_cast<u64>(st) * 40;
                            if (e[0] != 0 && F<u64>(e, 0x18) == F<u64>(node, 0x78))
                                sub_1406796c0(F<void*>(owner, 0), c->v10, c->v18, c->v20);
                        }
                    }
                } catch (const std::exception& e) {
                    sub_1404d8ec0(owner, e.what());
                } catch (...) {
                    sub_1404d8ec0(owner, GB_GP(const char, 0x140c6c220));
                }
            }
        }
    }
    ReleaseShared(ctrl);
}

// ---------------------------------------------------------------------------
// 0x1404e35e0: owner holder **c->obj; entry lookup in map +0x80 whose
// +0x30 equals the captured extra; second lookup (0x14067e9c0 on +0xa8 with
// the entry's +0x80/+0x88) must carry the captured id at +0x40; then
// 0x140672250(owner, key).
void sub_1404e35e0(WeakCapture** fn) {
    WeakCapture* c = *fn;
    u8* ctrl = c->ctrl;
    if (ctrl == nullptr || !LockWeak(ctrl)) return;
    if (F<i32>(ctrl, 8) != 0) {
        void** holder = static_cast<void**>(c->obj);
        if (holder != nullptr) {
            u8* owner = static_cast<u8*>(*static_cast<void**>(*holder));
            u8* node = FindNode(owner + 0x80, c->v10);
            if (node != nullptr && c->v20 == F<u64>(node, 0x30)) {
                u64 id = c->v18;
                u64 key = c->v10;
                u8* it = sub_14067e9c0(owner + 0xa8, F<u64>(node, 0x80), F<u64>(node, 0x88));
                if (it != owner + 0xb0 && id == F<u64>(it, 0x40)) {
                    try {
                        sub_140672250(owner, key);
                    } catch (const std::exception& e) {
                        sub_1404d8ec0(holder, e.what());
                    } catch (...) {
                        sub_1404d8ec0(holder, GB_GP(const char, 0x140c6c220));
                    }
                }
            }
        }
    }
    ReleaseShared(ctrl);
}

// ---------------------------------------------------------------------------
// 0x1404e37a0: like 0x1404e30a0 without the state block; a passing query
// calls 0x140679a50 on *owner.
void sub_1404e37a0(WeakCapture** fn) {
    WeakCapture* c = *fn;
    u8* ctrl = c->ctrl;
    if (ctrl == nullptr || !LockWeak(ctrl)) return;
    if (F<i32>(ctrl, 8) != 0) {
        u8* owner = static_cast<u8*>(c->obj);
        if (owner != nullptr) {
            u8* node = FindNode(owner + 0x60, c->v10);
            if (node != nullptr) {
                u64 id = c->v18;
                FriendsQuery q;
                BuildQuery(&q);
                try {
                    u8 ok = EvaluateQuery(owner, node, id, &q);
                    DisposeQueryInline(&q);
                    if (ok != 0) sub_140679a50(F<void*>(owner, 0), c->v10, c->v18, c->v20);
                } catch (const std::exception& e) {
                    sub_1404d8ec0(owner, e.what());
                } catch (...) {
                    sub_1404d8ec0(owner, GB_GP(const char, 0x140c6c220));
                }
            }
        }
    }
    ReleaseShared(ctrl);
}

// ---------------------------------------------------------------------------
// 0x1404e3c70: _Sp_counted_ptr<T*>::_M_dispose - delete the 0xb8-byte
// payload at this+0x10.
void sub_1404e3c70(u8* self) {
    u8* obj = F<u8*>(self, 0x10);
    if (obj == nullptr) return;

    DisposeInline(reinterpret_cast<RawString*>(obj + 0x98));

    // std::map<..> at +0x60: _M_erase from the root, node size 0x80 with a
    // std::string at +0x28.
    u8* x = F<u8*>(obj, 0x68);
    while (x != nullptr) {
        u8* n = x;
        sub_1404dd0c0(F<void*>(x, 0x18));
        x = F<u8*>(x, 0x10);
        DisposeInline(reinterpret_cast<RawString*>(n + 0x28));
        sub_140af1ff0(n, 0x80);
    }

    // boost weak counts (weak_count at +0xc; destroy() devirtualized
    // against the default 0x1400014a0).
    sub_140006e40(obj + 0x48);
    u8* w = F<u8*>(obj, 0x50);
    if (w != nullptr && __atomic_sub_fetch(&F<i32>(w, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        auto destroy = GB_VCALL(void(void*), w, 0x18);
        if (reinterpret_cast<char*>(destroy) == GB_GP(char, 0x1400014a0))
            GB_VCALL(void(void*), w, 0x8)(w);
        else
            destroy(w);
    }
    sub_140006e40(obj + 0x38);
    w = F<u8*>(obj, 0x40);
    if (w != nullptr && __atomic_sub_fetch(&F<i32>(w, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        auto destroy = GB_VCALL(void(void*), w, 0x18);
        if (reinterpret_cast<char*>(destroy) == GB_GP(char, 0x1400014a0))
            GB_VCALL(void(void*), w, 0x8)(w);
        else
            destroy(w);
    }

    u8* sc = F<u8*>(obj, 0x18);
    if (sc != nullptr) sub_1400057b0(sc);

    u8* ctrl = F<u8*>(obj, 0x8);
    if (ctrl != nullptr) ReleaseShared(ctrl);

    sub_140af1ff0(obj, 0xb8);
}

}  // namespace gt::chat

GB_HOOK(0x1404e2fc0, gt::chat::sub_1404e2fc0)
GB_HOOK(0x1404e30a0, gt::chat::sub_1404e30a0)
GB_HOOK(0x1404e35e0, gt::chat::sub_1404e35e0)
GB_HOOK(0x1404e37a0, gt::chat::sub_1404e37a0)
GB_HOOK(0x1404e3c70, gt::chat::sub_1404e3c70)
