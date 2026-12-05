// Batch gt-0310 (index 309): gt-app functions at 0x140492e00 .. 0x14049bb00.
//
// Pre-conversion pass. Translated from text/chunks/140492e00.asm (objdump in
// out/cache/text.dis) and the ida-full Hex-Rays output.
//
// Content: libstdc++ container instantiations used by the client Lua font
// bridge (typeinfo names of the std::function managers below:
// gt::ClientLuaFontsNative::Implementation::Backend(void)::{lambda ...}),
//   * std::map<std::string, ...>::_M_get_insert_unique_pos / _hint_ clones
//     (key passed as data/length, LTO .isra form),
//   * std::map<std::string, {u64, std::map<u64,{..,shared_ptr}>, std::string}>
//     ::_M_emplace_hint_unique (node 0x90) and its _M_erase,
//   * std::map<uint32_t, std::shared_ptr<T>>::_M_emplace_hint_unique (node 0x38),
//   * std::map<u64, V> (node 0xa0, V = 3 polymorphic owners + 3 shared_ptrs +
//     std::string) _M_erase, the V destructor, and two weak_ptr-locked
//     lookups/ref-count drops on a map held by a weakly referenced object,
//   * std::function / boost::function managers, vector<T*>::_M_realloc_append,
//     a "throw if !flag" helper and a three-vector destructor.
//
// The large functions of this batch (state machines / renderers of 1.1-17 KB
// with many Hex-Rays warnings) are left for a dedicated pass (see manifest).
#include <climits>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_309_types.hpp"

using gt::ui::b309::PosPair;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void* sub_140aec1b0(void* node);                                        // _Rb_tree_decrement
void* sub_140aec260(void* node);                                        // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec890(void* node, void* header);                          // _Rb_tree_rebalance_for_erase
bool sub_140a847f0(const void* self, const void* other);                // std::type_info::operator==
void sub_1400883a0(void* str, const char* src, std::uint64_t len);      // string::_M_construct<true>
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* obj);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dest)(void*));  // __cxa_throw
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (CRT import thunk)

// original code
void sub_140077ce0(void* ctrl);                    // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);                    // _Sp_counted_base::_M_release (out of line)
void sub_14008c2e0(void* ctrl);                    // _Sp_counted_base::_M_weak_release (out of line)
void sub_1405c65d0(void* obj);                     // destructor body of the 0x1a8-byte owned object
void sub_140ac6080(void* exc, const void* arg);    // exception object constructor
void sub_140ac61e0(void* exc);                     // exception object destructor
PosPair* sub_140492b60(PosPair* res, void* tree, const char* k, std::uint64_t klen);  // _M_get_insert_unique_pos
PosPair* sub_140492f50(PosPair* res, void* tree, void* hint, const char* k, std::uint64_t klen);
}

