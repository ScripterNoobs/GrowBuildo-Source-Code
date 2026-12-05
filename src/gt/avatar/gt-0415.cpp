// Batch gt-0415 (index 414): 0x140693e20 .. 0x14069ee19.
//
// Avatar presentation / nameplate / costume model helpers and the libstdc++
// container instantiations they use.  Translated from Hex-Rays and
// cross-checked against the assembly
// (rebuild-asm/text/chunks/140693e20.asm), in particular the floating point
// range checks (ucomisd/comisd NaN behaviour), the inlined
// std::string/_Rb_tree/_Hashtable destruction sequences (sizes passed to
// operator delete) and the exception landing pads.
//
// Exceptions are raised exactly like the original: __cxa_allocate_exception,
// constructor of std::invalid_argument (0x140ac6080, typeinfo pointer in
// 0x140d06aa0, dtor 0x140ac61e0) or std::logic_error (0x140aa5ba0, typeinfo
// pointer in 0x140d06a10, dtor 0x140aa5e20), __cxa_throw; the exception
// object is freed when the constructor throws.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_414_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140ac6080(void* e, const char* what);                    // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                      // std::invalid_argument::~invalid_argument
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase

// game code
void sub_1406aa320(void* owner, void* key, std::uint64_t handle);
void sub_1406474b0(void* owner, void* key, std::uint64_t handle);
void sub_14069b080(void* node);
void sub_14069b500(void* node);
std::uint64_t sub_140647920(void* core, void* key, std::uint64_t atlas_id);        // acquire atlas lease
std::uint8_t sub_140647f20(void* core, void* key, std::uint64_t lease, std::uint32_t index, void* out);
void* sub_140646b20(void* result, void* core, void* key, std::uint64_t lease, void* ref, std::uint64_t extra);
std::uint64_t sub_1406aced0(void* world, void* key, std::uint64_t arg, void* desc);
std::int64_t sub_140a3ad40(const void* str, int ch, std::uint64_t pos);           // std::string::find(char, pos)
void sub_14009cee0(void* out_pair, void* set, const void* key);                  // std::set<int>::insert
void sub_14008b790(void* node);                                                  // _Rb_tree<int>::_M_erase
void* sub_140af2030(std::uint64_t size);                                          // operator new(size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);           // std::string::_M_create
void sub_140acf650(void* str);                                                    // std::string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);                       // std::string(const char*, const allocator&)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);                   // std::string::_M_construct<true>(p, n)
void sub_140ad3540(void* dst, void* src);                                         // std::string::operator=(std::string&&)
void sub_140ad2440(void* dst, const void* src);                                   // std::string::_M_assign
void sub_140ac2970(void* e, const char* what);                                    // std exception ctor (typeinfo 0x140d06a90)
void sub_140ac2ad0(void* e);                                                      // its destructor
void sub_14069a230(const void* presentation);
}

namespace gt::avatar {

namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline double Abs(double v) { return __builtin_fabs(v); }

// ucomisd DBL_MAX, |v| ; jc  ->  not (DBL_MAX >= |v|), true for NaN.
inline bool NotFinite(double v) { return !(1.7976931348623157e308 >= Abs(v)); }

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Inlined std::string destructor (heap buffer freed with capacity + 1).
inline void DisposeStr(char* s) {
    char* p = F<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}

// Inlined destructor + delete of the 0x7d0-byte costume entry owned by the
// map nodes of the costume model (shared by 0x14069b080 and 0x14069ad00).
//   +0x00 owner (passed to 0x1406474b0), +0x08 owner (0x1406aa320),
//   +0x10 std::string key, +0x38 handle,
//   +0x60 vector<0x38-byte record with std::string at +0x18>,
//   +0x78 vector<trivial>, +0x90..+0x690 16 x {std::string, std::string}
//   (stride 0x60), +0x690..+0x7d0 4 x {handle, ..., unordered container
//   at +0x18 with 0x20-byte nodes} (stride 0x50).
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
    // 4 handle slots (reverse order), each with an unordered container.
    char* slot = e + 0x780;
    char* const slot_end = e + 0x640;
    do {
        char* n = F<char*>(slot, 0x28);
        while (n != nullptr) {
            char* next = F<char*>(n, 0);
            sub_140af1ff0(n, 0x20);
            n = next;
        }
        char* buckets = F<char*>(slot, 0x18);
        if (buckets != slot + 0x48) {
            std::uint64_t count = F<std::uint64_t>(slot, 0x20);
            slot -= 0x50;
            sub_140af1ff0(buckets, count * 8);
        } else {
            slot -= 0x50;
        }
    } while (slot != slot_end);
    // 16 string pairs (reverse order).
    char* pr = e + 0x630;
    do {
        DisposeStr(pr + 0x20);
        DisposeStr(pr);
        pr -= 0x60;
    } while (e + 0x30 != pr);
    char* tb = F<char*>(e, 0x78);
    if (tb != nullptr) sub_140af1ff0(tb, static_cast<std::uint64_t>(F<char*>(e, 0x88) - tb));
    char* vend = F<char*>(e, 0x68);
    char* vb = F<char*>(e, 0x60);
    if (vend != vb) {
        do {
            DisposeStr(vb + 0x18);
            vb += 0x38;
        } while (vend != vb);
        vb = F<char*>(e, 0x60);
    }
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(e, 0x70) - vb));
    DisposeStr(e + 0x10);
    sub_140af1ff0(e, 0x7d0);
}

}  // namespace

// 0x140699c80 / 0x140699c90: operator delete(p, 0x80) tail calls.
void Delete80_699c80(void* p) { sub_140af1ff0(p, 0x80); }
void Delete80_699c90(void* p) { sub_140af1ff0(p, 0x80); }

// 0x140699ca0: nameplate style validation.
//   +0x00 int32 net_id, +0x18 outline, +0x20 glow, +0x28 scale (double)
void ValidateNameplateStyle(const void* s) {
    void* o = const_cast<void*>(s);
    if (F<std::int32_t>(o, 0) < -1)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97d20));  // "nameplate net_id must be -1 or a nonnegative int32"
    double v = F<double>(o, 0x18);
    if (NotFinite(v) || 0.0 > v || v > 4.0)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97d58));  // "nameplate outline/glow exceeds its finite pixel bounds"
    v = F<double>(o, 0x20);
    if (NotFinite(v) || 0.0 > v || v > 8.0)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97d58));
    v = F<double>(o, 0x28);
    if (NotFinite(v) || 0.5 > v || v > 2.0)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97d90));  // "nameplate scale must be finite and between 0.5 and 2"
}

