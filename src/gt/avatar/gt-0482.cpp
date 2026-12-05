// Batch gt-0482 (index 481): 0x1407ffe80 .. 0x14080310e (pet battle native owners).
// std::function invokers of the NativePetBattleOwners lambdas (typed pet,
// pet battle storage string fields, AvatarRenderData refresh, owner host
// forwarders: MessageManager::SendGame, PlayPositioned, GetTick,
// EnableTouchControls, AudioManager::StopMusic, Background::SetupSpecific,
// WorldRenderer::ForceBackground, NetAvatar word owner), the "native owner
// host" check (0x1408023e0) and NativePetBattleOwners::Bind(PetBattleEventServices&)
// (0x140800900, named by the RTTI of the lambda managers it installs).
// Translated from text/chunks/1407f7110.asm, cross-checked with Hex-Rays.
//
// The owners object ("app" below, the captured pointer *functor) is not owned
// by a struct header; fields are reached at the observed offsets:
//   +0x1350  u64 key of the current battle storage
//   +0x1488  std::map<u64, Storage*> header (root +0x1490); node: left +0x10,
//            right +0x18, key +0x20, value +0x28
//   +0x1e0/+0x200/+0x220  std::function copied into the renderer refresh
//   +0x40 .. +0x2a0       owner host std::functions (see each invoker)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;
using gt::enet::StdFunctionManager;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                  // std::__throw_out_of_range_fmt
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac60b0(void* exc, void* what_str);                          // runtime_error(const std::string&)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140aa9330(void* exc, const char* what);                        // out_of_range(const char*)
void sub_140aa9490(void* exc);                                          // ~out_of_range()
void sub_140075c40(void* str, const char* s, void* alloc);              // std::string(const char*, const allocator&)
void* sub_140ad0ee0(void* str, const char* s);                          // std::string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                               // std::string(std::string&&)
void sub_140acf650(void* str);                                          // std::string::~string()
void sub_140ad1790(void* str, std::uint64_t n, std::uint64_t c);        // std::string::resize(n, c)
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1,
                    const char* s, std::uint64_t len2);                 // std::string::_M_replace
// memcpy: std::memcpy binds to the original import thunk 0x1409e1470

// game code
RawStdFunction* sub_1408023e0(void* owner_fn, const char* name);       // native owner host check (this file)
std::uint64_t sub_1407f4020(void* app, std::uint64_t key, std::uint64_t pet);
void sub_1407fc7c0(void* functor, std::uint64_t token, std::uint64_t a3, void* a4, void* a5);
void* sub_1407f3f70(void* app, std::uint64_t key);
void sub_1407f3c10(void* renderer);
void sub_1407d5710(void* a, void* b, void* fns);
void sub_1407f3e80(void* renderer);
std::int32_t sub_1407ca770(void* a, std::uint64_t id);
void sub_1407fe6d0(void* owners, void* fn);
std::uint64_t sub_14078f310(void* avatar, std::uint64_t off, std::uint64_t value);

// std::function managers / invokers installed by NativePetBattleOwners::Bind
// (only their addresses are used here)
void sub_140805870(); void sub_140805840();
void sub_1407e7640(); void sub_1407e8d20();
void sub_1407e7680(); void sub_1407e9fe0();
void sub_1407e76c0(); void sub_1407ea2f0();
void sub_1407e7700(); void sub_1407e9980();
void sub_1407e7730(); void sub_1407e9dd0();
void sub_1407e7760(); void sub_1407ebc10();
void sub_14087db80(); void sub_1408878d0();
void sub_14087dbc0(); void sub_140880830();
void sub_140887c00(); void sub_140891c10();
void sub_140887c40(); void sub_140887f70();
void sub_14087e240(); void sub_14087e2d0();
void sub_140806810(); void sub_1408061c0();
void sub_140806a90(); void sub_140806270();
void sub_140806bd0(); void sub_140806320();
void sub_140806d10(); void sub_1408063a0();
void sub_140806e50(); void sub_1408063f0();
void sub_140806f90(); void sub_140806490();
void sub_1408070d0(); void sub_1408064e0();
void sub_1408066d0(); void sub_1408092b0();
void sub_140805970(); void sub_1408058b0();
void sub_1408059b0(); void sub_14080bb70();
void sub_1408059f0(); void sub_14080bc10();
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

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// "pet battle typed pet requested outside a battle service"
[[noreturn]] void ThrowTypedPetOutside() { ThrowLogicError(GB_GP(const char, 0x140cb8ad0)); }
// "pet battle string offset"
[[noreturn]] void ThrowStringOffset() { ThrowOutOfRange(GB_GP(const char, 0x140cb88cd)); }
// "pet battle storage was not constructed by the native owners"
[[noreturn]] void ThrowStorage() { ThrowOutOfRange(GB_GP(const char, 0x140cb88e8)); }
// "pet battle AvatarRenderData offset"
[[noreturn]] void ThrowRenderDataOffset() { ThrowOutOfRange(GB_GP(const char, 0x140cb8b10)); }
// "pet battle renderer is not constructed"
[[noreturn]] void ThrowRendererMissing() { ThrowLogicError(GB_GP(const char, 0x140cb8b38)); }
// "pet battle GameLogic token"
[[noreturn]] void ThrowGameLogicToken() { ThrowRuntimeError(GB_GP(const char, 0x140cb895b)); }

