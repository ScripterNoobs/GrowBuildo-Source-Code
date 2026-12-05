// Batch gt-0251 (index 250), part 2: the large NativeWorldParticles member
// functions of 0x1403838b0..0x14038afbb (emitter map operator[], per-frame
// update passes, the string-keyed parameter map lookup and the destructor).
//
// Translated from out/cache/text.dis (Hex-Rays output only as a hint).
// Inlined libstdc++ containers are written out by hand with the same external
// calls as the original: std::_Rb_tree_increment (0x140aec260),
// std::_Rb_tree_decrement (0x140aec1b0), _Rb_tree_insert_and_rebalance
// (0x140aecde0); std::function objects are handled through their raw
// {storage[2], manager, invoker} layout (GCC: op 2 clone, op 3 destroy).
//
// Layout notes (NativeWorldParticles, opaque, offsets only):
//  +0x568 .. +0x760  std::function members (destroyed in the destructor)
//  +0x708            WorldRenderer-ish owner (map<u32, X*> at +0x388, getter
//                    0x14035cb50 returns a slot holding a back pointer)
//  +0x710            emitter list (count i32 +0x40, token u64 +0xd0,
//                    std::function members at +0x70 and +0x90)
//  +0xa60            std::map<std::string, ParamEntry> (header +0xa68,
//                    root +0xa70, leftmost +0xa78, rightmost +0xa80,
//                    size +0xa88); node 0x68 bytes, value at +0x40
//  +0xd40            u64 counter reset by the update passes
//  +0xd48            std::function (mgr +0xd58, inv +0xd60)
//  +0xd68            std::map<u64, Emitter*> (header +0xd70, root +0xd78,
//                    leftmost +0xd80, rightmost +0xd88, size +0xd90);
//                    node 0x30 bytes, key +0x20, value +0x28; Emitter is
//                    0x1c8 bytes, destructor 0x1401cddf0
//  +0xd98            owned 0x298-byte object (destructor 0x1407c2280)
#include <cstddef>
#include <bit>
#include <cstdint>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                  // operator new
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
void sub_140af2760(void* e, void* ti, void* dtor);        // __cxa_throw
void sub_140ac6080(void* e, const char* msg);             // std::runtime_error(const char*)
void sub_140aa9330(void* e, const char* msg);             // std::out_of_range(const char*)
void sub_140b99cb0();                                     // std::__throw_bad_function_call
char* sub_140aec260(char* node);                          // _Rb_tree_increment
char* sub_140aec1b0(char* node);                          // _Rb_tree_decrement
void sub_140aecde0(bool left, char* node, char* parent, char* header);  // insert_and_rebalance
int sub_14017e280(const char* a, std::uint64_t an, const char* b, std::uint64_t bn);  // string compare

// original code
void sub_140382e20(void* node);                           // map<u64,Emitter*>::_M_erase
void sub_140382820(void* node);                           // map<string,ParamEntry>::_M_erase
void sub_140382670(void* node);
void sub_140382bf0(void* node);
void sub_1401cddf0(void* emitter);                        // Emitter destructor
void sub_140381840(void* bundle, void* self);             // builds the 0x130 callback bundle
void sub_140b7edf0(void* bundle);                         // destroys the callback bundle
void* sub_1407e4680(void* list, std::uint32_t i);
char* sub_1407e4750(void* list, std::uint32_t i, std::uint64_t ctx);
void sub_140770830(void* e, void* v);
void sub_1407aa060(void* r, std::uint32_t token, std::uint64_t ctx);
void sub_1400883a0(void* str, const char* data, std::uint64_t len);  // string construct
void sub_14038fea0(void* out, void* tree, const char* data, std::uint64_t len);  // get_insert_unique_pos
std::uint64_t sub_14035d480(void* owner, std::uint32_t token);
void sub_140383160(void* out, void* self);                // builds a pair of std::function
void sub_14002e760(void* pair);                           // destroys that pair
void sub_1407c2280(void* p);
void** sub_14035cb50(void* owner);
void sub_14009d8d0(void* p);
void sub_140284ee0(void* p);
void sub_1407ab180(void* ctx, std::uint32_t handle);
void sub_1407a7ee0(void* p, std::uint64_t off, std::uint32_t v);
void sub_1407a9ba0(void* p, std::uint64_t off, std::uint32_t v);
void sub_1407aa8c0(void* p);
std::uint64_t sub_1401c0660(void* self);
// used by the per-frame update 0x140384170
std::uint32_t sub_14073e870(const void* p);               // raw 32-bit load
std::uint32_t sub_1407a7e70(void* p, std::uint64_t off);
void* sub_1407a99f0(std::uint32_t id, void* ctx);
float sub_1407a9ab0(std::uint32_t id, void* ctx);
std::int32_t sub_1407a9c20(void* sys, std::uint32_t z, void* pos, float f, std::uint32_t flag, void* ctx);
void sub_140787fe0(float h, float s, float v, std::int32_t* r, std::int32_t* g, std::int32_t* b);
void sub_1407a8ec0(void* em);
void sub_1407b0cd0(void* obj, void* frame);
void sub_14076ab00(void* e, std::uint32_t v, void* fn, void* list);
void sub_140241d40(void* node);
void sub_140241ef0(void* node);
void sub_1402420a0(void* node);
void sub_14019cca0(void* t);
float gb_acosf(float) __asm__("acosf");
float gb_sinf(float) __asm__("sinf");

// CRT import thunks under non-builtin names (no inline expansion)
int gb_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* gb_memset(void* p, int c, std::uint64_t n) __asm__("memset");
}

