// Batch gt-0287 (index 286): functions at 0x14041b180..0x14041d2d0.
//
// Helpers of the native pet-battle self-tests: std::function managers and
// invokers of their lambdas, a test packet builder ("Alpha Dummy" /
// "Beta Dummy" teams), the six-callback reset that precedes the
// "Native pet battle render: FAIL %s" log, and a few map lookups.
// Translated from text/chunks/140417e70.asm (Hex-Rays used as a hint only).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// Original lambda managers whose destroy op the reset routine treats as no-op.
void sub_140805ad0();
void sub_140805b10();
void sub_140805b90();
void sub_140805bd0();
void sub_140805c10();

void* sub_140af2030(std::uint64_t size);                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);         // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                 // __cxa_allocate_exception
void sub_140af2410(void* e);                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* msg);            // std::logic_error::logic_error(const char*)
void sub_140aa5e20();                                    // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a80(const char* what);       // std::__throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);   // std::__throw_out_of_range_fmt
void sub_140ad2440(void* dst, const void* src);          // std::string::_M_assign
void sub_14073e880(void* p, std::uint32_t v);            // *(u32*)p = v
void sub_14016d9a0(void* vec, std::uint8_t b);           // vector<u8>::_M_realloc_append
void sub_14016d420(void* vec, void* pos, const void* first, const void* last);  // vector<u8> range insert
void* sub_1407bf750(void* result, void* fn);
std::uint64_t sub_140305160(const char* fmt, ...);       // log
}

namespace gt::testharness {

namespace {

// libstdc++ std::function layout: _Any_data storage[16], _M_manager, _M_invoker.
struct FnSlot {
    std::uint64_t storage[2];
    void* manager;
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

using ManagerFn = std::uint64_t (*)(void* dest, void* src, int op);

// std::vector<unsigned char> as laid out by GCC.
struct ByteVec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(sizeof(ByteVec) == 0x18);

// Inline vector<u8>::push_back; the slow path is the original realloc_append
// (the original also inlines it in some places, with identical behaviour).
inline void PushByte(ByteVec* v, std::uint8_t b) {
    if (v->end == v->cap) {
        sub_14016d9a0(v, b);
    } else {
        *v->end = b;
        ++v->end;
    }
}

inline void PushU32(ByteVec* v, std::uint32_t x) {
    PushByte(v, static_cast<std::uint8_t>(x));
    PushByte(v, static_cast<std::uint8_t>(x >> 8));
    PushByte(v, static_cast<std::uint8_t>(x >> 16));
    PushByte(v, static_cast<std::uint8_t>(x >> 24));
}

// throw std::logic_error(msg): allocate, construct (freeing the exception if
// the constructor throws), __cxa_throw.
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    struct FreeOnUnwind {
        void* e;
        ~FreeOnUnwind() {
            if (e != nullptr) sub_140af2410(e);
        }
    } guard{e};
    sub_140aa5ba0(e, msg);
    guard.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Manager of a locally stored lambda: op 0 typeinfo, op 1 functor address,
// op 2 copy N bytes, other ops nothing.
template <int N>
inline bool LocalLambdaManager(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, N);
    }
    return false;
}

// Manager of an empty lambda: op 0 typeinfo, op 1 functor address.
inline bool EmptyLambdaManager(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// Reset one std::function member to empty: the old target is moved into a
// temporary which is destroyed unless its manager is `skip`.
inline void ResetSlot(FnSlot* slot, void* skip) {
    FnSlot tmp;
    tmp.storage[0] = slot->storage[0];
    tmp.storage[1] = slot->storage[1];
    void* old_manager = slot->manager;
    tmp.manager = old_manager;
    tmp.invoker = slot->invoker;
    slot->storage[0] = 0;
    slot->storage[1] = 0;
    slot->manager = nullptr;
    slot->invoker = nullptr;
    if (old_manager != nullptr && old_manager != skip) {
        reinterpret_cast<ManagerFn>(old_manager)(&tmp, &tmp, 3);
    }
}

}  // namespace

// 0x14041b180 .. 0x14041b1e0: empty lambda bodies (`ret`); not hooked: build
// --check rejects them (1 byte before the next function).
void sub_14041b180() {}
void sub_14041b190() {}
void sub_14041b1a0() {}
void sub_14041b1b0() {}
void sub_14041b1c0() {}
void sub_14041b1d0() {}
void sub_14041b1e0() {}

// 0x14041b1f0: lambda {owner*, avatar*}: map<int, T*> at owner+0x1b18,
// key avatar[+0x188]; returns node->value[+0x15c8] - 0x230, or 0 if absent.
std::int32_t sub_14041b1f0(void* const* functor) {
    std::uint8_t* owner = static_cast<std::uint8_t*>(functor[0]);
    std::uint8_t* node = GB_FIELD(std::uint8_t*, owner, 0x1b20);
    if (node == nullptr) return 0;
    std::uint8_t* header = owner + 0x1b18;
    std::uint8_t* best = header;
    std::int32_t key = GB_FIELD(std::int32_t, functor[1], 0x188);
    while (node != nullptr) {
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = GB_FIELD(std::uint8_t*, node, 0x18);
        } else {
            best = node;
            node = GB_FIELD(std::uint8_t*, node, 0x10);
        }
    }
    if (best == header) return 0;
    if (key < GB_FIELD(std::int32_t, best, 0x20)) return 0;
    return GB_FIELD(std::int32_t, GB_FIELD(void*, best, 0x28), 0x15c8) - 0x230;
}

