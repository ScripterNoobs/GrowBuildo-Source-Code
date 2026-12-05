// Batch gt-0264 (index 263): 11 gt-app functions 0x1403c2da0..0x1403c5a30
// (test/verification harness: popup-flow owner, live tile break sweep).
//
// The "owner" object (self below) is only reached by offset; its layout is
// documented per field.  Observed fields:
//   +0x80  Flow* (0x3c0-byte object allocated in 0x1403c4230, see InitFlow)
//   +0x88  unique_ptr<Widget> (0xf8-byte object, ctor 0x1405ea620("PopupOwner"),
//          dtor 0x1405f0550)
//   +0x90  u64 (result+0x10 of 0x1404683d0), +0x98 u64 (result+0x00)
//   +0xa0  u8, +0xa4 u64 (unaligned, reset to 0x100000000)
//   +0xb0  vector<{unique_ptr<Widget>, u64}> (16-byte elements)
//   +0xc8  std::string
//   +0xe8  boost::signals2::connection (weak_ptr px/pn at +0xe8/+0xf0)
// Flow (+0x80) has three std::function at +0x00/+0x20/+0x40, strings at
// +0x60/+0x80/+0xa0/+0xc0/+0xf8/+0x128/+0x148/+0x278/+0x298/+0x2b8/+0x2d8/
// +0x310/+0x348/+0x368, a vector of 0x70-byte elements at +0x388 and a
// signals2 connection at +0x3a8.
//
// Exception landing pads were placed from the decoded .xdata LSDA
// (gb-analysis-scratch/tools/lsda.py) and are reproduced with guard objects
// whose destructors run the same out-of-line cleanup calls in the same order.
// Calls that are outside the original call-site table (terminate on throw)
// are kept in noexcept helpers where cleanups would otherwise be active.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / imports
void* sub_140af2030(std::uint64_t size);                // operator new
void sub_140af1ff0(void* p, std::uint64_t size);        // operator delete(void*, size_t)
void sub_140ad2440(void* dst, const void* src);         // basic_string::_M_assign
void sub_1400883a0(void* s, const char* p, std::uint64_t n);  // basic_string::_M_construct<true>
void sub_140acf650(void* s);                             // basic_string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* msg);        // __throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);   // __throw_out_of_range_fmt
void* __acrt_iob_func(unsigned idx);
int fflush(void* f);

// original code
void sub_140006e40(void* conn);                          // signals2 connection::disconnect
void sub_1403c23a0(void* flow);
void sub_1403c2da0(void* flow);
void sub_1403c10e0(void* flow);
void sub_1403c5530(void* node);
std::int64_t sub_140acb700();                            // clock in ns
void sub_1408ffbe0(void* p, std::int64_t ms);
void sub_1405f0550(void* w);                             // Widget dtor
void sub_1405ea620(void* w, void* name);                 // Widget ctor
void sub_140075c40(void* s, const char* cstr, const void* alloc);  // string(const char*, alloc)
void sub_14007d7e0(void* uptr);                          // ~unique_ptr<Widget>
void sub_1400f8850(void* vec);                           // ~vector<pair<string,string>>
void sub_1403badf0(void* vec, void* pair);
void* sub_1404683d0(void* ret, void* w, void* a2, void* a3, void* vec, void* a10, void* fn);
void* sub_140008d50();
void sub_1400ab140(void* src_fn, void* dst_fn);          // boost::function assign
void sub_1400975d0(void* ret_conn, void* sig, int* pos, void* slot);
void sub_140001cf0(void* conn, void* src);
void sub_140001ae0(void* pn);
void sub_1400040b0(void* slot);                          // ~slot
void sub_140078310(void* slot);                          // ~slot_base tracked vector
void sub_140001a90(void* pn);                            // sp_counted_base::release
void sub_1400888e0(void* body, void* gclock);            // connection_body dec_slot_refcount
void sub_140b6df20(void* abuf);                          // auto_buffer destroy
void sub_140001bd0(void* gclock);                        // ~garbage_collecting_lock
void sub_1405c0d60(const char* fmt, ...);                // LogError
void sub_140305160(const char* fmt, ...);                // printf-like to stderr
// function-pointer targets referenced by address
void sub_1403ba720();
void sub_1403ba6c0();
void sub_1403ba760();
void sub_1403ba6a0();
void sub_1403ba7a0();
void sub_1403ba680();
void sub_1403bbb60();
void sub_1403c1ca0();
}

namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}
typedef std::uint64_t u64u __attribute__((aligned(1)));
typedef std::uint16_t u16u __attribute__((aligned(1)));

// std::__cxx11::string layout
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawStr) == 32);

struct RawPair {
    RawStr first;
    RawStr second;
};
static_assert(sizeof(RawPair) == 64);

struct PairVec {
    RawPair* b;
    RawPair* e;
    RawPair* c;
};

struct Elem16 {
    void* p;
    std::uint64_t v;
};

using ManagerFn = bool (*)(void*, const void*, int);

