// Batch gt-0406 (work/batches.json index 405): gt-app functions at
// 0x140665200..0x140666363 (presentation sprites, HUD model, presentation
// bindings).
//
//   0x140665200  create a 0x90-byte presentation sprite record: moves a
//                shared_ptr (owner) and a std::function into it, initialises
//                an empty std::map and the limits from the constant at
//                0x140c95250; throws runtime_error("invalid sprite
//                owner/limits") when the owner pointer is null (cleanup pad
//                destroys the half-built record and frees 0x90 bytes).
//   0x1406653a0  empty function (ret).
//   0x1406653b0  geometry validation ("presentation sprite geometry exceeds
//                bounds"), xmm0 keeps the rotation value on success.
//   0x140665550  std::_Rb_tree::_M_erase for 0x38-byte nodes (the original
//                unrolled the recursion eight levels deep; order identical).
//   0x140665700 / 0x140665710  operator delete(p, 0x88) (deleting dtors).
//   0x140665720  map<uint64_t,...>::_M_get_insert_unique_pos.
//   0x1406657e0  copy a HUD string value (type 4, non-empty, length <= limit,
//                no NUL) into a std::string, else runtime_error.
//   0x140665910 / 0x140665a80  presentation binding release lambdas
//                (reentrancy flag +0x70, logic_error when re-entered, flag
//                reset by a cleanup pad on unwind).
//   0x140665bb0  HUD model removal lambda (revision counter +0x2c0,
//                "UI revision exhausted", "HUD model is not reentrant").
//   0x140666010  map<std::string, V>::at (value at node +0x40).
//   0x140666100  map<std::string, V>::find with (ptr, len) key.
//   0x140666200  bind "texture" / "atlas" integer properties.
//
// Translated from text/chunks/14065a8c0.asm; Hex-Rays (JUMPOUT, merged
// landing pads, dropped memcmp lengths) only as a hint.  Cleanup pads are
// reproduced with RAII guards, the throw sites through the original
// __cxa_* runtime and exception constructors.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_405_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::runtime_error(const char*)
void sub_140ac61e0(void* self);                                   // ~runtime_error
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140ac2970(void* self, const char* msg);                  // std exception ctor (typeinfo GOT 0x140d06a90)
void sub_140ac2ad0(void* self);                                   // its destructor
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec890(void* z, void* header);                       // _Rb_tree_rebalance_for_erase
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
std::int64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);     // string::find(char, pos)
int memcmp(const void* a, const void* b, std::size_t n);
void* memcpy(void* d, const void* s, std::size_t n);

// original code
void sub_14065f5a0(void* root);                                   // map _M_erase (sprite record +0x48)
void sub_1400057b0(void* ctrl);                                   // shared_ptr control block release
void sub_14065f1b0(void* a, void* b, std::uint64_t c);
void sub_14065f3b0(void* a, void* b);
std::uint64_t sub_1406474b0(void* a, void* b, std::uint64_t c);
std::uint64_t sub_140645fe0(void* a, void* b, std::uint64_t c);
std::uint64_t sub_1406707a0(void* model);
void sub_1403d7940(void* obj);
std::uint8_t sub_140646770(void* a, void* b, std::uint64_t id, void* out16, void* out4);
std::uint8_t sub_140647f20(void* a, void* b, std::uint64_t id, std::uint32_t d, void* out);
void sub_140493710(bool ok, const char* msg);                    // require(ok, msg)
}

namespace gt::world {

using b405::NodePair;
using b405::RbNode;

namespace {

inline char* ldp(const void* p) { return *reinterpret_cast<char* const*>(p); }
inline std::uint64_t ld64(const void* p) { return *reinterpret_cast<const std::uint64_t*>(p); }
inline void stp(void* p, const void* v) { *reinterpret_cast<const void**>(p) = v; }
inline void st64(void* p, std::uint64_t v) { *reinterpret_cast<std::uint64_t*>(p) = v; }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRevisionError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac2970(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
}

// Resets a reentrancy flag when unwinding through the guarded region.
struct BusyGuard {
    std::uint8_t* flag;
    ~BusyGuard() {
        if (flag != nullptr) *flag = 0;
    }
};

// std::string::_S_compare(memcmp over the shorter length, then length difference
// clamped to int).
inline int CompareKeys(const char* a, std::uint64_t al, const char* b, std::uint64_t bl) {
    std::uint64_t n = (al <= bl) ? al : bl;
    if (n != 0) {
        int r = memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(al - bl);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000LL) return -0x7fffffff - 1;
    return static_cast<int>(d);
}

// lower_bound on a map<uint64_t, ...> (key at node +0x20) starting at root.
inline char* LowerBoundU64(char* root, char* header, std::uint64_t k) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (ld64(x + 0x20) < k) {
            x = ldp(x + 0x18);
        } else {
            y = x;
            x = ldp(x + 0x10);
        }
    }
    return y;
}

