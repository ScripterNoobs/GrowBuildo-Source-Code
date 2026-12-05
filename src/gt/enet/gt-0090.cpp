// Batch gt-0090 (index 89): gt-app functions at 0x140173840..0x1401752e8.
// Almost all are std::function _M_invoke instances for lambdas that capture
// the NativeConnectMenu-like owner object (`this` in _Any_data word 0, a
// second capture in word 1 where used).  Translated from
// text/chunks/140169ef0.asm and the ida-full Hex-Rays output; branch
// directions were taken from the assembly where Hex-Rays inverted them
// (app +0x1e4 flag selects +0x1cc when set, +0x1d4 when clear).
//
// std::function layout (GCC): storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager op 2 = clone, 3 = destroy.
// Invokers receive (const _Any_data& functor, Args&&...) - reference
// arguments arrive as pointers; pure tail-call thunks forward the remaining
// argument registers unchanged, as the original jmp does.
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);            // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                              // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
void sub_140ad2440(void* dst, const void* src);           // std::string::_M_assign
void sub_140075c40(void* out, const char* s, void* alloc);  // std::string(const char*, const alloc&)

// original code
void* sub_140008d50();                                    // app singleton
void* sub_14030d300();                                    // GetAudioManager()
std::uint64_t sub_140166880(void* a1, void* rec, std::uint32_t a3);
std::uint64_t sub_140744470(void* a1, std::uint32_t a2, std::uint32_t a3, void* a4);
std::uint64_t sub_14078c440(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_140167210(void* a1, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4, void* a5);
void sub_140831d20(void* pair, void* a2, void* fn);
std::uint64_t sub_140089660(void* a1, void* a2, void* a3, void* a4);
void sub_1405f1340(void* a1);
std::uint64_t sub_1405ed760(void* a1, std::uint32_t a2);
void sub_140757f60(void* a1, void* a2, void* a3, void* fn);
std::uint64_t sub_140160f60();                            // only its address is used
std::uint64_t sub_14009ef10(void* a1, void* a2, void* a3, void* a4);
void sub_14077d6c0(void* ret, void* str);
void sub_140120190(void* out, void* src);
void sub_140b70c30(void* fns);
void sub_140835130(void* ret, void* a2, std::uint32_t a3, void* fns);
std::uint64_t sub_14016fab0(void* a1, std::uint32_t a2, void* a3, std::uint32_t a4, std::uint32_t a5);
std::uint64_t sub_1405c0240();                            // only its address is used
std::uint64_t sub_14011fe60();                            // only its address is used
std::uint64_t sub_14012ad30(void* a1, void* a2, void* a3, void* a4);
void sub_140832f40(void* ret, void* str, std::uint32_t a3, void* fns);
void* sub_1405cfad0(void* a1, void* key);
void sub_140088ca0(void* a1, void* a2);
std::uint64_t sub_14016f110(void* a1, void* a2, void* a3);
void sub_1406e4110(void* a1, std::uint32_t a2);
void sub_14071df70(void* a1);
void sub_140495e30(void* a1);
void sub_14049e5b0(void* a1);
void sub_140677da0(void* a1);
void sub_140757530(void* a1);
void sub_14073e980(void* vec, void* a2);
std::int32_t sub_1403f5e90(void* peer, void* packet);
void sub_1405ad850(void* a1, std::uint32_t a2, std::uint32_t a3);
std::uint64_t sub_14013fa00(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_140539010();
std::uint64_t sub_1405bc580(void* a1, void* a2, std::uint32_t a3, std::uint32_t a4);
std::uint64_t sub_1405c20c0(void* a1, void* a2, void* a3, void* a4);
}

namespace gt::enet {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

using Manager = std::uint64_t (*)(void* dest, const void* src, std::int32_t op);
using Fwd4 = std::uint64_t (*)(void*, void*, void*, void*);
using InvU64P = std::uint64_t (*)(void*, std::uint64_t*);
using InvBool = std::uint8_t (*)(void*);

// std::function<...> raw layout.
struct FnObj {
    std::uint64_t storage[2];
    Manager manager;
    void* invoker;
};
static_assert(sizeof(FnObj) == 0x20);

// Destroys a std::function on unwind (landing pad); disarm on normal path.
struct FnGuard {
    FnObj* f;
    ~FnGuard() {
        if (f != nullptr && f->manager != nullptr) f->manager(f, f, 3);
    }
};

// The five-std::function block built by 0x140120190 (0xa0 bytes).
struct FnBlock {
    FnObj fn[5];
};
static_assert(sizeof(FnBlock) == 0xa0);

void DestroyFnBlockInline(FnBlock* b) {
    for (int i = 4; i >= 0; --i) {
        if (b->fn[i].manager != nullptr) b->fn[i].manager(&b->fn[i], &b->fn[i], 3);
    }
}

// Landing pad: original destructor of the block (0x140b70c30).
struct FnBlockGuard {
    FnBlock* b;
    ~FnBlockGuard() {
        if (b != nullptr) sub_140b70c30(b);
    }
};

// std::string layout used for strings built by hand (SSO key strings).
struct RawString {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
    ~RawString() {
        if (p != buf) sub_140af1ff0(p, cap + 1);
    }
};
static_assert(sizeof(RawString) == 0x20);

void* App() { return sub_140008d50(); }

std::int32_t AppVersionField() {
    // cmp byte [app+0x1e4],0 ; jnz -> +0x1cc ; else +0x1d4 (fresh singleton call each time)
    if (F(std::uint8_t, App(), 0x1e4) != 0) return F(std::int32_t, App(), 0x1cc);
    return F(std::int32_t, App(), 0x1d4);
}

}  // namespace

// 0x140173840: builds a 0x1c-byte record on the stack and forwards it.
std::uint64_t Invoke_173840(void*** functor, void* /*a2*/, std::uint32_t* a3, std::uint32_t* a4,
                            std::uint64_t* a5, void* a6) {
    std::uint32_t v4 = *a4;
    std::uint32_t v3 = *a3;
    char* owner = static_cast<char*>(**functor);
    alignas(8) std::uint8_t rec[0x1c];
    rec[0xc] = static_cast<std::uint8_t>(v4);
    std::uint16_t w = static_cast<std::uint16_t>(v3);
    std::memcpy(rec + 0x0, &w, 2);
    void* target = F(void*, owner, 0x100);
    rec[0xd] = 0;
    std::uint64_t q = *a5;
    std::uint32_t z32 = 0;
    std::uint64_t z64 = 0;
    std::memcpy(rec + 0x18, &z32, 4);
    std::memcpy(rec + 0x10, &z64, 8);
    std::uint32_t r8 = F(std::uint32_t, a6, 0x20);
    std::memcpy(rec + 0x4, &q, 8);
    return sub_140166880(target, rec, r8);
}

// 0x1401738a0
std::uint64_t Invoke_1738a0(void** functor, void* a2, std::uint32_t* a3, std::uint32_t* a4) {
    char* owner = static_cast<char*>(*functor);
    return sub_140744470(a2, *a3, *a4, owner + 0xf80);
}

// 0x1401738c0 (r8/r9 pass through unchanged)
std::uint64_t Invoke_1738c0(void** functor, void* a2, void* a3, void* a4) {
    return sub_14078c440(a2, static_cast<char*>(*functor) + 0xf80, a3, a4);
}

// 0x1401738e0
std::uint64_t Invoke_1738e0(void** functor, void* /*a2*/, std::uint32_t* a3, std::uint32_t* a4,
                            std::uint32_t* a5, void* a6) {
    std::uint32_t v3 = *a3;
    char* owner = static_cast<char*>(*functor);
    std::uint32_t v4 = *a4;
    void* target = F(void*, owner, 0x118);
    std::uint32_t v5 = *a5;
    return sub_140167210(target, v3, v4, v5, a6);
}

// 0x140173910: copies the std::function at capture1+0x168 and passes it on
// together with {owner+0x1120, owner+0x1070}, only when owner+0x11bc is set
// and the packet type byte is 0x0e.
std::uint64_t Invoke_173910(void** functor, void* /*a2*/, void* a3) {
    char* owner = static_cast<char*>(functor[0]);
    if (F(std::uint8_t, owner, 0x11bc) == 0) return reinterpret_cast<std::uint64_t>(owner);
    if (*F(std::uint8_t*, a3, 0x38) != 0x0e) return reinterpret_cast<std::uint64_t>(owner);
    char* cap1 = static_cast<char*>(functor[1]);
    void* pair[2];
    pair[0] = owner + 0x1120;
    pair[1] = owner + 0x1070;
    FnObj tmp1{};
    FnObj tmp2{};
    Manager srcMgr = F(Manager, cap1, 0x178);
    if (srcMgr != nullptr) {
        srcMgr(&tmp2, cap1 + 0x168, 2);  // clone
        // copy-construct + swap into tmp1 (std::function move)
        FnObj old1 = tmp1;
        tmp1.storage[0] = tmp2.storage[0];
        tmp1.storage[1] = tmp2.storage[1];
        tmp1.manager = F(Manager, cap1, 0x178);
        tmp1.invoker = F(void*, cap1, 0x180);
        tmp2 = old1;
        if (tmp2.manager != nullptr) tmp2.manager(&tmp2, &tmp2, 3);
    } else {
        tmp1.storage[0] = tmp2.storage[0];
        tmp1.storage[1] = tmp2.storage[1];
        tmp1.manager = nullptr;
        tmp1.invoker = nullptr;
    }
    {
        FnGuard g{&tmp1};
        sub_140831d20(pair, a3, &tmp1);
        g.f = nullptr;
    }
    if (tmp1.manager != nullptr) return tmp1.manager(&tmp1, &tmp1, 3);
    return 0;
}

// 0x140173ac0 / 0x140173ad0 / 0x140173ae0 / 0x140173af0
std::uint64_t Invoke_173ac0(void** functor, void* a2, void* a3, void* a4) {
    return sub_140089660(F(void*, *functor, 0x690), a2, a3, a4);
}
std::uint64_t Invoke_173ad0(void** functor, void* a2, void* a3, void* a4) {
    return sub_140089660(F(void*, *functor, 0x2b8), a2, a3, a4);
}
std::uint64_t Invoke_173ae0(void** functor, void* a2, void* a3, void* a4) {
    return sub_140089660(F(void*, *functor, 0x2b8), a2, a3, a4);
}
std::uint64_t Invoke_173af0(void** functor, void* a2, void* a3, void* a4) {
    return sub_140089660(F(void*, *functor, 0x1e0), a2, a3, a4);
}

// 0x140173b00
void Invoke_173b00(void** functor) {
    char* owner = static_cast<char*>(*functor);
    F(std::uint8_t, owner, 0x3178) = 1;
    if (F(void*, owner, 0xa38) == nullptr) return;
    F(std::int32_t, owner, 0x31a4) = AppVersionField();
    sub_1405f1340(F(void*, owner, 0xa38));
    sub_1405ed760(F(void*, owner, 0xa38), 0);
}

// 0x140173b80
void Invoke_173b80(void** functor) {
    char* owner = static_cast<char*>(functor[0]);
    char* cap1 = static_cast<char*>(functor[1]);
    FnObj fn{};
    fn.manager = GB_G(Manager, 0x140be5d80);
    fn.invoker = reinterpret_cast<void*>(&sub_140160f60);
    {
        FnGuard g{&fn};
        sub_140757f60(owner + 0x1030, cap1 + 0x40, owner + 0xf80, &fn);
        g.f = nullptr;
    }
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);

    char* o = static_cast<char*>(functor[0]);
    F(std::int32_t, o, 0x3230) += 1;
    std::int32_t ver = AppVersionField();
    std::uint64_t* v = static_cast<std::uint64_t*>(sub_140af2030(0x258));
    for (int i = 0; i < 75; ++i) v[i] = 0;
    void* oldBegin = F(void*, o, 0x3158);
    char* oldCap = F(char*, o, 0x3168);
    F(void*, o, 0x3158) = v;
    F(void*, o, 0x3160) = v + 75;
    F(void*, o, 0x3168) = v + 75;
    if (oldBegin != nullptr) sub_140af1ff0(oldBegin, oldCap - static_cast<char*>(oldBegin));
    F(std::int32_t, o, 0x3150) += 1;
    F(std::int32_t, o, 0x3170) = ver;
    F(std::int32_t, o, 0x3174) = ver;
    F(std::uint8_t, o, 0x2a20) = 0;
    std::memset(o + 0x2a24, 0, 0x49c);
    sub_140089660(F(void*, functor[0], 0xa0), nullptr, nullptr, nullptr);
}