struct StdFn {
    void* d0;
    void* d1;
    void* mgr;
    void* inv;
};

struct BoostFn {
    std::uintptr_t vt;
    void* f[3];
};

struct Slot {
    void* tracked[3];
    BoostFn fn;
};
static_assert(offsetof(Slot, fn) == 0x18);
static_assert(sizeof(Slot) == 0x38);

struct Conn {
    void* px;
    void* pn;
};

// boost::signals2::detail::garbage_collecting_lock (auto_buffer<shared_ptr<void>, 10> + lock)
struct GcLock {
    unsigned char storage[160];
    std::uint64_t capacity;
    char* buffer;
    std::uint64_t size;
    void* mutex;
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

inline void boost_fn_destroy(BoostFn* f) {
    std::uintptr_t vt = f->vt;
    if (vt != 0 && (vt & 1) == 0) {
        ManagerFn m = *reinterpret_cast<ManagerFn*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(&f->f[0], &f->f[0], 2);
    }
}

struct StrGuard {
    RawStr* s;
    bool on;
    ~StrGuard() {
        if (on) sub_140acf650(s);
    }
};
struct NewGuard {
    void* p;
    std::uint64_t n;
    bool on;
    ~NewGuard() {
        if (on) sub_140af1ff0(p, n);
    }
};

// self+0x88 reset, Widget vector clear, field reset (shared tail of
// 0x1403c4230 and 0x1403c5240).
inline char* ResetOwnerTail(char* self) {
    void* w = F<void*>(self, 0x88);
    F<void*>(self, 0x88) = nullptr;
    if (w != nullptr) {
        sub_1405f0550(w);
        sub_140af1ff0(w, 0xf8);
    }
    Elem16* b = F<Elem16*>(self, 0xb0);
    Elem16* e = F<Elem16*>(self, 0xb8);
    if (b != e) {
        for (Elem16* it = b; it != e; ++it) {
            void* q = it->p;
            if (q != nullptr) {
                sub_1405f0550(q);
                sub_140af1ff0(q, 0xf8);
            }
        }
        F<Elem16*>(self, 0xb8) = b;
    }
    F<std::uint8_t>(self, 0xa0) = 0;
    F<u64u>(self, 0xa4) = 0x100000000ull;
    char* s = F<char*>(self, 0xc8);
    F<std::uint64_t>(self, 0x90) = 0;
    F<std::uint64_t>(self, 0x98) = 0;
    *s = 0;
    F<std::uint64_t>(self, 0xd0) = 0;
    return s;
}

// Move-assign of an empty SSO std::string into the string at off.
inline void StrAssignEmpty(char* obj, std::ptrdiff_t off) {
    char* p = F<char*>(obj, off);
    p[0] = 0;
    F<std::uint64_t>(obj, off + 8) = 0;
}

// std::function<...>::operator=(lambda capturing self) on the function at fn.
inline void StdFnAssign(char* fn, char* self, void* mgr, void* inv, void* old_inv) {
    StdFn t;
    t.d0 = F<void*>(fn, 0);
    t.d1 = F<void*>(fn, 8);
    F<void*>(fn, 0) = self;
    F<void*>(fn, 8) = nullptr;
    t.mgr = F<void*>(fn, 0x10);
    F<void*>(fn, 0x10) = mgr;
    t.inv = old_inv;
    F<void*>(fn, 0x18) = inv;
    if (t.mgr != nullptr) reinterpret_cast<ManagerFn>(t.mgr)(&t, &t, 3);
}

// Default construction of the 0x3c0-byte Flow object (inlined ctor).
inline void InitFlow(char* o) {
    const std::uint64_t k1397 = 0x1397faaffull;
    F<std::uint64_t>(o, 0x10) = 0;
    F<char*>(o, 0x60) = o + 0x70;
    F<char*>(o, 0x80) = o + 0x90;
    F<char*>(o, 0xa0) = o + 0xb0;
    F<char*>(o, 0xc0) = o + 0xd0;
    F<char*>(o, 0xf8) = o + 0x108;
    F<std::uint64_t>(o, 0x120) = 0x100000001ull;
    F<char*>(o, 0x128) = o + 0x138;
    F<std::uint64_t>(o, 0x18) = 0;
    F<std::uint64_t>(o, 0x30) = 0;
    F<std::uint64_t>(o, 0x38) = 0;
    F<std::uint64_t>(o, 0x50) = 0;
    F<std::uint64_t>(o, 0x58) = 0;
    F<std::uint8_t>(o, 0x70) = 0;
    F<std::uint64_t>(o, 0x68) = 0;
    F<std::uint8_t>(o, 0x90) = 0;
    F<std::uint64_t>(o, 0x88) = 0;
    F<std::uint8_t>(o, 0xb0) = 0;
    F<std::uint64_t>(o, 0xa8) = 0;
    F<std::uint8_t>(o, 0xd0) = 0;
    F<std::uint64_t>(o, 0xc8) = 0;
    F<std::uint64_t>(o, 0xe0) = 0;
    F<std::uint64_t>(o, 0xe8) = 0;
    F<std::uint64_t>(o, 0xf0) = k1397;
    F<std::uint8_t>(o, 0x108) = 0;
    F<std::uint64_t>(o, 0x100) = 0;
    F<std::uint32_t>(o, 0x118) = 1;
    F<std::uint8_t>(o, 0x138) = 0;
    F<std::uint64_t>(o, 0x130) = 0;
    for (int i = 0; i < 2; ++i) {
        F<std::uint64_t>(o, 0x00 + 8 * i) = 0;
        F<std::uint64_t>(o, 0x20 + 8 * i) = 0;
        F<std::uint64_t>(o, 0x40 + 8 * i) = 0;
    }
    F<char*>(o, 0x148) = o + 0x158;
    F<std::uint64_t>(o, 0x1b8) = 0x1000000000000ull;
    F<char*>(o, 0x278) = o + 0x288;
    F<char*>(o, 0x298) = o + 0x2a8;
    F<char*>(o, 0x2b8) = o + 0x2c8;
    F<std::uint64_t>(o, 0x168) = 0x409a400000000000ull;  // 1680.0 (.rdata 0x140c3bde0)
    F<std::uint64_t>(o, 0x170) = 0x408c600000000000ull;  // 908.0
    F<std::uint8_t>(o, 0x158) = 0;
    F<std::uint64_t>(o, 0x150) = 0;
    F<std::uint64_t>(o, 0x188) = 0xbff0000000000000ull;  // -1.0 (.rdata 0x140c3bdd8)
    F<std::uint64_t>(o, 0x1b0) = 0;
    F<std::int32_t>(o, 0x1c0) = -1;
    F<std::uint16_t>(o, 0x1c8) = 0;
    F<std::uint64_t>(o, 0x270) = 0;
    F<std::uint8_t>(o, 0x288) = 0;
    F<std::uint64_t>(o, 0x280) = 0;
    F<std::uint8_t>(o, 0x2a8) = 0;
    F<std::uint64_t>(o, 0x2a0) = 0;
    F<std::uint64_t>(o, 0x178) = 0;                      // .rdata 0x140c3bdd0
    F<std::uint64_t>(o, 0x180) = 0xbff0000000000000ull;
    for (std::ptrdiff_t off = 0x190; off < 0x1b0; off += 8) F<std::uint64_t>(o, off) = 0;
    for (std::ptrdiff_t off = 0x1d0; off < 0x270; off += 8) F<std::uint64_t>(o, off) = 0;
    F<std::uint8_t>(o, 0x2c8) = 0;
    F<char*>(o, 0x2d8) = o + 0x2e8;
    F<char*>(o, 0x310) = o + 0x320;
    F<char*>(o, 0x348) = o + 0x358;
    F<char*>(o, 0x368) = o + 0x378;
    F<std::uint64_t>(o, 0x2c0) = 0;
    F<std::uint8_t>(o, 0x2e8) = 0;
    F<std::uint64_t>(o, 0x2e0) = 0;
    F<std::uint64_t>(o, 0x2f8) = 0;
    F<std::uint64_t>(o, 0x300) = 0;
    F<std::uint64_t>(o, 0x308) = k1397;
    F<std::uint8_t>(o, 0x320) = 0;
    F<std::uint64_t>(o, 0x318) = 0;
    F<std::uint32_t>(o, 0x330) = 1;
    F<std::uint64_t>(o, 0x338) = 1;
    F<std::uint64_t>(o, 0x340) = 0;
    F<std::uint8_t>(o, 0x358) = 0;
    F<std::uint64_t>(o, 0x350) = 0;
    F<std::uint8_t>(o, 0x378) = 0;
    F<std::uint64_t>(o, 0x370) = 0;
    F<std::uint64_t>(o, 0x398) = 0;
    F<std::uint64_t>(o, 0x3a0) = 0;
    F<std::int32_t>(o, 0x3b8) = -1;
}

}  // namespace

