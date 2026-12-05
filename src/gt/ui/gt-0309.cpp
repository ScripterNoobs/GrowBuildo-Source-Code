// Batch gt-0309 (batch index 308): gt-app functions 0x140492040..0x140492dfa
// (menus / HUD / GUI components, weak subsystem attribution).
//
// Contents (translated from rebuild-asm/text/chunks/140486eb0.asm lines
// 8766-9720, Hex-Rays as a hint):
//   0x140492040 / 0x140492080  std::function _M_manager of locally stored
//                lambdas (capture = one pointer); typeinfo 0x140c640e8 / 0x140c640d8.
//   0x1404920c0  slot lookup: index < count and <= 0xffff -> base[index]
//                (stride 0x1a8); otherwise a std::map<u64, ptr[3]> at
//                owner+0x58 keyed by (index-0x10000)/3+1 (or owner+0xe8).
//   0x1404921b0 / 0x1404921c0  bare `ret`.
//   0x1404921d0  lambda invoker: sub_14047ca40(arg, capture).
//   0x1404921e0  lambda invoker: requires the event name "OnStoreBuyConfirm",
//                otherwise throws std::runtime_error("only Buy dispatches a
//                parent callback"); increments the captured counter.
//   0x140492280  std::_Rb_tree::_M_erase of a map whose 0x90-byte nodes hold
//                three std::string (+0x20, +0x40, +0x60) (GCC unrolled the
//                recursion 9 levels deep; same order of frees).
//   0x140492780 / 790 / 7a0 / 810  sized operator delete of 0x18/0x18/0x70/0x70.
//   0x1404927b0  destroys three std::vector members (+0x40, +0x28, +0x10).
//   0x140492820  compacting move: fills free 0x1c-byte records (and their
//                0x20-byte twins at +0x98) from slot 63-n, then move-constructs
//                the 0x60-byte object into the result.
//   0x140492a90  std::map<unsigned long long,...>::_M_get_insert_unique_pos.
//   0x140492b60 / 0x140492cb0  std::map<std::string,...>::_M_get_insert_unique_pos
//                (key given as pointer + length).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);       // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                     // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                       // std::runtime_error::~runtime_error()
void* sub_140aec1b0(void* node);                                      // std::_Rb_tree_decrement
// game code
std::uint64_t sub_14047ca40(void* arg, void* capture);
}

namespace gt::ui {

namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

struct NodePair {
    void* first;
    void* second;
};

// std::string::compare-style three-way compare (_S_compare on the length
// difference), exactly as inlined in the original.
inline int CompareKeys(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = alen;
    if (blen <= alen) n = blen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffffLL) return 1;
    if (d < -0x80000000LL) return -1;
    return static_cast<int>(d);
}

// Destroys one std::string at the given node offset (SSO buffer at +0x10).
inline void DisposeString(char* node, std::uint64_t off) {
    char* p = F<char*>(node, off);
    if (p != node + off + 0x10) sub_140af1ff0(p, F<std::uint64_t>(node, off + 0x10) + 1);
}

}  // namespace

// 0x140492040: _M_manager of a local lambda (typeinfo 0x140c640e8).
bool FunctionManager_140492040(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c640e8);
        return false;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x140492080: _M_manager of a local lambda (typeinfo 0x140c640d8).
bool FunctionManager_140492080(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c640d8);
        return false;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x1404920c0: element lookup. Small indices below `count` index the inline
// array (stride 0x1a8); everything else goes through the map at owner+0x58
// (root +0x60), whose node value (+0x28) is an array of three pointers.
void* SlotLookup_1404920c0(std::uint32_t idx, char* base, std::uint32_t count, char* owner) {
    std::uint64_t r;
    std::uint64_t key;
    char* x;
    if (idx >= count) {
        if (idx <= 0xffff) {
            key = F<std::uint64_t>(owner, 0xe8);
            r = 0;
            goto search;
        }
        goto split;
    }
    if (idx > 0xffff) goto split;
    x = F<char*>(owner, 0x60);
    if (x == nullptr) return base + static_cast<std::uint64_t>(idx) * 0x1a8;
    key = F<std::uint64_t>(owner, 0xe8);
    r = idx;
    goto walk;
split: {
    std::uint32_t v = idx - 0x10000u;
    key = static_cast<std::uint32_t>(v / 3u + 1u);
    r = v % 3u;
}
search:
    x = F<char*>(owner, 0x60);
    if (x == nullptr) goto fallback;
walk: {
    char* header = owner + 0x58;
    char* y = header;
    while (x != nullptr) {
        char* left = F<char*>(x, 0x10);
        char* right = F<char*>(x, 0x18);
        if (F<std::uint64_t>(x, 0x20) >= key) {
            y = x;
            x = left;
        } else {
            x = right;
        }
    }
    if (header != y && key >= F<std::uint64_t>(y, 0x20)) return F<void*>(y, 0x28 + r * 8);
}
fallback:
    if (static_cast<std::uint32_t>(r) < count) return base + r * 0x1a8;
    return base;
}