// std::function destroy on scope exit (manager op 3 == __destroy_functor).
struct FunctionGuard {
    RawStdFunction* fn;
    ~FunctionGuard() {
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
};

// Four std::function objects built on the stack and handed to 0x1407d5710;
// destroyed last-to-first.
struct FunctionQuad {
    RawStdFunction f[4];
};
struct QuadGuard {
    FunctionQuad* q;
    ~QuadGuard() {
        for (int i = 3; i >= 0; --i) {
            if (q->f[i].manager != nullptr) q->f[i].manager(&q->f[i], &q->f[i], 3);
        }
    }
};

inline char* App(void* const* functor) { return static_cast<char*>(*functor); }

// std::map<u64, Storage*>::lower_bound(key) at app+0x1488, walked like the original.
inline char* StorageNode(char* app, std::uint64_t key) {
    char* header = app + 0x1488;
    char* x = GB_FIELD(char*, app, 0x1490);
    char* y = header;
    if (x == nullptr) return nullptr;
    while (x != nullptr) {
        if (GB_FIELD(std::uint64_t, x, 0x20) < key) {
            x = GB_FIELD(char*, x, 0x18);
        } else {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        }
    }
    if (header == y || key < GB_FIELD(std::uint64_t, y, 0x20)) return nullptr;
    return y;
}

// std::string field of the pet battle storage selected by the network offset.
std::uint64_t* StorageString(char* app, std::uint64_t key, std::uint32_t off) {
    if (off <= 0x13) ThrowStringOffset();
    char* node = StorageNode(app, key);
    if (node == nullptr) ThrowStorage();
    bool high = off > 0x16d7;
    std::uint32_t idx = off - 0x14 - (off >= 0x16d8 ? 0x16c4u : 0u);
    char* val = GB_FIELD(char*, node, 0x28);
    std::uint64_t adj = high ? 0 : 0xfffffffffffffe20ull;
    std::uint64_t base;
    if (idx == 0x26c) {
        base = 0x230;
    } else if (idx > 0x26c) {
        if (idx != 0x16bc) ThrowStringOffset();
        base = 0x250;
    } else if (idx == 0) {
        base = 0x1f0;
    } else {
        if (idx != 0xc) ThrowStringOffset();
        base = 0x210;
    }
    return reinterpret_cast<std::uint64_t*>(val + adj + base);
}

// function(src).swap(*dst) with the temporary destroyed afterwards.
void CopyAssign(RawStdFunction* dst, const RawStdFunction* src) {
    RawStdFunction tmp{};
    FunctionGuard g{&tmp};
    if (src->manager != nullptr) {
        src->manager(&tmp, src, 2);
        tmp.manager = src->manager;
        tmp.invoker = src->invoker;
    }
    RawStdFunction t = tmp;
    tmp = *dst;
    *dst = t;
}

// The renderer refresh shared by 0x1408003f0 and 0x140802620.
void RefreshRenderer(void** renderer, char* app, FunctionQuad* q) {
    (void)app;
    sub_1407f3c10(renderer);
    sub_1407d5710(renderer[0x17], renderer[0], q);
    sub_1407f3e80(renderer);
    if (sub_1407ca770(renderer[0], 0x111c) == 0) {
        GB_FIELD(std::uint64_t, renderer, 0x118) = 0;
        GB_FIELD(std::uint32_t, renderer, 0x1b4) = 0;
    }
}

void FillQuad(FunctionQuad* q, char* app) {
    CopyAssign(&q->f[0], reinterpret_cast<RawStdFunction*>(app + 0x1e0));
    CopyAssign(&q->f[1], reinterpret_cast<RawStdFunction*>(app + 0x200));
    CopyAssign(&q->f[2], reinterpret_cast<RawStdFunction*>(app + 0x220));
}

inline RawStdFunction* Owner(void* const* functor, std::uint64_t off, std::uint64_t lit) {
    return sub_1408023e0(App(functor) + off, GB_GP(const char, lit));
}

template <class Sig>
inline Sig* Inv(RawStdFunction* fn) {
    return reinterpret_cast<Sig*>(fn->invoker);
}

// [*functor] pet-battle typed pet lambda: requires a current battle key.
std::uint64_t TypedPet(void* const* functor, const std::uint32_t* pet) {
    char* app = App(functor);
    std::uint32_t p = *pet;
    std::uint64_t key = GB_FIELD(std::uint64_t, app, 0x1350);
    if (key == 0) ThrowTypedPetOutside();
    return sub_1407f4020(app, key, p);
}

}  // namespace

