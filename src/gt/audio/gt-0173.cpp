// Batch gt-0173 (index 172): gt-app functions at 0x14026bdb0..0x14026c3a8.
//
//  * 0x14026bdb0  std::function invoker of a NativeWorldView::IdentityContext
//                 lambda: builds the options record {u32 2, u8 1, u8 +6,
//                 std::string, std::string, std::function} (destroyed by
//                 0x14000dda0) and passes it to 0x1407926c0; returns the hidden
//                 result.  The inner std::function gets manager 0x1402691f0
//                 (loaded from the pointer table at 0x140c0a890) and invoker
//                 0x14026bd80.
//  * 0x14026c1e0  std::map<unsigned, T>::at-style lookup (node key +0x20,
//                 value +0x28); throws std::logic_error
//                 "hurt sound raw parent unavailable" when absent.
//  * 0x14026c2a0  lambda: checks a captured std::function for emptiness
//                 (std::logic_error "frame tail sender owner unavailable"),
//                 stores the int argument and invokes it.
//  * 0x14026c320  lambda: owner at +0x1900 (logic_error
//                 "flag surface token owner unavailable"), ++counter +0x10c0,
//                 then 0x1405d58c0 / tail call 0x14035cbb0.
//
// Translated from text/chunks/140266190.asm and the ida-full Hex-Rays output.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign

// original code
void sub_14030a6a0(void* out_str);
void* sub_1407926c0(void* result, void* a, void* opts);
void sub_14000dda0(void* opts);
std::uint64_t sub_1405d58c0(void* a, void* b, std::uint32_t c);
std::uint64_t sub_14035cbb0(void* a, std::uint64_t b);
void sub_14026bd80();
}