// 0x1404921b0 / 0x1404921c0: bare `ret` (not hooked: --check reports too few
// bytes before the next function entry, cannot patch).
void Nullsub_1404921b0() {}
void Nullsub_1404921c0() {}

// 0x1404921d0: lambda invoker forwarding the captured pointer.
std::uint64_t Invoke_1404921d0(void** functor, void* arg) {
    return sub_14047ca40(arg, *functor);
}

// 0x1404921e0: lambda invoker; only "OnStoreBuyConfirm" is accepted.
std::int32_t* Invoke_1404921e0(std::int32_t** functor, char* const* name) {
    std::int32_t* counter = GB_G(std::int32_t*, 0x140d04ec0);
    std::int32_t v = *counter + 1;
    bool match = false;
    if (reinterpret_cast<const std::uint64_t*>(name)[1] == 17) {
        const char* s = *name;
        std::uint64_t lo;
        std::uint64_t hi;
        std::memcpy(&lo, s, 8);
        std::memcpy(&hi, s + 8, 8);
        match = ((hi ^ 0x7269666e6f437975ull) | (lo ^ 0x4265726f74536e4full)) == 0 && s[16] == 'm';
    }
    if (!match) {
        *counter = v;
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            // "only Buy dispatches a parent callback"
            sub_140abd5c0(e, GB_GP(const char, 0x140c63678));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    *counter = v;
    std::int32_t* p = *functor;
    ++*p;
    return p;
}

// 0x140492280: _Rb_tree::_M_erase (right subtree recursively, then the node,
// then continue with the left child).
void TreeErase_140492280(char* x) {
    while (x != nullptr) {
        TreeErase_140492280(F<char*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        DisposeString(x, 0x68);
        DisposeString(x, 0x48);
        DisposeString(x, 0x20);
        sub_140af1ff0(x, 0x90);
        x = left;
    }
}

// 0x140492780 / 0x140492790 / 0x1404927a0 / 0x140492810: sized deletes.
void Delete18_140492780(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_140492790(void* p) { sub_140af1ff0(p, 0x18); }
void Delete70_1404927a0(void* p) { sub_140af1ff0(p, 0x70); }
void Delete70_140492810(void* p) { sub_140af1ff0(p, 0x70); }

// 0x1404927b0: destroys the vectors at +0x40, +0x28, +0x10.
void DestroyVectors_1404927b0(char* self) {
    char* p = F<char*>(self, 0x40);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x50) - p));
    p = F<char*>(self, 0x28);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x38) - p));
    p = F<char*>(self, 0x10);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x20) - p));
}

// 0x140492820: compacts the 0x1c-byte records at src+0x30 (and the matching
// 0x20-byte entries at (*src)+0x98) using slot 63-n (n = u32 at +0x50), then
// move-constructs the 0x60-byte object into *out and returns out.
char* CompactMove_140492820(char* out, char* src) {
    constexpr std::uint64_t kInv7 = 0x6db6db6db6db6db7ull;
    std::uint32_t n = F<std::uint32_t>(src, 0x50);
    char* end = F<char*>(src, 0x38);
    char* begin = F<char*>(src, 0x30);
    if (n <= 0x3f) {
        std::uint64_t k = 0x3fu - n;
        std::uint64_t diff = static_cast<std::uint64_t>(end - begin);
        if (k < (static_cast<std::uint64_t>(static_cast<std::int64_t>(diff) >> 2) * kInv7)) {
            if (diff != 0) {
                std::uint64_t koff32 = k << 5;
                std::uint64_t koff28 = k * 0x1c;
                std::uint64_t i = 0;
                do {
                    std::uint64_t ioff28 = i * 0x1c;
                    char* rec = begin + ioff28;
                    if (F<std::int32_t>(rec, 0x18) == 0 && F<std::int32_t>(rec, 0x8) == 0 &&
                        static_cast<std::uint64_t>(F<std::uint32_t>(src, 0x50)) + i != 0x20) {
                        char* arr = F<char*>(src, 0x0);
                        char* d = arr + (i << 5) + 0x98;
                        char* s = arr + koff32 + 0x98;
                        unsigned char a0[16];
                        unsigned char a1[16];
                        std::memcpy(a0, s + 0x10, 16);
                        std::memcpy(a1, s, 16);
                        std::memcpy(d + 0x10, a0, 16);
                        std::memcpy(d, a1, 16);
                        begin = F<char*>(src, 0x30);
                        end = F<char*>(src, 0x38);
                        unsigned char b0[16];
                        std::memcpy(b0, begin + koff28, 16);
                        std::memcpy(begin + ioff28, b0, 16);
                        std::memcpy(b0, begin + koff28 + 0xc, 16);
                        std::memcpy(begin + ioff28 + 0xc, b0, 16);
                    }
                    ++i;
                } while (i < static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 2) * kInv7);
            }
            n = F<std::uint32_t>(src, 0x50);
        }
    }
    for (std::uint64_t off = 0; off < 0x30; off += 8) {
        std::uint64_t v = F<std::uint64_t>(src, off);
        F<std::uint64_t>(src, off) = 0;
        F<std::uint64_t>(out, off) = v;
    }
    std::uint32_t f48 = F<std::uint32_t>(src, 0x48);
    std::uint32_t f4c = F<std::uint32_t>(src, 0x4c);
    std::uint32_t f54 = F<std::uint32_t>(src, 0x54);
    std::uint64_t cap = F<std::uint64_t>(src, 0x40);
    F<std::uint64_t>(src, 0x38) = 0;
    F<std::uint64_t>(src, 0x40) = 0;
    F<std::uint64_t>(src, 0x30) = 0;
    std::uint64_t f58 = F<std::uint64_t>(src, 0x58);
    F<char*>(out, 0x30) = begin;
    F<std::uint64_t>(out, 0x58) = f58;
    F<char*>(out, 0x38) = end;
    F<std::uint64_t>(out, 0x40) = cap;
    F<std::uint32_t>(out, 0x48) = f48;
    F<std::uint32_t>(out, 0x4c) = f4c;
    F<std::uint32_t>(out, 0x50) = n;
    F<std::uint32_t>(out, 0x54) = f54;
    return out;
}