namespace gt::testharness {

// 0x1403c2da0: reset of the Flow object: disconnect +0x3a8, 0x1403c23a0,
// then the inlined move-assignment from two default-constructed temporaries.
// Every source string is a fresh empty SSO string, so each string move
// reduces to "dest[0] = 0; dest.len = 0" (the steal-heap branches of the
// inlined operator= are unreachable; the memset of the second temporary only
// touches the stack).  The 0x70-element vector at +0x388 is moved from an
// empty vector: old elements and storage are freed.
void Flow_Reset(char* o) {
    sub_140006e40(o + 0x3a8);
    sub_1403c23a0(o);
    StrAssignEmpty(o, 0x60);
    StrAssignEmpty(o, 0x80);
    StrAssignEmpty(o, 0xa0);
    StrAssignEmpty(o, 0xc0);
    F<std::uint64_t>(o, 0xe0) = 0;
    F<std::uint64_t>(o, 0xe8) = 0;
    F<std::uint64_t>(o, 0xf0) = 0x1397faaffull;
    StrAssignEmpty(o, 0xf8);
    F<std::uint32_t>(o, 0x118) = 1;

    F<std::uint64_t>(o, 0x120) = 0x100000001ull;
    {
        char* p128 = F<char*>(o, 0x128);
        *p128 = 0;
        char* p148 = F<char*>(o, 0x148);
        F<std::uint64_t>(o, 0x130) = 0;
        *p148 = 0;
    }
    F<std::uint64_t>(o, 0x150) = 0;
    F<std::uint64_t>(o, 0x188) = 0xbff0000000000000ull;
    F<std::uint64_t>(o, 0x1b0) = 0;
    F<std::uint64_t>(o, 0x1b8) = 0x1000000000000ull;
    F<std::int32_t>(o, 0x1c0) = -1;
    F<std::uint64_t>(o, 0x178) = 0;
    F<std::uint64_t>(o, 0x180) = 0xbff0000000000000ull;
    for (std::ptrdiff_t off = 0x190; off < 0x1b0; off += 8) F<std::uint64_t>(o, off) = 0;

    F<std::uint16_t>(o, 0x1c8) = 0;
    {
        char* p278 = F<char*>(o, 0x278);
        for (std::ptrdiff_t off = 0x1d0; off < 0x278; off += 8) F<std::uint64_t>(o, off) = 0;
        *p278 = 0;
        F<std::uint64_t>(o, 0x280) = 0;
    }
    StrAssignEmpty(o, 0x298);
    StrAssignEmpty(o, 0x2b8);
    StrAssignEmpty(o, 0x2d8);
    F<std::uint64_t>(o, 0x2f8) = 0;
    F<std::uint64_t>(o, 0x300) = 0;
    F<std::uint64_t>(o, 0x308) = 0x1397faaffull;
    StrAssignEmpty(o, 0x310);
    F<std::uint32_t>(o, 0x330) = 1;
    F<std::uint64_t>(o, 0x338) = 1;
    F<std::uint64_t>(o, 0x340) = 0;
    StrAssignEmpty(o, 0x348);
    StrAssignEmpty(o, 0x368);

    char* cap = F<char*>(o, 0x398);
    char* b = F<char*>(o, 0x388);
    char* e = F<char*>(o, 0x390);
    F<std::uint64_t>(o, 0x398) = 0;
    F<std::uint64_t>(o, 0x388) = 0;
    F<std::uint64_t>(o, 0x390) = 0;
    for (char* it = b; it != e; it += 0x70) {
        RawStr* s2 = reinterpret_cast<RawStr*>(it + 0x20);
        if (s2->p != s2->buf) sub_140af1ff0(s2->p, s2->cap + 1);
        RawStr* s1 = reinterpret_cast<RawStr*>(it);
        if (s1->p != s1->buf) sub_140af1ff0(s1->p, s1->cap + 1);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(cap - b));
    F<std::int32_t>(o, 0x3b8) = -1;
}

// 0x1403c4230: start a flow run from a config record (cfg mirrors the
// Flow fields +0x60..+0x118).  Returns 1 when started, 0 otherwise.
std::uint64_t Owner_StartFlow(char* self, char* cfg) {
    if (F<void*>(self, 0x88) != nullptr && F<std::uint8_t>(self, 0xa0) == 0) return 0;

    char* o = F<char*>(self, 0x80);
    void* old_inv;
    if (o != nullptr) {
        old_inv = F<void*>(o, 0x18);
    } else {
        o = static_cast<char*>(sub_140af2030(0x3c0));
        InitFlow(o);
        F<char*>(self, 0x80) = o;
        F<std::uint64_t>(o, 0x388) = 0;
        F<std::uint64_t>(o, 0x390) = 0;
        F<std::uint64_t>(o, 0x3a8) = 0;
        F<std::uint64_t>(o, 0x3b0) = 0;
        old_inv = nullptr;
    }
    StdFnAssign(o, self, reinterpret_cast<void*>(&sub_1403ba720), reinterpret_cast<void*>(&sub_1403ba6c0),
                old_inv);
    o = F<char*>(self, 0x80);
    StdFnAssign(o + 0x20, self, reinterpret_cast<void*>(&sub_1403ba760),
                reinterpret_cast<void*>(&sub_1403ba6a0), F<void*>(o, 0x38));
    o = F<char*>(self, 0x80);
    StdFnAssign(o + 0x40, self, reinterpret_cast<void*>(&sub_1403ba7a0),
                reinterpret_cast<void*>(&sub_1403ba680), F<void*>(o, 0x58));

    char* f = F<char*>(self, 0x80);
    std::int64_t now = sub_140acb700();
    if (F<std::uint8_t>(f, 0x1b9) != 0) return 0;
    if (F<std::int32_t>(cfg, 0x8c) == 0) return 0;
    if (F<std::int32_t>(cfg, 0x88) <= 0) return 0;
    if (static_cast<std::uint32_t>(F<std::int32_t>(cfg, 0x94) - 1) > 0xc7u) return 0;

    sub_1408ffbe0(f + 0x60, now / 1000000);
    sub_140ad2440(f + 0x60, cfg);
    sub_140ad2440(f + 0x80, cfg + 0x20);
    sub_140ad2440(f + 0xa0, cfg + 0x40);
    sub_140ad2440(f + 0xc0, cfg + 0x60);
    F<std::uint32_t>(f, 0xe0) = F<std::uint32_t>(cfg, 0x80);
    F<std::uint32_t>(f, 0xe4) = F<std::uint32_t>(cfg, 0x84);
    F<std::uint32_t>(f, 0xe8) = F<std::uint32_t>(cfg, 0x88);
    F<std::uint32_t>(f, 0xec) = F<std::uint32_t>(cfg, 0x8c);
    F<std::uint32_t>(f, 0xf0) = F<std::uint32_t>(cfg, 0x90);
    F<std::uint32_t>(f, 0xf4) = F<std::uint32_t>(cfg, 0x94);
    sub_140ad2440(f + 0xf8, cfg + 0x98);
    F<std::uint32_t>(f, 0x118) = F<std::uint32_t>(cfg, 0xb8);
    {
        char* p128 = F<char*>(f, 0x128);
        *p128 = 0;
        char* p148 = F<char*>(f, 0x148);
        F<std::uint64_t>(f, 0x130) = 0;
        *p148 = 0;
    }
    F<std::uint32_t>(f, 0x120) = 1;
    F<u16u>(f, 0x1bc) = 1;
    F<std::uint64_t>(f, 0x150) = 0;
    std::uint32_t q = 200u / F<std::uint32_t>(cfg, 0x94);
    std::uint32_t c = F<std::uint32_t>(cfg, 0xb8);
    if (q <= c) c = q;
    std::int32_t lim = 0x7fffffff / F<std::int32_t>(cfg, 0x88);
    F<std::uint8_t>(f, 0x1bb) = 1;
    F<std::uint64_t>(f, 0x178) = 0;
    F<std::uint8_t>(f, 0x1bf) = 0;
    F<std::int32_t>(f, 0x1c0) = -1;
    for (std::ptrdiff_t off = 0x190; off < 0x1b0; off += 8) F<std::uint64_t>(f, off) = 0;
    F<u16u>(f, 0x1b9) = 0x101;
    if (c > static_cast<std::uint32_t>(lim)) c = static_cast<std::uint32_t>(lim);
    if (c == 0) c = 1;
    F<std::uint32_t>(f, 0x124) = c;
    sub_1403c10e0(f);
    sub_140006e40(self + 0xe8);
    ResetOwnerTail(self);
    return 1;
}

namespace {

struct UPtrGuard {
    void* p;
    bool on;
    ~UPtrGuard() {
        if (on) sub_14007d7e0(&p);
    }
};
struct PairVecGuard {
    PairVec* v;
    bool on;
    ~PairVecGuard() {
        if (on) sub_1400f8850(v);
    }
};
struct StdFnGuard {
    StdFn* f;
    ~StdFnGuard() {
        if (f->mgr != nullptr) reinterpret_cast<ManagerFn>(f->mgr)(f, f, 3);
    }
};
struct BoostFnGuard {
    BoostFn* f;
    ~BoostFnGuard() { boost_fn_destroy(f); }
};
struct SlotGuard {
    Slot* s;
    int stage;  // 1: under construction, 2: constructed
    ~SlotGuard() {
        if (stage == 1) {
            boost_fn_destroy(&s->fn);
            sub_140078310(s);
        } else if (stage == 2) {
            sub_1400040b0(s);
        }
    }
};

// Calls outside the original call-site table (std::terminate on throw).
void FinishConnect(char* conn, Conn* c) noexcept {
    sub_140006e40(conn);
    sub_140001cf0(conn, c);
    if (c->pn != nullptr) sub_140001ae0(c->pn);
}

void PushOwned(char* self, void* w, std::uint64_t extra) {
    Elem16* end = F<Elem16*>(self, 0xb8);
    Elem16* capp = F<Elem16*>(self, 0xc0);
    if (end != capp) {
        end->p = w;
        end->v = extra;
        F<Elem16*>(self, 0xb8) = end + 1;
        return;
    }
    char* b = F<char*>(self, 0xb0);
    std::int64_t bytes = reinterpret_cast<char*>(end) - b;
    std::int64_t n = bytes >> 4;
    UPtrGuard g{w, true};
    if (n == 0x7ffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c3a638));
    std::uint64_t m = n != 0 ? static_cast<std::uint64_t>(n) : 1;
    m += static_cast<std::uint64_t>(n);
    if (m > 0x7ffffffffffffffull) m = 0x7ffffffffffffffull;
    m <<= 4;
    char* nb = static_cast<char*>(sub_140af2030(m));
    g.on = false;
    reinterpret_cast<Elem16*>(nb + bytes)->p = w;
    reinterpret_cast<Elem16*>(nb + bytes)->v = extra;
    char* d = nb;
    if (reinterpret_cast<char*>(end) != b) {
        char* dend = nb + bytes;
        const char* s = b;
        do {
            reinterpret_cast<Elem16*>(d)->p = reinterpret_cast<const Elem16*>(s)->p;
            reinterpret_cast<Elem16*>(d)->v = reinterpret_cast<const Elem16*>(s)->v;
            d += 16;
            s += 16;
        } while (d != dend);
    }
    char* nend = d + 16;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(capp) - b));
    F<char*>(self, 0xb0) = nb;
    F<char*>(self, 0xb8) = nend;
    F<char*>(self, 0xc0) = nb + m;
}