namespace gt::world {
namespace {

template <typename T>
inline T& F(void* p, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

using Mgr = std::uint64_t (*)(void*, void*, std::int32_t);

struct Fn {
    void* storage[2];
    Mgr mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

inline void FnDestroy(Fn& f) noexcept {
    if (f.mgr != nullptr) f.mgr(&f, &f, 3);
}

// Temporary std::function: destroyed at scope end (also on unwind).
struct FnTemp {
    Fn f{};
    ~FnTemp() { FnDestroy(f); }
};

inline void FnSwapInto(Fn& dst, Fn& t, Mgr m, void* inv) {
    void* s0 = dst.storage[0];
    void* s1 = dst.storage[1];
    dst.storage[0] = t.storage[0];
    dst.storage[1] = t.storage[1];
    t.storage[0] = s0;
    t.storage[1] = s1;
    t.mgr = dst.mgr;
    dst.mgr = m;
    t.inv = dst.inv;
    dst.inv = inv;
}

// dst = src  (std::function copy-assignment: function(src).swap(dst)).
inline void FnCopyAssign(Fn& dst, Fn& src) {
    FnTemp tmp;
    Mgr m = nullptr;
    void* inv = nullptr;
    if (src.mgr != nullptr) {
        src.mgr(&tmp.f, &src, 2);
        m = src.mgr;
        inv = src.inv;
    }
    FnSwapInto(dst, tmp.f, m, inv);
}

// Same, but the original elides the destroy call for one known trivial
// manager (inlined no-op manager body).
inline void FnCopyAssignSkip(Fn& dst, Fn& src, Mgr trivial) {
    Fn tmp{};
    struct Guard {
        Fn* f;
        ~Guard() {
            if (f != nullptr) FnDestroy(*f);
        }
    } g{&tmp};
    Mgr m = nullptr;
    void* inv = nullptr;
    if (src.mgr != nullptr) {
        src.mgr(&tmp, &src, 2);
        m = src.mgr;
        inv = src.inv;
    }
    g.f = nullptr;
    FnSwapInto(dst, tmp, m, inv);
    if (tmp.mgr != nullptr && tmp.mgr != trivial) tmp.mgr(&tmp, &tmp, 3);
}

// dst = std::move(src)
inline void FnMoveAssign(Fn& dst, Fn& src) noexcept {
    Fn t{};
    void* inv = src.inv;
    if (src.mgr != nullptr) {
        t.storage[0] = src.storage[0];
        t.storage[1] = src.storage[1];
        t.mgr = src.mgr;
        src.mgr = nullptr;
        src.inv = nullptr;
    }
    FnSwapInto(dst, t, t.mgr, inv);
    FnDestroy(t);
}

// dst = lambda{c0}  (locally stored functor)
inline void FnAssignLocal(Fn& dst, void* c0, Mgr m, void* inv) noexcept {
    Fn t{};
    t.storage[0] = c0;
    FnSwapInto(dst, t, m, inv);
    FnDestroy(t);
}

// The 0x130-byte callback bundle built by 0x140381840.
struct Bundle {
    std::uint64_t ctx;   // +0x00, passed to 0x1407e4750 / 0x1407aa060
    std::uint64_t q8;
    Fn f[9];             // +0x10 + 0x20*k
};
static_assert(sizeof(Bundle) == 0x130);

struct BundleGuard {
    Bundle* b;
    ~BundleGuard() {
        if (b != nullptr) sub_140b7edf0(b);
    }
};

inline void BundleDestroyInline(Bundle& b) noexcept {
    for (int k = 8; k >= 0; --k) FnDestroy(b.f[k]);
}

struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(0x10);
    ExcFreeGuard g{e};
    sub_140ac6080(e, msg);
    g.e = nullptr;
    sub_140af2760(e, *GB_GP(void*, 0x140d06aa0), GB_GP(void, 0x140ac61e0));
    __builtin_unreachable();
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(0x10);
    ExcFreeGuard g{e};
    sub_140aa9330(e, msg);
    g.e = nullptr;
    sub_140af2760(e, *GB_GP(void*, 0x140d06a60), GB_GP(void, 0x140aa9490));
    __builtin_unreachable();
}

// The original stores to absolute address 0x34 and executes ud2 where a
// map lookup that the compiler proved must succeed fails (dereference of
// end()); keep the same fault.
[[noreturn]] inline void NullFault() {
    std::uintptr_t a = 0x34;
    __asm__("" : "+r"(a));  // opaque absolute address (no relocation, no folding)
    *reinterpret_cast<volatile std::int32_t*>(a) = 0;
    __builtin_trap();
}

// std::map<u64, Emitter*>::_M_erase(root) as inlined (right recursion via
// 0x140382e20, left iteration).
inline void EraseEmitterNodes(char* x) noexcept {
    while (x != nullptr) {
        sub_140382e20(F<void*>(x, 0x18));
        char* val = F<char*>(x, 0x28);
        char* left = F<char*>(x, 0x10);
        if (val != nullptr) {
            sub_1401cddf0(val);
            sub_140af1ff0(val, 0x1c8);
        }
        sub_140af1ff0(x, 0x30);
        x = left;
    }
}

// Copy the per-emitter u32 from this->+0xd68 map entries into the owner's
// map<u32, X*> (+0x708 -> +0x388), see 0x140385ca0.
inline void SyncEmitterSlots(char* self) {
    char* hdr = self + 0xd70;
    char* it = F<char*>(self, 0xd80);
    if (it == hdr) return;
    char* owner = F<char*>(self, 0x708);
    std::uint32_t key = F<std::uint32_t>(it, 0x20);
    char* root = F<char*>(owner, 0x390);
    char* ohdr = owner + 0x388;
    if (root == nullptr) NullFault();
    for (;;) {
        char* y = ohdr;
        char* x = root;
        do {
            if (F<std::uint32_t>(x, 0x20) < key) {
                x = F<char*>(x, 0x18);
            } else {
                y = x;
                x = F<char*>(x, 0x10);
            }
        } while (x != nullptr);
        if (y == ohdr) NullFault();
        if (key < F<std::uint32_t>(y, 0x20)) NullFault();
        std::uint32_t v = *F<std::uint32_t*>(F<char*>(it, 0x28), 8);
        F<std::uint32_t>(F<char*>(y, 0x28), 0x34) = v;
        it = sub_140aec260(it);
        if (it == hdr) return;
        key = F<std::uint32_t>(it, 0x20);
    }
}

using InvFlag = void (*)(Fn*, void*, bool*);
using InvTok = void (*)(Fn*, void*, std::uint64_t*);
using InvGet = void* (*)(Fn*, std::uint64_t*);

// inlined basic_string::compare
inline int StrCmp(const char* a, std::uint64_t an, const char* b, std::uint64_t bn) {
    std::uint64_t n = bn < an ? bn : an;
    if (n != 0) {
        int r = gb_memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(an - bn);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000LL) return -0x7fffffff - 1;
    return static_cast<std::int32_t>(d);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403838b0: std::map<u64, Emitter*> operator[] on +0xd68 with lazy
// creation and wiring of the Emitter (0x1c8 bytes).
char* sub_1403838b0(char* self, std::uint64_t key) {
    if ((key >> 32) != 0) ThrowOutOfRange(GB_GP(const char, 0x140c31ad8));

    char* hdr = self + 0xd70;
    char* root = F<char*>(self, 0xd78);
    char* pos = hdr;
    for (char* x = root; x != nullptr;) {
        if (F<std::uint64_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            pos = x;
            x = F<char*>(x, 0x10);
        }
    }

    if (pos == hdr || key < F<std::uint64_t>(pos, 0x20)) {
        char* node = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint64_t>(node, 0x20) = key;
        F<std::uint64_t>(node, 0x28) = 0;

        // _M_get_insert_hint_unique_pos(pos, key) -> (ix, parent)
        char* ix = nullptr;
        char* parent = nullptr;
        bool unique = false;
        char* const leftmost = F<char*>(self, 0xd80);
        char* const rightmost = F<char*>(self, 0xd88);
        if (pos == hdr) {
            if (F<std::uint64_t>(self, 0xd90) != 0 && F<std::uint64_t>(rightmost, 0x20) < key) {
                parent = rightmost;
            } else {
                unique = true;
            }
        } else if (key < F<std::uint64_t>(pos, 0x20)) {
            if (pos == leftmost) {
                ix = pos;
                parent = pos;
            } else {
                char* before = sub_140aec1b0(pos);
                if (F<std::uint64_t>(before, 0x20) < key) {
                    if (F<char*>(before, 0x18) == nullptr) {
                        parent = before;
                    } else {
                        ix = pos;
                        parent = pos;
                    }
                } else {
                    unique = true;
                }
            }
        } else if (F<std::uint64_t>(pos, 0x20) < key) {
            if (pos == rightmost) {
                parent = rightmost;
            } else {
                char* after = sub_140aec260(pos);
                if (key < F<std::uint64_t>(after, 0x20)) {
                    if (F<char*>(pos, 0x18) == nullptr) {
                        parent = pos;
                    } else {
                        ix = after;
                        parent = after;
                    }
                } else {
                    unique = true;
                }
            }
        } else {
            ix = pos;
        }
        if (unique) {
            // _M_get_insert_unique_pos(key)
            char* x = root;
            char* y = hdr;
            bool comp = true;
            while (x != nullptr) {
                y = x;
                comp = key < F<std::uint64_t>(x, 0x20);
                x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
            }
            char* j = y;
            bool done = false;
            if (comp) {
                if (j == leftmost) {
                    parent = y;
                    done = true;
                } else {
                    j = sub_140aec1b0(j);
                }
            }
            if (!done) {
                if (F<std::uint64_t>(j, 0x20) < key) {
                    parent = y;
                } else {
                    ix = j;
                }
            }
        }

        if (parent != nullptr) {
            bool left = ix != nullptr || parent == hdr || key < F<std::uint64_t>(parent, 0x20);
            sub_140aecde0(left, node, parent, hdr);
            F<std::uint64_t>(self, 0xd90) += 1;
            pos = node;
        } else {
            sub_140af1ff0(node, 0x30);
            pos = ix;
        }
    }

    char* em = F<char*>(pos, 0x28);
    if (em != nullptr) return em;

    std::uint64_t surface = sub_14035d480(F<void*>(self, 0x708), static_cast<std::uint32_t>(key));
    char* obj = static_cast<char*>(gb_memset(sub_140af2030(0x1c8), 0, 0x1c8));
    F<std::uint64_t>(obj, 0) = key;
    char* old = F<char*>(pos, 0x28);
    F<std::uint64_t>(obj, 8) = surface;
    F<char*>(pos, 0x28) = obj;
    [](char* o) noexcept {
        if (o != nullptr) {
            sub_1401cddf0(o);
            sub_140af1ff0(o, 0x1c8);
        }
    }(old);

    {
        Fn pair[2];
        sub_140383160(pair, self);
        char* e = F<char*>(pos, 0x28);
        FnMoveAssign(F<Fn>(e, 0x10), pair[0]);
        FnMoveAssign(F<Fn>(e, 0x30), pair[1]);
        sub_14002e760(pair);
    }
    {
        char* list = F<char*>(self, 0x710);
        char* e = F<char*>(pos, 0x28);
        FnCopyAssign(F<Fn>(e, 0xd0), F<Fn>(list, 0x90));
    }
    {
        char* list = F<char*>(self, 0x710);
        char* e = F<char*>(pos, 0x28);
        FnCopyAssignSkip(F<Fn>(e, 0xb0), F<Fn>(list, 0x70), GB_FNP(std::uint64_t(void*, void*, std::int32_t), 0x1403fd3b0));
    }
    FnAssignLocal(F<Fn>(F<char*>(pos, 0x28), 0x110), nullptr, *GB_GP(Mgr, 0x140d05da0), *GB_GP(void*, 0x140d05db0));
    FnAssignLocal(F<Fn>(F<char*>(pos, 0x28), 0x130), nullptr, *GB_GP(Mgr, 0x140d05d80), *GB_GP(void*, 0x140d05d90));
    FnAssignLocal(F<Fn>(F<char*>(pos, 0x28), 0xf0), self, *GB_GP(Mgr, 0x140d059f0), *GB_GP(void*, 0x140d05a00));
    {
        char* e = F<char*>(pos, 0x28);
        F<char*>(e, 0x170) = self + 0x568;
        F<char*>(e, 0x1c0) = self + 0xda8;
        FnAssignLocal(F<Fn>(e, 0x150), nullptr, *GB_GP(Mgr, 0x140d06110), *GB_GP(void*, 0x140d06120));
    }
    return F<char*>(pos, 0x28);
}

// ---------------------------------------------------------------------------
// 0x140385a00: rebuild pass (render-context variant).  `cb` is copied into
// bundle slot 5 before walking the emitter list.
void sub_140385a00(char* self, Fn* cb) {
    EraseEmitterNodes(F<char*>(self, 0xd78));
    Mgr m = F<Mgr>(self, 0xd58);
    F<std::uint64_t>(self, 0xd78) = 0;
    F<char*>(self, 0xd80) = self + 0xd70;
    F<char*>(self, 0xd88) = self + 0xd70;
    F<std::uint64_t>(self, 0xd90) = 0;
    F<std::uint64_t>(self, 0xd40) = 0;
    if (m != nullptr) {
        m(self + 0xd48, self + 0xd48, 3);
        F<Mgr>(self, 0xd58) = nullptr;
        F<void*>(self, 0xd60) = nullptr;
    }

    Bundle b;
    sub_140381840(&b, self);
    BundleGuard guard{&b};
    FnCopyAssign(b.f[5], *cb);

    char* list = F<char*>(self, 0x710);
    if (F<std::int32_t>(list, 0x40) > 0) {
        std::int32_t i = 0;
        do {
            std::int32_t* e = static_cast<std::int32_t*>(sub_1407e4680(list, static_cast<std::uint32_t>(i)));
            if (*e == 0xea) {
                std::uint64_t tok = F<std::uint64_t>(list, 0xd0);
                if (b.f[6].mgr != nullptr) {
                    bool flag = true;
                    reinterpret_cast<InvFlag>(b.f[6].inv)(&b.f[6], e, &flag);
                }
                if (b.f[5].mgr != nullptr) {
                    std::uint64_t t = tok;
                    reinterpret_cast<InvTok>(b.f[5].inv)(&b.f[5], e, &t);
                } else {
                    if (b.f[4].mgr == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31bd8));
                    std::uint64_t t = tok;
                    void* r = reinterpret_cast<InvGet>(b.f[4].inv)(&b.f[4], &t);
                    sub_140770830(e, r);
                }
            }
            char* r = sub_1407e4750(list, static_cast<std::uint32_t>(i), b.ctx);
            if (F<std::uint32_t>(r, 0x140) != 0 && F<float>(r, 0x24) > 0.0f && F<std::uint8_t>(r, 0x12d) != 0) {
                std::uint64_t tok = F<std::uint64_t>(list, 0xd0);
                if ((tok >> 32) != 0) ThrowRuntimeError(GB_GP(const char, 0x140c31c08));
                if (b.f[7].mgr != nullptr) {
                    bool flag = true;
                    reinterpret_cast<InvFlag>(b.f[7].inv)(&b.f[7], r, &flag);
                }
                sub_1407aa060(r, static_cast<std::uint32_t>(tok), b.ctx);
            }
            ++i;
        } while (i < F<std::int32_t>(list, 0x40));
    }

    SyncEmitterSlots(self);
    F<std::uint64_t>(self, 0xd40) = 0;
    guard.b = nullptr;
    BundleDestroyInline(b);
}

// ---------------------------------------------------------------------------
// 0x140385f80: rebuild pass (surface variant).  `cb` is copied into the
// member std::function at +0xd48 for the duration of the pass.
void sub_140385f80(char* self, Fn* cb) {
    EraseEmitterNodes(F<char*>(self, 0xd78));
    F<std::uint64_t>(self, 0xd78) = 0;
    F<char*>(self, 0xd80) = self + 0xd70;
    F<char*>(self, 0xd88) = self + 0xd70;
    F<std::uint64_t>(self, 0xd90) = 0;
    FnCopyAssign(F<Fn>(self, 0xd48), *cb);
    F<std::uint64_t>(self, 0xd40) = 0;

    Bundle b;
    sub_140381840(&b, self);
    BundleGuard guard{&b};

    char* list = F<char*>(self, 0x710);
    if (F<std::int32_t>(list, 0x40) > 0) {
        std::int32_t i = 0;
        do {
            std::int32_t* e = static_cast<std::int32_t*>(sub_1407e4680(list, static_cast<std::uint32_t>(i)));
            std::int32_t t = *e;
            if (t != 0 && t != 0x6f && t != 0x7f && t != 0xea) {
                std::uint64_t tok = F<std::uint64_t>(list, 0xd0);
                if (b.f[4].mgr == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31c30));
                std::uint64_t tt = tok;
                void* v = reinterpret_cast<InvGet>(b.f[4].inv)(&b.f[4], &tt);
                if (b.f[6].mgr != nullptr) {
                    bool flag = true;
                    reinterpret_cast<InvFlag>(b.f[6].inv)(&b.f[6], e, &flag);
                }
                sub_140770830(e, v);
            }
            char* r = sub_1407e4750(list, static_cast<std::uint32_t>(i), b.ctx);
            if (F<std::uint32_t>(r, 0x140) != 0 && F<float>(r, 0x24) > 0.0f && F<std::uint8_t>(r, 0x12d) == 0) {
                std::uint64_t tok = F<std::uint64_t>(list, 0xd0);
                if ((tok >> 32) != 0) ThrowRuntimeError(GB_GP(const char, 0x140c31c58));
                if (b.f[7].mgr != nullptr) {
                    bool flag = true;
                    reinterpret_cast<InvFlag>(b.f[7].inv)(&b.f[7], r, &flag);
                }
                sub_1407aa060(r, static_cast<std::uint32_t>(tok), b.ctx);
            }
            ++i;
        } while (i < F<std::int32_t>(list, 0x40));
    }

    SyncEmitterSlots(self);
    Mgr m = F<Mgr>(self, 0xd58);
    F<std::uint64_t>(self, 0xd40) = 0;
    if (m != nullptr) {
        m(self + 0xd48, self + 0xd48, 3);
        F<Mgr>(self, 0xd58) = nullptr;
        F<void*>(self, 0xd60) = nullptr;
    }
    guard.b = nullptr;
    BundleDestroyInline(b);
}

// ---------------------------------------------------------------------------
// 0x140384170: per-frame particle update.  Resets the owned 0x298-byte
// renderer state (+0xd98), then advances every live emitter of the list at
// +0x710 (position/velocity/colour/rotation easing) and finally refreshes the
// 32 frame-pool objects.
namespace {

inline float Ld(const void* p) { return std::bit_cast<float>(sub_14073e870(p)); }
inline std::uint32_t Bits(float f) { return std::bit_cast<std::uint32_t>(f); }
inline void St(char* em, std::uint64_t off, float f) { sub_1407a9ba0(em, off, Bits(f)); }
inline float MaxSS(float a, float b) { return a > b ? a : b; }  // maxss a, b
inline std::int32_t Cvtt(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }

// std::map<K,V> move-assignment as inlined: erase(dst), reset the dst
// header, steal src's tree if non-empty.  `dst`/`src` point at the map
// object (compare slot +0, header +8, size +0x28).
inline void MapMoveAssign(char* dst, char* src, void (*erase)(void*)) {
    erase(F<void*>(dst, 0x10));
    char* hdr = dst + 0x08;
    F<std::uint64_t>(dst, 0x10) = 0;
    F<char*>(dst, 0x18) = hdr;
    F<char*>(dst, 0x20) = hdr;
    char* root = F<char*>(src, 0x10);
    F<std::uint64_t>(dst, 0x28) = 0;
    if (root != nullptr) {
        F<std::int32_t>(dst, 0x08) = F<std::int32_t>(src, 0x08);
        F<char*>(dst, 0x10) = root;
        F<char*>(dst, 0x18) = F<char*>(src, 0x18);
        F<char*>(dst, 0x20) = F<char*>(src, 0x20);
        F<char*>(root, 0x08) = hdr;
        F<std::uint64_t>(dst, 0x28) = F<std::uint64_t>(src, 0x28);
        F<std::uint64_t>(src, 0x28) = 0;
        F<char*>(src, 0x10) = nullptr;
        F<char*>(src, 0x18) = src + 0x08;
        F<char*>(src, 0x20) = src + 0x08;
    }
}

// acos of the normalised x component of (x=+0x14c, y=+0x150) as inlined.
inline float HeadingAcos(char* em) {
    float p = Ld(em + 0x150);
    float q = Ld(em + 0x14c);
    float num = 0.0f * p;
    float pp = p * p;
    num = num + q;
    float d = q * q;
    d = d + pp;
    d = __builtin_sqrtf(d);
    num = num / d;
    return gb_acosf(num);
}

using InvRef = void (*)(Fn*, void*);
using InvU32 = std::uint32_t (*)(Fn*);
using InvPtr = std::int32_t* (*)(Fn*);

}  // namespace

void sub_140384170(char* self) {
    char* r = F<char*>(self, 0xd98);
    if (r != nullptr) {
        char** beg = F<char**>(r, 0x260);
        char** end = F<char**>(r, 0x268);
        F<std::uint8_t>(r, 0x290) = 0;
        if (beg != end) {
            for (char** it = beg; it != end; ++it) {
                char* o = *it;
                if (o == nullptr) continue;
                auto del = GB_VCALL(void(void*), o, 8);
                if (del == GB_FNP(void(void*), 0x1401d02e0)) {
                    // inlined deleting destructor of the 0xd0-byte record
                    char* v = F<char*>(o, 0x70);
                    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<char*>(o, 0x80) - v));
                    static constexpr std::ptrdiff_t kStr[] = {0x50, 0x30, 0x10};
                    for (std::ptrdiff_t so : kStr) {
                        char* s = F<char*>(o, so);
                        if (s != o + so + 0x10) sub_140af1ff0(s, F<std::uint64_t>(o, so + 0x10) + 1);
                    }
                    sub_140af1ff0(o, 0xd0);
                } else {
                    del(o);
                }
            }
            F<char**>(r, 0x268) = beg;
        }