// 0x140699de0: motion field validation (17 doubles, +0x60 unchecked).
void ValidateMotionFields(const double* m) {
    double f0 = m[0], f1 = m[1];
    double a2 = m[2], a3 = m[3], a4 = m[4];
    double f5 = m[5], f6 = m[6], f7 = m[7], f8 = m[8], f9 = m[9];
    double w = m[10], h = m[11], f13 = m[13];
    double f14 = m[14], f15 = m[15], f16 = m[16];
    if (NotFinite(f0) || NotFinite(f1) || NotFinite(a2) || NotFinite(a3) || NotFinite(a4) ||
        NotFinite(f5) || NotFinite(f6) || NotFinite(f7) || NotFinite(f8) || NotFinite(f9) ||
        NotFinite(w) || NotFinite(h) || NotFinite(f13) || NotFinite(f14) || NotFinite(f15) ||
        NotFinite(f16))
        ThrowInvalidArgument(GB_GP(const char, 0x140c97dc8));  // "motion fields must be finite numbers"
    a2 = Abs(a2);
    a3 = Abs(a3);
    a4 = Abs(a4);
    if (0.0 > f0 || 0.0 > f1 || f0 > 1048576.0 || f1 > 1048576.0 || a2 > 4096.0 || a3 > 4096.0 ||
        a4 > 8192.0 || 0.0 > f5 || f5 > 4096.0 || 1.0 > f6 || 1.0 > f7 || f6 > 128.0 || f7 > 128.0)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97df0));  // "motion fields exceed native bounds"
    const char* cam = GB_GP(const char, 0x140c97e18);  // "motion camera requires finite center and paired dimensions"
    if (0.0 > f8 || 0.0 > f9 || f8 > 1048576.0 || f9 > 1048576.0 || 0.0 > w || 0.0 > h ||
        w > 1048576.0 || h > 1048576.0 || 0.0 > f13 || f13 > 1.0)
        ThrowInvalidArgument(cam);
    bool wz = (w == 0.0);
    bool hz = (h == 0.0);
    if (wz != hz) ThrowInvalidArgument(cam);
    if (w > 0.0) {
        if (16.0 > w || 16.0 > h) ThrowInvalidArgument(cam);
    }
}

// 0x14069a230: avatar animation / presentation offset validation.
//   +0x00 std::string animation ("none" or "fishing"), +0x24/+0x28 u32 <= 255,
//   +0x2c u32 <= 1000, +0x30 int in [-1, 30], +0x38..+0x70 doubles.
void ValidateAvatarPresentation(const void* s) {
    void* o = const_cast<void*>(s);
    const char* anim = GB_GP(const char, 0x140c97e98);  // "invalid avatar animation, tile, duration or expression"
    const char* off = GB_GP(const char, 0x140c97e60);   // "avatar presentation offset is outside its finite range"
    std::uint64_t len = F<std::uint64_t>(o, 0x8);
    const char* p = F<const char*>(o, 0);
    std::uint32_t d0;
    if (len == 4) {
        std::memcpy(&d0, p, 4);
        if (d0 != 0x656e6f6eu) ThrowInvalidArgument(anim);  // "none"
    } else if (len == 7) {
        std::memcpy(&d0, p, 4);
        if (d0 != 0x68736966u) ThrowInvalidArgument(anim);  // "fish"
        std::uint32_t d3;
        std::memcpy(&d3, p + 3, 4);
        if (d3 != 0x676e6968u) ThrowInvalidArgument(anim);  // "hing"
    } else {
        ThrowInvalidArgument(anim);
    }
    if (F<std::uint32_t>(o, 0x24) > 0xffu) ThrowInvalidArgument(anim);
    if (F<std::uint32_t>(o, 0x28) > 0xffu) ThrowInvalidArgument(anim);
    if (F<std::uint32_t>(o, 0x2c) > 0x3e8u) ThrowInvalidArgument(anim);
    if (static_cast<std::uint32_t>(F<std::uint32_t>(o, 0x30) + 1u) > 0x1fu) ThrowInvalidArgument(anim);
    double v = F<double>(o, 0x38);
    if (NotFinite(v) || -180.0 > v || v > 180.0) ThrowInvalidArgument(off);
    v = F<double>(o, 0x40);
    if (NotFinite(v) || -180.0 > v || v > 180.0) ThrowInvalidArgument(off);
    for (std::ptrdiff_t k = 0x48; k <= 0x60; k += 8) {
        v = F<double>(o, k);
        if (NotFinite(v) || -16.0 > v || v > 16.0) ThrowInvalidArgument(off);
    }
    v = F<double>(o, 0x68);
    if (NotFinite(v) || -8.0 > v || v > 8.0) ThrowInvalidArgument(off);
    v = F<double>(o, 0x70);
    if (NotFinite(v) || -8.0 > v || v > 8.0) ThrowInvalidArgument(off);
}

// 0x14069aa50: _Rb_tree<std::uint64_t, ...>::_M_get_insert_unique_pos.
// tree: header at +0x08, root at +0x10, leftmost at +0x18; node key at +0x20.
void** RbU64_GetInsertUniquePos(void** out, char* tree, std::uint64_t key) {
    char* x = F<char*>(tree, 0x10);
    char* y;
    char* j;
    std::uint64_t jk;
    if (x != nullptr) {
        bool less;
        std::uint64_t k;
        for (;;) {
            k = F<std::uint64_t>(x, 0x20);
            less = key < k;
            char* next = less ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        if (!less) {
            j = x;
            jk = k;
            goto check;
        }
    } else {
        y = tree + 0x8;
    }
    if (y == F<char*>(tree, 0x18)) {
        out[1] = y;
        out[0] = nullptr;
        return out;
    }
    j = static_cast<char*>(sub_140aec1b0(y));
    jk = F<std::uint64_t>(j, 0x20);
check:
    if (jk < key) {
        out[1] = y;
        out[0] = nullptr;
    } else {
        out[1] = nullptr;
        out[0] = j;
    }
    return out;
}

// 0x14069ab20: empty function.
void Nullsub_69ab20() {}

// 0x14069ab30: avatar model world/clock update (lambda body; *ctx = model).
//   model +0x00 unique_ptr<0x148-byte object with strings at +0x20/+0x40/+0xb8>,
//   +0x08 std::string, +0x28 int32, +0x30 world, +0x38 clock.
void* AvatarModel_SetWorldClock(char** ctx, std::int64_t world, std::uint64_t clock) {
    if ((static_cast<std::uint64_t>(world) | clock) & 0x8000000000000000ull)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97f40));  // "avatar world or clock exceeds signed range"
    char* m = *ctx;
    if (F<std::int64_t>(m, 0x30) == world) {
        if (clock < F<std::uint64_t>(m, 0x38))
            ThrowInvalidArgument(GB_GP(const char, 0x140c97f6b));  // "avatar clock moved backwards"
    } else {
        char* obj = F<char*>(m, 0);
        F<char*>(m, 0) = nullptr;
        if (obj != nullptr) {
            DisposeStr(obj + 0xb8);
            DisposeStr(obj + 0x40);
            DisposeStr(obj + 0x20);
            sub_140af1ff0(obj, 0x148);
            m = *ctx;
        }
        *F<char*>(m, 0x8) = 0;
        F<std::uint64_t>(m, 0x10) = 0;
        F<std::int32_t>(m, 0x28) = 0;
        m = *ctx;
    }
    F<std::int64_t>(m, 0x30) = world;
    F<std::uint64_t>(m, 0x38) = clock;
    return m;
}

