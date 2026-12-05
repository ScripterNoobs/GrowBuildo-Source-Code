// Batch gt-0485 (index 484): 0x140809700 .. 0x14080f0b0.
// "Native pet battle render" bridge: std::function owner checks, battle-word
// accessors, camera / tile helpers, small callback dispatchers and the
// Background_* name getters.  Translated from the assembly
// (rebuild-asm/text/chunks/140803110.asm), cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_484_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140aa9330(void* exc, const char* what);                        // std::out_of_range(const char*)
void sub_140aa9490(void* exc);                                          // ~out_of_range()
void sub_140aa5ba0(void* exc, const char* what);                        // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                        // std::runtime_error(const char*)
void sub_140ac60b0(void* exc, void* what_str);                          // std::runtime_error(const std::string&)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140075c40(void* str, const char* s, void* alloc);              // std::string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const char* s);                          // std::string::append(const char*)
void sub_140ad27c0(void* str, void* src);                               // std::string(std::string&&)
void sub_140acf650(void* str);                                          // ~basic_string()

// game code
void* sub_140809a80(gt::adventure::PbStdFunction* fn, const char* name);
void* sub_1408023e0(gt::adventure::PbStdFunction* fn, const char* name);
std::uint64_t sub_1407a65a0(void* camera, std::uint64_t pos);
std::int32_t sub_14073e870(void* p);
}

namespace gt::adventure {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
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

// throw std::runtime_error(msg)   (typeinfo pointer read from 0x140d06aa0)
[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::string temporary bound to the original out-of-line members.
struct OwnedString {
    alignas(8) std::uint8_t raw[32];
    explicit OwnedString(const char* s) {
        char alloc;
        sub_140075c40(raw, s, &alloc);
    }
    struct Move {};
    OwnedString(Move, void* src) { sub_140ad27c0(raw, src); }
    ~OwnedString() { sub_140acf650(raw); }
    OwnedString(const OwnedString&) = delete;
    OwnedString& operator=(const OwnedString&) = delete;
};

inline bool Empty(const PbStdFunction* fn) { return fn->manager == nullptr; }

template <class Sig>
inline Sig* Invoker(const PbStdFunction* fn) {
    return reinterpret_cast<Sig*>(fn->invoker);
}

}  // namespace

// 0x140809a20: read a u32 "battle word" at self+offset (offset <= 0x2da4).
std::uint32_t BattleWordGet_140809a20(std::uint8_t* self, std::uint32_t offset) {
    if (offset > 0x2da4) ThrowOutOfRange(GB_GP(const char, 0x140cba9df));  // "battle word"
    return GB_FIELD(std::uint32_t, self, offset);
}
GB_HOOK(0x140809a20, gt::adventure::BattleWordGet_140809a20)

// 0x140809a80: return fn when the std::function is set; otherwise throw
// std::runtime_error("Native pet battle render " + name + " owner unavailable").
PbStdFunction* RequireOwner_140809a80(PbStdFunction* fn, const char* name) {
    if (fn->manager != nullptr) return fn;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        {
            OwnedString s1(GB_GP(const char, 0x140cba9eb));  // "Native pet battle render "
            void* r1 = sub_140ad0ee0(s1.raw, name);
            OwnedString s2(OwnedString::Move{}, r1);
            void* r2 = sub_140ad0ee0(s2.raw, GB_GP(const char, 0x140cbaa05));  // " owner unavailable"
            OwnedString s3(OwnedString::Move{}, r2);
            sub_140ac60b0(exc, s3.raw);
        }
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}
GB_HOOK(0x140809a80, gt::adventure::RequireOwner_140809a80)

// 0x140809bb0: NetAvatar word read through the owner std::function at +0x1a0.
std::uint32_t NetAvatarWordGet_140809bb0(std::uint8_t** ctx, const std::int32_t* avatar_index,
                                         const std::uint32_t* word_offset) {
    std::uint32_t off = *word_offset;
    if (((off - 4u) & 0xfffffffbu) != 0 && ((off - 12u) & 0xfffffffbu) != 0)
        ThrowOutOfRange(GB_GP(const char, 0x140cbaa18));  // "...: NetAvatar word offset"
    std::int32_t key = *avatar_index - 1;
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_140809a80(reinterpret_cast<PbStdFunction*>(*ctx + 0x1a0), GB_GP(const char, 0x140cbaa48)));
    if (Empty(fn)) sub_140b99cb0();
    std::uint8_t* p = Invoker<std::uint8_t*(void*, std::int32_t*)>(fn)(fn, &key);
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cbaa58));
    return GB_FIELD(std::uint32_t, p, off);
}
GB_HOOK(0x140809bb0, gt::adventure::NetAvatarWordGet_140809bb0)

