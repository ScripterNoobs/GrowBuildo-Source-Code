// Batch gt-0026 (index 25): gt-app functions 0x140084b10..0x1400888e0,
// translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide.  All of it is LTO-inlined library
// code (boost::signals2 / boost::function / libstdc++ containers) as the
// binary instantiates it:
//
//   * boost::signals2::signal<...>::signal() (four instances)
//       0x140084b10 / 0x140084e90 / 0x140085210 / 0x140085590
//   * boost::signals2::slot<...>::slot(F) for 8-byte functors (16 instances)
//       and 24-byte functors (0x1400879c0), slot(bind_t) + track() for
//       0x140085af0 / 0x140085c80
//   * std::vector<...>::~vector() of string-holding records
//       0x140085910 / 0x1400859a0 / 0x140088060 / 0x1400880d0
//   * std::operator+(const char*, const string&)      0x140085a30
//     concat(const char*, size_t, const char*)         0x140087fa0
//   * std::vector<char/int> copy / assign, vector<280-byte record>::resize
//   * std::vector<uint64>(initializer_list), vector<string>(initializer_list)
//   * std::string::_M_construct variants                0x1400883a0 / 0x140088440
//   * boost::variant<weak_ptr...> tracked-object destructor / vector
//     _M_realloc_append                                 0x140088570 / 0x140088600
//   * connection_body::dec_slot_refcount(garbage_collecting_lock&)
//                                                       0x1400888e0
//
// Exception paths follow the original LSDA call-site tables: landing pads
// with a catch-all action are written as catch(...) { ...; throw; }, cleanup
// pads as catch(...) { cleanup; throw; } with the same out-of-line helpers.
// Calls that the original table leaves uncovered (=> std::terminate) are
// placed in noexcept helpers.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// libstdc++ / libsupc++ (original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                             // operator new(size_t)
void sub_140ad2260(void* s, std::uint64_t n);                        // string::reserve
void* sub_140ad2390(void* s, const char* p, std::uint64_t n);        // string::_M_append
void* sub_140ad2550(void* s, std::uint64_t* cap, std::uint64_t old); // string::_M_create
void sub_140acf650(void* s);                                         // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                   // __throw_length_error
[[noreturn]] void sub_140b99880();                                   // __throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                                   // __throw_bad_alloc
// boost / app helpers
void sub_140001a90(void* pi);                                        // boost sp_counted_base::release
void sub_140001ae0(void* pi);                                        // boost sp_counted_base::weak_release
void* sub_1400dcdb0(void* cb);                                       // sp_counted_impl_pd::get_untyped_deleter
void sub_1400b4190(void* sp, void* p);                               // shared_ptr<combiner>(p)
void sub_14009e460(void* sp, void* p);                               // shared_ptr<mutex>(p)
void sub_1400ada30(void* node);                                      // map _M_erase (signal 0x140084b10)
void sub_1400adbe0(void* node);                                      // map _M_erase (signal 0x140084e90)
void sub_1400add90(void* node);                                      // map _M_erase (signal 0x140085210)
void sub_1400adf40(void* node);                                      // map _M_erase (signal 0x140085590)
void sub_140b7048e(void* gl);                                        // checked_delete(grouped_list)
void sub_140b70549(void* gl);                                        // checked_delete(grouped_list)
void sub_140b70604(void* gl);                                        // checked_delete(grouped_list)
void sub_140b706bf(void* gl);                                        // checked_delete(grouped_list)
void sub_1400ae0f0(void* src_fn, void* dst_fn);                      // boost::function move-assign
void sub_1400ae450(void* src_fn, void* dst_fn);                      // boost::function move-assign
void sub_1400ab140(void* src_fn, void* dst_fn);                      // boost::function move-assign
void sub_140078310(void* vec);                                       // ~vector<tracked variant>
void sub_140088600(void* vec, void* variant);                        // tracked vector push_back (this batch)
void sub_140088570(void* variant);                                   // ~tracked variant (this batch)
void sub_14009c180(void* vec, std::uint64_t n);                      // vector _M_default_append
void sub_1400b61f0(void* node);                                      // map _M_erase
__declspec(dllimport) void __stdcall InitializeCriticalSection(void* cs);
}

namespace gt::options {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, std::size_t off) {
    return GB_FIELD(T, base, off);
}
inline char* At(void* base, std::size_t off) { return static_cast<char*>(base) + off; }
inline void* VT(u64 va) { return GB_GP(char, va); }

using Fn1 = void (*)(void*);
using Mgr = void (*)(void*, void*, int);

// sp_counted_base::destroy() dispatch used by the inlined release paths:
// slot 3 (destroy) unless it is the default (0x1400014a0), then slot 1.
inline void SpDestroy(void* pi) {
    void* vt = F<void*>(pi, 0);
    Fn1 d = F<Fn1>(vt, 0x18);
    if (reinterpret_cast<void*>(d) == GB_GP(char, 0x1400014a0)) {
        F<Fn1>(vt, 0x8)(pi);
    } else {
        d(pi);
    }
}

// inlined boost sp_counted_base::release()
inline void SpReleaseInline(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) SpDestroy(pi);
    }
}

// inlined weak_release() (decrement +0xc, destroy at zero)
inline void SpWeakReleaseInline(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) SpDestroy(pi);
}

