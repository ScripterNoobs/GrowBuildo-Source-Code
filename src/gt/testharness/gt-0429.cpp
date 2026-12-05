// Batch gt-0429 (work/batches.json index 428), test-harness part:
//
//   0x1406e8100: removes every entry registered under a key (no owner id;
//     the keyed sibling of 0x1406e71c0 in gt-0428) from the harness'
//     registries: tracked item (+0xf8), sub-registries +0xd8 / +0xe8,
//     rb-tree +0x108 (two passes: key match, then dangling-parent check),
//     single-slot holder +0x118, rb-tree +0x128, single-slot holder +0x138,
//     the costume model (+0x198, "costume model is not reentrant"),
//     sub-registries +0x158 / +0x148 / +0x188, the font model (+0x168,
//     "font model is not reentrant"), sub-registry +0x178 and finally the
//     std::map<std::string, ..> at +0x1c8 (erase by key).
//
// Translated from out/cache/text.dis 0x1406e8100..0x1406e8fb6 (Hex-Rays had
// 16 warnings and a bogus double return; the function returns nothing).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_427_types.hpp"

using gt::testharness::b427::KeyView;
using gt::testharness::b427::PtrPair;
using gt::testharness::b427::RawStr;

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(void* str);                                    // std::string::_M_dispose
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error

// shared_ptr / weak_ptr control block helpers
void sub_1400057b0(void* ctrl);                                   // _M_release (shared)
void sub_140077ce0(void* ctrl);                                   // _M_release_last_use
void sub_14008c2e0(void* ctrl);                                   // _M_weak_release

// game code
void sub_140158c50(void* str, const char* p, std::uint64_t n);    // std::string(p, n)
void sub_1406975a0(void* item);
void sub_14067c9e0(void* reg, void* key);
void sub_1406c3e00(void* reg, void* key);
void sub_1406aa640(void* reg, void* key);
void sub_1406a2bb0(void* reg, void* key);
void sub_14065f3b0(void* reg, void* key);
void sub_14064e080(void* reg, void* key);
void sub_1406aa320(void* owner, void* key, std::uint64_t handle);
void sub_1406474b0(void* owner, void* key, std::uint64_t handle);
void* sub_140478300(void* map, const char* p, std::uint64_t n);   // std::map<string,..>::find
}