// 0x140809c90: tile token -> two floats derived from the tile's first word.
PbVec2f TileTokenPosition_140809c90(std::uint8_t** ctx, const std::uint32_t* token) {
    std::uint32_t tok = *token;
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_140809a80(reinterpret_cast<PbStdFunction*>(*ctx + 0x180), GB_GP(const char, 0x140cbaa92)));
    if (Empty(fn)) sub_140b99cb0();
    std::uint8_t* world = Invoker<std::uint8_t*(void*)>(fn)(fn);
    if (world == nullptr || GB_FIELD(std::uint8_t, world, 0x18c) == 0)
        ThrowRuntimeError(GB_GP(const char, 0x140cbaaa0));  // "...live world owner unavailable"
    if (tok <= 0x5ffffffu) ThrowOutOfRange(GB_GP(const char, 0x140cbaad8));  // "...: tile token"
    std::uint32_t rel = tok - 0x6000000u;
    std::uint32_t m = rel * 0xaaaaaaabu;
    std::uint32_t rot = (m >> 5) | (m << 27);
    if (rot > 0x2aaaaaau) ThrowOutOfRange(GB_GP(const char, 0x140cbaad8));
    std::uint64_t idx = (static_cast<std::uint64_t>(rel) * 0xaaaaaaabull) >> 38;
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, world, 0x68);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, world, 0x70);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= count) ThrowOutOfRange(GB_GP(const char, 0x140cbab00));  // "...: tile index"
    std::uint16_t w = GB_FIELD(std::uint16_t, begin, idx * 0xf8);
    float x = static_cast<float>(static_cast<std::int32_t>(w & 0xff));
    float y = static_cast<float>(static_cast<std::int32_t>(w >> 8));
    const float* mul = GB_GP(const float, 0x140cbbf70);
    const float* add = GB_GP(const float, 0x140cbbf80);
    x = x * mul[0];
    y = y * mul[1];
    PbVec2f r;
    r.x = x + add[0];
    r.y = y + add[1];
    return r;
}
GB_HOOK(0x140809c90, gt::adventure::TileTokenPosition_140809c90)

// 0x140809e10: camera token -> rect {c.x, c.y, c.x + c.w, c.y + c.h}.
PbRect4f* CameraRect_140809e10(PbRect4f* result, std::uint8_t** ctx, const std::int32_t* token) {
    if (*token != 0xa000000) ThrowOutOfRange(GB_GP(const char, 0x140cbab28));  // "...: camera token"
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_140809a80(reinterpret_cast<PbStdFunction*>(*ctx + 0x160), GB_GP(const char, 0x140cbab4f)));
    if (Empty(fn)) sub_140b99cb0();
    std::uint8_t* cam = Invoker<std::uint8_t*(void*)>(fn)(fn);
    if (cam == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbab60));  // "GetCamera returned null"
    float x0 = GB_FIELD(float, cam, 0x10);
    float y0 = GB_FIELD(float, cam, 0x14);
    float x1 = GB_FIELD(float, cam, 0x20);
    float y1 = GB_FIELD(float, cam, 0x24);
    x1 = x1 + x0;
    y1 = y1 + y0;
    result->v[0] = x0;
    result->v[1] = y0;
    result->v[2] = x1;
    result->v[3] = y1;
    return result;
}
GB_HOOK(0x140809e10, gt::adventure::CameraRect_140809e10)