// 0x14069ac80: throws std::invalid_argument(msg) unless lo <= v <= hi and v
// is finite.
void CheckFiniteRange(double v, double lo, double hi, const char* msg) {
    if (NotFinite(v) || lo > v || v > hi) ThrowInvalidArgument(msg);
}

// 0x14069ad00: costume model: erase the entry with clock key `clock` whose
// std::string key equals *name.  Returns 1 when erased.
//   model +0x28 _Rb_tree header (root +0x30), +0x48 node count,
//   +0x60 reentrancy flag.  Node: key +0x20, value (entry*) +0x28.
std::uint32_t CostumeModel_Erase(char** ctx, const std::uint64_t* name, std::uint64_t clock) {
    char* m = *ctx;
    std::uint32_t erased = F<std::uint8_t>(m, 0x60);
    if (static_cast<std::uint8_t>(erased) != 0)
        ThrowLogicError(GB_GP(const char, 0x140c97f88));  // "costume model is not reentrant"
    char* x = F<char*>(m, 0x30);
    F<std::uint8_t>(m, 0x60) = 1;
    if (x != nullptr) {
        char* header = m + 0x28;
        char* y = header;
        do {
            char* left = F<char*>(x, 0x10);
            char* right = F<char*>(x, 0x18);
            if (F<std::uint64_t>(x, 0x20) < clock) {
                x = right;
            } else {
                y = x;
                x = left;
            }
        } while (x != nullptr);
        if (header != y && !(clock < F<std::uint64_t>(y, 0x20))) {
            char* entry = F<char*>(y, 0x28);
            std::uint64_t len = F<std::uint64_t>(entry, 0x18);
            if (len == name[1] &&
                (len == 0 ||
                 std::memcmp(F<const void*>(entry, 0x10), reinterpret_cast<const void*>(name[0]), len) == 0)) {
                char* node = static_cast<char*>(sub_140aec890(y, header));
                char* e = F<char*>(node, 0x28);
                if (e != nullptr) DestroyCostumeEntry(e);
                erased = 1;
                sub_140af1ff0(node, 0x30);
                F<std::uint64_t>(m, 0x48) -= 1;
            }
        }
    }
    F<std::uint8_t>(m, 0x60) = 0;
    return erased;
}

// 0x14069b080: _Rb_tree<std::uint64_t, unique_ptr<CostumeEntry>>::_M_erase.
void CostumeTree_Erase(void* root) {
    char* x = static_cast<char*>(root);
    while (x != nullptr) {
        sub_14069b080(F<void*>(x, 0x18));
        char* e = F<char*>(x, 0x28);
        char* left = F<char*>(x, 0x10);
        if (e != nullptr) DestroyCostumeEntry(e);
        sub_140af1ff0(x, 0x30);
        x = left;
    }
}

// 0x14069b360: costume model world/clock update (lambda body; *ctx = model).
//   model +0x28 tree header (root +0x30, leftmost +0x38, rightmost +0x40,
//   count +0x48), +0x50 world, +0x58 clock, +0x60 reentrancy flag.
void CostumeModel_SetWorldClock(char** ctx, std::int64_t world, std::uint64_t clock) {
    char* m = *ctx;
    if (F<std::uint8_t>(m, 0x60) != 0)
        ThrowLogicError(GB_GP(const char, 0x140c97f88));  // "costume model is not reentrant"
    F<std::uint8_t>(m, 0x60) = 1;
    struct FlagReset {
        char* m;
        ~FlagReset() { F<std::uint8_t>(m, 0x60) = 0; }
    } reset{m};
    if ((static_cast<std::uint64_t>(world) | clock) & 0x8000000000000000ull)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97fa8));  // "invalid costume world generation or clock"
    if (F<std::int64_t>(m, 0x50) == world) {
        if (clock < F<std::uint64_t>(m, 0x58))
            ThrowInvalidArgument(GB_GP(const char, 0x140c97fa8));
    } else {
        sub_14069b080(F<void*>(m, 0x30));
        F<void*>(m, 0x30) = nullptr;
        F<char*>(m, 0x38) = m + 0x28;
        F<char*>(m, 0x40) = m + 0x28;
        F<std::uint64_t>(m, 0x48) = 0;
    }
    F<std::int64_t>(m, 0x50) = world;
    F<std::uint64_t>(m, 0x58) = clock;
}

// 0x14069b480: _Hashtable<int, ...>::_M_erase(bkt, prev, node) with 0x20-byte
// nodes (key int32 at +0x08, hash = (size_t)(int64)key % bucket_count).
// table: +0x00 buckets, +0x08 bucket_count, +0x18 element_count.
void* IntHash_EraseNode(void** table, std::uint64_t bkt, void** prev, void** node) {
    void** buckets = static_cast<void**>(table[0]);
    void* next = node[0];
    void** slot = &buckets[bkt];
    if (*slot == prev) {
        if (next != nullptr) {
            std::uint64_t nb = static_cast<std::uint64_t>(static_cast<std::int64_t>(F<std::int32_t>(next, 0x8))) %
                               reinterpret_cast<std::uint64_t>(table[1]);
            if (bkt == nb) goto link;
            buckets[nb] = prev;
        }
        *slot = nullptr;
        next = node[0];
    } else if (next != nullptr) {
        std::uint64_t nb = static_cast<std::uint64_t>(static_cast<std::int64_t>(F<std::int32_t>(next, 0x8))) %
                           reinterpret_cast<std::uint64_t>(table[1]);
        if (bkt != nb) {
            buckets[nb] = prev;
            next = node[0];
        }
    }
link:
    *prev = next;
    sub_140af1ff0(node, 0x20);
    table[3] = reinterpret_cast<void*>(reinterpret_cast<std::uint64_t>(table[3]) - 1);
    return next;
}

