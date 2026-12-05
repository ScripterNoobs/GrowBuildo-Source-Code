// Batch gt-0552 (index 551): gt-app functions at 0x140b6c7f0..0x140b70548.
// Translated from rebuild-asm/text/chunks/140b65ef0.asm (objdump in
// out/cache/text.dis) and the ida-full Hex-Rays output.
//
// Almost everything here is compiler-generated destruction code that LTO
// placed out of line: member destructors of std::__cxx11::string (SSO check,
// sized operator delete of capacity+1), std::vector (sized delete of
// end_of_storage-begin), std::shared_ptr control blocks (inline
// _Sp_counted_base::_M_release with the 0x100000001 fast path),
// boost::detail::sp_counted_base releases (use_count at +8, weak_count at +0xc,
// dispose = slot 0x10, destroy = slot 0x18 devirtualised against the default
// destroy at 0x1400014a0 -> deleting destructor slot 8), boost::function /
// std::function managers (manager(&functor, &functor, destroy_functor_tag=3)),
// std::list / std::map node teardown.  One function is a vector<string>
// push_back on the global vector at 0x140ded8c0.
//
// Hex-Rays dropped the argument registers of almost every operator delete
// call; the sizes below come from the assembly.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                           // string::_M_dispose
void sub_140077ce0(void* ctrl);                  // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);                  // _Sp_counted_base::_M_release

// original code
std::uint64_t sub_14008a470(void* vec, const void* value);  // vector<string> realloc-append
void sub_1406e4110(void* self, std::uint64_t arg);
void sub_14071df70(void* self);
void sub_1406303a0(void* self);
void sub_14008c280(void* self);
void sub_1406323f0(void* self);
void sub_1407272d0(void* self);
void sub_1407092c0(void* self);
void sub_14057ecc0(void* self);
void sub_1404e2a10(void* self);

// map node payload destructors (called with node->+0x18)
void sub_1400ab2f0(void*);
void sub_1400ab4a0(void*);
void sub_1400ab6c0(void*);
void sub_1400ab870(void*);
void sub_1400aba20(void*);
void sub_1400abbd0(void*);
void sub_1400abd80(void*);
void sub_1400abf30(void*);
void sub_1400ac0e0(void*);
void sub_1400ac290(void*);
void sub_1400ac440(void*);
void sub_1400ac5f0(void*);
void sub_1400ac7a0(void*);
void sub_1400ac950(void*);
void sub_1400acb00(void*);
void sub_1400accb0(void*);
void sub_1400ace60(void*);
void sub_1400ad010(void*);
void sub_1400ad1c0(void*);
void sub_1400ad370(void*);
void sub_1400ad520(void*);
void sub_1400ad6d0(void*);
void sub_1400ad880(void*);
void sub_1400ada30(void*);
}