// 0x140809f00: camera token (0xa000000) once GetCamera returns non-null.
std::uint32_t CameraToken_140809f00(std::uint8_t** ctx) {
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_140809a80(reinterpret_cast<PbStdFunction*>(*ctx + 0x160), GB_GP(const char, 0x140cbab4f)));
    if (Empty(fn)) sub_140b99cb0();
    void* cam = Invoker<void*(void*)>(fn)(fn);
    if (cam == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbab60));
    return 0xa000000u;
}
GB_HOOK(0x140809f00, gt::adventure::CameraToken_140809f00)

// 0x140809f90: project a position through the camera (sub_1407a65a0).
std::uint64_t CameraProject_140809f90(std::uint8_t** ctx, const std::int32_t* token, const std::uint64_t* pos) {
    if (*token != 0xa000000) ThrowOutOfRange(GB_GP(const char, 0x140cbab28));
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_140809a80(reinterpret_cast<PbStdFunction*>(*ctx + 0x160), GB_GP(const char, 0x140cbab4f)));
    if (Empty(fn)) sub_140b99cb0();
    void* cam = Invoker<void*(void*)>(fn)(fn);
    if (cam == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbab60));
    return sub_1407a65a0(cam, *pos);
}
GB_HOOK(0x140809f90, gt::adventure::CameraProject_140809f90)

// 0x14080a060: typed battle string lookup through the owner at +0xa0.
std::uint64_t TypedBattleString_14080a060(std::uint8_t** ctx, const std::int32_t* id) {
    std::int32_t key = *id;
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_140809a80(reinterpret_cast<PbStdFunction*>(*ctx + 0xa0), GB_GP(const char, 0x140cbab92)));
    void* arg = ctx[1];
    if (Empty(fn)) sub_140b99cb0();
    return Invoker<std::uint64_t(void*, void*, std::int32_t*)>(fn)(fn, arg, &key);
}
GB_HOOK(0x14080a060, gt::adventure::TypedBattleString_14080a060)

// 0x14080a2d0: fixed sequence of std::function calls on members +0x68/+0x108/+0xa8.
std::uint64_t DispatchSequence_14080a2d0(std::uint8_t* self) {
    PbStdFunction* f68 = reinterpret_cast<PbStdFunction*>(self + 0x68);
    PbStdFunction* f108 = reinterpret_cast<PbStdFunction*>(self + 0x108);
    PbStdFunction* fa8 = reinterpret_cast<PbStdFunction*>(self + 0xa8);
    using Call1 = std::uint64_t(void*, std::int32_t*);
    std::int32_t v3c = 0x16bc;
    if (Empty(f68)) sub_140b99cb0();
    Invoker<Call1>(f68)(f68, &v3c);
    if (Empty(f108)) sub_140b99cb0();
    Invoker<std::uint64_t(void*)>(f108)(f108);
    std::int32_t v38 = 0x284;
    if (Empty(fa8)) sub_140b99cb0();
    Invoker<Call1>(fa8)(fa8, &v38);
    std::int32_t v34 = 0x26c;
    if (Empty(f68)) sub_140b99cb0();
    Invoker<Call1>(f68)(f68, &v34);
    std::int32_t v30 = 0x24;
    if (Empty(fa8)) sub_140b99cb0();
    Invoker<Call1>(fa8)(fa8, &v30);
    std::int32_t v2c = 0xc;
    if (Empty(f68)) sub_140b99cb0();
    Invoker<Call1>(f68)(f68, &v2c);
    std::int32_t v28 = 0;
    if (Empty(f68)) sub_140b99cb0();
    return Invoker<Call1>(f68)(f68, &v28);
}
GB_HOOK(0x14080a2d0, gt::adventure::DispatchSequence_14080a2d0)