// 0x14069b500: _Rb_tree<..., {std::string at +0x40}>::_M_erase, 0x98-byte
// nodes (the original unrolls the recursion nine levels deep; the
// deallocation order is the same).
void NameplateTree_Erase(void* root) {
    char* x = static_cast<char*>(root);
    while (x != nullptr) {
        sub_14069b500(F<void*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        DisposeStr(x + 0x40);
        sub_140af1ff0(x, 0x98);
        x = left;
    }
}

// 0x14069b7e0: nameplate model world/clock update (lambda body; *ctx = model).
//   model +0x08 tree header (root +0x10, leftmost +0x18, rightmost +0x20,
//   count +0x28), +0x30 vector<0x70-byte record, std::string at +0x08>,
//   +0x48 world, +0x50 clock.
void NameplateModel_SetWorldClock(char** ctx, std::int64_t world, std::uint64_t clock) {
    if ((static_cast<std::uint64_t>(world) | clock) & 0x8000000000000000ull)
        ThrowInvalidArgument(GB_GP(const char, 0x140c97fd8));  // "nameplate world or clock exceeds signed range"
    char* m = *ctx;
    if (F<std::int64_t>(m, 0x48) == world) {
        if (clock < F<std::uint64_t>(m, 0x50))
            ThrowInvalidArgument(GB_GP(const char, 0x140c98008));  // "nameplate clock moved backwards"
    } else {
        char* x = F<char*>(m, 0x10);
        char* m2 = m;
        if (x != nullptr) {
            do {
                sub_14069b500(F<void*>(x, 0x18));
                char* left = F<char*>(x, 0x10);
                DisposeStr(x + 0x40);
                sub_140af1ff0(x, 0x98);
                x = left;
            } while (x != nullptr);
            m2 = *ctx;
        }
        char* vb = F<char*>(m2, 0x30);
        char* ve = F<char*>(m2, 0x38);
        F<void*>(m, 0x10) = nullptr;
        F<char*>(m, 0x18) = m + 0x8;
        F<char*>(m, 0x20) = m + 0x8;
        F<std::uint64_t>(m, 0x28) = 0;
        m = m2;
        if (ve != vb) {
            char* r = vb;
            do {
                DisposeStr(r + 0x8);
                r += 0x70;
            } while (r != ve);
            F<char*>(m2, 0x38) = vb;
            m = *ctx;
        }
    }
    F<std::int64_t>(m, 0x48) = world;
    F<std::uint64_t>(m, 0x50) = clock;
}

namespace {

// Inlined std::string move assignment (dst = std::move(src)) as emitted in
// 0x14069a560; src is a temporary that is destroyed right afterwards.
inline void MoveAssignStr(char* dst, char* src) {
    char* dp = F<char*>(dst, 0);
    char* sp = F<char*>(src, 0);
    std::uint64_t n = F<std::uint64_t>(src, 0x8);
    if (sp == src + 0x10) {
        if (n != 0) {
            if (n == 1)
                *dp = *sp;
            else
                std::memcpy(dp, sp, n);
            dp = F<char*>(dst, 0);
        }
        dp[n] = 0;
        F<std::uint64_t>(dst, 0x8) = n;
        sp = F<char*>(src, 0);
    } else if (dp == dst + 0x10) {
        F<char*>(dst, 0) = sp;
        F<std::uint64_t>(dst, 0x8) = n;
        F<std::uint64_t>(dst, 0x10) = F<std::uint64_t>(src, 0x10);
        F<char*>(src, 0) = src + 0x10;
        sp = src + 0x10;
    } else {
        std::uint64_t old_cap = F<std::uint64_t>(dst, 0x10);
        F<char*>(dst, 0) = sp;
        F<std::uint64_t>(dst, 0x8) = n;
        F<std::uint64_t>(dst, 0x10) = F<std::uint64_t>(src, 0x10);
        if (dp != nullptr) {
            F<char*>(src, 0) = dp;
            F<std::uint64_t>(src, 0x10) = old_cap;
            sp = dp;
        } else {
            F<char*>(src, 0) = src + 0x10;
            sp = src + 0x10;
        }
    }
    *sp = 0;
}

}  // namespace

// 0x14069a560: resolve the atlas lease, the 16 frame/clip slots and the
// particle emitters of a costume entry.
//   self  +0x00 core, +0x10 particle world owner (**(+0x10)+0x40 = world
//         generation), +0x50 expected world, +0x58 extra clip argument.
//   entry +0x10 key, +0x30 world arg, +0x38 lease, +0x48 atlas id,
//         +0x60 vector<0x38-byte frame ref>, +0x78 vector<0x80-byte emitter>,
//         +0x90 + i*0x60 {string, string, 32 bytes}, +0x690 + i*0x50 handle.
void CostumeEntry_Resolve(char* self, char* entry) {
    std::uint64_t atlas = F<std::uint64_t>(entry, 0x48);
    if (atlas != 0) {
        std::uint64_t lease = sub_140647920(F<void*>(self, 0), entry + 0x10, atlas);
        F<std::uint64_t>(entry, 0x38) = lease;
        if (lease == 0)
            ThrowInvalidArgument(GB_GP(const char, 0x140c97ed0));  // "costume atlas stale, foreign or wrong kind"
    }
    char* vb = F<char*>(entry, 0x60);
    if (vb != F<char*>(entry, 0x68)) {
        alignas(16) char tmp[0x128];
        char* slot = entry + 0xc0;
        std::uint64_t off = 0;
        std::uint64_t i = 0;
        for (;;) {
            char* rec = vb + off;
            void* core = F<void*>(self, 0);
            std::uint64_t lease = F<std::uint64_t>(entry, 0x38);
            if (F<std::uint64_t>(rec, 0x20) == 0) {
                if (sub_140647f20(core, entry + 0x10, lease, F<std::uint32_t>(rec, 0x14), tmp) == 0)
                    ThrowInvalidArgument(GB_GP(const char, 0x140c97efb));  // "costume atlas frame missing"
            } else {
                sub_140646b20(tmp, core, entry + 0x10, lease, rec + 0x18, F<std::uint64_t>(self, 0x58));
                MoveAssignStr(slot - 0x30, tmp);
                MoveAssignStr(slot - 0x10, tmp + 0x20);
                std::memcpy(slot + 0x10, tmp + 0x40, 0x20);
                DisposeStr(tmp + 0x20);
                DisposeStr(tmp);
            }
            vb = F<char*>(entry, 0x60);
            ++i;
            off += 0x38;
            slot += 0x60;
            std::uint64_t count = static_cast<std::uint64_t>((F<char*>(entry, 0x68) - vb) >> 3) * 0x6db6db6db6db6db7ull;
            if (i >= count) break;
        }
    }
    char* eb = F<char*>(entry, 0x78);
    if (F<char*>(entry, 0x80) != eb) {
        if (F<std::uint64_t>(self, 0x50) != F<std::uint64_t>(*F<char**>(self, 0x10), 0x40))
            ThrowLogicError(GB_GP(const char, 0x140c97f18));  // "costume particle world is unavailable"
        alignas(16) char desc[0x128];
        std::uint64_t i = 0;
        do {
            std::memcpy(desc, GB_GP(const char, 0x140b9c540), 0x128);
            char* rec = eb + (i << 7);
            std::memcpy(desc, rec + 0x18, 0x65);
            F<std::uint32_t>(desc, 0x90) = 0x100;
            F<std::uint8_t>(desc, 0x9a) = 0;
            std::uint64_t h = sub_1406aced0(F<void*>(self, 0x10), entry + 0x10, F<std::uint64_t>(entry, 0x30), desc);
            eb = F<char*>(entry, 0x78);
            F<std::uint64_t>(entry, 0x690 + static_cast<std::ptrdiff_t>(i * 0x50)) = h;
            ++i;
        } while (i < static_cast<std::uint64_t>((F<char*>(entry, 0x80) - eb) >> 7));
    }
}

// 0x14069b960: nameplate model: replace the label snapshot (vector of
// 0x70-byte labels: int32 id +0x00, std::string text +0x08, byte +0x28,
// doubles +0x30..+0x68) after validating every label.  model (*ctx):
// +0x30/+0x38/+0x40 label vector, +0x48 active world.
void NameplateModel_SetLabels(char** ctx, char** labels) {
    char* end = labels[1];
    char* begin = labels[0];
    std::int64_t bytes = end - begin;
    if (bytes > 0x7000)
        ThrowInvalidArgument(GB_GP(const char, 0x140c98028));  // "nameplate label snapshot exceeds active-world bounds"
    char* m = *ctx;
    if (F<std::uint64_t>(m, 0x48) == 0 && begin != end)
        ThrowInvalidArgument(GB_GP(const char, 0x140c98028));
    // std::set<int> of seen ids: compare +0x00, header +0x08 (root +0x10,
    // leftmost +0x18, rightmost +0x20, count +0x28).
    struct SeenSet {
        alignas(16) char s[0x30];
        bool live;
        ~SeenSet() {
            if (live) sub_14008b790(F<void*>(s, 0x10));
        }
    } seen;
    F<std::int32_t>(seen.s, 0x8) = 0;
    F<void*>(seen.s, 0x10) = nullptr;
    F<char*>(seen.s, 0x18) = seen.s + 0x8;
    F<char*>(seen.s, 0x20) = seen.s + 0x8;
    F<std::uint64_t>(seen.s, 0x28) = 0;
    seen.live = true;
    const char* coord = GB_GP(const char, 0x140c98060);  // "nameplate label coordinate outside its finite range"
    const char* dim = GB_GP(const char, 0x140c980c8);    // "nameplate label dimension outside its finite range"
    for (char* l = begin; l != end; l += 0x70) {
        if (F<std::int32_t>(l, 0) < 0 || F<std::uint64_t>(l, 0x10) > 0x200 ||
            sub_140a3ad40(l + 0x8, 0, 0) != -1)
            ThrowInvalidArgument(GB_GP(const char, 0x140c98098));  // "invalid or duplicate native nameplate label"
        struct {
            void* it;
            std::uint8_t inserted;
        } ins;
        sub_14009cee0(&ins, seen.s, l);
        if (ins.inserted == 0) ThrowInvalidArgument(GB_GP(const char, 0x140c98098));
        double a = Abs(F<double>(l, 0x30));
        if (!(1.7976931348623157e308 >= a) || a > 1048576.0) ThrowInvalidArgument(coord);
        a = Abs(F<double>(l, 0x38));
        if (!(1.7976931348623157e308 >= a) || a > 1048576.0) ThrowInvalidArgument(coord);
        a = Abs(F<double>(l, 0x50));
        if (!(1.7976931348623157e308 >= a) || a > 1048576.0) ThrowInvalidArgument(coord);
        a = Abs(F<double>(l, 0x58));
        if (!(1.7976931348623157e308 >= a) || a > 1048576.0) ThrowInvalidArgument(coord);
        double v = F<double>(l, 0x40);
        if (NotFinite(v) || 0.0 > v || v > 1048576.0) ThrowInvalidArgument(dim);
        v = F<double>(l, 0x48);
        if (NotFinite(v) || 0.0 > v || v > 1048576.0) ThrowInvalidArgument(dim);
        v = F<double>(l, 0x60);
        if (NotFinite(v) || 0.0 > v || v > 65536.0) ThrowInvalidArgument(dim);
        v = F<double>(l, 0x68);
        if (NotFinite(v) || 0.0 > v || v > 65536.0) ThrowInvalidArgument(dim);
    }
    // Copy the labels into new storage (vector copy constructor).
    end = labels[1];
    begin = labels[0];
    std::uint64_t nbytes = static_cast<std::uint64_t>(end - begin);
    char* nb = nullptr;
    char* ne = nullptr;
    if (nbytes != 0) nb = static_cast<char*>(sub_140af2030(nbytes));
    {
        struct CopyGuard {
            char* b;
            char** cur;
            std::uint64_t size;
            bool live;
            ~CopyGuard() {
                if (!live) return;
                for (char* q = b; q != *cur; q += 0x70) sub_140acf650(q + 0x8);
                if (b != nullptr) sub_140af1ff0(b, size);
            }
        } guard{nb, &ne, nbytes, true};
        ne = nb;
        for (char* s = begin; s != end; s += 0x70) {
            std::uint64_t n = F<std::uint64_t>(s, 0x10);
            char* dp = ne + 0x18;
            F<char*>(ne, 0x8) = dp;
            const char* sp = F<const char*>(s, 0x8);
            F<std::int32_t>(ne, 0) = F<std::int32_t>(s, 0);
            std::uint64_t len = n;
            if (n > 0xf) {
                dp = sub_140ad2550(ne + 0x8, &len, 0);
                F<char*>(ne, 0x8) = dp;
                F<std::uint64_t>(ne, 0x18) = len;
            }
            if (len == 0)
                *dp = *sp;
            else
                std::memcpy(dp, sp, len + 1);
            F<std::uint64_t>(ne, 0x10) = len;
            std::memcpy(ne + 0x40, s + 0x40, 0x10);
            F<std::uint8_t>(ne, 0x28) = F<std::uint8_t>(s, 0x28);
            std::memcpy(ne + 0x30, s + 0x30, 0x10);
            std::memcpy(ne + 0x50, s + 0x50, 0x10);
            std::memcpy(ne + 0x60, s + 0x60, 0x10);
            ne += 0x70;
        }
        guard.live = false;
    }
    m = *ctx;
    char* ob = F<char*>(m, 0x30);
    char* oe = F<char*>(m, 0x38);
    F<char*>(m, 0x30) = nb;
    F<char*>(m, 0x38) = ne;
    char* ocap = F<char*>(m, 0x40);
    F<char*>(m, 0x40) = nb + nbytes;
    for (char* q = ob; q != oe; q += 0x70) DisposeStr(q + 0x8);
    if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(ocap - ob));
    seen.live = false;
    char* x = F<char*>(seen.s, 0x10);
    while (x != nullptr) {
        sub_14008b790(F<void*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x28);
        x = left;
    }
}