namespace gt::testharness {

namespace {

using U8 = std::uint8_t;
using U64 = std::uint64_t;

inline U8* At(void* base, std::uintptr_t off) { return static_cast<U8*>(base) + off; }
inline U64& Q(void* base, std::uintptr_t off) { return *reinterpret_cast<U64*>(At(base, off)); }
inline void*& P(void* base, std::uintptr_t off) { return *reinterpret_cast<void**>(At(base, off)); }

// std::__cxx11::string at base+off: {ptr, len, buf[16] / capacity at +0x10}.
inline void DisposeString(void* base, std::uintptr_t off) {
    void* s = At(base, off);
    void* data = P(s, 0);
    if (data != At(s, 0x10)) sub_140af1ff0(data, Q(s, 0x10) + 1);
}

// std::vector<T> at base+off: {begin, end, end_of_storage}, storage only.
inline void FreeVectorStorage(void* base, std::uintptr_t off) {
    void* v = At(base, off);
    U8* begin = static_cast<U8*>(P(v, 0));
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<U8*>(P(v, 0x10)) - begin);
}

// Inline std::_Sp_counted_base<_S_atomic>::_M_release().
inline void StdSpRelease(void* ctrl) {
    if (ctrl == nullptr) return;
    if (*reinterpret_cast<volatile U64*>(At(ctrl, 8)) == 0x100000001ull) {
        Q(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);  // _M_destroy
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(At(ctrl, 8)), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Inline boost::detail::sp_counted_base::release().
inline void BoostSpRelease(void* ctrl) {
    if (ctrl == nullptr) return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(At(ctrl, 8)), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // dispose
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(At(ctrl, 0xc)), 1, __ATOMIC_ACQ_REL) != 0) return;
    using Fn = void (*)(void*);
    std::uintptr_t vtbl = *reinterpret_cast<std::uintptr_t*>(ctrl);
    Fn destroy = *reinterpret_cast<Fn*>(vtbl + 0x18);
    if (destroy == GB_FNP(void(void*), 0x1400014a0)) {
        (*reinterpret_cast<Fn*>(vtbl + 8))(ctrl);  // devirtualised default destroy: delete this
    } else {
        destroy(ctrl);
    }
}

// boost::function / std::function manager at base+off+0x10 managing the
// functor storage at base+off: manager(&storage, &storage, 3 = destroy).
inline void DestroyFunction(void* base, std::uintptr_t off) {
    using Mgr = void (*)(void*, void*, std::int32_t);
    Mgr mgr = reinterpret_cast<Mgr>(P(base, off + 0x10));
    if (mgr != nullptr) mgr(At(base, off), At(base, off), 3);
}

// Element of stride 0xf8 destroyed by 0x140b6c9c8 and 0x140b6d772.
inline void DestroyElemF8(void* e) {
    FreeVectorStorage(e, 0xa8);
    DisposeString(e, 0x80);
    DisposeString(e, 0x60);
    StdSpRelease(P(e, 0x50));
    StdSpRelease(P(e, 0x40));
    StdSpRelease(P(e, 0x30));
}

// Map (_Rb_tree, header at +0x8, root at +0x28) of nodes of 0x38 bytes whose
// value at +0x18 is erased by `erase_payload`, followed by a std::list of
// 0x20-byte nodes holding a boost::shared_ptr count at +0x18.
inline void MapAndListTeardown(void* self, void (*erase_payload)(void*)) {
    void* node = P(self, 0x28);
    while (node != nullptr) {
        erase_payload(P(node, 0x18));
        void* cur = node;
        node = P(node, 0x10);
        sub_140af1ff0(cur, 0x38);
    }
    void* it = P(self, 0);
    while (it != self) {
        void* cur = it;
        it = P(it, 0);
        BoostSpRelease(P(cur, 0x18));
        sub_140af1ff0(cur, 0x20);
    }
}

// Same as above plus deletion of the 0x50-byte owner, with a null check.
inline void DeleteMapAndList(void* self, void (*erase_payload)(void*)) {
    if (self == nullptr) return;
    MapAndListTeardown(self, erase_payload);
    sub_140af1ff0(self, 0x50);
}

}  // namespace

// 0x140b6c7f0: destructor body of an object with a vector<0x70 elem> at
// +0x1c0 (two strings each) and strings at +0x1a0..+0xb0.
void sub_140b6c7f0(void* self) {
    U8* end = static_cast<U8*>(P(self, 0x1c8));
    for (U8* e = static_cast<U8*>(P(self, 0x1c0)); e != end; e += 0x70) {
        DisposeString(e, 0x20);
        DisposeString(e, 0x00);
    }
    FreeVectorStorage(self, 0x1c0);
    DisposeString(self, 0x1a0);
    DisposeString(self, 0x180);
    DisposeString(self, 0x148);
    DisposeString(self, 0x110);
    DisposeString(self, 0xf0);
    DisposeString(self, 0xd0);
    DisposeString(self, 0xb0);
}

// 0x140b6c968: three strings at +0x40, +0x20, +0x00.
void sub_140b6c968(void* self) {
    DisposeString(self, 0x40);
    DisposeString(self, 0x20);
    DisposeString(self, 0x00);
}

// 0x140b6c9c8
void sub_140b6c9c8(void* self) {
    // std::list at +0xf0, 0x30-byte nodes
    void* head = At(self, 0xf0);
    for (void* n = P(self, 0xf0); n != head;) {
        void* cur = n;
        n = P(n, 0);
        sub_140af1ff0(cur, 0x30);
    }
    // std::list at +0xd0, 0x38-byte nodes with a string at +0x18
    head = At(self, 0xd0);
    for (void* n = P(self, 0xd0); n != head;) {
        void* cur = n;
        n = P(n, 0);
        DisposeString(cur, 0x18);
        sub_140af1ff0(cur, 0x38);
    }
    // vector<0xf8 elem> at +0x68
    U8* end = static_cast<U8*>(P(self, 0x70));
    for (U8* e = static_cast<U8*>(P(self, 0x68)); e != end; e += 0xf8) DestroyElemF8(e);
    FreeVectorStorage(self, 0x68);
    DisposeString(self, 0x48);
    // std::list at +0x00, 0x18-byte nodes
    for (void* n = P(self, 0); n != self;) {
        void* cur = n;
        n = P(n, 0);
        sub_140af1ff0(cur, 0x18);
    }
}

