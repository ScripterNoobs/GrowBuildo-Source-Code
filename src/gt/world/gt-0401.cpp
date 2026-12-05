// Batch gt-0401 (work/batches.json index 400): 0x140645650 .. 0x140646ef5.
//
// Pre-conversion pass. Translated from rebuild-asm/text/chunks/14063af00.asm /
// out/cache/text.dis (lines for 0x140645650..0x140646ef5), with the ida-full
// Hex-Rays output as a hint only (it mangles every landing pad here).
// Landing pads follow the LSDA call-site tables (gb-analysis-scratch/b258/
// lsda.py output kept in gb-analysis-scratch/b400/).
//
// All nine functions belong to the texture "asset core" (strings: "asset core
// is not reentrant", "texture backend ...", "texture lease budget exceeded",
// "animation atlas stale or foreign"). The core is reached through a handle
// whose first qword points at it:
//   core+0x20  std::function release callback (functor, +0x30 manager,
//              +0x38 invoker(functor, u64* token, int* kind))
//   core+0x90  lease budget                core+0xb8  backend info pointer
//   core+0xd0  std::map<u64 handle, {std::string key, shared_ptr<Rec>}>
//              (header +0xd8, root +0xe0, size +0xf8; node 0x58 bytes)
//   core+0x100 std::map<u64 handle, atlas node> (header +0x108, root +0x110)
//   core+0x130 std::vector<live texture, 0x40 bytes> (begin, +0x138 end)
//   core+0x160/+0x168 live decoded/GPU bytes, +0x170/+0x178 leaked bytes,
//   core+0x180 saturating release-failure counter
//   core+0x191 busy flag, core+0x192 reentrancy-violation flag
//   Rec: +0x78..+0xd0 texture description, +0xa0 token, +0xd0 refcount,
//        +0xd8 retained flag.
//
//   0x140645650  texture backend upload with budget/token verification
//   0x140645c80  throw logic_error if the core is busy
//   0x140645cf0  std::map<std::string, ...>::find(ptr, len) (.isra clone)
//   0x140645df0  query texture info by handle + key
//   0x140645fe0  release a texture lease
//   0x1406463e0  acquire an additional lease (new handle)
//   0x140646770  query texture dimensions
//   0x1406468b0  query atlas frame info
//   0x140646b20  resolve an animation clip reference
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_400_types.hpp"

