// Batch gt-0049 (index 48): gt-app functions 0x1400c5cd0..0x1400cbf9a,
// translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide (Hex-Rays drops most float arguments
// of these functions; the assembly is authoritative here).
//
// Almost all functions are std::function _M_invoke thunks of lambdas whose
// functor stores one pointer (the App/game-logic object, called `obj` here).
// GCC 13+ passes scalar arguments of the invoker by value, so the C++
// signatures below take (functor*, args...) exactly as the registers show.
//
//   0x1400c5cd0 .. 0x1400c5fb0  small invokers (forwarders, slider/zoom helpers)
//   0x1400c5fc0, 0x1400c6280, 0x1400c6a80  push 64-byte item effect records into
//                               the vector at obj+0x3c08 ("Can't create item effect...")
//   0x1400c6640                 GT_VERIFY_SEED_LAST_SPLICE getenv probe
//   0x1400c6750                 "Native item avatar cache" retirement (PASS/FAIL log)
//   0x1400c6f80                 "V2 WorldRenderer system" lookup chain
//   0x1400c72f0                 push of a 20-byte record into obj+0xb328
//   0x1400c75b0                 tankid_name / tankid_checkbox VariantDB update + save
//   0x1400c7740, 0x1400c7910    Variant pair -> vector<pair<u32,u32>> push_back
//   0x1400c7ae0, 0x1400c7be0    vector<std::string> push_back (copy)
//   0x1400c7ce0                 forwards an "OnInput"/"pos2d" call
//   0x1400c7da0 .. 0x1400cba20  (11 identical instantiations) erase of a node from
//                               a std::list<std::shared_ptr<T>> that is indexed by a
//                               std::map<Key, list::iterator>; they differ only in the
//                               _M_get_insert_unique_pos clone they call.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* what);                 // std exception ctor (const char*)
void sub_140ac61e0(void* self);                                   //   ... its destructor
void sub_140aa5ba0(void* self, const char* what);                 // std::logic_error ctor (const char*)
void sub_140aa5e20(void* self);                                   //   ... its destructor
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2440(void* str, const void* other);                 // string::_M_assign
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ae6750(void* node);                                   // _List_node_base::_M_unhook
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140001a90(void* ctrl);                                   // _Sp_counted_base::_M_release
char* getenv(const char* name) noexcept;                          // import thunk 0x1409e1638
int rand();                                                       // import thunk 0x1409e11d0

// game code
void* sub_140008d50();                                            // app singleton
std::uint64_t sub_140305160(const char* fmt, ...);                // log
std::uint64_t sub_1405c0d60(const char* fmt, ...);                // log/error message
void sub_14007b830(void* self, void* a2);
void sub_1403a6260(void* self, std::uint32_t flag);
void sub_14006d8d0(void* self, void* a2);
bool sub_1405d0660(void* self, void* path, std::uint32_t flag);
void sub_140153bf0(void* self, float value);
void* sub_1405faaa0(void* result, void* entity);                  // returns CL_Vec2f by hidden ptr
void sub_1405fab70(void* entity, const void* value);
void sub_1401ed840(void* self, float x, float y, void* a4);
void sub_140252400(void* vec, const void* elem);                  // vector<Effect64>::_M_realloc_append
void sub_14077bdc0(void* self, std::int32_t id, float a3, float a4, float a5, float a6, std::int32_t a7,
                   std::int32_t a8, void* a9, void* fn, void* a11);
void sub_140001e00(void* obj);                                    // destructor of the 0x60-byte local
void sub_1402f88d0(void* self, std::int32_t a2, std::uint32_t a3);
std::int32_t sub_140744440(void* self, std::int32_t a2);
void sub_1402d0690(void* self);
void sub_14009cc70(void* vec, const void* value);                 // vector<u32>::_M_realloc_append
void sub_14020bf30(void* self);
void sub_14009da80(void* node);                                   // _Rb_tree::_M_erase (string key)
void sub_1403638c0(void* self);
void sub_1402c4260();
void sub_14024b2a0(void* self);
void sub_140082e60(void* self);
std::int32_t sub_14073eba0(void* item, std::uint64_t a2);
void sub_1402f63c0(void* self, void* a2);
void sub_140235430(void* self, std::int32_t a2, float a3, float a4, std::int32_t a5, std::int32_t a6,
                   void* a7, void* a8);
void sub_1401c5b70(void* self, void* a2, void* a3);
std::int32_t sub_1407a9c20(void* self, std::int32_t a2, void* pos, float a4, std::int32_t a5, void* sys);
void sub_1407a7ee0(void* self, std::int32_t a2, std::uint32_t a3);
void sub_1401f9a00(void* self, void* a2, void* a3, std::uint32_t a4, std::int32_t a5, std::int32_t a6);
void sub_1401fad30(void* self, void* a2, void* a3, std::uint32_t a4, std::int32_t a5, std::int32_t a6);
void sub_1401fa840(void* self, void* a2, void* a3, std::uint32_t a4, std::int32_t a5, std::int32_t a6);
void* sub_1405cfad0(void* db, const void* name);                  // VariantDB::GetVar
void sub_140088ca0(void* sig, void* var);                         // signal call
void sub_140117010(void* self, const void* str);
void sub_14008a470(void* vec, const void* str);                   // vector<string>::_M_realloc_append
void sub_1405ec030(void* self, const void* name, void* a3, const void* param);

// _M_get_insert_unique_pos clones (one per map instantiation)
struct RbPair;
void sub_1400d15a0(RbPair* res, void* tree, const void* key);
void sub_1400d1700(RbPair* res, void* tree, const void* key);
void sub_1400d1860(RbPair* res, void* tree, const void* key);
void sub_1400d19c0(RbPair* res, void* tree, const void* key);
void sub_1400d1b20(RbPair* res, void* tree, const void* key);
void sub_1400d1de0(RbPair* res, void* tree, const void* key);
void sub_1400d1f40(RbPair* res, void* tree, const void* key);
void sub_1400d20a0(RbPair* res, void* tree, const void* key);
void sub_1400d2200(RbPair* res, void* tree, const void* key);
void sub_1400d2360(RbPair* res, void* tree, const void* key);
void sub_1400d24c0(RbPair* res, void* tree, const void* key);
void sub_1400d2780(RbPair* res, void* tree, const void* key);
}

struct RbPair {
    std::uint8_t* first;
    std::uint8_t* second;
};

