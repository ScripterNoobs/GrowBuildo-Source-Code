// Batch gt-0402 (work/batches.json index 401): gt-app functions at
// 0x140646f00..0x140650000 around the "asset core" object (0x198 bytes,
// built by 0x14064f300; busy flag +0x191 guards against reentrancy with
// "asset core is not reentrant").  Translated from out/cache/text.dis /
// rebuild-asm/text/chunks/140646f00.asm; Hex-Rays (ida-full) only as a hint
// (it reports bogus double returns for the node destroyers and merged the
// throw landing pads into JUMPOUTs).
//
// Converted here:
//   0x140646f00  animation frame lookup -> 0x9d-byte record (out arg 5)
//   0x140647f20  frame rect lookup by (name, id, index) -> 16 bytes
//   0x140648050  statistics snapshot (0xc0-byte result, returned in rax)
//   0x140648710  relative asset path validator ('/'-separated segments)
//   0x14064d2d0  _Rb_tree::_M_erase, 0x58-byte nodes (string +0x28, sp +0x48/50)
//   0x14064d680  _Rb_tree::_M_erase, 0x90-byte nodes (vectors +0x60/+0x78)
//   0x14064d7b0  _Rb_tree::_M_erase, 0x50-byte nodes (string +0x20, sp +0x40/48)
//   0x14064ebc0  _Rb_tree::_M_erase, 0x78-byte nodes holding a 0x50-node map
//   0x14064f1e0  delete of a 0x78-byte object holding such a map at +0x40
//   0x14064f300  asset core factory (moves two std::function, validates limits)
//   0x14064ff70  reentrancy-guarded call of 0x14064f770(core, 0)
//
// Asset core layout (opaque, by offset; see 0x14064f300):
//   +0x000 std::function  +0x020 std::function   (texture backend pair)
//   +0x040..0x060 encoded limits (4 x u64), +0x060 u64, +0x068 u32 tex size,
//   +0x070..0x0b8 limits (u64), +0x0b8/+0x0c0/+0x0c8 owned ptrs,
//   +0x0d0 map header (root +0x0e0), +0x100 map header (root +0x110),
//   +0x130 vector (stride 0x40), +0x148..0x188 counters,
//   +0x190 u8, +0x191 u8 busy, +0x192 u8 reentry-detected, +0x193 u8.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_401_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor); // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                 // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                  // std::logic_error::~logic_error
void sub_140077ce0(void* ctrl);                                  // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);    // string::find(char, pos)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");      // memcpy (import thunk)

// original code
void sub_140493710(int ok, const char* what);                    // check(ok, message)
void sub_140b7fd58(void* fn_pair);                               // ~pair of std::function
void sub_140b81304(void* vec);                                   // ~vector (asset core +0x130)
void sub_140b81394(void* obj);                                   // delete owned object (+0xc8)
std::uint64_t sub_14064f770(void* core, int flag);
void sub_14064d2d0(void* node);
void sub_14064d680(void* node);
void sub_14064d7b0(void* node);
void sub_14064ebc0(void* node);
void sub_14064f1e0(void* obj);
}

