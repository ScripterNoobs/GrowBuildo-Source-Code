// Batch gt-0255 (index 254), second file: the large self-test style functions
// that the first pass (src/gt/enet/gt-0255.cpp) deferred.
//
//  * 0x1403905e0  "constructor-check" self test of an inlined component
//                 constructor (0x28c0-byte stack object).
//  * 0x140390d90  gt::SetupSDKAvatar callback-map self test.
//  * 0x140392700  native physics startup (character limits / clamps).
//  * 0x140393730  NetAvatar construction.
//  * 0x1403956c0  NetAvatar construction + physics self test.
//
// Translated from the disassembly (Hex-Rays output of these functions has
// "positive sp" / stack-variable aliasing problems).  Landing pads are
// reproduced with RAII guards that call the same out-of-line destructors the
// original pads call, in the same order.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_options.hpp>

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::RbNodeBase;
using gt::RbTree;
using gt::RawVector;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf650(void* str);                    // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);            // string::_M_replace
void sub_140075c40(void* str, const char* s, void* alloc);  // string(const char*, alloc)
void sub_1400057b0(void* counted);                // sp_counted_base release
void sub_14078f390(void* obj, void* params);
std::uint32_t sub_14073e870(const void* p);
void* sub_1405cfe50(void* map, const void* key);
void sub_1407c7e80(void* obj, std::uint64_t a, std::uint32_t b);
void sub_140b7f0f0(void* params);                 // dtor of the test parameter block
void sub_140b72b90(void* obj);                    // dtor of the tested component
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
RbNodeBase* sub_140aec1b0(RbNodeBase* n);         // _Rb_tree_decrement
RbNodeBase* sub_140aec260(RbNodeBase* n);         // _Rb_tree_increment
void sub_140aecde0(bool insert_left, RbNodeBase* node, RbNodeBase* p, RbNodeBase* header);
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
[[noreturn]] void sub_140b99940(const char* what);  // std::__throw_logic_error
char* sub_1405cff00(void* map, const void* key);
void sub_1400ab140(void* tmp_fn, void* dst_fn);   // boost::function swap
void sub_1400975d0(void* conn, void* sig, const std::int32_t* group, void* slot);
void sub_140097450(void* conn, void* sig, const std::int32_t* group, void* slot);
void sub_140001ae0(void* counted);                // weak release
void sub_1400040b0(void* slot);                   // slot dtor
void sub_140078310(void* slot);                   // slot_base dtor
void sub_14038dcc0(void* obj, void* map, void* fn);
void sub_14038c310(void* root);                   // map<uint32, std::function> _M_erase
void sub_140622750(void* variant);                // Variant::~Variant
void sub_14008d190(void* sig, void* variants);    // signal(VariantList*)
std::uint32_t sub_140076850(const void* str, const char* s);  // string == const char*
void sub_1402b9870(void* vec, const void* init_list);  // vector<uint32>(initializer_list)
void sub_140001e00(void* p);
std::uint32_t sub_140392390();                    // static table check (bool in al)
void sub_14073e880(void* p, std::uint32_t v);     // protected value setter
void* sub_140af2120(std::uint64_t size);          // __cxa_allocate_exception
void sub_140af2410(void* e);                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                      // ~logic_error
void sub_140ac6080(void* e, const char* what);    // std::runtime_error(const char*)
void sub_140ac61e0(void* e);                      // ~runtime_error
[[noreturn]] void sub_140b99cb0();                // std::__throw_bad_function_call
void sub_14078f310(void* obj, std::uint32_t field, std::uint32_t value);
float sub_14075f560(void* owners, float lo, float hi);
void sub_1407db920(void* ret, void* a, void* b);  // returns a 0xc0-byte struct
void sub_140077ce0(void* counted);                // _Sp_counted_base::_M_release_last_use
void sub_140393730(void* avatar, void* shared_out, std::int32_t initial, void* owners);
void sub_140392700(void* self, void* src, void* game_logic);
void sub_140038760(void* p);
void sub_1400370c0(void* p);
void sub_140077e00(void* dst_count, const void* src_count);  // __shared_count copy
void sub_140795fe0(void* ret, void* a, void* sp, std::uint32_t b, std::uint32_t c);
void sub_140253b60(void* p);
std::uint32_t sub_14078f2a0(void* block, std::uint32_t field);
void sub_140791ac0(void* dst, void* src);
void sub_1400386f0(void* p);
void sub_140790f70(void* p);
void sub_1407909a0(void* p, void* q);
void sub_1401b0230(void* p);
}
void* gb255b_memset(void* d, int c, std::uint64_t n) __asm__("memset");
void* gb255b_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int gb255b_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
std::uint64_t gb255b_strlen(const char* s) __asm__("strlen");

namespace gt::enet {
namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline void InlineDispose(void* sv) {
    RawString* s = static_cast<RawString*>(sv);
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void DestroyFn(void* fv) {
    RawStdFunction* f = static_cast<RawStdFunction*>(fv);
    if (f->manager) f->manager(f, f, 3);
}

struct CallGuard {
    void (*fn)(void*);
    void* arg;
    bool armed;
    ~CallGuard() {
        if (armed) fn(arg);
    }
};


inline RbNodeBase* Header(RbTree* t) { return reinterpret_cast<RbNodeBase*>(&t->header); }
inline std::uint32_t Key32(const RbNodeBase* n) {
    return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const char*>(n) + 0x20);
}

struct InsertPos {
    RbNodeBase* first;
    RbNodeBase* second;
};

// _Rb_tree::_M_get_insert_unique_pos (uint32 key).
InsertPos GetInsertUniquePos(RbTree* t, std::uint32_t k) {
    RbNodeBase* x = static_cast<RbNodeBase*>(t->header.parent);
    RbNodeBase* y = Header(t);
    bool comp = true;
    while (x) {
        y = x;
        comp = k < Key32(x);
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == t->header.left) return {nullptr, y};
        j = sub_140aec1b0(j);
    }
    if (Key32(j) < k) return {nullptr, y};
    return {j, nullptr};
}