        // r->+0x1a8 = T{} (default-constructed 0xb8-byte state: std::function
        // +0, three std::maps at +0x20/+0x50/+0x80, u64 +0xb0), then ~T via
        // 0x14019cca0.
        alignas(16) unsigned char tbuf[0xb8];
        char* t = reinterpret_cast<char*>(tbuf);
        for (std::size_t k = 0; k < sizeof(tbuf); k += 8) F<std::uint64_t>(t, static_cast<std::ptrdiff_t>(k)) = 0;
        F<char*>(t, 0x38) = t + 0x28;
        F<char*>(t, 0x40) = t + 0x28;
        F<char*>(t, 0x68) = t + 0x58;
        F<char*>(t, 0x70) = t + 0x58;
        F<char*>(t, 0x98) = t + 0x88;
        F<char*>(t, 0xa0) = t + 0x88;
        {
            Fn old = F<Fn>(r, 0x1a8);
            F<Fn>(r, 0x1a8) = Fn{};
            FnDestroy(old);
        }
        MapMoveAssign(r + 0x1c8, t + 0x20, &sub_140241d40);
        MapMoveAssign(r + 0x1f8, t + 0x50, &sub_140241ef0);
        MapMoveAssign(r + 0x228, t + 0x80, &sub_1402420a0);
        F<std::uint64_t>(r, 0x258) = F<std::uint64_t>(t, 0xb0);
        sub_14019cca0(t);
    }