// 0x1407ffe80 / 0x1407ffef0 / 0x1407fff80: three typed pet lambdas with the
// same body.
std::uint64_t PetBattle_TypedPet_ffe80(void* const* functor, const std::uint32_t* pet) {
    return TypedPet(functor, pet);
}
std::uint64_t PetBattle_TypedPet_ffef0(void* const* functor, const std::uint32_t* pet) {
    return TypedPet(functor, pet);
}
std::uint64_t PetBattle_TypedPet_fff80(void* const* functor, const std::uint32_t* pet) {
    return TypedPet(functor, pet);
}

// 0x1407fff60: select the battle key and forward to 0x1407f4020.
std::uint64_t PetBattle_SelectTypedPet(void* const* functor, std::uint64_t key, const std::uint32_t* pet) {
    std::uint32_t p = *pet;
    char* app = App(functor);
    GB_FIELD(std::uint64_t, app, 0x1350) = key;
    return sub_1407f4020(app, key, p);
}

// 0x1407ffff0: WorldRenderer token lambda, forwards the functor itself.
void PetBattle_WorldRendererToken(void* functor, const std::uint32_t* token, const std::uint32_t* a3,
                                  void* a4, void* a5) {
    std::uint32_t v3 = *a3;
    std::uint32_t t = *token;
    sub_1407fc7c0(functor, t, v3, a4, a5);
}

// 0x140800000: read a u16-length-prefixed string into a storage string field.
void PetBattle_ReadStorageString(void* const* functor, std::uint64_t key, const std::uint32_t* off,
                                 const std::uint8_t* const* data, std::int32_t* pos) {
    std::uint32_t o = *off;
    char* app = App(functor);
    const std::uint8_t* d = *data;
    GB_FIELD(std::uint64_t, app, 0x1350) = key;
    std::uint64_t* str = StorageString(app, key, o);
    std::int32_t p = *pos;
    std::uint64_t len = *reinterpret_cast<const std::uint16_t*>(d + static_cast<std::int64_t>(p));
    *pos = p + 2;
    sub_140ad1790(str, len, 0);
    std::memcpy(reinterpret_cast<void*>(str[0]), d + static_cast<std::int64_t>(*pos), len);
    *pos += static_cast<std::int32_t>(len);
}

// 0x140800210: clear a storage string field (assign "").
void* PetBattle_ClearStorageString(void* const* functor, std::uint64_t key, const std::uint32_t* off) {
    std::uint32_t o = *off;
    char* app = App(functor);
    GB_FIELD(std::uint64_t, app, 0x1350) = key;
    std::uint64_t* str = StorageString(app, key, o);
    return sub_140acf670(str, 0, str[1], GB_GP(const char, 0x140cb8b08), 0);
}