// 0x140173fe0
std::uint64_t Invoke_173fe0(void** functor, void* a2, void* a3, void* a4) {
    char* owner = static_cast<char*>(*functor);
    if (F(void*, owner, 0x4f8) != nullptr)
        return F(Fwd4, owner, 0x500)(owner + 0x4e8, a2, a3, a4);
    ThrowLogicError(GB_GP(const char, 0x140be313e));  // "IAP packet owner unavailable"
}

// 0x140174050
std::uint64_t Invoke_174050(void** functor, void* a2, void* a3, void* a4) {
    char* owner = static_cast<char*>(*functor);
    if (F(void*, owner, 0x600) != nullptr)
        return F(Fwd4, owner, 0x608)(owner + 0x5f0, a2, a3, a4);
    ThrowLogicError(GB_GP(const char, 0x140be3160));  // "SDB DialogIsOpened owner unavailable"
}

// 0x1401740c0: hash of a byte buffer (h = rol(h,5) + b, seed 0x55555555).
std::uint32_t Invoke_1740c0(void** functor, std::int32_t* kind, std::uint32_t* size) {
    std::uint64_t n = *size;
    std::uint8_t** vec = static_cast<std::uint8_t**>(*functor);
    if (*kind == 1) {
        std::uint8_t* p = vec[0];
        if (n == static_cast<std::uint64_t>(vec[1] - p)) {
            std::uint32_t h = 0x55555555u;
            if (n == 0) return h;
            std::uint8_t* end = p + n;
            do {
                std::uint32_t b = *p;
                h = (h << 5) | (h >> 27);
                ++p;
                h += b;
            } while (end != p);
            return h;
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140be3188));  // "Native item buffer owner unavailable"
}