namespace gt::testharness {

namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// Landing pad of the whole function: _M_dispose of the local string.
struct StrGuard429 {
    RawStr* s;
    bool armed;
    ~StrGuard429() {
        if (armed) sub_140acf650(s);
    }
};

struct ExcGuard429 {
    void* e;
    ~ExcGuard429() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError429(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard429 g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Inlined ~std::string (buffer freed with capacity + 1).
inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void DisposeStrAt(char* s) {
    char* p = F<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}

// len == key.len && (len == 0 || memcmp(data, key.p, len) == 0)
inline bool KeyEq(std::uint64_t len, const char* data, const RawStr* key) {
    if (len != key->n) return false;
    return len == 0 || std::memcmp(data, key->p, len) == 0;
}

// Inlined destructor + delete of the 0x7d0-byte costume entry (same code as
// in 0x1406e71c0): handle releases each wrapped in catch(...).
inline void DestroyCostumeEntry(char* e) {
    if (F<std::uint64_t>(e, 0x690) != 0) {
        try {
            sub_1406aa320(F<void*>(e, 0x8), e + 0x10, F<std::uint64_t>(e, 0x690));
        } catch (...) {
        }
    }
    if (F<std::uint64_t>(e, 0x6e0) != 0) {
        try {
            sub_1406aa320(F<void*>(e, 0x8), e + 0x10, F<std::uint64_t>(e, 0x6e0));
        } catch (...) {
        }
    }
    if (F<std::uint64_t>(e, 0x730) != 0) {
        try {
            sub_1406aa320(F<void*>(e, 0x8), e + 0x10, F<std::uint64_t>(e, 0x730));
        } catch (...) {
        }
    }
    if (F<std::uint64_t>(e, 0x780) != 0) {
        try {
            sub_1406aa320(F<void*>(e, 0x8), e + 0x10, F<std::uint64_t>(e, 0x780));
        } catch (...) {
        }
    }
    if (F<std::uint64_t>(e, 0x38) != 0) {
        try {
            sub_1406474b0(F<void*>(e, 0x0), e + 0x10, F<std::uint64_t>(e, 0x38));
        } catch (...) {
        }
    }
    // 4 hash containers (stride 0x50) at +0x690 .. +0x7d0, last first.
    char* const stop = e + 0x640;
    char* slot = e + 0x780;
    do {
        char* n = F<char*>(slot, 0x28);
        while (n != nullptr) {
            char* next = F<char*>(n, 0);
            sub_140af1ff0(n, 0x20);
            n = next;
        }
        char* buckets = F<char*>(slot, 0x18);
        if (buckets != slot + 0x48) sub_140af1ff0(buckets, F<std::uint64_t>(slot, 0x20) * 8);
        slot -= 0x50;
    } while (slot != stop);
    // 16 string pairs (stride 0x60) at +0x90 .. +0x690, last first.
    char* pr = e + 0x630;
    do {
        DisposeStrAt(pr + 0x20);
        DisposeStrAt(pr);
        pr -= 0x60;
    } while (pr != e + 0x30);
    char* tb = F<char*>(e, 0x78);
    if (tb != nullptr) sub_140af1ff0(tb, static_cast<std::uint64_t>(F<char*>(e, 0x88) - tb));
    char* vend = F<char*>(e, 0x68);
    char* vb = F<char*>(e, 0x60);
    if (vend != vb) {
        do {
            DisposeStrAt(vb + 0x18);
            vb += 0x38;
        } while (vend != vb);
        vb = F<char*>(e, 0x60);
    }
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(e, 0x70) - vb));
    DisposeStrAt(e + 0x10);
    sub_140af1ff0(e, 0x7d0);
}

// Erase loop over a std::map with nodes {string at +0x28, shared control at
// +0x58} (node size 0x60).  Returns true when a node was erased.
inline bool EraseFontTree(char* hdr, char* first, std::uint64_t* count, const RawStr* key) {
    bool erased = false;
    char* node = first;
    while (node != hdr) {
        if (KeyEq(F<std::uint64_t>(node, 0x30), F<const char*>(node, 0x28), key)) {
            char* next = static_cast<char*>(sub_140aec260(node));
            char* x = static_cast<char*>(sub_140aec890(node, hdr));
            if (void* c = F<void*>(x, 0x58)) sub_1400057b0(c);
            DisposeStrAt(x + 0x28);
            node = next;
            erased = true;
            sub_140af1ff0(x, 0x60);
            --*count;
            continue;
        }
        node = static_cast<char*>(sub_140aec260(node));
    }
    return erased;
}

}  // namespace