namespace {

using u8p = std::uint8_t*;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

// A local SSO string with the original's inline destructor; the landing pad of the
// original calls the out-of-line _M_dispose (same effect).
struct LocalStr {
    Str s;
    LocalStr(const char* lit, std::uint64_t n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n + 1);
        s.len = n;
    }
    ~LocalStr() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// throw <exception type at 0x140d06aa0>(msg)
[[noreturn]] void ThrowRtError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::logic_error(msg)
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Inlined "current game time": singleton byte +0x1e4 selects +0x1cc or +0x1d4.
inline std::int32_t GameTime() {
    void* s = sub_140008d50();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::int32_t>(sub_140008d50(), 0x1cc);
    return F<std::int32_t>(sub_140008d50(), 0x1d4);
}

// std::map<int, T>::find inlined (lower_bound + key check). Nodes: left +0x10,
// right +0x18, key +0x20. Returns the header when absent.
inline u8p MapFindInt(u8p header, std::int32_t key) {
    u8p x = F<u8p>(header, 8);
    u8p y = header;
    while (x != nullptr) {
        if (key <= F<std::int32_t>(x, 0x20)) {
            y = x;
            x = F<u8p>(x, 0x10);
        } else {
            x = F<u8p>(x, 0x18);
        }
    }
    if (y == header || key < F<std::int32_t>(y, 0x20)) return header;
    return y;
}

// std::map<unsigned, T*>::find inlined (unsigned compare).
inline u8p MapFindU32(u8p header, std::uint32_t key) {
    u8p x = F<u8p>(header, 8);
    u8p y = header;
    while (x != nullptr) {
        if (F<std::uint32_t>(x, 0x20) >= key) {
            y = x;
            x = F<u8p>(x, 0x10);
        } else {
            x = F<u8p>(x, 0x18);
        }
    }
    if (y == header || key < F<std::uint32_t>(y, 0x20)) return header;
    return y;
}

// vector<Effect64> at obj+0x3c08: push_back(const Effect64&).
inline void PushEffect(u8p obj, const std::uint8_t* elem) {
    u8p end = F<u8p>(obj, 0x3c10);
    if (end == F<u8p>(obj, 0x3c18)) {
        sub_140252400(obj + 0x3c08, elem);
        return;
    }
    std::memcpy(end, elem, 64);
    F<u8p>(obj, 0x3c10) = end + 64;
}

// Effect64 common tail: +0x34 = {1.0f, 10.0f}, +0x3c = u16 0 (+0x3e..0x3f are left
// unwritten by the original as well).
inline void EffectTail(std::uint8_t* e) {
    F<std::uint64_t>(e, 0x34) = 0x412000003f800000ull;
    F<std::uint16_t>(e, 0x3c) = 0;
}

inline void SaveOptions(u8p obj) {
    if (!sub_1405d0660(obj + 0xd5a8, obj + 0xd608, 0))
        sub_1405c0d60(GB_GP(const char, 0x140bcf0d8));  // "Could not save local Options settings"
}

// Variant::GetUINT32() inlined: type 0 -> becomes uint32 (5) with value 0 + signal.
// Variant: +0 type, +0x10 value, +0x40 signal.
inline std::uint32_t VariantUint32(u8p var, std::uint32_t current_type) {
    if (current_type != 0) return F<std::uint32_t>(var, 0x10);
    F<std::int32_t>(var, 0) = 5;
    F<std::uint32_t>(var, 0x10) = 0;
    void* sig = F<void*>(var, 0x40);
    if (sig == nullptr) return 0;
    sub_140088ca0(F<void*>(sig, 8), var);
    return F<std::uint32_t>(var, 0x10);
}

// 0x1400c7740 / 0x1400c7910 body: vector<pair<u32,u32>> push_back from a Variant pair.
void PushVariantPair(u8p vec, u8p vars) {
    std::uint32_t a = VariantUint32(vars, F<std::uint32_t>(vars, 0));
    u8p v2 = vars + 0x48;
    std::uint32_t b = VariantUint32(v2, F<std::uint32_t>(v2, 0));
    u8p end = F<u8p>(vec, 8);
    u8p cap = F<u8p>(vec, 0x10);
    if (end != cap) {
        F<std::uint32_t>(end, 0) = a;
        F<std::uint32_t>(end, 4) = b;
        F<u8p>(vec, 8) = end + 8;
        return;
    }
    u8p old = F<u8p>(vec, 0);
    std::int64_t bytes = end - old;
    std::int64_t n = bytes >> 3;
    if (n == 0x0fffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140bcf234));  // "vector::_M_realloc_append"
    std::uint64_t len = static_cast<std::uint64_t>(n) + static_cast<std::uint64_t>(n != 0 ? n : 1);
    if (len > 0x0fffffffffffffffull) len = 0x0fffffffffffffffull;
    std::uint64_t alloc = len * 8;
    u8p nb = static_cast<u8p>(sub_140af2030(alloc));
    F<std::uint32_t>(nb + bytes, 0) = a;
    F<std::uint32_t>(nb + bytes, 4) = b;
    if (bytes != 0) {
        nb = static_cast<u8p>(std::memcpy(nb, old, static_cast<std::size_t>(bytes)));
        cap = F<u8p>(vec, 0x10);
    }
    u8p ne = nb + bytes + 8;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(cap - old));
    F<u8p>(vec, 8) = ne;
    F<u8p>(vec, 0) = nb;
    F<u8p>(vec, 0x10) = nb + alloc;
}

// 0x1400c7ae0 / 0x1400c7be0 body: vector<std::string> push_back(const std::string&).
void PushStringCopy(u8p vec, const Str* src) {
    Str* d = F<Str*>(vec, 8);
    if (reinterpret_cast<u8p>(d) == F<u8p>(vec, 0x10)) {
        sub_14008a470(vec, src);
        return;
    }
    std::uint64_t len = src->len;
    char* p = d->buf;
    d->p = p;
    const char* s = src->p;
    std::uint64_t n = len;
    if (len > 15) {
        p = sub_140ad2550(d, &n, 0);
        d->p = p;
        d->cap = n;
        if (n == 0) {
            *p = *s;
            d->len = n;
            F<u8p>(vec, 8) += 0x20;
            return;
        }
        if (n + 1 == 0) {
            d->len = ~0ull;
            F<u8p>(vec, 8) += 0x20;
            return;
        }
        std::memcpy(p, s, n + 1);
        d->len = n;
        F<u8p>(vec, 8) += 0x20;
        return;
    }
    if (len == 0) {
        *p = *s;
    } else {
        std::memcpy(p, s, len + 1);
    }
    d->len = n;
    F<u8p>(vec, 8) += 0x20;
}

