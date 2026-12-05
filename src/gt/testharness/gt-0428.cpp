// Batch gt-0428 (work/batches.json index 427): 0x1406e7100 .. 0x1406e80fd
// (subsystem: test/verification harness).
//
// Translated from the original disassembly (out/cache/text.dis,
// rebuild-asm/text/chunks/1406dceb0.asm from line 8302) with the ida-full
// Hex-Rays output as a guide.  0x1406e71c0 had 34 Hex-Rays warnings (bogus
// double return, merged landing pads); it was translated from the assembly.
//
//   0x1406e7100 / 0x1406e7140 / 0x1406e7180: return a copy of a
//     std::shared_ptr stored at +0xe8 / +0x118 / +0x188 of the object that
//     the second argument points to (use count incremented with lock xadd,
//     ud2 on overflow from 0x7fffffff).
//   0x1406e71c0: removes every entry registered under (key, owner id) from
//     the harness' registries: a single tracked item (+0xf8), three
//     sub-registries called through their own functions (+0xd8, +0xe8,
//     +0x108), a single-slot holder (+0x118), an rb-tree (+0x128), a second
//     single-slot holder (+0x138), the costume model (+0x198, guarded by
//     "costume model is not reentrant"), three more sub-registries (+0x158,
//     +0x148, +0x188) and the font model (+0x168, guarded by
//     "font model is not reentrant").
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
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
[[noreturn]] void sub_140b71110();                                // throws "basic_string: construction from null is not valid"

// shared_ptr / weak_ptr control block helpers
void sub_1400057b0(void* ctrl);                                   // _M_release (shared)
void sub_140077ce0(void* ctrl);                                   // _M_release_last_use
void sub_14008c2e0(void* ctrl);                                   // _M_weak_release

// game code
void sub_140158c50(void* str, const char* p, std::uint64_t n);    // std::string(p, n)
void sub_140677940(void* reg, void* key, std::uint64_t id);
void sub_1406c3110(void* reg, void* key, std::uint64_t id);
void sub_1406d92b0(void* reg, void* key, std::uint64_t id);
void sub_1406aa4c0(void* reg, void* key, std::uint64_t id);
void sub_1406a2920(void* reg, void* key, std::uint64_t id);
void sub_14065f1b0(void* reg, void* key, std::uint64_t id);
void sub_1406975a0(void* item);
void sub_1406aa320(void* owner, void* key, std::uint64_t handle);
void sub_1406474b0(void* owner, void* key, std::uint64_t handle);
}

namespace gt::testharness {

namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// Copy a std::shared_ptr (pointer, control block) and add one use.
inline PtrPair* CopyShared(PtrPair* out, const char* src) {
    std::uint64_t lo = F<std::uint64_t>(const_cast<char*>(src), 0);
    void* ctrl = F<void*>(const_cast<char*>(src), 8);
    out->ptr = reinterpret_cast<void*>(lo);
    out->ctrl = ctrl;
    if (ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST);
        if (old == 0x7fffffff) __builtin_trap();  // ud2
    }
    return out;
}