using gt::world::b400::AtlasFrameInfo;
using gt::world::b400::ByteSpan;
using gt::world::b400::ClipRef;
using gt::world::b400::InsertPos;
using gt::world::b400::RawString;
using gt::world::b400::TextureInfo;
using gt::world::b400::TextureRequest;
using gt::world::b400::TextureResult;
using gt::world::b400::Vec64;

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* ex);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);         // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                       // std::__throw_bad_function_call
void sub_140aa5ba0(void* self, const char* msg);                         // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                          // ~logic_error
void sub_140aa9170(void* self, const char* msg);                         // std::length_error(const char*)
void sub_140aa92d0(void* self);                                          // ~length_error
void sub_140abd5c0(void* self, const char* msg);                         // std::runtime_error(const char*)
void sub_140abd840(void* self);                                          // ~runtime_error
void sub_140ac6080(void* self, const char* msg);                         // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                          // ~invalid_argument
void* sub_140aec260(void* node);                                         // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                           // _Rb_tree_rebalance_for_erase
void sub_140aecde0(std::int32_t insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140af2030(std::uint64_t size);                                 // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(p, n)
void sub_1400883a0(void* str, const char* s, std::uint64_t n);           // string::_M_construct<true>
void sub_140acf650(void* str);                                           // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                          // string::_M_assign
void sub_1400057b0(void* ctrl);                                          // _Sp_counted_base::_M_release
// original code
void sub_140946660(void* digest32, const ByteSpan* data);                // SHA-256
void sub_140493710(std::uint8_t ok, const char* msg);                    // check -> invalid_argument
std::uint64_t sub_140644fd0(void* encoded, void* decoder);               // decode dimensions
std::uint8_t sub_140b812a0(void* owner, std::uint64_t token, std::int32_t kind);  // release token
void* sub_140644a10(InsertPos* out, void* tree, void* hint, std::uint64_t key);    // _M_get_insert_hint_unique_pos
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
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

// Clears the core busy flag (core+0x191) on every exit (0x1406463e0).
struct BusyGuard {
    u8* core;
    ~BusyGuard() { core[0x191] = 0; }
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

[[noreturn]] void ThrowLength(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        ExcAllocGuard g{ex};
        sub_140aa9170(ex, msg);
        g.obj = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

[[noreturn]] void ThrowRuntime(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        ExcAllocGuard g{ex};
        sub_140abd5c0(ex, msg);
        g.obj = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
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

// core[0x192] = 1; throw std::logic_error("asset core is not reentrant").
[[noreturn]] void ThrowNotReentrant(u8* core) {
    core[0x192] = 1;
    ThrowLogic(GB_GP(const char, 0x140c944f9));  // "asset core is not reentrant"
}

// std::map<u64, ...> lower_bound; header at `header`, root at header+8.
inline u8* LowerBound(u8* header, u64 key) {
    u8* x = F<u8*>(header, 0x08);
    u8* y = header;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) >= key) {
            y = x;
            x = F<u8*>(x, 0x10);
        } else {
            x = F<u8*>(x, 0x18);
        }
    }
    return y;
}

// Node found and its std::string key (node+0x28) equals *key.
inline bool KeyMatches(const u8* node, const RawString* key) {
    u64 n = F<u64>(node, 0x30);
    if (n != key->len) return false;
    if (n == 0) return true;
    return std::memcmp(F<const char*>(node, 0x28), key->ptr, n) == 0;
}

// Looks up `id` in the map with header `header` and checks the key string.
inline u8* FindLease(u8* header, u64 id, const RawString* key) {
    if (F<u8*>(header, 0x08) == nullptr) return nullptr;
    u8* y = LowerBound(header, id);
    if (y == header || id < F<u64>(y, 0x20)) return nullptr;
    if (!KeyMatches(y, key)) return nullptr;
    return y;
}

inline u32 NextPow2(u32 v) {
    u32 p = 1;
    if (v > 1) {
        do p += p;
        while (p < v);
    }
    return p;
}

using ReleaseInvoker = void (*)(void* functor, u64* token, std::int32_t* kind);

// core+0x20 std::function<void(u64, int)>(token, 0).
inline void InvokeRelease(u8* core, u64 token) {
    u64 tok = token;
    std::int32_t kind = 0;
    if (F<void*>(core, 0x30) == nullptr) sub_140b99cb0();
    F<ReleaseInvoker>(core, 0x38)(core + 0x20, &tok, &kind);
}

inline void SaturatingIncrement(u8* core) {
    u64 v = F<u64>(core, 0x180);
    if (v != ~0ull) F<u64>(core, 0x180) = v + 1;
}

}  // namespace