inline void DisposeString(char* s) {
    char* p = ldp(s);
    if (p != s + 0x10) sub_140af1ff0(p, ld64(s + 0x10) + 1);
}

// Cleanup pad of 0x140665200: destroys the half-built 0x90-byte record.
struct SpriteRecordGuard {
    char* obj;
    ~SpriteRecordGuard() {
        if (obj == nullptr) return;
        sub_14065f5a0(ldp(obj + 0x50));
        auto mgr = reinterpret_cast<void (*)(void*, void*, int)>(ldp(obj + 0x20));
        if (mgr != nullptr) mgr(obj + 0x10, obj + 0x10, 3);
        if (ldp(obj + 0x8) != nullptr) sub_1400057b0(ldp(obj + 0x8));
        // (the by-value std::function temporary is always empty here)
        sub_140af1ff0(obj, 0x90);
    }
};

}  // namespace

// --- 0x140665200 -------------------------------------------------------------
// a2: std::shared_ptr<Owner> (moved), a3: std::function (moved).
std::uint64_t PresentationSprite_Create(void** out, char* a2, char* a3) {
    char* obj = static_cast<char*>(sub_140af2030(0x90));
    std::uint64_t invoker = ld64(a3 + 0x18);
    std::uint64_t manager = ld64(a3 + 0x10);
    std::uint64_t owner;
    if (manager != 0) {
        std::uint8_t fn[16];
        std::memcpy(fn, a3, 16);
        st64(a3 + 0x10, 0);
        st64(a3 + 0x18, 0);
        std::uint8_t sp[16];
        std::memcpy(sp, a2, 16);
        st64(obj + 0x28, invoker);
        st64(obj + 0x20, manager);
        owner = ld64(sp);
        st64(a2, 0);
        st64(a2 + 8, 0);
        std::memcpy(obj, sp, 16);
        std::memcpy(obj + 0x10, fn, 16);
    } else {
        std::uint8_t sp[16];
        std::memcpy(sp, a2, 16);
        st64(a2, 0);
        st64(a2 + 8, 0);
        std::memcpy(obj, sp, 16);
        owner = ld64(sp);
        st64(obj + 0x10, 0);
        st64(obj + 0x18, 0);
        st64(obj + 0x20, 0);
        st64(obj + 0x28, invoker);
    }
    std::uint8_t limits[16];
    std::memcpy(limits, GB_GP(const std::uint8_t, 0x140c95250), 16);
    st64(obj + 0x68, 0);
    st64(obj + 0x70, 0);
    stp(obj + 0x58, obj + 0x48);
    stp(obj + 0x60, obj + 0x48);
    *reinterpret_cast<std::uint32_t*>(obj + 0x48) = 0;
    st64(obj + 0x50, 0);
    *reinterpret_cast<std::uint16_t*>(obj + 0x88) = 0;
    std::memcpy(obj + 0x30, limits, 16);
    st64(obj + 0x78, 0);
    st64(obj + 0x80, 0);
    if (owner == 0) {
        SpriteRecordGuard g{obj};
        ThrowRuntimeError(GB_GP(const char, 0x140c9512e));  // "invalid sprite owner/limits"
    }
    *out = obj;
    return 0;
}
GB_HOOK(0x140665200, gt::world::PresentationSprite_Create)

// --- 0x1406653a0 -------------------------------------------------------------
void sub_1406653a0_nop() {}
// not hooked: 1-byte entry directly followed by the next function (cannot patch)