// 0x140174180
std::uint64_t Invoke_174180(void** functor, void* a2, void* a3, void* a4) {
    char* owner = static_cast<char*>(*functor);
    if (F(void*, owner, 0x250) != nullptr)
        return F(Fwd4, owner, 0x258)(owner + 0x240, a2, a3, a4);
    ThrowLogicError(GB_GP(const char, 0x140be31b0));  // "Item renderer getter unavailable"
}

// 0x1401741f0
std::uint64_t Invoke_1741f0(void** functor, std::uint64_t* a2) {
    char* owner = static_cast<char*>(*functor);
    std::uint64_t v = *a2;
    if (F(void*, owner, 0x270) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140be31d8));  // "Item resource loader unavailable"
    std::uint64_t tmp = v;
    return F(InvU64P, owner, 0x278)(owner + 0x260, &tmp);
}

// 0x140174270
std::uint64_t Invoke_174270(void** functor) {
    char* owner = static_cast<char*>(*functor);
    if (F(void*, owner, 0x600) == nullptr) sub_140b99cb0();
    std::uint8_t r = F(InvBool, owner, 0x608)(owner + 0x5f0);
    return r;
}

// 0x1401742a0 / 0x1401742b0
std::uint64_t Invoke_1742a0(void** functor, void* a2, void* a3, void* a4) {
    return sub_14009ef10(F(void*, *functor, 0x300), a2, a3, a4);
}
std::uint64_t Invoke_1742b0(void** functor, void* a2, void* a3, void* a4) {
    return sub_14009ef10(F(void*, *functor, 0x300), a2, a3, a4);
}