// ---- std::list<shared_ptr<T>> + std::map<Key, list::iterator> ----------------
// Container: +0x00 list head (+0x10 size), +0x18 map (_Rb_tree: header +0x20,
// root +0x28, leftmost +0x30, rightmost +0x38, count +0x40).
// Key {int32 k0; int32 k1; int32 k2}; less(a,b) = a.k0<b.k0 || (a.k0==b.k0==1 && a.k2<b.k2).
// Map node (0x38): key +0x20, value (list iterator) +0x30. List node (0x20):
// next +0, prev +8, shared_ptr {ptr +0x10, ctrl +0x18}.
using GetInsertPos = void (*)(RbPair*, void*, const void*);

inline bool KeyLess(std::int32_t a0, std::int32_t a2, std::int32_t b0, std::int32_t b2) {
    if (a0 != b0) return a0 < b0;
    if (a0 != 1) return false;
    return a2 < b2;
}
inline bool NodeLessKey(u8p n, const std::int32_t* k) {
    return KeyLess(F<std::int32_t>(n, 0x20), F<std::int32_t>(n, 0x28), k[0], k[2]);
}
inline bool KeyLessNode(const std::int32_t* k, u8p n) {
    return KeyLess(k[0], k[2], F<std::int32_t>(n, 0x20), F<std::int32_t>(n, 0x28));
}

inline u8p LowerBound(u8p self, const std::int32_t* k) {
    u8p header = self + 0x20;
    u8p y = header;
    for (u8p x = F<u8p>(self, 0x28); x != nullptr;) {
        if (NodeLessKey(x, k)) {
            x = F<u8p>(x, 0x18);
        } else {
            y = x;
            x = F<u8p>(x, 0x10);
        }
    }
    return y;
}

inline u8p UpperBound(u8p self, const std::int32_t* k) {
    u8p header = self + 0x20;
    u8p y = header;
    for (u8p x = F<u8p>(self, 0x28); x != nullptr;) {
        if (KeyLessNode(k, x)) {
            y = x;
            x = F<u8p>(x, 0x10);
        } else {
            x = F<u8p>(x, 0x18);
        }
    }
    return y;
}

// _M_get_insert_hint_unique_pos
RbPair HintPos(u8p self, u8p pos, const std::int32_t* k, GetInsertPos gip) {
    u8p header = self + 0x20;
    RbPair r;
    if (pos == header) {
        u8p rm = F<u8p>(self, 0x38);
        if (F<std::uint64_t>(self, 0x40) != 0 && NodeLessKey(rm, k)) return RbPair{nullptr, rm};
        gip(&r, self + 0x18, k);
        return r;
    }
    if (KeyLessNode(k, pos)) {
        u8p lm = F<u8p>(self, 0x30);
        if (pos == lm) return RbPair{lm, lm};
        u8p before = static_cast<u8p>(sub_140aec1b0(pos));
        if (NodeLessKey(before, k)) {
            if (F<u8p>(before, 0x18) == nullptr) return RbPair{nullptr, before};
            return RbPair{pos, pos};
        }
        gip(&r, self + 0x18, k);
        return r;
    }
    if (NodeLessKey(pos, k)) {
        u8p rm = F<u8p>(self, 0x38);
        if (pos == rm) return RbPair{nullptr, rm};
        u8p after = static_cast<u8p>(sub_140aec260(pos));
        if (KeyLessNode(k, after)) {
            if (F<u8p>(pos, 0x18) == nullptr) return RbPair{nullptr, pos};
            return RbPair{after, after};
        }
        gip(&r, self + 0x18, k);
        return r;
    }
    return RbPair{pos, nullptr};
}

// _M_emplace_hint_unique(pos, piecewise_construct, tuple<const Key&>, tuple<>)
u8p EmplaceHint(u8p self, u8p pos, const std::int32_t* key, GetInsertPos gip) {
    u8p header = self + 0x20;
    u8p z = static_cast<u8p>(sub_140af2030(0x38));
    F<std::uint64_t>(z, 0x30) = 0;
    F<std::uint64_t>(z, 0x20) = *reinterpret_cast<const std::uint64_t*>(key);
    F<std::int32_t>(z, 0x28) = key[2];
    const std::int32_t* zk = reinterpret_cast<const std::int32_t*>(z + 0x20);
    RbPair r = HintPos(self, pos, zk, gip);
    if (r.second != nullptr) {
        bool left = r.first != nullptr || r.second == header || KeyLessNode(zk, r.second);
        sub_140aecde0(left, z, r.second, header);
        F<std::uint64_t>(self, 0x40) += 1;
        return z;
    }
    sub_140af1ff0(z, 0x38);
    return r.first;
}

u8p ListEraseIndexed(u8p self, const std::int32_t* key, u8p* itp, GetInsertPos gip) {
    u8p header = self + 0x20;
    u8p lb = LowerBound(self, key);
    u8p it = *itp;
    if (it == F<u8p>(lb, 0x30)) {
        u8p next = F<u8p>(it, 0);
        u8p ub = UpperBound(self, key);
        u8p ubval = (ub == header) ? self : F<u8p>(ub, 0x30);
        if (ubval == next) {
            void* n = sub_140aec890(lb, header);
            sub_140af1ff0(n, 0x38);
            it = *itp;
            F<std::uint64_t>(self, 0x40) -= 1;
        } else {
            u8p pos = LowerBound(self, key);
            if (pos == header || KeyLessNode(key, pos)) pos = EmplaceHint(self, pos, key, gip);
            F<u8p>(pos, 0x30) = next;
            it = *itp;
        }
    }
    u8p ret = F<u8p>(it, 0);
    F<std::uint64_t>(self, 0x10) -= 1;
    sub_140ae6750(it);
    void* ctrl = F<void*>(it, 0x18);
    if (ctrl != nullptr) sub_140001a90(ctrl);
    sub_140af1ff0(it, 0x20);
    return ret;
}

}  // namespace