// --- 0x1406653b0 -------------------------------------------------------------
// Each check is `comisd a, b; jc throw` i.e. throw unless a >= b (NaN throws).
double PresentationSprite_ValidateGeometry(const char* s) {
    double x = *reinterpret_cast<const double*>(s + 0x48);
    double y;
    double lo, hi, sizeMax;
    if (*reinterpret_cast<const std::int32_t*>(s + 0x40) == 0) {
        if (!(x >= -1000000.0)) goto fail;
        y = *reinterpret_cast<const double*>(s + 0x50);
        sizeMax = 4096.0;
        hi = 1000000.0;
        lo = -1000000.0;
    } else if (*reinterpret_cast<const std::uint8_t*>(s + 0x90) != 0) {
        if (!(x >= -64.0)) goto fail;
        y = *reinterpret_cast<const double*>(s + 0x50);
        lo = -64.0;
        sizeMax = 1.0;
        hi = 64.0;
    } else {
        lo = 0.0;
        if (!(x >= lo)) goto fail;
        sizeMax = 1.0;
        y = *reinterpret_cast<const double*>(s + 0x50);
        hi = sizeMax;
    }
    if (!(y >= lo)) goto fail;
    if (!(hi >= x)) goto fail;
    if (!(hi >= y)) goto fail;
    {
        double w = *reinterpret_cast<const double*>(s + 0x58);
        if (!(w >= 0.0000152587890625)) goto fail;
        double h = *reinterpret_cast<const double*>(s + 0x60);
        if (!(h >= 0.0000152587890625)) goto fail;
        if (!(sizeMax >= w)) goto fail;
        if (!(sizeMax >= h)) goto fail;
        double a = *reinterpret_cast<const double*>(s + 0x68);
        if (!(a >= 0.0)) goto fail;
        if (!(1.0 >= a)) goto fail;
        double b = *reinterpret_cast<const double*>(s + 0x70);
        if (!(b >= 0.0)) goto fail;
        if (!(1.0 >= b)) goto fail;
        double r = *reinterpret_cast<const double*>(s + 0x78);
        if (!(r >= -360.0)) goto fail;
        if (!(360.0 >= r)) goto fail;
        return r;
    }
fail:
    ThrowRuntimeError(GB_GP(const char, 0x140c95260));  // "presentation sprite geometry exceeds bounds"
}
GB_HOOK(0x1406653b0, gt::world::PresentationSprite_ValidateGeometry)

// --- 0x140665550 -------------------------------------------------------------
void RbTree38_Erase(char* x) {
    while (x != nullptr) {
        RbTree38_Erase(ldp(x + 0x18));
        char* left = ldp(x + 0x10);
        sub_140af1ff0(x, 0x38);
        x = left;
    }
}
GB_HOOK(0x140665550, gt::world::RbTree38_Erase)

// --- 0x140665700 / 0x140665710 -----------------------------------------------
void Delete88_a(void* p) { sub_140af1ff0(p, 0x88); }
GB_HOOK(0x140665700, gt::world::Delete88_a)
void Delete88_b(void* p) { sub_140af1ff0(p, 0x88); }
GB_HOOK(0x140665710, gt::world::Delete88_b)

// --- 0x140665720 -------------------------------------------------------------
NodePair* MapU64_GetInsertUniquePos(NodePair* res, char* tree, std::uint64_t k) {
    char* x = ldp(tree + 0x10);
    char* y;
    char* j;
    std::uint64_t jkey;
    if (x == nullptr) {
        y = tree + 0x8;
    } else {
        bool comp;
        do {
            y = x;
            jkey = ld64(x + 0x20);
            comp = k < jkey;
            x = comp ? ldp(x + 0x10) : ldp(x + 0x18);
        } while (x != nullptr);
        if (!comp) {
            j = y;
            goto decide;
        }
    }
    {
        char* leftmost = ldp(tree + 0x18);
        if (y == leftmost) {
            res->second = reinterpret_cast<RbNode*>(leftmost);
            res->first = nullptr;
            return res;
        }
        j = static_cast<char*>(sub_140aec1b0(y));
        jkey = ld64(j + 0x20);
    }
decide:
    if (jkey < k) {
        res->second = reinterpret_cast<RbNode*>(y);
        res->first = nullptr;
    } else {
        res->second = nullptr;
        res->first = reinterpret_cast<RbNode*>(j);
    }
    return res;
}
GB_HOOK(0x140665720, gt::world::MapU64_GetInsertUniquePos)

