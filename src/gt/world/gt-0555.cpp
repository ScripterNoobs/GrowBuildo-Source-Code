// Batch gt-0555 (index 554): gt-app functions at 0x140b7eac0..0x140b80060
// (subsystem "world / tiles / rendering (weak)").
//
// Almost all functions in this range are out-of-line (LTO-emitted) member
// destructors: runs of std::function destructors (manager(op=3)), sized
// vector / std::string deallocations, shared_ptr / weak_ptr releases, a few
// noexcept destructors whose landing pads call __cxa_call_terminate, two GL
// state restore helpers and one std::function target that throws
// std::logic_error.  Translated from the assembly in
// rebuild-asm/text/chunks/140b7ded0.asm (Hex-Rays dropped most sized-delete
// arguments).  Members are not identified; fields are reached by offset.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(void* str);                                    // string::_M_dispose
void* sub_140ad1160(void* str, const char* s);                    // string::assign(const char*)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void sub_140ac6080(void* e, const char* what);                    // std::out_of_range-like ctor (typeinfo 0x140d06aa0)
void sub_140ac61e0(void* e);                                      // its destructor
[[noreturn]] void sub_140b99eb0(int err);                         // std::__throw_system_error
[[noreturn]] void sub_140b99670();                                // std::terminate (joinable thread dtor)
void sub_140ace5a0(void* thread);                                 // std::thread::join
int pthread_mutex_lock(void* m);
int pthread_mutex_unlock(void* m);
int pthread_mutex_destroy(void* m);

// original code
void sub_1407ab180(void* owner, std::uint32_t id);
void sub_1407c2280(void* p);
void sub_1405e3160();
void sub_140007050(void* p);
void sub_1400057b0(void* p);
void sub_140077ce0(void* cb);                                     // _Sp_counted_base::_M_release_last_use_cold
void sub_1404953c0(void* node);                                   // _Rb_tree::_M_erase (node 0x50)
void sub_140495290(void* node);                                   // _Rb_tree::_M_erase (node 0xa0)
void sub_140495d20(void* node);                                   // _Rb_tree::_M_erase (node 0x90)
void sub_140495a30(void* node);                                   // _Rb_tree::_M_erase (node 0x38)
void sub_1405c65d0(void* p);
void sub_1405c6690(void* p);                                      // deleting dtor (devirtualised compare)
}

extern "C" {
__declspec(dllimport) void __stdcall glScissor(int x, int y, int w, int h);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glPixelStorei(unsigned int pname, int param);
__declspec(dllimport) void __stdcall glBindTexture(unsigned int target, unsigned int texture);
}