namespace gt::avatar {

// 0x1400c5cd0: forwards to 0x14007b830 (rdx passed through unchanged).
void Invoke_1400c5cd0(void** functor, void* a2) {
    sub_14007b830(*functor, a2);
}

// 0x1400c5ce0: argument "GemTouch" -> 0x1403a6260(obj, 0), otherwise 0x14007b830.
void Invoke_1400c5ce0(void** functor, const Str* name) {
    void* obj = *functor;
    if (name->len == 8 && *reinterpret_cast<const std::uint64_t*>(name->p) == 0x6863756f546d6547ull) {
        sub_1403a6260(obj, 0);
        return;
    }
    sub_14007b830(obj, const_cast<Str*>(name));
}

// 0x1400c5d10
void Invoke_1400c5d10(void** functor, float value) {
    u8p obj = static_cast<u8p>(*functor);
    void* ent = F<void*>(obj, 0xe690);
    F<float>(obj, 0x10ea8) = value;
    if (ent == nullptr || F<std::uint8_t>(obj, 0xe6a0) != 0) return;
    float y = 0.0f;
    if (F<std::uint64_t>(obj, 0xe640) != 0) {
        float v[2];
        sub_1405faaa0(v, ent);
        y = v[1];
    }
    float m = (value > y) ? value : y;  // maxss value, y
    sub_140153bf0(obj + 0xdc00, m);
}

// 0x1400c5d90
void Invoke_1400c5d90(void** functor, float value) {
    u8p obj = static_cast<u8p>(*functor);
    if (F<std::uint64_t>(obj, 0xe640) != 0) {
        void* ent = F<void*>(obj, 0xe690);
        if (ent != nullptr) {
            float v[2];
            sub_1405faaa0(v, ent);
            if (v[1] > value) sub_140153bf0(obj + 0xdc00, value);
            return;
        }
    }
    if (0.0f > value) sub_140153bf0(obj + 0xdc00, value);
}

// 0x1400c5e00
void Invoke_1400c5e00(void** functor, float value) {
    u8p obj = static_cast<u8p>(*functor);
    void* ent = F<void*>(obj, 0xe690);
    if (ent == nullptr) return;
    float g = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float y = 0.0f;
    if (F<std::uint64_t>(obj, 0xe640) != 0) {
        float v[2];
        sub_1405faaa0(v, ent);
        y = v[1];
    }
    float s = value + y;
    float lim = g * GB_G(float, 0x140bd02e8);  // 0.6f
    float t = !(s < 0.0f) ? s : 0.0f;          // cmpnltss + andps
    float r = (lim < t) ? lim : t;             // minss lim, t
    sub_140153bf0(obj + 0xdc00, r);
}

// 0x1400c5ec0
void Invoke_1400c5ec0(void** functor, void* a2) {
    sub_14006d8d0(*functor, a2);
}

// 0x1400c5ed0: save options, report failure.
void Invoke_1400c5ed0(void** functor) {
    SaveOptions(static_cast<u8p>(*functor));
}

// 0x1400c5f10
void Invoke_1400c5f10(void** functor, float value) {
    u8p obj = static_cast<u8p>(*functor);
    if (F<std::uint64_t>(obj, 0xc298) == 0 || F<std::uint8_t>(obj, 0xc360) != 0) return;
    float h = F<float>(obj, 0xc358);
    void* ent = F<void*>(obj, 0xc2a8);
    float v = (h + h) + value;
    float y = 0.0f;
    if (ent != nullptr) {
        float r[2];
        sub_1405faaa0(r, ent);
        y = r[1];
    }
    if (v > y) {
        struct {
            std::int32_t type;
            float f;
        } val{0, v};
        sub_1405fab70(F<void*>(obj, 0xc2a8), &val);
    }
}

// 0x1400c5fb0
void Invoke_1400c5fb0(void** functor, float x, float y, void* a4) {
    sub_1401ed840(static_cast<u8p>(*functor) + 0x2220, x, y, a4);
}

// 0x1400c5fc0: trade item effect between two players.
// arg: {u32 item, u32 ?, i32 player_a, i32 player_b}
void Invoke_1400c5fc0(void** functor, const std::uint8_t* arg) {
    u8p obj = static_cast<u8p>(*functor);
    u8p header = obj + 0xed78;
    u8p a = MapFindInt(header, F<std::int32_t>(arg, 8));
    u8p b = MapFindInt(header, F<std::int32_t>(arg, 0xc));
    if (b == header || a == header) {
        sub_140305160(GB_GP(const char, 0x140bcf100));  // "Can't create item effect, invalid player IDs"
        return;
    }
    std::uint64_t idx = F<std::uint32_t>(arg, 0);
    std::int64_t bytes = F<u8p>(obj, 0xeb90) - F<u8p>(obj, 0xeb88);
    if (idx >= static_cast<std::uint64_t>(bytes >> 3) * 0xaf8af8af8af8af8bull)
        ThrowRtError(GB_GP(const char, 0x140bcf130));  // "trade effect references unavailable original item metadata"
    alignas(16) std::uint8_t e[64];
    F<std::int32_t>(e, 0x10) = GameTime() + 2500;
    F<std::int32_t>(e, 0x08) = 1;
    F<std::uint64_t>(e, 0x00) = F<std::uint64_t>(arg, 0);
    F<std::int32_t>(e, 0x0c) = F<std::int32_t>(arg, 0xc);
    F<float>(e, 0x14) = F<float>(b, 0x58) * 0.5f + F<float>(b, 0x50);
    F<float>(e, 0x18) = F<float>(b, 0x5c) * 0.5f + F<float>(b, 0x54);
    F<float>(e, 0x1c) = F<float>(a, 0x58) * 0.5f + F<float>(a, 0x50);
    F<float>(e, 0x20) = 0.5f * F<float>(a, 0x5c) + F<float>(a, 0x54);
    std::memcpy(e + 0x24, GB_GP(const std::uint8_t, 0x140bd0280), 16);
    EffectTail(e);
    PushEffect(obj, e);
}

// 0x1400c6280: effect packet dispatch (type 0 / 1 / other).
void Invoke_1400c6280(void** functor, const std::uint8_t* arg) {
    u8p obj = static_cast<u8p>(*functor);
    std::int32_t type = F<std::int32_t>(arg, 0);
    if (type == 1) {
        u8p header = obj + 0xed78;
        u8p n = MapFindInt(header, F<std::int32_t>(arg, 0xc));
        if (n == header) return;
        sub_1401ed840(obj + 0x2220, F<float>(n, 0x50), F<float>(n, 0x54), const_cast<std::uint8_t*>(arg) + 0x20);
        return;
    }
    if (type == 0) {
        using Manager = std::uint64_t (*)(void*, void*, std::int32_t);
        struct StdFunction {
            void* data[2];
            Manager manager;
            void* invoker;
        };
        struct FnGuard {
            StdFunction* f;
            ~FnGuard() {
                if (f->manager != nullptr) f->manager(f, f, 3);
            }
        };
        struct ObjGuard {
            void* o;
            ~ObjGuard() { sub_140001e00(o); }
        };
        StdFunction fn;
        fn.data[0] = obj + 0x2220;
        fn.data[1] = nullptr;
        fn.manager = GB_G(Manager, 0x140bd0300);  // 0x14024c340
        fn.invoker = GB_GP(void, 0x14024f500);
        FnGuard fg{&fn};
        alignas(16) std::uint8_t local[0x60];
        std::memset(local, 0, sizeof(local));
        ObjGuard og{local};
        sub_14077bdc0(obj + 0x4058, F<std::int32_t>(arg, 4), F<float>(arg, 0x10), F<float>(arg, 0x14),
                      F<float>(arg, 0x18), F<float>(arg, 0x1c), 0, 0, local, &fn, nullptr);
        return;
    }
    u8p header = obj + 0xed78;
    u8p n = MapFindInt(header, F<std::int32_t>(arg, 0xc));
    if (n == header) return;
    alignas(16) std::uint8_t e[64];
    F<std::int32_t>(e, 0x10) = GameTime() + 2500;
    F<float>(e, 0x14) = F<float>(n, 0x58) * 0.5f + F<float>(n, 0x50);
    F<float>(e, 0x18) = 0.5f * F<float>(n, 0x5c) + F<float>(n, 0x54);
    F<float>(e, 0x1c) = F<float>(arg, 0x10);
    F<float>(e, 0x20) = F<float>(arg, 0x14);
    F<std::int32_t>(e, 0x08) = 1;
    F<std::int32_t>(e, 0x0c) = F<std::int32_t>(arg, 0xc);
    F<std::uint32_t>(e, 0x00) = F<std::uint32_t>(arg, 8);
    F<std::uint32_t>(e, 0x04) = F<std::uint32_t>(arg, 4);
    std::memcpy(e + 0x24, GB_GP(const std::uint8_t, 0x140bd0280), 16);
    EffectTail(e);
    PushEffect(obj, e);
}

// 0x1400c6620
void Invoke_1400c6620(void** functor, std::int32_t a2, bool a3) {
    sub_1402f88d0(static_cast<u8p>(*functor) + 0xc778, a2, static_cast<std::uint8_t>(a3));
}

// 0x1400c6640
void Invoke_1400c6640(void** functor) {
    char* env = getenv(GB_GP(const char, 0x140bcf16b));  // "GT_VERIFY_SEED_LAST_SPLICE"
    u8p obj = static_cast<u8p>(*functor);
    u8p target = obj + 0xc038;
    if (env == nullptr || F<std::int32_t>(obj, 0xebe8) != 3 || sub_140744440(obj + 0xeba8, 3) != 0) {
        sub_1402d0690(target);
        return;
    }
    sub_1402d0690(target);
    u8p o = static_cast<u8p>(*functor);
    std::uint32_t tmp = F<std::uint8_t>(o, 0xcc06);
    std::uint32_t* end = F<std::uint32_t*>(o, 0xc08);
    std::uint32_t* cap = F<std::uint32_t*>(o, 0xc10);
    if (end == cap) {
        sub_14009cc70(o + 0xc00, &tmp);
        o = static_cast<u8p>(*functor);
        end = F<std::uint32_t*>(o, 0xc08);
        cap = F<std::uint32_t*>(o, 0xc10);
    } else {
        *end = tmp;
        end += 1;
        F<std::uint32_t*>(o, 0xc08) = end;
    }
    tmp = F<std::uint32_t>(o, 0xebe8);
    if (end == cap) {
        sub_14009cc70(o + 0xc00, &tmp);
    } else {
        *end = tmp;
        F<std::uint32_t*>(o, 0xc08) = end + 1;
    }
}

// 0x1400c6750: retire the native item avatar cache.
void Invoke_1400c6750(void** functor) {
    u8p obj = static_cast<u8p>(*functor);
    sub_14020bf30(obj + 0x2220);
    for (u8p x = F<u8p>(obj, 0x3ce0); x != nullptr;) {
        u8p node = x;
        sub_14009da80(F<void*>(x, 0x18));
        char* s = F<char*>(node, 0x20);
        x = F<u8p>(x, 0x10);
        if (s != reinterpret_cast<char*>(node + 0x30)) sub_140af1ff0(s, F<std::uint64_t>(node, 0x30) + 1);
        sub_140af1ff0(node, 0x48);
    }
    void* p3b20 = F<void*>(obj, 0x3b20);
    F<u8p>(obj, 0x3ce0) = nullptr;
    F<u8p>(obj, 0x3ce8) = obj + 0x3cd8;
    F<u8p>(obj, 0x3cf0) = obj + 0x3cd8;
    F<std::uint64_t>(obj, 0x3cf8) = 0;
    if (p3b20 != nullptr) sub_1403638c0(p3b20);
    if (F<std::uint8_t>(obj, 0x3b58) == 0) return;

    const char* fmt = GB_GP(const char, 0x140bcf190);
    bool fail = false;
    void* holder = F<void*>(obj, 0x3b38);
    if (holder != nullptr && F<std::int32_t>(holder, 8) != 0) {
        fail = true;
    } else {
        u8p end = F<u8p>(obj, 0x3b48);
        u8p it = F<u8p>(obj, 0x3b40);
        for (; it != end; it += 16) {
            void* c = F<void*>(it, 8);
            if (c != nullptr && F<std::int32_t>(c, 8) != 0) break;
        }
        fail = it != end;
    }
    if (fail) {
        std::int64_t cnt = (F<u8p>(obj, 0x3b48) - F<u8p>(obj, 0x3b40)) >> 4;
        sub_140305160(fmt, cnt, GB_GP(const char, 0x140bcf186));  // "FAIL"
        ThrowLogicError(GB_GP(const char, 0x140bcf1e0));        // "Native item avatar cache retirement failed"
    }
    std::int64_t cnt = (F<u8p>(obj, 0x3b48) - F<u8p>(obj, 0x3b40)) >> 4;
    sub_140305160(fmt, cnt, GB_GP(const char, 0x140bcf20b));  // "PASS"
    u8p b = F<u8p>(obj, 0x3b40);
    u8p e = F<u8p>(obj, 0x3b48);
    F<std::uint8_t>(obj, 0x3b58) = 0;
    if (b != e) {
        for (u8p x = b; x != e; x += 16) {
            void* c = F<void*>(x, 8);
            if (c != nullptr && __atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
                GB_VCALL(void(void*), c, 0x18)(c);
        }
        F<u8p>(obj, 0x3b48) = b;
    }
    if (F<void*>(obj, 0x3b28) == nullptr) return;
    sub_1402c4260();
    void* p = F<void*>(obj, 0x3b20);
    F<void*>(obj, 0x3b20) = nullptr;
    if (p != nullptr) {
        sub_14024b2a0(p);
        sub_140af1ff0(p, 0x4f0);
    }
    u8p q = F<u8p>(obj, 0x3b28);
    F<void*>(obj, 0x3b28) = nullptr;
    if (q != nullptr) {
        sub_140082e60(q + 8);
        sub_140af1ff0(q, 0x28);
    }
}

// 0x1400c6a80: spawn an item effect for player `player` from a dropped item.
// arg: {u16 item, f32 x (+4), f32 y (+8), u8 +0xc}
void Invoke_1400c6a80(void** functor, const std::uint8_t* arg, std::int32_t player) {
    u8p obj = static_cast<u8p>(*functor);
    std::uint64_t idx = F<std::uint16_t>(arg, 0);
    u8p items = F<u8p>(obj, 0xeb88);
    std::int64_t bytes = F<u8p>(obj, 0xeb90) - items;
    if (idx >= static_cast<std::uint64_t>(bytes >> 3) * 0xaf8af8af8af8af8bull) return;
    u8p header = obj + 0xed78;
    if (MapFindInt(header, player) == header) return;

    float v0 = F<float>(obj, 0xc8c0);
    float v1 = F<float>(obj, 0xc8c4);
    std::int32_t local_id = F<std::int32_t>(obj, 0xedb8);
    std::int32_t kind = sub_14073eba0(items + idx * 0x118, 4);
    if (kind != 4) {
        v0 = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * 0.5f;
        v1 = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    }
    float lo, hi, j0, j1;
    if (player == local_id) {
        std::int32_t r1 = rand();
        std::int32_t r2 = rand();
        hi = 25.0f;
        lo = 17.0f;
        j0 = (static_cast<float>(r2) / 32767.0f) * 6.0f + -3.0f;
        j1 = (static_cast<float>(r1) / 32767.0f) * 6.0f + -3.0f;
    } else {
        std::int32_t r1 = rand();
        std::int32_t r2 = rand();
        hi = 5.0f;
        lo = 3.0f;
        j0 = (static_cast<float>(r2) / 32767.0f) * -0.1f + -0.1f;
        j1 = (static_cast<float>(r1) / 32767.0f) * -0.1f + -0.1f;
    }
    std::int32_t r3 = rand();
    float speed = (static_cast<float>(r3) / 32767.0f) * (hi - lo) + lo;
    std::int32_t t = GameTime() + 2500;
    float p0 = F<float>(arg, 4);
    float p1 = F<float>(arg, 8);
    std::uint32_t item = F<std::uint16_t>(arg, 0);
    std::uint32_t b12 = F<std::uint8_t>(arg, 0xc);

    alignas(16) std::uint8_t e[64];
    float d0, d1, scale;
    if (player != local_id) {
        F<std::uint32_t>(e, 0x00) = item;
        F<std::int32_t>(e, 0x14) = 0;
        F<std::uint32_t>(e, 0x04) = b12;
        F<std::int32_t>(e, 0x08) = 1;
        F<std::int32_t>(e, 0x0c) = player;
        F<std::int32_t>(e, 0x10) = t;
        F<float>(e, 0x24) = 1.0f;
        F<float>(e, 0x1c) = p0;
        F<float>(e, 0x20) = p1;
        scale = (kind == 19) ? 1.0f : 0.5f;
        F<float>(e, 0x18) = 0.0f;
        d0 = 0.0f - p0;
        d1 = 0.0f - p1;
    } else {
        float o0 = F<float>(obj, 0x3cc0);
        float o1 = F<float>(obj, 0x3cc4);
        float s = F<float>(obj, 0x3ca0);
        float q0 = static_cast<float>(_mm_cvtt_ss2si(_mm_set_ss((p0 - o0) * s)));
        float q1 = static_cast<float>(_mm_cvtt_ss2si(_mm_set_ss((p1 - o1) * s)));
        F<float>(e, 0x24) = 1.0f;
        F<std::uint32_t>(e, 0x00) = item;
        F<std::uint32_t>(e, 0x04) = b12;
        F<std::int32_t>(e, 0x08) = 0;
        F<std::int32_t>(e, 0x0c) = player;
        F<std::int32_t>(e, 0x10) = t;
        F<float>(e, 0x14) = v0;
        F<float>(e, 0x1c) = q0;
        F<float>(e, 0x20) = q1;
        scale = (kind == 19) ? s : s * 0.5f;
        F<float>(e, 0x18) = v1;
        d0 = v0 - q0;
        d1 = v1 - q1;
    }
    F<float>(e, 0x30) = scale;
    float len = __builtin_sqrtf(d0 * d0 + d1 * d1);
    float n0 = d0, n1 = d1;
    if (!(len == 0.0f)) {
        n0 = d0 / len;
        n1 = d1 / len;
    }
    F<float>(e, 0x28) = -((j0 + n0) * speed);
    F<float>(e, 0x2c) = -((j1 + n1) * speed);
    EffectTail(e);
    PushEffect(obj, e);
}

// 0x1400c6f20
void Invoke_1400c6f20(void** functor, void* a2) {
    sub_1402f63c0(static_cast<u8p>(*functor) + 0xc778, a2);
}

// 0x1400c6f30
void Invoke_1400c6f30(void** functor, std::int32_t a2, float a3, float a4, std::int32_t a5, std::int32_t a6) {
    u8p obj = static_cast<u8p>(*functor);
    sub_140235430(obj + 0x2220, a2, a3, a4, a5, a6, obj + 0xec30, obj + 0xeb80);
}

// 0x1400c6f80: V2 WorldRenderer system lookup chain.
void Invoke_1400c6f80(void** functor, std::int32_t a2, float x, float y, std::uint32_t a5, float a6) {
    if (a2 > 41) return;
    u8p obj = static_cast<u8p>(*functor);
    if (F<std::uint8_t>(obj, 0xedbc) == 0) return;
    float pos[2] = {x, y};
    sub_1401c5b70(obj + 0x2220, obj + 0xec30, obj + 0xeb80);
    u8p sys = F<u8p>(obj, 0x3b60);
    using IdFn = std::uint32_t (*)(void*);
    // std::function<unsigned()> at sys+0x280 (manager +0x290, invoker +0x298)
    if (F<void*>(sys, 0x290) == nullptr) sub_140b99cb0();
    std::uint32_t id = F<IdFn>(sys, 0x298)(sys + 0x280);
    if (id == 0) return;
    u8p hdr = sys + 0x2a8;
    u8p n = MapFindU32(hdr, id);
    if (n == hdr || F<void*>(n, 0x28) == nullptr) ThrowRtError(GB_GP(const char, 0x140bcf210));
    std::int32_t flag = !(a6 == 0.0f) ? 1 : 0;
    std::int32_t r = sub_1407a9c20(F<void*>(n, 0x28), a2, pos, 0.0f, flag, sys);
    if (F<void*>(sys, 0x290) == nullptr) sub_140b99cb0();
    std::uint32_t id2 = F<IdFn>(sys, 0x298)(sys + 0x280);
    u8p n2 = MapFindU32(hdr, id2);
    if (n2 == hdr || F<void*>(n2, 0x28) == nullptr) ThrowRtError(GB_GP(const char, 0x140bcf210));  // "V2 WorldRenderer system unavailable"
    u8p hdr3 = sys + 0x338;
    if (F<void*>(sys, 0x340) == nullptr) return;
    std::uint32_t key = static_cast<std::uint32_t>(r) * 0x15cu + F<std::uint32_t>(F<void*>(n2, 0x28), 0x48);
    u8p n3 = MapFindU32(hdr3, key);
    if (n3 == hdr3 || F<void*>(n3, 0x28) == nullptr) return;
    sub_1407a7ee0(F<void*>(n3, 0x28), 20, a5);
}

// 0x1400c72f0: append {u64, f32, i32 d, i32 d + time} to the vector at obj+0xb328.
void Invoke_1400c72f0(void** functor, const std::uint8_t* arg) {
    u8p obj = static_cast<u8p>(*functor);
    std::int32_t t = GameTime();
    std::int32_t d = F<std::int32_t>(arg, 0xc);
    std::uint64_t a = F<std::uint64_t>(arg, 0);
    float f = F<float>(arg, 8);
    u8p end = F<u8p>(obj, 0xb330);
    u8p cap = F<u8p>(obj, 0xb338);
    std::int32_t dt = d + t;
    if (end != cap) {
        F<std::uint64_t>(end, 0) = a;
        F<float>(end, 8) = f;
        F<std::int32_t>(end, 0xc) = d;
        F<std::int32_t>(end, 0x10) = dt;
        F<u8p>(obj, 0xb330) = end + 0x14;
    } else {
        u8p old = F<u8p>(obj, 0xb328);
        std::int64_t bytes = end - old;
        std::uint64_t n = static_cast<std::uint64_t>(bytes >> 2) * 0xcccccccccccccccdull;
        if (n == 0x666666666666666ull) sub_140b99a30(GB_GP(const char, 0x140bcf234));  // "vector::_M_realloc_append"
        std::uint64_t len = n + (n != 0 ? n : 1);
        if (len > 0x666666666666666ull) len = 0x666666666666666ull;
        std::uint64_t alloc = len * 20;
        u8p nb = static_cast<u8p>(sub_140af2030(alloc));
        F<std::int32_t>(nb + bytes, 0xc) = d;
        F<std::uint64_t>(nb + bytes, 0) = a;
        F<std::int32_t>(nb + bytes, 0x10) = dt;
        F<float>(nb + bytes, 8) = f;
        u8p ne;
        if (end == old) {
            ne = nb + 0x14;
        } else {
            u8p s = old;
            u8p dd = nb;
            do {
                std::uint8_t tmp[16];
                std::memcpy(tmp, s, 16);
                std::uint32_t last = F<std::uint32_t>(s, 0x10);
                s += 0x14;
                dd += 0x14;
                std::memcpy(dd - 0x14, tmp, 16);
                F<std::uint32_t>(dd - 4, 0) = last;
            } while (end != s);
            std::uint64_t cnt = ((static_cast<std::uint64_t>((end - 0x14) - old) >> 2) * 0x0ccccccccccccccdull) &
                                0x3fffffffffffffffull;
            ne = nb + (cnt * 5 + 5) * 4 + 0x14;
        }
        if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(cap - old));
        F<u8p>(obj, 0xb328) = nb;
        F<u8p>(obj, 0xb330) = ne;
        F<u8p>(obj, 0xb338) = nb + alloc;
    }
    F<std::int32_t>(obj, 0xb340) += 1;
}

// 0x1400c7510
void Invoke_1400c7510(void** functor, std::uint32_t a2, std::int32_t a3, std::int32_t a4, bool a5) {
    u8p obj = static_cast<u8p>(*functor);
    if (a5)
        sub_1401f9a00(obj + 0x2220, obj + 0xec30, obj + 0xeb80, a2, a3, a4);
    else
        sub_1401fad30(obj + 0x2220, obj + 0xec30, obj + 0xeb80, a2, a3, a4);
}

// 0x1400c7570
void Invoke_1400c7570(void** functor, std::uint32_t a2, std::int32_t a3, std::int32_t a4) {
    u8p obj = static_cast<u8p>(*functor);
    sub_1401fa840(obj + 0x2220, obj + 0xec30, obj + 0xeb80, a2, a3, a4);
}

// 0x1400c75b0: store tank id name + checkbox in the VariantDB, then save options.
void Invoke_1400c75b0(void** functor, const Str* name, const Str* pass) {
    u8p obj = static_cast<u8p>(*functor);
    {
        LocalStr key("tankid_name", 11);
        u8p var = static_cast<u8p>(sub_1405cfad0(F<void*>(obj, 0xdb20), &key.s));
        F<std::int32_t>(var, 0) = 2;
        sub_140ad2440(var + 0x20, name);
        void* sig = F<void*>(var, 0x40);
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
    }
    {
        LocalStr key("tankid_checkbox", 15);
        u8p var = static_cast<u8p>(sub_1405cfad0(F<void*>(obj, 0xdb20), &key.s));
        void* sig = F<void*>(var, 0x40);
        F<std::int32_t>(var, 0) = 5;
        F<std::uint32_t>(var, 0x10) = 1;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
    }
    sub_140ad2440(obj + 0xdba8, pass);
    sub_140117010(F<void*>(obj, 0xdb20), pass);
    SaveOptions(static_cast<u8p>(*functor));
}

// 0x1400c7740
void Invoke_1400c7740(void** functor, std::uint8_t* vars) {
    PushVariantPair(static_cast<u8p>(*functor), vars);
}

// 0x1400c7910 (identical instantiation)
void Invoke_1400c7910(void** functor, std::uint8_t* vars) {
    PushVariantPair(static_cast<u8p>(*functor), vars);
}

// 0x1400c7ae0: push into the global vector<std::string> (refptr 0x140d09510).
void Invoke_1400c7ae0(void* functor, const Str* s) {
    (void)functor;
    PushStringCopy(GB_G(u8p, 0x140d09510), s);
}

// 0x1400c7be0: push into the captured vector<std::string>.
void Invoke_1400c7be0(void** functor, const Str* s) {
    PushStringCopy(static_cast<u8p>(*functor), s);
}

// 0x1400c7ce0
void Invoke_1400c7ce0(void** functor, void* a2) {
    void* obj = *functor;
    LocalStr param("pos2d", 5);
    LocalStr name("OnInput", 7);
    sub_1405ec030(obj, &name.s, a2, &param.s);
}

#define GB_LIST_ERASE(VA, GIP)                                                                  \
    std::uint8_t* ListErase_##VA(std::uint8_t* self, const std::int32_t* key, std::uint8_t** it) { \
        return ListEraseIndexed(self, key, it, &GIP);                                           \
    }