// boost::function<> destructor of a function object whose vtable word is at
// `fn` and functor buffer at fn+8.
inline void FunctionDestroy(void* fn) noexcept {
    u64 vt = F<u64>(fn, 0);
    if (vt != 0 && (vt & 1) == 0) {
        Mgr m = F<Mgr>(reinterpret_cast<void*>(vt & ~static_cast<u64>(1)), 0);
        if (m != nullptr) m(At(fn, 8), At(fn, 8), 2);
    }
}

// tracked-object variant destructor (boost::variant<weak_ptr<trackable_pointee>,
// weak_ptr<void>, foreign_void_weak_ptr>), as inlined in the binary.
inline void VariantDestroyInline(void* v) noexcept {
    i32 w = F<i32>(v, 0);
    i32 which = w ^ (w >> 31);
    if (which == 1) {
        void* pn = F<void*>(v, 0x10);
        if (pn != nullptr) SpWeakReleaseInline(pn);
    } else if (which == 2) {
        void* o = F<void*>(v, 8);
        if (o != nullptr) GB_VCALL(void(void*), o, 0x8)(o);
    } else {
        void* pn = F<void*>(v, 0x10);
        if (pn != nullptr) SpWeakReleaseInline(pn);
    }
}

// libstdc++ std::__cxx11::string in place: p, len, cap/buf[16].
inline void StrDisposeInline(void* s) {
    char* p = F<char*>(s, 0);
    if (p != At(s, 0x10)) sub_140af1ff0(p, F<u64>(s, 0x10) + 1);
}

// ---------------------------------------------------------------------------
// boost::signals2::signal<...>::signal(const combiner&, const group_compare&)
// ---------------------------------------------------------------------------

// Destruction of the temporary (empty) grouped_list built on the stack.
inline void TempGroupedListDestroy(char* tmp, Fn1 map_erase) noexcept {
    for (char* x = F<char*>(tmp, 0x28); x != nullptr;) {
        map_erase(F<void*>(x, 0x18));
        char* node = x;
        x = F<char*>(x, 0x10);
        sub_140af1ff0(node, 0x38);
    }
    char* n = F<char*>(tmp, 0);
    while (n != tmp) {
        char* cur = n;
        n = F<char*>(cur, 0);
        void* pi = F<void*>(cur, 0x18);
        if (pi != nullptr) SpReleaseInline(pi);
        sub_140af1ff0(cur, 0x20);
    }
}

inline void ReleaseNoexcept(void* pi) noexcept { sub_140001a90(pi); }