// Builds {s1 = copy(x), s2 = copy(y)} and calls 0x1403badf0(vec, &pair).
void AppendPair(PairVec* v, const RawStr* x, const RawStr* y) {
    RawPair tp;
    tp.first.p = tp.first.buf;
    sub_1400883a0(&tp.first, x->p, x->len);
    StrGuard g1{&tp.first, true};
    tp.second.p = tp.second.buf;
    sub_1400883a0(&tp.second, y->p, y->len);
    StrGuard g2{&tp.second, true};
    sub_1403badf0(v, &tp);
}

}  // namespace

// 0x1403c49e0: open the popup ("PopupOwner") with up to three
// (label, value) pairs and connect the owner callback.  Returns 1 when
// opened, 0 when one is already open (+0x98 set).
std::uint64_t Owner_OpenPopup(char* self, void* a2, RawStr* a3, RawStr* a4, RawStr* a5, RawStr* a6,
                              RawStr* a7, RawStr* a8, RawStr* a9, void* a10) {
    if (F<void*>(self, 0x98) != nullptr) return 0;
    if (void* fl = F<void*>(self, 0x80)) sub_1403c2da0(fl);
    char* conn = self + 0xe8;
    sub_140006e40(conn);
    void* w = F<void*>(self, 0x88);
    if (w != nullptr) {
        std::uint64_t extra = F<u64u>(self, 0xa4);
        F<void*>(self, 0x88) = nullptr;
        PushOwned(self, w, extra);
    }
    sub_140ad2440(self + 0xc8, a3);

    void* obj = sub_140af2030(0xf8);
    {
        NewGuard ng{obj, 0xf8, true};
        RawStr tmp;
        char alloc_dummy;
        sub_140075c40(&tmp, GB_GP(const char, 0x140c3b8e4), &alloc_dummy);  // "PopupOwner"
        {
            StrGuard sg{&tmp, true};
            sub_1405ea620(obj, &tmp);
            sg.on = false;
        }
        ng.on = false;
        void* prev = F<void*>(self, 0x88);
        F<void*>(self, 0x88) = obj;
        if (prev != nullptr) {
            sub_1405f0550(prev);
            sub_140af1ff0(prev, 0xf8);
        }
        if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    }
    F<std::uint8_t>(self, 0xa0) = 0;

    PairVec v;
    {
        RawPair tp;
        tp.first.p = tp.first.buf;
        sub_1400883a0(&tp.first, a4->p, a4->len);
        StrGuard g1{&tp.first, true};
        tp.second.p = tp.second.buf;
        sub_1400883a0(&tp.second, a5->p, a5->len);
        StrGuard g2{&tp.second, true};
        RawPair* vb = static_cast<RawPair*>(sub_140af2030(0x40));
        {
            NewGuard gb{vb, 0x40, true};
            vb->first.p = vb->first.buf;
            sub_1400883a0(&vb->first, tp.first.p, tp.first.len);
            {
                StrGuard gf{&vb->first, true};
                vb->second.p = vb->second.buf;
                sub_1400883a0(&vb->second, tp.second.p, tp.second.len);
                gf.on = false;
            }
            gb.on = false;
        }
        v.b = vb;
        v.e = vb + 1;
        v.c = vb + 1;
    }  // g2, g1: _M_dispose(s2), _M_dispose(s1)

    {
        PairVecGuard gv{&v, true};
        if (a7->len != 0) {
            AppendPair(&v, a6, a7);
            if (a7->len != 0 && a9->len != 0) AppendPair(&v, a8, a9);
        }

        std::uint64_t res[4];
        {
            StdFn f;
            f.d0 = self;
            f.d1 = nullptr;
            f.mgr = GB_G(void*, 0x140c3bdf0);  // &0x1403ba6e0
            f.inv = reinterpret_cast<void*>(&sub_1403bbb60);
            StdFnGuard gfn{&f};
            sub_1404683d0(res, F<void*>(self, 0x88), a2, a3, &v, a10, &f);
        }
        F<std::uint64_t>(self, 0x90) = res[2];
        F<std::uint64_t>(self, 0x98) = res[0];

        char* hub = static_cast<char*>(sub_140008d50());
        BoostFn bf;
        bf.f[1] = nullptr;
        bf.f[0] = reinterpret_cast<void*>(&sub_1403c1ca0);
        bf.f[2] = self;
        bf.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c3bcc0)) | 1;
        Slot slot;
        slot.tracked[0] = nullptr;
        slot.tracked[1] = nullptr;
        slot.tracked[2] = nullptr;
        slot.fn.vt = 0;
        {
            SlotGuard gs{&slot, 1};
            {
                BoostFnGuard gbf{&bf};
                sub_1400ab140(&bf, &slot.fn);
            }
            gs.stage = 2;
            void* sig = F<void*>(hub, 0x10);
            int pos = 0;
            Conn c;
            sub_1400975d0(&c, sig, &pos, &slot);
            FinishConnect(conn, &c);
        }  // ~slot (0x1400040b0)
        gv.on = false;
    }

    for (RawPair* p = v.b; p != v.e; ++p) {
        if (p->second.p != p->second.buf) sub_140af1ff0(p->second.p, p->second.cap + 1);
        if (p->first.p != p->first.buf) sub_140af1ff0(p->first.p, p->first.cap + 1);
    }
    if (v.b != nullptr)
        sub_140af1ff0(v.b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v.c) - reinterpret_cast<char*>(v.b)));
    return 1;
}