// 0x140b6d216: eight function objects (stride 0x20) destroyed from the last.
void sub_140b6d216(void* self) {
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x00);
}

// 0x140b6d5a8: global vector<string> (0x140ded8c0) push_back(const string&).
U64 sub_140b6d5a8(const void* str) {
    U8* finish = GB_G(U8*, 0x140ded8c8);
    if (finish == GB_G(U8*, 0x140ded8d0)) return sub_14008a470(GB_GP(void, 0x140ded8c0), str);
    U64 len = *reinterpret_cast<const U64*>(static_cast<const U8*>(str) + 8);
    U8* data = finish + 0x10;
    P(finish, 0) = data;
    const U8* src = *reinterpret_cast<U8* const*>(str);
    U64 cap = len;
    if (len > 0xf) {
        data = static_cast<U8*>(sub_140ad2550(finish, &cap, 0));
        len = cap;
        P(finish, 0) = data;
        Q(finish, 0x10) = len;
    }
    if (len == 0) {
        *data = *src;
    } else if (len + 1 != 0) {
        std::memcpy(data, src, len + 1);
    }
    U64 r = cap;
    Q(finish, 8) = r;
    GB_G(U8*, 0x140ded8c8) += 0x20;
    return r;
}

// 0x140b6d640: vector<0xc0 elem> with five strings each.
void sub_140b6d640(void* vec) {
    U8* end = static_cast<U8*>(P(vec, 8));
    for (U8* e = static_cast<U8*>(P(vec, 0)); e != end; e += 0xc0) {
        DisposeString(e, 0x98);
        DisposeString(e, 0x60);
        DisposeString(e, 0x40);
        DisposeString(e, 0x20);
        DisposeString(e, 0x00);
    }
    FreeVectorStorage(vec, 0);
}

// 0x140b6d772: vector<0xf8 elem>.
void sub_140b6d772(void* vec) {
    U8* end = static_cast<U8*>(P(vec, 8));
    for (U8* e = static_cast<U8*>(P(vec, 0)); e != end; e += 0xf8) DestroyElemF8(e);
    FreeVectorStorage(vec, 0);
}

// 0x140b6d8d8: vector<std::shared_ptr<T>>.
void sub_140b6d8d8(void* vec) {
    U8* end = static_cast<U8*>(P(vec, 8));
    for (U8* e = static_cast<U8*>(P(vec, 0)); e != end; e += 0x10) StdSpRelease(P(e, 8));
    FreeVectorStorage(vec, 0);
}

// 0x140b6d9ca: unique_ptr<unique_ptr<X>> reset/destructor; X is 0x288 bytes.
void sub_140b6d9ca(void* holder) {
    void* outer = P(holder, 0);
    if (outer == nullptr) return;
    void* x = P(outer, 0);
    if (x != nullptr) {
        sub_1406e4110(x, 0);
        void* p = P(x, 0xd0);
        if (p != nullptr) {
            void* q = P(p, 0);
            if (*At(q, 0x92) != 0) {
                *At(q, 0x93) = 1;
            } else {
                sub_14071df70(q);
            }
        }
        sub_1406303a0(At(x, 0x230));
        DisposeString(x, 0x1f8);
        sub_14008c280(P(x, 0x1d8));
        DestroyFunction(x, 0x1a8);
        for (std::uintptr_t off = 0x1a0; off >= 0xe0; off -= 0x10) {
            void* c = P(x, off);
            if (c != nullptr) sub_1400057b0(c);
        }
        void* up = P(x, 0xd0);
        if (up != nullptr) {
            void* y = P(up, 0);
            if (y != nullptr) {
                sub_1406323f0(At(y, 0x1d8));
                U8* end = static_cast<U8*>(P(y, 0x1c8));
                for (U8* e = static_cast<U8*>(P(y, 0x1c0)); e != end; e += 0x18) FreeVectorStorage(e, 0);
                FreeVectorStorage(y, 0x1c0);
                end = static_cast<U8*>(P(y, 0x1b0));
                for (U8* e = static_cast<U8*>(P(y, 0x1a8)); e != end; e += 0x18) FreeVectorStorage(e, 0);
                FreeVectorStorage(y, 0x1a8);
                sub_1407272d0(At(y, 0x180));
                FreeVectorStorage(y, 0x138);
                sub_140acf650(At(y, 0xa0));
                sub_1406323f0(y);
                sub_140af1ff0(y, 0x200);
            }
            sub_140af1ff0(up, 8);
        }
        void* z = P(x, 0xc8);
        if (z != nullptr) {
            sub_1407092c0(z);
            sub_140af1ff0(z, 8);
        }
        sub_1406303a0(At(x, 0xb0));
        DestroyFunction(x, 0x00);
        sub_140af1ff0(x, 0x288);
    }
    sub_140af1ff0(outer, 8);
}