// 0x140492a90: std::map<unsigned long long, ...>::_M_get_insert_unique_pos.
NodePair* GetInsertUniquePosU64_140492a90(NodePair* out, char* tree, std::uint64_t k) {
    char* x = F<char*>(tree, 0x10);
    char* y = tree + 0x8;
    bool comp = true;
    std::uint64_t ykey = 0;
    while (x != nullptr) {
        y = x;
        ykey = F<std::uint64_t>(x, 0x20);
        comp = k < ykey;
        x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
    }
    char* j = y;
    if (comp) {
        if (j == F<char*>(tree, 0x18)) {
            out->second = y;
            out->first = nullptr;
            return out;
        }
        j = static_cast<char*>(sub_140aec1b0(j));
        ykey = F<std::uint64_t>(j, 0x20);
    }
    if (ykey < k) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = j;
    }
    return out;
}

namespace {

// Shared body of 0x140492b60 / 0x140492cb0:
// std::map<std::string, ...>::_M_get_insert_unique_pos(key = {kp, klen}).
inline NodePair* GetInsertUniquePosStr(NodePair* out, char* tree, const char* kp, std::uint64_t klen) {
    char* x = F<char*>(tree, 0x10);
    char* y = tree + 0x8;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = CompareKeys(kp, klen, F<const char*>(x, 0x20), F<std::uint64_t>(x, 0x28)) < 0;
        x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
    }
    char* j = y;
    if (comp) {
        if (F<char*>(tree, 0x18) == j) {
            out->first = nullptr;
            out->second = y;
            return out;
        }
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (CompareKeys(F<const char*>(j, 0x20), F<std::uint64_t>(j, 0x28), kp, klen) < 0) {
        out->first = nullptr;
        out->second = y;
    } else {
        out->first = j;
        out->second = nullptr;
    }
    return out;
}

}  // namespace

// 0x140492b60
NodePair* GetInsertUniquePosStr_140492b60(NodePair* out, char* tree, const char* kp, std::uint64_t klen) {
    return GetInsertUniquePosStr(out, tree, kp, klen);
}

// 0x140492cb0 (identical code for a different map instantiation)
NodePair* GetInsertUniquePosStr_140492cb0(NodePair* out, char* tree, const char* kp, std::uint64_t klen) {
    return GetInsertUniquePosStr(out, tree, kp, klen);
}

}  // namespace gt::ui

GB_HOOK(0x140492040, gt::ui::FunctionManager_140492040)
GB_HOOK(0x140492080, gt::ui::FunctionManager_140492080)
GB_HOOK(0x1404920c0, gt::ui::SlotLookup_1404920c0)
GB_HOOK(0x1404921d0, gt::ui::Invoke_1404921d0)
GB_HOOK(0x1404921e0, gt::ui::Invoke_1404921e0)
GB_HOOK(0x140492280, gt::ui::TreeErase_140492280)
GB_HOOK(0x140492780, gt::ui::Delete18_140492780)
GB_HOOK(0x140492790, gt::ui::Delete18_140492790)
GB_HOOK(0x1404927a0, gt::ui::Delete70_1404927a0)
GB_HOOK(0x1404927b0, gt::ui::DestroyVectors_1404927b0)
GB_HOOK(0x140492810, gt::ui::Delete70_140492810)
GB_HOOK(0x140492820, gt::ui::CompactMove_140492820)
GB_HOOK(0x140492a90, gt::ui::GetInsertUniquePosU64_140492a90)
GB_HOOK(0x140492b60, gt::ui::GetInsertUniquePosStr_140492b60)
GB_HOOK(0x140492cb0, gt::ui::GetInsertUniquePosStr_140492cb0)