// 0x1406e8100: unregister everything registered under key.
void UnregisterKey(char** self, const KeyView* key) {
    const char* const data = key->data;
    const std::uint64_t len = key->len;
    void** const item_holder = F<void**>(*self, 0xf8);
    RawStr s;
    sub_140158c50(&s, data, len);
    StrGuard429 g{&s, true};

    // --- tracked single item (+0xf8) ---
    {
        char* m = static_cast<char*>(*item_holder);
        if (KeyEq(F<std::uint64_t>(m, 0x118), F<const char*>(m, 0x110), &s)) {
            sub_1406975a0(m);
            char* sp = F<char*>(m, 0x110);
            F<std::uint64_t>(m, 0xf0) = 0;
            F<std::uint64_t>(m, 0xf8) = 0;
            *sp = 0;
            F<std::uint64_t>(m, 0x118) = 0;
            F<std::uint8_t>(m, 0xdb) = 0;
        }
    }
    g.armed = false;
    DisposeStr(&s);

    // --- sub-registry +0xd8 (optional) ---
    if (void* t = F<void*>(*self, 0xd8)) {
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_14067c9e0(t, &s);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- sub-registry +0xe8 ---
    {
        void* t = F<void*>(*self, 0xe8);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_1406c3e00(t, &s);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- rb-tree +0x108 (node 0x150: id key +0x20, string +0x40,
    //     parent id +0x78, string +0xf0) ---
    {
        char** holder = F<char**>(*self, 0x108);
        sub_140158c50(&s, data, len);
        g.armed = true;
        char* tree = *holder;
        char* hdr = tree + 0x8;
        char* node = F<char*>(tree, 0x18);
        if (node != hdr) {
            // pass 1: erase the nodes registered under key
            while (node != hdr) {
                if (KeyEq(F<std::uint64_t>(node, 0x48), F<const char*>(node, 0x40), &s)) {
                    char* next = static_cast<char*>(sub_140aec260(node));
                    char* x = static_cast<char*>(sub_140aec890(node, hdr));
                    DisposeStrAt(x + 0xf0);
                    DisposeStrAt(x + 0x40);
                    node = next;
                    sub_140af1ff0(x, 0x150);
                    F<std::uint64_t>(tree, 0x28) -= 1;
                    continue;
                }
                node = static_cast<char*>(sub_140aec260(node));
            }
            // pass 2: erase nodes whose parent id (+0x78) is no longer present
            tree = *holder;
            hdr = tree + 0x8;
            node = F<char*>(tree, 0x18);
            while (node != hdr) {
                std::uint64_t pid = F<std::uint64_t>(node, 0x78);
                if (pid != 0) {
                    char* x = F<char*>(tree, 0x10);
                    bool found = false;
                    if (x != nullptr) {
                        char* lb = hdr;
                        do {
                            if (F<std::uint64_t>(x, 0x20) < pid) {
                                x = F<char*>(x, 0x18);
                            } else {
                                lb = x;
                                x = F<char*>(x, 0x10);
                            }
                        } while (x != nullptr);
                        found = (hdr != lb) && !(pid < F<std::uint64_t>(lb, 0x20));
                    }
                    if (!found) {
                        char* next = static_cast<char*>(sub_140aec260(node));
                        char* e = static_cast<char*>(sub_140aec890(node, hdr));
                        sub_140acf650(e + 0xf0);
                        sub_140acf650(e + 0x40);
                        sub_140af1ff0(e, 0x150);
                        node = next;
                        F<std::uint64_t>(tree, 0x28) -= 1;
                        continue;
                    }
                }
                node = static_cast<char*>(sub_140aec260(node));
            }
        }
        g.armed = false;
        DisposeStr(&s);
    }

    // --- single-slot holder +0x118 (node 0x148 bytes) ---
    {
        void** t = F<void**>(*self, 0x118);
        sub_140158c50(&s, data, len);
        g.armed = true;
        void** slot = static_cast<void**>(*t);
        char* n = static_cast<char*>(*slot);
        if (n != nullptr && KeyEq(F<std::uint64_t>(n, 0x28), F<const char*>(n, 0x20), &s)) {
            *slot = nullptr;
            sub_140acf650(n + 0xb8);
            sub_140acf650(n + 0x40);
            sub_140acf650(n + 0x20);
            sub_140af1ff0(n, 0x148);
        }
        g.armed = false;
        DisposeStr(&s);
    }

    // --- rb-tree +0x128 (node 0x98 bytes: string +0x40) ---
    {
        char** t = F<char**>(*self, 0x128);
        sub_140158c50(&s, data, len);
        g.armed = true;
        char* tree = *t;
        char* hdr = tree + 0x8;
        char* node = F<char*>(tree, 0x18);
        while (node != hdr) {
            if (KeyEq(F<std::uint64_t>(node, 0x48), F<const char*>(node, 0x40), &s)) {
                char* next = static_cast<char*>(sub_140aec260(node));
                char* x = static_cast<char*>(sub_140aec890(node, hdr));
                DisposeStrAt(x + 0x40);
                sub_140af1ff0(x, 0x98);
                F<std::uint64_t>(tree, 0x28) -= 1;
                tree = *t;
                hdr = tree + 0x8;
                node = next;
                continue;
            }
            node = static_cast<char*>(sub_140aec260(node));
        }
        g.armed = false;
        DisposeStr(&s);
    }

    // --- single-slot holder +0x138 (node 0xe8 bytes) ---
    {
        void** t = F<void**>(*self, 0x138);
        sub_140158c50(&s, data, len);
        g.armed = true;
        void** slot = static_cast<void**>(*t);
        char* n = static_cast<char*>(*slot);
        if (n != nullptr && KeyEq(F<std::uint64_t>(n, 0x20), F<const char*>(n, 0x18), &s)) {
            *slot = nullptr;
            sub_140acf650(n + 0x18);
            sub_140af1ff0(n, 0xe8);
        }
        g.armed = false;
        DisposeStr(&s);
    }

    // --- costume model +0x198 ---
    {
        char** t = F<char**>(*self, 0x198);
        sub_140158c50(&s, data, len);
        g.armed = true;
        char* model = *t;
        if (F<std::uint8_t>(model, 0x60) != 0)
            ThrowLogicError429(GB_GP(const char, 0x140c9d058));  // "costume model is not reentrant"
        char* hdr = model + 0x28;
        char* node = F<char*>(model, 0x38);
        F<std::uint8_t>(model, 0x60) = 1;
        while (node != hdr) {
            char* ent = F<char*>(node, 0x28);
            if (KeyEq(F<std::uint64_t>(ent, 0x18), F<const char*>(ent, 0x10), &s)) {
                char* next = static_cast<char*>(sub_140aec260(node));
                char* x = static_cast<char*>(sub_140aec890(node, hdr));
                if (char* c = F<char*>(x, 0x28)) DestroyCostumeEntry(c);
                sub_140af1ff0(x, 0x30);
                F<std::uint64_t>(model, 0x48) -= 1;
                node = next;
                continue;
            }
            node = static_cast<char*>(sub_140aec260(node));
        }
        F<std::uint8_t>(model, 0x60) = 0;
        g.armed = false;
        DisposeStr(&s);
    }

    // --- sub-registries +0x158, +0x148, +0x188 ---
    {
        void* t = F<void*>(*self, 0x158);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_1406aa640(t, &s);
        g.armed = false;
        DisposeStr(&s);
    }
    {
        void* t = F<void*>(*self, 0x148);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_1406a2bb0(t, &s);
        g.armed = false;
        DisposeStr(&s);
    }
    {
        void* t = F<void*>(*self, 0x188);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_14065f3b0(t, &s);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- font model +0x168 ---
    {
        char** t = F<char**>(*self, 0x168);
        sub_140158c50(&s, data, len);
        g.armed = true;
        char* fm = *t;
        if (F<std::uint8_t>(fm, 0xf8) != 0)
            ThrowLogicError429(GB_GP(const char, 0x140c9d077));  // "font model is not reentrant"
        F<std::uint8_t>(fm, 0xf8) = 1;
        bool changed = false;

        // vector<weak_ptr<..>> at +0xd0/+0xd8: drop expired entries, mark matches.
        PtrPair* it = F<PtrPair*>(fm, 0xd0);
        while (it != F<PtrPair*>(fm, 0xd8)) {
            char* c = static_cast<char*>(it->ctrl);
            bool erase = true;
            if (c != nullptr) {
                // weak_ptr::lock()
                std::int32_t* use = &F<std::int32_t>(c, 8);
                std::int32_t cur = __atomic_load_n(use, __ATOMIC_RELAXED);
                for (;;) {
                    if (cur == 0) {
                        c = nullptr;
                        break;
                    }
                    if (__atomic_compare_exchange_n(use, &cur, cur + 1, false, __ATOMIC_SEQ_CST,
                                                    __ATOMIC_SEQ_CST))
                        break;
                }
                if (c != nullptr) {
                    if (cur == 0x7fffffff) __builtin_trap();  // ud2
                    if (*reinterpret_cast<volatile std::int32_t*>(use) != 0) {
                        char* p = static_cast<char*>(it->ptr);
                        if (p != nullptr) {
                            erase = false;
                            if (KeyEq(F<std::uint64_t>(p, 0x28), F<const char*>(p, 0x20), &s) &&
                                F<std::uint8_t>(p, 0xb0) == 0) {
                                F<std::uint8_t>(p, 0xb0) = 1;
                                changed = true;
                            }
                            ++it;
                            // shared_ptr release of the locked reference
                            if (*reinterpret_cast<volatile std::uint64_t*>(use) == 0x100000001ull) {
                                F<std::uint64_t>(c, 8) = 0;
                                GB_VCALL(void(void*), c, 0x10)(c);
                                GB_VCALL(void(void*), c, 0x18)(c);
                            } else if (__atomic_sub_fetch(use, 1, __ATOMIC_SEQ_CST) == 0) {
                                sub_140077ce0(c);
                            }
                        }
                    }
                }
            }
            if (erase) {
                // vector::erase(it): move the tail down one slot.
                PtrPair* end = F<PtrPair*>(fm, 0xd8);
                PtrPair* q = it + 1;
                if (q != end) {
                    do {
                        void* a = q->ptr;
                        void* b = q->ctrl;
                        char* old = static_cast<char*>(q[-1].ctrl);
                        q->ptr = nullptr;
                        q->ctrl = nullptr;
                        q[-1].ptr = a;
                        q[-1].ctrl = b;
                        if (old != nullptr &&
                            __atomic_sub_fetch(&F<std::int32_t>(old, 0xc), 1, __ATOMIC_SEQ_CST) == 0)
                            GB_VCALL(void(void*), old, 0x18)(old);
                        ++q;
                    } while (q != end);
                    q = F<PtrPair*>(fm, 0xd8);
                }
                void* lc = q[-1].ctrl;
                F<PtrPair*>(fm, 0xd8) = q - 1;
                if (lc != nullptr) sub_14008c2e0(lc);
                if (c != nullptr) sub_1400057b0(c);
            }
        }

        if (EraseFontTree(fm + 0xa8, F<char*>(fm, 0xb8), &F<std::uint64_t>(fm, 0xc8), &s))
            changed = true;
        if (EraseFontTree(fm + 0x78, F<char*>(fm, 0x88), &F<std::uint64_t>(fm, 0x98), &s))
            changed = true;

        if (changed) {
            std::uint64_t gen = F<std::uint64_t>(fm, 0xf0);
            if (gen != ~std::uint64_t{0}) F<std::uint64_t>(fm, 0xf0) = gen + 1;
        }
        F<std::uint8_t>(fm, 0xf8) = 0;
        g.armed = false;
        DisposeStr(&s);
    }

    // --- sub-registry +0x178 ---
    {
        void* t = F<void*>(*self, 0x178);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_14064e080(t, &s);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- std::map<std::string, ..> at +0x1c8 (node 0x40): erase(key) ---
    char* R = *self;
    sub_140158c50(&s, data, len);
    g.armed = true;
    void* found = sub_140478300(R + 0x1c8, s.p, s.n);
    if (found != R + 0x1d0) {
        char* x = static_cast<char*>(sub_140aec890(found, R + 0x1d0));
        sub_140acf650(x + 0x20);
        sub_140af1ff0(x, 0x40);
        F<std::uint64_t>(R, 0x1f0) -= 1;
    }
    g.armed = false;
    DisposeStr(&s);
}

}  // namespace gt::testharness

GB_HOOK(0x1406e8100, gt::testharness::UnregisterKey)