namespace {

struct SpReleaseGuard {
    void* pn;
    ~SpReleaseGuard() { sub_140001a90(pn); }
};
struct GcGuard {
    GcLock* g;
    int stage;  // 0: lock not held, 1: lock held, 2: done
    ~GcGuard() {
        if (stage == 0) {
            if (g->buffer != nullptr) sub_140b6df20(g);
        } else if (stage == 1) {
            sub_140001bd0(g);
        }
    }
};

// unlock + inline auto_buffer<shared_ptr<void>, 10> destruction; these calls
// are outside the original call-site table.
void GcUnlockAndDestroy(GcLock* gc) noexcept {
    void* m = gc->mutex;
    GB_VCALL(void(void*), m, 0x20)(m);
    char* buf = gc->buffer;
    if (buf == nullptr) return;
    if (gc->size != 0) {
        std::uintptr_t lo = reinterpret_cast<std::uintptr_t>(buf - 16);
        char* p = buf + (gc->size - 1) * 16;
        if (lo < reinterpret_cast<std::uintptr_t>(p)) {
            do {
                char* pn = F<char*>(p, 8);
                if (pn != nullptr && __atomic_sub_fetch(&F<std::int32_t>(pn, 8), 1, __ATOMIC_ACQ_REL) == 0) {
                    GB_VCALL(void(void*), pn, 0x10)(pn);
                    if (__atomic_sub_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
                        void* d = *reinterpret_cast<void**>(*reinterpret_cast<std::uintptr_t*>(pn) + 0x18);
                        if (d == GB_G(void*, 0x140d05610))  // &0x1400014a0 (default destroy)
                            GB_VCALL(void(void*), pn, 0x8)(pn);
                        else
                            reinterpret_cast<void (*)(void*)>(d)(pn);
                    }
                }
                p -= 16;
            } while (lo < reinterpret_cast<std::uintptr_t>(p));
        }
        buf = gc->buffer;
    }
    if (gc->capacity > 10) sub_140af1ff0(buf, gc->capacity << 4);
}

}  // namespace