// 0x14080a880: write a u32 "battle word" at self+offset; returns value >> 24.
std::uint32_t BattleWordSet_14080a880(std::uint8_t* self, std::uint32_t offset, std::uint32_t value) {
    if (offset > 0x2da4) ThrowOutOfRange(GB_GP(const char, 0x140cba9df));  // "battle word"
    std::uint8_t* p = self + offset;
    p[0] = static_cast<std::uint8_t>(value);
    p[1] = static_cast<std::uint8_t>(value >> 8);
    p[2] = static_cast<std::uint8_t>(value >> 16);
    p[3] = static_cast<std::uint8_t>(value >> 24);
    return value >> 24;
}
GB_HOOK(0x14080a880, gt::adventure::BattleWordSet_14080a880)

// 0x14080a900: callback chain on owner (+0x1e0, +0x100, +0x120, +0x160).
std::uint64_t CallbackChain_14080a900(std::int32_t id, std::uint8_t* owner) {
    PbStdFunction* f1e0 = reinterpret_cast<PbStdFunction*>(owner + 0x1e0);
    PbStdFunction* f100 = reinterpret_cast<PbStdFunction*>(owner + 0x100);
    PbStdFunction* f120 = reinterpret_cast<PbStdFunction*>(owner + 0x120);
    PbStdFunction* f160 = reinterpret_cast<PbStdFunction*>(owner + 0x160);
    if (!Empty(f1e0)) {
        std::int32_t a = id;
        Invoker<void(void*, std::int32_t*)>(f1e0)(f1e0, &a);
    }
    std::int32_t v30 = id;
    std::int32_t v2c = 4;
    if (Empty(f100)) sub_140b99cb0();
    std::int32_t v34 = Invoker<std::int32_t(void*, std::int32_t*, std::int32_t*)>(f100)(f100, &v30, &v2c);
    if (Empty(f120)) sub_140b99cb0();
    std::uint8_t* rec = Invoker<std::uint8_t*(void*, std::int32_t*)>(f120)(f120, &v34);
    std::int32_t v38 = GB_FIELD(std::uint16_t, rec, 0x10c);
    if (static_cast<std::uint16_t>(v38) == 0) v38 = GB_FIELD(std::uint16_t, rec, 0x108);
    std::int32_t v3c = id;
    if (Empty(f160)) sub_140b99cb0();
    return Invoker<std::uint64_t(void*, std::int32_t*, std::int32_t*)>(f160)(f160, &v3c, &v38);
}
GB_HOOK(0x14080a900, gt::adventure::CallbackChain_14080a900)

// 0x14080a9d0: predicate over the std::function pair at fns+0x0 / fns+0x60.
bool OwnerMatches_14080a9d0(std::uint8_t* self, std::uint8_t* fns) {
    PbStdFunction* get = reinterpret_cast<PbStdFunction*>(fns);
    PbStdFunction* map = reinterpret_cast<PbStdFunction*>(fns + 0x60);
    using GetFn = std::int32_t(void*);
    using MapFn = std::int32_t(void*, std::int32_t*);
    if (Empty(get)) sub_140b99cb0();
    std::int32_t a = Invoker<GetFn>(get)(get);
    if (Empty(map)) sub_140b99cb0();
    if (Invoker<MapFn>(map)(map, &a) == 0) return false;
    std::int32_t cur = GB_FIELD(std::int32_t, self, 0x18);
    if (Empty(get)) sub_140b99cb0();
    std::int32_t b = Invoker<GetFn>(get)(get);
    if (Empty(map)) sub_140b99cb0();
    if (Invoker<MapFn>(map)(map, &b) == cur) return true;
    std::int32_t other = sub_14073e870(self + 0x16dc);
    if (Empty(get)) sub_140b99cb0();
    std::int32_t c = Invoker<GetFn>(get)(get);
    if (Empty(map)) sub_140b99cb0();
    return Invoker<MapFn>(map)(map, &c) == other;
}
GB_HOOK(0x14080a9d0, gt::adventure::OwnerMatches_14080a9d0)