void* SignalCtor(void** self, u64 vtref_va, u64 cb_vt, u64 list_vt, u64 pimpl_vt, Fn1 map_erase,
                 Fn1 checked_delete_list) {
    self[0] = GB_G(char*, vtref_va) + 0x10;
    // temporary grouped_list: std::list header {next, prev, size} at +0,
    // std::map header {color, parent, left, right, count} at +0x20.
    alignas(16) char tmp[0x48];
    char* impl = static_cast<char*>(sub_140af2030(0x28));
    F<u64>(tmp, 0x10) = 0;
    F<char*>(tmp, 0) = tmp;
    F<char*>(tmp, 8) = tmp;
    F<char*>(tmp, 0x38) = tmp + 0x20;
    F<u32>(tmp, 0x20) = 0;
    F<u64>(tmp, 0x40) = 0;
    F<u64>(tmp, 0x28) = 0;
    F<char*>(tmp, 0x30) = tmp + 0x20;
    try {
        // boost::make_shared<invocation_state>(grouped_list(tmp), combiner())
        char* cb;
        try {
            cb = static_cast<char*>(sub_140af2030(0x40));
        } catch (...) {
            throw;
        }
        F<u64>(cb, 8) = 0x100000001ull;
        F<void*>(cb, 0) = VT(cb_vt);
        F<u64>(cb, 0x10) = 0;
        F<u8>(cb, 0x18) = 0;
        char* d = static_cast<char*>(sub_1400dcdb0(cb));
        try {
            char* gl = static_cast<char*>(sub_140af2030(0x50));
            F<char*>(gl, 0) = gl;
            F<char*>(gl, 8) = gl;
            F<u64>(gl, 0x10) = 0;
            F<u32>(gl, 0x20) = 0;
            F<u64>(gl, 0x28) = 0;
            F<char*>(d, 8) = gl;
            F<char*>(gl, 0x30) = gl + 0x20;
            F<char*>(gl, 0x38) = gl + 0x20;
            F<u64>(gl, 0x40) = 0;
            F<u64>(d, 0x10) = 0;
            try {
                char* pn;
                try {
                    pn = static_cast<char*>(sub_140af2030(0x18));
                } catch (...) {
                    checked_delete_list(gl);
                    throw;
                }
                F<u64>(pn, 8) = 0x100000001ull;
                F<void*>(pn, 0) = VT(list_vt);
                F<char*>(pn, 0x10) = gl;
                F<char*>(d, 0x10) = pn;
                void* comb = sub_140af2030(1);
                sub_1400b4190(d + 0x18, comb);
            } catch (...) {
                void* c = F<void*>(d, 0x10);
                if (c != nullptr) sub_140001a90(c);
                throw;
            }
            F<u8>(d, 0) = 1;
            F<char*>(impl, 0) = d + 8;
            F<char*>(impl, 8) = cb;
            __atomic_add_fetch(&F<i32>(cb, 8), 1, __ATOMIC_ACQ_REL);
        } catch (...) {
            sub_140001a90(cb);
            throw;
        }
        ReleaseNoexcept(cb);
        TempGroupedListDestroy(tmp, map_erase);
        F<void*>(impl, 0x10) = F<void*>(F<void*>(impl, 0), 0);
        try {
            void* cs = sub_140af2030(0x28);
            try {
                InitializeCriticalSection(cs);
            } catch (...) {
                sub_140af1ff0(cs, 0x28);
                throw;
            }
            sub_14009e460(impl + 0x18, cs);
        } catch (...) {
            void* c = F<void*>(impl, 8);
            if (c != nullptr) sub_140001a90(c);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    self[1] = impl;
    self[2] = nullptr;
    char* spn;
    try {
        try {
            spn = static_cast<char*>(sub_140af2030(0x18));
        } catch (...) {
            void* c = F<void*>(impl, 0x20);
            if (c != nullptr) sub_140001a90(c);
            c = F<void*>(impl, 8);
            if (c != nullptr) sub_140001a90(c);
            sub_140af1ff0(impl, 0x28);
            throw;
        }
    } catch (...) {
        void* c = self[2];
        if (c != nullptr) sub_140001a90(c);
        throw;
    }
    F<u64>(spn, 8) = 0x100000001ull;
    F<void*>(spn, 0) = VT(pimpl_vt);
    F<char*>(spn, 0x10) = impl;
    self[2] = spn;
    return spn;
}

// ---------------------------------------------------------------------------
// boost::signals2::slot<...>::slot(const F&): tracked vector zeroed, the
// boost::function at +0x18 assigned from a temporary holding the functor.
// ---------------------------------------------------------------------------
using Assign = void (*)(void*, void*);

struct TempFunction {
    u64 vt;
    u64 buf[3];
};

void SlotCtor8(char* slot, const u64* f, u64 vt_va, Assign assign) {
    F<u64>(slot, 0) = 0;
    F<u64>(slot, 8) = 0;
    F<u64>(slot, 0x10) = 0;
    F<u64>(slot, 0x18) = 0;
    TempFunction tmp;
    tmp.buf[0] = f[0];
    tmp.vt = reinterpret_cast<u64>(VT(vt_va)) | 1;
    try {
        assign(&tmp, slot + 0x18);
    } catch (...) {
        FunctionDestroy(&tmp);
        FunctionDestroy(slot + 0x18);
        sub_140078310(slot);
        throw;
    }
    FunctionDestroy(&tmp);
}

void SlotCtor24(char* slot, const u64* f, u64 vt_va, Assign assign) {
    F<u64>(slot, 0) = 0;
    F<u64>(slot, 8) = 0;
    F<u64>(slot, 0x10) = 0;
    F<u64>(slot, 0x18) = 0;
    TempFunction tmp;
    tmp.buf[2] = f[2];
    tmp.buf[1] = f[1];
    tmp.buf[0] = f[0];
    tmp.vt = reinterpret_cast<u64>(VT(vt_va)) | 1;
    try {
        assign(&tmp, slot + 0x18);
    } catch (...) {
        FunctionDestroy(&tmp);
        FunctionDestroy(slot + 0x18);
        sub_140078310(slot);
        throw;
    }
    FunctionDestroy(&tmp);
}

// slot(bind_t<mf, list<shared_ptr<T>*...>>): copy the 24-byte bind object,
// then track(*a2[2]) - a weak_ptr variant (which 0) pushed to the tracked vector.
void SlotCtorBindTrack(char* slot, const u64* f, u64 vt_va) {
    SlotCtor24(slot, f, vt_va, sub_1400ae0f0);
    char* p = reinterpret_cast<char*>(f[2]);
    if (p == nullptr) return;
    void* px = F<void*>(p, 0);
    void* pn = F<void*>(p, 8);
    if (pn != nullptr) __atomic_add_fetch(&F<i32>(pn, 0xc), 1, __ATOMIC_ACQ_REL);
    alignas(16) char var[0x18];
    F<void*>(var, 8) = px;
    F<void*>(var, 0x10) = pn;
    F<i32>(var, 0) = 0;
    try {
        sub_140088600(slot, var);
    } catch (...) {
        sub_140088570(var);
        FunctionDestroy(slot + 0x18);
        sub_140078310(slot);
        throw;
    }
    i32 w = F<i32>(var, 0);
    i32 which = w ^ (w >> 31);
    if (which == 1) {
        void* c = F<void*>(var, 0x10);
        if (c != nullptr) sub_140001ae0(c);
    } else if (which == 2) {
        void* o = F<void*>(var, 8);
        if (o != nullptr) GB_VCALL(void(void*), o, 0x8)(o);
    } else {
        void* c = F<void*>(var, 0x10);
        if (c != nullptr) sub_140001ae0(c);
    }
}

// vector<record>::~vector() where each record holds two std::strings.
inline void VecDestroy2Str(u64* v, u64 stride, std::size_t s1, std::size_t s2) {
    char* fin = reinterpret_cast<char*>(v[1]);
    char* p = reinterpret_cast<char*>(v[0]);
    if (fin != p) {
        do {
            StrDisposeInline(p + s1);
            StrDisposeInline(p + s2);
            p += stride;
        } while (fin != p);
        p = reinterpret_cast<char*>(v[0]);
    }
    if (p != nullptr) sub_140af1ff0(p, v[2] - reinterpret_cast<u64>(p));
}

// string out = a + b (operator+ / concat) with the original length checks.
void* ConcatImpl(char* out, const char* p1, u64 n1, const char* p2, u64 n2, u64 msg_va) {
    F<u8>(out, 0x10) = 0;
    F<u64>(out, 8) = 0;
    F<char*>(out, 0) = out + 0x10;
    try {
        sub_140ad2260(out, n2 + n1);
        if (0x7ffffffffffffffeull - F<u64>(out, 8) < n1) sub_140b99a30(GB_GP(const char, msg_va));
        sub_140ad2390(out, p1, n1);
        if (0x7ffffffffffffffeull - F<u64>(out, 8) < n2) sub_140b99a30(GB_GP(const char, msg_va));
        sub_140ad2390(out, p2, n2);
    } catch (...) {
        sub_140acf650(out);
        throw;
    }
    return out;
}

}  // namespace

// --- signal constructors -----------------------------------------------------
void* sub_140084b10(void** self) {
    return SignalCtor(self, 0x140d08ae0, 0x140bc1df0, 0x140bc1e38, 0x140bc1da8, sub_1400ada30,
                      sub_140b7048e);
}
void* sub_140084e90(void** self) {
    return SignalCtor(self, 0x140d08bc0, 0x140bc1d18, 0x140bc1d60, 0x140bc1cd0, sub_1400adbe0,
                      sub_140b70549);
}
void* sub_140085210(void** self) {
    return SignalCtor(self, 0x140d08b90, 0x140bc1c40, 0x140bc1c88, 0x140bc1bf8, sub_1400add90,
                      sub_140b70604);
}
void* sub_140085590(void** self) {
    return SignalCtor(self, 0x140d08bb0, 0x140bc1b68, 0x140bc1bb0, 0x140bc1b20, sub_1400adf40,
                      sub_140b706bf);
}

// --- vector destructors --------------------------------------------------------
// 0x140085910: vector<64-byte record{string @0, string @0x20}>::~vector()
void sub_140085910(u64* v) { VecDestroy2Str(v, 0x40, 0x20, 0); }
// 0x1400859a0: vector<80-byte record{string @0, string @0x20, ...}>::~vector()
void sub_1400859a0(u64* v) { VecDestroy2Str(v, 0x50, 0x20, 0); }

// 0x140088060: vector<112-byte record{..., string @8, ...}>::~vector()
void sub_140088060(u64* v) {
    char* fin = reinterpret_cast<char*>(v[1]);
    char* p = reinterpret_cast<char*>(v[0]);
    if (fin != p) {
        do {
            StrDisposeInline(p + 8);
            p += 0x70;
        } while (fin != p);
        p = reinterpret_cast<char*>(v[0]);
    }
    if (p != nullptr) sub_140af1ff0(p, v[2] - reinterpret_cast<u64>(p));
}

// 0x1400880d0: vector<248-byte record{string @0x18, string @0xc8}>::~vector()
void sub_1400880d0(u64* v) { VecDestroy2Str(v, 0xf8, 0xc8, 0x18); }

// --- string concatenation ------------------------------------------------------
// 0x140085a30: std::operator+(const char*, const std::string&)
void* sub_140085a30(char* out, const char* a, const u64* b) {
    u64 blen = b[1];
    const char* bp = reinterpret_cast<const char*>(b[0]);
    u64 alen = std::strlen(a);
    return ConcatImpl(out, a, alen, bp, blen, 0x140bbea80);
}

// 0x140087fa0: string(p, n) + c-string
void* sub_140087fa0(char* out, const char* p, u64 n, const char* c) {
    u64 clen = std::strlen(c);
    return ConcatImpl(out, p, n, c, clen, 0x140bc280f);
}

// --- slot constructors -----------------------------------------------------------
void sub_140085af0(char* slot, const u64* f) { SlotCtorBindTrack(slot, f, 0x140bc1b00); }
void sub_140085c80(char* slot, const u64* f) { SlotCtorBindTrack(slot, f, 0x140bc1af0); }
void sub_140085fd0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc1ac0, sub_1400ae0f0); }
void sub_1400860b0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc1ab0, sub_1400ae0f0); }
void sub_1400863e0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2cf0, sub_1400ae0f0); }
void sub_140086720(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2c90, sub_1400ae450); }
void sub_140086800(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2c80, sub_1400ae450); }
void sub_1400868e0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2c70, sub_1400ae450); }
void sub_140086b00(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2c40, sub_1400ae0f0); }
void sub_140086ca0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2c10, sub_1400ae0f0); }
void sub_140086de0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2bf0, sub_1400ae0f0); }
void sub_140086fe0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2bb0, sub_1400ae450); }
void sub_1400870c0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2ba0, sub_1400ae0f0); }
void sub_1400871a0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2b90, sub_1400ae0f0); }
void sub_140087280(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2b80, sub_1400ae0f0); }
void sub_140087360(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2b70, sub_1400ae0f0); }
void sub_140087440(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2b60, sub_1400ae0f0); }
void sub_1400875e0(char* slot, const u64* f) { SlotCtor8(slot, f, 0x140bc2b30, sub_1400ae450); }
void sub_1400879c0(char* slot, const u64* f) { SlotCtor24(slot, f, 0x140bc2aa0, sub_1400ab140); }