GB_LIST_ERASE(1400c7da0, sub_1400d15a0)
GB_LIST_ERASE(1400c8320, sub_1400d1700)
GB_LIST_ERASE(1400c88a0, sub_1400d1860)
GB_LIST_ERASE(1400c8e20, sub_1400d19c0)
GB_LIST_ERASE(1400c93a0, sub_1400d1b20)
GB_LIST_ERASE(1400c9920, sub_1400d1de0)
GB_LIST_ERASE(1400c9ea0, sub_1400d1f40)
GB_LIST_ERASE(1400ca420, sub_1400d20a0)
GB_LIST_ERASE(1400ca9a0, sub_1400d2200)
GB_LIST_ERASE(1400caf20, sub_1400d2360)
GB_LIST_ERASE(1400cb4a0, sub_1400d24c0)
GB_LIST_ERASE(1400cba20, sub_1400d2780)

#undef GB_LIST_ERASE

}  // namespace gt::avatar

GB_HOOK(0x1400c5cd0, gt::avatar::Invoke_1400c5cd0)
GB_HOOK(0x1400c5ce0, gt::avatar::Invoke_1400c5ce0)
GB_HOOK(0x1400c5d10, gt::avatar::Invoke_1400c5d10)
GB_HOOK(0x1400c5d90, gt::avatar::Invoke_1400c5d90)
GB_HOOK(0x1400c5e00, gt::avatar::Invoke_1400c5e00)
GB_HOOK(0x1400c5ec0, gt::avatar::Invoke_1400c5ec0)
GB_HOOK(0x1400c5ed0, gt::avatar::Invoke_1400c5ed0)
GB_HOOK(0x1400c5f10, gt::avatar::Invoke_1400c5f10)
GB_HOOK(0x1400c5fb0, gt::avatar::Invoke_1400c5fb0)
GB_HOOK(0x1400c5fc0, gt::avatar::Invoke_1400c5fc0)
GB_HOOK(0x1400c6280, gt::avatar::Invoke_1400c6280)
GB_HOOK(0x1400c6620, gt::avatar::Invoke_1400c6620)
GB_HOOK(0x1400c6640, gt::avatar::Invoke_1400c6640)
GB_HOOK(0x1400c6750, gt::avatar::Invoke_1400c6750)
GB_HOOK(0x1400c6a80, gt::avatar::Invoke_1400c6a80)
GB_HOOK(0x1400c6f20, gt::avatar::Invoke_1400c6f20)
GB_HOOK(0x1400c6f30, gt::avatar::Invoke_1400c6f30)
GB_HOOK(0x1400c6f80, gt::avatar::Invoke_1400c6f80)
GB_HOOK(0x1400c72f0, gt::avatar::Invoke_1400c72f0)
GB_HOOK(0x1400c7510, gt::avatar::Invoke_1400c7510)
GB_HOOK(0x1400c7570, gt::avatar::Invoke_1400c7570)
GB_HOOK(0x1400c75b0, gt::avatar::Invoke_1400c75b0)
GB_HOOK(0x1400c7740, gt::avatar::Invoke_1400c7740)
GB_HOOK(0x1400c7910, gt::avatar::Invoke_1400c7910)
GB_HOOK(0x1400c7ae0, gt::avatar::Invoke_1400c7ae0)
GB_HOOK(0x1400c7be0, gt::avatar::Invoke_1400c7be0)
GB_HOOK(0x1400c7ce0, gt::avatar::Invoke_1400c7ce0)
GB_HOOK(0x1400c7da0, gt::avatar::ListErase_1400c7da0)
GB_HOOK(0x1400c8320, gt::avatar::ListErase_1400c8320)
GB_HOOK(0x1400c88a0, gt::avatar::ListErase_1400c88a0)
GB_HOOK(0x1400c8e20, gt::avatar::ListErase_1400c8e20)
GB_HOOK(0x1400c93a0, gt::avatar::ListErase_1400c93a0)
GB_HOOK(0x1400c9920, gt::avatar::ListErase_1400c9920)
GB_HOOK(0x1400c9ea0, gt::avatar::ListErase_1400c9ea0)
GB_HOOK(0x1400ca420, gt::avatar::ListErase_1400ca420)
GB_HOOK(0x1400ca9a0, gt::avatar::ListErase_1400ca9a0)
GB_HOOK(0x1400caf20, gt::avatar::ListErase_1400caf20)
GB_HOOK(0x1400cb4a0, gt::avatar::ListErase_1400cb4a0)
GB_HOOK(0x1400cba20, gt::avatar::ListErase_1400cba20)