namespace gt::audio {

namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

struct Str {
    char* p;            // +0x00
    std::uint64_t len;  // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(sizeof(Str) == 0x20);

struct FnHolder {
    void* storage[2];  // +0x00
    Manager mgr;       // +0x10
    void* inv;         // +0x18
};
static_assert(sizeof(FnHolder) == 0x20);

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct Opts {
    std::uint64_t head;  // u32 2, u8 1, u8 +5, u8 +6, u8 0
    Str s1;              // +0x08
    Str s2;              // +0x28
    FnHolder fn;         // +0x48
};
static_assert(offsetof(Opts, s1) == 0x8);
static_assert(offsetof(Opts, s2) == 0x28);
static_assert(offsetof(Opts, fn) == 0x48);

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(16);
    try {
        sub_140aa5ba0(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace

// 0x14026bdb0
void* Invoke_14026bdb0(void* result, void* /*a2*/, void* const* functor, void* a4) {
    char* app = static_cast<char*>(*functor);
    alignas(16) std::uint8_t raw[sizeof(Opts)];
    Opts* o = reinterpret_cast<Opts*>(raw);
    o->head = 0x100000002ull;
    o->s1.p = o->s1.buf;
    o->s1.buf[0] = 0;
    o->s1.len = 0;
    o->s2.p = o->s2.buf;
    o->s2.buf[0] = 0;
    o->s2.len = 0;
    o->fn.mgr = nullptr;
    o->fn.inv = nullptr;
    o->fn.storage[0] = nullptr;
    o->fn.storage[1] = nullptr;
    struct OptsGuard {
        void* p;
        ~OptsGuard() {
            if (p != nullptr) sub_14000dda0(p);
        }
    } og{o};

    {
        Str tmp;
        sub_14030a6a0(&tmp);
        // inline basic_string move assignment o->s1 = std::move(tmp)
        Str* d = &o->s1;
        if (tmp.p != tmp.buf) {
            char* data = nullptr;
            std::uint64_t cap = 0;
            if (d->p != d->buf) {
                data = d->p;
                cap = d->cap;
            }
            d->p = tmp.p;
            d->len = tmp.len;
            d->cap = tmp.cap;
            if (data != nullptr) {
                tmp.p = data;
                tmp.cap = cap;
            } else {
                tmp.p = tmp.buf;
            }
        } else {
            std::uint64_t n = tmp.len;
            if (n != 0) {
                if (n == 1) d->p[0] = tmp.buf[0];
                else std::memcpy(d->p, tmp.p, n);
            }
            d->p[n] = 0;
            d->len = n;
        }
        tmp.p[0] = 0;
        StrDestroyInline(&tmp);
    }

    sub_140ad2440(&o->s2, app + 0x10ec0);
    std::uint8_t b = GB_FIELD(std::uint8_t, app, 0xe570);
    FnHolder old;
    old.storage[0] = o->fn.storage[0];
    old.storage[1] = o->fn.storage[1];
    o->fn.storage[0] = nullptr;
    o->fn.storage[1] = nullptr;
    reinterpret_cast<std::uint8_t*>(&o->head)[6] = b;
    old.mgr = o->fn.mgr;
    old.inv = o->fn.inv;
    o->fn.mgr = GB_G(Manager, 0x140c0a890);  // 0x1402691f0
    o->fn.inv = reinterpret_cast<void*>(&sub_14026bd80);
    if (old.mgr != nullptr) old.mgr(&old, &old, 3);

    sub_1407926c0(result, a4, o);

    og.p = nullptr;
    if (o->fn.mgr != nullptr) o->fn.mgr(&o->fn, &o->fn, 3);
    StrDestroyInline(&o->s2);
    StrDestroyInline(&o->s1);
    return result;
}

// 0x14026c1e0: map<unsigned, T>::at on the map *self (header +0x08, root +0x10).
void* MapAt_14026c1e0(char* const* self, const std::uint32_t* key) {
    char* map = *self;
    char* node = GB_FIELD(char*, map, 0x10);
    if (node != nullptr) {
        char* header = map + 8;
        std::uint32_t k = *key;
        char* y = header;
        do {
            char* l = GB_FIELD(char*, node, 0x10);
            char* r = GB_FIELD(char*, node, 0x18);
            if (GB_FIELD(std::uint32_t, node, 0x20) < k) {
                node = r;
            } else {
                y = node;
                node = l;
            }
        } while (node != nullptr);
        if (header != y && !(k < GB_FIELD(std::uint32_t, y, 0x20))) return y + 0x28;
    }
    ThrowLogicError(GB_GP(const char, 0x140c06220));  // "hurt sound raw parent unavailable"
}

// 0x14026c2a0
std::uint64_t Invoke_14026c2a0(void* const* const* functor, void* /*a2*/, const std::int32_t* arg) {
    void* const* cap = *functor;
    std::int32_t v = *arg;
    char* fn = static_cast<char*>(cap[0]);  // std::function
    if (GB_FIELD(void*, fn, 0x10) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140c06248));  // "frame tail sender owner unavailable"
    *static_cast<std::int32_t*>(cap[1]) = v;
    std::int32_t local = v;
    using Inv = std::uint64_t (*)(void*, void*, std::int32_t*);
    return GB_FIELD(Inv, fn, 0x18)(fn, cap[2], &local);
}

// 0x14026c320
std::uint64_t Invoke_14026c320(char* const* functor, void* const* a2, void* a3, const std::uint8_t* a4) {
    std::uint8_t v = *a4;
    char* obj = *functor;
    void* p = *a2;
    void* owner = GB_FIELD(void*, obj, 0x1900);
    if (owner == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140c06270));  // "flag surface token owner unavailable"
    GB_FIELD(std::int32_t, obj, 0x10c0) += 1;
    std::uint64_t r = sub_1405d58c0(p, a3, v);
    return sub_14035cbb0(owner, r);
}

}  // namespace gt::audio

GB_HOOK(0x14026bdb0, gt::audio::Invoke_14026bdb0)
GB_HOOK(0x14026c1e0, gt::audio::MapAt_14026c1e0)
GB_HOOK(0x14026c2a0, gt::audio::Invoke_14026c2a0)
GB_HOOK(0x14026c320, gt::audio::Invoke_14026c320)