// 0x1408003f0: refresh the AvatarRenderData renderer of the selected storage.
void PetBattle_RefreshRenderData(void* const* functor, std::uint64_t key, const std::int32_t* which) {
    char* app = App(functor);
    std::int32_t w = *which;
    GB_FIELD(std::uint64_t, app, 0x1350) = key;
    FunctionQuad q{};
    QuadGuard qg{&q};
    FillQuad(&q, app);
    std::uint64_t off;
    if (w == 0x4e0) {
        off = 0x90;
    } else {
        if (w != 0x1ba4) ThrowRenderDataOffset();
        off = 0x270;
    }
    char* node = StorageNode(App(functor), key);
    if (node == nullptr) ThrowStorage();
    void** renderer = GB_FIELD(void**, GB_FIELD(char*, node, 0x28), off + 0x10);
    if (renderer == nullptr) ThrowRendererMissing();
    RefreshRenderer(renderer, app, &q);
}

// 0x140800900: NativePetBattleOwners::Bind(PetBattleEventServices&)
namespace {

inline StdFunctionManager M(void (*f)()) { return reinterpret_cast<StdFunctionManager>(f); }
inline void* I(void (*f)()) { return reinterpret_cast<void*>(f); }

// slot = <locally stored lambda {s0, s1}> (temporary swapped in, old destroyed;
// the old manager equal to `skip` is known to be a no-op and not called).
void AssignLocal(RawStdFunction* slot, std::uint64_t s0, std::uint64_t s1, StdFunctionManager m, void* inv,
                 StdFunctionManager skip) {
    RawStdFunction old = *slot;
    slot->storage[0] = s0;
    slot->storage[1] = s1;
    slot->manager = m;
    slot->invoker = inv;
    if (old.manager != nullptr && old.manager != skip) old.manager(&old, &old, 3);
}

// slot = [owners, prev = slot]{...}  (heap stored 40-byte lambda).
void Wrap(RawStdFunction* slot, void* owners, StdFunctionManager m, void* inv, StdFunctionManager skip) {
    RawStdFunction prev{};
    FunctionGuard gp{&prev};
    if (slot->manager != nullptr) {
        slot->manager(&prev, slot, 2);
        prev.manager = slot->manager;
        prev.invoker = slot->invoker;
    }
    struct {
        void* owners;
        RawStdFunction fn;
    } lam{owners, {}};
    FunctionGuard gl{&lam.fn};
    if (prev.manager != nullptr) {
        prev.manager(&lam.fn, &prev, 2);
        lam.fn.manager = prev.manager;
        lam.fn.invoker = prev.invoker;
    }
    std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(0x28));
    p[0] = reinterpret_cast<std::uint64_t>(lam.owners);
    p[3] = 0;
    p[4] = reinterpret_cast<std::uint64_t>(lam.fn.invoker);
    p[1] = 0;
    p[2] = 0;
    if (lam.fn.manager != nullptr) {
        p[3] = reinterpret_cast<std::uint64_t>(lam.fn.manager);
        lam.fn.manager = nullptr;
        lam.fn.invoker = nullptr;
        p[1] = lam.fn.storage[0];
        p[2] = lam.fn.storage[1];
    }
    AssignLocal(slot, reinterpret_cast<std::uint64_t>(p), 0, m, inv, skip);
}

}  // namespace