// 0x140645650. Hidden result pointer in rcx.
//   owner: std::function backend at +0x00 (manager +0x10, invoker +0x18),
//          +0x40 decoder, +0x78/+0x80 decoded/GPU budgets, +0x88 work limit,
//          +0xb8/+0xc8 trees of live textures, +0x160..+0x178 byte counters,
//          +0x192 reentrancy flag.
//   asset: +0x00/+0x20 qwords, +0x60/+0x68 encoded bytes, +0x78 SHA-256,
//          +0x98 cached dimensions, +0xd9 dimensions-cached flag.
TextureResult* sub_140645650(TextureResult* out, u8* owner, u8* asset, u64 used_decoded,
                             u64 used_gpu, const Vec64* live) {
    if (F<u64>(owner, 0x10) == 0) ThrowRuntime(GB_GP(const char, 0x140c943c2));  // "texture backend unavailable"

    u64 digest[4];
    {
        ByteSpan span;
        span.data = F<const void*>(asset, 0x60);
        span.size = F<u64>(asset, 0x68) - F<u64>(asset, 0x60);
        sub_140946660(digest, &span);
    }
    bool same = ((digest[0] ^ F<u64>(asset, 0x78)) | (digest[1] ^ F<u64>(asset, 0x80))) == 0 &&
                ((digest[2] ^ F<u64>(asset, 0x88)) | (digest[3] ^ F<u64>(asset, 0x90))) == 0;
    sub_140493710(same ? 1 : 0, GB_GP(const char, 0x140c943de));  // "retained asset SHA256 changed"

    if (asset[0xd9] == 0) {
        u64 d = sub_140644fd0(asset + 0x60, owner + 0x40);
        asset[0xd9] = 1;
        F<u64>(asset, 0x98) = d;
    }
    u64 dims = F<u64>(asset, 0x98);
    u32 w = static_cast<u32>(dims);
    u64 h = dims >> 32;
    u64 decoded = (static_cast<u64>(w) * h) << 2;
    u64 g = NextPow2(w);
    if (static_cast<u32>(h) > 1) g *= NextPow2(static_cast<u32>(h));
    u64 gpu = g * 4;

    if (F<u64>(owner, 0x78) - used_decoded < decoded || F<u64>(owner, 0x80) - used_gpu < gpu)
        ThrowLength(GB_GP(const char, 0x140c94400));  // "texture decoded/GPU budget exceeded"

    TextureRequest req;
    req.data = F<const void*>(asset, 0x60);
    req.size = F<u64>(asset, 0x68) - F<u64>(asset, 0x60);
    req.width = w;
    req.height = static_cast<u32>(h);
    req.q10 = F<u64>(asset, 0x00);
    req.q18 = F<u64>(asset, 0x20);
    req.sha[0] = F<u64>(asset, 0x78);
    req.sha[1] = F<u64>(asset, 0x80);
    req.decoded_bytes = decoded;
    req.sha[2] = F<u64>(asset, 0x88);
    req.sha[3] = F<u64>(asset, 0x90);
    req.gpu_bytes = gpu;
    req.work_limit = F<u64>(owner, 0x88);
    if (F<u64>(owner, 0x10) == 0) sub_140b99cb0();
    using Invoker = void (*)(TextureResult*, void*, TextureRequest*);
    F<Invoker>(owner, 0x18)(out, owner, &req);

    u64 token = out->token;
    if (token != 0) {
        bool reused = false;
        u8* t1 = F<u8*>(owner, 0xb8);  // layout: tree, header +0x40, leftmost +0x50
        if (t1 != nullptr) {
            for (u8* n = F<u8*>(t1, 0x50); n != t1 + 0x40; n = static_cast<u8*>(sub_140aec260(n))) {
                // layout: nested tree header +0x48, leftmost +0x58
                for (u8* m = F<u8*>(n, 0x58); m != n + 0x48; m = static_cast<u8*>(sub_140aec260(m)))
                    reused |= F<u64>(F<u8*>(m, 0x40), 0xa0) == token;
            }
        }
        u8* t2 = F<u8*>(owner, 0xc8);  // layout: tree, header +0x28, leftmost +0x38
        if (t2 != nullptr) {
            for (u8* m = F<u8*>(t2, 0x38); m != t2 + 0x28; m = static_cast<u8*>(sub_140aec260(m)))
                reused |= F<u64>(F<u8*>(m, 0x40), 0xa0) == token;
        }
        if (!reused) {
            u8* it = live->begin;
            for (; it != live->end; it += 0x40)
                if (F<u64>(it, 0x10) == token) break;
            reused = it != live->end;
        }
        if (reused) ThrowRuntime(GB_GP(const char, 0x140c94428));  // "texture backend reused a live token"
    }

    try {
        if (owner[0x192] != 0) ThrowLogic(GB_GP(const char, 0x140c94450));  // "texture backend reentered owner"
        bool ok = false;
        if (token != 0 && out->width == w && out->height == static_cast<u32>(h)) {
            u32 tw = out->tex_width;
            if (tw >= w) {
                u32 th = out->tex_height;
                if (th >= static_cast<u32>(h) && NextPow2(w) >= tw)
                    ok = NextPow2(static_cast<u32>(h)) >= th;
            }
        }
        sub_140493710(ok ? 1 : 0, GB_GP(const char, 0x140c94470));  // "texture backend dimensions/token mismatch"
        bool meta = false;
        if (out->decoded_bytes == decoded) {
            u64 gb = out->gpu_bytes;
            u64 need = (static_cast<u64>(out->tex_width) * static_cast<u64>(out->tex_height)) << 2;
            meta = (need == gb) & (gpu >= gb);
        }
        sub_140493710(meta ? 1 : 0, GB_GP(const char, 0x140c944a0));  // "texture backend allocation metadata mismatch"
        sub_140493710(F<u64>(owner, 0x88) >= out->work_bytes ? 1 : 0,
                      GB_GP(const char, 0x140c944d0));  // "texture backend work allocation exceeded"
    } catch (...) {
        if (token != 0 && sub_140b812a0(owner, token, 2) == 0) {
            F<u64>(owner, 0x160) += decoded;
            F<u64>(owner, 0x168) += gpu;
            F<u64>(owner, 0x170) += decoded;
            F<u64>(owner, 0x178) += gpu;
        }
        throw;
    }
    return out;
}