// Lambda managers (op 0 typeinfo, 1 address, 2 copy).
bool sub_14041b260(void** d, void* s, int op) { return LocalLambdaManager<16>(d, s, op, GB_GP(void, 0x140c4e2b0)); }
bool sub_14041b2b0(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e2a0)); }
bool sub_14041b2f0(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e290)); }
bool sub_14041b330(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e280)); }
bool sub_14041b370(void** d, void* s, int op) { return LocalLambdaManager<16>(d, s, op, GB_G(void*, 0x140d06cc0)); }
bool sub_14041b3b0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_G(void*, 0x140d06c40)); }
bool sub_14041b3e0(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_G(void*, 0x140d06ca0)); }
bool sub_14041b450(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e270)); }
bool sub_14041b4b0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e260)); }
bool sub_14041b4e0(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_G(void*, 0x140d06c90)); }
bool sub_14041b520(void** d, void* s, int op) { return LocalLambdaManager<16>(d, s, op, GB_G(void*, 0x140d06c20)); }
bool sub_14041b560(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e250)); }
bool sub_14041b5a0(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e240)); }
bool sub_14041b5e0(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e230)); }
bool sub_14041b630(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_G(void*, 0x140d06cd0)); }
bool sub_14041b720(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e220)); }
bool sub_14041b760(void** d, void* s, int op) { return LocalLambdaManager<8>(d, s, op, GB_GP(void, 0x140c4e210)); }

// 0x14041b2a0 / 0x14041b590 / 0x14041b620: invoker returning the captured value.
void* sub_14041b2a0(void* const* functor) { return functor[0]; }
void* sub_14041b590(void* const* functor) { return functor[0]; }
void* sub_14041b620(void* const* functor) { return functor[0]; }

// 0x14041b420: (float)(int)((float)*p * x) * K, p = int* at 0x140d099a0.
float sub_14041b420(void* /*functor*/, const float* x) {
    float t = static_cast<float>(*GB_G(const std::int32_t*, 0x140d099a0)) * *x;
    std::int32_t i = static_cast<std::int32_t>(t);
    return static_cast<float>(i) * GB_G(const float, 0x140c4e4f8);
}

// 0x14041b480: (float)(int)((float)*p * x) / K, p = int* at 0x140d099b0.
float sub_14041b480(void* /*functor*/, const float* x) {
    float t = static_cast<float>(*GB_G(const std::int32_t*, 0x140d099b0)) * *x;
    std::int32_t i = static_cast<std::int32_t>(t);
    return static_cast<float>(i) / GB_G(const float, 0x140c4e4fc);
}