// 0x140b6dce0: unique_ptr<T> destructor, sizeof(T) == 8.
void sub_140b6dce0(void* holder) {
    void* p = P(holder, 0);
    if (p == nullptr) return;
    sub_14057ecc0(p);
    sub_140af1ff0(p, 8);
}

// 0x140b6dd0e: unique_ptr<T> destructor, sizeof(T) == 0x10.
void sub_140b6dd0e(void* holder) {
    void* p = P(holder, 0);
    if (p == nullptr) return;
    sub_1404e2a10(p);
    sub_140af1ff0(p, 0x10);
}

// 0x140b6dd40 / 0x140b6dddc / 0x140b6de78: map + list teardown (no delete).
void sub_140b6dd40(void* self) { MapAndListTeardown(self, sub_1400ab4a0); }
void sub_140b6dddc(void* self) { MapAndListTeardown(self, sub_1400ab6c0); }
void sub_140b6de78(void* self) { MapAndListTeardown(self, sub_1400ad520); }

// 0x140b6df20: small vector (inline capacity 10) of boost::shared_ptr at
// +0xa0 {capacity, data, size}, destroyed back to front.
void sub_140b6df20(void* self) {
    U64 size = Q(self, 0xb0);
    if (size != 0) {
        std::uintptr_t data = reinterpret_cast<std::uintptr_t>(P(self, 0xa8));
        std::uintptr_t cur = data + (size - 1) * 0x10;
        std::uintptr_t stop = data - 0x10;
        while (stop < cur) {
            BoostSpRelease(*reinterpret_cast<void**>(cur + 8));
            cur -= 0x10;
        }
    }
    U64 cap = Q(self, 0xa0);
    if (cap > 0xa) sub_140af1ff0(P(self, 0xa8), cap << 4);
}

// 0x140b6f1c4: three strings at +0x48, +0x28, +0x08.
void sub_140b6f1c4(void* self) {
    DisposeString(self, 0x48);
    DisposeString(self, 0x28);
    DisposeString(self, 0x08);
}

// 0x140b6f3b7..0x140b7048e: identical deleters of a 0x50-byte map+list owner.
void sub_140b6f3b7(void* s) { DeleteMapAndList(s, sub_1400ab2f0); }
void sub_140b6f472(void* s) { DeleteMapAndList(s, sub_1400ab4a0); }
void sub_140b6f52d(void* s) { DeleteMapAndList(s, sub_1400ab6c0); }
void sub_140b6f5e8(void* s) { DeleteMapAndList(s, sub_1400ab870); }
void sub_140b6f6a3(void* s) { DeleteMapAndList(s, sub_1400aba20); }
void sub_140b6f75e(void* s) { DeleteMapAndList(s, sub_1400abbd0); }
void sub_140b6f819(void* s) { DeleteMapAndList(s, sub_1400abd80); }
void sub_140b6f8d4(void* s) { DeleteMapAndList(s, sub_1400abf30); }
void sub_140b6f98f(void* s) { DeleteMapAndList(s, sub_1400ac0e0); }
void sub_140b6fa4a(void* s) { DeleteMapAndList(s, sub_1400ac290); }
void sub_140b6fb05(void* s) { DeleteMapAndList(s, sub_1400ac440); }
void sub_140b6fbc0(void* s) { DeleteMapAndList(s, sub_1400ac5f0); }
void sub_140b6fc7b(void* s) { DeleteMapAndList(s, sub_1400ac7a0); }
void sub_140b6fd40(void* s) { DeleteMapAndList(s, sub_1400ac950); }
void sub_140b6fdfb(void* s) { DeleteMapAndList(s, sub_1400acb00); }
void sub_140b6feb6(void* s) { DeleteMapAndList(s, sub_1400accb0); }
void sub_140b6ff71(void* s) { DeleteMapAndList(s, sub_1400ace60); }
void sub_140b7002c(void* s) { DeleteMapAndList(s, sub_1400ad010); }
void sub_140b700e7(void* s) { DeleteMapAndList(s, sub_1400ad1c0); }
void sub_140b701a2(void* s) { DeleteMapAndList(s, sub_1400ad370); }
void sub_140b7025d(void* s) { DeleteMapAndList(s, sub_1400ad520); }
void sub_140b70318(void* s) { DeleteMapAndList(s, sub_1400ad6d0); }
void sub_140b703d3(void* s) { DeleteMapAndList(s, sub_1400ad880); }
void sub_140b7048e(void* s) { DeleteMapAndList(s, sub_1400ada30); }

}  // namespace gt::testharness