// _Rb_tree::_M_get_insert_hint_unique_pos (uint32 key).
InsertPos GetInsertHintUniquePos(RbTree* t, RbNodeBase* pos, std::uint32_t k) {
    if (pos == Header(t)) {
        if (t->header.node_count > 0 && Key32(static_cast<RbNodeBase*>(t->header.right)) < k)
            return {nullptr, static_cast<RbNodeBase*>(t->header.right)};
        return GetInsertUniquePos(t, k);
    }
    if (k < Key32(pos)) {
        if (pos == t->header.left) return {pos, pos};
        RbNodeBase* before = sub_140aec1b0(pos);
        if (Key32(before) < k) {
            if (before->right == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(t, k);
    }
    if (Key32(pos) < k) {
        if (pos == t->header.right) return {nullptr, pos};
        RbNodeBase* after = sub_140aec260(pos);
        if (k < Key32(after)) {
            if (pos->right == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(t, k);
    }
    return {pos, nullptr};
}

// map<uint32, std::function<void(VariantList*)>>::operator[] (node 0x48,
// value std::function at +0x28), as inlined: lower_bound, then
// _M_emplace_hint_unique.
RbNodeBase* FnMapSubscript(RbTree* t, std::uint32_t k) {
    RbNodeBase* x = static_cast<RbNodeBase*>(t->header.parent);
    RbNodeBase* it = Header(t);
    while (x) {
        if (Key32(x) < k) {
            x = x->right;
        } else {
            it = x;
            x = x->left;
        }
    }
    if (it != Header(t) && !(k < Key32(it))) return it;
    RbNodeBase* node = static_cast<RbNodeBase*>(sub_140af2030(0x48));
    F<std::uint32_t>(node, 0x20) = k;
    F<std::uint64_t>(node, 0x38) = 0;
    F<std::uint64_t>(node, 0x40) = 0;
    F<std::uint64_t>(node, 0x28) = 0;
    F<std::uint64_t>(node, 0x30) = 0;
    InsertPos res = GetInsertHintUniquePos(t, it, k);
    if (res.second) {
        bool left = res.first != nullptr || res.second == Header(t) || k < Key32(res.second);
        sub_140aecde0(left, node, res.second, Header(t));
        ++t->header.node_count;
        return node;
    }
    sub_140af1ff0(node, 0x48);
    return res.first;
}

// Generic cleanup guard with a captured lambda.
template <class Fn>
struct ScopeGuard {
    Fn fn;
    bool armed;
    ~ScopeGuard() {
        if (armed) fn();
    }
};
template <class Fn>
ScopeGuard<Fn> MakeGuard(Fn fn) {
    return ScopeGuard<Fn>{fn, true};
}

// boost::function manager call with op 2 (destroy) unless the stored vtable is
// null or tagged trivial (bit 0).
inline void BoostFnDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~std::uintptr_t{1});
        if (m) m(storage, storage, 2);
    }
}

// Inline std::string(const char*) as expanded by GCC (null check, strlen,
// SSO / _M_create, memcpy, terminator).
void ConstructCStr(RawString* s, const char* src) {
    s->p = s->buf;
    if (src == nullptr) sub_140b99940(GB_GP(const char, 0x140c33b00));  // "basic_string: construction from null is not valid"
    std::uint64_t len = gb255b_strlen(src);
    std::uint64_t cap = len;
    if (len > 0xf) {
        char* p = sub_140ad2550(s, &cap, 0);
        s->p = p;
        s->cap = cap;
        gb255b_memcpy(p, src, len);
        s->p[cap] = 0;
        s->n = cap;
        return;
    }
    if (len == 1) {
        s->buf[0] = src[0];
    } else if (len != 0) {
        gb255b_memcpy(s->buf, src, len);
        s->p[cap] = 0;
        s->n = cap;
        return;
    }
    s->buf[len] = 0;
    s->n = len;
}

inline void ConstructCStrAlloc(RawString* s, const char* src) {
    char alloc;
    sub_140075c40(s, src, &alloc);
}

// Inlined constructor of the tested component (0x28c0 bytes).  The two self
// tests differ only in the fill byte of the first 0x1500 bytes.
void InitComponent(unsigned char* obj, int fill) {
    gb255b_memset(obj, fill, 0x1500);
    F<std::uint64_t>(obj, 0x1510) = 0;
    F<std::uint64_t>(obj, 0x1518) = 0;
    F<std::uint64_t>(obj, 0x1530) = 0;
    F<std::uint64_t>(obj, 0x1538) = 0;
    F<std::uint64_t>(obj, 0x1550) = 0;
    F<std::uint64_t>(obj, 0x1558) = 0;
    F<std::uint64_t>(obj, 0x1570) = 0;
    F<std::uint64_t>(obj, 0x1578) = 0;
    F<std::uint32_t>(obj, 0x1580) = 0;
    F<std::uint64_t>(obj, 0x1588) = 0;
    F<std::uint64_t>(obj, 0x15a0) = 0;
    F<std::uint64_t>(obj, 0x15a8) = 0;
    F<std::uint64_t>(obj, 0x15b0) = 0;
    F<std::uint64_t>(obj, 0x15b8) = 0;
    for (std::uint64_t o : {0x1500ull, 0x1520ull, 0x1540ull, 0x1560ull, 0x1590ull}) {
        F<std::uint64_t>(obj, o) = 0;
        F<std::uint64_t>(obj, o + 8) = 0;
    }
    gb255b_memset(obj + 0x15c0, 0, 0x1200);
    F<std::uint16_t>(obj, 0x27e4) = 0;
    F<std::uint16_t>(obj, 0x27e6) = 0;
    F<std::uint32_t>(obj, 0x27d0) = 0xffffffffu;
    F<std::uint64_t>(obj, 0x27f8) = ~0ull;
    F<std::uint32_t>(obj, 0x2800) = 0;
    F<void*>(obj, 0x2810) = obj + 0x2820;
    F<void*>(obj, 0x2830) = obj + 0x2840;
    F<void*>(obj, 0x2850) = obj + 0x2860;
    F<void*>(obj, 0x27c0) = obj + 0x230;
    F<char*>(obj, 0x27c8) = GB_G(char*, 0x140d07ff0) + 0x10;
    F<std::uint64_t>(obj, 0x2804) = 0;
    F<std::uint8_t>(obj, 0x2820) = 0;
    F<std::uint64_t>(obj, 0x2818) = 0;
    F<std::uint8_t>(obj, 0x2840) = 0;
    F<std::uint64_t>(obj, 0x2838) = 0;
    F<std::uint8_t>(obj, 0x2860) = 0;
    F<std::uint64_t>(obj, 0x2858) = 0;
    F<void*>(obj, 0x2870) = obj + 0x2880;
    F<std::uint8_t>(obj, 0x2880) = 0;
    F<std::uint64_t>(obj, 0x2878) = 0;
    F<void*>(obj, 0x2890) = obj + 0x28a0;
    F<std::uint8_t>(obj, 0x28a0) = 0;
    F<std::uint64_t>(obj, 0x2898) = 0;
    for (std::uint64_t o = 0x27d4; o < 0x27e4; o += 4) F<std::uint32_t>(obj, o) = 0;
    for (std::uint64_t o = 0x27e8; o < 0x27f8; o += 4) F<std::uint32_t>(obj, o) = 0xffffffffu;
    F<std::uint64_t>(obj, 0x28b0) = 0;
    F<std::uint64_t>(obj, 0x28b8) = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403905e0: constructs the component on the stack (inlined constructor),
// runs sub_14078f390 with a parameter block holding two lambdas, and checks
// the resulting state ("EL" result string, cleared check string, field values).
// The original returns `edi`, whose upper 24 bits still hold the low half of
// the address of the result string (only `setz dil` is written on success);
// callers only test `al`.  The same shape is reproduced with our own address.
std::uint32_t ConstructorCheck() {
    alignas(16) unsigned char obj[0x28c0];
    alignas(16) unsigned char params[0x50];
    RawString result;  // rsp+0x50

    InitComponent(obj, 0x5a);

    CallGuard objGuard{&sub_140b72b90, obj, true};
    sub_140acf670(obj + 0x2890, 0, 0, GB_GP(const char, 0x140c33c0e), 0x11);  // "constructor-check"

    // --- parameter block (rsp+0xb0) ---
    F<std::uint32_t>(params, 0x0) = 0x51bbe8;
    F<std::uint32_t>(params, 0x4) = 0x51bc14;
    F<std::uint32_t>(params, 0x8) = 0x62b790;
    // lambda 1: captures the int 0x62b790
    F<std::uint32_t>(params, 0x10) = 0x62b790;
    F<std::uint32_t>(params, 0x14) = 0;
    F<std::uint64_t>(params, 0x18) = 0;
    F<void*>(params, 0x20) = GB_G(void*, 0x140c35e78);  // manager (0x14038beb0)
    F<void*>(params, 0x28) = GB_GP(void, 0x140393600);   // invoker
    // lambda 2: captures &result
    F<void*>(params, 0x30) = &result;
    F<std::uint64_t>(params, 0x38) = 0;
    F<void*>(params, 0x40) = GB_G(void*, 0x140c35e80);  // manager (0x14038be70)
    F<void*>(params, 0x48) = GB_GP(void, 0x14038d8a0);   // invoker
    result.p = result.buf;
    result.buf[0] = 0;
    result.n = 0;
    CallGuard paramsGuard{&sub_140b7f0f0, params, true};
    CallGuard resultGuard{&sub_140acf650, &result, true};

    sub_14078f390(obj, params);

    std::uint32_t ret = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&result));
    char* rp = result.p;
    if (result.n == 2 && *reinterpret_cast<const std::uint16_t*>(rp) == 0x4c45 &&
        F<char*>(obj, 0x28b0) != nullptr) {
        char* comp = F<char*>(obj, 0x28b0);
        RawString tmp;
        tmp.p = tmp.buf;
        sub_1400883a0(&tmp, F<const char*>(comp, 0x18), F<std::uint64_t>(comp, 0x20));
        CallGuard tmpGuard{&sub_140acf650, &tmp, true};
        if (tmp.n != 0 || F<std::uint64_t>(comp, 0x38) != 0 || F<std::uint32_t>(comp, 0x60) != 0) {
            ret = 0;
        } else {
            RawString key;
            char alloc;
            sub_140075c40(&key, GB_GP(const char, 0x140c33c20), &alloc);  // "OnDelete"
            if (sub_1405cfe50(comp + 0x40, &key) != nullptr) {
                ret = 0;
            } else if (F<std::uint64_t>(obj, 0x2898) != 0 || sub_14073e870(obj + 0x0) != 0x51bc14u ||
                       sub_14073e870(obj + 0x28) + 1u != 0 ||
                       sub_14073e870(obj + 0xc) != 0x42480000u ||
                       sub_14073e870(obj + 0x10) != 0x42480000u ||
                       sub_14073e870(obj + 0x1c) != 0x40f26c9bu ||
                       sub_14073e870(obj + 0x20) != 0x4219d89eu || sub_14073e870(obj + 0x7c) != 0 ||
                       sub_14073e870(obj + 0x80) != 0 ||
                       (F<std::uint32_t>(obj, 0x84) & 0xffffffu) != 0x5a0001u ||
                       sub_14073e870(obj + 0x88) != 0) {
                ret = 0;
            } else {
                ret = (ret & ~0xffu) | (sub_14073e870(obj + 0x8c) == 0 ? 1u : 0u);
            }
            sub_140acf650(&key);
        }
        tmpGuard.armed = false;
        InlineDispose(&tmp);
        rp = result.p;
    } else {
        ret = 0;
    }
    resultGuard.armed = false;
    paramsGuard.armed = false;
    objGuard.armed = false;

    if (rp != result.buf) sub_140af1ff0(rp, result.cap + 1);
    DestroyFn(params + 0x30);
    DestroyFn(params + 0x10);

    // --- inlined destructor of the component ---
    if (F<void*>(obj, 0x28b8)) sub_1400057b0(F<void*>(obj, 0x28b8));
    InlineDispose(obj + 0x2890);
    for (unsigned char* s = obj + 0x2890; s != obj + 0x2810;) {
        s -= 0x20;
        InlineDispose(s);
    }
    if (F<void*>(obj, 0x15b0)) sub_140af1ff0(F<void*>(obj, 0x15b0), 0xc0);
    DestroyFn(obj + 0x1590);
    if (char* o = F<char*>(obj, 0x1588)) {
        void (*del)(void*) = reinterpret_cast<void (*)(void*)>(F<void*>(*reinterpret_cast<void**>(o), 8));
        if (reinterpret_cast<void*>(del) == GB_GP(void, 0x1407c73b0)) {
            F<char*>(o, 0) = GB_G(char*, 0x140d08070) + 0x10;
            sub_1407c7e80(o, 0, 0x51c130);
            InlineDispose(o + 0x248);
            sub_140af1ff0(o, 0x268);
        } else {
            del(o);
        }
    }
    DestroyFn(obj + 0x1560);
    DestroyFn(obj + 0x1540);
    DestroyFn(obj + 0x1520);
    DestroyFn(obj + 0x1500);
    return ret;
}