// 0x14041b670: lambda {owner*}(u32 id, int w, int h): map<u32, T*> at
// owner[+0x1900]+0x388; stores (float)w,(float)h at +0x7c and
// v24/w, v24/h at +0x74/+0x78.  A missing key dereferences null+0x24.
std::int32_t sub_14041b670(void* const* functor, const std::uint32_t* id, const std::int32_t* w,
                           const std::int32_t* h) {
    std::int32_t wv = *w;
    std::int32_t hv = *h;
    std::uint32_t key = *id;
    std::uint8_t* m = GB_FIELD(std::uint8_t*, functor[0], 0x1900);
    std::uint8_t* header = m + 0x388;
    std::uint8_t* node = GB_FIELD(std::uint8_t*, m, 0x390);
    if (node != nullptr) {
        std::uint8_t* best = header;
        while (node != nullptr) {
            if (GB_FIELD(std::uint32_t, node, 0x20) < key) {
                node = GB_FIELD(std::uint8_t*, node, 0x18);
            } else {
                best = node;
                node = GB_FIELD(std::uint8_t*, node, 0x10);
            }
        }
        if (best != header && !(key < GB_FIELD(std::uint32_t, best, 0x20))) {
            std::uint8_t* o = GB_FIELD(std::uint8_t*, best, 0x28);
            std::int32_t v = GB_FIELD(std::int32_t, o, 0x24);
            float fw = static_cast<float>(wv);
            float fh = static_cast<float>(hv);
            float f2[2] = {fw, fh};
            std::memcpy(o + 0x7c, f2, 8);
            GB_FIELD(std::int32_t, o, 0x74) = v / wv;
            std::int32_t r = v / hv;
            GB_FIELD(std::int32_t, o, 0x78) = r;
            return r;
        }
    }
    // Original: load from absolute address 0x24 followed by ud2.
    (void)*reinterpret_cast<volatile std::uint32_t*>(std::uintptr_t{0x24});
    __builtin_trap();
}

// 0x14041b7a0: manager of a heap-stored, trivially copyable 0x38-byte lambda.
bool sub_14041b7a0(void** dest, void* const* src, int op) {
    switch (op) {
        case 0:
            *dest = GB_GP(void, 0x140c4e420);
            break;
        case 1:
            *dest = *src;
            break;
        case 2: {
            const void* from = *src;
            void* p = sub_140af2030(0x38);
            std::memcpy(p, from, 0x38);
            *dest = p;
            break;
        }
        case 3:
            if (*dest != nullptr) sub_140af1ff0(*dest, 0x38);
            break;
        default:
            break;
    }
    return false;
}

// 0x14041b840: lambda {obj*, out*}: *out = obj's std::function at +0x130 ()
// (12-byte result); throws logic_error when it is empty.  Returns out.
void* sub_14041b840(void* const* functor) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(functor[0]);
    if (GB_FIELD(void*, obj, 0x140) == nullptr) {
        ThrowLogicError(GB_GP(const char, 0x140c4b7c0));
    }
    std::uint8_t* out = static_cast<std::uint8_t*>(functor[1]);
    alignas(8) std::uint8_t ret[16];
    using Invoker = void (*)(void* result, void* any);
    GB_FIELD(Invoker, obj, 0x148)(ret, obj + 0x130);
    std::uint64_t a;
    std::uint32_t b;
    std::memcpy(&a, ret, 8);
    std::memcpy(&b, ret + 8, 4);
    GB_FIELD(std::uint64_t, out, 0) = a;
    GB_FIELD(std::uint32_t, out, 8) = b;
    return functor[1];
}

// 0x14041b8d0: lambda {owner***}(u32 token, float scale): font token lookup
// ("battle HUD font token owner unavailable") returning (float)rec->s16[+0x12]
// * scale.  Uses the optional resolver callback at 0x140d04f50.
float sub_14041b8d0(void* const* const* const* functor, const std::uint32_t* token, const float* scale) {
    std::uint32_t id = *token;
    float s = *scale;
    std::uint8_t* base = static_cast<std::uint8_t*>(***functor);
    if (!(id > 0x100001f7u) || base == nullptr) {
        ThrowLogicError(GB_GP(const char, 0x140c4b7f0));
    }
    std::uint32_t rel = id - 0x100001f8u;
    std::uint32_t chk = rel * 0xc7e3f1f9u;
    chk = (chk >> 2) | (chk << 30);
    if (chk > 0xe07038u) {
        ThrowLogicError(GB_GP(const char, 0x140c4b7f0));
    }
    std::uint8_t* table = base + 0x2c0;
    std::uint32_t index = rel / 0x124u;
    *GB_G(void**, 0x140d04f40) = table;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    using Resolver = std::uint8_t* (*)(std::uint32_t, void*, int, void*);
    Resolver cb = *GB_G(Resolver*, 0x140d04f50);
    std::uint8_t* rec = nullptr;
    if (cb != nullptr) {
        rec = cb(index, table, 3, *GB_G(void**, 0x140d04ea0));
    }
    if (rec == nullptr) {
        rec = table;
        if (rel < 0x36cu) rec = table + static_cast<std::uint64_t>(index) * 0x1a8;
    }
    return static_cast<float>(GB_FIELD(std::int16_t, rec, 0x12)) * s;
}