// 0x1403c5240: close the popup: reset the flow, disconnect the owner
// connection (inlined connection::disconnect with weak_ptr::lock), reset.
char* Owner_ClosePopup(char* self) {
    if (void* fl = F<void*>(self, 0x80)) sub_1403c2da0(fl);
    char* ctrl = F<char*>(self, 0xf0);
    if (ctrl != nullptr) {
        std::int32_t* cnt = &F<std::int32_t>(ctrl, 8);
        std::int32_t cur = *cnt;
        bool locked = false;
        while (cur != 0) {
            if (__atomic_compare_exchange_n(cnt, &cur, cur + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                locked = true;
                break;
            }
        }
        if (locked && cur != 0) {
            char* body = F<char*>(self, 0xe8);
            if (body == nullptr) {
                sub_140001a90(ctrl);
            } else {
                SpReleaseGuard sp{ctrl};
                GcLock gc;
                gc.mutex = body;
                gc.buffer = reinterpret_cast<char*>(gc.storage);
                gc.capacity = 10;
                gc.size = 0;
                GcGuard gg{&gc, 0};
                GB_VCALL(void(void*), body, 0x18)(body);
                gg.stage = 1;
                if (F<std::uint8_t>(body, 0x18) != 0) {
                    F<std::uint8_t>(body, 0x18) = 0;
                    sub_1400888e0(body, &gc);
                }
                gg.stage = 2;
                GcUnlockAndDestroy(&gc);
            }
        }
    }
    return ResetOwnerTail(self);
}

// 0x1403c5500: std::function _M_manager of a locally stored, trivially
// copyable functor (typeinfo 0x140c3dab0).
std::uint64_t LocalFunctorManager(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c3dab0);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x1403c5530: _Rb_tree::_M_erase for nodes of 0x48 bytes whose value holds
// a vector at node+0x30.
void MapErase(char* x) {
    while (x != nullptr) {
        sub_1403c5530(F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        char* vb = F<char*>(x, 0x30);
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(x, 0x40) - vb));
        sub_140af1ff0(x, 0x48);
        x = y;
    }
}