    Bundle b;
    sub_140381840(&b, self);
    BundleGuard guard{&b};

    char* list = F<char*>(self, 0x710);
    if (F<std::int32_t>(list, 0x40) > 0) {
        const float kMs = 1000.0f;
        std::int32_t i = 0;
        do {
            std::int32_t* e = static_cast<std::int32_t*>(sub_1407e4680(list, static_cast<std::uint32_t>(i)));
            if (*e != 0) {
                if (b.f[6].mgr != nullptr) {
                    bool flag = false;
                    reinterpret_cast<InvFlag>(b.f[6].inv)(&b.f[6], e, &flag);
                }
                if (b.f[0].mgr == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31b08));
                std::uint32_t v = reinterpret_cast<InvU32>(b.f[0].inv)(&b.f[0]);
                sub_14076ab00(e, v, &b.f[1], list);
            }
            char* em = sub_1407e4750(list, static_cast<std::uint32_t>(i), b.ctx);
            if (F<std::uint32_t>(em, 0x140) == 0) {
                ++i;
                continue;
            }
            if (b.f[7].mgr != nullptr) {
                bool flag = false;
                reinterpret_cast<InvFlag>(b.f[7].inv)(&b.f[7], em, &flag);
            }
            char* ctx = reinterpret_cast<char*>(b.ctx);
            if (F<Mgr>(ctx, 0x30) == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31b30));
            std::int32_t* timing = F<InvPtr>(ctx, 0x38)(&F<Fn>(ctx, 0x20));
            float dt = static_cast<float>(timing[1]);
            float age = Ld(em + 0x24);
            dt = dt / kMs;
            age = age + dt;
            St(em, 0x24, age);
            float ratio = age;
            ratio = ratio / Ld(em + 0x104);
            std::uint32_t v40 = sub_14073e870(em + 0x40);
            float x9 = std::bit_cast<float>(v40);
            float x8 = Ld(em + 0x44);
            sub_1407a9ba0(em, 0x14c, v40);
            sub_1407a9ba0(em, 0x150, sub_14073e870(em + 0x44));
            if (F<std::uint8_t>(em, 0x54) != 0) {
                x9 = x9 + (Ld(em + 0x48) - x9) * ratio;
                x8 = x8 + (Ld(em + 0x4c) - x8) * ratio;
                St(em, 0x14c, x9);
                St(em, 0x150, x8);
            }
            std::uint16_t f_d0 = F<std::uint16_t>(em, 0xd0);
            if (static_cast<std::uint8_t>(f_d0) != 0) {
                St(em, 0x14c, Ld(em + 0xc8) * age + x9);
                St(em, 0x150, age * Ld(em + 0xcc) + x8);
            }
            std::uint32_t v58 = sub_14073e870(em + 0x58);
            sub_1407a9ba0(em, 0x18, v58);
            if (F<std::uint8_t>(em, 0x64) != 0 && f_d0 <= 0xff) {
                float a = std::bit_cast<float>(v58);
                St(em, 0x18, (Ld(em + 0x5c) - a) * ratio + a);
            }

