// Batch gt-0119 (index 118, 0x1401f2dc0 .. 0x1401f3c81), "world / tiles /
// rendering". All three functions are tail-called from std::function
// invokers (0x14024f5aa, 0x14024fc4a/5a/6a, 0x1400a6601, 0x14027940f,
// 0x140270117); their return values are unused.
//
//  * 0x1401f2dc0  play a sound: builds a std::string from (chars, length) and
//                 calls 0x1407e2340(audio, &name, *(self+0x1940)+0x648).
//  * 0x1401f2fb0  damage-particle step: std::map<int, ...> lookups keyed by
//                 *(int*)(entry+0x20) at self+0x1ae0 / +0x1b18 / +0x5c8, either
//                 the "fallback" std::function bundle run through 0x140793c00,
//                 or the avatar path (0x1407941d0) with per-key statistics
//                 (std::map<int, 11 x int32> node 0x50 at self+0x5c8).
//                 Throws std::logic_error "damage particle runtime
//                 unavailable" / "damage actor/local mismatch".
//  * 0x1401f3a80  same sound helper as 0x1401f2dc0 with self = *a1, then
//                 ++*(int*)(self+0x6d4), *(int*)(self+0x6d8) = world->+0xcd4.
//
// The original also zero-initialises and destroys an unused 0xe8-byte stack
// local holding two empty std::strings in 0x1401f2dc0/0x1401f3a80; it has no
// observable effect and is omitted (same as in gt-0120).
// The std::function manager constants loaded from .rdata 0x140befa38/a40/a48
// are the addresses of 0x14024c260, 0x14024c2a0 and 0x14024c220.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                           // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                           // __cxa_allocate_exception
void sub_140af2410(void* e);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140aa5ba0(void* e, const char* what);   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                     // ~logic_error
char* sub_140aec1b0(char* node);                 // _Rb_tree_decrement
char* sub_140aec260(char* node);                 // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance

// original code
void sub_1407e2340(void* audio, void* name, void* pos);
char* sub_140241720(void* map, void* hint, void* key_tuple);   // map<int,...>::operator[] emplace
void sub_14075f610(void* value, void* tmp);
void sub_140001e00(void* three_functions);                     // destroys std::function +0x40,+0x20,+0
void sub_140793c00(void* pair, int flag);
void sub_1407941d0(void* pair, int flag);
void sub_140790f70(void* avatar);
void sub_14073e880(void* counter, std::uint32_t value);
std::uint32_t sub_14073e870(void* counter);
std::int32_t sub_14077cc00(void* p, std::uint32_t id);
void sub_1403864e0(void* obj, void* world);
void sub_1401b2150(void* obj);
std::int32_t sub_1407ca770(void* p, std::uint32_t id);
void sub_1407907d0(void* avatar);

// std::function managers / invokers of the lambdas built here
bool sub_14024c220(void* dest, const void* src, int op);
bool sub_14024c260(void* dest, const void* src, int op);
bool sub_14024c2a0(void* dest, const void* src, int op);
void sub_14024f4c0();
void sub_14024f5a0();
void sub_140253f70();
}