// --- vector copy / assign / resize ------------------------------------------------
// 0x140087ab0: std::vector<char-like>::vector(const vector&)
void sub_140087ab0(u64* a, const u64* b) {
    char* p = nullptr;
    u64 n = b[1] - b[0];
    if (n != 0) p = static_cast<char*>(sub_140af2030(n));
    a[0] = reinterpret_cast<u64>(p);
    a[1] = reinterpret_cast<u64>(p);
    a[2] = reinterpret_cast<u64>(p + n);
    const char* src = reinterpret_cast<const char*>(b[0]);
    i64 m = static_cast<i64>(b[1] - b[0]);
    if (m > 0) p = static_cast<char*>(std::memcpy(p, src, m)) + m;
    a[1] = reinterpret_cast<u64>(p);
}

// 0x140087b90: std::vector<int-like (4 bytes)>::operator=(const vector&)
void sub_140087b90(u64* a, const u64* b) {
    if (b == a) return;
    char* end = reinterpret_cast<char*>(b[1]);
    char* dst = reinterpret_cast<char*>(a[0]);
    char* src = reinterpret_cast<char*>(b[0]);
    i64 n = end - src;
    u64 cap = a[2] - reinterpret_cast<u64>(dst);
    char* nf;
    if (cap < static_cast<u64>(n)) {
        char* p = static_cast<char*>(sub_140af2030(n));
        p = static_cast<char*>(std::memcpy(p, src, n));
        if (dst != nullptr) sub_140af1ff0(dst, cap);
        a[0] = reinterpret_cast<u64>(p);
        a[2] = reinterpret_cast<u64>(p + n);
        nf = p + n;
    } else {
        char* fin = reinterpret_cast<char*>(a[1]);
        i64 sz = fin - dst;
        if (static_cast<u64>(sz) < static_cast<u64>(n)) {
            if (sz > 4) {
                std::memmove(dst, src, sz);
                fin = reinterpret_cast<char*>(a[1]);
                dst = reinterpret_cast<char*>(a[0]);
                end = reinterpret_cast<char*>(b[1]);
                src = reinterpret_cast<char*>(b[0]);
                sz = fin - dst;
            } else if (sz == 4) {
                *reinterpret_cast<u32*>(dst) = *reinterpret_cast<const u32*>(src);
            }
            char* s2 = src + sz;
            i64 rem = end - s2;
            nf = dst + n;
            if (rem > 0) {
                std::memcpy(fin, s2, rem);
                nf = reinterpret_cast<char*>(a[0]) + n;
            }
        } else if (n > 4) {
            std::memmove(dst, src, n);
            nf = reinterpret_cast<char*>(a[0]) + n;
        } else {
            nf = dst + n;
            if (n == 4) *reinterpret_cast<u32*>(dst) = *reinterpret_cast<const u32*>(src);
        }
    }
    a[1] = reinterpret_cast<u64>(nf);
}

