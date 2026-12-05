// Batch gt-0255 (index 254): 0x14038f8a0 .. 0x1403967e0.
//
// Converted here:
//  * audio play counter (0x14038f8a0), std::map helpers (_M_get_insert_unique_pos
//    for uint32 / std::string keys, map operator[] instantiations),
//  * a static-guarded integrity table check (0x140392390),
//  * std::function bundle construction / destruction, VariantList lambdas,
//    the 0x115f0-byte lazily created singleton accessors,
//  * NetBase component construction (0x140393600),
//  * std::function _M_manager instances and small lambda bodies.
//
// The very large functions 0x1403905e0, 0x140390d90, 0x140392700, 0x140393730
// and 0x1403956c0 are converted in src/gt/enet/gt-0255_selftests.cpp.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_options.hpp>

using gt::RbNodeBase;
using gt::RbTree;
using gt::RawVector;
using gt::enet::RawString;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                       // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                       // __cxa_allocate_exception
void sub_140af2410(void* e);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                 // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                   // ~logic_error
int sub_140af2500(void* guard);                                // __cxa_guard_acquire
void sub_140af2630(void* guard);                               // __cxa_guard_release
int sub_140001460(void (*fn)());                               // atexit wrapper

void sub_140acf650(void* str);                                 // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);                // string::_M_assign

RbNodeBase* sub_140aec1b0(RbNodeBase* n);                      // _Rb_tree_decrement
RbNodeBase* sub_140aec260(RbNodeBase* n);                      // _Rb_tree_increment
void sub_140aecde0(bool insert_left, RbNodeBase* node, RbNodeBase* p, RbNodeBase* header);  // insert_and_rebalance

void* sub_14030d300();                                         // audio manager
void* sub_1402464e0(void* tree, void* hint, const std::uint32_t* const* key);  // _M_emplace_hint_unique
void* sub_14009cc70(void* vec, const void* value);             // vector<uint32>::_M_realloc_append
void sub_1400111d0(void* obj);                                 // singleton ctor (0x115f0 bytes)
char* sub_140008d50();                                         // singleton getter
void sub_1405eb320(void* obj);                                 // NetBase component ctor
void sub_140077ce0(void* counted);                             // sp_counted_base release (last use)
void sub_14038f260();                                          // atexit dtor of the 0x140392390 table

void sub_14038d770();
void sub_14038d800();
}
int gb255_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");

