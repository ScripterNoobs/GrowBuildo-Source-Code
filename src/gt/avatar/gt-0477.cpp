// Batch gt-0477 (index 476): 0x1407ebe00 .. 0x1407f4810.
// std::function array destructors / assignments of a native owner object,
// "Steam update service unavailable" check, pet battle field sync
// (owner <-> world-avatar mirror at +0x1200), pet battle storage map lookups.
// Translated from the assembly (rebuild-asm/text/chunks/1407ebe00.asm),
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_476_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::avatar::b476::U64PtrMapNode;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*, const allocator&)
void* sub_140ad0ee0(void* str, const char* s);                          // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                               // string(string&&)
void sub_140acf650(void* str);                                          // string::_M_dispose()
void sub_140ac60b0(void* exc, const void* what);                        // runtime_error(const string&)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140aa9330(void* exc, const char* what);                        // out_of_range(const char*)
void sub_140aa9490(void* exc);                                          // ~out_of_range()
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()

// game code
void sub_14078fab0(void* a, void* owner);
void sub_140790b10(void* a, void* owner);
void sub_14078f4f0(void* a, void* owner);
void sub_140790240(void* a, void* owner);

// std::function managers / invokers of the lambdas stored by 0x1407f1f60
bool sub_1407fce90(void*, const void*, int);
void sub_1407fce80();
bool sub_1407fced0(void*, const void*, int);
void sub_1407fcec0();
bool sub_1407fcf10(void*, const void*, int);
void sub_1407fcf00();
bool sub_1407fcf40(void*, const void*, int);
void sub_1407ff210();
bool sub_1407fcf80(void*, const void*, int);
void sub_140802f20();
bool sub_1407fcfc0(void*, const void*, int);
void sub_1407ffd60();
bool sub_1407fd000(void*, const void*, int);
void sub_1407ff2f0();
bool sub_1407fd040(void*, const void*, int);
void sub_1407ff430();
bool sub_1407fd080(void*, const void*, int);
void sub_1407ff520();
bool sub_1407fd0b0(void*, const void*, int);
void sub_1407ff5e0();
bool sub_1407fd0f0(void*, const void*, int);
void sub_1407ff680();
bool sub_1407fd130(void*, const void*, int);
void sub_140802ed0();
bool sub_1407fd170(void*, const void*, int);
void sub_140802e30();
bool sub_1407fd1b0(void*, const void*, int);
void sub_140802df0();
bool sub_1407fd1f0(void*, const void*, int);
void sub_140802da0();
}