// 0x1401742c0: result = f(std::string(arg)) (hidden result pointer in rcx).
void* Invoke_1742c0(void* ret, void* /*functor*/, const std::string* s) {
    std::string tmp(*s);
    sub_14077d6c0(ret, &tmp);
    return ret;
}

// 0x1401743b0: returns a copy of the string argument.
void* Invoke_1743b0(void* ret, void* /*functor*/, const std::string* s) {
    ::new (ret) std::string(*s);
    return ret;
}

// 0x140174460: builds the five-function block from owner+0xa30 and calls its
// last entry.
std::uint32_t Invoke_174460(void** functor) {
    FnBlock blk;
    sub_140120190(&blk, F(void*, *functor, 0xa30));
    std::uint32_t r;
    {
        FnBlockGuard g{&blk};
        if (blk.fn[4].manager == nullptr) sub_140b99cb0();
        r = reinterpret_cast<std::uint32_t (*)(void*)>(blk.fn[4].invoker)(&blk.fn[4]);
        g.b = nullptr;
    }
    DestroyFnBlockInline(&blk);
    return r;
}

// 0x140174550 / 0x140174640 (identical bodies)
void* Invoke_174550(void* ret, void** functor, void* a3, std::uint8_t* a4) {
    std::uint32_t flag = *a4;
    FnBlock blk;
    sub_140120190(&blk, F(void*, *functor, 0xa30));
    {
        FnBlockGuard g{&blk};
        sub_140835130(ret, a3, flag, &blk);
        g.b = nullptr;
    }
    DestroyFnBlockInline(&blk);
    return ret;
}
void* Invoke_174640(void* ret, void** functor, void* a3, std::uint8_t* a4) {
    std::uint32_t flag = *a4;
    FnBlock blk;
    sub_140120190(&blk, F(void*, *functor, 0xa30));
    {
        FnBlockGuard g{&blk};
        sub_140835130(ret, a3, flag, &blk);
        g.b = nullptr;
    }
    DestroyFnBlockInline(&blk);
    return ret;
}