// 0x1403c5800: atexit destructor of the static at 0x140deef28..0x140deeff8.
void StaticDtor_140deef28() {
    char* s = GB_G(char*, 0x140deefd8);
    if (s != GB_GP(char, 0x140deefe8)) sub_140af1ff0(s, GB_G(std::uint64_t, 0x140deefe8) + 1);
    char* x = GB_G(char*, 0x140deef98);
    while (x != nullptr) {
        sub_1403c5530(F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        char* vb = F<char*>(x, 0x30);
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(x, 0x40) - vb));
        sub_140af1ff0(x, 0x48);
        x = y;
    }
    char* v1 = GB_G(char*, 0x140deef68);
    if (v1 != nullptr) sub_140af1ff0(v1, static_cast<std::uint64_t>(GB_G(char*, 0x140deef78) - v1));
    char* v2 = GB_G(char*, 0x140deef28);
    if (v2 != nullptr) sub_140af1ff0(v2, static_cast<std::uint64_t>(GB_G(char*, 0x140deef38) - v2));
}

// 0x1403c58c0: atexit destructor of the static at 0x140deedc8..0x140deee30.
void StaticDtor_140deedc8() {
    char* s = GB_G(char*, 0x140deee10);
    if (s != GB_GP(char, 0x140deee20)) sub_140af1ff0(s, GB_G(std::uint64_t, 0x140deee20) + 1);
    char* v = GB_G(char*, 0x140deedc8);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(GB_G(char*, 0x140deedd8) - v));
}