// 0x140645c80
void sub_140645c80(u8* core) {
    if (core[0x191] != 0) ThrowNotReentrant(core);
}

// 0x140645cf0: std::map<std::string, ...>::find with the key as (ptr, len);
// map header at +0x08, root at +0x10. Returns the node or the header.
u8* sub_140645cf0(u8* map, const char* s, u64 n) {
    u8* x = F<u8*>(map, 0x10);
    u8* end = map + 0x08;
    if (x == nullptr) return end;
    u8* y = end;
    do {
        const char* k = F<const char*>(x, 0x20);
        u64 kl = F<u64>(x, 0x28);
        u64 m = n <= kl ? n : kl;
        int r = 0;
        if (m != 0) r = std::memcmp(k, s, m);
        bool not_less;
        if (r != 0) {
            not_less = r >= 0;
        } else {
            i64 d = static_cast<i64>(kl - n);
            if (d > 0x7fffffffLL)
                not_less = true;
            else if (d < -0x80000000LL)
                not_less = false;
            else
                not_less = static_cast<int>(d) >= 0;
        }
        if (not_less) {
            y = x;
            x = F<u8*>(x, 0x10);
        } else {
            x = F<u8*>(x, 0x18);
        }
    } while (x != nullptr);
    if (end == y) return y;
    u64 yl = F<u64>(y, 0x28);
    u64 m = n <= yl ? n : yl;
    int r = 0;
    if (m != 0) r = std::memcmp(s, F<const char*>(y, 0x20), m);
    if (r == 0) {
        i64 d = static_cast<i64>(n - yl);
        if (d > 0x7fffffffLL) return y;
        if (d < -0x80000000LL) return end;
        r = static_cast<int>(d);
    }
    return r >= 0 ? y : end;
}

// 0x140645df0
u32 sub_140645df0(u8** handle, const RawString* key, u64 id, TextureInfo* info) {
    u8* core = *handle;
    u32 found = core[0x191];
    if (static_cast<u8>(found) != 0) ThrowNotReentrant(core);
    u8* node = FindLease(core + 0xd8, id, key);
    if (node == nullptr) return found;
    u8* backend = F<u8*>(core, 0xb8);
    u8* rec = F<u8*>(node, 0x48);
    found = 1;
    info->backend_10 = F<u64>(backend, 0x10);
    info->handle = id;
    info->backend_00 = F<u64>(backend, 0x00);
    info->backend_18[0] = F<u64>(backend, 0x18);
    info->backend_18[1] = F<u64>(backend, 0x20);
    info->backend_28[0] = F<u64>(backend, 0x28);
    info->backend_28[1] = F<u64>(backend, 0x30);
    info->rec_78[0] = F<u64>(rec, 0x78);
    info->rec_78[1] = F<u64>(rec, 0x80);
    info->rec_88[0] = F<u64>(rec, 0x88);
    info->rec_88[1] = F<u64>(rec, 0x90);
    info->rec_a0[0] = F<u64>(rec, 0xa0);
    info->rec_a0[1] = F<u64>(rec, 0xa8);
    info->rec_b0[0] = F<u64>(rec, 0xb0);
    info->rec_b0[1] = F<u64>(rec, 0xb8);
    info->rec_c0[0] = F<u64>(rec, 0xc0);
    info->rec_c0[1] = F<u64>(rec, 0xc8);
    return found;
}