// --- 0x1406657e0 -------------------------------------------------------------
// value: std::string at +0 (ptr, len +8), type byte +0x30 (4 = string).
char* HudString_Copy(char* out, const char* value, std::uint64_t maxLen) {
    std::int64_t found = 0;
    std::uint64_t len;
    if (*reinterpret_cast<const std::uint8_t*>(value + 0x30) != 4 || (len = ld64(value + 8)) == 0 ||
        maxLen < len || (found = sub_140a3ad40(value, 0, 0)) != -1) {
        ThrowRuntimeError(GB_GP(const char, 0x140c95290));  // "HUD string type/length invalid"
    }
    std::uint64_t n = ld64(value + 8);
    char* dst = out + 0x10;
    stp(out, dst);
    const char* src = ldp(value);
    std::uint64_t cap = n;
    if (n <= 0xf) {
        if (n == 0) {
            *dst = *src;
            st64(out + 8, cap);
            return out;
        }
        memcpy(dst, src, n + 1);
        st64(out + 8, cap);
        return out;
    }
    dst = sub_140ad2550(out, &cap, 0);
    stp(out, dst);
    st64(out + 0x10, cap);
    if (cap == 0) {
        *dst = *src;
        st64(out + 8, cap);
        return out;
    }
    if (cap + 1 != 0) {
        memcpy(dst, src, cap + 1);
        st64(out + 8, cap);
        return out;
    }
    st64(out + 8, static_cast<std::uint64_t>(found));
    return out;
}
GB_HOOK(0x1406657e0, gt::world::HudString_Copy)

// --- 0x140665910 -------------------------------------------------------------
// binding (**closure): +0 a, +0x10 b, +0x20 c, map<u64,{owner +0x28, kind +0x30}>
// header +0x48 (root +0x50, leftmost +0x58), count +0x68, busy +0x70.
void PresentationBinding_ReleaseOwner(char*** closure, const std::uint64_t* ownerPtr) {
    std::uint64_t owner = *ownerPtr;
    char* s = **closure;
    std::uint8_t* busy = reinterpret_cast<std::uint8_t*>(s + 0x70);
    if (*busy != 0) ThrowLogicError(GB_GP(const char, 0x140c952b0));  // "presentation binding is not reentrant"
    *busy = 1;
    BusyGuard g{busy};
    sub_14065f1b0(ldp(s + 0x10), s + 0x20, owner);
    char* header = s + 0x48;
    char* it = ldp(s + 0x58);
    while (it != header) {
        std::uint64_t nodeOwner = ld64(it + 0x28);
        char* cur = it;
        it = static_cast<char*>(sub_140aec260(it));
        if (owner != nodeOwner) continue;
        char* root = ldp(s + 0x50);
        if (root == nullptr) continue;
        std::uint64_t k = ld64(cur + 0x20);
        char* f = LowerBoundU64(root, header, k);
        if (f == header || k < ld64(f + 0x20)) continue;
        if (*reinterpret_cast<const std::int32_t*>(f + 0x30) != 0)
            sub_1406474b0(ldp(s), s + 0x20, k);
        else
            sub_140645fe0(ldp(s), s + 0x20, k);
        sub_140af1ff0(sub_140aec890(f, header), 0x38);
        st64(s + 0x68, ld64(s + 0x68) - 1);
    }
    g.flag = nullptr;
    *busy = 0;
}
GB_HOOK(0x140665910, gt::world::PresentationBinding_ReleaseOwner)

// --- 0x140665a80 -------------------------------------------------------------
void PresentationBinding_ReleaseAll(char*** closure) {
    char* s = **closure;
    std::uint8_t* busy = reinterpret_cast<std::uint8_t*>(s + 0x70);
    if (*busy != 0) ThrowLogicError(GB_GP(const char, 0x140c952b0));  // "presentation binding is not reentrant"
    *busy = 1;
    BusyGuard g{busy};
    sub_14065f3b0(ldp(s + 0x10), s + 0x20);
    char* header = s + 0x48;
    if (ld64(s + 0x68) != 0) {
        for (;;) {
            char* root = ldp(s + 0x50);
            if (root == nullptr) break;
            std::uint64_t k = ld64(ldp(s + 0x58) + 0x20);
            char* f = LowerBoundU64(root, header, k);
            if (header == f || k < ld64(f + 0x20)) continue;
            if (*reinterpret_cast<const std::int32_t*>(f + 0x30) != 0)
                sub_1406474b0(ldp(s), s + 0x20, k);
            else
                sub_140645fe0(ldp(s), s + 0x20, k);
            sub_140af1ff0(sub_140aec890(f, header), 0x38);
            std::uint64_t c = ld64(s + 0x68) - 1;
            st64(s + 0x68, c);
            if (c == 0) break;
        }
    }
    g.flag = nullptr;
    *busy = 0;
}
GB_HOOK(0x140665a80, gt::world::PresentationBinding_ReleaseAll)