// 0x14080b310: bounded u32 store ("Background base word").
void BackgroundWordSet_14080b310(std::uint8_t* base, std::uint64_t size, std::uint32_t offset,
                                 std::int32_t value) {
    if (size - 4 < static_cast<std::uint64_t>(offset)) ThrowOutOfRange(GB_GP(const char, 0x140cbad64));
    GB_FIELD(std::int32_t, base, offset) = value;
}
GB_HOOK(0x14080b310, gt::adventure::BackgroundWordSet_14080b310)

// 0x14080bb70: NetAvatar +0x13a8 store through the owner at +0x60.
std::uint64_t NetAvatarStore_14080bb70(std::uint8_t** ctx, const std::int32_t* avatar_index,
                                       const std::int32_t* word_offset, const std::int32_t* value) {
    std::int32_t v = *value;
    std::int32_t idx = *avatar_index;
    std::uint8_t* base = *ctx;
    if (*word_offset != 0x13a8) ThrowLogicError(GB_GP(const char, 0x140cbada8));
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_1408023e0(reinterpret_cast<PbStdFunction*>(base + 0x60), GB_GP(const char, 0x140cbadf2)));
    std::int32_t a = idx - 1;
    std::int32_t b = v;
    if (Empty(fn)) sub_140b99cb0();
    return Invoker<std::uint64_t(void*, std::int32_t*, std::int32_t*)>(fn)(fn, &a, &b);
}
GB_HOOK(0x14080bb70, gt::adventure::NetAvatarStore_14080bb70)

// 0x14080bc10: AvatarRenderData::OnClothingModified through the owner at +0x80.
std::uint64_t OnClothingModified_14080bc10(std::uint8_t** ctx, const std::int32_t* avatar_index) {
    std::int32_t idx = *avatar_index;
    PbStdFunction* fn = static_cast<PbStdFunction*>(
        sub_1408023e0(reinterpret_cast<PbStdFunction*>(*ctx + 0x80), GB_GP(const char, 0x140cbae10)));
    std::int32_t a = idx - 1;
    if (Empty(fn)) sub_140b99cb0();
    return Invoker<std::uint64_t(void*, std::int32_t*)>(fn)(fn, &a);
}
GB_HOOK(0x14080bc10, gt::adventure::OnClothingModified_14080bc10)

// 0x14080f000: store two ints at +0x90 / +0x94.
void SetPair90_14080f000(std::uint8_t* self, std::int32_t a, std::int32_t b) {
    GB_FIELD(std::int32_t, self, 0x90) = a;
    GB_FIELD(std::int32_t, self, 0x94) = b;
}
GB_HOOK(0x14080f000, gt::adventure::SetPair90_14080f000)

// 0x14080f040: when enabled (+0x14), store (v, v) at +0x24.
void SetUniformScale_14080f040(std::uint8_t* self, const float* v) {
    if (GB_FIELD(std::uint8_t, self, 0x14) == 0) return;
    float f = *v;
    GB_FIELD(float, self, 0x24) = f;
    GB_FIELD(float, self, 0x28) = f;
}
GB_HOOK(0x14080f040, gt::adventure::SetUniformScale_14080f040)

// Background type name getters (return the original literals).
const char* BackgroundBlocksName_14080f060() { return GB_GP(const char, 0x140cbc020); }
GB_HOOK(0x14080f060, gt::adventure::BackgroundBlocksName_14080f060)
const char* BackgroundDefaultName_14080f080() { return GB_GP(const char, 0x140cbc032); }
GB_HOOK(0x14080f080, gt::adventure::BackgroundDefaultName_14080f080)
const char* BackgroundHazeName_14080f090() { return GB_GP(const char, 0x140cbc045); }
GB_HOOK(0x14080f090, gt::adventure::BackgroundHazeName_14080f090)
const char* BackgroundPineappleName_14080f0a0() { return GB_GP(const char, 0x140cbc055); }
GB_HOOK(0x14080f0a0, gt::adventure::BackgroundPineappleName_14080f0a0)

}  // namespace gt::adventure