namespace gt::ui {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* P(void* base, std::uintptr_t off) { return static_cast<char*>(base) + off; }

// _Rb_tree_node_base
inline char*& Left(void* n) { return F<char*>(n, 0x10); }
inline char*& Right(void* n) { return F<char*>(n, 0x18); }

// std::basic_string::compare as inlined by the original (memcmp of the common
// prefix, then the length difference clamped to int).
inline int StrCmp(const char* a, u64 al, const char* b, u64 bl) {
    u64 n = (bl <= al) ? bl : al;
    if (n != 0) {
        int r = sub_1409e1468(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(al - bl);
    if (d > INT_MAX) return INT_MAX;
    if (d < INT_MIN) return INT_MIN;
    return static_cast<int>(d);
}
inline const char* KeyData(void* n) { return F<const char*>(n, 0x20); }
inline u64 KeyLen(void* n) { return F<u64>(n, 0x28); }

// std::string at s (SSO buffer at s+0x10) - destructor.
inline void StrFree(char* s) {
    char* p = F<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<u64>(s, 0x10) + 1);
}

// _Sp_counted_base::_M_release as inlined by the original.
inline void SpRelease(char* c) {
    if (F<u64>(c, 8) == 0x100000001ull) {
        F<u64>(c, 8) = 0;
        GB_VCALL(void(void*), c, 0x10)(c);   // _M_dispose
        GB_VCALL(void(void*), c, 0x18)(c);   // _M_destroy
    } else if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

// _Sp_counted_base::_M_add_ref_lock_nothrow (weak_ptr::lock); trap on overflow.
inline bool SpLock(char* c) {
    std::int32_t* p = &F<std::int32_t>(c, 8);
    std::int32_t cur = __atomic_load_n(p, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return false;
        if (__atomic_compare_exchange_n(p, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (cur == 0x7fffffff) __builtin_trap();
    return true;
}

// Deleting destructor (vtable slot 1) of an owned polymorphic object; the
// original devirtualizes the common case (0x1405c6690, object size 0x1a8).
inline void OwnedDelete(char* o) {
    auto fn = GB_VCALL(void(void*), o, 0x8);
    if (reinterpret_cast<void*>(fn) == static_cast<void*>(GB_GP(char, 0x1405c6690))) {
        sub_1405c65d0(o);
        sub_140af1ff0(o, 0x1a8);
    } else {
        fn(o);
    }
}

// Value type of the u64-keyed map (node 0xa0, value at node+0x28).
//   +0x00..+0x10 three owning pointers, +0x18/+0x28/+0x38 three shared_ptrs
//   (ctrl at +0x20/+0x30/+0x40), +0x48 std::string.
inline void Value28Destroy(char* v) {
    StrFree(v + 0x48);
    for (char* p = v + 0x38; p != v + 0x8; p -= 0x10) {
        char* c = F<char*>(p, 8);
        if (c != nullptr) SpRelease(c);
    }
    for (char* q = v + 0x18; q != v;) {
        q -= 8;
        char* o = F<char*>(q, 0);
        if (o != nullptr) OwnedDelete(o);
    }
}

// Shared body of the _M_get_insert_hint_unique_pos instantiations.
template <class LessKN, class LessNK, class Fallback>
inline PosPair* HintPos(PosPair* res, char* tree, char* pos, LessKN less_k_node, LessNK less_node_k,
                        Fallback fallback) {
    char* header = tree + 8;
    if (pos == header) {
        if (F<u64>(tree, 0x28) != 0 && less_node_k(F<char*>(tree, 0x20))) {
            res->first = nullptr;
            res->second = F<char*>(tree, 0x20);
            return res;
        }
        return fallback();
    }
    if (less_k_node(pos)) {
        if (F<char*>(tree, 0x18) == pos) {
            res->first = pos;
            res->second = pos;
            return res;
        }
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (less_node_k(before)) {
            if (Right(before) == nullptr) {
                res->first = nullptr;
                res->second = before;
            } else {
                res->first = pos;
                res->second = pos;
            }
            return res;
        }
        return fallback();
    }
    if (less_node_k(pos)) {
        if (F<char*>(tree, 0x20) == pos) {
            res->first = nullptr;
            res->second = pos;
            return res;
        }
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (less_k_node(after)) {
            if (Right(pos) == nullptr) {
                res->first = nullptr;
                res->second = pos;
            } else {
                res->first = after;
                res->second = after;
            }
            return res;
        }
        return fallback();
    }
    res->first = pos;
    res->second = nullptr;
    return res;
}

}  // namespace

// 0x140492e00: std::_Rb_tree<std::string, ...>::_M_get_insert_unique_pos(k)
// (.isra: key as data/length; tree header at tree+8).
PosPair* sub_140492e00(PosPair* res, char* tree, const char* k, u64 klen) {
    char* x = F<char*>(tree, 0x10);
    char* y = tree + 8;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = StrCmp(k, klen, KeyData(x), KeyLen(x)) < 0;
        x = comp ? Left(x) : Right(x);
    }
    char* j = y;
    if (comp) {
        if (F<char*>(tree, 0x18) == j) {
            res->first = nullptr;
            res->second = y;
            return res;
        }
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (StrCmp(KeyData(j), KeyLen(j), k, klen) < 0) {
        res->first = nullptr;
        res->second = y;
    } else {
        res->first = j;
        res->second = nullptr;
    }
    return res;
}

// 0x140492f50: std::_Rb_tree<std::string, ...>::_M_get_insert_hint_unique_pos(pos, k)
PosPair* sub_140492f50(PosPair* res, char* tree, char* pos, const char* k, u64 klen) {
    return HintPos(
        res, tree, pos,
        [&](char* n) { return StrCmp(k, klen, KeyData(n), KeyLen(n)) < 0; },
        [&](char* n) { return StrCmp(KeyData(n), KeyLen(n), k, klen) < 0; },
        [&]() { return ::sub_140492b60(res, tree, k, klen); });
}

// 0x140493220: std::function _M_manager for
// ClientLuaFontsNative::Implementation::Backend()::{lambda(const string&, const string&)#1}
// (heap functor 0x18 bytes: two words + weak_ptr control block at +0x10).
bool sub_140493220(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c64030);  // typeinfo
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* d = static_cast<char*>(sub_140af2030(0x18));
        F<u64>(d, 0) = F<u64>(s, 0);
        F<u64>(d, 8) = F<u64>(s, 8);
        char* c = F<char*>(s, 0x10);
        F<char*>(d, 0x10) = c;
        if (c != nullptr && __atomic_add_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            __builtin_trap();
        *dest = d;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            char* c = F<char*>(p, 0x10);
            if (c != nullptr) sub_14008c2e0(c);
            sub_140af1ff0(p, 0x18);
        }
    }
    return false;
}

namespace {
// Shared body of the two 16-byte (pointer + weak_ptr control block) managers.
inline bool Manager16(void** dest, void* const* src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* d = static_cast<char*>(sub_140af2030(0x10));
        char* c = F<char*>(s, 8);
        F<u64>(d, 0) = F<u64>(s, 0);
        F<char*>(d, 8) = c;
        if (c != nullptr && __atomic_add_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            __builtin_trap();
        *dest = d;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            char* c = F<char*>(p, 8);
            if (c != nullptr) sub_14008c2e0(c);
            sub_140af1ff0(p, 0x10);
        }
    }
    return false;
}

// Shared body of the two boost::function functor managers (function pointer).
inline void BoostManager(void* const* in, void** out, u32 op, const void* tinfo) {
    if (op == 4) {
        // get_functor_type_tag
    } else if (op <= 1) {
        *out = *in;  // clone / move
        return;
    } else if (op == 2) {
        return;  // destroy: nothing
    } else if (op == 3) {
        bool eq = sub_140a847f0(*out, tinfo);
        *out = eq ? const_cast<void**>(in) : nullptr;
        return;
    }
    *out = const_cast<void*>(tinfo);
    F<std::uint16_t>(out, 8) = 0;  // const_qualified = volatile_qualified = false
}
}  // namespace

// 0x1404932e0: std::function _M_manager for Backend()::{lambda(const ClientLuaFontFace&)#1}
bool sub_1404932e0(void** dest, void* const* src, std::int32_t op) {
    return Manager16(dest, src, op, GB_GP(char, 0x140c64020));
}

// 0x1404933a0: std::function _M_manager for Backend()::{lambda(const ClientLuaFontFace&)#2}
bool sub_1404933a0(void** dest, void* const* src, std::int32_t op) {
    return Manager16(dest, src, op, GB_GP(char, 0x140c64010));
}

// 0x140493460 / 0x1404934e0: boost::detail::function::functor_manager<F>::manage
void sub_140493460(void* const* in, void** out, u32 op) {
    BoostManager(in, out, op, GB_GP(char, 0x140c64000));
}
void sub_1404934e0(void* const* in, void** out, u32 op) {
    BoostManager(in, out, op, GB_GP(char, 0x140c63ff0));
}

// 0x140493560: std::_Rb_tree<K(8 bytes), ...>::_M_erase (node 0x28).
void sub_140493560(char* x) {
    while (x != nullptr) {
        sub_140493560(Right(x));
        char* y = Left(x);
        sub_140af1ff0(x, 0x28);
        x = y;
    }
}

// 0x140493710: throws an exception object built from arg unless flag != 0.
void sub_140493710(u8 flag, const void* arg) {
    if (flag != 0) return;
    void* e = sub_140af2120(0x10);
    struct FreeGuard {
        void* e;
        ~FreeGuard() {
            if (e != nullptr) sub_140af2410(e);
        }
    } guard{e};
    sub_140ac6080(e, arg);
    guard.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), sub_140ac61e0);
}