void NativePetBattleOwners_Bind(char* owners, char* services) {
    RawStdFunction* s = reinterpret_cast<RawStdFunction*>(services);
    std::uint64_t o = reinterpret_cast<std::uint64_t>(owners);
    AssignLocal(&s[0x00 / 0x20], o, 0, M(sub_140805870), I(sub_140805840), nullptr);
    AssignLocal(&s[0x20 / 0x20], o + 0x300, 0, M(sub_1407e7640), I(sub_1407e8d20), nullptr);
    AssignLocal(&s[0xc0 / 0x20], o + 0x350, 0, M(sub_1407e7680), I(sub_1407e9fe0), M(sub_1407e7680));
    AssignLocal(&s[0x1a0 / 0x20], o + 0x350, 0, M(sub_1407e76c0), I(sub_1407ea2f0), M(sub_1407e76c0));
    AssignLocal(&s[0x120 / 0x20], 0, 0, M(sub_1407e7700), I(sub_1407e9980), M(sub_1407e7700));
    AssignLocal(&s[0x140 / 0x20], 0, 0, M(sub_1407e7730), I(sub_1407e9dd0), M(sub_1407e7730));
    AssignLocal(&s[0x180 / 0x20], o + 0x7b0, 0, M(sub_1407e7760), I(sub_1407ebc10), nullptr);
    AssignLocal(&s[0xe0 / 0x20], o + 0x7f0, 0, M(sub_14087db80), I(sub_1408878d0), nullptr);
    AssignLocal(&s[0x160 / 0x20], o + 0x910, 0, M(sub_14087dbc0), I(sub_140880830), M(sub_14087dbc0));
    AssignLocal(&s[0x100 / 0x20], o + 0xa50, 0, M(sub_140887c00), I(sub_140891c10), M(sub_140887c00));
    AssignLocal(&s[0x1c0 / 0x20], o + 0xbf8, 0, M(sub_140887c40), I(sub_140887f70), M(sub_140887c40));
    {
        std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(0x18));
        p[1] = o + 0xf50;
        p[2] = o + 0xcf8;
        p[0] = o + 0x300;
        AssignLocal(&s[0xa0 / 0x20], reinterpret_cast<std::uint64_t>(p), 0, M(sub_14087e240), I(sub_14087e2d0),
                    nullptr);
    }
    Wrap(&s[0xc0 / 0x20], owners, M(sub_140806810), I(sub_1408061c0), M(sub_1407e7680));
    sub_1407fe6d0(owners, services + 0xe0);
    Wrap(&s[0x100 / 0x20], owners, M(sub_140806a90), I(sub_140806270), M(sub_140887c00));
    Wrap(&s[0x120 / 0x20], owners, M(sub_140806bd0), I(sub_140806320), M(sub_1407e7700));
    Wrap(&s[0x140 / 0x20], owners, M(sub_140806d10), I(sub_1408063a0), M(sub_1407e7730));
    Wrap(&s[0x160 / 0x20], owners, M(sub_140806e50), I(sub_1408063f0), M(sub_14087dbc0));
    sub_1407fe6d0(owners, services + 0x180);
    Wrap(&s[0x1a0 / 0x20], owners, M(sub_140806f90), I(sub_140806490), M(sub_1407e76c0));
    Wrap(&s[0x1c0 / 0x20], owners, M(sub_1408070d0), I(sub_1408064e0), M(sub_140887c40));
    Wrap(&s[0xa0 / 0x20], owners, M(sub_1408066d0), I(sub_1408092b0), nullptr);
    AssignLocal(&s[0x40 / 0x20], o, 0, M(sub_140805970), I(sub_1408058b0), nullptr);
    AssignLocal(&s[0x60 / 0x20], o, 0, M(sub_1408059b0), I(sub_14080bb70), nullptr);
    AssignLocal(&s[0x80 / 0x20], o, 0, M(sub_1408059f0), I(sub_14080bc10), nullptr);
}

// 0x1408023e0: owner host std::function check; throws
// std::runtime_error("Native pet battle owner: host " + name + " unavailable").
namespace {
struct StrBuf {
    alignas(8) std::uint8_t raw[32];
};
struct StrGuard {
    StrBuf* s;
    ~StrGuard() { sub_140acf650(s); }
};
}  // namespace

RawStdFunction* PetBattle_RequireOwner(RawStdFunction* fn, const char* name) {
    if (fn->manager != nullptr) return fn;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard eg{exc, true};
        char alloc;
        StrBuf s80;
        sub_140075c40(&s80, GB_GP(const char, 0x140cb8b60), &alloc);  // "Native pet battle owner: host "
        StrGuard g80{&s80};
        void* r = sub_140ad0ee0(&s80, name);
        StrBuf s60;
        sub_140ad27c0(&s60, r);
        StrGuard g60{&s60};
        r = sub_140ad0ee0(&s60, GB_GP(const char, 0x140cb8b7f));  // " unavailable"
        StrBuf s40;
        sub_140ad27c0(&s40, r);
        StrGuard g40{&s40};
        sub_140ac60b0(exc, &s40);
        eg.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// 0x140802510: "GetApp()+0x180 frame delta" host (owners+0x1a0), tail call.
std::uint64_t PetBattle_FrameDelta(void* const* functor) {
    RawStdFunction* fn = Owner(functor, 0x1a0, 0x140cb8b8c);
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*)>(fn)(fn);
}