namespace gt::enet {
namespace {

template <class T>
inline T& At(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline RbNodeBase* Header(RbTree* t) { return reinterpret_cast<RbNodeBase*>(&t->header); }

template <class K>
inline K NodeKey(const RbNodeBase* n) {
    return *reinterpret_cast<const K*>(reinterpret_cast<const char*>(n) + 0x20);
}

struct InsertPos {
    RbNodeBase* first;
    RbNodeBase* second;
};

// _Rb_tree::_M_get_insert_unique_pos for scalar keys.
template <class K>
InsertPos GetInsertUniquePos(RbTree* t, K k) {
    RbNodeBase* x = static_cast<RbNodeBase*>(t->header.parent);
    RbNodeBase* y = Header(t);
    bool comp = true;
    while (x) {
        y = x;
        comp = k < NodeKey<K>(x);
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == t->header.left) return {nullptr, y};
        j = sub_140aec1b0(j);
    }
    if (NodeKey<K>(j) < k) return {nullptr, y};
    return {j, nullptr};
}

// _Rb_tree::_M_get_insert_hint_unique_pos for scalar keys.
template <class K>
InsertPos GetInsertHintUniquePos(RbTree* t, RbNodeBase* pos, K k) {
    if (pos == Header(t)) {
        if (t->header.node_count > 0 &&
            NodeKey<K>(static_cast<RbNodeBase*>(t->header.right)) < k)
            return {nullptr, static_cast<RbNodeBase*>(t->header.right)};
        return GetInsertUniquePos<K>(t, k);
    }
    if (k < NodeKey<K>(pos)) {
        if (pos == t->header.left) return {pos, pos};
        RbNodeBase* before = sub_140aec1b0(pos);
        if (NodeKey<K>(before) < k) {
            if (before->right == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos<K>(t, k);
    }
    if (NodeKey<K>(pos) < k) {
        if (pos == t->header.right) return {nullptr, pos};
        RbNodeBase* after = sub_140aec260(pos);
        if (k < NodeKey<K>(after)) {
            if (pos->right == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos<K>(t, k);
    }
    return {pos, nullptr};
}

// lower_bound on a scalar-key map.
template <class K>
RbNodeBase* LowerBound(RbTree* t, K k) {
    RbNodeBase* x = static_cast<RbNodeBase*>(t->header.parent);
    RbNodeBase* y = Header(t);
    while (x) {
        if (NodeKey<K>(x) < k) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    return y;
}

// map<K, V>::operator[] body (node size 0x30, value at +0x28) as inlined in
// the original: lower_bound, then _M_emplace_hint_unique.
template <class K, class InitValue>
RbNodeBase* MapSubscript(RbTree* t, K k, InitValue init) {
    RbNodeBase* it = LowerBound<K>(t, k);
    if (it != Header(t) && !(k < NodeKey<K>(it))) return it;
    RbNodeBase* node = static_cast<RbNodeBase*>(sub_140af2030(0x30));
    At<K>(node, 0x20) = k;
    init(node);
    InsertPos res = GetInsertHintUniquePos<K>(t, it, k);
    if (res.second) {
        bool left = res.first != nullptr || res.second == Header(t) || k < NodeKey<K>(res.second);
        sub_140aecde0(left, node, res.second, Header(t));
        ++t->header.node_count;
        return node;
    }
    sub_140af1ff0(node, 0x30);
    return res.first;
}

// std::string three-way compare (libstdc++ _S_compare clamp).
int CompareStr(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = alen;
    if (blen <= alen) n = blen;
    if (n != 0) {
        int r = gb255_memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000ll) return -0x7fffffff - 1;
    return static_cast<int>(d);
}

struct DisposeGuard {
    RawString* s;
    bool armed;
    ~DisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct DeleteGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~DeleteGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    ExcGuard g{e, true};
    sub_140aa5ba0(e, what);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

void** SingletonSlot() { return GB_G(void**, 0x140d04b70); }

// Shared lazy creation of the 0x115f0-byte singleton (inlined in each accessor).
char* CreateSingleton() {
    void* o = sub_140af2030(0x115f0);
    DeleteGuard g{o, 0x115f0, true};
    sub_1400111d0(o);
    g.armed = false;
    *SingletonSlot() = o;
    return static_cast<char*>(o);
}

}  // namespace

// 0x14038f8a0: play a sound through the audio manager (slot 0x20), count the
// request and remember the name; requests ending in "audio/ch_start.wav" are
// counted separately (and whether they played).
std::uint32_t PlayCountedSound(char** self, RawString* name) {
    void* mgr = sub_14030d300();
    using PlayFn = std::int32_t (*)(void*, RawString*, std::int32_t, std::int32_t, std::int32_t,
                                    std::int32_t);
    PlayFn fn = GB_VCALL(std::int32_t(void*, RawString*, std::int32_t, std::int32_t,
                                      std::int32_t, std::int32_t),
                         mgr, 0x20);
    RawString s;
    s.p = s.buf;
    sub_1400883a0(&s, name->p, name->n);
    std::uint32_t played;
    {
        DisposeGuard g{&s, true};
        if (reinterpret_cast<void*>(fn) == GB_GP(void, 0x1405c0240))
            played = 0;
        else
            played = static_cast<std::uint32_t>(fn(mgr, &s, 0, 0, 0, 0));
        g.armed = false;
    }
    if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    char* obj = *self;
    ++At<std::uint32_t>(obj, 0xcd0);
    sub_140ad2440(obj + 0xce0, name);
    At<std::uint32_t>(*self, 0xcd4) = played;

    std::uint64_t cap = 18;
    s.p = s.buf;
    char* p = sub_140ad2550(&s, &cap, 0);
    std::uint64_t len = cap;
    s.p = p;
    s.cap = cap;
    std::memcpy(p, "audio/ch_start.wav", 18);
    s.p[len] = 0;
    std::uint64_t nlen = name->n;
    s.n = len;
    char* sp = s.p;
    if (nlen >= len && (len == 0 || gb255_memcmp(name->p + (nlen - len), sp, len) == 0)) {
        char* o = *self;
        ++At<std::uint32_t>(o, 0xcc8);
        if (played != 0) ++At<std::uint32_t>(o, 0xccc);
    }
    if (sp != s.buf) sub_140af1ff0(sp, s.cap + 1);
    return played;
}

// 0x14038fa20: map<uint32, unique_ptr<std::string>> at (*self)+0x30: throws
// when the key already exists, otherwise stores a copy of text.
void StorePhysicsString(char** self, const std::uint32_t* key, const RawString* text) {
    std::uint32_t k = *key;
    {
        RbTree* t = reinterpret_cast<RbTree*>(*self + 0x30);
        RbNodeBase* it = LowerBound<std::uint32_t>(t, k);
        if (it != Header(t) && !(k < NodeKey<std::uint32_t>(it)))
            ThrowLogicError(GB_GP(const char, 0x140c33bf2));  // "physics string owner reused"
    }
    const char* src = text->p;
    std::uint64_t srclen = text->n;
    RawString* str = static_cast<RawString*>(sub_140af2030(0x20));
    str->p = str->buf;
    DeleteGuard objg{str, 0x20, true};
    sub_1400883a0(str, src, srclen);
    DisposeGuard datag{str, true};
    RbTree* t = reinterpret_cast<RbTree*>(*self + 0x30);
    RbNodeBase* node = MapSubscript<std::uint32_t>(
        t, k, [](RbNodeBase* n) { At<std::uint64_t>(n, 0x28) = 0; });
    datag.armed = false;
    objg.armed = false;
    RawString* old = At<RawString*>(node, 0x28);
    At<RawString*>(node, 0x28) = str;
    if (old) {
        if (old->p != old->buf) sub_140af1ff0(old->p, old->cap + 1);
        sub_140af1ff0(old, 0x20);
    }
}

// 0x14038fdd0 / 0x14038fff0 / 0x1403900c0: map<uint32, ...>::_M_get_insert_unique_pos.
InsertPos* GetInsertUniquePosU32(InsertPos* out, RbTree* t, std::uint32_t k) {
    *out = GetInsertUniquePos<std::uint32_t>(t, k);
    return out;
}

// 0x14038fea0: map<std::string, ...>::_M_get_insert_unique_pos(key).
InsertPos* GetInsertUniquePosStr(InsertPos* out, RbTree* t, const char* kp, std::uint64_t klen) {
    RbNodeBase* x = static_cast<RbNodeBase*>(t->header.parent);
    RbNodeBase* y = Header(t);
    bool comp = true;
    while (x) {
        y = x;
        comp = CompareStr(kp, klen, At<const char*>(x, 0x20), At<std::uint64_t>(x, 0x28)) < 0;
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == t->header.left) {
            *out = {nullptr, y};
            return out;
        }
        j = sub_140aec1b0(j);
    }
    if (CompareStr(At<const char*>(j, 0x20), At<std::uint64_t>(j, 0x28), kp, klen) < 0)
        *out = {nullptr, y};
    else
        *out = {j, nullptr};
    return out;
}

// 0x140390180: map<uint64, uint32> at +0xc98: [key] = 348*size + 0x6300000;
// then map<uint32, uint64> at +0x330: [that value] = key.  Returns the value.
std::uint32_t RegisterKeyId(char* self, std::uint64_t key) {
    std::uint64_t count = At<std::uint64_t>(self, 0xcc0);
    std::uint32_t id = static_cast<std::uint32_t>(count) * 0x15cu + 0x6300000u;
    std::uint32_t idv = id;
    RbTree* t1 = reinterpret_cast<RbTree*>(self + 0xc98);
    RbNodeBase* n1 = MapSubscript<std::uint64_t>(
        t1, key, [](RbNodeBase* n) { At<std::uint32_t>(n, 0x28) = 0; });
    At<std::uint32_t>(n1, 0x28) = id;
    RbTree* t2 = reinterpret_cast<RbTree*>(self + 0x330);
    RbNodeBase* it = LowerBound<std::uint32_t>(t2, idv);
    if (it == Header(t2) || idv < NodeKey<std::uint32_t>(it)) {
        const std::uint32_t* kp = &idv;
        it = static_cast<RbNodeBase*>(sub_1402464e0(t2, it, &kp));
    }
    At<std::uint64_t>(it, 0x28) = key;
    return idv;
}

// 0x140390570: two std::function objects bound to the same pointer.
RawStdFunction* MakeCallbackPair(RawStdFunction* out, void* ctx) {
    out[0].storage[0] = reinterpret_cast<std::uint64_t>(ctx);
    out[0].storage[1] = 0;
    out[0].manager = GB_G(StdFunctionManager, 0x140c35e60);  // 0x14038bdf0
    out[0].invoker = reinterpret_cast<void*>(&sub_14038d770);
    out[1].storage[0] = reinterpret_cast<std::uint64_t>(ctx);
    out[1].storage[1] = 0;
    out[1].manager = GB_G(StdFunctionManager, 0x140c35e68);  // 0x14038be30
    out[1].invoker = reinterpret_cast<void*>(&sub_14038d800);
    return out;
}

// 0x1403922c0: destroy the seven std::function members at +0x08..+0xc8.
void DestroyCallbackSet(char* self) {
    for (std::uint64_t off = 0xc8;; off -= 0x20) {
        RawStdFunction* f = reinterpret_cast<RawStdFunction*>(self + off);
        if (f->manager) f->manager(f, f, 3);
        if (off == 0x8) break;
    }
}

// 0x140392390: consistency check of a static table (guarded local static at
// the object referenced through 0x140d093d0) and of 21 float records.
std::uint32_t CheckStaticTable() {
    std::uint8_t* guard = GB_G(std::uint8_t*, 0x140d04870);
    char* obj;
    if (*reinterpret_cast<volatile std::uint8_t*>(guard) == 0) {
        int acq = sub_140af2500(guard);
        obj = GB_G(char*, 0x140d093d0);
        if (acq != 0) {
            At<std::uint32_t>(obj, 0x8) = 0;
            At<void*>(obj, 0x20) = obj + 0x8;
            At<std::uint64_t>(obj, 0x28) = 0;
            At<void*>(obj, 0x50) = obj + 0x38;
            At<std::uint64_t>(obj, 0x40) = 0;
            At<void*>(obj, 0x48) = obj + 0x38;
            At<std::uint32_t>(obj, 0x38) = 0;
            At<std::uint64_t>(obj, 0x58) = 0;
            At<std::uint64_t>(obj, 0x70) = 0;
            At<std::uint8_t>(obj, 0x78) = 0;
            At<std::uint32_t>(obj, 0x7c) = 0;
            At<std::uint64_t>(obj, 0x10) = 0;
            At<void*>(obj, 0x18) = obj + 0x8;
            At<std::uint64_t>(obj, 0x60) = 0;
            At<std::uint64_t>(obj, 0x68) = 0;
            sub_140001460(&sub_14038f260);
            sub_140af2630(guard);
        }
    }
    obj = GB_G(char*, 0x140d093d0);
    std::uint32_t* expect = static_cast<std::uint32_t*>(sub_140af2030(0x30));
    std::memcpy(expect, GB_GP(const void, 0x140c35eb0), 0x30);
    std::uint32_t result = At<std::uint8_t>(obj, 0x78);
    if (result != 0) {
        result = 0;
        do {
            if (At<std::int32_t>(obj, 0x7c) != 0x15) break;
            if (*GB_G(std::uint8_t*, 0x140d05170) != 1) break;
            if (At<std::uint64_t>(obj, 0x28) != 3) break;
            if (At<std::uint64_t>(obj, 0x58) != 3) break;
            std::uint32_t* b = At<std::uint32_t*>(obj, 0x60);
            std::uint32_t* e = At<std::uint32_t*>(obj, 0x68);
            if (reinterpret_cast<char*>(e) - reinterpret_cast<char*>(b) != 0x30) break;
            bool ok = true;
            for (std::uint32_t* q = expect; b != e; b += 2, q += 2) {
                if (b[0] != q[0] || b[1] != q[1]) {
                    ok = false;
                    break;
                }
            }
            if (!ok) break;
            RbNodeBase* hdr = reinterpret_cast<RbNodeBase*>(obj + 0x38);
            RbNodeBase* n = At<RbNodeBase*>(obj, 0x48);
            for (; n != hdr; n = sub_140aec260(n)) {
                RawString* s = At<RawString*>(n, 0x28);
                if (s->n != 5) break;
                if (*reinterpret_cast<const std::uint32_t*>(s->p) != 0x696c6f73u) break;  // "soli"
                if (s->p[4] != 'd') break;
            }
            if (n != hdr) break;
            const float* recs[20] = {
                GB_G(const float*, 0x140d050d0), GB_G(const float*, 0x140d050e0),
                GB_G(const float*, 0x140d04dd0), GB_G(const float*, 0x140d050f0),
                GB_G(const float*, 0x140d055b0), GB_G(const float*, 0x140d04f80),
                GB_G(const float*, 0x140d050c0), GB_G(const float*, 0x140d05150),
                GB_G(const float*, 0x140d05120), GB_G(const float*, 0x140d05130),
                GB_G(const float*, 0x140d05240), GB_G(const float*, 0x140d05110),
                GB_G(const float*, 0x140d05230), GB_G(const float*, 0x140d05180),
                GB_G(const float*, 0x140d05190), GB_G(const float*, 0x140d05080),
                GB_G(const float*, 0x140d04fb0), GB_G(const float*, 0x140d04f70),
                GB_G(const float*, 0x140d05160), GB_G(const float*, 0x140d05260),
            };
            int i = 0;
            for (; i < 20; ++i) {
                const float* r = recs[i];
                if (!(r[1] == 0.0f)) break;
                float v = r[3];
                if (3.0f > v) break;
                if (v > 29384.0f) break;
            }
            if (i != 20) break;
            const float* last = GB_G(const float*, 0x140d05250);
            if (!(last[1] == 0.0f)) break;
            float v = last[3];
            if (!(v >= 3.0f)) break;
            result = 29384.0f >= v;
        } while (false);
    }
    sub_140af1ff0(expect, 0x30);
    return result;
}

// 0x140393100: VariantList callback lambda: push the bound uint32 when the
// passed object matches the bound one.
void* PushBoundIdIfOwner(char** cap, void** obj) {
    char* p = *cap;
    if (*obj != At<void*>(p, 0x8)) ThrowLogicError(GB_GP(const char, 0x140c33ccd));  // "avatar callback VariantList"
    RawVector<std::uint32_t>* v = At<RawVector<std::uint32_t>*>(p, 0x10);
    std::uint32_t* end = v->end;
    if (end == v->end_of_storage) return sub_14009cc70(v, p);
    std::uint32_t* ne = end + 1;
    ne[-1] = At<std::uint32_t>(p, 0);
    v->end = ne;
    return ne;
}

namespace {
inline void* PushConst(RawVector<std::uint32_t>* v, std::uint32_t value) {
    std::uint32_t tmp = value;
    std::uint32_t* end = v->end;
    if (end == v->end_of_storage) return sub_14009cc70(v, &tmp);
    *end = value;
    v->end = end + 1;
    return end + 1;
}
}  // namespace

// 0x1403931a0 / 0x1403931e0: lambdas pushing a constant into a captured vector<uint32>.
void* PushZero(RawVector<std::uint32_t>** cap) { return PushConst(*cap, 0); }
void* PushTwo(RawVector<std::uint32_t>** cap) { return PushConst(*cap, 2); }

// 0x140393220 / 0x1403932f0 / 0x140393350: lazily create the singleton, return its slot.
void** EnsureSingleton() {
    if (*SingletonSlot() != nullptr) return SingletonSlot();
    CreateSingleton();
    return SingletonSlot();
}

namespace {
template <std::uint64_t Off>
std::uint32_t SingletonField() {
    char* o = static_cast<char*>(*SingletonSlot());
    if (o == nullptr) o = CreateSingleton();
    return At<std::uint32_t>(o, Off);
}
}  // namespace

// 0x140393280 / 0x140393520: singleton +0x1cc.
std::uint32_t SingletonValue1CC() { return SingletonField<0x1cc>(); }
// 0x1403933b0: singleton +0x1e8.
std::uint32_t SingletonValue1E8() { return SingletonField<0x1e8>(); }
// 0x140393420 / 0x140393590: singleton +0x1d4.
std::uint32_t SingletonValue1D4() { return SingletonField<0x1d4>(); }

// 0x140393490: +0x1cc or +0x1d4 of the 0x140008d50 object depending on the
// singleton's flag at +0x1e4.
std::uint32_t SingletonSelectedValue() {
    char* o = static_cast<char*>(*SingletonSlot());
    if (o == nullptr) o = CreateSingleton();
    if (At<std::uint8_t>(o, 0x1e4) != 0) return At<std::uint32_t>(sub_140008d50(), 0x1cc);
    return At<std::uint32_t>(sub_140008d50(), 0x1d4);
}

// 0x140393600: construct the NetBase component (shared_ptr control block +
// object, 0xa8 bytes) into owner+0x28b0/+0x28b8 and set the component type.
std::uint32_t ConstructNetBaseComponent(const std::uint32_t* id, char* owner) {
    if (At<void*>(owner, 0x28b0) != nullptr)
        ThrowLogicError(GB_GP(const char, 0x140c33cf0));  // "NetBase component already constructed"
    char* cb = static_cast<char*>(sub_140af2030(0xa8));
    At<std::uint64_t>(cb, 0x8) = 0x100000001ull;
    At<void*>(cb, 0) = GB_GP(void, 0x140c35c10);
    {
        DeleteGuard g{cb, 0xa8, true};
        sub_1405eb320(cb + 0x10);
        g.armed = false;
    }
    At<void*>(owner, 0x28b0) = cb + 0x10;
    char* old = At<char*>(owner, 0x28b8);
    At<char*>(owner, 0x28b8) = cb;
    if (old != nullptr) {
        if (At<std::uint64_t>(old, 0x8) == 0x100000001ull) {
            At<std::uint64_t>(old, 0x8) = 0;
            GB_VCALL(void(void*), old, 0x10)(old);
            GB_VCALL(void(void*), old, 0x18)(old);
        } else if (__atomic_sub_fetch(&At<std::int32_t>(old, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(old);
        }
    }
    At<std::uint32_t>(owner, 0x30) = 0x51a7b8;
    std::uint32_t v = *id;
    At<std::uint32_t>(owner, 0x44) = 0;
    At<std::uint32_t>(owner, 0x40) = v;
    return v;
}

// std::function _M_manager instances for locally stored functors.
// 0x140396600 / 0x1403967e0: copyable (op 2 clones the pointer-sized functor).
namespace {
template <std::uint64_t TypeinfoVA>
std::uint64_t ManagerCopy(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TypeinfoVA);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
template <std::uint64_t TypeinfoVA>
std::uint64_t ManagerEmpty(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TypeinfoVA);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
}  // namespace

std::uint64_t Manager_140396600(void** d, void** s, std::int32_t op) { return ManagerCopy<0x140c36760>(d, s, op); }
std::uint64_t Manager_1403967e0(void** d, void** s, std::int32_t op) { return ManagerCopy<0x140c366f0>(d, s, op); }
std::uint64_t Manager_140396640(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c36750>(d, s, op); }
std::uint64_t Manager_140396690(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c36740>(d, s, op); }
std::uint64_t Manager_1403966c0(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c36730>(d, s, op); }
std::uint64_t Manager_1403966f0(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c36720>(d, s, op); }
std::uint64_t Manager_140396730(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c36710>(d, s, op); }
// typeinfo of gt::SetSDKAvatarCharacter(...)::{lambda()#1}
std::uint64_t Manager_140396770(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c36700>(d, s, op); }

// 0x140396670: lambda returning !(object->+0x1e4).
std::uint64_t NotFlag1E4(void* /*functor*/, void** obj) {
    return static_cast<std::uint8_t>(At<std::uint8_t>(*obj, 0x1e4) ^ 1);
}

// 0x140396720 / 0x140396760: return pointers stored at 0x140d05230 / 0x140d04fb0.
void* GetPtr_d05230() { return GB_G(void*, 0x140d05230); }
void* GetPtr_d04fb0() { return GB_G(void*, 0x140d04fb0); }

// 0x1403967a0: lambda: ++*counter, then one step of the 48-bit drand48 LCG
// whose state lives behind 0x140d04bc0; returns state >> 17.
std::uint64_t CountAndRand48(std::uint32_t** cap) {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint32_t* counter = *cap;
    ++*counter;
    std::uint64_t v = (0x5deece66dull * *state + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

}  // namespace gt::enet

GB_HOOK(0x14038f8a0, gt::enet::PlayCountedSound)
GB_HOOK(0x14038fa20, gt::enet::StorePhysicsString)
GB_HOOK(0x14038fdd0, gt::enet::GetInsertUniquePosU32)
GB_HOOK(0x14038fea0, gt::enet::GetInsertUniquePosStr)
GB_HOOK(0x14038fff0, gt::enet::GetInsertUniquePosU32)
GB_HOOK(0x1403900c0, gt::enet::GetInsertUniquePosU32)
GB_HOOK(0x140390180, gt::enet::RegisterKeyId)
GB_HOOK(0x140390570, gt::enet::MakeCallbackPair)
GB_HOOK(0x1403922c0, gt::enet::DestroyCallbackSet)
GB_HOOK(0x140392390, gt::enet::CheckStaticTable)
GB_HOOK(0x140393100, gt::enet::PushBoundIdIfOwner)
GB_HOOK(0x1403931a0, gt::enet::PushZero)
GB_HOOK(0x1403931e0, gt::enet::PushTwo)
GB_HOOK(0x140393220, gt::enet::EnsureSingleton)
GB_HOOK(0x140393280, gt::enet::SingletonValue1CC)
GB_HOOK(0x1403932f0, gt::enet::EnsureSingleton)
GB_HOOK(0x140393350, gt::enet::EnsureSingleton)
GB_HOOK(0x1403933b0, gt::enet::SingletonValue1E8)
GB_HOOK(0x140393420, gt::enet::SingletonValue1D4)
GB_HOOK(0x140393490, gt::enet::SingletonSelectedValue)
GB_HOOK(0x140393520, gt::enet::SingletonValue1CC)
GB_HOOK(0x140393590, gt::enet::SingletonValue1D4)
GB_HOOK(0x140393600, gt::enet::ConstructNetBaseComponent)
GB_HOOK(0x140396600, gt::enet::Manager_140396600)
GB_HOOK(0x140396640, gt::enet::Manager_140396640)
GB_HOOK(0x140396670, gt::enet::NotFlag1E4)
GB_HOOK(0x140396690, gt::enet::Manager_140396690)
GB_HOOK(0x1403966c0, gt::enet::Manager_1403966c0)
GB_HOOK(0x1403966f0, gt::enet::Manager_1403966f0)
GB_HOOK(0x140396720, gt::enet::GetPtr_d05230)
GB_HOOK(0x140396730, gt::enet::Manager_140396730)
GB_HOOK(0x140396760, gt::enet::GetPtr_d04fb0)
GB_HOOK(0x140396770, gt::enet::Manager_140396770)
GB_HOOK(0x1403967a0, gt::enet::CountAndRand48)
GB_HOOK(0x1403967e0, gt::enet::Manager_1403967e0)