// ---------------------------------------------------------------------------
// 0x140390d90: gt::SetupSDKAvatar self test (RTTI of the lambda at
// 0x140c35bd0 names gt::SetupSDKAvatar(gt::NetAvatarConstructOwner&, unsigned,
// std::map<unsigned, std::function<void(VariantList*)>> const&,
// std::function<void(unsigned)> const&)).  Builds the component, registers a
// recording callback for each of the 19 (name, id) entries of the table at
// 0x140c35aa0, connects two "OnSetClothing" slots, runs sub_14038dcc0 and
// checks that every named signal reports its id ("IUC" / "IUCIUC" result).
// Returns `edi` (callers test `al`).
std::uint32_t SetupSDKAvatarCheck() {
    alignas(16) unsigned char obj[0x28c0];         // rsp+0x3e0
    alignas(16) unsigned char variants[8 * 0x48];  // rsp+0x1a0 (VariantList)
    alignas(16) unsigned char params[0x50];        // rsp+0xf0
    alignas(16) unsigned char fns3[0x60];          // rsp+0x140 (three lambdas, also slot / temp fn)
    alignas(16) unsigned char fnA0[0x20];          // rsp+0xa0
    RawVector<std::uint32_t> got{};                // rsp+0x60
    RbTree map;                                    // rsp+0xc0
    RawString result;                              // rsp+0x80

    InitComponent(obj, 0);

    // parameter block: ids, a lambda (empty capture) and an empty std::function
    F<std::uint32_t>(params, 0x0) = 0x51bbe8;
    F<std::uint32_t>(params, 0x4) = 0x51bc14;
    F<std::uint32_t>(params, 0x8) = 0;
    F<std::uint64_t>(params, 0x10) = 0;
    F<std::uint64_t>(params, 0x18) = 0;
    F<void*>(params, 0x20) = GB_G(void*, 0x140c35e78);  // manager (0x14038beb0)
    F<void*>(params, 0x28) = GB_GP(void, 0x140393600);   // invoker
    F<std::uint64_t>(params, 0x30) = 0;
    F<std::uint64_t>(params, 0x38) = 0;
    F<std::uint64_t>(params, 0x40) = 0;
    F<std::uint64_t>(params, 0x48) = 0;
    auto objGuard = MakeGuard([&] { sub_140b72b90(obj); });
    auto paramsGuard = MakeGuard([&] { sub_140b7f0f0(params); });

    sub_14078f390(obj, params);

    map.header.color = 0;
    map.header.parent = nullptr;
    map.header.left = &map.header;
    map.header.right = &map.header;
    map.header.node_count = 0;
    char* comp = F<char*>(obj, 0x28b0);
    for (int i = 0; i < 8; ++i) {
        unsigned char* v = variants + i * 0x48;
        F<std::uint32_t>(v, 0x0) = 0;
        F<void*>(v, 0x20) = v + 0x30;
        F<std::uint8_t>(v, 0x30) = 0;
        F<std::uint64_t>(v, 0x28) = 0;
        F<std::uint64_t>(v, 0x40) = 0;
    }
    for (std::uint64_t o = 0x4; o < 0x18; o += 4) F<std::uint32_t>(variants, o) = 0;
    auto mapGuard = MakeGuard([&] { sub_14038c310(map.header.parent); });
    auto vecGuard = MakeGuard([&] {
        if (got.begin)
            sub_140af1ff0(got.begin, reinterpret_cast<char*>(got.end_of_storage) -
                                         reinterpret_cast<char*>(got.begin));
    });
    auto variantsGuard = MakeGuard([&] {
        for (unsigned char* v = variants + 8 * 0x48; v != variants;) {
            v -= 0x48;
            sub_140622750(v);
        }
    });

    // map[id] = [id, &variants, &got](...) { ... } for every table entry
    struct Entry {
        const char* name;
        std::uint32_t id;
        std::uint32_t pad;
    };
    const Entry* table = GB_GP(const Entry, 0x140c35aa0);
    const Entry* table_end = GB_GP(const Entry, 0x140c35bd0);
    for (const Entry* e = table; e != table_end; ++e) {
        std::uint32_t id = e->id;
        RbNodeBase* node = FnMapSubscript(&map, id);
        RawStdFunction* tmp = reinterpret_cast<RawStdFunction*>(fns3);
        tmp->storage[0] = 0;
        tmp->storage[1] = 0;
        tmp->manager = nullptr;
        char* functor = static_cast<char*>(sub_140af2030(0x18));
        tmp->storage[0] = reinterpret_cast<std::uint64_t>(functor);
        F<std::uint32_t>(functor, 0x0) = id;
        F<void*>(functor, 0x8) = variants;
        F<void*>(functor, 0x10) = &got;
        RawStdFunction* nf =
            reinterpret_cast<RawStdFunction*>(reinterpret_cast<char*>(node) + 0x28);
        std::uint64_t s0 = nf->storage[0], s1 = nf->storage[1];
        nf->storage[0] = tmp->storage[0];
        nf->storage[1] = tmp->storage[1];
        tmp->storage[0] = s0;
        tmp->storage[1] = s1;
        gt::enet::StdFunctionManager old = nf->manager;
        nf->manager = reinterpret_cast<gt::enet::StdFunctionManager>(GB_GP(void, 0x14038ce40));
        tmp->manager = old;
        tmp->invoker = nf->invoker;
        nf->invoker = GB_GP(void, 0x140393100);
        if (old) old(tmp, tmp, 3);
    }

    // two "OnSetClothing" slot connections (groups 0 and 2)
    ConstructCStrAlloc(&result, GB_GP(const char, 0x140c33c29));  // "OnSetClothing"
    auto resultGuard = MakeGuard([&] { sub_140acf650(&result); });
    char* sigmap = comp + 0x40;
    for (int pass = 0; pass < 2; ++pass) {
        char* node = sub_1405cff00(sigmap, &result);
        unsigned char* slot = fns3;
        F<std::uint64_t>(slot, 0x0) = 0;
        F<std::uint64_t>(slot, 0x8) = 0;
        F<std::uint64_t>(slot, 0x10) = 0;
        F<std::uint64_t>(slot, 0x18) = 0;
        std::uintptr_t vt = reinterpret_cast<std::uintptr_t>(
            pass == 0 ? GB_GP(void, 0x140c35980) : GB_GP(void, 0x140c35990));
        F<std::uintptr_t>(fnA0, 0x0) = vt | 1;
        F<void*>(fnA0, 0x8) = &got;
        {
            auto swapGuard = MakeGuard([&] {
                BoostFnDestroy(F<std::uintptr_t>(fnA0, 0x0), fnA0 + 0x8);
                BoostFnDestroy(F<std::uintptr_t>(slot, 0x18), slot + 0x20);
                sub_140078310(slot);
            });
            sub_1400ab140(fnA0, slot + 0x18);
            swapGuard.armed = false;
        }
        BoostFnDestroy(F<std::uintptr_t>(fnA0, 0x0), fnA0 + 0x8);
        std::int32_t group = pass == 0 ? 0 : 2;
        {
            auto slotGuard = MakeGuard([&] { sub_1400040b0(slot); });
            if (pass == 0)
                sub_1400975d0(fnA0, F<void*>(node, 0x18), &group, slot);
            else
                sub_140097450(fnA0, F<void*>(node, 0x18), &group, slot);
            slotGuard.armed = false;
        }
        if (F<void*>(fnA0, 0x8)) sub_140001ae0(F<void*>(fnA0, 0x8));
        sub_1400040b0(slot);
        InlineDispose(&result);
        if (pass == 0) ConstructCStrAlloc(&result, GB_GP(const char, 0x140c33c29));
    }
    void* checkMgr = GB_G(void*, 0x140c35e38);  // manager of the dispatch lambda
    void* checkInv = GB_GP(void, 0x14038dbf0);

    // three result-recording lambdas capturing &result
    result.p = result.buf;
    result.buf[0] = 0;
    result.n = 0;
    for (int i = 0; i < 3; ++i) {
        RawStdFunction* f = reinterpret_cast<RawStdFunction*>(fns3 + i * 0x20);
        f->storage[0] = reinterpret_cast<std::uint64_t>(&result);
        f->storage[1] = 0;
    }
    reinterpret_cast<RawStdFunction*>(fns3)->manager =
        GB_G(gt::enet::StdFunctionManager, 0x140c35e90);
    reinterpret_cast<RawStdFunction*>(fns3)->invoker = GB_GP(void, 0x14038d930);
    reinterpret_cast<RawStdFunction*>(fns3 + 0x20)->manager =
        GB_G(gt::enet::StdFunctionManager, 0x140c35e98);
    reinterpret_cast<RawStdFunction*>(fns3 + 0x20)->invoker = GB_GP(void, 0x14038da10);
    reinterpret_cast<RawStdFunction*>(fns3 + 0x40)->manager =
        GB_G(gt::enet::StdFunctionManager, 0x140c35ea0);
    reinterpret_cast<RawStdFunction*>(fns3 + 0x40)->invoker = GB_GP(void, 0x14038db00);
    auto fnsGuard = MakeGuard([&] {
        DestroyFn(fns3 + 0x40);
        DestroyFn(fns3 + 0x20);
        DestroyFn(fns3);
    });

    auto runDispatch = [&] {
        RawStdFunction* f = reinterpret_cast<RawStdFunction*>(fnA0);
        f->storage[0] = reinterpret_cast<std::uint64_t>(fns3);
        f->storage[1] = 0;
        f->manager = reinterpret_cast<gt::enet::StdFunctionManager>(checkMgr);
        f->invoker = checkInv;
        {
            auto fGuard = MakeGuard([&] { DestroyFn(fnA0); });
            sub_14038dcc0(obj, &map, fnA0);
            fGuard.armed = false;
        }
        DestroyFn(fnA0);
    };
    runDispatch();

    std::uint32_t ret = 0;
    if (result.n == 3 && *reinterpret_cast<const std::uint16_t*>(result.p) == 0x5549 &&
        result.p[2] == 'C') {  // "IUC"
        bool ok = true;
        for (const Entry* e = table; e != table_end; ++e) {
            RawString key;
            ConstructCStr(&key, e->name);
            void* found;
            {
                auto keyGuard = MakeGuard([&] { sub_140acf650(&key); });
                found = sub_1405cfe50(sigmap, &key);
                keyGuard.armed = false;
            }
            InlineDispose(&key);
            if (found == nullptr) {
                ok = false;
                break;
            }
            if (got.end != got.begin) got.end = got.begin;
            sub_14008d190(F<void*>(found, 0x18), variants);
            std::uint32_t id = e->id;
            std::uint32_t* expect;
            std::uint64_t n;
            if (id == 0x31e748) {
                std::uint64_t q = GB_G(std::uint64_t, 0x140c35e88);
                expect = static_cast<std::uint32_t*>(sub_140af2030(0xc));
                n = 0xc;
                F<std::uint64_t>(expect, 0x0) = q;
                F<std::uint32_t>(expect, 0x8) = 2;
            } else {
                expect = static_cast<std::uint32_t*>(sub_140af2030(4));
                *expect = id;
                n = 4;
            }
            std::uint32_t* gb = got.begin;
            if (n != static_cast<std::uint64_t>(reinterpret_cast<char*>(got.end) -
                                                reinterpret_cast<char*>(gb)) ||
                gb255b_memcmp(gb, expect, n) != 0) {
                sub_140af1ff0(expect, n);
                ok = false;
                break;
            }
            sub_140af1ff0(expect, n);
        }
        if (ok) {
            runDispatch();
            if (got.begin != got.end) got.end = got.begin;
            RawString key;
            char alloc;
            sub_140075c40(&key, GB_GP(const char, 0x140c33c29), &alloc);  // "OnSetClothing"
            {
                auto keyGuard = MakeGuard([&] { sub_140acf650(&key); });
                char* node = sub_1405cff00(sigmap, &key);
                sub_14008d190(F<void*>(node, 0x18), variants);
                keyGuard.armed = false;
            }
            sub_140acf650(&key);
            ret = sub_140076850(&result, GB_GP(const char, 0x140c33c3b));  // "IUCIUC"
            if (static_cast<std::uint8_t>(ret) != 0) {
                struct {
                    const void* p;
                    std::uint64_t n;
                } il{GB_GP(const void, 0x140c359a0), 4};
                RawVector<std::uint32_t> want;
                sub_1402b9870(&want, &il);
                std::uint64_t gotBytes =
                    reinterpret_cast<char*>(got.end) - reinterpret_cast<char*>(got.begin);
                std::uint64_t wantBytes =
                    reinterpret_cast<char*>(want.end) - reinterpret_cast<char*>(want.begin);
                if (gotBytes == wantBytes) {
                    if (gotBytes != 0)
                        ret = (ret & ~0xffu) |
                              (gb255b_memcmp(got.begin, want.begin, gotBytes) == 0 ? 1u : 0u);
                } else {
                    ret = 0;
                }
                if (want.begin)
                    sub_140af1ff0(want.begin, reinterpret_cast<char*>(want.end_of_storage) -
                                                  reinterpret_cast<char*>(want.begin));
            }
        }
    }

    fnsGuard.armed = false;
    resultGuard.armed = false;
    variantsGuard.armed = false;
    vecGuard.armed = false;
    mapGuard.armed = false;
    paramsGuard.armed = false;
    objGuard.armed = false;

    DestroyFn(fns3 + 0x40);
    DestroyFn(fns3 + 0x20);
    DestroyFn(fns3);
    InlineDispose(&result);
    for (unsigned char* v = variants + 8 * 0x48; v != variants;) {
        v -= 0x48;
        sub_140622750(v);
    }
    if (got.begin)
        sub_140af1ff0(got.begin, reinterpret_cast<char*>(got.end_of_storage) -
                                     reinterpret_cast<char*>(got.begin));
    sub_14038c310(map.header.parent);
    DestroyFn(params + 0x30);
    DestroyFn(params + 0x10);

    // --- inlined destructor of the component ---
    if (F<void*>(obj, 0x28b8)) sub_1400057b0(F<void*>(obj, 0x28b8));
    InlineDispose(obj + 0x2890);
    for (unsigned char* st = obj + 0x2870; st != obj + 0x27f0; st -= 0x20) InlineDispose(st);
    if (F<void*>(obj, 0x15b0)) sub_140af1ff0(F<void*>(obj, 0x15b0), 0xc0);
    DestroyFn(obj + 0x1590);
    if (char* o = F<char*>(obj, 0x1588)) {
        void (*del)(void*) =
            reinterpret_cast<void (*)(void*)>(F<void*>(*reinterpret_cast<void**>(o), 8));
        if (reinterpret_cast<void*>(del) == GB_GP(void, 0x1407c73b0)) {
            F<char*>(o, 0) = GB_G(char*, 0x140d08070) + 0x10;
            sub_1407c7e80(o, 0, 0x51c130);
            sub_140acf650(o + 0x248);
            sub_140af1ff0(o, 0x268);
        } else {
            del(o);
        }
    }
    DestroyFn(obj + 0x1560);
    sub_140001e00(obj + 0x1500);
    return ret;
}