// 0x140493770: destructor of a struct holding three std::vector (at +0x00,
// +0x18, +0x30), destroyed in reverse order.
void sub_140493770(char* self) {
    char* p = F<char*>(self, 0x30);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F<char*>(self, 0x40) - p));
    p = F<char*>(self, 0x18);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F<char*>(self, 0x28) - p));
    p = F<char*>(self, 0);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F<char*>(self, 0x10) - p));
}

// 0x1404937d0: std::map<uint32_t, std::shared_ptr<T>>::_M_emplace_hint_unique(
//     hint, const uint32_t& key, const shared_ptr<T>& value) (node 0x38:
//     key +0x20, shared_ptr +0x28/+0x30).
char* sub_1404937d0(char* tree, char* hint, const u32* key, const u64* value) {
    u32 k = *key;
    char* z = static_cast<char*>(sub_140af2030(0x38));
    F<u32>(z, 0x20) = k;
    u64 v0 = value[0];
    char* c = reinterpret_cast<char*>(value[1]);
    F<u64>(z, 0x28) = v0;
    F<char*>(z, 0x30) = c;
    if (c != nullptr) {
        if (__atomic_fetch_add(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
        k = F<u32>(z, 0x20);
    }
    char* header = tree + 8;
    auto key_of = [](char* n) { return F<u32>(n, 0x20); };
    PosPair pos;
    HintPos(
        &pos, tree, hint, [&](char* n) { return k < key_of(n); }, [&](char* n) { return key_of(n) < k; },
        [&]() {
            // _M_get_insert_unique_pos(k)
            char* x = F<char*>(tree, 0x10);
            char* y = header;
            bool comp = true;
            while (x != nullptr) {
                y = x;
                comp = k < key_of(x);
                x = comp ? Left(x) : Right(x);
            }
            char* j = y;
            if (comp) {
                if (F<char*>(tree, 0x18) == j) {
                    pos.first = nullptr;
                    pos.second = y;
                    return &pos;
                }
                j = static_cast<char*>(sub_140aec1b0(j));
            }
            if (key_of(j) < k) {
                pos.first = nullptr;
                pos.second = y;
            } else {
                pos.first = j;
                pos.second = nullptr;
            }
            return &pos;
        });
    char* p = static_cast<char*>(pos.second);
    if (p != nullptr) {
        bool left = pos.first != nullptr || p == header || k < key_of(p);
        sub_140aecde0(left, z, p, header);
        ++F<u64>(tree, 0x28);
        return z;
    }
    char* r = static_cast<char*>(pos.first);
    char* zc = F<char*>(z, 0x30);
    if (zc != nullptr) sub_1400057b0(zc);
    sub_140af1ff0(z, 0x38);
    return r;
}

// 0x140494980: std::vector<T*>::_M_realloc_append(T* const&).
void sub_140494980(char** vec, const u64* val) {
    char* end = vec[1];
    char* begin = vec[0];
    std::int64_t bytes = end - begin;
    u64 n = static_cast<u64>(bytes >> 3);
    if (n == 0x0fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c6377a));  // "vector::_M_realloc_append"
    u64 grow = (n != 0) ? n : 1;
    u64 len = n + grow;
    if (len > 0x0fffffffffffffffull) len = 0x0fffffffffffffffull;
    u64 cap_bytes = len * 8;
    char* nb = static_cast<char*>(sub_140af2030(cap_bytes));
    F<u64>(nb, bytes) = *val;
    char* out = nb;
    if (begin != end) {
        char* in = begin;
        do {
            u64 t = F<u64>(in, 0);
            out += 8;
            in += 8;
            F<u64>(out, -8) = t;
        } while (out != nb + bytes);
    }
    char* fin = out + 8;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(vec[2] - begin));
    vec[0] = nb;
    vec[1] = fin;
    vec[2] = nb + cap_bytes;
}