// 0x14041ba00: packet header constructor (0x58 bytes, byte payload vector at
// +0x40, self pointer at +0x38).
void* sub_14041ba00(std::uint8_t* p, std::uint8_t a2, std::uint8_t a3, std::uint8_t a4, std::uint8_t a5,
                    std::uint8_t a6) {
    std::memset(p, 0, 16);
    p[3] = a2;
    std::memset(p + 0x10, 0, 16);
    p[0x14] = a5;
    std::memset(p + 0x20, 0, 16);
    GB_FIELD(std::uint16_t, p, 0x2c) = 0x2c2c;
    GB_FIELD(std::uint64_t, p, 0x30) = 0;
    GB_FIELD(void*, p, 0x38) = p;
    GB_FIELD(std::uint64_t, p, 0x40) = 0;
    GB_FIELD(std::uint64_t, p, 0x48) = 0;
    GB_FIELD(std::uint64_t, p, 0x50) = 0;
    p[0] = 0x21;
    p[4] = a3;
    p[8] = a4;
    p[0x30] = a6;
    return p;
}

// 0x14041ba60: builds the pet-battle test packet: two teams ("Alpha Dummy",
// "Beta Dummy"), each with two pets ("First Pet", "Second Pet") whose item id
// comes from (*a2[1])[pet_index] (296-byte elements), then 90 zero bytes.
void* sub_14041ba60(std::uint8_t* pkt, void* const* ctx, std::uint32_t a3, std::uint64_t pet_index) {
    std::memset(pkt, 0, 16);
    GB_FIELD(std::uint64_t, pkt, 0x40) = 0;
    GB_FIELD(std::uint64_t, pkt, 0x48) = 0;
    GB_FIELD(std::uint64_t, pkt, 0x50) = 0;
    GB_FIELD(std::uint64_t, pkt, 0x30) = 0;
    GB_FIELD(std::uint32_t, pkt, 0) = 0x1000021;
    GB_FIELD(void*, pkt, 0x38) = pkt;
    std::memset(pkt + 0x10, 0, 16);
    std::memset(pkt + 0x20, 0, 16);
    sub_14073e880(pkt + 0xc, 8);
    sub_14073e880(GB_FIELD(std::uint8_t*, pkt, 0x38) + 0x2c, a3);

    ByteVec* vec = reinterpret_cast<ByteVec*>(pkt + 0x40);
    // Landing pad of the original: free the payload vector, then resume.
    struct FreeVecOnUnwind {
        ByteVec* v;
        bool armed;
        ~FreeVecOnUnwind() {
            if (armed && v->begin != nullptr) {
                sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
            }
        }
    } guard{vec, true};

    PushByte(vec, 0);
    PushByte(vec, 0);
    PushByte(vec, 0);
    PushByte(vec, 0);

    for (std::uint32_t team = 0;; ++team) {
        const char* team_name = team == 0 ? GB_GP(const char, 0x140c4b818)   // "Alpha Dummy"
                                          : GB_GP(const char, 0x140c4b824);  // "Beta Dummy"
        std::uint64_t len = team == 0 ? 11 : 10;
        if (team != 0) pet_index += 2;
        {
            char buf[16];
            for (std::uint32_t i = 0; i < (len & 0x3f); ++i) buf[i] = team_name[i];
            buf[len] = 0;
            PushByte(vec, static_cast<std::uint8_t>(len));
            PushByte(vec, static_cast<std::uint8_t>(len >> 8));
            sub_14016d420(vec, vec->end, buf, buf + len);
        }
        std::uint32_t team_id;
        if (team != 0) {
            team_id = GB_FIELD(std::uint32_t, ctx[0], 0x188);
        } else {
            team_id = 0xffffffffu;
        }
        PushU32(vec, team_id);
        PushByte(vec, 3);
        PushByte(vec, 0xe);
        PushByte(vec, static_cast<std::uint8_t>(team));
        PushByte(vec, 0);
        PushByte(vec, 0xde);
        PushByte(vec, 0xc0);

        std::uint64_t idx = pet_index;
        std::uint32_t base = (team << 4) + 0x3000;
        for (std::uint32_t pet = 0;; ++pet) {
            const char* pet_name = pet == 0 ? GB_GP(const char, 0x140c4b83a)   // "First Pet"
                                            : GB_GP(const char, 0x140c4b82f);  // "Second Pet"
            std::uint64_t plen = pet == 0 ? 9 : 10;
            if (pet != 0) {
                ++idx;
                ++base;
            }
            {
                char buf[16];
                for (std::uint32_t i = 0; i < (plen & 0x3f); ++i) buf[i] = pet_name[i];
                buf[plen] = 0;
                PushByte(vec, static_cast<std::uint8_t>(plen));
                PushByte(vec, static_cast<std::uint8_t>(plen >> 8));
                sub_14016d420(vec, vec->end, buf, buf + plen);
            }
            std::uint32_t vals[8];
            vals[0] = base - 0x2000;
            vals[1] = base - 0x1000;
            std::uint8_t* const* items = static_cast<std::uint8_t* const*>(ctx[1]);
            std::uint8_t* ibegin = items[0];
            std::uint64_t count =
                static_cast<std::uint64_t>((items[1] - ibegin) >> 3) * 0x14c1bacf914c1badull;
            if (idx >= count) {
                sub_140b99ad0(GB_GP(const char, 0x140c4b848), idx, count);
            }
            vals[2] = GB_FIELD(std::uint32_t, ibegin, idx * 0x128);
            vals[3] = base;
            vals[4] = base + 0x1000;
            vals[5] = base + 0x2000;
            vals[6] = base + 0x3000;
            vals[7] = base + 0x4000;
            for (std::uint32_t k = 0; k < 8; ++k) PushU32(vec, vals[k]);
            if (pet == 1) break;
        }
        for (int i = 10; i != 0; --i) {
            for (int j = 0; j < 9; ++j) PushByte(vec, 0);
        }
        if (team == 1) break;
    }
    guard.armed = false;
    std::uint32_t size = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(vec->end)) -
                         static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(vec->begin));
    sub_14073e880(GB_FIELD(std::uint8_t*, pkt, 0x38) + 0x34, size);
    return pkt;
}

