// Batch gt-0404 (work/batches.json index 403): 0x140651d40 .. 0x14065a8bd.
//
// Pre-conversion pass. Translated from rebuild-asm/text/chunks/140651d40.asm
// with the ida-full Hex-Rays output as a hint (it drops register arguments
// and mangles every landing pad here). Landing pads follow the LSDA
// call-site tables (gb-analysis-scratch/b258/lsda.py, catch types decoded in
// gb-analysis-scratch/b403/).
//
// All functions belong to the "sprite model" (strings: "sprite model is not
// reentrant", "sprite world generation stale", "sprite clock decreased",
// "sprite asset stale or foreign", "sprite ..."), which sits on top of the
// texture asset core converted in gt-0401.cpp. Layout notes are in
// include_pending/batch_403_types.hpp.
//
//   0x140659050  std::__introsort_loop over 0x230-byte sprite records
//                (key: i32 +0x88, i32 +0xd0, u64 +0x00)
//   0x140659680  std::map<u64, ...>::_M_get_insert_unique_pos
//   0x140659740  rebuild sprite quad corners and UVs
//   0x1406599d0  throw logic_error if the sprite model is busy
//   0x140659a40  prune stale sprite entries
//   0x140659c90  validate a sprite description
//   0x14065a1d0  bind a sprite entry to its asset (lease + metadata)
//   0x14065a5c0  advance world generation / sprite clock
//   0x14065a850  sprite clock getter
//
// Not converted here (see manifest): 0x140651d40, 0x1406539b0, 0x140655b40,
// 0x1406582a0 - the large std::sort helpers (insertion sort, make_heap,
// pop_heap, swap) that move whole 0x230-byte records with inlined
// std::string moves. They are called through their original entries.
#include <cmath>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_400_types.hpp"
#include "../../include_pending/batch_403_types.hpp"

using gt::world::b400::ClipRef;
using gt::world::b400::RawString;
using gt::world::b403::CatalogInfo;
using gt::world::b403::NodePair;

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* ex);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);         // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                         // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                          // ~logic_error
void sub_140ac6080(void* self, const char* msg);                         // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                          // ~invalid_argument
void* sub_140aec260(void* node);                                         // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                         // _Rb_tree_decrement
void* sub_140aec890(void* node, void* header);                           // _Rb_tree_rebalance_for_erase
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(p, n)
void sub_1409e16d0(double x, double* s, double* c);                      // sincos
// original code
void sub_140493710(std::uint8_t ok, const char* msg);                    // check -> invalid_argument
void sub_1406582a0(void* a, void* b);                                    // swap two 0x230-byte records
void sub_1406539b0(void* first, void* last);                             // make_heap
void sub_140655b40(void* first, void* last, void* result);               // pop_heap
void sub_140659050(void* first, void* last, std::int64_t depth);         // __introsort_loop (self)
std::uint32_t sub_140645fe0(void* handle, const void* key, std::uint64_t id);  // release texture lease
std::uint64_t sub_1406474b0(void* handle, const void* key, std::uint64_t id);  // release atlas lease
std::uint64_t sub_1406463e0(void* handle, const void* key, std::uint64_t id);  // acquire texture lease
std::uint64_t sub_140647920(void* handle, const void* key, std::uint64_t id);  // acquire atlas lease
std::uint32_t sub_140646770(void* handle, const void* key, std::uint64_t id, std::uint32_t* w,
                            std::uint32_t* h);                           // texture dimensions
std::uint32_t sub_140647f20(void* handle, const void* key, std::uint64_t id, std::uint32_t index,
                            void* frame16);                              // atlas frame
ClipRef* sub_140646b20(ClipRef* out, void* handle, const void* key, std::uint64_t id,
                       const void* clip, std::uint64_t value);           // resolve animation clip
void sub_140648050(CatalogInfo* out, void* handle);                      // catalog info
void sub_140b81450(void* model, void* entry);                            // release an entry's lease
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