            std::uint32_t v88 = sub_14073e870(em + 0x88);
            x8 = std::bit_cast<float>(v88);
            float x6 = Ld(em + 0x8c);
            sub_1407a9ba0(em, 0x154, v88);
            sub_1407a9ba0(em, 0x158, sub_14073e870(em + 0x8c));
            if (F<std::uint8_t>(em, 0x9c) != 0) {
                x8 = x8 + (Ld(em + 0x90) - x8) * ratio;
                x6 = x6 + (Ld(em + 0x94) - x6) * ratio;
                St(em, 0x154, x8);
                St(em, 0x158, x6);
            }
            if (F<std::uint8_t>(em, 0xd8) != 0) {
                float hiA = Ld(em + 0xe0);
                float hiB = Ld(em + 0xdc);
                float k = sub_1407a9ab0(sub_14073e870(em + 0xfc), ctx);
                float c154 = Ld(em + 0x154);
                x8 = x8 - hiB;
                float c12 = c154 - (Ld(em + 0x88) - k) * x8;
                St(em, 0x154, c12);
                float c158 = Ld(em + 0x158);
                x6 = x6 - hiA;
                x6 = x6 * (Ld(em + 0x8c) - k);
                float c8 = c158 - x6;
                St(em, 0x158, c8);
                std::uint32_t h = sub_14073e870(em + 0xdc);
                if (std::bit_cast<float>(h) > c12) sub_1407a9ba0(em, 0x154, h);
                std::uint32_t g = sub_14073e870(em + 0xe0);
                if (std::bit_cast<float>(g) > c8) sub_1407a9ba0(em, 0x158, g);
            }

            sub_1407a9ba0(em, 0x16c, sub_14073e870(em + 0x68));
            if (F<std::uint8_t>(em, 0x74) != 0) {
                float a = Ld(em + 0x68);
                St(em, 0x16c, (Ld(em + 0x6c) - a) * ratio + a);
            }
            sub_1407a9ba0(em, 0x168, sub_14073e870(em + 0xa0));
            if (F<std::uint8_t>(em, 0xa8) != 0) {
                float a = Ld(em + 0xa0);
                St(em, 0x168, (Ld(em + 0xa4) - a) * ratio + a);
            }
            if (F<std::uint8_t>(em, 0xe4) != 0) {
                float ph = static_cast<float>(static_cast<std::int32_t>(sub_14073e870(em + 0x144)));
                float per = static_cast<float>(static_cast<std::int32_t>(sub_14073e870(em + 0xfc)));
                ph = ph / per;
                float arg = ph + ph;
                arg = arg * std::bit_cast<float>(0x40490fdbu);  // pi
                arg = arg + std::bit_cast<float>(0x4096cbe4u);  // 3*pi/2
                float s = gb_sinf(arg);
                float a = s * 0.5f + 0.5f;
                St(em, 0x168, a);
                std::uint32_t lo = sub_14073e870(em + 0xe8);
                if (std::bit_cast<float>(lo) > a) sub_1407a9ba0(em, 0x168, lo);
                std::uint32_t cur = sub_14073e870(em + 0x144);
                float ms = dt * kMs;
                std::int32_t n;
                if (ms >= 2147483648.0f) {
                    n = 0x7fffffff;
                } else if (-2147483648.0f >= ms) {
                    n = static_cast<std::int32_t>(0x80000000u);
                } else {
                    n = Cvtt(ms);
                }
                sub_1407a9ba0(em, 0x144, static_cast<std::uint32_t>(n) + cur);
            }