// 0x140174730: ignores strings longer than 0xfff bytes.
std::uint64_t Invoke_174730(void** functor, std::uint32_t* a2, std::string* a3, std::uint32_t* a4,
                            std::uint8_t* a5) {
    if (a3->size() > 0xfff) return reinterpret_cast<std::uint64_t>(a5);
    void* target = F(void*, *functor, 0x288);
    std::uint32_t b = *a5;
    std::uint32_t v2 = *a2;
    std::uint32_t v4 = *a4;
    return sub_14016fab0(target, v2, a3, v4, b);
}

// 0x140174760: AudioManager slot 0x20 (play by name) unless it is the stub.
void Invoke_174760(void* /*functor*/, const std::string* name) {
    void* am = sub_14030d300();
    using PlayFn = std::uint64_t (*)(void*, std::string*, std::uint32_t, std::uint32_t, std::uint32_t,
                                     std::uint32_t);
    PlayFn fn = GB_VCALL(std::uint64_t(void*, std::string*, std::uint32_t, std::uint32_t, std::uint32_t,
                                       std::uint32_t),
                         am, 0x20);
    std::string tmp(*name);
    if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1405c0240)) fn(am, &tmp, 0, 0, 1, 0);
}

// 0x140174880: AudioManager slot 0x68 unless it is the stub 0x14011fe60.
std::uint64_t Invoke_174880(void* /*functor*/, std::uint8_t* a2, std::uint8_t* a3, std::uint32_t* a4,
                            std::int32_t* a5, std::uint8_t* a6) {
    std::uint32_t v2 = *a2;
    std::uint32_t v3 = *a3;
    std::uint32_t v4 = *a4;
    std::int32_t v5 = *a5;
    std::uint32_t v6 = *a6;
    void* am = sub_14030d300();
    using Fn = std::uint64_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t,
                                 std::uint32_t);
    Fn fn = GB_VCALL(std::uint64_t(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t,
                                   std::uint32_t),
                     am, 0x68);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_14011fe60))
        return reinterpret_cast<std::uint64_t>(fn);
    return fn(am, v2, v3, v4, v5, v6);
}

// 0x1401748f0 / 0x140174900 / 0x140174910
std::uint64_t Invoke_1748f0(void** functor, void* a2, void* a3, void* a4) {
    return sub_14012ad30(*functor, a2, a3, a4);
}
std::uint64_t Invoke_174900(void** functor, void* a2, void* a3, void* a4) {
    return sub_14012ad30(*functor, a2, a3, a4);
}
std::uint64_t Invoke_174910(void** functor, void* a2, void* a3, void* a4) {
    return sub_14012ad30(*functor, a2, a3, a4);
}

// 0x140174920
void* Invoke_174920(void* ret, void** functor, const std::string* s, std::uint8_t* a4) {
    std::uint32_t flag = *a4;
    FnBlock blk;
    sub_140120190(&blk, F(void*, *functor, 0xa30));
    {
        FnBlockGuard g{&blk};
        {
            std::string tmp(*s);
            sub_140832f40(ret, &tmp, flag, &blk);
        }
        g.b = nullptr;
    }
    DestroyFnBlockInline(&blk);
    return ret;
}

// 0x140174ae0
void Invoke_174ae0(void** functor, const void* s) {
    sub_140ad2440(static_cast<char*>(*functor) + 0x1220, s);
}

namespace {
void InitTankIdName(RawString* k) {
    k->p = k->buf;
    std::memcpy(k->buf, "tankid_name", 12);
    k->len = 11;
}
}  // namespace

// 0x140174af0: sets the "tankid_name" widget text, then owner+0x1200.
void Invoke_174af0(void** functor, const void* s) {
    {
        RawString key;
        InitTankIdName(&key);
        char* w = static_cast<char*>(sub_1405cfad0(F(void*, *functor, 0xa30), &key));
        F(std::int32_t, w, 0) = 2;
        sub_140ad2440(w + 0x20, s);
        void* cb = F(void*, w, 0x40);
        if (cb != nullptr) sub_140088ca0(F(void*, cb, 0x8), w);
    }
    sub_140ad2440(static_cast<char*>(*functor) + 0x1200, s);
}