// 0x1403c5920: live tile break failure report.
int LiveTileBreakFail(const char* msg) {
    sub_1405c0d60(GB_GP(const char, 0x140c3be00), GB_G(std::uint32_t, 0x140deee4c),
                  GB_G(std::uint32_t, 0x140deee50), msg);
    RawStr* it = GB_G(RawStr*, 0x140deeea0);
    RawStr* end = GB_G(RawStr*, 0x140deeea8);
    while (it != end) {
        const char* p = it->p;
        ++it;
        sub_140305160(GB_GP(const char, 0x140c3be30), p);  // "LIVE seen: %s"
    }
    return fflush(__acrt_iob_func(1));
}

// 0x1403c59a0: SWEEP log lambda; cap = {&id, &type, ?, &app, &next}.
std::uint32_t SweepLog(void** cap, const char* brk) {
    const char* place = GB_G(const char*, 0x140deee10);
    std::uint32_t type = *static_cast<std::uint32_t*>(cap[1]);
    std::uint32_t id = *static_cast<std::uint32_t*>(cap[0]);
    std::uint32_t sent = F<std::uint32_t>(cap[3], 0xe030) - GB_G(std::uint32_t, 0x140deedfc);
    int consumed = GB_G(std::uint8_t, 0x140deee38);
    sub_140305160(GB_GP(const char, 0x140c3be40), id, type, place, consumed, brk, sent);
    fflush(__acrt_iob_func(1));
    std::uint32_t* nx = static_cast<std::uint32_t*>(cap[4]);
    GB_G(std::uint64_t, 0x140deede0) += 1;
    GB_G(std::uint32_t, 0x140deede8) = 0;
    GB_G(std::uint32_t, 0x140deee54) = 0;
    std::uint32_t r = *nx;
    GB_G(std::uint32_t, 0x140deedec) = r;
    return r;
}

// 0x1403c5a30: tiles.at(y * width + x) for 0xf8-byte tiles (vector at +0x68,
// width at +0x38).
char* TileAt(char* grid, std::int32_t x, std::int32_t y) {
    char* b = F<char*>(grid, 0x68);
    std::uint64_t idx = static_cast<std::uint32_t>(x + y * F<std::int32_t>(grid, 0x38));
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(grid, 0x70) - b) / 0xf8);
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3be80), idx, n);
    return b + idx * 0xf8;
}

}  // namespace gt::testharness

GB_HOOK(0x1403c2da0, gt::testharness::Flow_Reset)
GB_HOOK(0x1403c4230, gt::testharness::Owner_StartFlow)
GB_HOOK(0x1403c49e0, gt::testharness::Owner_OpenPopup)
GB_HOOK(0x1403c5240, gt::testharness::Owner_ClosePopup)
GB_HOOK(0x1403c5500, gt::testharness::LocalFunctorManager)
GB_HOOK(0x1403c5530, gt::testharness::MapErase)
GB_HOOK(0x1403c5800, gt::testharness::StaticDtor_140deef28)
GB_HOOK(0x1403c58c0, gt::testharness::StaticDtor_140deedc8)
GB_HOOK(0x1403c5920, gt::testharness::LiveTileBreakFail)
GB_HOOK(0x1403c59a0, gt::testharness::SweepLog)
GB_HOOK(0x1403c5a30, gt::testharness::TileAt)