GB_HOOK(0x140b6c7f0, gt::testharness::sub_140b6c7f0)
GB_HOOK(0x140b6c968, gt::testharness::sub_140b6c968)
GB_HOOK(0x140b6c9c8, gt::testharness::sub_140b6c9c8)
GB_HOOK(0x140b6d216, gt::testharness::sub_140b6d216)
GB_HOOK(0x140b6d5a8, gt::testharness::sub_140b6d5a8)
GB_HOOK(0x140b6d640, gt::testharness::sub_140b6d640)
GB_HOOK(0x140b6d772, gt::testharness::sub_140b6d772)
GB_HOOK(0x140b6d8d8, gt::testharness::sub_140b6d8d8)
GB_HOOK(0x140b6d9ca, gt::testharness::sub_140b6d9ca)
GB_HOOK(0x140b6dce0, gt::testharness::sub_140b6dce0)
GB_HOOK(0x140b6dd0e, gt::testharness::sub_140b6dd0e)
GB_HOOK(0x140b6dd40, gt::testharness::sub_140b6dd40)
GB_HOOK(0x140b6dddc, gt::testharness::sub_140b6dddc)
GB_HOOK(0x140b6de78, gt::testharness::sub_140b6de78)
GB_HOOK(0x140b6df20, gt::testharness::sub_140b6df20)
GB_HOOK(0x140b6f1c4, gt::testharness::sub_140b6f1c4)
GB_HOOK(0x140b6f3b7, gt::testharness::sub_140b6f3b7)
GB_HOOK(0x140b6f472, gt::testharness::sub_140b6f472)
GB_HOOK(0x140b6f52d, gt::testharness::sub_140b6f52d)
GB_HOOK(0x140b6f5e8, gt::testharness::sub_140b6f5e8)
GB_HOOK(0x140b6f6a3, gt::testharness::sub_140b6f6a3)
GB_HOOK(0x140b6f75e, gt::testharness::sub_140b6f75e)
GB_HOOK(0x140b6f819, gt::testharness::sub_140b6f819)
GB_HOOK(0x140b6f8d4, gt::testharness::sub_140b6f8d4)
GB_HOOK(0x140b6f98f, gt::testharness::sub_140b6f98f)
GB_HOOK(0x140b6fa4a, gt::testharness::sub_140b6fa4a)
GB_HOOK(0x140b6fb05, gt::testharness::sub_140b6fb05)
GB_HOOK(0x140b6fbc0, gt::testharness::sub_140b6fbc0)
GB_HOOK(0x140b6fc7b, gt::testharness::sub_140b6fc7b)
GB_HOOK(0x140b6fd40, gt::testharness::sub_140b6fd40)
GB_HOOK(0x140b6fdfb, gt::testharness::sub_140b6fdfb)
GB_HOOK(0x140b6feb6, gt::testharness::sub_140b6feb6)
GB_HOOK(0x140b6ff71, gt::testharness::sub_140b6ff71)
GB_HOOK(0x140b7002c, gt::testharness::sub_140b7002c)
GB_HOOK(0x140b700e7, gt::testharness::sub_140b700e7)
GB_HOOK(0x140b701a2, gt::testharness::sub_140b701a2)
GB_HOOK(0x140b7025d, gt::testharness::sub_140b7025d)
GB_HOOK(0x140b70318, gt::testharness::sub_140b70318)
GB_HOOK(0x140b703d3, gt::testharness::sub_140b703d3)
GB_HOOK(0x140b7048e, gt::testharness::sub_140b7048e)