// 0x140802550: "MessageManager::SendGame" host (owners+0x140).
std::uint64_t PetBattle_SendGame(void* const* functor, const std::int32_t* token, const std::int32_t* a3,
                                 void* a4, const std::int32_t* a5, const std::int32_t* a6) {
    std::int32_t v6 = *a6;
    std::int32_t v3 = *a3;
    char* app = App(functor);
    std::int32_t v5 = *a5;
    if (*token != 0x4000000) ThrowRuntimeError(GB_GP(const char, 0x140cb8ba8));  // "pet battle MessageManager token"
    RawStdFunction* fn = sub_1408023e0(app + 0x140, GB_GP(const char, 0x140cb8bc8));
    std::int32_t l34 = v3;
    std::int32_t l38 = v5;
    std::int32_t l3c = v6;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, std::int32_t*, void*, std::int32_t*, std::int32_t*)>(fn)(
        fn, &l34, a4, &l38, &l3c);
}

// 0x140802620: refresh the renderer through 0x1407f3f70, then notify the
// "AvatarRenderData::UpdateFromNetAvatar/OnClothingModified owners" host (+0xa0).
void PetBattle_RefreshRenderDataNotify(void* const* functor, std::uint64_t key, const std::int32_t* which,
                                       const std::int32_t* avatar) {
    std::int32_t w = *which;
    std::int32_t av = *avatar;
    char* app = App(functor);
    GB_FIELD(std::uint64_t, app, 0x1350) = key;
    std::uint64_t off;
    if (w == 0x4e0) {
        off = 0x90;
    } else {
        if (w != 0x1ba4) ThrowRenderDataOffset();
        off = 0x270;
    }
    void** renderer = GB_FIELD(void**, sub_1407f3f70(app, key), off + 0x10);
    if (renderer == nullptr) ThrowRendererMissing();
    FunctionQuad q{};
    QuadGuard qg{&q};
    char* app2 = App(functor);
    FillQuad(&q, app2);
    RefreshRenderer(renderer, app2, &q);
    RawStdFunction* fn = Owner(functor, 0xa0, 0x140cb8be8);
    std::int32_t id = av - 1;
    if (fn->manager == nullptr) sub_140b99cb0();
    Inv<void(RawStdFunction*, void*, std::int32_t*)>(fn)(fn, renderer, &id);
}

// 0x140802ad0: "PlayPositioned" host (+0x120).
std::uint64_t PetBattle_PlayPositioned(void* const* functor, const float* x, const float* y, void* a4) {
    char* app = App(functor);
    float fx = *x;
    float fy = *y;
    RawStdFunction* fn = sub_1408023e0(app + 0x120, GB_GP(const char, 0x140cb8c28));
    float l28 = fx;
    float l2c = fy;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, float*, float*, void*)>(fn)(fn, &l28, &l2c, a4);
}

// 0x140802b40: GameLogic-token PlayPositioned with a float[2] position.
std::uint64_t PetBattle_PlayPositionedPair(void* const* functor, const std::int32_t* token, const float* pos,
                                           void* a4) {
    char* app = App(functor);
    if (*token != 0x1000000) ThrowGameLogicToken();
    RawStdFunction* fn = sub_1408023e0(app + 0x120, GB_GP(const char, 0x140cb8c28));
    float y = pos[1];
    float x = pos[0];
    float l28 = x;
    float l2c = y;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, float*, float*, void*)>(fn)(fn, &l28, &l2c, a4);
}

// 0x140802bf0: GameLogic-token PlayPositioned with separate x / y.
std::uint64_t PetBattle_PlayPositionedXY(void* const* functor, const std::int32_t* token, const float* x,
                                         const float* y, void* a5) {
    float fy = *y;
    float fx = *x;
    char* app = App(functor);
    if (*token != 0x1000000) ThrowGameLogicToken();
    RawStdFunction* fn = sub_1408023e0(app + 0x120, GB_GP(const char, 0x140cb8c28));
    float l28 = fx;
    float l2c = fy;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, float*, float*, void*)>(fn)(fn, &l28, &l2c, a5);
}