namespace gt::world {
namespace {

template <class T>
inline T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* P(const void* base, std::uint64_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// Inline std::string destructor at base+off (pointer, length, capacity/local buf).
inline void StrDispose(const void* base, std::uint64_t off) {
    char* p = F<char*>(base, off);
    if (p != P(base, off + 0x10)) sub_140af1ff0(p, F<std::uint64_t>(base, off + 0x10) + 1);
}

// Inline std::function destructor at base+off (manager at +0x10, op 3).
using FnManager = void (*)(void*, void*, int);
inline void FnDestroy(const void* base, std::uint64_t off) {
    FnManager m = F<FnManager>(base, off + 0x10);
    if (m != nullptr) m(P(base, off), P(base, off), 3);
}

// Inline std::vector storage release: begin at off, end_of_storage at off+0x10.
inline void VecFree(const void* base, std::uint64_t off) {
    char* b = F<char*>(base, off);
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(base, off + 0x10) - b));
}

// Inline _Sp_counted_base::_M_release.
inline void SpRelease(void* cb) {
    if (cb == nullptr) return;
    if (F<std::uint64_t>(cb, 0x8) == 0x100000001ull) {
        F<std::uint64_t>(cb, 0x8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_fetch_sub(&F<std::int32_t>(cb, 0x8), 1, __ATOMIC_ACQ_REL) == 1) {
        sub_140077ce0(cb);
    }
}

// Inline _Sp_counted_base::_M_weak_release.
inline void WeakRelease(void* cb) {
    if (cb == nullptr) return;
    if (__atomic_fetch_sub(&F<std::int32_t>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 1)
        GB_VCALL(void(void*), cb, 0x18)(cb);
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Sized delete that also runs on unwind (the original landing pads delete the
// element before __cxa_call_terminate).
struct DelGuard {
    void* p;
    std::uint64_t n;
    ~DelGuard() { sub_140af1ff0(p, n); }
};

}  // namespace

// 0x140b7ead0: two vectors (+0xd0 .. +0xe0, +0xb8 .. +0xc8).
void Dtor_b7ead0(void* self) {
    VecFree(self, 0xd0);
    VecFree(self, 0xb8);
}

// 0x140b7eb20: three std::function members (+0x48, +0x28, +0x08).
void Dtor_b7eb20(void* self) {
    FnDestroy(self, 0x48);
    FnDestroy(self, 0x28);
    FnDestroy(self, 0x08);
}

// 0x140b7eb80 / 0x140b7ed82: four std::function members (+0x60 .. +0x00).
void Dtor_b7eb80(void* self) {
    FnDestroy(self, 0x60);
    FnDestroy(self, 0x40);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}
void Dtor_b7ed82(void* self) {
    FnDestroy(self, 0x60);
    FnDestroy(self, 0x40);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b7ebee / 0x140b7f5c0: three std::function members (+0x40, +0x20, +0x00).
void Dtor_b7ebee(void* self) {
    FnDestroy(self, 0x40);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}
void Dtor_b7f5c0(void* self) {
    FnDestroy(self, 0x40);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b7ec44 / 0x140b7fd58: two std::function members (+0x20, +0x00).
void Dtor_b7ec44(void* self) {
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}
void Dtor_b7fd58(void* self) {
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b7ec82: six std::function members (+0xa0 .. +0x00).
void Dtor_b7ec82(void* self) {
    FnDestroy(self, 0xa0);
    FnDestroy(self, 0x80);
    FnDestroy(self, 0x60);
    FnDestroy(self, 0x40);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b7ed2c: three std::function members (+0x48, +0x20, +0x00).
void Dtor_b7ed2c(void* self) {
    FnDestroy(self, 0x48);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b7edf0: nine std::function members (+0x110 .. +0x10).
void Dtor_b7edf0(void* self) {
    FnDestroy(self, 0x110);
    FnDestroy(self, 0xf0);
    FnDestroy(self, 0xd0);
    FnDestroy(self, 0xb0);
    FnDestroy(self, 0x90);
    FnDestroy(self, 0x70);
    FnDestroy(self, 0x50);
    FnDestroy(self, 0x30);
    FnDestroy(self, 0x10);
}

// 0x140b7eef8: noexcept destructor of an array of 32 owning pointers to
// 0x170-byte objects, destroyed back to front.  Each object releases its id
// (u32 at +0xa4 of the object or of the one at +0x160) through the owner at
// +0x168 and clears the four id bytes.
void Dtor_b7eef8(void** arr) noexcept {
    for (void** it = arr + 31;; --it) {
        char* obj = static_cast<char*>(*it);
        if (obj != nullptr) {
            DelGuard g{obj, 0x170};
            void* owner = F<void*>(obj, 0x168);
            if (owner != nullptr) {
                char* t = F<char*>(obj, 0x160);
                if (t == nullptr) t = obj;
                std::uint32_t id = F<std::uint32_t>(t, 0xa4);
                if (id != 0) {
                    sub_1407ab180(owner, id);
                    for (std::uint64_t j = 0xa4; j != 0xa8; ++j) {
                        char* d = F<char*>(obj, 0x160);
                        if (d == nullptr) d = obj;
                        d[j] = 0;
                    }
                }
            }
        }
        if (arr == it) break;
    }
}

// 0x140b7ef9a: noexcept destructor of a std::vector of owning pointers to
// 0x180-byte objects.  When the owner at +0x178 is set, the object stores
// 0x51c8c8 at +0 and releases the five u32 ids whose offsets are listed in
// the table at 0x140c33590 (bounds-checked against 0x170).
void Dtor_b7ef9a(void* vec) noexcept {
    void** end = F<void**>(vec, 0x8);
    for (void** it = F<void**>(vec, 0x0); end != it; ++it) {
        char* obj = static_cast<char*>(*it);
        if (obj == nullptr) continue;
        DelGuard g{obj, 0x180};
        if (F<std::uint64_t>(obj, 0x178) != 0) {
            F<std::uint32_t>(obj, 0x0) = 0x51c8c8;
            for (std::uint64_t k = 0; k != 0x14; k += 4) {
                std::uint64_t off = *reinterpret_cast<const std::uint32_t*>(
                    GB_GP(const char, 0x140c33590) + k);
                if (off > 0x170) {
                    void* e = sub_140af2120(0x10);
                    {
                        ExcGuard eg{e};
                        sub_140ac6080(e, GB_GP(const char, 0x140c31a94));  // "V2 field bounds"
                        eg.e = nullptr;
                    }
                    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
                }
                std::uint32_t id = F<std::uint32_t>(obj, off);
                if (id != 0) {
                    sub_1407ab180(F<void*>(obj, 0x178), id);
                    F<std::uint32_t>(obj, off) = 0;
                }
            }
        }
    }
    VecFree(vec, 0x0);
}

// 0x140b7f0c0: unique_ptr to a 0x298-byte object (destructor 0x1407c2280).
void Dtor_b7f0c0(void** self) {
    void* p = *self;
    if (p != nullptr) {
        sub_1407c2280(p);
        sub_140af1ff0(p, 0x298);
    }
}

// 0x140b7f0f0: two std::function members (+0x30, +0x10).
void Dtor_b7f0f0(void* self) {
    FnDestroy(self, 0x30);
    FnDestroy(self, 0x10);
}

// 0x140b7f12f: std::function target (address stored by 0x1403960f0) that
// throws std::logic_error("remote character accessed local ranges").
[[noreturn]] void ThrowRemoteCharacterLocalRanges() {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, GB_GP(const char, 0x140c33a40));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x140b7f180: std::vector of 0x70-byte elements holding three strings
// (+0x40, +0x20, +0x00).
void Dtor_b7f180(void* vec) {
    char* end = F<char*>(vec, 0x8);
    for (char* e = F<char*>(vec, 0x0); end != e; e += 0x70) {
        StrDispose(e, 0x40);
        StrDispose(e, 0x20);
        StrDispose(e, 0x00);
    }
    VecFree(vec, 0x0);
}

// 0x140b7f210: three strings (+0x40, +0x20, +0x00).
void Dtor_b7f210(void* self) {
    StrDispose(self, 0x40);
    StrDispose(self, 0x20);
    StrDispose(self, 0x00);
}

// 0x140b7f490: restore a saved scissor state {bool active, bool enabled,
// int x, y, w, h}: flush pending draws, glScissor, glEnable/glDisable.
void RestoreScissor(const void* s) {
    if (F<std::uint8_t>(s, 0x0) == 0) return;
    sub_1405e3160();
    glScissor(F<std::int32_t>(s, 0x4), F<std::int32_t>(s, 0x8), F<std::int32_t>(s, 0xc),
              F<std::int32_t>(s, 0x10));
    if (F<std::uint8_t>(s, 0x1) != 0)
        glEnable(0xc11);
    else
        glDisable(0xc11);
}

// 0x140b7f4d6: array of 5 elements (stride 0xe0) with strings at +0xc0 and
// +0xa0, destroyed back to front.
void Dtor_b7f4d6(void* arr) {
    char* base = static_cast<char*>(arr);
    for (char* e = base + 4 * 0xe0;; e -= 0xe0) {
        StrDispose(e, 0xc0);
        StrDispose(e, 0xa0);
        if (e == base) break;
    }
}

// 0x140b7f530 / 0x140b7f576 / 0x140b80060: partial-construction guards:
// {first, &cur}; destroy two strings of each element in [first, *cur).
void RangeGuard_b7f530(void** g) {
    char** cur = static_cast<char**>(g[1]);
    if (cur == nullptr) return;
    char* end = *cur;
    for (char* e = static_cast<char*>(g[0]); end != e;) {
        sub_140acf650(e + 0xc0);
        char* s = e + 0xa0;
        e += 0xe0;
        sub_140acf650(s);
    }
}
void RangeGuard_b7f576(void** g) {
    char** cur = static_cast<char**>(g[1]);
    if (cur == nullptr) return;
    char* end = *cur;
    for (char* e = static_cast<char*>(g[0]); end != e;) {
        sub_140acf650(e + 0x20);
        char* s = e;
        e += 0x48;
        sub_140acf650(s);
    }
}
void RangeGuard_b80060(void** g) {
    char** cur = static_cast<char**>(g[1]);
    if (cur == nullptr) return;
    char* end = *cur;
    for (char* e = static_cast<char*>(g[0]); end != e;) {
        sub_140acf650(e + 0x20);
        char* s = e;
        e += 0x50;
        sub_140acf650(s);
    }
}

// 0x140b7f616: vector (+0x40 .. +0x50) and strings (+0x20, +0x00).
void Dtor_b7f616(void* self) {
    VecFree(self, 0x40);
    StrDispose(self, 0x20);
    StrDispose(self, 0x00);
}

// 0x140b7f670: destructor of a larger owner object (called from 0x140128b2a).
void Dtor_b7f670(void* self) {
    sub_140007050(P(self, 0x1e0));
    sub_140007050(P(self, 0x1d0));
    StrDispose(self, 0x1a8);
    StrDispose(self, 0x188);
    StrDispose(self, 0x168);
    StrDispose(self, 0x148);
    StrDispose(self, 0x128);
    StrDispose(self, 0x108);

    // Worker at +0xf8 (0x90 bytes): name string +0, mutex +0x20, state
    // {+0x28 int, +0x30 string, +0x50 string, +0x70 int}, generation +0x78,
    // atomic<bool> stop +0x80, std::thread +0x88.
    char* w = F<char*>(self, 0xf8);
    __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(w + 0x80), 1, __ATOMIC_SEQ_CST);
    if (F<std::uint64_t>(w, 0x88) != 0) sub_140ace5a0(w + 0x88);
    int err = pthread_mutex_lock(w + 0x20);
    if (err != 0) sub_140b99eb0(err);
    std::uint64_t gen = F<std::uint64_t>(w, 0x78);
    // state = State{} (move from a value-initialised temporary: both strings
    // keep their buffers and become empty).
    F<std::uint32_t>(w, 0x28) = 0;
    F<char*>(w, 0x30)[0] = 0;
    F<std::uint64_t>(w, 0x38) = 0;
    F<char*>(w, 0x50)[0] = 0;
    F<std::uint64_t>(w, 0x58) = 0;
    F<std::uint32_t>(w, 0x70) = 0;
    F<std::uint64_t>(w, 0x78) = gen + 1;
    pthread_mutex_unlock(w + 0x20);

    w = F<char*>(self, 0xf8);
    if (w != nullptr) {
        if (F<std::uint64_t>(w, 0x88) != 0) sub_140b99670();
        StrDispose(w, 0x50);
        StrDispose(w, 0x30);
        pthread_mutex_destroy(w + 0x20);
        StrDispose(w, 0x00);
        sub_140af1ff0(w, 0x90);
    }

    // vector<0x70-byte element with strings +0x48, +0x28, +0x00> at +0xb0.
    {
        char* end = F<char*>(self, 0xb8);
        for (char* e = F<char*>(self, 0xb0); end != e; e += 0x70) {
            StrDispose(e, 0x48);
            StrDispose(e, 0x28);
            StrDispose(e, 0x00);
        }
        VecFree(self, 0xb0);
    }

    // map at +0x80 (root +0x90), node 0x50: string +0x20, shared count +0x48.
    for (char* n = F<char*>(self, 0x90); n != nullptr;) {
        char* node = n;
        sub_1404953c0(F<void*>(n, 0x18));
        void* sc = F<void*>(node, 0x48);
        n = F<char*>(n, 0x10);
        if (sc != nullptr) sub_1400057b0(sc);
        StrDispose(node, 0x20);
        sub_140af1ff0(node, 0x50);
    }

    // map at +0x50 (root +0x60), node 0xa0: string +0x70, three shared_ptr
    // (+0x60, +0x50, +0x40), three owning pointers (+0x38, +0x30, +0x28).
    for (char* n = F<char*>(self, 0x60); n != nullptr;) {
        char* node = n;
        sub_140495290(F<void*>(n, 0x18));
        n = F<char*>(n, 0x10);
        StrDispose(node, 0x70);
        for (char* q = node + 0x60; q != node + 0x30; q -= 0x10) SpRelease(F<void*>(q, 0x8));
        for (char* q = node + 0x38; node + 0x20 != q; q -= 0x8) {
            void* p = F<void*>(q, 0x0);
            if (p == nullptr) continue;
            using DelFn = void (*)(void*);
            DelFn fn = GB_VCALL(void(void*), p, 0x8);
            if (fn == &sub_1405c6690) {
                sub_1405c65d0(p);
                sub_140af1ff0(p, 0x1a8);
            } else {
                fn(p);
            }
        }
        sub_140af1ff0(node, 0xa0);
    }

    // map at +0x20 (root +0x30), node 0x90: string +0x70, inner map (root
    // +0x50, node 0x38 with shared count +0x30), string +0x20.
    for (char* n = F<char*>(self, 0x30); n != nullptr;) {
        char* node = n;
        sub_140495d20(F<void*>(n, 0x18));
        char* s = F<char*>(node, 0x70);
        n = F<char*>(n, 0x10);
        if (s != node + 0x80) sub_140af1ff0(s, F<std::uint64_t>(node, 0x80) + 1);
        for (char* m = F<char*>(node, 0x50); m != nullptr;) {
            char* inner = m;
            sub_140495a30(F<void*>(m, 0x18));
            void* sc = F<void*>(inner, 0x30);
            m = F<char*>(m, 0x10);
            if (sc != nullptr) sub_1400057b0(sc);
            sub_140af1ff0(inner, 0x38);
        }
        StrDispose(node, 0x20);
        sub_140af1ff0(node, 0x90);
    }

    void* sc18 = F<void*>(self, 0x18);
    if (sc18 != nullptr) sub_1400057b0(sc18);
    WeakRelease(F<void*>(self, 0x8));
}

// 0x140b7fc20: two vectors (+0x18 .. +0x28, +0x00 .. +0x10).
void Dtor_b7fc20(void* self) {
    VecFree(self, 0x18);
    VecFree(self, 0x00);
}

// 0x140b7fc5c: unique_ptr to a 0x60-byte object {+0x8 shared count, +0x40 string}.
void Dtor_b7fc5c(void** self) {
    char* p = static_cast<char*>(*self);
    if (p == nullptr) return;
    StrDispose(p, 0x40);
    SpRelease(F<void*>(p, 0x8));
    sub_140af1ff0(p, 0x60);
}

// 0x140b7fcf0: restore saved texture state {+0 texture, +4 unpack
// alignment, +8, +0xc}: glPixelStorei(GL_UNPACK_ALIGNMENT),
// glBindTexture(GL_TEXTURE_2D) and two extension entry points reached
// through the pointer cells at 0x140d099e0 / 0x140d099d0.
void RestoreTextureState(const void* s) {
    using GlU = void(__stdcall*)(unsigned int);
    glPixelStorei(0xcf5, F<std::int32_t>(s, 0x4));
    glBindTexture(0xde1, F<std::uint32_t>(s, 0x0));
    (*GB_G(GlU*, 0x140d099e0))(F<std::uint32_t>(s, 0xc));
    (*GB_G(GlU*, 0x140d099d0))(F<std::uint32_t>(s, 0x8));
}

// 0x140b7fd32: set the flag at +0x38 and assign the string at +0x40;
// exceptions from assign are swallowed.
void SetFlagAndAssign(void* self, const char* s) {
    F<std::uint8_t>(self, 0x38) = 1;
    try {
        sub_140ad1160(P(self, 0x40), s);
    } catch (...) {
    }
}

// 0x140b7fd96: two weak_ptr control blocks (+0x18, +0x08).
void Dtor_b7fd96(void* self) {
    WeakRelease(F<void*>(self, 0x18));
    WeakRelease(F<void*>(self, 0x08));
}

// 0x140b7fde0: vector of 0x50-byte elements with a string at +0.
void Dtor_b7fde0(void* vec) {
    char* end = F<char*>(vec, 0x8);
    for (char* e = F<char*>(vec, 0x0); end != e; e += 0x50) StrDispose(e, 0x00);
    VecFree(vec, 0x0);
}

// 0x140b7fe3c: vector (+0x20 .. +0x30) and string (+0x00).
void Dtor_b7fe3c(void* self) {
    VecFree(self, 0x20);
    StrDispose(self, 0x00);
}

// 0x140b7fe7c: two shared_ptr control blocks (+0x18, +0x08).
void Dtor_b7fe7c(void* self) {
    SpRelease(F<void*>(self, 0x18));
    SpRelease(F<void*>(self, 0x08));
}

// 0x140b7ff22: unique_ptr to a 0xb8-byte object {+0x8 sc, +0x18 sc,
// +0x20 std::function, +0x40 vector<0x50-byte elem with string at +0>,
// +0x98 string}.
void Dtor_b7ff22(void** self) {
    char* p = static_cast<char*>(*self);
    if (p == nullptr) return;
    StrDispose(p, 0x98);
    char* end = F<char*>(p, 0x48);
    for (char* e = F<char*>(p, 0x40); end != e; e += 0x50) StrDispose(e, 0x00);
    VecFree(p, 0x40);
    FnDestroy(p, 0x20);
    SpRelease(F<void*>(p, 0x18));
    SpRelease(F<void*>(p, 0x08));
    sub_140af1ff0(p, 0xb8);
}

}  // namespace gt::world

GB_HOOK(0x140b7ead0, gt::world::Dtor_b7ead0)
GB_HOOK(0x140b7eb20, gt::world::Dtor_b7eb20)
GB_HOOK(0x140b7eb80, gt::world::Dtor_b7eb80)
GB_HOOK(0x140b7ebee, gt::world::Dtor_b7ebee)
GB_HOOK(0x140b7ec44, gt::world::Dtor_b7ec44)
GB_HOOK(0x140b7ec82, gt::world::Dtor_b7ec82)
GB_HOOK(0x140b7ed2c, gt::world::Dtor_b7ed2c)
GB_HOOK(0x140b7ed82, gt::world::Dtor_b7ed82)
GB_HOOK(0x140b7edf0, gt::world::Dtor_b7edf0)
GB_HOOK(0x140b7eef8, gt::world::Dtor_b7eef8)
GB_HOOK(0x140b7ef9a, gt::world::Dtor_b7ef9a)
GB_HOOK(0x140b7f0c0, gt::world::Dtor_b7f0c0)
GB_HOOK(0x140b7f0f0, gt::world::Dtor_b7f0f0)
GB_HOOK(0x140b7f12f, gt::world::ThrowRemoteCharacterLocalRanges)
GB_HOOK(0x140b7f180, gt::world::Dtor_b7f180)
GB_HOOK(0x140b7f210, gt::world::Dtor_b7f210)
GB_HOOK(0x140b7f490, gt::world::RestoreScissor)
GB_HOOK(0x140b7f4d6, gt::world::Dtor_b7f4d6)
GB_HOOK(0x140b7f530, gt::world::RangeGuard_b7f530)
GB_HOOK(0x140b7f576, gt::world::RangeGuard_b7f576)
GB_HOOK(0x140b7f5c0, gt::world::Dtor_b7f5c0)
GB_HOOK(0x140b7f616, gt::world::Dtor_b7f616)
GB_HOOK(0x140b7f670, gt::world::Dtor_b7f670)
GB_HOOK(0x140b7fc20, gt::world::Dtor_b7fc20)
GB_HOOK(0x140b7fc5c, gt::world::Dtor_b7fc5c)
GB_HOOK(0x140b7fcf0, gt::world::RestoreTextureState)
GB_HOOK(0x140b7fd32, gt::world::SetFlagAndAssign)
GB_HOOK(0x140b7fd58, gt::world::Dtor_b7fd58)
GB_HOOK(0x140b7fd96, gt::world::Dtor_b7fd96)
GB_HOOK(0x140b7fde0, gt::world::Dtor_b7fde0)
GB_HOOK(0x140b7fe3c, gt::world::Dtor_b7fe3c)
GB_HOOK(0x140b7fe7c, gt::world::Dtor_b7fe7c)
GB_HOOK(0x140b7ff22, gt::world::Dtor_b7ff22)
GB_HOOK(0x140b80060, gt::world::RangeGuard_b80060)