// 0x14069c020: avatar presentation model: validate a (package, scope,
// presentation) triple and install a new 0x148-byte presentation record.
// Returns the previous handle counter (0 when the model is unavailable or
// already holds a record).  model (*ctx): +0x00 record, +0x30 owner,
// +0x38 value copied into the record twice, +0x40 handle counter,
// +0x44 counter low dword checked against 0x2ffffffe.
std::uint64_t AvatarPresentation_Install(char** ctx, const char* pkg, std::int64_t scope, const char* pres) {
    std::uint64_t len = F<std::uint64_t>(const_cast<char*>(pkg), 0x8);
    if (len == 0 || len > 0x80 || sub_140a3ad40(pkg, 0x2e, 0) == -1)
        ThrowInvalidArgument(GB_GP(const char, 0x140c98100));  // "avatar presentation requires a qualified package"
    const std::uint8_t* c = F<const std::uint8_t*>(const_cast<char*>(pkg), 0);
    const std::uint8_t* ce = c + len;
    do {
        std::uint32_t ch = *c;
        if (static_cast<std::uint8_t>((ch & 0xffffffdfu) - 0x41u) > 0x19u) {
            std::uint32_t d = ch - 0x2du;
            if (static_cast<std::uint8_t>(d) > 0x32u || ((0xfffbffffffffe004ull >> (d & 63)) & 1u) != 0)
                ThrowInvalidArgument(GB_GP(const char, 0x140c98138));  // "avatar presentation package has invalid characters"
        }
        ++c;
    } while (ce != c);
    sub_14069a230(pres);
    if (scope <= 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140c98170));  // "avatar presentation requires a positive world scope"
    char* m = *ctx;
    if (F<std::uint64_t>(m, 0x30) == 0) return 0;
    if (F<void*>(m, 0) != nullptr) return 0;
    if (F<std::uint32_t>(m, 0x44) > 0x2ffffffeu) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140ac2970(e, GB_GP(const char, 0x140c981a8));  // "avatar presentation handles exhausted"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
    }
    char* r = static_cast<char*>(sub_140af2030(0x148));
    struct RecGuard {
        char* r;
        int stage;  // 1: +0x20 string, 2: +0x40, 3: +0xb8
        ~RecGuard() {
            if (r == nullptr) return;
            if (stage >= 3) sub_140acf650(r + 0xb8);
            if (stage >= 2) sub_140acf650(r + 0x40);
            DisposeStr(r + 0x20);
            sub_140af1ff0(r, 0x148);
        }
    } rg{r, 1};
    std::memset(r, 0, 0x20);
    F<char*>(r, 0x20) = r + 0x30;
    F<std::uint8_t>(r, 0x30) = 0;
    F<std::uint64_t>(r, 0x28) = 0;
    char alloc_tag;
    sub_140075c40(r + 0x40, GB_GP(const char, 0x140c981ce), &alloc_tag);  // "none"
    rg.stage = 2;
    F<std::uint8_t>(r, 0x60) = 1;
    F<std::uint64_t>(r, 0x64) = 0;
    F<std::uint64_t>(r, 0x6c) = 0xffffffff00000000ull;
    std::memset(r + 0x78, 0, 0x40);
    sub_140075c40(r + 0xb8, GB_GP(const char, 0x140c981ce), &alloc_tag);
    rg.stage = 3;
    F<std::uint8_t>(r, 0xd8) = 1;
    F<std::uint64_t>(r, 0xdc) = 0;
    F<std::uint8_t>(r, 0x140) = 0;
    std::memset(r + 0xf0, 0, 0x40);
    F<std::uint64_t>(r, 0xe4) = 0xffffffff00000000ull;
    std::memset(r + 0x130, 0, 0x10);
    {
        // Temporary record image (layout of record +0x00..+0xb8).
        struct Tmp {
            alignas(16) char b[0xb8];
            bool s1, s2;
            ~Tmp() {
                if (s2) DisposeStr(b + 0x40);
                if (s1) DisposeStr(b + 0x20);
            }
        } t;
        t.s1 = t.s2 = false;
        std::memset(t.b, 0, sizeof(t.b));
        m = *ctx;
        F<std::uint64_t>(t.b, 0x8) = static_cast<std::uint64_t>(scope);
        F<std::uint64_t>(t.b, 0x0) = F<std::uint64_t>(m, 0x40);
        F<std::uint64_t>(t.b, 0x10) = F<std::uint64_t>(m, 0x30);
        F<char*>(t.b, 0x20) = t.b + 0x30;
        sub_1400883a0(t.b + 0x20, F<const char*>(const_cast<char*>(pkg), 0), len);
        t.s1 = true;
        F<char*>(t.b, 0x40) = t.b + 0x50;
        sub_1400883a0(t.b + 0x40, F<const char*>(const_cast<char*>(pres), 0), F<std::uint64_t>(const_cast<char*>(pres), 0x8));
        t.s2 = true;
        char* pr = const_cast<char*>(pres);
        F<std::uint8_t>(t.b, 0x60) = F<std::uint8_t>(pr, 0x20);
        F<std::uint64_t>(t.b, 0x64) = F<std::uint64_t>(pr, 0x24);
        F<std::uint64_t>(t.b, 0x6c) = F<std::uint64_t>(pr, 0x2c);
        std::memcpy(t.b + 0x78, pr + 0x38, 0x40);
        std::memcpy(r, t.b, 0x20);
        MoveAssignStr(r + 0x20, t.b + 0x20);
        F<std::uint64_t>(t.b, 0x28) = 0;
        sub_140ad3540(r + 0x40, t.b + 0x40);
        F<std::uint8_t>(r, 0x60) = F<std::uint8_t>(t.b, 0x60);
        F<std::uint64_t>(r, 0x64) = F<std::uint64_t>(t.b, 0x64);
        F<std::uint64_t>(r, 0x6c) = F<std::uint64_t>(t.b, 0x6c);
        std::memcpy(r + 0x78, t.b + 0x78, 0x40);
    }
    sub_140ad2440(r + 0xb8, pres);
    char* pr = const_cast<char*>(pres);
    m = *ctx;
    F<std::uint8_t>(r, 0xd8) = F<std::uint8_t>(pr, 0x20);
    F<std::uint64_t>(r, 0xdc) = F<std::uint64_t>(pr, 0x24);
    F<std::uint64_t>(r, 0xe4) = F<std::uint64_t>(pr, 0x2c);
    std::memcpy(r + 0xf0, pr + 0x38, 0x40);
    std::uint64_t v38 = F<std::uint64_t>(m, 0x38);
    F<std::uint64_t>(r, 0x130) = v38;
    F<std::uint64_t>(r, 0x138) = v38;
    char* old = F<char*>(m, 0);
    F<char*>(m, 0) = r;
    rg.r = nullptr;
    if (old != nullptr) {
        sub_140acf650(old + 0xb8);
        sub_140acf650(old + 0x40);
        sub_140acf650(old + 0x20);
        sub_140af1ff0(old, 0x148);
        m = *ctx;
    }
    std::uint64_t h = F<std::uint64_t>(m, 0x40);
    F<std::uint64_t>(m, 0x40) = h + 1;
    return h;
}