// 0x140087ce0: std::vector<char>::operator=(const vector&)
void sub_140087ce0(u64* a, const u64* b) {
    if (b == a) return;
    char* end = reinterpret_cast<char*>(b[1]);
    char* dst = reinterpret_cast<char*>(a[0]);
    char* src = reinterpret_cast<char*>(b[0]);
    i64 n = end - src;
    u64 cap = a[2] - reinterpret_cast<u64>(dst);
    char* nf;
    if (cap < static_cast<u64>(n)) {
        char* p = static_cast<char*>(sub_140af2030(n));
        p = static_cast<char*>(std::memcpy(p, src, n));
        if (dst != nullptr) sub_140af1ff0(dst, cap);
        nf = p + n;
        a[0] = reinterpret_cast<u64>(p);
        a[2] = reinterpret_cast<u64>(nf);
    } else {
        char* fin = reinterpret_cast<char*>(a[1]);
        i64 sz = fin - dst;
        if (static_cast<u64>(sz) < static_cast<u64>(n)) {
            if (sz > 1 || sz == 1) {
                if (sz > 1) {
                    std::memmove(dst, src, sz);
                } else {
                    *dst = *src;
                }
                fin = reinterpret_cast<char*>(a[1]);
                dst = reinterpret_cast<char*>(a[0]);
                end = reinterpret_cast<char*>(b[1]);
                src = reinterpret_cast<char*>(b[0]);
                sz = fin - dst;
            } else {
                sz = 0;
            }
            char* s2 = src + sz;
            nf = dst + n;
            i64 rem = end - s2;
            if (rem > 0) {
                std::memcpy(fin, s2, rem);
                nf = reinterpret_cast<char*>(a[0]) + n;
            }
        } else if (n > 1) {
            std::memmove(dst, src, n);
            nf = reinterpret_cast<char*>(a[0]) + n;
        } else if (n == 1) {
            *dst = *src;
            nf = reinterpret_cast<char*>(a[0]) + 1;
        } else {
            nf = dst;
        }
    }
    a[1] = reinterpret_cast<u64>(nf);
}

// 0x140087e30: std::vector<280-byte record{..., map @0xf0}>::resize(n)
void sub_140087e30(u64* v, u64 n) {
    char* fin = reinterpret_cast<char*>(v[1]);
    char* st = reinterpret_cast<char*>(v[0]);
    u64 sz = static_cast<u64>((fin - st) >> 3) * 0xaf8af8af8af8af8bull;
    if (sz < n) {
        sub_14009c180(v, n - sz);
        return;
    }
    if (n >= sz) return;
    char* nf = st + n * 0x118;
    if (nf == fin) return;
    char* e = nf;
    do {
        char* x = F<char*>(e, 0xf8);
        while (x != nullptr) {
            sub_1400b61f0(F<void*>(x, 0x18));
            char* node = x;
            x = F<char*>(x, 0x10);
            StrDisposeInline(node + 0x28);
            sub_140af1ff0(node, 0x48);
        }
        e += 0x118;
    } while (fin != e);
    v[1] = reinterpret_cast<u64>(nf);
}