// Landing pad shared by the whole function: _M_dispose of the local string.
struct StrGuard {
    RawStr* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Inlined std::string(p, n) (null check already done on entry).
inline void BuildStr(RawStr* s, const char* p, std::uint64_t n) {
    s->p = s->buf;
    std::uint64_t c = n;
    if (n > 0xf) {
        s->p = sub_140ad2550(s, &c, 0);
        s->cap = c;
        std::memcpy(s->p, p, n);
    } else if (n == 1) {
        s->buf[0] = *p;
    } else if (n != 0) {
        std::memcpy(s->buf, p, n);
    }
    s->p[c] = 0;
    s->n = c;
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

// Inlined destructor + delete of the 0x7d0-byte costume entry (same layout
// as in gt-0415): handles released through 0x1406aa320/0x1406474b0 with
// catch(...) around each call, then 4 hash containers, 16 string pairs,
// two vectors and the key string.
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
    char* const slot_end = e + 0x690;
    char* slot = e + 0x7d0;
    do {
        char* n = F<char*>(slot, -0x28);
        slot -= 0x50;
        while (n != nullptr) {
            char* next = F<char*>(n, 0);
            sub_140af1ff0(n, 0x20);
            n = next;
        }
        char* buckets = F<char*>(slot, 0x18);
        if (buckets != slot + 0x48) sub_140af1ff0(buckets, F<std::uint64_t>(slot, 0x20) * 8);
    } while (slot != slot_end);
    char* pr = e + 0x690;
    do {
        pr -= 0x60;
        DisposeStrAt(pr + 0x20);
        DisposeStrAt(pr);
    } while (pr != e + 0x90);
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

// Erase loop over a std::map<.., node with {string at +0x28, id at +0x48,
// shared control at +0x58}> (node size 0x60).  Returns true when a node
// was erased.
inline bool EraseFontTree(char* hdr, char* first, std::uint64_t* count, const RawStr* key,
                          std::uint64_t id) {
    bool erased = false;
    char* node = first;
    while (node != hdr) {
        if (KeyEq(F<std::uint64_t>(node, 0x30), F<const char*>(node, 0x28), key) &&
            id == F<std::uint64_t>(node, 0x48)) {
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

// 0x1406e7100: copy of the shared_ptr at (*holder)+0xe8.
PtrPair* GetShared_e8(PtrPair* out, char** holder) { return CopyShared(out, *holder + 0xe8); }
// 0x1406e7140: copy of the shared_ptr at (*holder)+0x118.
PtrPair* GetShared_118(PtrPair* out, char** holder) { return CopyShared(out, *holder + 0x118); }
// 0x1406e7180: copy of the shared_ptr at (*holder)+0x188.
PtrPair* GetShared_188(PtrPair* out, char** holder) { return CopyShared(out, *holder + 0x188); }

// 0x1406e71c0: unregister everything owned by (key, id).
void UnregisterOwner(char** self, const KeyView* key, std::uint64_t id) {
    char* const R0 = *self;
    void** const item_holder = F<void**>(R0, 0xf8);
    const char* const data = key->data;
    const std::uint64_t len = key->len;
    RawStr s;
    s.p = s.buf;
    if (data == nullptr && len != 0) sub_140b71110();
    StrGuard g{&s, true};

    // --- tracked single item (+0xf8) ---
    BuildStr(&s, data, len);
    {
        char* m = static_cast<char*>(*item_holder);
        if (KeyEq(F<std::uint64_t>(m, 0x118), F<const char*>(m, 0x110), &s) &&
            id == F<std::uint64_t>(m, 0xf8)) {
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
    char* R = *self;
    if (void* t = F<void*>(R, 0xd8)) {
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_140677940(t, &s, id);
        g.armed = false;
        DisposeStr(&s);
        R = *self;
    }

    // --- sub-registry +0xe8 ---
    {
        void* t = F<void*>(R, 0xe8);
        g.armed = true;
        BuildStr(&s, data, len);
        sub_1406c3110(t, &s, id);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- sub-registry +0x108 ---
    {
        void* t = F<void*>(*self, 0x108);
        g.armed = true;
        BuildStr(&s, data, len);
        sub_1406d92b0(t, &s, id);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- single-slot holder +0x118 (node 0x148 bytes) ---
    {
        void** t = F<void**>(*self, 0x118);
        g.armed = true;
        BuildStr(&s, data, len);
        void** slot = static_cast<void**>(*t);
        char* n = static_cast<char*>(*slot);
        if (n != nullptr && KeyEq(F<std::uint64_t>(n, 0x28), F<const char*>(n, 0x20), &s) &&
            id == F<std::uint64_t>(n, 0x8)) {
            *slot = nullptr;
            sub_140acf650(n + 0xb8);
            sub_140acf650(n + 0x40);
            sub_140acf650(n + 0x20);
            sub_140af1ff0(n, 0x148);
        }
        g.armed = false;
        DisposeStr(&s);
    }

    // --- rb-tree +0x128 (node 0x98 bytes: string +0x40, id +0x30) ---
    {
        char** t = F<char**>(*self, 0x128);
        sub_140158c50(&s, data, len);
        g.armed = true;
        char* tree = *t;
        char* hdr = tree + 0x8;
        char* node = F<char*>(tree, 0x18);
        while (node != hdr) {
            if (KeyEq(F<std::uint64_t>(node, 0x48), F<const char*>(node, 0x40), &s) &&
                id == F<std::uint64_t>(node, 0x30)) {
                char* next = static_cast<char*>(sub_140aec260(node));
                char* x = static_cast<char*>(sub_140aec890(node, hdr));
                sub_140acf650(x + 0x40);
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
        if (n != nullptr && KeyEq(F<std::uint64_t>(n, 0x20), F<const char*>(n, 0x18), &s) &&
            id == F<std::uint64_t>(n, 0x8)) {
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
            ThrowLogicError(GB_GP(const char, 0x140c9d058));  // "costume model is not reentrant"
        char* hdr = model + 0x28;
        char* node = F<char*>(model, 0x38);
        F<std::uint8_t>(model, 0x60) = 1;
        while (node != hdr) {
            char* ent = F<char*>(node, 0x28);
            if (KeyEq(F<std::uint64_t>(ent, 0x18), F<const char*>(ent, 0x10), &s) &&
                id == F<std::uint64_t>(ent, 0x30)) {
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
        sub_1406aa4c0(t, &s, id);
        g.armed = false;
        DisposeStr(&s);
    }
    {
        void* t = F<void*>(*self, 0x148);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_1406a2920(t, &s, id);
        g.armed = false;
        DisposeStr(&s);
    }
    {
        void* t = F<void*>(*self, 0x188);
        sub_140158c50(&s, data, len);
        g.armed = true;
        sub_14065f1b0(t, &s, id);
        g.armed = false;
        DisposeStr(&s);
    }

    // --- font model +0x168 ---
    char** t = F<char**>(*self, 0x168);
    sub_140158c50(&s, data, len);
    g.armed = true;
    char* fm = *t;
    if (F<std::uint8_t>(fm, 0xf8) != 0)
        ThrowLogicError(GB_GP(const char, 0x140c9d077));  // "font model is not reentrant"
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
                            id == F<std::uint64_t>(p, 0x18) && F<std::uint8_t>(p, 0xb0) == 0) {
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

    if (EraseFontTree(fm + 0xa8, F<char*>(fm, 0xb8), &F<std::uint64_t>(fm, 0xc8), &s, id))
        changed = true;
    if (EraseFontTree(fm + 0x78, F<char*>(fm, 0x88), &F<std::uint64_t>(fm, 0x98), &s, id))
        changed = true;

    if (changed) {
        std::uint64_t gen = F<std::uint64_t>(fm, 0xf0);
        if (gen != ~std::uint64_t{0}) F<std::uint64_t>(fm, 0xf0) = gen + 1;
    }
    F<std::uint8_t>(fm, 0xf8) = 0;
    g.armed = false;
    DisposeStr(&s);
}

}  // namespace gt::testharness

GB_HOOK(0x1406e7100, gt::testharness::GetShared_e8)
GB_HOOK(0x1406e7140, gt::testharness::GetShared_118)
GB_HOOK(0x1406e7180, gt::testharness::GetShared_188)
GB_HOOK(0x1406e71c0, gt::testharness::UnregisterOwner)