            x9 = Ld(em + 0xac);
            x8 = Ld(em + 0xb0);
            x6 = Ld(em + 0xb4);
            if (F<std::uint8_t>(em, 0xc4) != 0) {
                x6 = x6 + (Ld(em + 0xc0) - x6) * ratio;
                x8 = x8 + (Ld(em + 0xbc) - x8) * ratio;
                x9 = x9 + (Ld(em + 0xb8) - x9) * ratio;
            }
            if (F<std::uint8_t>(em, 0xec) != 0) {
                float x11 = x8;
                float p = Ld(em + 0xf4);
                float q = Ld(em + 0xf8);
                float rr = Ld(em + 0xf0);
                x11 = x11 - p;
                float k14 = sub_1407a9ab0(sub_14073e870(em + 0xfc), ctx);
                float x13 = x9;
                float r2 = Ld(em + 0xf0);
                x13 = x13 - rr;
                float k12 = sub_1407a9ab0(sub_14073e870(em + 0xfc), ctx);
                float p2 = Ld(em + 0xf4);
                float k1 = sub_1407a9ab0(sub_14073e870(em + 0xfc), ctx);
                float x3 = x9;
                float x4 = x8;
                float t2 = (1.0f - k14) * x13;
                x3 = x3 - t2;
                float t0 = 1.0f - k1;
                float t2b = 1.0f - k12;
                x9 = MaxSS(r2, x3);
                t2b = t2b * x11;
                x4 = x4 - t2b;
                float t2c = (x6 - q) * t0;
                x8 = MaxSS(p2, x4);
                x6 = x6 - t2c;
                x6 = MaxSS(Ld(em + 0xf8), x6);
            }
            St(em, 0x15c, x9);
            St(em, 0x160, x8);
            St(em, 0x164, x6);
            if (F<std::uint8_t>(em, 0x100) != 0) {
                float h = sub_1407a9ab0(10000, ctx);
                h = h * 0.5f;
                h = h + 0.5f;
                h = h * 360.0f;
                std::int32_t cr, cg, cb;
                sub_140787fe0(h, 1.0f, 1.0f, &cr, &cg, &cb);
                St(em, 0x15c, static_cast<float>(cr) / 255.0f);
                St(em, 0x160, static_cast<float>(cg) / 255.0f);
                St(em, 0x164, static_cast<float>(cb) / 255.0f);
            }

            char* p130 = em + 0x130;
            std::uint32_t k130 = sub_14073e870(p130);
            if (k130 != 0 && F<std::uint8_t>(em, 0x13c) != 0) {
                void* rec = sub_1407a99f0(k130, ctx);
                float bx = std::bit_cast<float>(sub_1407a7e70(rec, 4));
                bx = bx + std::bit_cast<float>(sub_1407a7e70(rec, 0xc));
                float a24 = Ld(em + 0x24);
                bx = bx + a24 * Ld(em + 0x14c);
                float by = std::bit_cast<float>(sub_1407a7e70(rec, 8));
                by = by + std::bit_cast<float>(sub_1407a7e70(rec, 0x10));
                float b24 = Ld(em + 0x24);
                by = by + b24 * Ld(em + 0x150);
                St(em, 0x108, Ld(em + 0x134) + bx);
                St(em, 0x10c, Ld(em + 0x138) + by);
            } else {
                float vx = Ld(em + 0x14c);
                float px = Ld(em + 0x108);
                St(em, 0x108, px + vx * dt);
                float vy = Ld(em + 0x150);
                float py = Ld(em + 0x10c);
                St(em, 0x10c, py + vy * dt);
            }
            if (F<std::uint8_t>(em, 0xd1) != 0) {
                float deg = 180.0f * HeadingAcos(em);
                deg = deg / std::bit_cast<float>(0x40490fdbu);
                St(em, 0x18, deg);
                float q2 = Ld(em + 0x14c);
                float p2 = Ld(em + 0x150);
                q2 = q2 * 0.0f;
                q2 = q2 - p2;
                if (q2 >= 0.0f) St(em, 0x18, -deg);
            }
            {
                float g18 = Ld(em + 0x18);
                float g16c = Ld(em + 0x16c);
                float g24 = Ld(em + 0x24);
                St(em, 0x18, g16c * g24 + g18);
            }
            std::uint16_t f_11c = F<std::uint16_t>(em, 0x11c);
            std::uint32_t lo11c = f_11c & 0xffu;
            if (lo11c != 0) {
                std::uint32_t w = sub_14073e870(em + 0x118);
                if (w != 0 && (f_11c >> 8) == 0) {
                    void* pp = sub_1407a99f0(w, ctx);
                    std::uint32_t z = sub_1407a7e70(pp, 0x60);
                    if (z == sub_14073e870(em + 0x120)) {
                        sub_1407a7ee0(pp, 4, sub_14073e870(em + 0x108));
                        sub_1407a7ee0(pp, 8, sub_14073e870(em + 0x10c));
                    }
                }
            }
            std::int32_t c7c = static_cast<std::int32_t>(sub_14073e870(em + 0x7c));
            if (c7c > 1) {
                float t84 = Ld(em + 0x84);
                if (0.0f >= t84) {
                    std::int32_t n = static_cast<std::int32_t>(sub_14073e870(em + 0x170) + 1u);
                    if (c7c <= n) n = 0;
                    sub_1407a9ba0(em, 0x170, static_cast<std::uint32_t>(n));
                    sub_1407a9ba0(em, 0x84, sub_14073e870(em + 0x80));
                    t84 = Ld(em + 0x80);
                }
                t84 = t84 - dt;
                St(em, 0x84, t84);
            }
            float a24 = Ld(em + 0x24);
            float life = Ld(em + 0x104);
            bool expired;
            if (a24 >= life) {
                expired = true;
            } else if (F<std::uint8_t>(em, 0x13c) == 0) {
                expired = false;
            } else {
                char* rec = static_cast<char*>(sub_1407a99f0(sub_14073e870(p130), ctx));
                char* rr = F<char*>(rec, 0x160);
                if (rr == nullptr) rr = rec;
                expired = *rr == 0;
            }
            if (!expired) {
                ++i;
                continue;
            }
            if (lo11c != 0 && (f_11c >> 8) != 0) {
                if (F<Mgr>(ctx, 0x290) == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31b58));
                std::uint32_t sid = F<InvU32>(ctx, 0x298)(&F<Fn>(ctx, 0x280));
                char* shdr = ctx + 0x2a8;
                char* sx = F<char*>(ctx, 0x2b0);
                if (sx == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31b88));
                char* sy = shdr;
                do {
                    if (F<std::uint32_t>(sx, 0x20) < sid) {
                        sx = F<char*>(sx, 0x18);
                    } else {
                        sy = sx;
                        sx = F<char*>(sx, 0x10);
                    }
                } while (sx != nullptr);
                if (sy == shdr || sid < F<std::uint32_t>(sy, 0x20)) ThrowRuntimeError(GB_GP(const char, 0x140c31b88));
                char* sys = F<char*>(sy, 0x28);
                if (sys == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c31b88));
                std::uint32_t pos[2];
                pos[0] = sub_14073e870(em + 0x108);
                pos[1] = sub_14073e870(em + 0x10c);
                std::uint32_t z = sub_14073e870(em + 0x120);
                std::int32_t k = sub_1407a9c20(sys, z, pos, 0.0f, F<std::uint8_t>(em, 0x12c), ctx);
                std::uint32_t idx = static_cast<std::uint32_t>(k * 0x15c);
                void* rec = sub_1407a99f0(F<std::uint32_t>(sys, 0x48) + idx, ctx);
                sub_1407a7ee0(rec, 0x58, sub_14073e870(em + 0x124));
                sub_1407a7ee0(rec, 0x5c, sub_14073e870(em + 0x128));
                float deg = 180.0f * HeadingAcos(em);
                idx = idx + F<std::uint32_t>(sys, 0x48);
                deg = deg / std::bit_cast<float>(0x40490fdbu);
                void* rec2 = sub_1407a99f0(idx, ctx);
                float q2 = Ld(em + 0x14c);
                float p2 = Ld(em + 0x150);
                q2 = q2 * 0.0f;
                float d = q2 - p2;
                if (!__builtin_isnan(d) && !(d < 0.0f)) deg = -deg;
                sub_1407a7ee0(rec2, 0x14, Bits(deg));
            }
            ++i;
            sub_1407a8ec0(em);
        } while (i < F<std::int32_t>(list, 0x40));
    }

    std::uint32_t base = 0;
    for (std::uint64_t j = 0; j != 32; ++j) {
        char* ctx = reinterpret_cast<char*>(b.ctx);
        char* x = F<char*>(ctx, 0x310);
        if (x == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c31bb0));
        char* hdr = ctx + 0x308;
        std::uint32_t key = F<std::uint32_t>(list, 0x48);
        char* y = hdr;
        do {
            if (F<std::uint32_t>(x, 0x20) < key) {
                x = F<char*>(x, 0x18);
            } else {
                y = x;
                x = F<char*>(x, 0x10);
            }
        } while (x != nullptr);
        if (y == hdr || key < F<std::uint32_t>(y, 0x20)) ThrowOutOfRange(GB_GP(const char, 0x140c31bb0));
        char** arr = F<char**>(y, 0x28);
        if (arr == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c31bb0));
        char* obj = arr[j];
        if (obj == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c31bb0));
        char* rr = F<char*>(obj, 0x160);
        if (rr == nullptr) rr = obj;
        if (*rr != 0) {
            F<std::uint32_t>(reinterpret_cast<void*>(b.q8), 0x380) = key + base;
            if (b.f[8].mgr != nullptr) reinterpret_cast<InvRef>(b.f[8].inv)(&b.f[8], obj);
            sub_1407b0cd0(obj, reinterpret_cast<void*>(b.q8));
        }
        base += 0x15c;
    }

    guard.b = nullptr;
    BundleDestroyInline(b);
}