// 0x140495190: destructor of the u64-map value (see Value28Destroy).
void sub_140495190(char* v) { Value28Destroy(v); }

// 0x140495290: std::_Rb_tree<u64, pair<const u64, V>>::_M_erase (node 0xa0, V at +0x28).
void sub_140495290(char* x) {
    while (x != nullptr) {
        char* n = x;
        sub_140495290(Right(x));
        x = Left(x);
        Value28Destroy(n + 0x28);
        sub_140af1ff0(n, 0xa0);
    }
}

// 0x1404953c0: std::_Rb_tree<std::string, pair<const string, shared_ptr<T>>>::_M_erase
// (node 0x50: key string +0x20, shared_ptr +0x40/+0x48).
void sub_1404953c0(char* x) {
    while (x != nullptr) {
        sub_1404953c0(Right(x));
        char* y = Left(x);
        char* c = F<char*>(x, 0x48);
        if (c != nullptr) SpRelease(c);
        StrFree(x + 0x20);
        sub_140af1ff0(x, 0x50);
        x = y;
    }
}

// 0x140495770: locks the weak_ptr at **ref and tests whether the referenced
// object (+0xd8 must equal key[1]) holds key[0] in its u64 map at +0x58.
bool sub_140495770(char** ref, const u64* key) {
    char* wp = ref[0];
    char* c = F<char*>(wp, 8);
    if (c == nullptr || !SpLock(c)) return false;
    bool result = false;
    if (__atomic_load_n(&F<std::int32_t>(c, 8), __ATOMIC_RELAXED) != 0) {
        char* obj = F<char*>(wp, 0);
        if (obj != nullptr && F<u64>(obj, 0xd8) == key[1]) {
            char* x = F<char*>(obj, 0x60);
            if (x != nullptr) {
                char* hdr = obj + 0x58;
                char* y = hdr;
                u64 k = key[0];
                do {
                    if (F<u64>(x, 0x20) >= k) {
                        y = x;
                        x = Left(x);
                    } else {
                        x = Right(x);
                    }
                } while (x != nullptr);
                if (hdr != y) result = k >= F<u64>(y, 0x20);
            }
        }
    }
    SpRelease(c);
    return result;
}