namespace {

// Local std::string temporary (SSO buffer inline) with its destructor.
struct LocalStr {
    alignas(8) char s[0x20];
    bool live = false;
    ~LocalStr() {
        if (live) DisposeStr(s);
    }
    void Construct(const char* p, std::uint64_t n) {
        F<char*>(s, 0) = s + 0x10;
        sub_1400883a0(s, p, n);
        live = true;
    }
};

}  // namespace

// 0x14069c670: avatar presentation model: retarget the installed record
// (handle `handle`, package *pkg) to the presentation `pres`, blending the
// four offset pairs with smoothstep over the record's duration.  Returns
// 1 when applied, 0 when the record does not match.
std::uint64_t AvatarPresentation_Update(char** ctx, const std::uint64_t* pkg, std::uint64_t handle, const char* pres) {
    char* m = *ctx;
    char* rec = F<char*>(m, 0);
    if (rec == nullptr) return 0;
    if (F<std::uint64_t>(rec, 0) != handle) return 0;
    std::uint64_t n = F<std::uint64_t>(rec, 0x28);
    if (n != pkg[1]) return 0;
    if (n != 0 && std::memcmp(F<const void*>(rec, 0x20), reinterpret_cast<const void*>(pkg[0]), n) != 0) return 0;
    sub_14069a230(pres);
    char* pr = const_cast<char*>(pres);
    // tmp1: image of the new presentation.
    LocalStr t1s;
    t1s.Construct(F<const char*>(pr, 0), F<std::uint64_t>(pr, 0x8));
    std::uint8_t t1_b = F<std::uint8_t>(pr, 0x20);
    std::uint64_t t1_q24 = F<std::uint64_t>(pr, 0x24);
    std::uint64_t t1_q2c = F<std::uint64_t>(pr, 0x2c);
    alignas(16) char t1_v[0x40];
    std::memcpy(t1_v, pr + 0x38, 0x40);
    char* mm = *ctx;
    char* r0 = F<char*>(mm, 0);
    // tmp2: image of record +0x00..+0xb8.
    alignas(16) char t2_head[0x20];
    std::memcpy(t2_head, r0, 0x20);
    LocalStr t2s1;
    t2s1.Construct(F<const char*>(r0, 0x20), F<std::uint64_t>(r0, 0x28));
    LocalStr t2s2;
    t2s2.Construct(F<const char*>(r0, 0x40), F<std::uint64_t>(r0, 0x48));
    std::uint8_t t2_b = F<std::uint8_t>(r0, 0x60);
    std::uint64_t t2_q64 = F<std::uint64_t>(r0, 0x64);
    std::uint32_t dur = F<std::uint32_t>(r0, 0x6c);
    std::uint64_t t2_q6c = F<std::uint64_t>(r0, 0x6c);
    alignas(16) double t2_v[8];
    std::memcpy(t2_v, r0 + 0x78, 0x40);
    char* r1 = F<char*>(mm, 0);
    double prog = 1.0;
    if (dur != 0) {
        std::uint64_t dt = F<std::uint64_t>(mm, 0x38) - F<std::uint64_t>(r1, 0x130);
        double q = static_cast<double>(dt) / static_cast<double>(dur);
        prog = (q < 1.0) ? q : 1.0;
    }
    {
        LocalStr t3s;
        t3s.Construct(F<const char*>(t2s2.s, 0), F<std::uint64_t>(t2s2.s, 0x8));
        double sm = (3.0 - (prog + prog)) * (prog * prog);
        double out[8];
        for (int k = 0; k < 8; ++k) {
            double base = F<double>(r1, 0xf0 + 8 * k);
            out[k] = (t2_v[k] - base) * sm + base;
        }
        sub_140ad3540(t2s2.s, t3s.s);
        // t2_b/t2_q64/t2_q6c are copied through tmp3 unchanged.
        std::memcpy(t2_v, out, sizeof(out));
    }
    char* rec2 = F<char*>(m, 0);
    F<std::uint64_t>(t2_head, 0x18) = F<std::uint64_t>(mm, 0x38) - F<std::uint64_t>(F<char*>(mm, 0), 0x138);
    std::uint64_t cl = F<std::uint64_t>(rec2, 0x48);
    if (cl != F<std::uint64_t>(pr, 0x8) ||
        (cl != 0 && std::memcmp(F<const void*>(rec2, 0x40), F<const void*>(pr, 0), cl) != 0) ||
        F<std::int32_t>(rec2, 0x64) != F<std::int32_t>(pr, 0x24) ||
        F<std::int32_t>(rec2, 0x68) != F<std::int32_t>(pr, 0x28)) {
        std::uint64_t now = F<std::uint64_t>(*ctx, 0x38);
        F<std::uint8_t>(rec2, 0x140) = 0;
        F<std::uint64_t>(rec2, 0x138) = now;
    }
    sub_140ad3540(rec2 + 0xb8, t2s2.s);
    char* rec3 = F<char*>(m, 0);
    F<std::uint8_t>(rec2, 0xd8) = t2_b;
    F<std::uint64_t>(rec2, 0xdc) = t2_q64;
    F<std::uint64_t>(rec2, 0xe4) = t2_q6c;
    std::memcpy(rec2 + 0xf0, t2_v, 0x40);
    sub_140ad3540(rec3 + 0x40, t1s.s);
    F<std::uint8_t>(rec3, 0x60) = t1_b;
    F<std::uint64_t>(rec3, 0x64) = t1_q24;
    F<std::uint64_t>(rec3, 0x6c) = t1_q2c;
    std::memcpy(rec3 + 0x78, t1_v, 0x40);
    F<std::uint64_t>(F<char*>(m, 0), 0x130) = F<std::uint64_t>(*ctx, 0x38);
    return 1;
}