// ---------------------------------------------------------------------------
// 0x140392700: native physics startup: copies the character physics limits
// from the property block at *(src+0x38) into the controller `self` (or into
// a zeroed 0x200-byte local fallback when self is null), queries the
// GameLogic owner callback (copy of *game_logic) for two offset slots and
// clamps the resulting extents with the "maximum property" callback
// (lambda 0x140396760).  sub_14073e870 / sub_14073e880 are the protected
// value getter / setter.
void NativePhysicsStartup(char* self, char* src, const RawStdFunction* game_logic) {
    if (static_cast<std::uint8_t>(sub_140392390()) == 0) {
        void* e = sub_140af2120(16);
        auto eg = MakeGuard([&] { sub_140af2410(e); });
        sub_140aa5ba0(e, GB_GP(const char, 0x140c33c48));  // "native physics startup owner unavailable"
        eg.armed = false;
        sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    alignas(16) unsigned char fallback[0x200];  // rsp+0x150
    gb255b_memset(fallback, 0, 0x200);
    RawStdFunction fnA;  // rsp+0x20: copy of *game_logic
    RawStdFunction fnB;  // rsp+0x40: maximum-property lambda
    RawStdFunction tmp;  // rsp+0x60
    fnA.storage[0] = fnA.storage[1] = 0;
    fnA.manager = nullptr;
    fnA.invoker = nullptr;
    fnB.storage[0] = fnB.storage[1] = 0;
    fnB.manager = nullptr;
    fnB.invoker = nullptr;
    tmp.storage[0] = tmp.storage[1] = 0;
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    auto fnAGuard = MakeGuard([&] { DestroyFn(&fnA); });
    auto fnBGuard = MakeGuard([&] { DestroyFn(&fnB); });
    if (game_logic->manager) {
        {
            auto tmpGuard = MakeGuard([&] { DestroyFn(&tmp); });
            game_logic->manager(&tmp, game_logic, 2);  // clone
            tmpGuard.armed = false;
        }
        // function(x).swap(fnA); destroy the temporary (old fnA)
        RawStdFunction old = fnA;
        fnA.storage[0] = tmp.storage[0];
        fnA.storage[1] = tmp.storage[1];
        fnA.manager = game_logic->manager;
        fnA.invoker = game_logic->invoker;
        tmp = old;
        if (old.manager) old.manager(&tmp, &tmp, 3);
    } else {
        fnA.manager = nullptr;
        fnA.invoker = nullptr;
        fnA.storage[0] = tmp.storage[0];
        fnA.storage[1] = tmp.storage[1];
    }
    {
        RawStdFunction old = fnB;
        fnB.storage[0] = 0;
        fnB.storage[1] = 0;
        tmp = old;
        fnB.manager = GB_G(gt::enet::StdFunctionManager, 0x140c35f08);  // 0x140396770
        fnB.invoker = GB_GP(void, 0x140396760);
        if (old.manager) old.manager(&tmp, &tmp, 3);
    }
    // local scratch block (rsp+0x60..0x148); only its two strings are live
    RawString s68;  // rsp+0x68
    RawString s90;  // rsp+0x90
    s68.p = s68.buf;
    s68.buf[0] = 0;
    s68.n = 0;
    s90.p = s90.buf;
    s90.buf[0] = 0;
    s90.n = 0;
    auto s68Guard = MakeGuard([&] { sub_140acf650(&s68); });
    auto s90Guard = MakeGuard([&] { sub_140acf650(&s90); });

    const float kHalf = GB_G(float, 0x140c35f00);    // 0.5f
    const float kMin = GB_G(float, 0x140c35ee0);     // 0.01f
    auto Get = [](const void* p) { return sub_14073e870(p); };
    auto GetF = [](const void* p) {
        std::uint32_t u = sub_14073e870(p);
        float f;
        std::memcpy(&f, &u, 4);
        return f;
    };
    auto SetF = [](void* p, float f) {
        std::uint32_t u;
        std::memcpy(&u, &f, 4);
        sub_14073e880(p, u);
    };
    auto Props = [&]() { return F<char*>(src, 0x38); };

    sub_14073e880(self + 0x12c, Get(Props() + 0x14));
    sub_14073e880(self + 0x130, Get(Props() + 0xc));
    char* o = self ? self : reinterpret_cast<char*>(fallback);
    F<std::uint8_t>(o, 0x174) = 0;
    float half14c = GetF(o + 0x14c);
    float v140 = GetF(o + 0x140);
    half14c = half14c * kHalf;
    char* props = Props();
    if (v140 - half14c > 0.0f) {
        float y = GetF(props + 0x24);
        if (0.0f > y) {
            float d8 = F<float>(o, 0xd8);
            float hd8 = d8 * kHalf;
            if (0.0f > F<float>(o, 0xcc) - hd8) {
                F<float>(o, 0xcc) = hd8 + 0.0f;
                F<float>(o, 0xd4) = d8 + 0.0f;
                props = Props();
            }
        }
    }
    float w = GetF(o + 0x16c);
    float top = GetF(props + 0x20);
    float halfw = w * kHalf;
    float top160 = top + halfw;
    SetF(o + 0x160, top160);
    SetF(o + 0x168, top + w);

    float y = GetF(Props() + 0x24);
    SetF(o + 0x140, half14c + y);
    SetF(o + 0x148, GetF(o + 0x14c) + y);

    float z = GetF(Props() + 0x18);
    float a = GetF(o + 0x15c);
    SetF(o + 0x150, a * kHalf + z);
    SetF(o + 0x158, z + a);

    float v = GetF(Props() + 0x1c);
    float b = GetF(o + 0x184);
    SetF(o + 0x178, b * kHalf + v);
    SetF(o + 0x180, v + b);

    sub_14073e880(o + 0x13c, F<std::uint8_t>(Props(), 0x1));
    sub_14073e880(o + 0x170, Get(Props() + 0x10));
    sub_14073e880(o + 0x134, Get(Props() + 0x2c));

    float d;
    if (Get(o + 0xf0) == 0) {
        if (fnA.manager == nullptr) {
            void* e = sub_140af2120(16);
            auto eg = MakeGuard([&] { sub_140af2410(e); });
            sub_140ac6080(e, GB_GP(const char, 0x140c33c78));  // "character GameLogic owner unavailable"
            eg.armed = false;
            sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
        }
        using Inv = char* (*)(const void*);
        char* r = reinterpret_cast<Inv>(fnA.invoker)(&fnA);
        *F<std::int32_t*>(r, 0x8) = static_cast<std::int32_t>(F<std::uint8_t>(Props(), 0x3)) - 0x80;
        if (fnA.manager == nullptr) sub_140b99cb0();
        r = reinterpret_cast<Inv>(fnA.invoker)(&fnA);
        *F<std::int32_t*>(r, 0x10) = static_cast<std::int32_t>(F<std::uint8_t>(Props(), 0x2)) - 0x80;
        top160 = GetF(o + 0x160);
        w = GetF(o + 0x16c);
        halfw = w * kHalf;
    }
    d = top160 - halfw;
    if (0.0f >= d) {
        float t = halfw + kMin;
        SetF(o + 0x160, t);
        SetF(o + 0x168, kMin + w);
        d = t - halfw;
    }
    float maxv = GetF(o + 0x170);
    if (0.0f >= maxv) {
        sub_14073e880(o + 0x170, 0x3c23d70au);
        maxv = kMin;
    }
    if (fnB.manager == nullptr) {
        void* e = sub_140af2120(16);
        auto eg = MakeGuard([&] { sub_140af2410(e); });
        sub_140ac6080(e, GB_GP(const char, 0x140c33ca0));  // "character maximum property owner unavailable"
        eg.armed = false;
        sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
    }
    using InvF = float* (*)(const void*);
    float* m = reinterpret_cast<InvF>(fnB.invoker)(&fnB);
    float hm = kHalf * m[3];
    float lim = m[0] - hm;
    if (d > lim) {
        halfw = halfw + lim;
        w = w + lim;
        if (fnB.manager == nullptr) sub_140b99cb0();
        float* m2 = reinterpret_cast<InvF>(fnB.invoker)(&fnB);
        SetF(o + 0x160, halfw);
        SetF(o + 0x168, w);
        lim = m2[0] - hm;
    }
    if (maxv > lim) SetF(o + 0x170, lim);

    s90Guard.armed = false;
    s68Guard.armed = false;
    fnBGuard.armed = false;
    fnAGuard.armed = false;
    InlineDispose(&s90);
    InlineDispose(&s68);
    DestroyFn(&fnB);
    DestroyFn(&fnA);
}


// ---------------------------------------------------------------------------
// Shared by 0x140393730: std::function copy-assignment (function(src).swap(dst),
// the temporary at `tmp` destroyed afterwards) and assignment of a lambda.
void FnCopyAssign(RawStdFunction* dst, const RawStdFunction* src, RawStdFunction* tmp) {
    tmp->storage[0] = 0;
    tmp->storage[1] = 0;
    tmp->manager = nullptr;
    tmp->invoker = nullptr;
    gt::enet::StdFunctionManager m = nullptr;
    void* inv = nullptr;
    if (src->manager) {
        src->manager(tmp, src, 2);  // __clone_functor
        m = src->manager;
        inv = src->invoker;
    }
    std::uint64_t s0 = dst->storage[0], s1 = dst->storage[1];
    gt::enet::StdFunctionManager om = dst->manager;
    void* oi = dst->invoker;
    dst->storage[0] = tmp->storage[0];
    dst->storage[1] = tmp->storage[1];
    tmp->storage[0] = s0;
    tmp->storage[1] = s1;
    tmp->manager = om;
    tmp->invoker = oi;
    dst->manager = m;
    dst->invoker = inv;
    if (om) om(tmp, tmp, 3);
}

void FnAssignLambda(RawStdFunction* dst, std::uint64_t capture, gt::enet::StdFunctionManager m,
                    void* inv, RawStdFunction* tmp) {
    std::uint64_t s0 = dst->storage[0], s1 = dst->storage[1];
    gt::enet::StdFunctionManager om = dst->manager;
    void* oi = dst->invoker;
    dst->storage[0] = capture;
    dst->storage[1] = 0;
    tmp->storage[0] = s0;
    tmp->storage[1] = s1;
    tmp->manager = om;
    tmp->invoker = oi;
    dst->manager = m;
    dst->invoker = inv;
    if (om) om(tmp, tmp, 3);
}

// std::_Sp_counted_base::_M_release as inlined.
void SpRelease(char* p) {
    if (F<std::uint64_t>(p, 0x8) == 0x100000001ull) {
        F<std::uint64_t>(p, 0x8) = 0;
        GB_VCALL(void(void*), p, 0x10)(p);
        GB_VCALL(void(void*), p, 0x18)(p);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(p, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(p);
    }
}

// 0x140393730: NetAvatar construction.  `avatar` is the NetAvatar component,
// `shared_out` an optional destination for the 0xc0-byte state built by
// sub_1407db920, `initial` an int seed and `owners` three std::function owners.
// Builds the construction-owner bundle (seven std::functions, the last one an
// always-empty trace callback), initialises the avatar fields, copies a
// physics block through a local 0x208-byte scratch and resets the avatar
// state from a default-constructed temporary.
void ConstructNetAvatar(char* avatar, void* shared_out, std::int32_t initial,
                        const RawStdFunction* owners) {
    std::uint32_t V[4];
    V[0] = static_cast<std::uint32_t>(initial);
    V[1] = GB_G(std::uint32_t, 0x140c35f14);
    V[2] = GB_G(std::uint32_t, 0x140c35f18);
    V[3] = GB_G(std::uint32_t, 0x140c35f1c);
    if (static_cast<std::uint8_t>(sub_140392390()) == 0) {
        void* e = sub_140af2120(16);
        auto eg = MakeGuard([&] { sub_140af2410(e); });
        sub_140aa5ba0(e, GB_GP(const char, 0x140c33c48));  // "native physics startup owner unavailable"
        eg.armed = false;
        sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    alignas(16) unsigned char params[0x50];  // rsp+0x80
    F<std::uint32_t>(params, 0x0) = 0x51bbe8;
    F<std::uint32_t>(params, 0x4) = 0x51bc14;
    F<std::uint32_t>(params, 0x8) = 0x62b790;
    F<std::uint32_t>(params, 0x10) = 0x62b790;
    F<std::uint32_t>(params, 0x14) = 0;
    F<std::uint64_t>(params, 0x18) = 0;
    F<void*>(params, 0x20) = GB_G(void*, 0x140c35e78);  // manager (0x14038beb0)
    F<void*>(params, 0x28) = GB_GP(void, 0x140393600);   // invoker
    F<std::uint64_t>(params, 0x30) = 0;
    F<std::uint64_t>(params, 0x38) = 0;
    F<std::uint64_t>(params, 0x40) = 0;
    F<std::uint64_t>(params, 0x48) = 0;

    // construction-owner bundle (rsp+0x290)
    alignas(16) unsigned char S[0x148];
    gb255b_memset(S, 0, sizeof S);
    RawStdFunction* fnA = reinterpret_cast<RawStdFunction*>(S + 0x00);
    RawStdFunction* fnB = reinterpret_cast<RawStdFunction*>(S + 0x20);
    RawStdFunction* fnC = reinterpret_cast<RawStdFunction*>(S + 0x40);
    RawStdFunction* fn1 = reinterpret_cast<RawStdFunction*>(S + 0x68);
    RawStdFunction* fn2 = reinterpret_cast<RawStdFunction*>(S + 0x88);
    RawStdFunction* fn3 = reinterpret_cast<RawStdFunction*>(S + 0xa8);
    RawStdFunction* fn4 = reinterpret_cast<RawStdFunction*>(S + 0xc8);
    RawStdFunction* fn5 = reinterpret_cast<RawStdFunction*>(S + 0xe8);
    RawStdFunction* fn6 = reinterpret_cast<RawStdFunction*>(S + 0x108);
    RawStdFunction* fn7 = reinterpret_cast<RawStdFunction*>(S + 0x128);
    alignas(16) unsigned char scratch[0x208];  // rsp+0x3e0
    RawStdFunction* tmp = reinterpret_cast<RawStdFunction*>(scratch);

    auto paramsGuard = MakeGuard([&] { sub_140b7f0f0(params); });
    auto bundleGuard = MakeGuard([&] {
        DestroyFn(fn7);
        DestroyFn(fn6);
        DestroyFn(fn5);
        DestroyFn(fn4);
        DestroyFn(fn3);
        DestroyFn(fn2);
        DestroyFn(fn1);
        DestroyFn(fnC);
        DestroyFn(fnB);
        DestroyFn(fnA);
    });
    {
        auto tmpGuard = MakeGuard([&] { DestroyFn(tmp); });
        FnCopyAssign(fnA, owners + 0, tmp);
        FnCopyAssign(fnB, owners + 1, tmp);
        FnCopyAssign(fnC, owners + 2, tmp);
        F<void*>(S, 0x60) = shared_out;
        FnAssignLambda(fn1, reinterpret_cast<std::uint64_t>(params),
                       GB_G(gt::enet::StdFunctionManager, 0x140c35f50), GB_GP(void, 0x140396920), tmp);
        FnAssignLambda(fn2, 0, GB_G(gt::enet::StdFunctionManager, 0x140c35f58),
                       GB_GP(void, 0x14039a400), tmp);
        FnAssignLambda(fn3, 0, GB_G(gt::enet::StdFunctionManager, 0x140c35f60),
                       GB_GP(void, 0x140396670), tmp);
        FnAssignLambda(fn4, 0, GB_G(gt::enet::StdFunctionManager, 0x140c35f68),
                       GB_GP(void, 0x14039a470), tmp);
        FnAssignLambda(fn5, 0, GB_G(gt::enet::StdFunctionManager, 0x140c35f70),
                       GB_GP(void, 0x140396930), tmp);
        FnAssignLambda(fn6, 0, GB_G(gt::enet::StdFunctionManager, 0x140c35f78),
                       GB_GP(void, 0x140396720), tmp);
        tmpGuard.armed = false;
    }
    if (!fn1->manager || !fn2->manager || !fn3->manager || !fn4->manager || !fn5->manager ||
        !fn6->manager) {
        void* e = sub_140af2120(16);
        auto eg = MakeGuard([&] { sub_140af2410(e); });
        sub_140ac6080(e, GB_GP(const char, 0x140c33d18));  // "NetAvatar construction owners unavailable"
        eg.armed = false;
        sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
    }
    using TraceFn = void (*)(void*, char*, void*);
    auto Trace = [&](char c) {
        char ch = c;
        reinterpret_cast<TraceFn>(fn7->invoker)(fn7, &ch, avatar);
    };
    if (fn7->manager) {
        Trace('B');
        if (fn1->manager == nullptr) sub_140b99cb0();
    }
    reinterpret_cast<void (*)(void*, void*)>(fn1->invoker)(fn1, avatar);
    sub_14073e880(avatar, V[1]);

    static constexpr std::uint32_t kIds1[6] = {0xc0, 0xd0, 0x144, 0x154, 0x164, 0x17c};
    static constexpr std::uint32_t kIds2[6] = {0xbc, 0xcc, 0x140, 0x150, 0x160, 0x178};
    const float kRandLo = GB_G(float, 0x140c35ea8);  // 3.0f
    const float kRandHi = GB_G(float, 0x140c35eac);  // 29384.0f
    const float kHalf = GB_G(float, 0x140c35f00);    // 0.5f
    auto Bits = [](float f) {
        std::uint32_t u;
        std::memcpy(&u, &f, 4);
        return u;
    };
    for (int i = 0; i != 6; ++i) {
        sub_14078f310(avatar, kIds1[i], 0);
        if (i == 2) {
            sub_14073e880(avatar + 0x10c, 0);
            sub_14073e880(avatar + 0x110, 0);
            sub_14073e880(avatar + 0x114, V[3]);
            *F<std::uint8_t*>(avatar, 0x2810) = 0;
            F<std::uint64_t>(avatar, 0x2818) = 0;
        }
        float x = sub_14075f560(S, kRandLo, kRandHi);
        std::uint32_t id = kIds2[i];
        float hx = x * kHalf;
        sub_14078f310(avatar, id + 0xc, Bits(x));
        sub_14078f310(avatar, id, Bits(hx));
        sub_14078f310(avatar, id + 0x8, Bits(x));
    }
    for (const std::uint32_t* p = GB_GP(const std::uint32_t, 0x140c35878);
         p != GB_GP(const std::uint32_t, 0x140c35884); ++p)
        sub_14078f310(avatar, *p, V[3]);
    sub_14073e880(avatar + 0x1d0, 0);
    sub_14073e880(avatar + 0x1d4, 0);

    const std::uint64_t q2e70 = GB_G(std::uint64_t, 0x140c35e70);
    auto ResetBlock2800 = [&] {
        F<std::uint32_t>(avatar, 0x2800) = 0;
        for (int k = 0; k < 4; ++k) F<std::uint32_t>(avatar, 0x27e8 + 4 * k) = 0xffffffffu;
        F<std::uint64_t>(avatar, 0x2804) = 0;
        F<std::uint64_t>(avatar, 0x27f8) = q2e70;
        F<std::uint64_t>(avatar, 0x1f0) = 0;
        F<std::uint64_t>(avatar, 0x1f8) = 0;
        F<std::uint32_t>(avatar, 0x210) = 0;
        F<std::uint64_t>(avatar, 0x200) = 0;
        F<std::uint64_t>(avatar, 0x208) = 0;
    };
    auto Reset214 = [&] {
        F<std::uint32_t>(avatar, 0x27d0) = 0xffffffffu;
        for (int k = 0; k < 4; ++k) F<std::uint32_t>(avatar, 0x27d4 + 4 * k) = 0;
        F<std::uint32_t>(avatar, 0x27e4) = 0;
    };
    auto Reset218 = [&] {
        sub_14073e880(avatar + 0x214, V[2]);
        sub_14073e880(avatar + 0x218, 0xffffffffu);
        for (int k = 0; k < 4; ++k) F<std::uint32_t>(avatar, 0x21c + 4 * k) = 0;
        F<std::uint16_t>(avatar, 0x22c) = 0;
    };
    if (fn7->manager == nullptr) {
        ResetBlock2800();
        Reset214();
        Reset218();
    } else {
        Trace('A');
        ResetBlock2800();
        if (fn7->manager == nullptr) {
            Reset214();
            Reset218();
        } else {
            Trace('D');
            Reset214();
            gt::enet::StdFunctionManager m7 = fn7->manager;
            Reset218();
            if (m7) Trace('R');
        }
    }

    F<std::uint32_t>(avatar, 0x1580) = V[0] + 0x230;
    {
        auto tmpGuard = MakeGuard([&] { DestroyFn(tmp); });
        FnCopyAssign(reinterpret_cast<RawStdFunction*>(avatar + 0x1500), fnA, tmp);
        FnCopyAssign(reinterpret_cast<RawStdFunction*>(avatar + 0x1520), fnB, tmp);
        FnCopyAssign(reinterpret_cast<RawStdFunction*>(avatar + 0x1540), fnC, tmp);
        tmpGuard.armed = false;
    }
    if (F<void*>(S, 0x60) == nullptr) {
        void* p = sub_140af2030(0xc0);
        {
            auto pg = MakeGuard([&] { sub_140af1ff0(p, 0xc0); });
            sub_1407db920(p, avatar + 0x15c0, avatar + 0x1500);
            pg.armed = false;
        }
        void* old = F<void*>(avatar, 0x15b0);
        F<void*>(avatar, 0x15b0) = p;
        if (old) {
            sub_140af1ff0(old, 0xc0);
            p = F<void*>(avatar, 0x15b0);
        }
        F<void*>(avatar, 0x15b8) = p;
    } else {
        sub_1407db920(scratch, avatar + 0x15c0, avatar + 0x1500);
        char* dst = F<char*>(S, 0x60);
        void* old = F<void*>(avatar, 0x15b0);
        gb255b_memcpy(dst, scratch, 0xbc);
        F<void*>(avatar, 0x15b8) = dst;
        F<void*>(avatar, 0x15b0) = nullptr;
        if (old) sub_140af1ff0(old, 0xc0);
    }

    F<std::uint8_t>(avatar, 0x13b0) = 0;
    sub_14073e880(avatar + 0x134, 0);
    sub_14073e880(avatar + 0x13b4, 0);
    sub_14073e880(avatar + 0x13b8, 0);
    sub_14073e880(avatar + 0x13a8, 0);
    sub_14073e880(avatar + 0x13ac, 0xffffffffu);
    sub_14073e880(avatar + 0x194, 0x3f800000u);
    sub_14073e880(avatar + 0x198, 0x3f800000u);
    F<std::uint8_t>(avatar, 0xdc) = 0;

    if (fn2->manager == nullptr) sub_140b99cb0();
    std::uint64_t slot = reinterpret_cast<std::uint64_t (*)(void*)>(fn2->invoker)(fn2);
    if (fn3->manager == nullptr) sub_140b99cb0();
    std::uint32_t r3 = reinterpret_cast<std::uint32_t (*)(void*, void*)>(fn3->invoker)(fn3, &slot);
    std::memcpy(&slot, &r3, 4);
    if (fn4->manager == nullptr) sub_140b99cb0();
    std::uint32_t r4 = reinterpret_cast<std::uint32_t (*)(void*, void*)>(fn4->invoker)(fn4, &slot);
    std::uint32_t nine_k = 9000;
    std::memcpy(&slot, &nine_k, 4);
    if (fn5->manager == nullptr) sub_140b99cb0();
    std::uint32_t r5 = reinterpret_cast<std::uint32_t (*)(void*, void*)>(fn5->invoker)(fn5, &slot);
    sub_14073e880(avatar + 0x13a0, r4 + r5 + 0x7d0);
    for (const std::uint32_t* p = GB_GP(const std::uint32_t, 0x140c35860);
         p != GB_GP(const std::uint32_t, 0x140c35874); ++p)
        sub_14078f310(avatar, *p, 0);
    F<std::uint8_t>(avatar, 0x139) = 0;
    F<std::uint16_t>(avatar, 0x1b9) = 0xffff;
    sub_14073e880(avatar + 0xa0, 0);
    sub_14073e880(avatar + 0x13a4, 0);
    F<std::uint8_t>(avatar, 0xbb) = 0;
    F<std::uint16_t>(avatar, 0xb9) = 0;
    sub_14073e880(avatar + 0x90, 0);
    F<std::uint8_t>(avatar, 0xf8) = 0;
    sub_14073e880(avatar + 0xec, 0);
    if (fn6->manager == nullptr) sub_140b99cb0();
    const float* m = reinterpret_cast<const float* (*)(void*)>(fn6->invoker)(fn6);

    // physics block: copy of avatar[0..0x200) in a {data[0x200], ptr} scratch
    gb255b_memset(scratch, 0, 0x208);
    gb255b_memcpy(scratch, avatar, 0x200);
    char* L = reinterpret_cast<char*>(scratch);
    auto O = [&]() -> char* {
        char* p = F<char*>(L, 0x200);
        return p ? p : L;
    };
    auto GetF = [](const void* p) {
        std::uint32_t u = sub_14073e870(p);
        float f;
        std::memcpy(&f, &u, 4);
        return f;
    };
    auto SetF = [&](void* p, float f) { sub_14073e880(p, Bits(f)); };
    const float kZero = 0.0f;
    const float c1000 = GB_G(float, 0x140c35f40);
    const float c250 = GB_G(float, 0x140c35f44);
    const float c1200 = GB_G(float, 0x140c35f48);
    {
        float x = GetF(L + 0xc8);
        F<float>(L, 0xc4) = x + kZero;
        F<float>(L, 0xbc) = x * kHalf + kZero;
        x = GetF(L + 0xd8);
        F<float>(L, 0xd4) = x + kZero;
        F<float>(L, 0xcc) = x * kHalf + kZero;
        x = GetF(L + 0x14c);
        SetF(L + 0x140, x * kHalf + c1000);
        SetF(O() + 0x148, x + c1000);
    }
    {
        char* o = O();
        float w = GetF(o + 0x16c);
        float hw = w * kHalf;
        float t = c250 + hw;
        SetF(o + 0x160, t);
        SetF(O() + 0x168, w + c250);
        SetF(O() + 0x170, (t - hw) * kHalf);
    }
    {
        char* o = O();
        float v = GetF(o + 0x15c);
        SetF(o + 0x150, v * kHalf + c1200);
        SetF(O() + 0x158, v + c1200);
    }
    F<std::uint8_t>(O(), 0x174) = 0;
    {
        float hm = m[3] * kHalf;
        char* o = O();
        float base = m[0] - hm;
        float v = GetF(o + 0x184);
        SetF(o + 0x178, kHalf * v + base);
        SetF(O() + 0x180, base + v);
    }
    {
        char* o = O();
        static constexpr std::uint32_t kCopy[] = {0xbc,  0xc4,  0xcc,  0xd4,  0x140, 0x148,
                                                  0x150, 0x158, 0x160, 0x168, 0x170, 0x178};
        for (std::uint32_t off : kCopy) F<std::uint32_t>(avatar, off) = F<std::uint32_t>(o, off);
        std::uint32_t v180 = F<std::uint32_t>(o, 0x180);
        F<std::uint8_t>(avatar, 0xb8) = 1;
        F<std::uint32_t>(avatar, 0x180) = v180;
    }
    sub_14073e880(avatar + 0x1a4, 0);
    F<std::uint8_t>(avatar, 0x108) = 0;
    sub_14073e880(avatar + 0xf0, 0);
    sub_14073e880(avatar + 0xf4, 0);
    sub_14073e880(avatar + 0xac, 0xffffffffu);
    sub_14073e880(avatar + 0xb0, 0xffffffffu);
    F<std::uint8_t>(avatar, 0xdd) = 0;
    F<std::uint8_t>(avatar, 0xf9) = 0;
    sub_14073e880(avatar + 0x100, 0);
    sub_14073e880(avatar + 0xfc, 0);
    sub_14073e880(avatar + 0x104, 0xffffffffu);
    sub_14073e880(avatar + 0xe4, 0);
    sub_14073e880(avatar + 0xe8, 0);
    F<std::uint8_t>(avatar, 0x11e) = 0;
    F<std::uint16_t>(avatar, 0x11c) = 0;
    sub_14073e880(avatar + 0x120, 0);
    sub_14073e880(avatar + 0x124, 0);
    sub_14073e880(avatar + 0x12c, 0);
    F<std::uint8_t>(avatar, 0x138) = 0;
    F<std::uint8_t>(avatar, 0x174) = 0;
    sub_14073e880(avatar + 0x13c, 0);
    F<std::uint8_t>(avatar, 0x19c) = 0;
    sub_14073e880(avatar + 0xa8, 0);
    sub_14073e880(avatar + 0xb4, 0);
    F<std::uint8_t>(avatar, 0x13a) = 0;
    sub_14073e880(avatar + 0x1a8, 0xffffffffu);
    for (const std::uint32_t* p = GB_GP(const std::uint32_t, 0x140c35848);
         p != GB_GP(const std::uint32_t, 0x140c35854); ++p) {
        std::uint32_t id = *p;
        if (fn7->manager) Trace('S');
        std::uint64_t off = static_cast<std::uint64_t>(id) << 5;
        *F<std::uint8_t*>(avatar, off + 0x2810) = 0;
        std::uint32_t v3 = V[3];
        F<std::uint64_t>(avatar, off + 0x2818) = 0;
        std::uint64_t dst = 0x190;
        if (id != 3) dst = static_cast<std::uint64_t>(id != 1) * 4 + 0x188;
        F<std::uint32_t>(avatar, dst) = v3;
    }
    sub_14073e880(avatar + 0x1ec, 0);
    F<std::uint16_t>(avatar, 0x1e8) = 0;
    for (const std::uint32_t* p = GB_GP(const std::uint32_t, 0x140c35830);
         p != GB_GP(const std::uint32_t, 0x140c35848); ++p)
        sub_14078f310(avatar, *p, 0);
    if (fn7->manager) Trace('X');

    // default-constructed state temporary (rsp+0xd0..0x280)
    alignas(16) unsigned char T[0x1b0];
    auto At = [&](std::uint64_t rsp_off) { return T + (rsp_off - 0xd0); };
    void* list160 = At(0x160);
    void* list230 = At(0x230);
    void* list250 = At(0x250);
    F<std::uint64_t>(At(0x170), 0) = 0;
    F<void*>(At(0x160), 0) = list160;
    F<void*>(At(0x168), 0) = list160;
    F<std::uint64_t>(At(0x1e0), 0) = 0xffffffffull;
    F<std::uint64_t>(At(0x1e8), 0) = 0xffffffffull;
    F<void*>(At(0x230), 0) = list230;
    F<void*>(At(0x238), 0) = list230;
    F<std::uint16_t>(At(0x190), 0) = 3;
    F<void*>(At(0x250), 0) = list250;
    F<void*>(At(0x258), 0) = list250;
    F<std::uint64_t>(At(0x248), 0) = 0xffffffffull;
    F<std::uint64_t>(At(0x188), 0) = 0;
    F<void*>(At(0x1a8), 0) = At(0x1b8);
    F<std::uint8_t>(At(0x1b8), 0) = 0;
    F<std::uint64_t>(At(0x1b0), 0) = 0;
    F<std::uint64_t>(At(0x1d8), 0) = 0;
    F<std::uint64_t>(At(0x1f0), 0) = 0;
    F<std::uint64_t>(At(0x1f8), 0) = 0;
    F<std::uint64_t>(At(0x240), 0) = 0;
    F<std::uint64_t>(At(0x260), 0) = 0;
    F<std::uint64_t>(At(0x268), 0) = 0;
    F<std::uint32_t>(At(0x270), 0) = 0;
    F<std::uint64_t>(At(0x278), 0) = 0;
    F<std::uint64_t>(At(0x138), 0) = 0;
    gb255b_memset(At(0x178), 0, 0x10);
    gb255b_memset(At(0x194), 0, 0x10);
    gb255b_memset(At(0x1c8), 0, 0x10);
    gb255b_memset(At(0x200), 0, 0x30);
    gb255b_memset(At(0xd9), 0, 0x50);
    F<std::uint8_t>(At(0xd8), 0) = 1;
    for (int k = 0; k < 4; ++k) F<std::uint32_t>(avatar, 0x27e8 + 4 * k) = 0xffffffffu;
    F<std::uint64_t>(avatar, 0x27f8) = q2e70;
    F<std::uint32_t>(avatar, 0x2800) = 0;
    F<void*>(At(0xd0), 0) = list160;
    F<std::uint64_t>(avatar, 0x2804) = 0;
    F<std::uint32_t>(avatar, 0x210) = 0;
    gb255b_memset(avatar + 0x1f0, 0, 0x10);
    gb255b_memset(avatar + 0x200, 0, 0x10);
    F<std::uint64_t>(At(0x130), 0) = 0;
    gb255b_memset(At(0xe0), 0, 0x10);
    gb255b_memset(At(0x100), 0, 0x10);
    gb255b_memset(At(0x120), 0, 0x10);
    sub_14073e880(avatar + 0x10f0, 0);
    sub_14073e880(avatar + 0x10f4, 0);
    sub_14073e880(avatar + 0x1cc, 0);
    F<std::uint8_t>(avatar, 0x1b8) = 0;
    sub_14073e880(avatar + 0x1b4, 0);
    sub_14073e880(avatar + 0x1b0, 0);
    sub_14073e880(avatar + 0x1ac, 0);

    // ~temporary
    sub_140001e00(At(0xe0));
    for (char* n = F<char*>(At(0x250), 0); n != list250;) {
        char* next = F<char*>(n, 0);
        sub_140af1ff0(n, 0x30);
        n = next;
    }
    for (char* n = F<char*>(At(0x230), 0); n != list230;) {
        char* next = F<char*>(n, 0);
        InlineDispose(n + 0x18);
        sub_140af1ff0(n, 0x38);
        n = next;
    }
    {
        char* end = F<char*>(At(0x1d0), 0);
        char* e = F<char*>(At(0x1c8), 0);
        if (end != e) {
            for (; e != end; e += 0xf8) {
                if (char* vb = F<char*>(e, 0xa8)) sub_140af1ff0(vb, F<char*>(e, 0xb8) - vb);
                InlineDispose(e + 0x80);
                InlineDispose(e + 0x60);
                if (char* c = F<char*>(e, 0x50)) SpRelease(c);
                if (char* c = F<char*>(e, 0x40)) SpRelease(c);
                if (char* c = F<char*>(e, 0x30)) SpRelease(c);
            }
            e = F<char*>(At(0x1c8), 0);
        }
        if (e) sub_140af1ff0(e, F<char*>(At(0x1d8), 0) - e);
    }
    InlineDispose(At(0x1a8));
    for (char* n = F<char*>(At(0x160), 0); n != list160;) {
        char* next = F<char*>(n, 0);
        sub_140af1ff0(n, 0x18);
        n = next;
    }

    bundleGuard.armed = false;
    paramsGuard.armed = false;
    DestroyFn(fn7);
    DestroyFn(fn6);
    DestroyFn(fn5);
    DestroyFn(fn4);
    DestroyFn(fn3);
    DestroyFn(fn2);
    DestroyFn(fn1);
    DestroyFn(fnC);
    DestroyFn(fnB);
    DestroyFn(fnA);
    DestroyFn(params + 0x30);
    DestroyFn(params + 0x10);
}


// ---------------------------------------------------------------------------
// 0x1403956c0: NetAvatar construction / physics self test.  Creates the
// component through make_shared (control block 0x28d0 bytes, object at +0x10),
// runs ConstructNetAvatar (0x140393730) and NativePhysicsStartup
// (0x140392700) with recording lambdas, drives one simulation step through the
// objects built by sub_140795fe0 and checks the resulting fields.  Returns
// `ebp` (callers test `al`): 0, the byte at state+0x51, or on success the low
// half of the address of control block +0x13b8 with the low byte set to 1.
std::uint32_t NetAvatarPhysicsCheck() {
    alignas(16) unsigned char v115[0x15e0];  // rsp+0xc00
    alignas(16) unsigned char v114[0x350];   // rsp+0x8b0
    alignas(16) unsigned char L[0x208];      // rsp+0x6a0 {data[0x200], ptr}
    alignas(16) unsigned char v95[0x1e0];    // rsp+0x4c0
    alignas(16) unsigned char v83[0x1a0];    // rsp+0x320
    alignas(16) unsigned char v81[0xd0];     // rsp+0x250
    alignas(16) unsigned char state[0xc0];   // rsp+0x190
    alignas(16) unsigned char owners[0x60];  // rsp+0x130
    alignas(16) unsigned char v64[0x58];     // rsp+0xd0
    alignas(16) unsigned char v63[0x28];     // rsp+0xa0
    alignas(16) unsigned char tmp80[0x10];   // rsp+0x80
    std::uint32_t v60[2];                    // rsp+0x60
    void* v61[2];                            // rsp+0x68
    std::int32_t counter;                    // rsp+0x4c
    void* sp[2];                             // rsp+0x50 shared_ptr<component>

    char* cb = static_cast<char*>(sub_140af2030(0x28d0));
    F<std::uint64_t>(cb, 0x8) = 0x100000001ull;
    F<char*>(cb, 0x0) = GB_G(char*, 0x140d090d0) + 0x10;
    unsigned char* obj = reinterpret_cast<unsigned char*>(cb + 0x10);
    InitComponent(obj, 0);
    sp[1] = cb;
    sp[0] = obj;
    auto cbGuard = MakeGuard([&] { sub_1400057b0(cb); });

    gb255b_memset(state, 0, 0xc0);
    const float one = GB_G(float, 0x140c35f80);  // 1.0f
    for (int k = 0; k < 4; ++k) F<float>(state, 0xac + 4 * k) = one;
    counter = 0;
    F<std::uint32_t>(state, 0x2c) = 0xffffffffu;
    F<std::uint32_t>(state, 0x8c) = 0x40400000u;
    gb255b_memset(owners, 0, 0x40);
    F<void*>(owners, 0x40) = &counter;
    F<std::uint64_t>(owners, 0x48) = 0;
    F<void*>(owners, 0x50) = GB_G(void*, 0x140c35f88);  // manager (0x1403967e0)
    F<void*>(owners, 0x58) = GB_GP(void, 0x1403967a0);   // invoker
    auto ownersGuard = MakeGuard([&] { sub_140001e00(owners); });

    sub_140393730(obj, state, 0x21000000, owners);

    std::uint32_t ret = 0;
    if (counter == 7 && F<void*>(cb, 0x15c8) == state && F<void*>(cb, 0x15c0) == nullptr &&
        F<void*>(cb, 0x28c0) != nullptr && F<void*>(cb, 0x1598) != nullptr &&
        (ret = F<std::uint8_t>(state, 0x51)) != 0) {
        sub_140038760(v114);
        auto v114Guard = MakeGuard([&] { sub_1400370c0(v114); });
        {
            void* sp2[2];  // rsp+0x6a0 (shared_ptr copy)
            sp2[0] = obj;
            sub_140077e00(&sp2[1], &sp[1]);
            {
                auto sp2Guard = MakeGuard([&] {
                    if (sp2[1]) sub_1400057b0(sp2[1]);
                });
                sub_140795fe0(v115, v114, sp2, 0x21000230, 0x21000000);
                sp2Guard.armed = false;
            }
            if (sp2[1]) sub_1400057b0(sp2[1]);
        }
        auto v115Guard = MakeGuard([&] { sub_140253b60(v115); });
        gb255b_memset(L, 0, 0x200);
        F<void*>(L, 0x200) = obj;
        v60[0] = 0;
        v60[1] = 0;
        v61[0] = &v60[0];
        v61[1] = &v60[1];
        gb255b_memset(v64, 0, 0x30);
        F<std::uint64_t>(v64, 0x30) = 0;
        F<void*>(v64, 0x38) = v64;
        F<std::uint64_t>(v64, 0x40) = 0;
        F<std::uint64_t>(v64, 0x48) = 0;
        F<std::uint64_t>(v64, 0x50) = 0;
        auto vecGuard = MakeGuard([&] {
            if (char* b = F<char*>(v64, 0x40)) sub_140af1ff0(b, F<char*>(v64, 0x50) - b);
        });
        sub_14073e880(v64 + 0x14, 0x12345);
        F<std::uint8_t>(F<char*>(v64, 0x38), 0x2) = 0x81;
        F<std::uint8_t>(F<char*>(v64, 0x38), 0x3) = 0x82;
        for (const std::uint32_t* p = GB_GP(const std::uint32_t, 0x140c35800);
             p != GB_GP(const std::uint32_t, 0x140c35828); p += 2) {
            std::uint32_t val = p[1];
            std::uint32_t off = p[0];
            sub_14073e880(F<char*>(v64, 0x38) + off, val);
        }
        {
            RawStdFunction fn;  // rsp+0x4c0
            fn.storage[0] = reinterpret_cast<std::uint64_t>(&v60[0]);
            fn.storage[1] = 0;
            fn.manager = GB_G(gt::enet::StdFunctionManager, 0x140c35f90);  // 0x14038c250
            fn.invoker = GB_GP(void, 0x14038c210);
            {
                auto fg = MakeGuard([&] { DestroyFn(&fn); });
                sub_140392700(obj, v64, &fn);
                fg.armed = false;
            }
            DestroyFn(&fn);
        }
        bool ok1 = false;
        if (sub_14078f2a0(L, 0x12c) == 0x12345 && *static_cast<std::int32_t*>(v61[0]) == 2 &&
            *static_cast<std::int32_t*>(v61[1]) == 1) {
            std::uint32_t u = sub_14078f2a0(L, 0x170);
            float f;
            std::memcpy(&f, &u, 4);
            ok1 = f == GB_G(float, 0x140c35ee0);  // 0.01f
        }
        if (!ok1) {
            ret = 0;
        } else {
            gb255b_memset(v63, 0, 0x28);
            sub_14073e880(v63, 0x51bb18);
            sub_14073e880(v63, 0x51bb3c);
            {
                const std::uint32_t* t = GB_G(const std::uint32_t*, 0x140d04400);
                for (const std::uint32_t* p = t; p != t + 7; ++p) sub_14073e880(v63 + *p, 0);
            }
            gb255b_memset(v83, 0, 0x80);
            F<std::uint32_t>(v83, 0x80) = 0;
            sub_140791ac0(v81, v83);
            // VariantList-like block at rsp+0x4c0 (final state of the inlined init)
            gb255b_memset(v95, 0, 0xbc);  // 0x4c0..0x57b
            F<std::uint16_t>(v95, 0x0) = 0xbb64;
            F<std::uint8_t>(v95, 0x2) = 0x51;
            F<std::uint64_t>(v95, 0xc0) = 0;           // 0x580
            gb255b_memset(v95 + 0xc8, 0, 0x30);        // 0x588..0x5b7
            F<std::uint64_t>(v95, 0xf8) = 0;           // 0x5b8
            F<void*>(v95, 0x100) = v95 + 0xc8;         // 0x5c0 = &0x588
            F<std::uint64_t>(v95, 0x108) = 0;
            gb255b_memset(v95 + 0x110, 0, 0x40);       // 0x5d0..0x60f
            F<std::uint64_t>(v95, 0x150) = 0;          // 0x610
            F<void*>(v95, 0x158) = v95 + 0x120;        // 0x618 = &0x5e0
            F<std::uint64_t>(v95, 0x160) = 0;
            gb255b_memset(v95 + 0x168, 0, 0x40);       // 0x628..0x667
            F<std::uint64_t>(v95, 0x1a8) = 0;          // 0x668
            F<void*>(v95, 0x1b0) = v95 + 0x178;        // 0x670 = &0x638
            F<std::uint64_t>(v95, 0x1b8) = 0;
            gb255b_memset(v95 + 0x1c0, 0, 0x10);       // 0x680..0x68f
            F<std::uint64_t>(v95, 0x1d0) = 0;          // 0x690
            F<std::uint16_t>(v95, 0x1d8) = 0;          // 0x698
            auto v95Guard = MakeGuard([&] { sub_1400386f0(v95); });

            sub_14073e880(cb + 0xfc, 0x21001500);
            sub_14073e880(v63 + 0x4, 0x21000000);
            sub_14073e880(cb + 0x104, 0x21001600);
            sub_14073e880(v81 + 0x78, 0x21000000);
            sub_14073e880(cb + 0x100, 0x21001700);
            sub_14073e880(v95 + 0x4, 0x21000000);
            if (sub_14073e870(cb + 0xfc) != 0x21001500 || sub_14073e870(cb + 0x104) != 0x21001600 ||
                sub_14073e870(cb + 0x100) != 0x21001700 || sub_14073e870(v63 + 0x4) != 0x21000000 ||
                sub_14073e870(v81 + 0x78) != 0x21000000 || sub_14073e870(v95 + 0x4) != 0x21000000) {
                ret = 0;
            } else {
                void* m830 = GB_G(void*, 0x140c35f98);  // 0x140396830
                void* i820 = GB_GP(void, 0x140396820);
                {
                    RawStdFunction* fn = reinterpret_cast<RawStdFunction*>(v83);
                    fn->storage[0] = 0;
                    fn->storage[1] = 0;
                    fn->manager = GB_G(gt::enet::StdFunctionManager, 0x140c35fa0);  // 0x14038c220
                    fn->invoker = GB_GP(void, 0x140b7f12f);
                    {
                        auto fg = MakeGuard([&] { DestroyFn(fn); });
                        sub_140392700(obj, v64, fn);
                        fg.armed = false;
                    }
                    DestroyFn(fn);
                }
                std::uint32_t saved13b0 = sub_14073e870(cb + 0x13b0);
                sub_14073e880(cb + 0x13b8, 0x2a);
                sub_140790f70(v115);
                sub_14073e880(cb + 0x100, 0);
                char* rec = F<char*>(cb, 0x27d0);
                F<std::uint8_t>(cb, 0xc8) = 1;
                F<std::uint8_t>(cb, 0x149) = 0;
                F<std::uint8_t>(cb, 0x12c) = 1;
                if (rec == nullptr) rec = cb + 0x15d0;
                gb255b_memset(tmp80, 0, 0x10);
                F<std::uint8_t>(rec, 0xe24) = 7;
                for (int k = 0; k < 10; ++k) {
                    gb255b_memset(v83 + k * 0x20, 0, 0x18);
                    F<std::uint64_t>(v83, k * 0x20 + 0x18) = 0;
                }
                F<std::uint64_t>(v83, 0x140) = 0;
                F<std::uint64_t>(v83, 0x148) = 0;
                F<void*>(v83, 0x150) = m830;
                F<void*>(v83, 0x158) = i820;
                reinterpret_cast<void (*)(void*, const void*, int)>(m830)(tmp80, v83 + 0x140, 2);
                F<void*>(v83, 0x170) = m830;
                F<void*>(v83, 0x178) = i820;
                F<std::uint64_t>(v83, 0x160) = F<std::uint64_t>(tmp80, 0x0);
                F<std::uint64_t>(v83, 0x168) = F<std::uint64_t>(tmp80, 0x8);
                F<std::uint64_t>(v83, 0x180) = 0;
                F<std::uint64_t>(v83, 0x188) = 0;
                F<void*>(v83, 0x190) = GB_G(void*, 0x140c35fa8);  // 0x140396870
                F<void*>(v83, 0x198) = GB_GP(void, 0x140396860);
                auto v83Guard = MakeGuard([&] { sub_1401b0230(v83); });

                std::uint32_t wbits = sub_14078f2a0(L, 0xd8);
                const float* r1 = GB_G(const float*, 0x140d050c0);
                float r1x = r1[0];
                float r1w = r1[3];
                sub_1407909a0(v115, v83);
                sub_140790f70(v115);
                ret = 0;
                auto Fl = [](std::uint32_t u) {
                    float f;
                    std::memcpy(&f, &u, 4);
                    return f;
                };
                const float kHalf = GB_G(float, 0x140c35f00);
                if (counter == 7 && F<void*>(v115, 0x1488) == state &&
                    F<void*>(v115, 0x1470) == cb + 0x15d0 && sub_14073e870(cb + 0xb8) == 1 &&
                    (F<std::uint8_t>(cb, 0xc8) | F<std::uint8_t>(state, 0x74)) == 0 &&
                    F<std::uint8_t>(state, 0x90) == 2) {
                    float base = r1x - r1w * kHalf;
                    float w = Fl(wbits);
                    if (w * kHalf + base == Fl(sub_14078f2a0(L, 0xcc)) &&
                        base + w == Fl(sub_14078f2a0(L, 0xd4)) &&
                        saved13b0 == sub_14073e870(cb + 0x13b0) &&
                        sub_14073e870(cb + 0x13b8) == 0x2a) {
                        float s = Fl(sub_14078f2a0(L, 0x140));
                        float t = Fl(sub_14078f2a0(L, 0x14c));
                        if (t * kHalf + GB_G(float, 0x140c35f40) == s) {
                            float a = Fl(sub_14078f2a0(L, 0x160));
                            float b = Fl(sub_14078f2a0(L, 0x16c));
                            const float* r2 = GB_G(const float*, 0x140d04fb0);
                            float x = r2[0] - r2[3] * kHalf + kHalf * b;
                            if (x == a)
                                ret = (static_cast<std::uint32_t>(
                                           reinterpret_cast<std::uintptr_t>(cb + 0x13b8)) &
                                       ~0xffu) |
                                      1u;
                        }
                    }
                }
                v83Guard.armed = false;
                sub_1401b0230(v83);
            }
            v95Guard.armed = false;
            sub_1400386f0(v95);
        }
        vecGuard.armed = false;
        if (char* b = F<char*>(v64, 0x40)) sub_140af1ff0(b, F<char*>(v64, 0x50) - b);
        v115Guard.armed = false;
        sub_140253b60(v115);
        v114Guard.armed = false;
        sub_1400370c0(v114);
    } else {
        ret = 0;
    }
    ownersGuard.armed = false;
    cbGuard.armed = false;
    DestroyFn(owners + 0x40);
    DestroyFn(owners + 0x20);
    DestroyFn(owners + 0x00);
    sub_1400057b0(cb);
    return ret;
}

}  // namespace gt::enet

GB_HOOK(0x1403905e0, gt::enet::ConstructorCheck)
GB_HOOK(0x140390d90, gt::enet::SetupSDKAvatarCheck)
GB_HOOK(0x140392700, gt::enet::NativePhysicsStartup)
GB_HOOK(0x140393730, gt::enet::ConstructNetAvatar)
GB_HOOK(0x1403956c0, gt::enet::NetAvatarPhysicsCheck)