// 0x1404958c0: same lookup; when found, drops the node's count at +0x90 and
// erases the node (value destructor + 0xa0 delete) when it reaches zero.
void sub_1404958c0(char** ref, const u64* key) {
    char* wp = ref[0];
    char* c = F<char*>(wp, 8);
    if (c == nullptr || !SpLock(c)) return;
    if (__atomic_load_n(&F<std::int32_t>(c, 8), __ATOMIC_RELAXED) != 0) {
        char* obj = F<char*>(wp, 0);
        if (obj != nullptr && F<u64>(obj, 0xd8) == key[1]) {
            char* x = F<char*>(obj, 0x60);
            if (x != nullptr) {
                char* hdr = obj + 0x58;
                char* y = hdr;
                u64 k = key[0];
                do {
                    if (F<u64>(x, 0x20) >= k) {
                        y = x;
                        x = Left(x);
                    } else {
                        x = Right(x);
                    }
                } while (x != nullptr);
                if (hdr != y && k >= F<u64>(y, 0x20)) {
                    if (--F<u64>(y, 0x90) == 0) {
                        char* n = static_cast<char*>(sub_140aec890(y, hdr));
                        Value28Destroy(n + 0x28);
                        sub_140af1ff0(n, 0xa0);
                        --F<u64>(obj, 0x78);
                    }
                }
            }
        }
    }
    SpRelease(c);
}