// --- initializer_list constructors -----------------------------------------------
// 0x140088170: std::vector<uint64_t>::vector(initializer_list)
void sub_140088170(u64* out, const u64* il) {
    u64 cnt = il[1];
    const void* src = reinterpret_cast<const void*>(il[0]);
    out[2] = 0;
    out[0] = 0;
    out[1] = 0;
    try {
        if ((cnt >> 60) != 0) sub_140b99a30(GB_GP(const char, 0x140bc2828));
        if (cnt == 0) {
            out[0] = 0;
            out[2] = 0;
            out[1] = 0;
            return;
        }
        u64 n = cnt << 3;
        char* p = static_cast<char*>(sub_140af2030(n));
        out[0] = reinterpret_cast<u64>(p);
        out[1] = reinterpret_cast<u64>(p);
        out[2] = reinterpret_cast<u64>(p + n);
        std::memcpy(p, src, n);
        out[1] = reinterpret_cast<u64>(p + n);
    } catch (...) {
        if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
        throw;
    }
}

// 0x140088230: std::vector<std::string>::vector(initializer_list<string>)
void sub_140088230(u64* out, const u64* il) {
    u64 cnt = il[1];
    char* src = reinterpret_cast<char*>(il[0]);
    out[2] = 0;
    out[0] = 0;
    out[1] = 0;
    char* d;
    try {
        if ((cnt >> 58) != 0) sub_140b99a30(GB_GP(const char, 0x140bc2828));
        if (cnt == 0) {
            out[0] = 0;
            d = nullptr;
            out[2] = 0;
        } else {
            u64 bytes = cnt << 5;
            char* first = static_cast<char*>(sub_140af2030(bytes));
            out[1] = reinterpret_cast<u64>(first);
            char* srcend = src + bytes;
            out[0] = reinterpret_cast<u64>(first);
            out[2] = reinterpret_cast<u64>(first + bytes);
            d = first;
            do {
                u64 len = F<u64>(src, 8);
                char* buf = d + 0x10;
                const char* sp = F<const char*>(src, 0);
                F<char*>(d, 0) = buf;
                u64 tmp = len;
                u64 newlen;
                if (len > 0xf) {
                    char* np;
                    try {
                        np = static_cast<char*>(sub_140ad2550(d, &tmp, 0));
                    } catch (...) {
                        for (char* q = first; q != d; q += 0x20) sub_140acf650(q);
                        throw;
                    }
                    F<char*>(d, 0) = np;
                    buf = np;
                    F<u64>(d, 0x10) = tmp;
                    if (tmp == 0) {
                        *buf = *sp;
                        newlen = tmp;
                    } else if (tmp + 1 == 0) {
                        newlen = ~static_cast<u64>(0);
                    } else {
                        std::memcpy(buf, sp, tmp + 1);
                        newlen = tmp;
                    }
                } else if (len == 0) {
                    *buf = *sp;
                    newlen = tmp;
                } else {
                    std::memcpy(buf, sp, len + 1);
                    newlen = tmp;
                }
                src += 0x20;
                F<u64>(d, 8) = newlen;
                d += 0x20;
            } while (srcend != src);
        }
    } catch (...) {
        if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
        throw;
    }
    out[1] = reinterpret_cast<u64>(d);
}

// --- string construction ------------------------------------------------------------
// 0x1400883a0: string::_M_construct(const char* p, size_t n) copying n+1 bytes
// (the terminating NUL included); s->p already points at the local buffer.
void sub_1400883a0(char* s, const char* p, u64 n) {
    u64 tmp = n;
    char* d;
    u64 cnt;
    if (n > 0xf) {
        d = static_cast<char*>(sub_140ad2550(s, &tmp, 0));
        F<char*>(s, 0) = d;
        F<u64>(s, 0x10) = tmp;
        if (tmp == 0) {
            *d = *p;
            F<u64>(s, 8) = tmp;
            return;
        }
        cnt = tmp + 1;
        if (cnt == 0) {
            F<u64>(s, 8) = ~static_cast<u64>(0);
            return;
        }
    } else {
        d = F<char*>(s, 0);
        cnt = n + 1;
        if (n == 0) {
            *d = *p;
            F<u64>(s, 8) = tmp;
            return;
        }
    }
    std::memcpy(d, p, cnt);
    F<u64>(s, 8) = tmp;
}

// 0x140088440: string::_M_construct(const char* beg, const char* end)
void sub_140088440(char* s, const char* beg, const char* end) {
    u64 len = static_cast<u64>(end - beg);
    u64 tmp = len;
    char* d;
    if (len > 0xf) {
        d = static_cast<char*>(sub_140ad2550(s, &tmp, 0));
        F<char*>(s, 0) = d;
        F<u64>(s, 0x10) = tmp;
    } else {
        d = F<char*>(s, 0);
        if (len == 1) {
            *d = *beg;
            u64 l = tmp;
            F<char*>(s, 0)[l] = 0;
            F<u64>(s, 8) = l;
            return;
        }
        if (len == 0) {
            d[len] = 0;
            F<u64>(s, 8) = len;
            return;
        }
    }
    std::memcpy(d, beg, len);
    u64 l = tmp;
    F<char*>(s, 0)[l] = 0;
    F<u64>(s, 8) = l;
}

// --- tracked-object variant ------------------------------------------------------
// 0x140088570: ~variant<weak_ptr<trackable_pointee>, weak_ptr<void>, foreign_void_weak_ptr>
void sub_140088570(void* v) noexcept { VariantDestroyInline(v); }