namespace gt::testharness {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using b401::FnPair;
using b401::FnSlot;

template <class T>
inline T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline char* P(void* base, std::uint64_t off) { return static_cast<char*>(base) + off; }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// core[+0x192] = 1; throw std::logic_error("asset core is not reentrant").
[[noreturn]] void ThrowNotReentrant(char* core) {
    F<u8>(core, 0x192) = 1;
    void* ex = sub_140af2120(0x10);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, GB_GP(const char, 0x140c944f9));  // "asset core is not reentrant"
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// std::string::_M_dispose for an inline string at node+off (SSO buffer at off+0x10).
inline void DisposeStr(char* node, u64 off) {
    char* p = F<char*>(node, off);
    if (p != node + off + 0x10) sub_140af1ff0(p, F<u64>(node, off + 0x10) + 1);
}

// _Sp_counted_base::_M_release with the combined-count fast path (inlined form).
inline void ReleaseInline(char* ctrl) {
    if (ctrl == nullptr) return;
    if (F<u64>(ctrl, 8) == 0x100000001ull) {
        F<u64>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// lower_bound in a map<u64, ...> (header at hdr, root at hdr+8, key at +0x20).
inline char* LowerBoundU64(char* hdr, u64 key) {
    char* x = F<char*>(hdr, 8);
    char* y = hdr;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140646f00: look up the current animation frame of `rec` (name string at
// +0x00, clip name at +0x20, sprite id +0x40, sheet id +0x48, start time
// +0x50, last time +0x58) at time `now`; fills the 0x9d-byte record `out`.
u32 AnimationFrameLookup(void** core_ref, const b401::StrRep* name, char* rec, u64 now, char* out) {
    char* core = static_cast<char*>(*core_ref);
    u32 result = F<u8>(core, 0x191);
    if (static_cast<u8>(result) != 0) ThrowNotReentrant(core);

    u64 len = name->len_08;
    if (F<u64>(rec, 0x08) != len) return result;
    const char* key = name->ptr_00;
    if (len != 0 && sub_1409e1468(F<char*>(rec, 0x00), key, len) != 0) return result;

    char* sheet = F<char*>(core, 0xb8);
    if (sheet == nullptr) return result;
    if (F<u64>(rec, 0x48) != F<u64>(sheet, 0x10)) return result;
    if (F<char*>(core, 0x110) == nullptr) return result;

    char* hdr = core + 0x108;
    u64 id = F<u64>(rec, 0x40);
    char* it = LowerBoundU64(hdr, id);
    if (it == hdr) return result;
    if (id < F<u64>(it, 0x20)) return result;
    if (F<u64>(it, 0x30) != len) return result;
    if (len != 0 && sub_1409e1468(F<char*>(it, 0x28), key, len) != 0) return result;

    u8 ok = 0;
    if (now >= F<u64>(rec, 0x58)) ok = now >= F<u64>(rec, 0x50);
    sub_140493710(ok, GB_GP(const char, 0x140c94588));  // "animation clock decreased"

    char* clip = F<char*>(it, 0x78);
    char* end = F<char*>(it, 0x80);
    if (clip == end) return result;
    for (;;) {
        u64 clen = F<u64>(clip, 0x08);
        if (clen == F<u64>(rec, 0x28) &&
            (clen == 0 || sub_1409e1468(F<char*>(clip, 0x00), F<char*>(rec, 0x20), clen) == 0))
            break;
        clip += 0x40;
        if (clip == end) return result;
    }

    u64 period = F<u32>(clip, 0x38);
    u32* frames = F<u32*>(clip, 0x20);
    u8 loop = F<u8>(clip, 0x3c);
    u64 q = (now - F<u64>(rec, 0x50)) / period;
    u64 count = static_cast<u64>(static_cast<std::int64_t>(F<char*>(clip, 0x28) - reinterpret_cast<char*>(frames)) >> 2);
    u64 idx;
    if (loop != 0) {
        idx = q % count;
    } else {
        idx = count - 1;
        if (idx > q) idx = q;
    }
    char* atlas = F<char*>(it, 0x48);
    F<u64>(rec, 0x58) = now;
    if (F<u64>(atlas, 0xa0) == 0) return result;

    u32 frame = frames[idx];
    char* s = F<char*>(core, 0xb8);
    F<u64>(out, 0x00) = F<u64>(it, 0x58);
    F<u64>(out, 0x08) = F<u64>(s, 0x00);
    F<u64>(out, 0x10) = F<u64>(s, 0x18);
    F<u64>(out, 0x18) = F<u64>(s, 0x20);
    F<u64>(out, 0x20) = F<u64>(s, 0x28);
    F<u64>(out, 0x28) = F<u64>(s, 0x30);
    for (u64 i = 0; i < 0x10; i += 8) {
        F<u64>(out, 0x30 + i) = F<u64>(atlas, 0x78 + i);
        F<u64>(out, 0x40 + i) = F<u64>(atlas, 0x88 + i);
        F<u64>(out, 0x50 + i) = F<u64>(atlas, 0xa0 + i);
        F<u64>(out, 0x60 + i) = F<u64>(atlas, 0xb0 + i);
        F<u64>(out, 0x70 + i) = F<u64>(atlas, 0xc0 + i);
    }
    char* rect = F<char*>(it, 0x60) + static_cast<u64>(frame) * 16;
    u8 finished = 0;
    if (loop == 0) finished = q >= count;
    F<u64>(out, 0x80) = F<u64>(s, 0x10);
    F<u64>(out, 0x88) = F<u64>(rect, 0x00);
    F<u64>(out, 0x90) = F<u64>(rect, 0x08);
    F<u32>(out, 0x98) = frame;
    F<u8>(out, 0x9c) = finished;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x140647f20: rect (16 bytes) of frame `index` of the sprite map entry `id`
// whose name equals `name`.
u32 SpriteFrameRect(void** core_ref, const b401::StrRep* name, u64 id, u32 index, char* out) {
    char* core = static_cast<char*>(*core_ref);
    u32 result = F<u8>(core, 0x191);
    if (static_cast<u8>(result) != 0) ThrowNotReentrant(core);
    if (F<char*>(core, 0x110) == nullptr) return result;
    char* hdr = core + 0x108;
    char* it = LowerBoundU64(hdr, id);
    if (it == hdr) return result;
    if (id < F<u64>(it, 0x20)) return result;
    u64 len = F<u64>(it, 0x30);
    if (len != name->len_08) return result;
    if (len != 0 && sub_1409e1468(F<char*>(it, 0x28), name->ptr_00, len) != 0) return result;
    char* b = F<char*>(it, 0x60);
    u64 n = static_cast<u64>(static_cast<std::int64_t>(F<char*>(it, 0x68) - b) >> 4);
    if (static_cast<u64>(index) >= n) return result;
    char* src = b + (static_cast<u64>(index) << 4);
    F<u64>(out, 0) = F<u64>(src, 0);
    F<u64>(out, 8) = F<u64>(src, 8);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x140648050: fill the 0xc0-byte statistics record `out`; returns out.
namespace {
inline void CountSet(char* out, char* hdr) {
    for (char* m = F<char*>(hdr, 0x10); m != hdr; m = static_cast<char*>(sub_140aec260(m))) {
        char* o = F<char*>(m, 0x40);
        if (F<u64>(o, 0xa0) != 0) F<u64>(out, 0x30) += 1;
        if (F<u8>(o, 0xd8) != 0) F<u64>(out, 0x80) += 1;
    }
}
inline void CopyOverlay(char* out, char* g) {
    F<u64>(out, 0x90) = F<u64>(g, 0x48);
    F<u64>(out, 0x98) = F<u64>(g, 0x50);
    F<u64>(out, 0xa0) = F<u64>(g, 0x00);
    F<u64>(out, 0xa8) = F<u64>(g, 0x08);
    F<u64>(out, 0xb0) = F<u64>(g, 0x10);
    F<u64>(out, 0xb8) = F<u64>(g, 0x18);
}
}  // namespace

char* AssetCoreStats(char* out, void** core_ref) {
    char* core = static_cast<char*>(*core_ref);
    if (F<u8>(core, 0x191) != 0) ThrowNotReentrant(core);
    for (u32 i = 0x80; i < 0xc0; i += 8) F<u64>(out, i) = 0;
    for (u32 i = 0; i < 0x80; i += 8) F<u64>(out, i) = 0;

    char* f = F<char*>(core, 0xb8);
    char* g = F<char*>(core, 0xc8);
    if (f != nullptr) {
        char* fhdr = f + 0x40;
        char* n = F<char*>(f, 0x50);
        F<u64>(out, 0x00) = F<u64>(f, 0x60);
        F<u64>(out, 0x08) = F<u64>(f, 0x70);
        F<u64>(out, 0x10) = F<u64>(f, 0x68);
        F<u64>(out, 0x70) = F<u64>(f, 0x10);
        F<u64>(out, 0x78) = F<u64>(f, 0x08);
        F<u64>(out, 0x60) = F<u64>(f, 0x00);
        if (g != nullptr) CopyOverlay(out, g);
        for (; n != fhdr; n = static_cast<char*>(sub_140aec260(n))) CountSet(out, n + 0x48);
        if (g != nullptr) CountSet(out, g + 0x28);
    } else if (g != nullptr) {
        CopyOverlay(out, g);
        CountSet(out, g + 0x28);
    }

    F<u64>(out, 0x88) = static_cast<u64>((F<std::int64_t>(core, 0x138) - F<std::int64_t>(core, 0x130)) >> 6);
    char* c0 = F<char*>(core, 0xc0);
    u64 v = 0;
    if (c0 != nullptr) v = F<u64>(c0, 0x68);
    F<u64>(out, 0x18) = v;
    F<u64>(out, 0x20) = F<u64>(core, 0xf8);
    F<u64>(out, 0x38) = F<u64>(core, 0x160);
    F<u64>(out, 0x40) = F<u64>(core, 0x168);
    F<u64>(out, 0x28) = F<u64>(core, 0x128);
    F<u64>(out, 0x48) = F<u64>(core, 0x170);
    F<u64>(out, 0x50) = F<u64>(core, 0x178);
    F<u64>(out, 0x58) = F<u64>(core, 0x180);
    F<u8>(out, 0x68) = F<u8>(core, 0x193);
    return out;
}

// ---------------------------------------------------------------------------
// 0x140648710: true when `path` is a non-empty relative path whose
// '/'-separated segments are 1..128 characters of [A-Za-z0-9._-] (bitmask
// over '-'..'_'), and no segment starts with '.' when 1 char long / equals "..".
u32 IsValidAssetPath(const b401::StrRep* path) {
    if (path->len_08 == 0) return 0;
    const u64 mask = 0xfffbffffffffe004ull;
    u64 pos = 0;
    for (;;) {
        u64 slash = sub_140a3ad40(path, '/', pos);
        u64 size = path->len_08;
        u64 n = slash - pos;
        if (slash == ~0ull) n = ~0ull;
        if (size < pos)
            sub_140b99ad0(GB_GP(const char, 0x140c945e0), GB_GP(const char, 0x140c945c7), pos, size);
        const char* src = path->ptr_00 + pos;
        u64 take = size - pos;
        if (take > n) take = n;

        b401::StrRep seg;
        char* local = seg.buf_10;
        seg.ptr_00 = local;
        u64 cap = take;
        char* p;
        u64 len;
        bool fail = false;
        if (take > 0xf) {
            seg.ptr_00 = static_cast<char*>(sub_140ad2550(&seg, &cap, 0));
            seg.cap_10 = cap;
            sub_1409e1470(seg.ptr_00, src, take);
        } else if (take == 1) {
            seg.buf_10[1] = 0;
            seg.len_08 = 1;
            seg.buf_10[0] = *src;
            goto single;
        } else if (take == 0) {
            return 0;
        } else {
            sub_1409e1470(local, src, take);
        }
        len = cap;
        seg.ptr_00[len] = 0;
        p = seg.ptr_00;
        seg.len_08 = len;
        if (len == 0 || len > 0x80) {
            fail = true;
        } else if (len == 1) {
            goto single;
        } else if (len == 2 && F<std::uint16_t>(p, 0) == 0x2e2e) {
            fail = true;
        } else {
            goto scan;
        }
        goto done;
    single:
        p = seg.ptr_00;
        len = 1;
        if (*p == '.') {
            fail = true;
            goto done;
        }
    scan:
        for (char* c = p; c != p + len; ++c) {
            u32 ch = static_cast<u8>(*c);
            if (static_cast<u8>((ch & 0xffffffdfu) - 0x41) <= 0x19) continue;
            u32 d = ch - 0x2d;
            if (static_cast<u8>(d) > 0x32 || ((mask >> (d & 63)) & 1) != 0) {
                fail = true;
                goto done;
            }
        }
        if (slash == ~0ull) {
            if (seg.ptr_00 != local) sub_140af1ff0(seg.ptr_00, seg.cap_10 + 1);
            return 1;
        }
        if (seg.ptr_00 != local) sub_140af1ff0(seg.ptr_00, seg.cap_10 + 1);
        pos = slash + 1;
        if (pos < path->len_08) continue;
        return 0;
    done:
        (void)fail;
        if (seg.ptr_00 != local) sub_140af1ff0(seg.ptr_00, seg.cap_10 + 1);
        return 0;
    }
}

// ---------------------------------------------------------------------------
// _Rb_tree::_M_erase instances.  The original unrolls the right-subtree
// recursion several levels; the node order of destruction is the same.

// 0x14064d2d0: nodes 0x58 bytes, string key +0x28, shared_ptr ctrl +0x50.
void EraseNodes58(char* x) {
    while (x != nullptr) {
        sub_14064d2d0(F<char*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        char* ctrl = F<char*>(x, 0x50);
        if (ctrl != nullptr) sub_1400057b0(ctrl);
        DisposeStr(x, 0x28);
        sub_140af1ff0(x, 0x58);
        x = left;
    }
}

// 0x14064d680: nodes 0x90 bytes: string +0x28, shared_ptr ctrl +0x50,
// vector<T> +0x60, vector<{string; ...; vector<> +0x20}> (stride 0x40) +0x78.
void EraseNodes90(char* x) {
    while (x != nullptr) {
        char* n = x;
        sub_14064d680(F<char*>(x, 0x18));
        char* e = F<char*>(n, 0x80);
        char* b = F<char*>(n, 0x78);
        x = F<char*>(x, 0x10);
        if (e != b) {
            do {
                char* v = F<char*>(b, 0x20);
                if (v != nullptr) sub_140af1ff0(v, F<u64>(b, 0x30) - reinterpret_cast<u64>(v));
                DisposeStr(b, 0x00);
                b += 0x40;
            } while (e != b);
            b = F<char*>(n, 0x78);
        }
        if (b != nullptr) sub_140af1ff0(b, F<u64>(n, 0x88) - reinterpret_cast<u64>(b));
        char* v = F<char*>(n, 0x60);
        if (v != nullptr) sub_140af1ff0(v, F<u64>(n, 0x70) - reinterpret_cast<u64>(v));
        ReleaseInline(F<char*>(n, 0x50));
        DisposeStr(n, 0x28);
        sub_140af1ff0(n, 0x90);
    }
}

// 0x14064d7b0: nodes 0x50 bytes, string key +0x20, shared_ptr ctrl +0x48.
void EraseNodes50(char* x) {
    while (x != nullptr) {
        sub_14064d7b0(F<char*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        char* ctrl = F<char*>(x, 0x48);
        if (ctrl != nullptr) sub_1400057b0(ctrl);
        DisposeStr(x, 0x20);
        sub_140af1ff0(x, 0x50);
        x = left;
    }
}

// 0x14064ebc0: nodes 0x78 bytes, string key +0x20, map of 0x50-byte nodes
// (root +0x50).
void EraseNodes78(char* x) {
    while (x != nullptr) {
        sub_14064ebc0(F<char*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        char* m = F<char*>(x, 0x50);
        while (m != nullptr) {
            char* inner = m;
            sub_14064d7b0(F<char*>(m, 0x18));
            char* ctrl = F<char*>(inner, 0x48);
            m = F<char*>(m, 0x10);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
            DisposeStr(inner, 0x20);
            sub_140af1ff0(inner, 0x50);
        }
        DisposeStr(x, 0x20);
        sub_140af1ff0(x, 0x78);
        x = left;
    }
}

// 0x14064f1e0: delete a 0x78-byte object whose map (root +0x48) holds
// 0x78-byte nodes (first level of 0x14064ebc0 inlined, release inlined).
void DeleteMapOwner78(char* obj) {
    char* x = F<char*>(obj, 0x48);
    while (x != nullptr) {
        char* n = x;
        sub_14064ebc0(F<char*>(x, 0x18));
        char* m = F<char*>(n, 0x50);
        x = F<char*>(x, 0x10);
        while (m != nullptr) {
            char* inner = m;
            sub_14064d7b0(F<char*>(m, 0x18));
            char* ctrl = F<char*>(inner, 0x48);
            m = F<char*>(m, 0x10);
            ReleaseInline(ctrl);
            DisposeStr(inner, 0x20);
            sub_140af1ff0(inner, 0x50);
        }
        DisposeStr(n, 0x20);
        sub_140af1ff0(n, 0x78);
    }
    sub_140af1ff0(obj, 0x78);
}

// ---------------------------------------------------------------------------
// 0x14064f300: *result = new asset core (0x198 bytes) built from the moved
// texture backend (two std::function) and the 0x78-byte limits block; the
// limits are validated with check(); on a failed check the partially built
// core is destroyed and freed (landing pad at 0x14064f6e8).
namespace {
struct CoreCtorGuard {
    char* core;
    FnPair* local;
    ~CoreCtorGuard() {
        if (core == nullptr) return;
        sub_140b81304(core + 0x130);
        sub_14064d680(F<char*>(core, 0x110));
        sub_14064d2d0(F<char*>(core, 0xe0));
        if (F<char*>(core, 0xc8) != nullptr) sub_140b81394(F<char*>(core, 0xc8));
        if (F<char*>(core, 0xc0) != nullptr) sub_14064f1e0(F<char*>(core, 0xc0));
        if (F<char*>(core, 0xb8) != nullptr) sub_14064f1e0(F<char*>(core, 0xb8));
        sub_140b7fd58(core);
        sub_140b7fd58(local);
        sub_140af1ff0(core, 0x198);
    }
};

inline void MoveFn(FnSlot* dst, FnSlot* src) {
    dst->data_00 = 0;
    dst->data_08 = 0;
    dst->manager_10 = nullptr;
    dst->invoker_18 = src->invoker_18;
    if (src->manager_10 != nullptr) {
        dst->data_00 = src->data_00;
        dst->data_08 = src->data_08;
        dst->manager_10 = src->manager_10;
        src->manager_10 = nullptr;
        src->invoker_18 = nullptr;
    }
}

using FnManager = bool (*)(void*, void*, int);
}  // namespace

void MakeAssetCore(char** result, FnPair* backend, const char* limits) {
    char* core = static_cast<char*>(sub_140af2030(0x198));
    FnPair local;
    MoveFn(&local.first_00, &backend->first_00);
    MoveFn(&local.second_20, &backend->second_20);

    FnPair* cp = reinterpret_cast<FnPair*>(core);
    MoveFn(&cp->first_00, &local.first_00);
    MoveFn(&cp->second_20, &local.second_20);

    u64 lim[15];
    for (int i = 0; i < 15; ++i) lim[i] = (i == 5) ? 0 : F<u64>(limits, static_cast<u64>(i) * 8);  // +0x28 is the u32 below
    u32 tex = F<u32>(limits, 0x28);

    F<u64>(core, 0x60) = lim[4];
    F<char*>(core, 0xe8) = core + 0xd8;
    F<char*>(core, 0xf0) = core + 0xd8;
    F<char*>(core, 0x118) = core + 0x108;
    F<char*>(core, 0x120) = core + 0x108;
    F<u32>(core, 0x68) = tex;
    F<u64>(core, 0xb0) = lim[14];
    F<u64>(core, 0xb8) = 0;
    F<u64>(core, 0xc0) = 0;
    F<u64>(core, 0xc8) = 0;
    F<u32>(core, 0xd8) = 0;
    F<u64>(core, 0xe0) = 0;
    F<u64>(core, 0xf8) = 0;
    F<u32>(core, 0x108) = 0;
    F<u64>(core, 0x110) = 0;
    F<u64>(core, 0x128) = 0;
    F<u64>(core, 0x140) = 0;
    F<u64>(core, 0x188) = 0;
    F<u32>(core, 0x190) = 0;
    for (int i = 0; i < 4; ++i) F<u64>(core, 0x40 + i * 8) = lim[i];
    for (int i = 6; i < 14; ++i) F<u64>(core, 0x40 + i * 8) = lim[i];
    static constexpr u64 kZero16[5] = {0x130, 0x148, 0x158, 0x168, 0x178};
    for (u64 o : kZero16) {
        F<u64>(core, o) = 0;
        F<u64>(core, o + 8) = 0;
    }

    CoreCtorGuard guard{core, &local};
    u8 c = 0;
    if (lim[0] - 1 <= 0x1f && lim[1] - 1 <= 0xff && lim[2] - 1 <= 0x3ffff)
        c = (lim[4] != 0) & (lim[3] != 0);
    sub_140493710(c, GB_GP(const char, 0x140c947cf));  // "invalid asset encoded limits"

    c = 0;
    u32 w = F<u32>(core, 0x68);
    if (w - 1 <= 0x3fff) {
        u64 px = F<u64>(core, 0x70);
        if (px != 0 && static_cast<u64>(w) * static_cast<u64>(w) >= px && F<u64>(core, 0x78) != 0)
            c = F<u64>(core, 0x80) != 0;
    }
    sub_140493710(c, GB_GP(const char, 0x140c947ec));  // "invalid texture limits"

    sub_140493710(F<u64>(core, 0x88) - 1 <= 0xfffff, GB_GP(const char, 0x140c94803));  // "invalid upload work limit"

    c = 0;
    if (F<u64>(core, 0x90) - 1 <= 0xff && F<u64>(core, 0x98) - 1 <= 0xff && F<u64>(core, 0xa0) - 1 <= 0x3ff &&
        F<u64>(core, 0xa8) - 1 <= 0x7f)
        c = F<u64>(core, 0xb0) - 1 <= 0x1fff;
    sub_140493710(c, GB_GP(const char, 0x140c9481d));  // "invalid atlas/resource limits"

    sub_140493710((F<u64>(core, 0x10) != 0) == (F<u64>(core, 0x30) != 0),
                  GB_GP(const char, 0x140c9483b));  // "incomplete texture backend"
    guard.core = nullptr;

    *result = core;
    if (local.second_20.manager_10 != nullptr)
        reinterpret_cast<FnManager>(local.second_20.manager_10)(&local.second_20, &local.second_20, 3);
    if (local.first_00.manager_10 != nullptr)
        reinterpret_cast<FnManager>(local.first_00.manager_10)(&local.first_00, &local.first_00, 3);
}

// ---------------------------------------------------------------------------
// 0x14064ff70: busy-guarded 0x14064f770(core, 0).
u64 AssetCoreStepGuarded(void** core_ref) {
    char* core = static_cast<char*>(*core_ref);
    if (F<u8>(core, 0x191) != 0) ThrowNotReentrant(core);
    F<std::uint16_t>(core, 0x191) = 1;
    u64 r = sub_14064f770(core, 0);
    F<u8>(core, 0x191) = 0;
    return r;
}

}  // namespace gt::testharness

GB_HOOK(0x140646f00, gt::testharness::AnimationFrameLookup)
GB_HOOK(0x140647f20, gt::testharness::SpriteFrameRect)
GB_HOOK(0x140648050, gt::testharness::AssetCoreStats)
GB_HOOK(0x140648710, gt::testharness::IsValidAssetPath)
GB_HOOK(0x14064d2d0, gt::testharness::EraseNodes58)
GB_HOOK(0x14064d680, gt::testharness::EraseNodes90)
GB_HOOK(0x14064d7b0, gt::testharness::EraseNodes50)
GB_HOOK(0x14064ebc0, gt::testharness::EraseNodes78)
GB_HOOK(0x14064f1e0, gt::testharness::DeleteMapOwner78)
GB_HOOK(0x14064f300, gt::testharness::MakeAssetCore)
GB_HOOK(0x14064ff70, gt::testharness::AssetCoreStepGuarded)