namespace gt::avatar {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

struct StringGuard {
    RawString* s;
    ~StringGuard() { sub_140acf650(s); }
};

// throw std::out_of_range(msg)   (typeinfo pointer read from 0x140d06a60)
[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// throw std::logic_error(msg)   (typeinfo pointer read from 0x140d06a10)
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline void DestroyFunction(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// std::map<uint64_t, T*>::lower_bound over the header at owner+0x1488;
// returns the header itself when not found.
inline U64PtrMapNode* MapLowerBound(U64PtrMapNode* header, std::uint64_t key) {
    U64PtrMapNode* x = header->parent;  // root (+0x1490)
    U64PtrMapNode* y = header;
    while (x != nullptr) {
        if (x->key < key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    return y;
}

// The pet battle owner keeps a pointer at +0x1200; when non-null, field
// accesses are redirected to that object.
inline std::uint8_t* Mirror(std::uint8_t* p) {
    std::uint8_t* q = GB_FIELD(std::uint8_t*, p, 0x1200);
    return q != nullptr ? q : p;
}

inline std::uint32_t LoadLE32(const std::uint8_t* p) {
    return (static_cast<std::uint32_t>(p[1]) << 8 | static_cast<std::uint32_t>(p[2]) << 16 |
            static_cast<std::uint32_t>(p[0])) |
           static_cast<std::uint32_t>(p[3]) << 24;
}

inline void StoreLE32Mirror(std::uint8_t* base, std::uint32_t off, std::uint32_t v) {
    Mirror(base)[off] = static_cast<std::uint8_t>(v);
    Mirror(base)[off + 1] = static_cast<std::uint8_t>(v >> 8);
    Mirror(base)[off + 2] = static_cast<std::uint8_t>(v >> 16);
    Mirror(base)[off + 3] = static_cast<std::uint8_t>(v >> 24);
}

using Manager = bool (*)(void*, const void*, int);

// std::function<...>::operator=(Lambda&&): build the temporary, swap it with
// *dst, destroy the temporary (which now holds the previous target).
inline void AssignFunction(RawStdFunction* dst, void* capture, Manager mgr, void* inv,
                           Manager skip_destroy_if) {
    RawStdFunction tmp;
    tmp.storage[0] = dst->storage[0];
    tmp.storage[1] = dst->storage[1];
    tmp.manager = dst->manager;
    tmp.invoker = dst->invoker;
    dst->storage[0] = reinterpret_cast<std::uint64_t>(capture);
    dst->storage[1] = 0;
    dst->manager = mgr;
    dst->invoker = inv;
    if (tmp.manager != nullptr && tmp.manager != skip_destroy_if) tmp.manager(&tmp, &tmp, 3);
}

}  // namespace

// 0x1407f1b40: destroy 17 std::function members at +0x200 .. +0x000 (reverse).
void sub_1407f1b40(std::uint8_t* self) {
    for (int i = 16; i >= 0; --i)
        DestroyFunction(reinterpret_cast<RawStdFunction*>(self + i * 0x20));
}

// 0x1407f1d40: destroy 18 std::function members at +0x238 .. +0x018 (reverse).
void sub_1407f1d40(std::uint8_t* self) {
    for (int i = 17; i >= 0; --i)
        DestroyFunction(reinterpret_cast<RawStdFunction*>(self + 0x18 + i * 0x20));
}

// 0x1407f1f60: assign the 15 locally stored lambdas to the std::function
// members at +0x350 .. +0x510.
void sub_1407f1f60(std::uint8_t* self) {
    auto F = [self](std::uint32_t off) { return reinterpret_cast<RawStdFunction*>(self + off); };
    auto V = [](auto fn) { return reinterpret_cast<void*>(fn); };
    AssignFunction(F(0x350), nullptr, &sub_1407fce90, V(&sub_1407fce80), nullptr);
    AssignFunction(F(0x370), nullptr, &sub_1407fced0, V(&sub_1407fcec0), nullptr);
    AssignFunction(F(0x390), nullptr, &sub_1407fcf10, V(&sub_1407fcf00), nullptr);
    AssignFunction(F(0x3b0), self, &sub_1407fcf40, V(&sub_1407ff210), nullptr);
    AssignFunction(F(0x3d0), self, &sub_1407fcf80, V(&sub_140802f20), nullptr);
    AssignFunction(F(0x3f0), self, &sub_1407fcfc0, V(&sub_1407ffd60), nullptr);
    AssignFunction(F(0x410), self, &sub_1407fd000, V(&sub_1407ff2f0), nullptr);
    AssignFunction(F(0x430), self, &sub_1407fd040, V(&sub_1407ff430), nullptr);
    AssignFunction(F(0x450), nullptr, &sub_1407fd080, V(&sub_1407ff520), nullptr);
    // old manager == this lambda's manager: its destroy is a no-op, skipped.
    AssignFunction(F(0x470), self, &sub_1407fd0b0, V(&sub_1407ff5e0), &sub_1407fd0b0);
    AssignFunction(F(0x490), self, &sub_1407fd0f0, V(&sub_1407ff680), nullptr);
    AssignFunction(F(0x4b0), self, &sub_1407fd130, V(&sub_140802ed0), &sub_1407fd130);
    AssignFunction(F(0x4d0), self, &sub_1407fd170, V(&sub_140802e30), nullptr);
    AssignFunction(F(0x4f0), self, &sub_1407fd1b0, V(&sub_140802df0), nullptr);
    AssignFunction(F(0x510), self, &sub_1407fd1f0, V(&sub_140802da0), nullptr);
}

// 0x1407f25c0: if (*(self+0x10) == nullptr)
//   throw std::runtime_error(std::string("Steam update service unavailable: ") + detail);
void* sub_1407f25c0(std::uint8_t* self, const char* detail) {
    if (GB_FIELD(void*, self, 0x10) != nullptr) return self;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard eguard{exc, true};
        RawString s60;
        char alloc;
        sub_140075c40(&s60, GB_GP(const char, 0x140cb7b60), &alloc);  // "Steam update service unavailable: "
        StringGuard g60{&s60};
        void* r = sub_140ad0ee0(&s60, detail);
        RawString s40;
        sub_140ad27c0(&s40, r);
        StringGuard g40{&s40};
        sub_140ac60b0(exc, &s40);
        eguard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// 0x1407f3c10: write the owner's cached pet battle fields back into the
// (mirrored) avatar object, then sync the 0x22c-byte block at +0xef0.
void* sub_1407f3c10(std::uint8_t* self) {
    std::uint8_t* owner = GB_FIELD(std::uint8_t*, self, 0x0);
    sub_14078fab0(GB_FIELD(void*, self, 0xb8), owner);
    sub_140790b10(self + 0xc0, GB_FIELD(void*, self, 0x0));

    std::uint8_t* p = GB_FIELD(std::uint8_t*, self, 0x0);
    std::uint32_t v = 0;
    if (GB_FIELD(std::uint64_t, self, 0x118) != 0) v = GB_FIELD(std::uint32_t, self, 0x1b4);
    StoreLE32Mirror(p, 0x111c, v);

    p = GB_FIELD(std::uint8_t*, self, 0x0);
    Mirror(p)[0xe09] = GB_FIELD(std::uint8_t, self, 0x168);

    p = GB_FIELD(std::uint8_t*, self, 0x0);
    StoreLE32Mirror(p, 0xc50, GB_FIELD(std::uint32_t, self, 0x174));
    p = GB_FIELD(std::uint8_t*, self, 0x0);
    StoreLE32Mirror(p, 0xed0, GB_FIELD(std::uint32_t, self, 0x16c));
    p = GB_FIELD(std::uint8_t*, self, 0x0);
    StoreLE32Mirror(p, 0xed4, GB_FIELD(std::uint32_t, self, 0x170));

    std::uint8_t* base = GB_FIELD(std::uint8_t*, self, 0x0);
    std::uint8_t* mirror = GB_FIELD(std::uint8_t*, base, 0x1200);
    std::uint8_t* eff = mirror != nullptr ? mirror : base;
    GB_FIELD(std::uint32_t, self, 0x178) = LoadLE32(eff + 0x1150);

    std::uint8_t* o = GB_FIELD(std::uint8_t*, self, 0x90);
    std::uint8_t* src = GB_FIELD(std::uint8_t*, o, 0x238);
    std::uint8_t* o8 = o + 8;
    if (src == nullptr) src = o8;
    std::uint8_t* dst = eff + 0xef0;
    if (dst != src) return std::memmove(dst, src, 0x22c);
    return o8;
}

// 0x1407f3e80: read the pet battle fields from the (mirrored) avatar object
// into the owner's cache.
std::uint64_t sub_1407f3e80(std::uint8_t* self) {
    sub_14078f4f0(GB_FIELD(void*, self, 0xb8), GB_FIELD(void*, self, 0x0));
    sub_140790240(self + 0xc0, GB_FIELD(void*, self, 0x0));
    std::uint8_t* base = GB_FIELD(std::uint8_t*, self, 0x0);
    std::uint8_t* eff = Mirror(base);
    GB_FIELD(std::uint32_t, self, 0x178) = LoadLE32(eff + 0x1150);
    GB_FIELD(std::uint32_t, self, 0x174) = LoadLE32(eff + 0xc50);
    GB_FIELD(std::uint8_t, self, 0x168) = eff[0xe09];
    std::uint64_t r = GB_FIELD(std::uint64_t, Mirror(base), 0xed0);
    GB_FIELD(std::uint64_t, self, 0x16c) = r;
    return r;
}

// 0x1407f3f70: pet battle storage lookup by id (std::map at +0x1488).
void* sub_1407f3f70(std::uint8_t* self, std::uint64_t id) {
    auto* header = reinterpret_cast<U64PtrMapNode*>(self + 0x1488);
    if (header->parent != nullptr) {
        U64PtrMapNode* n = MapLowerBound(header, id);
        if (n != header && !(id < n->key)) return n->value;
    }
    // "pet battle storage was not constructed by the native owners"
    ThrowOutOfRange(GB_GP(const char, 0x140cb7ca0));
}

// 0x1407f4020: typed pet pointer of a pet battle storage entry.
void* sub_1407f4020(std::uint8_t* self, std::uint64_t id, std::uint32_t offset) {
    bool high = offset > 0x16fb;
    std::uint32_t rel = offset - (offset >= 0x16fc ? 0x16c4u : 0u);
    bool not56 = rel != 56;
    if (rel != 664 && not56) ThrowOutOfRange(GB_GP(const char, 0x140cb7cdc));  // "pet battle typed pet offset"
    auto* header = reinterpret_cast<U64PtrMapNode*>(self + 0x1488);
    if (header->parent != nullptr) {
        U64PtrMapNode* n = MapLowerBound(header, id);
        if (n != header && !(id < n->key)) {
            std::int64_t idx = (high ? 0 : -0x3c) + static_cast<std::int64_t>(not56) + 0x4c;
            void* r = GB_FIELD(void*, n->value, idx * 8 + 0x10);
            if (r != nullptr) return r;
            ThrowLogicError(GB_GP(const char, 0x140cb7cf8));  // "pet battle typed pet is not constructed"
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140cb7ca0));
}

}  // namespace gt::avatar

GB_HOOK(0x1407f1b40, gt::avatar::sub_1407f1b40)
GB_HOOK(0x1407f1d40, gt::avatar::sub_1407f1d40)
GB_HOOK(0x1407f1f60, gt::avatar::sub_1407f1f60)
GB_HOOK(0x1407f25c0, gt::avatar::sub_1407f25c0)
GB_HOOK(0x1407f3c10, gt::avatar::sub_1407f3c10)
GB_HOOK(0x1407f3e80, gt::avatar::sub_1407f3e80)
GB_HOOK(0x1407f3f70, gt::avatar::sub_1407f3f70)
GB_HOOK(0x1407f4020, gt::avatar::sub_1407f4020)