// 0x14041cc90: clears flag +0xab0, resets the six std::function members at
// +0x9f0..+0xab0 to empty, then logs "Native pet battle render: FAIL %s".
std::uint64_t sub_14041cc90(std::uint8_t* self, const char* reason) {
    FnSlot* slots = reinterpret_cast<FnSlot*>(self + 0x9f0);
    self[0xab0] = 0;
    ResetSlot(&slots[0], reinterpret_cast<void*>(&sub_140805ad0));
    ResetSlot(&slots[1], reinterpret_cast<void*>(&sub_140805b10));
    ResetSlot(&slots[2], nullptr);
    ResetSlot(&slots[3], reinterpret_cast<void*>(&sub_140805b90));
    ResetSlot(&slots[4], reinterpret_cast<void*>(&sub_140805bd0));
    ResetSlot(&slots[5], reinterpret_cast<void*>(&sub_140805c10));
    return sub_140305160(GB_GP(const char, 0x140c4b8b0), reason);
}

// 0x14041d1d0: moves the std::function at `fn` into a temporary, passes it to
// 0x1407bf750, destroys the result, the temporary and `fn`.
std::uint64_t sub_14041d1d0(FnSlot* fn) {
    FnSlot tmp;
    tmp.invoker = fn->invoker;
    void* m = fn->manager;
    tmp.manager = nullptr;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    if (m != nullptr) {
        tmp.storage[0] = fn->storage[0];
        tmp.storage[1] = fn->storage[1];
        tmp.manager = m;
        fn->manager = nullptr;
        fn->invoker = nullptr;
    }
    FnSlot result;
    sub_1407bf750(&result, &tmp);
    if (result.manager != nullptr) {
        reinterpret_cast<ManagerFn>(result.manager)(&result, &result, 3);
    }
    if (tmp.manager != nullptr) {
        reinterpret_cast<ManagerFn>(tmp.manager)(&tmp, &tmp, 3);
    }
    void* fm = fn->manager;
    if (fm == nullptr) return 0;
    return reinterpret_cast<ManagerFn>(fm)(fn, fn, 3);
}