template <class T>
inline T& F(const void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(base)) + off);
}

// Frees an allocated exception object if its constructor throws.
struct ExcAllocGuard {
    void* obj;
    ~ExcAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// Clears the sprite model busy flag (model+0x88) on every exit (0x14065a5c0).
struct BusyGuard {
    u8* model;
    ~BusyGuard() { model[0x88] = 0; }
};

[[noreturn]] void ThrowLogic(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        ExcAllocGuard g{ex};
        sub_140aa5ba0(ex, msg);
        g.obj = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalid(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        ExcAllocGuard g{ex};
        sub_140ac6080(ex, msg);
        g.obj = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// model[0x89] = 1; throw std::logic_error("sprite model is not reentrant").
[[noreturn]] void ThrowNotReentrant(u8* model) {
    model[0x89] = 1;
    ThrowLogic(GB_GP(const char, 0x140c949eb));  // "sprite model is not reentrant"
}

constexpr std::int64_t kRec = 0x230;  // sprite record stride

// Sort key: i32 +0x88, then i32 +0xd0, then u64 +0x00 (unsigned).
inline bool RecLess(const u8* a, const u8* b) {
    i32 a88 = F<i32>(a, 0x88), b88 = F<i32>(b, 0x88);
    if (a88 != b88) return a88 < b88;
    i32 ad0 = F<i32>(a, 0xd0), bd0 = F<i32>(b, 0xd0);
    if (ad0 != bd0) return ad0 < bd0;
    return F<u64>(a, 0x00) < F<u64>(b, 0x00);
}

// std::__move_median_to_first(result, a, b, c).
inline void MoveMedianToFirst(u8* result, u8* a, u8* b, u8* c) {
    if (RecLess(a, b)) {
        if (RecLess(b, c))
            sub_1406582a0(result, b);
        else if (RecLess(a, c))
            sub_1406582a0(result, c);
        else
            sub_1406582a0(result, a);
    } else if (RecLess(a, c)) {
        sub_1406582a0(result, a);
    } else if (RecLess(b, c)) {
        sub_1406582a0(result, c);
    } else {
        sub_1406582a0(result, b);
    }
}

// std::__unguarded_partition_pivot(first, last).
inline u8* PartitionPivot(u8* first, u8* last) {
    i64 n = (last - first) / kRec;
    u8* mid = first + (n / 2) * kRec;
    MoveMedianToFirst(first, first + kRec, mid, last - kRec);
    u8* lo = first + kRec;
    u8* hi = last;
    for (;;) {
        while (RecLess(lo, first)) lo += kRec;
        hi -= kRec;
        while (RecLess(first, hi)) hi -= kRec;
        if (!(lo < hi)) return lo;
        sub_1406582a0(lo, hi);
        lo += kRec;
    }
}

// Releases the asset lease of a map node (entry = node+0x28) if it holds one.
inline void ReleaseNodeLease(u8* model, u8* node) {
    u64 lease = F<u64>(node, 0x130);
    if (lease != 0) {
        if (F<i32>(node, 0x70) != 0)
            sub_1406474b0(F<void*>(model, 0x00), node + 0x50, lease);
        else
            sub_140645fe0(F<void*>(model, 0x00), node + 0x50, lease);
        F<u64>(node, 0x130) = 0;
    }
}

inline void DisposeString(u8* node, std::int64_t off) {
    char* p = F<char*>(node, off);
    if (p != reinterpret_cast<char*>(node + off + 0x10)) sub_140af1ff0(p, F<u64>(node, off + 0x10) + 1);
}

// Releases the node's lease, unlinks and frees it; returns the next node.
// layout: node 0x1f0 bytes, std::string at +0x50, +0x88, +0x138, +0x158, +0x1b8
inline u8* EraseNode(u8* model, u8* node) {
    ReleaseNodeLease(model, node);
    u8* next = static_cast<u8*>(sub_140aec260(node));
    u8* n = static_cast<u8*>(sub_140aec890(node, model + 0x48));
    DisposeString(n, 0x1b8);
    DisposeString(n, 0x158);
    DisposeString(n, 0x138);
    DisposeString(n, 0x88);
    DisposeString(n, 0x50);
    sub_140af1ff0(n, 0x1f0);
    F<u64>(model, 0x68) -= 1;
    return next;
}

// Inlined std::string move assignment (dst = std::move(*src)) as compiled in
// 0x14065a1d0; the moved-from source only gets its first char cleared.
inline void MoveAssign(RawString* dst, RawString* src) {
    char* dp = dst->ptr;
    char* sp = src->ptr;
    char* clear;
    if (dp == dst->buf || sp == src->buf) {
        if (sp == src->buf) {
            u64 n = src->len;
            if (n != 0) {
                if (n == 1)
                    dst->ptr[0] = src->buf[0];
                else
                    std::memcpy(dst->ptr, src->buf, n);
                n = src->len;
            }
            dst->ptr[n] = 0;
            clear = src->ptr;
            dst->len = n;
        } else {
            dst->ptr = sp;
            dst->len = src->len;
            dst->cap = src->cap;
            src->ptr = src->buf;
            clear = src->buf;
        }
    } else {
        u64 old_cap = dst->cap;
        dst->ptr = sp;
        dst->len = src->len;
        dst->cap = src->cap;
        if (dp != nullptr) {
            src->ptr = dp;
            src->cap = old_cap;
            clear = dp;
        } else {
            src->ptr = src->buf;
            clear = src->buf;
        }
    }
    clear[0] = 0;
}

inline void DisposeRaw(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

}  // namespace

// 0x140659050. std::__introsort_loop(first, last, depth_limit) over 0x230-byte
// records (16-element threshold = 0x2300 bytes). The binary unrolls one
// recursion level; this is the same algorithm.
void SpriteIntrosortLoop(u8* first, u8* last, i64 depth) {
    while (last - first > 16 * kRec) {
        if (depth == 0) {
            sub_1406539b0(first, last);
            while (last - first > kRec) {
                last -= kRec;
                sub_140655b40(first, last, last);
            }
            return;
        }
        --depth;
        u8* cut = PartitionPivot(first, last);
        sub_140659050(cut, last, depth);
        last = cut;
    }
}

// 0x140659680. std::_Rb_tree<u64, ...>::_M_get_insert_unique_pos(key).
// Hidden result pointer in rcx; tree: header +0x08, root +0x10, leftmost +0x18.
NodePair* SpriteMapGetInsertUniquePos(NodePair* out, u8* tree, u64 key) {
    u8* x = F<u8*>(tree, 0x10);
    u8* y = tree + 0x08;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = key < F<u64>(x, 0x20);
        x = comp ? F<u8*>(x, 0x10) : F<u8*>(x, 0x18);
    }
    u8* j = y;
    if (comp) {
        if (j == F<u8*>(tree, 0x18)) {
            out->second = y;
            out->first = nullptr;
            return out;
        }
        j = static_cast<u8*>(sub_140aec1b0(j));
    }
    if (F<u64>(j, 0x20) < key) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = j;
    }
    return out;
}

// 0x140659740. Rebuilds the four quad corners (+0x1a8..+0x1e8) from
// position +0x90, size +0xa0, pivot +0xb0 and rotation (degrees) +0xc0, and,
// unless the kind (+0x48) is 3, the UVs (+0x1e8..+0x228) from the frame rect
// (+0x190) and texture size (+0x168), honouring flip flags +0xcc/+0xcd.
void SpriteUpdateQuad(u8* e) {
    double s, c;
    sub_1409e16d0(GB_G(double, 0x140c951d8) * F<double>(e, 0xc0), &s, &c);  // pi/180

    const double a0 = F<double>(e, 0xa0);
    const double a8 = F<double>(e, 0xa8);
    const double b0 = F<double>(e, 0xb0);
    const double b8 = F<double>(e, 0xb8);
    const double q90 = F<double>(e, 0x90);
    const double q98 = F<double>(e, 0x98);

    const double p0 = -a0 * b0;
    const double p1 = -a8 * b8;
    const double q = b8 * -a8;
    const double r = -a0 * b0;
    const double sa = a0 + p0;
    const double sb = a8 + p1;

    // corner 0
    {
        double x0 = p0 * c + q90;
        double y0 = p0 * s + q98;
        F<double>(e, 0x1a8) = x0 - p1 * s;
        F<double>(e, 0x1b0) = y0 + p1 * c;
    }
    const double xa = sa * c + q90;
    const double ya = sa * s + q98;
    // corner 1
    {
        double qs = q * s;
        double qc = q * c;
        F<double>(e, 0x1b8) = xa - qs;
        F<double>(e, 0x1c0) = qc + ya;
    }
    const double bs = sb * s;
    const double bc = sb * c;
    // corner 2
    F<double>(e, 0x1c8) = xa - bs;
    F<double>(e, 0x1d0) = ya + bc;
    // corner 3
    {
        double xr = r * c + q90;
        double yr = r * s + q98;
        F<double>(e, 0x1d8) = xr - bs;
        F<double>(e, 0x1e0) = yr + bc;
    }

    if (F<i32>(e, 0x48) == 3) return;

    const double tw = static_cast<double>(F<u32>(e, 0x168));
    const u32 fx = F<u32>(e, 0x190);
    double u0 = static_cast<double>(fx);
    double u1 = static_cast<double>(static_cast<u32>(fx + F<u32>(e, 0x198)));
    const u32 fy = F<u32>(e, 0x194);
    u0 = u0 / tw;
    const double th = static_cast<double>(F<u32>(e, 0x16c));
    double v1 = static_cast<double>(static_cast<u32>(fy + F<u32>(e, 0x19c)));
    u1 = u1 / tw;
    double v0 = static_cast<double>(fy);
    v1 = v1 / th;
    v0 = v0 / th;

    if (e[0xcc] == 0) {
        double t = u1;
        u1 = u0;
        u0 = t;
    }
    if (e[0xcd] == 0) {
        double t = v1;
        v1 = v0;
        v0 = t;
    }
    F<double>(e, 0x218) = u1;
    F<double>(e, 0x220) = v0;
    F<double>(e, 0x1e8) = u1;
    F<double>(e, 0x1f0) = v1;
    F<double>(e, 0x208) = u0;
    F<double>(e, 0x210) = v0;
    F<double>(e, 0x1f8) = u0;
    F<double>(e, 0x200) = v1;
}

// 0x1406599d0. Throws if the sprite model is busy.
void SpriteModelEnsureNotBusy(u8* model) {
    if (model[0x88] != 0) ThrowNotReentrant(model);
}

// 0x140659a40. Erases every entry whose generation (+0x38) is set and stale,
// that the filter std::function (+0x10) rejects (or throws for), or whose
// asset no longer matches the catalog.
void SpriteModelPrune(u8* model) {
    u8* header = model + 0x48;
    u8* node = F<u8*>(model, 0x58);
    if (node == header) return;
    for (;;) {
        bool erase = false;
        u64 gen = F<u64>(node, 0x38);
        if (gen != 0 && gen != F<u64>(model, 0x70)) {
            erase = true;
        } else {
            u64 id = F<u64>(node, 0x30);
            if (id != 0 && F<void*>(model, 0x20) != nullptr) {
                u64 tmp = id;
                bool ok;
                try {
                    using Invoker = bool (*)(void*, void*, u64*);
                    ok = F<Invoker>(model, 0x28)(model + 0x10, node + 0x50, &tmp);
                } catch (...) {
                    ok = false;
                }
                if (!ok || model[0x89] != 0) erase = true;
            }
            if (!erase && F<i32>(node, 0x70) != 3) {
                CatalogInfo ci;
                sub_140648050(&ci, F<void*>(model, 0x00));
                if (ci.generation_70 != F<u64>(node, 0x128)) {
                    erase = true;
                } else {
                    i32 kind = F<i32>(node, 0x70);
                    u64 lease = F<u64>(node, 0x130);
                    void* h = F<void*>(model, 0x00);
                    u8 ok;
                    if (kind != 0) {
                        u32 index = 0;
                        if (kind == 1) index = F<u32>(node, 0x80);
                        ok = static_cast<u8>(sub_140647f20(h, node + 0x50, lease, index, &ci));
                    } else {
                        u32 w;
                        ok = static_cast<u8>(
                            sub_140646770(h, node + 0x50, lease, &w, reinterpret_cast<u32*>(&ci)));
                    }
                    if (ok == 0) erase = true;
                }
            }
        }
        if (erase) {
            node = EraseNode(model, node);
        } else {
            node = static_cast<u8*>(sub_140aec260(node));
        }
        if (node == header) return;
    }
}

// 0x140659c90. Validates a sprite description; every failed rule throws
// std::invalid_argument through 0x140493710.
void SpriteValidateDesc(u8* d) {
    const i32 kind = F<i32>(d, 0x00);
    const i64 source = F<i64>(d, 0x08);
    u8 ok;
    if (kind == 3) {
        if (source != 0 || static_cast<u32>(F<i32>(d, 0x38) - 1) > 0xfffe)
            sub_140493710(0, GB_GP(const char, 0x140c94a10));  // "sprite source handle/item invalid"
        else
            sub_140493710(1, GB_GP(const char, 0x140c94a10));
        ok = 1;
    } else {
        if (source <= 0 || F<i32>(d, 0x38) != 0)
            sub_140493710(0, GB_GP(const char, 0x140c94a10));
        else
            sub_140493710(1, GB_GP(const char, 0x140c94a10));
        ok = F<u32>(d, 0x00) <= 2;
    }
    sub_140493710(ok, GB_GP(const char, 0x140c94a32));  // "sprite source kind invalid"
    sub_140493710(F<u32>(d, 0x40) <= 1, GB_GP(const char, 0x140c94a50));  // "sprite coordinate space invalid"

    const double kMax = GB_G(double, 0x140c951d0);  // DBL_MAX
    ok = std::fabs(F<double>(d, 0x48)) <= kMax && std::fabs(F<double>(d, 0x50)) <= kMax &&
         std::fabs(F<double>(d, 0x58)) <= kMax && std::fabs(F<double>(d, 0x60)) <= kMax &&
         std::fabs(F<double>(d, 0x68)) <= kMax && std::fabs(F<double>(d, 0x70)) <= kMax &&
         std::fabs(F<double>(d, 0x78)) <= kMax;
    sub_140493710(ok, GB_GP(const char, 0x140c94a70));  // "sprite geometry must be finite"

    const i32 space = F<i32>(d, 0x40);
    const double x = F<double>(d, 0x48);
    {
        double lo, hi, max_size;
        bool pass = true;
        if (space == 0) {
            lo = -1000000.0;
            hi = 1000000.0;
            max_size = 4096.0;
        } else if (d[0x90] != 0) {
            lo = -64.0;
            hi = 64.0;
            max_size = 1.0;
        } else {
            lo = 0.0;
            hi = 1.0;
            max_size = 1.0;
        }
        const double y = F<double>(d, 0x50);
        if (!(x >= lo) || !(y >= lo) || !(hi >= x) || !(hi >= y)) {
            pass = false;
        } else {
            const double w = F<double>(d, 0x58);
            const double eps = 1.52587890625e-05;
            if (!(w >= eps)) {
                pass = false;
            } else {
                const double h = F<double>(d, 0x60);
                pass = h >= eps && max_size >= w && max_size >= h;
            }
        }
        ok = pass;
    }
    sub_140493710(ok, GB_GP(const char, 0x140c94a90));  // "sprite geometry exceeds coordinate-space bounds"

    {
        const double px = F<double>(d, 0x68);
        const double py = F<double>(d, 0x70);
        const double rot = F<double>(d, 0x78);
        ok = px >= 0.0 && 1.0 >= px && py >= 0.0 && 1.0 >= py && rot >= -360.0 && 360.0 >= rot &&
             static_cast<u32>(F<i32>(d, 0x88) + 0x8000) <= 0xffff;
    }
    sub_140493710(ok, GB_GP(const char, 0x140c94ac0));  // "sprite pivot/rotation/order outside bounds"

    if (kind == 3) {
        ok = F<i32>(d, 0x10) == 0 && F<u64>(d, 0x20) == 0 && d[0x84] == 0 && d[0x85] == 0 &&
             F<double>(d, 0x78) == 0.0;
        sub_140493710(ok, GB_GP(const char, 0x140c94af0));  // "item sprite does not support atlas, flip or rotation fields"
    } else {
        i32 k = F<i32>(d, 0x00);
        if (k == 0) {
            ok = 0;
            if (F<i32>(d, 0x10) == 0) ok = F<u64>(d, 0x20) == 0;
            sub_140493710(ok, GB_GP(const char, 0x140c94b30));  // "texture sprite has atlas fields"
        } else if (k == 1) {
            sub_140493710(F<u64>(d, 0x20) == 0, GB_GP(const char, 0x140c94b50));  // "static atlas sprite has clip"
        } else {
            ok = 0;
            if (F<i32>(d, 0x10) == 0) ok = F<u64>(d, 0x20) - 1 <= 0x2f;
            sub_140493710(ok, GB_GP(const char, 0x140c94b70));  // "animated sprite clip/frame invalid"
        }
    }

    if (d[0x90] == 0) return;
    ok = 0;
    if (space != 0) {
        const double cx = F<double>(d, 0x98);
        const double cy = F<double>(d, 0xa0);
        const double cw = F<double>(d, 0xa8);
        const double ch = F<double>(d, 0xb0);
        ok = std::fabs(cx) <= kMax && std::fabs(cy) <= kMax && std::fabs(cw) <= kMax &&
             std::fabs(ch) <= kMax && cx >= 0.0 && cy >= 0.0 && cw > 0.0 && ch > 0.0 && 1.0 >= cw &&
             1.0 >= ch && 1.0 - cw >= cx && 1.0 - ch >= cy;
    }
    sub_140493710(ok, GB_GP(const char, 0x140c94b98));  // "sprite clip rectangle must fit viewport"
}

// 0x14065a1d0. Acquires the asset lease of a sprite entry (entry = map node
// +0x28) and fills its asset metadata; on any exception after the lease is
// taken the lease is released (0x140b81450) and the exception rethrown.
void SpriteEntryBindAsset(u8* model, u8* entry, u64 value) {
    if (F<i32>(entry, 0x48) == 3) return;
    void* key = entry + 0x28;
    u64 id = F<u64>(entry, 0x50);
    u64 lease;
    if (F<i32>(entry, 0x48) != 0)
        lease = sub_140647920(F<void*>(model, 0x00), key, id);
    else
        lease = sub_1406463e0(F<void*>(model, 0x00), key, id);
    F<u64>(entry, 0x108) = lease;
    if (lease == 0) ThrowInvalid(GB_GP(const char, 0x140c94bc0));  // "sprite asset stale or foreign"

    try {
        i32 kind = F<i32>(entry, 0x48);
        void* h = F<void*>(model, 0x00);
        if (kind == 0) {
            u32 w, hgt;
            u32 r = sub_140646770(h, key, lease, &w, &hgt);
            sub_140493710(static_cast<u8>(r), GB_GP(const char, 0x140c94be0));  // "sprite texture metadata unavailable"
        } else if (kind == 1) {
            alignas(16) u8 frame[16];
            u32 r = sub_140647f20(h, key, lease, F<u32>(entry, 0x58), frame);
            sub_140493710(static_cast<u8>(r), GB_GP(const char, 0x140c94c04));  // "sprite atlas frame invalid"
        } else {
            ClipRef ref;
            sub_140646b20(&ref, h, key, lease, entry + 0x60, value);
            // layout: entry +0x110 std::string atlas key, +0x130 std::string clip name, +0x150 32 bytes
            MoveAssign(reinterpret_cast<RawString*>(entry + 0x110), &ref.atlas_key);
            MoveAssign(reinterpret_cast<RawString*>(entry + 0x130), &ref.clip_name);
            F<u64>(entry, 0x150) = ref.handle;
            F<u64>(entry, 0x158) = ref.backend_10;
            F<u64>(entry, 0x160) = ref.value_50;
            F<u64>(entry, 0x168) = ref.value_58;
            DisposeRaw(&ref.clip_name);
            DisposeRaw(&ref.atlas_key);
        }
        CatalogInfo ci;
        sub_140648050(&ci, F<void*>(model, 0x00));
        F<u64>(entry, 0x20) = ci.value_60;
        sub_140648050(&ci, F<void*>(model, 0x00));
        u64 g = ci.generation_70;
        F<u64>(entry, 0x100) = g;
        sub_140493710(g != 0, GB_GP(const char, 0x140c94c1f));  // "sprite asset catalog retired"
    } catch (...) {
        sub_140b81450(model, entry);
        throw;
    }
}

// 0x14065a5c0. Sets the world generation and sprite clock; a generation
// change erases every entry that carries a generation (+0x38 != 0).
void SpriteModelAdvance(u8** handle, i64 generation, u64 clock) {
    u8* m = *handle;
    if (m[0x88] != 0) ThrowNotReentrant(m);
    F<u16>(m, 0x88) = 1;  // busy = 1, violation = 0
    BusyGuard guard{m};
    if (generation < 0 ||
        (generation != 0 && F<i64>(m, 0x70) != generation && F<u64>(m, 0x78) >= static_cast<u64>(generation)))
        ThrowInvalid(GB_GP(const char, 0x140c94c3c));  // "sprite world generation stale"
    sub_140493710(clock >= F<u64>(m, 0x80), GB_GP(const char, 0x140c94c5a));  // "sprite clock decreased"
    F<u64>(m, 0x80) = clock;
    if (F<i64>(m, 0x70) != generation) {
        u8* header = m + 0x48;
        u8* node = F<u8*>(m, 0x58);
        while (node != header) {
            if (F<u64>(node, 0x38) == 0)
                node = static_cast<u8*>(sub_140aec260(node));
            else
                node = EraseNode(m, node);
        }
        u64 hi = F<u64>(m, 0x78);
        F<i64>(m, 0x70) = generation;
        if (hi < static_cast<u64>(generation)) hi = static_cast<u64>(generation);
        F<u64>(m, 0x78) = hi;
    }
}

// 0x14065a850. Sprite clock getter.
u64 SpriteModelClock(u8** handle) {
    u8* m = *handle;
    if (m[0x88] != 0) ThrowNotReentrant(m);
    return F<u64>(m, 0x80);
}

}  // namespace gt::world

GB_HOOK(0x140659050, gt::world::SpriteIntrosortLoop)
GB_HOOK(0x140659680, gt::world::SpriteMapGetInsertUniquePos)
GB_HOOK(0x140659740, gt::world::SpriteUpdateQuad)
GB_HOOK(0x1406599d0, gt::world::SpriteModelEnsureNotBusy)
GB_HOOK(0x140659a40, gt::world::SpriteModelPrune)
GB_HOOK(0x140659c90, gt::world::SpriteValidateDesc)
GB_HOOK(0x14065a1d0, gt::world::SpriteEntryBindAsset)
GB_HOOK(0x14065a5c0, gt::world::SpriteModelAdvance)
GB_HOOK(0x14065a850, gt::world::SpriteModelClock)