// 0x140174bc0
void Invoke_174bc0(void** functor, const void* s) {
    char* owner = static_cast<char*>(*functor);
    F(std::uint8_t, owner, 0x11d8) = 1;
    sub_140ad2440(owner + 0x1200, s);
    RawString key;
    InitTankIdName(&key);
    char* w = static_cast<char*>(sub_1405cfad0(F(void*, *functor, 0xa30), &key));
    F(std::int32_t, w, 0) = 2;
    sub_140ad2440(w + 0x20, s);
    void* cb = F(void*, w, 0x40);
    if (cb != nullptr) sub_140088ca0(F(void*, cb, 0x8), w);
}

// 0x140174c90
std::uint64_t Invoke_174c90(void** functor) {
    {
        RawString key;
        key.p = key.buf;
        std::memcpy(key.buf, "tankid_checkbox", 16);
        key.len = 15;
        char* w = static_cast<char*>(sub_1405cfad0(F(void*, *functor, 0xa30), &key));
        void* cb = F(void*, w, 0x40);
        F(std::int32_t, w, 0) = 5;
        F(std::int32_t, w, 0x10) = 1;
        if (cb != nullptr) sub_140088ca0(F(void*, cb, 0x8), w);
    }
    char* owner = static_cast<char*>(*functor);
    return sub_14016f110(F(void*, owner, 0x58), owner + 0x1200, owner + 0x1220);
}

// 0x140174d60
void Invoke_174d60(void** functor) {
    char* o = static_cast<char*>(*functor);
    void** holder = F(void**, o, 0x890);
    if (holder != nullptr) {
        char* x = static_cast<char*>(*holder);
        F(std::uint8_t, x, 0x22a) = 1;
        if (F(std::uint8_t, x, 0x22c) != 0) {
            F(std::uint8_t, x, 0x22d) = 1;
        } else {
            sub_1406e4110(x, 0);
            void** h2 = F(void**, x, 0xd0);
            if (h2 != nullptr) {
                char* y = static_cast<char*>(*h2);
                if (F(std::uint8_t, y, 0x92) != 0)
                    F(std::uint8_t, y, 0x93) = 1;
                else
                    sub_14071df70(y);
            }
        }
    }
    if (F(void*, o, 0x898) != nullptr) sub_140495e30(F(void*, o, 0x898));
    if (F(void*, o, 0x8c8) != nullptr) sub_14049e5b0(F(void*, o, 0x8c8));
    F(std::uint16_t, o, 0x8e0) = 0;
    if (F(void*, o, 0x8a8) != nullptr) sub_140677da0(F(void*, o, 0x8a8));
    char* p = static_cast<char*>(*functor);
    if (F(std::uint8_t, p, 0x32a6) == 0) return;
    if (F(std::uint8_t, p, 0x11bc) == 0) return;
    sub_140757530(p + 0x1030);
    char* q = static_cast<char*>(*functor);
    F(std::int32_t, q, 0x3230) += 1;
    sub_140089660(F(void*, q, 0x1c8), nullptr, nullptr, nullptr);
    char* r = static_cast<char*>(*functor);
    F(std::uint16_t, r, 0x3178) = 0;
    F(std::uint8_t, r, 0x317a) = 1;
}

namespace {
struct ByteVec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
    ~ByteVec() {
        if (begin != nullptr) sub_140af1ff0(begin, cap - begin);
    }
};

// ENetPacket allocated in one block with its data (data at +0x30).
struct Packet {
    std::uint64_t referenceCount;  // +0x00
    std::uint32_t flags;           // +0x08
    std::uint32_t pad_0c;
    std::uint8_t* data;            // +0x10
    std::uint64_t dataLength;      // +0x18
    void (*freeCallback)(Packet*); // +0x20
    void* userData;                // +0x28
};
static_assert(offsetof(Packet, freeCallback) == 0x20);

using QpcFn = std::int32_t (*)(std::int64_t*);
using SysToFtFn = std::int32_t (*)(void*, std::int64_t*);
using GetFtFn = void (*)(std::int64_t*);

struct SysTime {
    std::uint16_t wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
};
}  // namespace