// 0x14069cc90: avatar presentation model: snapshot of the installed record
// with the offset pairs blended (smoothstep over the record duration) into
// the 0xb8-byte presentation `out`.  Returns 1, or 0 without a record.
std::uint64_t AvatarPresentation_Snapshot(char** ctx, char* out) {
    char* m = *ctx;
    char* rec = F<char*>(m, 0);
    if (rec == nullptr) return 0;
    alignas(16) char head[0x20];
    std::memcpy(head, rec, 0x20);
    LocalStr s1;
    s1.Construct(F<const char*>(rec, 0x20), F<std::uint64_t>(rec, 0x28));
    LocalStr s2;
    s2.Construct(F<const char*>(rec, 0x40), F<std::uint64_t>(rec, 0x48));
    std::uint8_t b60 = F<std::uint8_t>(rec, 0x60);
    std::uint64_t q64 = F<std::uint64_t>(rec, 0x64);
    std::uint32_t dur = F<std::uint32_t>(rec, 0x6c);
    std::uint64_t q6c = F<std::uint64_t>(rec, 0x6c);
    alignas(16) double vec[8];
    std::memcpy(vec, rec + 0x78, 0x40);
    char* r1 = F<char*>(m, 0);
    double prog = 1.0;
    if (dur != 0) {
        std::uint64_t dt = F<std::uint64_t>(m, 0x38) - F<std::uint64_t>(r1, 0x130);
        double q = static_cast<double>(dt) / static_cast<double>(dur);
        prog = (q < 1.0) ? q : 1.0;
    }
    {
        LocalStr t3;
        t3.Construct(F<const char*>(s2.s, 0), F<std::uint64_t>(s2.s, 0x8));
        double sm = (3.0 - (prog + prog)) * (prog * prog);
        double blended[8];
        for (int k = 0; k < 8; ++k) {
            double base = F<double>(r1, 0xf0 + 8 * k);
            blended[k] = (vec[k] - base) * sm + base;
        }
        MoveAssignStr(s2.s, t3.s);
        std::memcpy(vec, blended, sizeof(blended));
    }
    F<std::uint64_t>(out, 0x18) = F<std::uint64_t>(m, 0x38) - F<std::uint64_t>(F<char*>(m, 0), 0x138);
    F<std::uint64_t>(out, 0x10) = F<std::uint64_t>(head, 0x10);
    std::memcpy(out, head, 0x10);
    MoveAssignStr(out + 0x20, s1.s);
    MoveAssignStr(out + 0x40, s2.s);
    F<std::uint8_t>(out, 0x60) = b60;
    F<std::uint64_t>(out, 0x64) = q64;
    F<std::uint64_t>(out, 0x6c) = q6c;
    std::memcpy(out + 0x78, vec, 0x40);
    return 1;
}

}  // namespace gt::avatar