// 0x140802cb0: PlayPositioned (same body as 0x140802ad0).
std::uint64_t PetBattle_PlayPositioned2(void* const* functor, const float* x, const float* y, void* a4) {
    char* app = App(functor);
    float fx = *x;
    float fy = *y;
    RawStdFunction* fn = sub_1408023e0(app + 0x120, GB_GP(const char, 0x140cb8c28));
    float l28 = fx;
    float l2c = fy;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, float*, float*, void*)>(fn)(fn, &l28, &l2c, a4);
}

namespace {
// "GetTick" host (+0x180) with one int argument.
inline std::uint64_t GetTickHost(void* const* functor, const std::int32_t* v) {
    char* app = App(functor);
    std::int32_t a = *v;
    RawStdFunction* fn = sub_1408023e0(app + 0x180, GB_GP(const char, 0x140cb8c37));
    std::int32_t l = a;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, std::int32_t*)>(fn)(fn, &l);
}
}  // namespace

// 0x140802d20 / 0x140802d60: "GetTick" host lambdas.
std::uint64_t PetBattle_GetTick_d20(void* const* functor, const std::int32_t* v) { return GetTickHost(functor, v); }
std::uint64_t PetBattle_GetTick_d60(void* const* functor, const std::int32_t* v) { return GetTickHost(functor, v); }

// 0x140802da0: "EnableTouchControls" host (+0x2a0) with bool(*v != 0).
std::uint64_t PetBattle_EnableTouchControls(void* const* functor, const std::int32_t* v) {
    char* app = App(functor);
    std::int32_t a = *v;
    RawStdFunction* fn = sub_1408023e0(app + 0x2a0, GB_GP(const char, 0x140cb8c3f));
    bool b = a != 0;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, bool*)>(fn)(fn, &b);
}

// 0x140802df0: "AudioManager::StopMusic" host (+0x280), tail call.
std::uint64_t PetBattle_StopMusic(void* const* functor) {
    RawStdFunction* fn = Owner(functor, 0x280, 0x140cb8c53);
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*)>(fn)(fn);
}

// 0x140802e30: "Background::SetupSpecific" host (+0x260).
std::uint64_t PetBattle_SetupBackground(void* const* functor, const std::int32_t* a2, const std::int32_t* a3,
                                        const std::int32_t* a4, const std::int32_t* a5, const float* a6) {
    char* app = App(functor);
    std::int32_t v2 = *a2;
    std::int32_t v4 = *a4;
    float f6 = *a6;
    std::int32_t v3 = *a3;
    std::int32_t v5 = *a5;
    RawStdFunction* fn = sub_1408023e0(app + 0x260, GB_GP(const char, 0x140cb8c6b));
    std::int32_t l3c = v2;
    std::int32_t l40 = v3;
    std::int32_t l44 = v4;
    std::int32_t l48 = v5;
    float l4c = f6;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, std::int32_t*, std::int32_t*, std::int32_t*, std::int32_t*, float*)>(
        fn)(fn, &l3c, &l40, &l44, &l48, &l4c);
}

// 0x140802ed0: "WorldRenderer::ForceBackground" host (+0x240), argument *a3.
std::uint64_t PetBattle_ForceBackground(void* const* functor, void* a2, const std::int32_t* a3) {
    (void)a2;
    char* app = App(functor);
    std::int32_t v = *a3;
    RawStdFunction* fn = sub_1408023e0(app + 0x240, GB_GP(const char, 0x140cb8c88));
    std::int32_t l = v;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint64_t(RawStdFunction*, std::int32_t*)>(fn)(fn, &l);
}

namespace {
// "NetAvatar word owner" host (+0x40): avatar record of (*avatar - 1).
inline std::uint8_t* WordOwner(char* app, std::int32_t key) {
    RawStdFunction* fn = sub_1408023e0(app + 0x40, GB_GP(const char, 0x140cb8ca7));
    std::int32_t l = key;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Inv<std::uint8_t*(RawStdFunction*, std::int32_t*)>(fn)(fn, &l);
}
}  // namespace