// ---------------------------------------------------------------------------
// 0x140386820: invoker of a lambda capturing NativeWorldParticles*:
// map<std::string, ParamEntry>& at +0xa60, operator[](key), then
// entry.flag = 1, entry.value = this->+0x740 std::function<float(const
// std::string&)>(key).  Returns &entry.
char* sub_140386820(char** fn, void* /*unused*/, const char* const* key) {
    char* self = *fn;
    const char* kd = key[0];
    std::uint64_t kl = reinterpret_cast<const std::uint64_t*>(key)[1];
    char* hdr = self + 0xa68;
    char* pos = hdr;
    for (char* x = F<char*>(self, 0xa70); x != nullptr;) {
        if (StrCmp(F<const char*>(x, 0x20), F<std::uint64_t>(x, 0x28), kd, kl) < 0) {
            x = F<char*>(x, 0x18);
        } else {
            pos = x;
            x = F<char*>(x, 0x10);
        }
    }

    char* entry = pos;
    if (pos == hdr || StrCmp(kd, kl, F<const char*>(pos, 0x20), F<std::uint64_t>(pos, 0x28)) < 0) {
        char* node = static_cast<char*>(sub_140af2030(0x68));
        char* sso = node + 0x30;
        F<char*>(node, 0x20) = sso;
        try {
            sub_1400883a0(node + 0x20, kd, kl);
        } catch (...) {
            sub_140af1ff0(node, 0x68);
            throw;
        }
        F<std::uint64_t>(node, 0x60) = 0;
        const char* nd = F<const char*>(node, 0x20);
        F<std::uint64_t>(node, 0x40) = 0;
        F<std::uint64_t>(node, 0x48) = 0;
        std::uint64_t nl = F<std::uint64_t>(node, 0x28);
        F<std::uint64_t>(node, 0x40) = 0x3f80000000000001ull;  // {1, 1.0f}
        F<std::uint64_t>(node, 0x50) = 0;
        F<std::uint64_t>(node, 0x58) = 0;

        char* ix = nullptr;
        char* parent = nullptr;
        bool unique = false;
        bool equal = false;
        if (pos == hdr) {
            if (F<std::uint64_t>(self, 0xa88) != 0) {
                char* rm = F<char*>(self, 0xa80);
                if (sub_14017e280(F<const char*>(rm, 0x20), F<std::uint64_t>(rm, 0x28), nd, nl) < 0) {
                    parent = rm;
                } else {
                    unique = true;
                }
            } else {
                unique = true;
            }
        } else {
            const char* pd = F<const char*>(pos, 0x20);
            std::uint64_t pl = F<std::uint64_t>(pos, 0x28);
            if (StrCmp(nd, nl, pd, pl) < 0) {
                if (pos == F<char*>(self, 0xa78)) {
                    ix = pos;
                    parent = pos;
                } else {
                    char* before = sub_140aec1b0(pos);
                    if (sub_14017e280(F<const char*>(before, 0x20), F<std::uint64_t>(before, 0x28), nd, nl) < 0) {
                        if (F<char*>(before, 0x18) == nullptr) {
                            parent = before;
                        } else {
                            ix = pos;
                            parent = pos;
                        }
                    } else {
                        unique = true;
                    }
                }
            } else if (StrCmp(pd, pl, nd, nl) < 0) {
                if (pos == F<char*>(self, 0xa80)) {
                    parent = pos;
                } else {
                    char* after = sub_140aec260(pos);
                    if (sub_14017e280(nd, nl, F<const char*>(after, 0x20), F<std::uint64_t>(after, 0x28)) < 0) {
                        if (F<char*>(pos, 0x18) == nullptr) {
                            parent = pos;
                        } else {
                            ix = after;
                            parent = after;
                        }
                    } else {
                        unique = true;
                    }
                }
            } else {
                equal = true;
                ix = pos;
            }
        }
        if (unique) {
            char* res[2];
            sub_14038fea0(res, self + 0xa60, nd, nl);
            ix = res[0];
            parent = res[1];
            if (parent == nullptr) equal = true;
        }
        (void)equal;
        if (parent != nullptr) {
            bool left = ix != nullptr || parent == hdr;
            if (!left) left = static_cast<std::uint32_t>(sub_14017e280(nd, nl, F<const char*>(parent, 0x20), F<std::uint64_t>(parent, 0x28))) >> 31;
            sub_140aecde0(left, node, parent, hdr);
            entry = node;
            F<std::uint64_t>(self, 0xa88) += 1;
        } else {
            if (nd != sso) sub_140af1ff0(const_cast<char*>(nd), F<std::uint64_t>(node, 0x30) + 1);
            sub_140af1ff0(node, 0x68);
            entry = ix;
        }
        self = *fn;
    }

    F<std::int32_t>(entry, 0x40) = 1;
    Fn& f = F<Fn>(self, 0x740);
    if (f.mgr == nullptr) sub_140b99cb0();
    using Inv = float (*)(Fn*, const char* const*);
    float v = reinterpret_cast<Inv>(f.inv)(&f, key);
    F<float>(entry, 0x44) = v;
    return entry + 0x40;
}