GB_HOOK(0x140699c80, gt::avatar::Delete80_699c80)
GB_HOOK(0x140699c90, gt::avatar::Delete80_699c90)
GB_HOOK(0x140699ca0, gt::avatar::ValidateNameplateStyle)
GB_HOOK(0x140699de0, gt::avatar::ValidateMotionFields)
GB_HOOK(0x14069a230, gt::avatar::ValidateAvatarPresentation)
GB_HOOK(0x14069a560, gt::avatar::CostumeEntry_Resolve)
GB_HOOK(0x14069aa50, gt::avatar::RbU64_GetInsertUniquePos)
// 0x14069ab20 not hooked: 1-byte entry, only 2 bytes before the next function.
GB_HOOK(0x14069ab30, gt::avatar::AvatarModel_SetWorldClock)
GB_HOOK(0x14069ac80, gt::avatar::CheckFiniteRange)
GB_HOOK(0x14069ad00, gt::avatar::CostumeModel_Erase)
GB_HOOK(0x14069b080, gt::avatar::CostumeTree_Erase)
GB_HOOK(0x14069b360, gt::avatar::CostumeModel_SetWorldClock)
GB_HOOK(0x14069b480, gt::avatar::IntHash_EraseNode)
GB_HOOK(0x14069b500, gt::avatar::NameplateTree_Erase)
GB_HOOK(0x14069b7e0, gt::avatar::NameplateModel_SetWorldClock)
GB_HOOK(0x14069b960, gt::avatar::NameplateModel_SetLabels)
GB_HOOK(0x14069c020, gt::avatar::AvatarPresentation_Install)
GB_HOOK(0x14069c670, gt::avatar::AvatarPresentation_Update)
GB_HOOK(0x14069cc90, gt::avatar::AvatarPresentation_Snapshot)