namespace gt::world {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;

template <typename T>
inline T& At(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline void FunctionDestroy(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

struct RawStrGuard {
    RawString* s;
    ~RawStrGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e, true};
        sub_140aa5ba0(e, what);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

// Inlined basic_string(const char*, size_t) followed by the sound call.
void PlayNamedSound(void* audio, const char* src, std::uint64_t n, char* pos) {
    RawString s;
    s.p = s.buf;
    RawStrGuard guard{&s};
    std::uint64_t len = n;
    char* dst = s.buf;
    std::uint64_t outlen;
    if (n > 0xf) {
        dst = sub_140ad2550(&s, &len, 0);
        s.p = dst;
        s.cap = len;
        if (len == 0) {
            *dst = *src;
            outlen = len;
        } else if (len + 1 == 0) {
            outlen = ~0ull;
        } else {
            std::memcpy(dst, src, len + 1);
            outlen = len;
        }
    } else if (n == 0) {
        *dst = *src;
        outlen = len;
    } else {
        std::memcpy(dst, src, n + 1);
        outlen = len;
    }
    s.n = outlen;
    sub_1407e2340(audio, &s, pos);
}

// std::_Rb_tree<int, ...> helpers (header: +0 color, +8 root, +0x10
// leftmost, +0x18 rightmost, +0x20 node count; node key at +0x20).
inline char*& Left(char* n) { return At<char*>(n, 0x10); }
inline char*& Right(char* n) { return At<char*>(n, 0x18); }
inline std::int32_t Key(char* n) { return At<std::int32_t>(n, 0x20); }

inline char* LowerBound(char* header, std::int32_t k) {
    char* y = header;
    char* x = At<char*>(header, 0x8);
    while (x != nullptr) {
        if (k <= Key(x)) {
            y = x;
            x = Left(x);
        } else {
            x = Right(x);
        }
    }
    return y;
}

struct InsertPos {
    char* x;
    char* p;
};

InsertPos GetInsertUniquePos(char* header, std::int32_t k) {
    char* x = At<char*>(header, 0x8);
    char* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < Key(x);
        x = comp ? Left(x) : Right(x);
    }
    char* j = y;
    if (comp) {
        if (j == At<char*>(header, 0x10)) return {nullptr, y};
        j = sub_140aec1b0(j);
    }
    if (Key(j) < k) return {nullptr, y};
    return {j, nullptr};
}

InsertPos GetInsertHintUniquePos(char* header, char* pos, std::int32_t k) {
    if (pos == header) {
        if (At<std::uint64_t>(header, 0x20) > 0 && Key(At<char*>(header, 0x18)) < k)
            return {nullptr, At<char*>(header, 0x18)};
        return GetInsertUniquePos(header, k);
    }
    if (k < Key(pos)) {
        char* before = pos;
        if (pos == At<char*>(header, 0x10)) return {At<char*>(header, 0x10), At<char*>(header, 0x10)};
        before = sub_140aec1b0(pos);
        if (Key(before) < k) {
            if (Right(before) == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(header, k);
    }
    if (Key(pos) < k) {
        char* after = pos;
        if (pos == At<char*>(header, 0x18)) return {nullptr, At<char*>(header, 0x18)};
        after = sub_140aec260(pos);
        if (k < Key(after)) {
            if (Right(pos) == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(header, k);
    }
    return {pos, nullptr};
}

// Local aggregate of the fallback path (rsp+0xa0, 0xc8 bytes).
struct FallbackArgs {
    void* value;                 // +0x00 first map value (node+0x28)
    void* stats;                 // +0x08 self+0x1e38
    std::uint32_t zero_10;       // +0x10
    std::uint32_t pos[3];        // +0x14 copied from node+0x58, +0x60, +0x64
    std::uint64_t zero_20;       // +0x20
    RawStdFunction fn[5];        // +0x28 .. +0xc8
};
static_assert(offsetof(FallbackArgs, pos) == 0x14);
static_assert(offsetof(FallbackArgs, fn) == 0x28);
static_assert(sizeof(FallbackArgs) == 0xc8);

struct FallbackGuard {
    FallbackArgs* a;
    ~FallbackGuard() {
        FunctionDestroy(&a->fn[4]);
        FunctionDestroy(&a->fn[3]);
        sub_140001e00(&a->fn[0]);
    }
};

struct ThreeFunctionsGuard {
    void* p;
    ~ThreeFunctionsGuard() { sub_140001e00(p); }
};

// Local aggregate of the damage path (rsp+0x70).
struct DamageArgs {
    void* value;                 // +0x00 first map value (node+0x28)
    void* runtime;               // +0x08 object built by 0x1403864e0
    RawStdFunction fn;           // +0x10
};
static_assert(offsetof(DamageArgs, fn) == 0x10);

struct RuntimeGuard {
    void* p;
    ~RuntimeGuard() { sub_1401b2150(p); }
};

struct FunctionGuard {
    RawStdFunction* f;
    ~FunctionGuard() { FunctionDestroy(f); }
};

struct PairArg {
    void* first;
    void* second;
};

}  // namespace

// 0x1401f2dc0
void PlaySoundAtWorld(char* self, void* audio, const char* name, std::uint64_t len) {
    char* world = At<char*>(self, 0x1940);
    PlayNamedSound(audio, name, len, world + 0x648);
}

// 0x1401f2fb0
void DamageParticleStep(char* self, char* entry, std::uint8_t mode, std::uint8_t keep_counters) {
    // map<int, ...> at self+0x1ae0: operator[](entry->key)
    char* header1 = self + 0x1ae8;
    char* node1;
    if (At<char*>(header1, 0x8) == nullptr) {
        node1 = header1;
        void* keyp = entry + 0x20;
        node1 = sub_140241720(self + 0x1ae0, node1, &keyp);
    } else {
        const std::int32_t k = At<std::int32_t>(entry, 0x20);
        node1 = LowerBound(header1, k);
        if (node1 == header1 || k < Key(node1)) {
            void* keyp = entry + 0x20;
            node1 = sub_140241720(self + 0x1ae0, node1, &keyp);
        }
    }
    char* value1 = node1 + 0x28;
    if (At<std::uint8_t>(node1, 0x79) == 0) {
        alignas(16) std::uint8_t tmp[0x60];
        std::memset(tmp, 0, sizeof(tmp));
        ThreeFunctionsGuard g{tmp};
        sub_14075f610(value1, tmp);
    }

    // map<int, Avatar*> at self+0x1b10: find(entry->key)
    char* header2 = self + 0x1b18;
    char* found = nullptr;
    if (At<char*>(header2, 0x8) != nullptr) {
        const std::int32_t k = At<std::int32_t>(entry, 0x20);
        char* n = LowerBound(header2, k);
        if (n != header2 && k >= Key(n)) found = n;
    }

    if (found == nullptr) {
        FallbackArgs a;
        std::memset(&a, 0, sizeof(a));
        a.value = value1;
        a.stats = self + 0x1e38;
        a.pos[0] = At<std::uint32_t>(node1, 0x58);
        a.pos[1] = At<std::uint32_t>(node1, 0x60);
        a.pos[2] = At<std::uint32_t>(node1, 0x64);
        a.fn[3].storage[0] = reinterpret_cast<std::uint64_t>(self);
        a.fn[3].storage[1] = 0;
        a.fn[3].manager = &sub_14024c260;
        a.fn[3].invoker = reinterpret_cast<void*>(&sub_14024f4c0);
        a.fn[4].manager = &sub_14024c2a0;
        a.fn[4].invoker = reinterpret_cast<void*>(&sub_140253f70);
        FallbackGuard g{&a};
        PairArg pa{entry, &a};
        if (mode != 0) {
            sub_140793c00(&pa, 1);
        } else {
            sub_140793c00(&pa, 0);
        }
        return;
    }

    if (At<void*>(self, 0x1940) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140beeed0));  // "damage particle runtime unavailable"
    char* avatar = At<char*>(found, 0x28);
    char* counters;
    if (keep_counters != 0) {
        counters = At<char*>(avatar, 0x12b8);
    } else {
        sub_140790f70(avatar);
        counters = At<char*>(avatar, 0x12b8);
        sub_14073e880(counters + 0x4, At<std::uint32_t>(entry, 0x28));
        sub_14073e880(counters + 0x8, At<std::uint32_t>(entry, 0x2c));
        sub_14073e880(counters + 0xfc, At<std::uint32_t>(entry, 0x2cc));
    }
    const bool nonzero = sub_14073e870(counters + 0xf0) != 0;
    if (static_cast<std::uint8_t>(nonzero) == At<std::uint8_t>(entry, 0x78))
        ThrowLogicError(GB_GP(const char, 0x140beeef4));  // "damage actor/local mismatch"

    void* stats = self + 0x1e38;
    const std::int32_t before = sub_14077cc00(stats, 9);
    alignas(16) std::uint8_t runtime[0x1a0];
    sub_1403864e0(runtime, At<void*>(self, 0x1940));
    RuntimeGuard rg{runtime};
    DamageArgs d;
    d.value = value1;
    d.runtime = runtime;
    d.fn.storage[0] = reinterpret_cast<std::uint64_t>(self);
    d.fn.storage[1] = 0;
    d.fn.manager = &sub_14024c220;
    d.fn.invoker = reinterpret_cast<void*>(&sub_14024f5a0);
    FunctionGuard fg{&d.fn};
    PairArg pa{counters, &d};
    if (mode != 0) {
        sub_1407941d0(&pa, 1);
    } else {
        sub_1407941d0(&pa, 0);
    }

    // map<int, 11 x int32> at self+0x5c8: operator[](entry->key)
    char* header3 = self + 0x5d0;
    char* rec;
    {
        const std::int32_t k = At<std::int32_t>(entry, 0x20);
        char* pos = LowerBound(header3, k);
        if (pos != header3 && k >= Key(pos)) {
            rec = pos;
        } else {
            char* z = static_cast<char*>(sub_140af2030(0x50));
            const std::int32_t kz = At<std::int32_t>(entry, 0x20);
            std::memset(z + 0x34, 0, 0x10);
            std::memset(z + 0x24, 0, 0x10);
            At<std::int32_t>(z, 0x20) = kz;
            std::memset(z + 0x40, 0, 0x10);
            InsertPos ip = GetInsertHintUniquePos(header3, pos, kz);
            if (ip.p != nullptr) {
                const bool left = ip.x != nullptr || ip.p == header3 || kz < Key(ip.p);
                sub_140aecde0(left, z, ip.p, header3);
                At<std::uint64_t>(header3, 0x20) += 1;
                rec = z;
            } else {
                sub_140af1ff0(z, 0x50);
                rec = ip.x;
            }
        }
    }
    At<std::int32_t>(rec, 0x24) += 1;
    reinterpret_cast<std::int32_t*>(rec + 0x24)[2 - static_cast<std::int64_t>(mode)] += 1;
    At<std::int32_t>(rec, 0x30) = sub_1407ca770(At<void*>(avatar, 0x1470), 0xe28);
    {
        char* inv = At<char*>(avatar, 0x1470);
        char* src = At<char*>(inv, 0x1200);
        if (src == nullptr) src = inv;
        At<std::int32_t>(rec, 0x34) = At<std::uint8_t>(src, 0xe24);
        At<std::int32_t>(rec, 0x38) = sub_1407ca770(inv, 0xe84);
    }
    At<std::int32_t>(rec, 0x3c) = sub_1407ca770(At<void*>(avatar, 0x1470), 0xe88);
    At<std::int32_t>(rec, 0x40) = sub_14077cc00(stats, 9) - before;
    At<std::int32_t>(rec, 0x44) = At<std::int32_t>(At<char*>(self, 0x1940), 0xcd4);
    At<std::uint32_t>(rec, 0x48) = sub_14073e870(counters + 0xfc);
    {
        char* inv = At<char*>(avatar, 0x1470);
        char* src = At<char*>(inv, 0x1200);
        if (src == nullptr) src = inv;
        At<std::int32_t>(rec, 0x4c) = At<std::uint8_t>(src, 0xe11);
    }
    At<std::uint32_t>(entry, 0x2cc) = sub_14073e870(counters + 0xfc);
    sub_1407907d0(avatar);
}

// 0x1401f3a80
char* PlaySoundAtWorldCounted(char** owner, void* audio, const char* name, std::uint64_t len) {
    char* world = At<char*>(*owner, 0x1940);
    PlayNamedSound(audio, name, len, world + 0x648);
    char* self = *owner;
    At<std::int32_t>(self, 0x6d4) += 1;
    At<std::int32_t>(self, 0x6d8) = At<std::int32_t>(At<char*>(self, 0x1940), 0xcd4);
    return self;
}

}  // namespace gt::world

GB_HOOK(0x1401f2dc0, gt::world::PlaySoundAtWorld)
GB_HOOK(0x1401f2fb0, gt::world::DamageParticleStep)
GB_HOOK(0x1401f3a80, gt::world::PlaySoundAtWorldCounted)