// 0x140802f20: NetAvatar construction field write through 0x14078f310.
std::uint64_t PetBattle_NetAvatarSetField(void* const* functor, const std::int32_t* avatar, const std::uint32_t* off,
                                          const std::uint32_t* value) {
    char* app = App(functor);
    std::int32_t key = *avatar;
    std::uint32_t v = *value;
    std::uint32_t o = *off;
    key = key - 1;
    std::uint8_t* rec = WordOwner(app, key);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb8cc0));
    return sub_14078f310(rec, o, v);
}

// 0x140802fc0: SetParentFacing: byte at record +0x85.
std::uint8_t* PetBattle_SetParentFacing(void* const* functor, const std::int32_t* avatar, const std::uint8_t* facing) {
    char* app = App(functor);
    std::int32_t key = *avatar;
    std::uint8_t f = *facing;
    key = key - 1;
    std::uint8_t* rec = WordOwner(app, key);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb8d00));
    rec[0x85] = f;
    return rec;
}

// 0x140803060: std::array<uint8_t, 0x1500>::at(*index) of the avatar record.
std::uint32_t PetBattle_NetAvatarByte(void* const* functor, const std::int32_t* avatar, const std::uint32_t* index) {
    char* app = App(functor);
    std::int32_t key = *avatar;
    std::uint32_t i = *index;
    key = key - 1;
    std::uint8_t* rec = WordOwner(app, key);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cb8cc0));
    if (i > 0x14ff) {
        sub_140b99ad0(GB_GP(const char, 0x140cb8840), static_cast<std::uint64_t>(i),
                      static_cast<std::uint64_t>(0x1500));
    }
    return rec[i];
}

}  // namespace gt::avatar

GB_HOOK(0x1407ffe80, gt::avatar::PetBattle_TypedPet_ffe80)
GB_HOOK(0x1407ffef0, gt::avatar::PetBattle_TypedPet_ffef0)
GB_HOOK(0x1407fff60, gt::avatar::PetBattle_SelectTypedPet)
GB_HOOK(0x1407fff80, gt::avatar::PetBattle_TypedPet_fff80)
GB_HOOK(0x1407ffff0, gt::avatar::PetBattle_WorldRendererToken)
GB_HOOK(0x140800000, gt::avatar::PetBattle_ReadStorageString)
GB_HOOK(0x140800210, gt::avatar::PetBattle_ClearStorageString)
GB_HOOK(0x1408003f0, gt::avatar::PetBattle_RefreshRenderData)
GB_HOOK(0x140800900, gt::avatar::NativePetBattleOwners_Bind)
GB_HOOK(0x1408023e0, gt::avatar::PetBattle_RequireOwner)
GB_HOOK(0x140802510, gt::avatar::PetBattle_FrameDelta)
GB_HOOK(0x140802550, gt::avatar::PetBattle_SendGame)
GB_HOOK(0x140802620, gt::avatar::PetBattle_RefreshRenderDataNotify)
GB_HOOK(0x140802ad0, gt::avatar::PetBattle_PlayPositioned)
GB_HOOK(0x140802b40, gt::avatar::PetBattle_PlayPositionedPair)
GB_HOOK(0x140802bf0, gt::avatar::PetBattle_PlayPositionedXY)
GB_HOOK(0x140802cb0, gt::avatar::PetBattle_PlayPositioned2)
GB_HOOK(0x140802d20, gt::avatar::PetBattle_GetTick_d20)
GB_HOOK(0x140802d60, gt::avatar::PetBattle_GetTick_d60)
GB_HOOK(0x140802da0, gt::avatar::PetBattle_EnableTouchControls)
GB_HOOK(0x140802df0, gt::avatar::PetBattle_StopMusic)
GB_HOOK(0x140802e30, gt::avatar::PetBattle_SetupBackground)
GB_HOOK(0x140802ed0, gt::avatar::PetBattle_ForceBackground)
GB_HOOK(0x140802f20, gt::avatar::PetBattle_NetAvatarSetField)
GB_HOOK(0x140802fc0, gt::avatar::PetBattle_SetParentFacing)
GB_HOOK(0x140803060, gt::avatar::PetBattle_NetAvatarByte)