// 0x140645fe0: release one lease of `id`. Returns 1 when the map node was
// erased.
u32 sub_140645fe0(u8** handle, const RawString* key, u64 id) {
    u8* core = *handle;
    u32 result = core[0x191];
    if (static_cast<u8>(result) != 0) ThrowNotReentrant(core);
    F<u16>(core, 0x191) = 1;
    u8* header = core + 0xd8;
    u8* node = FindLease(header, id, key);
    if (node != nullptr) {
        u8* rec = F<u8*>(node, 0x48);
        if (--F<u64>(rec, 0xd0) == 0 && rec[0xd8] == 0) {
            u64 b8 = F<u64>(rec, 0xb8);
            u64 c0 = F<u64>(rec, 0xc0);
            u64 tok = F<u64>(rec, 0xa0);
            F<u64>(rec, 0xc8) = 0;
            F<u64>(rec, 0xa8) = 0;
            F<u64>(rec, 0xb0) = 0;
            F<u64>(rec, 0xa0) = 0;
            F<u64>(rec, 0xb8) = 0;
            F<u64>(rec, 0xc0) = 0;
            bool released = true;
            if (tok != 0) {
                try {
                    InvokeRelease(core, tok);
                } catch (...) {
                    SaturatingIncrement(core);
                    released = false;
                }
            }
            if (released) {
                F<u64>(core, 0x160) -= b8;
                F<u64>(core, 0x168) -= c0;
            } else {
                F<u64>(core, 0x170) += b8;
                F<u64>(core, 0x178) += c0;
            }

            // std::vector<0x40-byte live texture> at core+0x130: erase the
            // element whose shared_ptr<Rec> (+0x00/+0x08) points at rec.
            u8* it = F<u8*>(core, 0x130);
            u8* end = F<u8*>(core, 0x138);
            u8* elem = nullptr;
            while (it != end) {
                u8* cur = it;
                it += 0x40;
                if (F<u8*>(cur, 0x00) == rec) {
                    elem = cur;
                    break;
                }
            }
            if (elem != nullptr) {
                u64 tok2 = F<u64>(elem, 0x10);
                bool ok2 = true;
                if (tok2 != 0) {
                    try {
                        InvokeRelease(core, tok2);
                    } catch (...) {
                        SaturatingIncrement(core);
                        ok2 = false;
                    }
                }
                if (ok2) {
                    F<u64>(core, 0x160) -= F<u64>(elem, 0x28);
                    F<u64>(core, 0x168) -= F<u64>(elem, 0x30);
                } else {
                    F<u64>(core, 0x170) += F<u64>(elem, 0x28);
                    F<u64>(core, 0x178) += F<u64>(elem, 0x30);
                }
                u8* last = F<u8*>(core, 0x138);
                u8* nxt = it;  // elem + 0x40
                u8* cur = elem;
                if (last != nxt) {
                    for (;;) {
                        u64 p0 = F<u64>(nxt, 0x00);
                        u64 p1 = F<u64>(nxt, 0x08);
                        F<u64>(nxt, 0x00) = 0;
                        F<u64>(nxt, 0x08) = 0;
                        void* oldc = F<void*>(cur, 0x08);
                        F<u64>(cur, 0x00) = p0;
                        F<u64>(cur, 0x08) = p1;
                        if (oldc != nullptr) sub_1400057b0(oldc);
                        std::memcpy(cur + 0x10, nxt + 0x10, 0x30);
                        nxt += 0x40;
                        if (last == nxt) break;
                        cur += 0x40;
                    }
                    nxt = F<u8*>(core, 0x138);
                }
                void* ctrl = F<void*>(nxt, -0x38);
                F<u8*>(core, 0x138) = nxt - 0x40;
                if (ctrl != nullptr) sub_1400057b0(ctrl);
            }
        }
        u8* n = static_cast<u8*>(sub_140aec890(node, header));
        if (F<void*>(n, 0x50) != nullptr) sub_1400057b0(F<void*>(n, 0x50));
        if (F<char*>(n, 0x28) != reinterpret_cast<char*>(n + 0x38))
            sub_140af1ff0(F<char*>(n, 0x28), F<u64>(n, 0x38) + 1);
        result = 1;
        sub_140af1ff0(n, 0x58);
        --F<u64>(core, 0xf8);
    }
    core[0x191] = 0;
    return result;
}