// 0x140174e80: send a reliable packet built from the serialized vector, then
// store elapsed seconds-like counter at peerOwner+0xa0.
void Invoke_174e80(void** functor, void* a2) {
    char* o = static_cast<char*>(*functor);
    ByteVec vec;
    sub_14073e980(&vec, a2);
    void* peer = F(void*, o, 0xf48);
    if (peer == nullptr || F(std::int32_t, o, 0xf50) != 2 || vec.end == vec.begin) return;
    std::uint64_t n = static_cast<std::uint64_t>(vec.end - vec.begin);
    Packet* pk = static_cast<Packet*>(std::malloc(n + 0x30));
    if (pk == nullptr) std::abort();
    pk->data = reinterpret_cast<std::uint8_t*>(pk) + 0x30;
    if (vec.begin != nullptr) std::memcpy(pk->data, vec.begin, n);
    pk->referenceCount = 0;
    pk->flags = 1;
    pk->dataLength = n;
    pk->freeCallback = nullptr;
    pk->userData = nullptr;
    if (sub_1403f5e90(peer, pk) == -1) {
        if (pk->freeCallback != nullptr) pk->freeCallback(pk);
        std::free(pk);
        return;
    }
    char* s = F(char*, o, 0xf40);
    if (F(std::int32_t, s, 0x2b84) != 0 && F(std::int32_t, s, 0x68) != 8) return;

    std::int32_t* init = GB_G(std::int32_t*, 0x140d09360);
    std::int64_t now;
    if (*init == 0) {
        *init = 1;
        std::int64_t freq;
        std::int32_t ok = GB_G(QpcFn, 0x140df4598)(&freq);  // QueryPerformanceFrequency
        std::int32_t* hasQpc = GB_G(std::int32_t*, 0x140d09370);
        *hasQpc = ok;
        double div;
        if (ok != 0) {
            GB_G(QpcFn, 0x140df4590)(GB_G(std::int64_t*, 0x140d09390));  // QueryPerformanceCounter
            div = static_cast<double>(freq) / 1000000.0;
        } else {
            SysTime st;
            st.wYear = 0x7b2;
            st.wMonth = 1;
            st.wDay = 1;
            st.wHour = 0;
            st.wMinute = 0;
            st.wSecond = 0;
            st.wMilliseconds = 0;
            std::int64_t ft;
            GB_G(SysToFtFn, 0x140df4620)(&st, &ft);  // SystemTimeToFileTime
            *GB_G(std::int64_t*, 0x140d09390) = ft;
            div = 10.0;
        }
        *GB_G(double*, 0x140d09380) = div;
    }
    if (*GB_G(std::int32_t*, 0x140d09370) != 0) {
        GB_G(QpcFn, 0x140df4590)(&now);
    } else {
        GB_G(GetFtFn, 0x140df4508)(&now);  // GetSystemTimeAsFileTime
    }
    double d = static_cast<double>(now - *GB_G(std::int64_t*, 0x140d09390));
    d = d / *GB_G(double*, 0x140d09380);
    std::int64_t us = static_cast<std::int64_t>(d);
    std::int64_t sec = us / 1000000;
    std::int64_t rem = us - sec * 1000000;
    std::int32_t nsPart = static_cast<std::int32_t>(rem) * 1000;
    std::int64_t t = static_cast<std::int64_t>(static_cast<std::int32_t>(sec)) * 1000000000 +
                     static_cast<std::int64_t>(nsPart);
    std::int64_t* base = GB_G(std::int64_t*, 0x140d09320);
    std::int64_t b = *base;
    std::uint32_t value;
    if (b == 0) {
        std::int64_t expected = 0;
        __atomic_compare_exchange_n(base, &expected, t - 1000000, false, __ATOMIC_SEQ_CST,
                                    __ATOMIC_SEQ_CST);
        b = expected;
        if (b == 0) {
            value = 1;
            goto store;
        }
    }
    value = static_cast<std::uint32_t>(static_cast<std::uint64_t>(t - b) / 1000000u);
store:
    F(std::uint32_t, s, 0xa0) = value;
    sub_1405ad850(s, 0, 0);
}

// 0x1401751b0
std::uint64_t Invoke_1751b0(void** functor, void* a2, void* a3, void* a4) {
    return sub_14013fa00(*functor, a2, a3, a4);
}