// --- 0x140665bb0 -------------------------------------------------------------
// closure: +0 -> model holder, +0x10/+0x18 name (std::string ptr/len).
// model: +0x10 a, map +0x28 (root +0x30, leftmost +0x38, count +0x48), busy +0x58,
// map +0x80 (root +0x88, count +0xa0), map +0x130 (root +0x138, count +0x150),
// revision +0x2c0.
std::uint64_t HudModel_RemoveByName(char** closure, const std::uint64_t* ownerPtr) {
    char* c = *closure;
    std::uint64_t owner = *ownerPtr;
    char** holder = reinterpret_cast<char**>(ldp(c));
    char* model0 = *holder;
    std::uint8_t* busy = reinterpret_cast<std::uint8_t*>(model0 + 0x58);
    if (*busy != 0) ThrowLogicError(GB_GP(const char, 0x140c952d6));  // "HUD model is not reentrant"
    char* it = ldp(model0 + 0x38);
    *busy = 1;
    BusyGuard g{busy};
    char* m = model0;
    while (it != m + 0x28) {
        std::uint64_t nlen = ld64(it + 0x58);
        if (!(nlen == ld64(c + 0x18) && (nlen == 0 || memcmp(ldp(it + 0x50), ldp(c + 0x10), nlen) == 0) &&
              owner == ld64(it + 0x38))) {
            it = static_cast<char*>(sub_140aec260(it));
            continue;
        }
        char* next = static_cast<char*>(sub_140aec260(it));
        std::uint64_t k = ld64(it + 0x20);
        std::uint64_t rev = ld64(m + 0x2c0);
        if (rev == 0x7fffffffffffffffULL) ThrowRevisionError(GB_GP(const char, 0x140c952f1));  // "UI revision exhausted"
        char* header = m + 0x28;
        st64(m + 0x2c0, rev + 1);
        char* root = ldp(m + 0x30);
        if (root != nullptr) {
            char* f = LowerBoundU64(root, header, k);
            if (f != header && !(k < ld64(f + 0x20))) {
                std::uint64_t handle = ld64(f + 0x130);
                if (handle != 0) {
                    char* a = ldp(m + 0x10);
                    if (a != nullptr) {
                        if (*reinterpret_cast<const std::int32_t*>(f + 0x70) != 0)
                            sub_1406474b0(a, f + 0x50, handle);
                        else
                            sub_140645fe0(a, f + 0x50, handle);
                        st64(f + 0x130, 0);
                    }
                }
                char* r2 = ldp(m + 0x138);
                if (r2 != nullptr) {
                    char* h2 = m + 0x130;
                    char* f2 = LowerBoundU64(r2, h2, k);
                    if (f2 != h2 && !(k < ld64(f2 + 0x20))) {
                        sub_140af1ff0(sub_140aec890(f2, h2), 0x28);
                        st64(m + 0x150, ld64(m + 0x150) - 1);
                    }
                }
                char* r3 = ldp(m + 0x88);
                if (r3 != nullptr) {
                    char* h3 = m + 0x80;
                    char* f3 = LowerBoundU64(r3, h3, k);
                    if (h3 != f3 && !(k < ld64(f3 + 0x20))) {
                        char* n3 = static_cast<char*>(sub_140aec890(f3, h3));
                        sub_1403d7940(n3 + 0x60);
                        DisposeString(n3 + 0x40);
                        sub_140af1ff0(n3, 0x1c0);
                        st64(m + 0xa0, ld64(m + 0xa0) - 1);
                    }
                }
                char* n = static_cast<char*>(sub_140aec890(f, header));
                DisposeString(n + 0x160);
                DisposeString(n + 0x140);
                DisposeString(n + 0xf0);
                DisposeString(n + 0xd0);
                DisposeString(n + 0xb0);
                DisposeString(n + 0x88);
                DisposeString(n + 0x50);
                sub_140af1ff0(n, 0x1a8);
                st64(m + 0x48, ld64(m + 0x48) - 1);
                m = *holder;
            }
        }
        it = next;
    }
    std::uint64_t result = sub_1406707a0(m);
    g.flag = nullptr;
    *busy = 0;
    return result;
}
GB_HOOK(0x140665bb0, gt::world::HudModel_RemoveByName)