// 0x1406463e0: acquire an additional lease on `id`; returns the new handle
// (from the global counter 0x140b9c140) or 0 when `id`/key do not match.
u64 sub_1406463e0(u8** handle, const RawString* key, u64 id) {
    u8* core = *handle;
    if (core[0x191] != 0) ThrowNotReentrant(core);
    F<u16>(core, 0x191) = 1;
    BusyGuard busy{core};
    u8* header = core + 0xd8;
    u8* src = FindLease(header, id, key);
    if (src == nullptr) return 0;
    if (F<u64>(core, 0xf8) >= F<u64>(core, 0x90))
        ThrowLength(GB_GP(const char, 0x140c94515));  // "texture lease budget exceeded"

    u64* counter = GB_GP(u64, 0x140b9c140);
    u64 v = __atomic_load_n(counter, __ATOMIC_RELAXED);
    for (;;) {
        if (v > 0x4fffffffffffffffull) ThrowLength(GB_GP(const char, 0x140c94533));  // "asset handle exhausted"
        if (__atomic_compare_exchange_n(counter, &v, v + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) break;
    }
    u64 newid = v;

    u8* hint = header;
    if (F<u8*>(header, 0x08) != nullptr) {
        hint = LowerBound(header, newid);
        if (hint != header && newid >= F<u64>(hint, 0x20)) {
            ++F<u64>(F<u8*>(src, 0x48), 0xd0);
            return newid;
        }
    }

    u8* node = static_cast<u8*>(sub_140af2030(0x58));
    F<u64>(node, 0x20) = newid;
    F<u8*>(node, 0x28) = node + 0x38;
    try {
        sub_1400883a0(node + 0x28, F<const char*>(src, 0x28), F<u64>(src, 0x30));
    } catch (...) {
        sub_140af1ff0(node, 0x58);
        throw;
    }
    // shared_ptr<Rec> copy (node+0x48 = src+0x48)
    void* ctrl = F<void*>(src, 0x50);
    F<u64>(node, 0x48) = F<u64>(src, 0x48);
    F<void*>(node, 0x50) = ctrl;
    if (ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(ctrl, 0x08), 1, __ATOMIC_SEQ_CST);
        if (old == 0x7fffffff) __builtin_trap();
    }

    u64 nkey = F<u64>(node, 0x20);
    InsertPos pos;
    sub_140644a10(&pos, core + 0xd0, hint, nkey);
    if (pos.second != nullptr) {
        bool left = pos.first != nullptr || header == pos.second;
        if (!left) left = nkey < F<u64>(pos.second, 0x20);
        sub_140aecde0(left ? 1 : 0, node, pos.second, header);
        ++F<u64>(core, 0xf8);
    } else {
        if (F<void*>(node, 0x50) != nullptr) sub_1400057b0(F<void*>(node, 0x50));
        sub_140acf650(node + 0x28);
        sub_140af1ff0(node, 0x58);
    }
    ++F<u64>(F<u8*>(src, 0x48), 0xd0);
    return newid;
}

// 0x140646770
u32 sub_140646770(u8** handle, const RawString* key, u64 id, u32* width, u32* height) {
    u8* core = *handle;
    u32 found = core[0x191];
    if (static_cast<u8>(found) != 0) ThrowNotReentrant(core);
    u8* node = FindLease(core + 0xd8, id, key);
    if (node == nullptr) return found;
    u8* rec = F<u8*>(node, 0x48);
    *width = F<u32>(rec, 0x98);
    *height = F<u32>(rec, 0x9c);
    return 1;
}