// 0x1401751c0: start a server connection (address, port).
std::uint64_t Invoke_1751c0(void** functor, void* address, std::uint16_t* port, void* a4) {
    std::uint16_t p = *port;
    sub_140ad2440(static_cast<char*>(*functor) + 0x12e0, a4);
    sub_140ad2440(static_cast<char*>(*functor) + 0x14c8, address);
    char* o = static_cast<char*>(*functor);
    F(std::int32_t, o, 0x1550) += 1;
    F(std::uint16_t, o, 0x1528) = p;
    F(std::int32_t, o, 0xa28) = 3;
    F(std::uint8_t, o, 0x32a6) = 0;
    std::uint64_t r = sub_140539010();
    if (static_cast<std::uint8_t>(r) == 0) return r;
    char* net = static_cast<char*>(*functor) + 0xf40;
    void* app = App();
    std::uint32_t ver = F(std::uint32_t, app, 0x1cc);
    std::uint32_t pp = F(std::uint16_t, *functor, 0x1528);
    r = sub_1405bc580(net, address, pp, ver);
    if (static_cast<std::uint8_t>(r) != 0) return r;
    void* owner = *functor;
    {
        RawString msg;
        char alloc;
        sub_140075c40(&msg, GB_GP(const char, 0x140be3200), &alloc);  // "`4Unable to connect to the network.``"
        sub_14012ad30(owner, &msg, nullptr, nullptr);
    }
    F(std::int32_t, *functor, 0xa28) = 9;
    return 0;
}

// 0x1401752e0: rcx <- rdx, other registers unchanged.
std::uint64_t Invoke_1752e0(void* /*functor*/, void* a2, void* a3, void* a4) {
    return sub_1405c20c0(a2, a2, a3, a4);
}

}  // namespace gt::enet

GB_HOOK(0x140173840, gt::enet::Invoke_173840)
GB_HOOK(0x1401738a0, gt::enet::Invoke_1738a0)
GB_HOOK(0x1401738c0, gt::enet::Invoke_1738c0)
GB_HOOK(0x1401738e0, gt::enet::Invoke_1738e0)
GB_HOOK(0x140173910, gt::enet::Invoke_173910)
GB_HOOK(0x140173ac0, gt::enet::Invoke_173ac0)
GB_HOOK(0x140173ad0, gt::enet::Invoke_173ad0)
GB_HOOK(0x140173ae0, gt::enet::Invoke_173ae0)
GB_HOOK(0x140173af0, gt::enet::Invoke_173af0)
GB_HOOK(0x140173b00, gt::enet::Invoke_173b00)
GB_HOOK(0x140173b80, gt::enet::Invoke_173b80)
GB_HOOK(0x140173fe0, gt::enet::Invoke_173fe0)
GB_HOOK(0x140174050, gt::enet::Invoke_174050)
GB_HOOK(0x1401740c0, gt::enet::Invoke_1740c0)
GB_HOOK(0x140174180, gt::enet::Invoke_174180)
GB_HOOK(0x1401741f0, gt::enet::Invoke_1741f0)
GB_HOOK(0x140174270, gt::enet::Invoke_174270)
GB_HOOK(0x1401742a0, gt::enet::Invoke_1742a0)
GB_HOOK(0x1401742b0, gt::enet::Invoke_1742b0)
GB_HOOK(0x1401742c0, gt::enet::Invoke_1742c0)
GB_HOOK(0x1401743b0, gt::enet::Invoke_1743b0)
GB_HOOK(0x140174460, gt::enet::Invoke_174460)
GB_HOOK(0x140174550, gt::enet::Invoke_174550)
GB_HOOK(0x140174640, gt::enet::Invoke_174640)
GB_HOOK(0x140174730, gt::enet::Invoke_174730)
GB_HOOK(0x140174760, gt::enet::Invoke_174760)
GB_HOOK(0x140174880, gt::enet::Invoke_174880)
GB_HOOK(0x1401748f0, gt::enet::Invoke_1748f0)
GB_HOOK(0x140174900, gt::enet::Invoke_174900)
GB_HOOK(0x140174910, gt::enet::Invoke_174910)
GB_HOOK(0x140174920, gt::enet::Invoke_174920)
GB_HOOK(0x140174ae0, gt::enet::Invoke_174ae0)
GB_HOOK(0x140174af0, gt::enet::Invoke_174af0)
GB_HOOK(0x140174bc0, gt::enet::Invoke_174bc0)
GB_HOOK(0x140174c90, gt::enet::Invoke_174c90)
GB_HOOK(0x140174d60, gt::enet::Invoke_174d60)
GB_HOOK(0x140174e80, gt::enet::Invoke_174e80)
GB_HOOK(0x1401751b0, gt::enet::Invoke_1751b0)
GB_HOOK(0x1401751c0, gt::enet::Invoke_1751c0)
GB_HOOK(0x1401752e0, gt::enet::Invoke_1752e0)