// --- 0x140666100 -------------------------------------------------------------
char* MapStr_Find(char* tree, const char* key, std::uint64_t klen) {
    char* x = ldp(tree + 0x10);
    char* header = tree + 0x8;
    if (x == nullptr) return header;
    char* y = header;
    while (x != nullptr) {
        if (CompareKeys(ldp(x + 0x20), ld64(x + 0x28), key, klen) < 0) {
            x = ldp(x + 0x18);
        } else {
            y = x;
            x = ldp(x + 0x10);
        }
    }
    if (header == y) return y;
    if (CompareKeys(key, klen, ldp(y + 0x20), ld64(y + 0x28)) < 0) return header;
    return y;
}

// --- 0x140666010 -------------------------------------------------------------
char* MapStr_At(char* tree, const std::uint64_t* key) {
    char* x = ldp(tree + 0x10);
    if (x != nullptr) {
        char* header = tree + 0x8;
        const char* kp = reinterpret_cast<const char*>(key[0]);
        std::uint64_t kl = key[1];
        char* y = header;
        while (x != nullptr) {
            if (CompareKeys(ldp(x + 0x20), ld64(x + 0x28), kp, kl) < 0) {
                x = ldp(x + 0x18);
            } else {
                y = x;
                x = ldp(x + 0x10);
            }
        }
        if (header != y && CompareKeys(kp, kl, ldp(y + 0x20), ld64(y + 0x28)) >= 0) return y + 0x40;
    }
    sub_140b99a80(GB_GP(const char, 0x140c95307));  // "map::at"
}
GB_HOOK(0x140666010, gt::world::MapStr_At)
GB_HOOK(0x140666100, gt::world::MapStr_Find)

// --- 0x140666200 -------------------------------------------------------------
// a1: +0 a, +0x20 b; props: map<std::string, value> (value type byte at node
// +0x70, 2 = integer; integer at node +0x40).
void PresentationProps_BindTexture(char* a1, char* props) {
    // Stack scratch: a std::string temporary for the key, whose storage the
    // original reuses as the out parameter of the binding calls.
    struct {
        char* p;
        std::uint64_t len;
        char buf[16];
    } tmp;
    std::int32_t out4;
    char* header = props + 0x8;
    tmp.p = tmp.buf;
    std::memcpy(tmp.buf, "texture", 8);
    tmp.len = 7;
    char* n = MapStr_Find(props, tmp.buf, 7);
    if (header != n) {
        if (*reinterpret_cast<const std::uint8_t*>(n + 0x70) != 2) goto bad_type;
        char* a = ldp(a1);
        sub_140493710(static_cast<std::int64_t>(ld64(n + 0x40)) > 0,
                      GB_GP(const char, 0x140c95310));  // "presentation integer type/range invalid"
        std::uint8_t ok = sub_140646770(a, a1 + 0x20, ld64(n + 0x40), &tmp, &out4);
        sub_140493710(ok != 0, GB_GP(const char, 0x140c95338));  // "presentation texture is stale, foreign or wrong kind"
    }
    tmp.p = tmp.buf;
    std::memcpy(tmp.buf, "atlas", 6);
    tmp.len = 5;
    n = MapStr_Find(props, tmp.buf, 5);
    if (header == n) return;
    if (*reinterpret_cast<const std::uint8_t*>(n + 0x70) == 2) {
        char* a = ldp(a1);
        sub_140493710(static_cast<std::int64_t>(ld64(n + 0x40)) > 0,
                      GB_GP(const char, 0x140c95310));  // "presentation integer type/range invalid"
        std::uint8_t ok = sub_140647f20(a, a1 + 0x20, ld64(n + 0x40), 0, &tmp);
        sub_140493710(ok != 0, GB_GP(const char, 0x140c95370));  // "presentation atlas is stale, foreign or wrong kind"
        return;
    }
bad_type:
    sub_140493710(false, GB_GP(const char, 0x140c95310));
    __builtin_trap();  // original: mov rax,[0]; ud2
}
GB_HOOK(0x140666200, gt::world::PresentationProps_BindTexture)

}  // namespace gt::world