// 0x1406468b0
u32 sub_1406468b0(u8** handle, const RawString* key, u64 id, u32 index, AtlasFrameInfo* info) {
    u8* core = *handle;
    u32 found = core[0x191];
    if (static_cast<u8>(found) != 0) ThrowNotReentrant(core);
    u8* node = FindLease(core + 0x108, id, key);
    if (node == nullptr) return found;
    // layout: atlas node +0x58 qword, +0x60/+0x68 vector<16-byte frame>
    u8* frames = F<u8*>(node, 0x60);
    u64 count = static_cast<u64>(static_cast<i64>(F<u8*>(node, 0x68) - frames) >> 4);
    if (static_cast<u64>(index) >= count) return found;
    u8* rec = F<u8*>(node, 0x48);
    if (F<u64>(rec, 0xa0) == 0) return found;
    u8* backend = F<u8*>(core, 0xb8);
    const u8* fr = frames + (static_cast<u64>(index) << 4);
    found = 1;
    info->node_58 = F<u64>(node, 0x58);
    info->backend_00 = F<u64>(backend, 0x00);
    info->backend_18[0] = F<u64>(backend, 0x18);
    info->backend_18[1] = F<u64>(backend, 0x20);
    info->backend_28[0] = F<u64>(backend, 0x28);
    info->backend_28[1] = F<u64>(backend, 0x30);
    info->rec_78[0] = F<u64>(rec, 0x78);
    info->rec_78[1] = F<u64>(rec, 0x80);
    info->rec_88[0] = F<u64>(rec, 0x88);
    info->rec_88[1] = F<u64>(rec, 0x90);
    info->rec_a0[0] = F<u64>(rec, 0xa0);
    info->rec_a0[1] = F<u64>(rec, 0xa8);
    info->rec_b0[0] = F<u64>(rec, 0xb0);
    info->rec_b0[1] = F<u64>(rec, 0xb8);
    info->rec_c0[0] = F<u64>(rec, 0xc0);
    info->rec_c0[1] = F<u64>(rec, 0xc8);
    info->backend_10 = F<u64>(backend, 0x10);
    info->frame[0] = F<u64>(fr, 0x00);
    info->frame[1] = F<u64>(fr, 0x08);
    info->index = index;
    info->flag_9c = 0;
    return found;
}

// 0x140646b20. Hidden result pointer in rcx.
ClipRef* sub_140646b20(ClipRef* out, u8** handle, const RawString* key, u64 id, const RawString* clip,
                       u64 value) {
    u8* core = *handle;
    if (core[0x191] != 0) ThrowNotReentrant(core);
    u8* node = FindLease(core + 0x108, id, key);
    if (node == nullptr) ThrowInvalid(GB_GP(const char, 0x140c94550));  // "animation atlas stale or foreign"

    // layout: atlas node +0x78/+0x80 vector<0x40-byte clip>, std::string name at +0x00
    u8* it = F<u8*>(node, 0x78);
    u8* end = F<u8*>(node, 0x80);
    for (; it != end; it += 0x40) {
        u64 n = F<u64>(it, 0x08);
        if (n == clip->len && (n == 0 || std::memcmp(F<const char*>(it, 0x00), clip->ptr, n) == 0)) break;
    }
    if (it == end) ThrowInvalid(GB_GP(const char, 0x140c94571));  // "animation clip missing"

    out->atlas_key.buf[0] = 0;
    out->atlas_key.ptr = out->atlas_key.buf;
    out->atlas_key.len = 0;
    out->clip_name.ptr = out->clip_name.buf;
    out->clip_name.buf[0] = 0;
    out->clip_name.len = 0;
    out->handle = 0;
    out->backend_10 = 0;
    out->value_50 = 0;
    out->value_58 = 0;
    {
        struct StrGuard {
            ClipRef* o;
            ~StrGuard() {
                if (o != nullptr) {
                    sub_140acf650(&o->clip_name);
                    sub_140acf650(&o->atlas_key);
                }
            }
        } g{out};
        sub_140ad2440(&out->atlas_key, key);
        sub_140ad2440(&out->clip_name, clip);
        g.o = nullptr;
    }
    out->handle = id;
    out->backend_10 = F<u64>(F<u8*>(core, 0xb8), 0x10);
    out->value_58 = value;
    out->value_50 = value;
    return out;
}

}  // namespace gt::world

GB_HOOK(0x140645650, gt::world::sub_140645650)
GB_HOOK(0x140645c80, gt::world::sub_140645c80)
GB_HOOK(0x140645cf0, gt::world::sub_140645cf0)
GB_HOOK(0x140645df0, gt::world::sub_140645df0)
GB_HOOK(0x140645fe0, gt::world::sub_140645fe0)
GB_HOOK(0x1406463e0, gt::world::sub_1406463e0)
GB_HOOK(0x140646770, gt::world::sub_140646770)
GB_HOOK(0x1406468b0, gt::world::sub_1406468b0)
GB_HOOK(0x140646b20, gt::world::sub_140646b20)