// ---------------------------------------------------------------------------
// 0x14038a790: NativeWorldParticles destructor body; tail-calls the base
// destructor 0x1401c0660.
std::uint64_t sub_14038a790(char* self) noexcept {
    {
        char* p = F<char*>(self, 0xd98);
        F<char*>(self, 0xd98) = nullptr;
        if (p != nullptr) {
            sub_1407c2280(p);
            sub_140af1ff0(p, 0x298);
        }
    }
    {
        void** slot = sub_14035cb50(F<void*>(self, 0x708));
        if (*slot == self + 0xa28) *sub_14035cb50(F<void*>(self, 0x708)) = nullptr;
    }
    {
        char* list = F<char*>(self, 0x710);
        F<std::uint64_t>(list, 0x30) = 0;
        F<std::uint64_t>(list, 0x44) = 0;
        F<std::uint64_t>(list, 0x20) = 0;
        F<std::uint64_t>(list, 0x28) = 0;
    }
    FnDestroy(F<Fn>(self, 0xe08));
    FnDestroy(F<Fn>(self, 0xde8));
    FnDestroy(F<Fn>(self, 0xdc8));
    FnDestroy(F<Fn>(self, 0xda8));
    {
        char* p = F<char*>(self, 0xd98);
        if (p != nullptr) {
            sub_1407c2280(p);
            sub_140af1ff0(p, 0x298);
        }
    }
    EraseEmitterNodes(F<char*>(self, 0xd78));
    FnDestroy(F<Fn>(self, 0xd48));
    sub_14009d8d0(F<void*>(self, 0xd20));
    {
        char* s = F<char*>(self, 0xce0);
        if (s != self + 0xcf0) sub_140af1ff0(s, F<std::uint64_t>(self, 0xcf0) + 1);
    }
    for (char* x = F<char*>(self, 0xca8); x != nullptr;) {
        sub_140382670(F<void*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = left;
    }
    for (char* x = F<char*>(self, 0xc78); x != nullptr;) {
        sub_140382bf0(F<void*>(x, 0x18));
        void* v = F<void*>(x, 0x38);
        char* left = F<char*>(x, 0x10);
        sub_140284ee0(v);
        sub_140af1ff0(x, 0x58);
        x = left;
    }
    static constexpr std::ptrdiff_t kFns1[] = {0xc48, 0xc28, 0xc08, 0xbd8, 0xbb0, 0xb90, 0xb70,
                                               0xb50, 0xb30, 0xb10, 0xaf0, 0xad0, 0xab0, 0xa90};
    for (std::ptrdiff_t off : kFns1) FnDestroy(F<Fn>(self, off));
    for (char* x = F<char*>(self, 0xa70); x != nullptr;) {
        sub_140382820(F<void*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        FnDestroy(F<Fn>(x, 0x48));
        char* s = F<char*>(x, 0x20);
        if (s != x + 0x30) sub_140af1ff0(s, F<std::uint64_t>(x, 0x30) + 1);
        sub_140af1ff0(x, 0x68);
        x = left;
    }
    // 32 owned 0x170-byte objects at +0x810, destroyed back to front.
    for (char** end = reinterpret_cast<char**>(self + 0x810), **cur = reinterpret_cast<char**>(self + 0x910);
         cur != end;) {
        --cur;
        char* p = *cur;
        if (p == nullptr) continue;
        void* ctx = F<void*>(p, 0x168);
        if (ctx != nullptr) {
            char* q = F<char*>(p, 0x160);
            if (q == nullptr) q = p;
            std::uint32_t h = F<std::uint32_t>(q, 0xa4);
            if (h != 0) {
                sub_1407ab180(ctx, h);
                sub_1407a7ee0(p, 0xa4, 0);
            }
        }
        sub_140af1ff0(p, 0x170);
    }
    {
        char* b = F<char*>(self, 0x7f8);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(self, 0x808) - b));
    }
    {
        char** end = F<char**>(self, 0x7e8);
        char** cur = F<char**>(self, 0x7e0);
        if (cur != end) {
            do {
                char* p = *cur;
                if (p != nullptr) {
                    void* ctx = F<void*>(p, 0x178);
                    if (ctx != nullptr) {
                        std::uint32_t h = F<std::uint32_t>(p, 0x50);
                        F<std::uint32_t>(p, 0) = 0x51c8c8;
                        if (h != 0) {
                            sub_1407ab180(ctx, h);
                            sub_1407a9ba0(p, 0x50, 0);
                        }
                        h = F<std::uint32_t>(p, 0x60);
                        if (h != 0) {
                            sub_1407ab180(F<void*>(p, 0x178), h);
                            sub_1407a9ba0(p, 0x60, 0);
                        }
                        h = F<std::uint32_t>(p, 0x70);
                        if (h != 0) {
                            sub_1407ab180(F<void*>(p, 0x178), h);
                            sub_1407a9ba0(p, 0x70, 0);
                        }
                        h = F<std::uint32_t>(p, 0x98);
                        if (h != 0) {
                            sub_1407ab180(F<void*>(p, 0x178), h);
                            sub_1407a9ba0(p, 0x98, 0);
                        }
                        h = F<std::uint32_t>(p, 0x78);
                        if (h != 0) {
                            sub_1407ab180(F<void*>(p, 0x178), h);
                            sub_1407a9ba0(p, 0x78, 0);
                        }
                    }
                    sub_140af1ff0(p, 0x180);
                }
                ++cur;
            } while (cur != end);
            cur = F<char**>(self, 0x7e0);
        }
        if (cur != nullptr) {
            sub_140af1ff0(cur, static_cast<std::uint64_t>(F<char*>(self, 0x7f0) - reinterpret_cast<char*>(cur)));
        }
    }
    sub_1407aa8c0(self + 0x760);
    static constexpr std::ptrdiff_t kFns2[] = {0x740, 0x720, 0x6e8, 0x6c8, 0x6a8, 0x688, 0x668, 0x648,
                                               0x628, 0x608, 0x5e8, 0x5c8, 0x5a8, 0x588, 0x568};
    for (std::ptrdiff_t off : kFns2) FnDestroy(F<Fn>(self, off));
    return sub_1401c0660(self);
}

}  // namespace gt::world

GB_HOOK(0x1403838b0, gt::world::sub_1403838b0)
GB_HOOK(0x140384170, gt::world::sub_140384170)
GB_HOOK(0x140385a00, gt::world::sub_140385a00)
GB_HOOK(0x140385f80, gt::world::sub_140385f80)
GB_HOOK(0x140386820, gt::world::sub_140386820)
GB_HOOK(0x14038a790, gt::world::sub_14038a790)