// 0x14041d270: lambda body {dst*, u8, u8, std::string, u32, u32}: copies the
// captured values into dst (+0, +1, string at +8, +0x28, +0x2c), then
// destroys the captured string.
void sub_14041d270(std::uint8_t* c) {
    std::uint8_t* dst = GB_FIELD(std::uint8_t*, c, 0);
    dst[0] = c[8];
    dst[1] = c[9];
    sub_140ad2440(dst + 8, c + 0x10);
    std::uint32_t v30 = GB_FIELD(std::uint32_t, c, 0x30);
    char* sp = GB_FIELD(char*, c, 0x10);
    GB_FIELD(std::uint32_t, dst, 0x28) = v30;
    GB_FIELD(std::uint32_t, dst, 0x2c) = GB_FIELD(std::uint32_t, c, 0x34);
    if (sp != reinterpret_cast<char*>(c + 0x20)) {
        sub_140af1ff0(sp, GB_FIELD(std::uint64_t, c, 0x20) + 1);
    }
}

// 0x14041d2d0: map<u32, T*>::at on owner+0xf68 ("map::at").
void* sub_14041d2d0(void* const* functor, const std::uint32_t* key_p) {
    std::uint8_t* owner = static_cast<std::uint8_t*>(functor[0]);
    std::uint8_t* node = GB_FIELD(std::uint8_t*, owner, 0xf70);
    if (node != nullptr) {
        std::uint8_t* header = owner + 0xf68;
        std::uint32_t key = *key_p;
        std::uint8_t* best = header;
        while (node != nullptr) {
            if (GB_FIELD(std::uint32_t, node, 0x20) < key) {
                node = GB_FIELD(std::uint8_t*, node, 0x18);
            } else {
                best = node;
                node = GB_FIELD(std::uint8_t*, node, 0x10);
            }
        }
        if (best != header && !(key < GB_FIELD(std::uint32_t, best, 0x20))) {
            return GB_FIELD(void*, best, 0x28);
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140c4b8d2));
}

}  // namespace gt::testharness

GB_HOOK(0x14041b1f0, gt::testharness::sub_14041b1f0)
GB_HOOK(0x14041b260, gt::testharness::sub_14041b260)
GB_HOOK(0x14041b2a0, gt::testharness::sub_14041b2a0)
GB_HOOK(0x14041b2b0, gt::testharness::sub_14041b2b0)
GB_HOOK(0x14041b2f0, gt::testharness::sub_14041b2f0)
GB_HOOK(0x14041b330, gt::testharness::sub_14041b330)
GB_HOOK(0x14041b370, gt::testharness::sub_14041b370)
GB_HOOK(0x14041b3b0, gt::testharness::sub_14041b3b0)
GB_HOOK(0x14041b3e0, gt::testharness::sub_14041b3e0)
GB_HOOK(0x14041b420, gt::testharness::sub_14041b420)
GB_HOOK(0x14041b450, gt::testharness::sub_14041b450)
GB_HOOK(0x14041b480, gt::testharness::sub_14041b480)
GB_HOOK(0x14041b4b0, gt::testharness::sub_14041b4b0)
GB_HOOK(0x14041b4e0, gt::testharness::sub_14041b4e0)
GB_HOOK(0x14041b520, gt::testharness::sub_14041b520)
GB_HOOK(0x14041b560, gt::testharness::sub_14041b560)
GB_HOOK(0x14041b590, gt::testharness::sub_14041b590)
GB_HOOK(0x14041b5a0, gt::testharness::sub_14041b5a0)
GB_HOOK(0x14041b5e0, gt::testharness::sub_14041b5e0)
GB_HOOK(0x14041b620, gt::testharness::sub_14041b620)
GB_HOOK(0x14041b630, gt::testharness::sub_14041b630)
GB_HOOK(0x14041b670, gt::testharness::sub_14041b670)
GB_HOOK(0x14041b720, gt::testharness::sub_14041b720)
GB_HOOK(0x14041b760, gt::testharness::sub_14041b760)
GB_HOOK(0x14041b7a0, gt::testharness::sub_14041b7a0)
GB_HOOK(0x14041b840, gt::testharness::sub_14041b840)
GB_HOOK(0x14041b8d0, gt::testharness::sub_14041b8d0)
GB_HOOK(0x14041ba00, gt::testharness::sub_14041ba00)
GB_HOOK(0x14041ba60, gt::testharness::sub_14041ba60)
GB_HOOK(0x14041cc90, gt::testharness::sub_14041cc90)
GB_HOOK(0x14041d1d0, gt::testharness::sub_14041d1d0)
GB_HOOK(0x14041d270, gt::testharness::sub_14041d270)
GB_HOOK(0x14041d2d0, gt::testharness::sub_14041d2d0)