// 0x140495a30: std::_Rb_tree<K, pair<const K, shared_ptr<T>>>::_M_erase
// (node 0x38, shared_ptr control block at +0x30).
void sub_140495a30(char* x) {
    while (x != nullptr) {
        sub_140495a30(Right(x));
        char* y = Left(x);
        char* c = F<char*>(x, 0x30);
        if (c != nullptr) SpRelease(c);
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

// 0x140495d20: std::_Rb_tree<std::string, pair<const string, {u64, map<K,
// shared_ptr<T>>, string}>>::_M_erase (node 0x90: key +0x20, inner map header
// +0x48 / root +0x50, string +0x70).
void sub_140495d20(char* x) {
    while (x != nullptr) {
        char* n = x;
        sub_140495d20(Right(x));
        x = Left(x);
        StrFree(n + 0x70);
        char* m = F<char*>(n, 0x50);
        while (m != nullptr) {
            char* mn = m;
            sub_140495a30(Right(m));
            char* c = F<char*>(m, 0x30);
            m = Left(m);
            if (c != nullptr) SpRelease(c);
            sub_140af1ff0(mn, 0x38);
        }
        StrFree(n + 0x20);
        sub_140af1ff0(n, 0x90);
    }
}

// 0x140496700: std::map<std::string, {u64, map<..>, string}>::
// _M_emplace_hint_unique(hint, piecewise_construct, tuple<const string&>, tuple<>)
char* sub_140496700(char* tree, char* hint, char* const* key_tuple) {
    char* z = static_cast<char*>(sub_140af2030(0x90));
    const char* ks = key_tuple[0];
    F<char*>(z, 0x20) = z + 0x30;
    try {
        sub_1400883a0(z + 0x20, F<const char*>(const_cast<char*>(ks), 0), F<u64>(const_cast<char*>(ks), 8));
    } catch (...) {
        sub_140af1ff0(z, 0x90);
        throw;
    }
    u64 klen = F<u64>(z, 0x28);
    const char* kd = F<const char*>(z, 0x20);
    F<u64>(z, 0x50) = 0;
    F<u64>(z, 0x58) = 0;
    F<char*>(z, 0x58) = z + 0x48;
    F<u64>(z, 0x60) = 0;
    F<u64>(z, 0x68) = 0;
    F<char*>(z, 0x60) = z + 0x48;
    F<u64>(z, 0x70) = 0;
    F<u64>(z, 0x78) = 0;
    F<u64>(z, 0x40) = 0;
    F<u64>(z, 0x48) = 0;
    F<char*>(z, 0x70) = z + 0x80;
    F<u64>(z, 0x80) = 0;
    F<u64>(z, 0x88) = 0;
    PosPair pos;
    ::sub_140492f50(&pos, tree, hint, kd, klen);
    char* p = static_cast<char*>(pos.second);
    if (p != nullptr) {
        char* header = tree + 8;
        bool left = pos.first != nullptr || p == header || StrCmp(kd, klen, KeyData(p), KeyLen(p)) < 0;
        sub_140aecde0(left, z, p, header);
        ++F<u64>(tree, 0x28);
        return z;
    }
    char* r = static_cast<char*>(pos.first);
    if (kd != z + 0x30) sub_140af1ff0(const_cast<char*>(kd), F<u64>(z, 0x30) + 1);
    sub_140af1ff0(z, 0x90);
    return r;
}

}  // namespace gt::ui

GB_HOOK(0x140492e00, gt::ui::sub_140492e00)
GB_HOOK(0x140492f50, gt::ui::sub_140492f50)
GB_HOOK(0x140493220, gt::ui::sub_140493220)
GB_HOOK(0x1404932e0, gt::ui::sub_1404932e0)
GB_HOOK(0x1404933a0, gt::ui::sub_1404933a0)
GB_HOOK(0x140493460, gt::ui::sub_140493460)
GB_HOOK(0x1404934e0, gt::ui::sub_1404934e0)
GB_HOOK(0x140493560, gt::ui::sub_140493560)
GB_HOOK(0x140493710, gt::ui::sub_140493710)
GB_HOOK(0x140493770, gt::ui::sub_140493770)
GB_HOOK(0x1404937d0, gt::ui::sub_1404937d0)
GB_HOOK(0x140494980, gt::ui::sub_140494980)
GB_HOOK(0x140495190, gt::ui::sub_140495190)
GB_HOOK(0x140495290, gt::ui::sub_140495290)
GB_HOOK(0x1404953c0, gt::ui::sub_1404953c0)
GB_HOOK(0x140495770, gt::ui::sub_140495770)
GB_HOOK(0x1404958c0, gt::ui::sub_1404958c0)
GB_HOOK(0x140495a30, gt::ui::sub_140495a30)
GB_HOOK(0x140495d20, gt::ui::sub_140495d20)
GB_HOOK(0x140496700, gt::ui::sub_140496700)