namespace {
inline void DestroyOldVariants(char* st, char* fin) noexcept {
    for (char* p = st; p != fin; p += 0x18) VariantDestroyInline(p);
}
inline void DeleteNoexcept(void* p, u64 n) noexcept { sub_140af1ff0(p, n); }
}  // namespace

// 0x140088600: vector<variant>::emplace_back(variant&& (which 0)) incl. _M_realloc_append
void sub_140088600(u64* v, char* val) {
    char* fin = reinterpret_cast<char*>(v[1]);
    char* cap_end = reinterpret_cast<char*>(v[2]);
    if (fin != cap_end) {
        u64 a = F<u64>(val, 8);
        u64 b = F<u64>(val, 0x10);
        F<u64>(val, 8) = 0;
        F<u64>(val, 0x10) = 0;
        F<i32>(fin, 0) = 0;
        F<u64>(fin, 8) = a;
        F<u64>(fin, 0x10) = b;
        v[1] = reinterpret_cast<u64>(fin + 0x18);
        return;
    }
    char* st = reinterpret_cast<char*>(v[0]);
    i64 bytes = fin - st;
    u64 n = static_cast<u64>(bytes >> 3) * 0xaaaaaaaaaaaaaaabull;
    if (n == 0x555555555555555ull) sub_140b99a30(GB_GP(const char, 0x140bc2859));
    u64 add = n != 0 ? n : 1;
    u64 nc = add + n;
    if (nc > 0x555555555555555ull) nc = 0x555555555555555ull;
    u64 nbytes = nc * 0x18;
    char* ns = static_cast<char*>(sub_140af2030(nbytes));
    u64 a = F<u64>(val, 8);
    u64 b = F<u64>(val, 0x10);
    F<u64>(val, 8) = 0;
    F<u64>(val, 0x10) = 0;
    char* slot = ns + bytes;
    F<i32>(slot, 0) = 0;
    F<u64>(slot, 8) = a;
    F<u64>(slot, 0x10) = b;
    char* nfin;
    if (fin == st) {
        nfin = ns + 0x18;
    } else {
        char* d = ns;
        char* s = st;
        try {
            for (;;) {
                i32 w = F<i32>(s, 0);
                i32 which = w ^ (w >> 31);
                if (which == 2) {
                    void* o = F<void*>(s, 8);
                    void* c = GB_VCALL(void*(void*), o, 0x20)(o);
                    w = F<i32>(s, 0);
                    F<void*>(d, 8) = c;
                    F<i32>(d, 0) = w ^ (w >> 31);
                } else {
                    i32 out_which;
                    void* pn;
                    if (which == 1) {
                        F<u64>(d, 8) = F<u64>(s, 8);
                        pn = F<void*>(s, 0x10);
                        F<void*>(d, 0x10) = pn;
                        out_which = 1;
                    } else {
                        out_which = 0;
                        u64 px = F<u64>(s, 8);
                        pn = F<void*>(s, 0x10);
                        F<u64>(d, 8) = px;
                        F<void*>(d, 0x10) = pn;
                    }
                    if (pn != nullptr) {
                        __atomic_add_fetch(&F<i32>(pn, 0xc), 1, __ATOMIC_ACQ_REL);
                        w = F<i32>(s, 0);
                        out_which = w ^ (w >> 31);
                    }
                    F<i32>(d, 0) = out_which;
                }
                s += 0x18;
                if (s == fin) break;
                d += 0x18;
            }
        } catch (...) {
            for (char* q = ns; q != d; q += 0x18) sub_140088570(q);
            sub_140088570(slot);
            sub_140af1ff0(ns, nbytes);
            throw;
        }
        DestroyOldVariants(st, fin);
        cap_end = reinterpret_cast<char*>(v[2]);
        nfin = d + 0x30;
    }
    if (st != nullptr) DeleteNoexcept(st, static_cast<u64>(cap_end - st));
    v[0] = reinterpret_cast<u64>(ns);
    v[1] = reinterpret_cast<u64>(nfin);
    v[2] = reinterpret_cast<u64>(ns + nbytes);
}

namespace {
// auto_buffer<shared_ptr<void>, store_n_objects<10>> old-storage teardown
// (reverse element destruction, free when heap allocated).
inline u64 AutoBufferReleaseOld(char* lock, char* ob, u64 size) noexcept {
    if (ob == nullptr) return size;
    if (size != 0) {
        std::uintptr_t lo = reinterpret_cast<std::uintptr_t>(ob) - 0x10;
        std::uintptr_t e = reinterpret_cast<std::uintptr_t>(ob) + (size - 1) * 0x10;
        while (lo < e) {
            void* pn = F<void*>(reinterpret_cast<void*>(e), 8);
            if (pn != nullptr && __atomic_sub_fetch(&F<i32>(pn, 8), 1, __ATOMIC_ACQ_REL) == 0) {
                GB_VCALL(void(void*), pn, 0x10)(pn);
                sub_140001ae0(pn);
            }
            e -= 0x10;
        }
        ob = F<char*>(lock, 0xa8);
    }
    u64 cap = F<u64>(lock, 0xa0);
    if (cap > 0xa) sub_140af1ff0(ob, cap << 4);
    return F<u64>(lock, 0xb0);
}
}  // namespace

// 0x1400888e0: connection_body_base::dec_slot_refcount(garbage_collecting_lock&):
// at zero, lock.add_trash(release_slot()) - push_back into the lock's
// auto_buffer<shared_ptr<void>, store_n_objects<10>> (+0 inline storage,
// +0xa0 capacity, +0xa8 buffer, +0xb0 size).
void sub_1400888e0(char* self, char* lock) {
    if (--F<i32>(self, 0x1c) != 0) return;
    struct {
        void* px;
        void* pn;
    } tmp;
    GB_VCALL(void(void*, void*), self, 0x28)(&tmp, self);
    try {
        u64 size = F<u64>(lock, 0xb0);
        char* buf;
        if (size == F<u64>(lock, 0xa0)) {
            u64 need = size + 1;
            if (size < need) {
                u64 nc = size * 4;
                if (nc < need) nc = need;
                char* nb = lock;
                if (nc > 0xa) {
                    if ((nc >> 59) != 0) {
                        if ((nc >> 60) != 0) sub_140b99880();
                        sub_140b99840();
                    }
                    nb = static_cast<char*>(sub_140af2030(nc << 4));
                }
                char* ob = F<char*>(lock, 0xa8);
                char* oe = ob + (size << 4);
                if (ob != oe) {
                    char* d = nb;
                    for (char* s = ob; s != oe; s += 0x10, d += 0x10) {
                        F<void*>(d, 0) = F<void*>(s, 0);
                        void* pn = F<void*>(s, 8);
                        F<void*>(d, 8) = pn;
                        if (pn != nullptr) __atomic_add_fetch(&F<i32>(pn, 8), 1, __ATOMIC_ACQ_REL);
                    }
                    ob = F<char*>(lock, 0xa8);
                    size = F<u64>(lock, 0xb0);
                }
                size = AutoBufferReleaseOld(lock, ob, size);
                F<char*>(lock, 0xa8) = nb;
                F<u64>(lock, 0xa0) = nc;
                buf = nb;
            } else {
                buf = F<char*>(lock, 0xa8);
            }
        } else {
            buf = F<char*>(lock, 0xa8);
        }
        char* e = buf + (size << 4);
        F<void*>(e, 0) = tmp.px;
        F<void*>(e, 8) = tmp.pn;
        if (tmp.pn != nullptr) {
            __atomic_add_fetch(&F<i32>(tmp.pn, 8), 1, __ATOMIC_ACQ_REL);
            size = F<u64>(lock, 0xb0);
        }
        F<u64>(lock, 0xb0) = size + 1;
    } catch (...) {
        if (tmp.pn != nullptr) sub_140001a90(tmp.pn);
        throw;
    }
    if (tmp.pn != nullptr) ReleaseNoexcept(tmp.pn);
}

}  // namespace gt::options

GB_HOOK(0x140084b10, gt::options::sub_140084b10)
GB_HOOK(0x140084e90, gt::options::sub_140084e90)
GB_HOOK(0x140085210, gt::options::sub_140085210)
GB_HOOK(0x140085590, gt::options::sub_140085590)
GB_HOOK(0x140085910, gt::options::sub_140085910)
GB_HOOK(0x1400859a0, gt::options::sub_1400859a0)
GB_HOOK(0x140085a30, gt::options::sub_140085a30)
GB_HOOK(0x140085af0, gt::options::sub_140085af0)
GB_HOOK(0x140085c80, gt::options::sub_140085c80)
GB_HOOK(0x140085fd0, gt::options::sub_140085fd0)
GB_HOOK(0x1400860b0, gt::options::sub_1400860b0)
GB_HOOK(0x1400863e0, gt::options::sub_1400863e0)
GB_HOOK(0x140086720, gt::options::sub_140086720)
GB_HOOK(0x140086800, gt::options::sub_140086800)
GB_HOOK(0x1400868e0, gt::options::sub_1400868e0)
GB_HOOK(0x140086b00, gt::options::sub_140086b00)
GB_HOOK(0x140086ca0, gt::options::sub_140086ca0)
GB_HOOK(0x140086de0, gt::options::sub_140086de0)
GB_HOOK(0x140086fe0, gt::options::sub_140086fe0)
GB_HOOK(0x1400870c0, gt::options::sub_1400870c0)
GB_HOOK(0x1400871a0, gt::options::sub_1400871a0)
GB_HOOK(0x140087280, gt::options::sub_140087280)
GB_HOOK(0x140087360, gt::options::sub_140087360)
GB_HOOK(0x140087440, gt::options::sub_140087440)
GB_HOOK(0x1400875e0, gt::options::sub_1400875e0)
GB_HOOK(0x1400879c0, gt::options::sub_1400879c0)
GB_HOOK(0x140087ab0, gt::options::sub_140087ab0)
GB_HOOK(0x140087b90, gt::options::sub_140087b90)
GB_HOOK(0x140087ce0, gt::options::sub_140087ce0)
GB_HOOK(0x140087e30, gt::options::sub_140087e30)
GB_HOOK(0x140087fa0, gt::options::sub_140087fa0)
GB_HOOK(0x140088060, gt::options::sub_140088060)
GB_HOOK(0x1400880d0, gt::options::sub_1400880d0)
GB_HOOK(0x140088170, gt::options::sub_140088170)
GB_HOOK(0x140088230, gt::options::sub_140088230)
GB_HOOK(0x1400883a0, gt::options::sub_1400883a0)
GB_HOOK(0x140088440, gt::options::sub_140088440)
GB_HOOK(0x140088570, gt::options::sub_140088570)
GB_HOOK(0x140088600, gt::options::sub_140088600)
GB_HOOK(0x1400888e0, gt::options::sub_1400888e0)
