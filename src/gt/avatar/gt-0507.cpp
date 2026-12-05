// Batch gt-0507 (index 506): 0x140881c70 .. 0x14088bb50.
// Pet-battle helpers of the rewritten client: std::function "service"
// accessors that throw std::runtime_error("<prefix><name> service
// unavailable"), lambda bodies that drive particles / sounds / font drawing
// through those services, std::function manager/invoker thunks, the night
// vision check, pet metadata setup and the battle-word slot lookups.
// Translated from the assembly (out/cache/text.dis), cross-checked with
// Hex-Rays; EH clean-ups follow the landing pads of each function.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_506_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* exc);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);      // __cxa_throw
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                        // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                    // std::__throw_out_of_range_fmt
void sub_140ac6080(void* exc, const char* what);                          // runtime_error(const char*)
void sub_140ac60b0(void* exc, const void* what);                          // runtime_error(const string&)
void sub_140ac61e0(void* exc);                                            // ~runtime_error()
void sub_140aa9330(void* exc, const char* what);                          // out_of_range(const char*)
void sub_140aa9490(void* exc);                                            // ~out_of_range()
void sub_140075c40(void* str, const char* s, void* alloc);                // basic_string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const char* s);                            // basic_string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                                 // basic_string(basic_string&&)
void sub_140acf650(void* str);                                            // ~basic_string()
void sub_140ad2440(void* dst, const void* src);                           // basic_string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);    // basic_string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                    // basic_string::_M_replace

// game code
std::uint32_t sub_140809a20(void* logic, std::uint32_t offset);
void sub_140873060(void* a, void* b, float f, void* functor);
void sub_140886c70(void* a1, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4, std::uint32_t a5,
                   void* a6);
std::uint64_t sub_14088bf60(void* a1, std::int32_t a2, std::int32_t a3, std::uint32_t a4, void* out,
                            void* ctx);
void sub_14075c3c0(void* out, void* elem);
void* sub_140793310(void* storage, std::uint32_t id);
void sub_1407c7f50(void* obj, std::uint32_t index, std::uint32_t value);
std::uint32_t sub_14073eba0(void* meta, std::uint32_t index);
void sub_1407c81a0(void* obj, std::uint32_t index, std::uint32_t value);
void sub_1407c7e80(void* obj, std::uint32_t index, std::uint32_t value);
std::uint32_t sub_1407c7fe0(void* obj, std::uint32_t index);
std::uint32_t sub_1407ca770(void* obj, std::uint32_t index);
void sub_140741100(void* result, void* meta);
void sub_1407926c0(void* result, void* name, void* provider);
std::uint64_t sub_14077abe0(void* obj, std::uint32_t id, float x, float y, std::int32_t z0,
                            std::int32_t z1, std::int32_t z2, std::int32_t arg, void* ctx,
                            std::uint64_t z3);
void sub_1408888c0(void* ctx, std::uint32_t base_id, std::uint8_t flag, float x, float y,
                   void* text, std::int32_t v10, float scale, std::int32_t v14);
void sub_140887910(void* svc, const char* sound);
void* sub_140887ce0(void* fn, const char* name);
void* sub_140888500(void* fn, const char* name);
void* sub_140888790(void* fn, const char* name);
std::uint32_t sub_1408896a0(void* battle, std::uint32_t player, std::int32_t value);
void sub_1407eb300(void* fn, const char* name);
void sub_14080a880(void* logic, std::uint32_t offset, std::uint32_t value);
void sub_1407c8220(void* obj, const void* init);
void sub_1407c8d20(void* dst, void* src);
void sub_1407c7e00(void* obj);
void sub_1400883a0(void* str, const char* s, std::uint64_t n);
void sub_14085a660(void* obj, std::uint32_t kind, void* value);
float sub_14075f560(void* ctx, float a, float b);
}

namespace gt::avatar {

using b506::FontDrawArgs;
using b506::OrigString;
using b506::PetActionArgs;
using b506::PetPosOut;
using b506::WorldLockExtra;

namespace {

// --- exception helpers --------------------------------------------------

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// Out-of-line ~basic_string() on scope exit (the original destroys these
// strings inline on the normal path and with 0x140acf650 in its pads; both
// free the heap buffer only when it is not the local one).
struct StrDtor {
    void* str;
    ~StrDtor() { sub_140acf650(str); }
};

struct ArmedStrDtor {
    void* str;
    bool armed;
    ~ArmedStrDtor() {
        if (armed) sub_140acf650(str);
    }
};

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

// "vector::_M_range_check: __n (which is %zu) >= this->size() (which is %zu)"
[[noreturn]] inline void VectorRangeCheck(std::uint64_t n, std::uint64_t size) {
    sub_140b99ad0(GB_GP(const char, 0x140cc7830), n, size);
}

// "array::at: __n (which is %zu) >= _Nm (which is %zu)"
[[noreturn]] inline void ArrayAtCheck(std::uint64_t n, std::uint64_t size) {
    sub_140b99ad0(GB_GP(const char, 0x140cc8130), n, size);
}

// --- std::function access (manager at +0x10, invoker at +0x18) ----------

inline bool FnEmpty(void* fn) { return GB_FIELD(void*, fn, 0x10) == nullptr; }

inline void FnCheck(void* fn) {
    if (FnEmpty(fn)) sub_140b99cb0();
}

template <class R, class... A>
inline R FnCall(void* fn, A... args) {
    return reinterpret_cast<R (*)(void*, A...)>(GB_FIELD(void*, fn, 0x18))(fn, args...);
}

// Same for a std::function member stored at byte offset OFF of an object.
template <class R, class... A>
inline R MemberCall(void* obj, std::uint64_t off, A... args) {
    void* fn = static_cast<char*>(obj) + off;
    return reinterpret_cast<R (*)(void*, A...)>(GB_FIELD(void*, fn, 0x18))(fn, args...);
}

inline float BitsToFloat(std::uint32_t bits) {
    float f;
    std::memcpy(&f, &bits, 4);
    return f;
}

inline std::uint32_t FloatToBits(float f) {
    std::uint32_t bits;
    std::memcpy(&bits, &f, 4);
    return bits;
}

inline void InitEmpty(OrigString* s) {
    s->ptr = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// Shared body of 0x140887ce0 / 0x140888500 / 0x140888790:
//   if (!fn) throw std::runtime_error(std::string(prefix) + name + " service unavailable");
void* RequireService(void* fn, const char* name, const char* prefix) {
    if (!FnEmpty(fn)) return fn;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        char alloc;
        OrigString s80;
        sub_140075c40(&s80, prefix, &alloc);
        StrDtor d80{&s80};
        OrigString s60;
        sub_140ad27c0(&s60, sub_140ad0ee0(&s80, name));
        StrDtor d60{&s60};
        OrigString s40;
        sub_140ad27c0(&s40, sub_140ad0ee0(&s60, GB_GP(const char, 0x140cc7dfb)));  // " service unavailable"
        StrDtor d40{&s40};
        sub_140ac60b0(exc, &s40);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

}  // namespace

// ---------------------------------------------------------------------------

// 0x140886650: copy the line of a NUL-terminated char vector [hay_b, hay_e)
// that follows the first occurrence of the NUL-terminated needle
// [needle_b, needle_e) (both accessed through vector::at) into *out.
// Returns true when a line (possibly empty) was stored.
bool CopyLineAfterKey_140886650(const char* hay_b, const char* hay_e, const char* needle_b,
                                const char* needle_e, OrigString* out) {
    std::uint64_t nsize = static_cast<std::uint64_t>(needle_e - needle_b);
    if (nsize == 0) VectorRangeCheck(0, 0);
    std::uint64_t n = 0;
    if (needle_b[0] != 0) {
        do {
            ++n;
            if (n == nsize) VectorRangeCheck(nsize, nsize);
        } while (needle_b[n] != 0);
    }
    std::uint64_t hsize = static_cast<std::uint64_t>(hay_e - hay_b);
    if (hsize == 0) VectorRangeCheck(0, hsize);
    if (hay_b[0] == 0) return false;

    std::uint64_t pos = n;
    if (n != 0) {
        std::uint64_t start = 0;
        std::uint64_t lim = n;
        const char* np = needle_b;
        for (;;) {
            std::uint64_t k = start;
            bool matched = true;
            for (;;) {
                if (k >= hsize) VectorRangeCheck(k, hsize);
                if (hay_b[k] != np[k]) {
                    matched = false;
                    break;
                }
                ++k;
                if (k == lim) break;
            }
            if (matched) break;
            ++start;
            if (start == hsize) VectorRangeCheck(start, hsize);
            --np;
            ++lim;
            if (hay_b[start] == 0) return false;
        }
        if (start != 0) {
            if (start - 1 >= hsize) VectorRangeCheck(start - 1, hsize);
            pos = n + start;
        }
        if (pos >= hsize) VectorRangeCheck(pos, hsize);
    }

    const char* line = hay_b + pos;
    char c = *line;
    if (c == 10 || c == 13) {
        out->ptr[0] = 0;
        out->len = 0;
        return true;
    }
    std::uint64_t j = pos + 1;
    if (j >= hsize) VectorRangeCheck(j, hsize);
    std::uint64_t count;
    c = hay_b[pos + 1];
    if (c != 0) {
        do {
            if (c == 10 || c == 13) break;
            ++j;
            if (j >= hsize) VectorRangeCheck(j, hsize);
            c = hay_b[j];
        } while (c != 0);
        count = j - pos;
    } else {
        count = 1;
    }
    sub_140acf670(out, 0, out->len, line, count);
    return true;
}
GB_HOOK(0x140886650, gt::avatar::CopyLineAfterKey_140886650)

// 0x140886820: GetProperPetPos.  cap[0] -> context whose first qword is the
// pet-battle owner and whose std::function at +8 (manager +0x18, invoker
// +0x20) is an optional observer; cap[1] is passed through to 0x14088bf60.
std::uint64_t GetProperPetPos_140886820(void** cap, std::uint32_t a2, std::uint32_t a3,
                                        std::uint32_t a4) {
    char* ctx = static_cast<char*>(cap[0]);
    if (GB_FIELD(void*, ctx, 0x18) != nullptr) {
        std::uint32_t v2 = a2;
        std::uint32_t v3 = a3;
        std::uint32_t v4 = a4;
        reinterpret_cast<void (*)(void*, void*, void*, void*)>(GB_FIELD(void*, ctx, 0x20))(
            ctx + 8, &v2, &v3, &v4);
        ctx = static_cast<char*>(cap[0]);
    }
    std::uint64_t result = 0;
    PetPosOut out;
    out.result = &result;
    out.zero_08 = 0;
    out.zero_10 = 0;
    void* owner = GB_FIELD(void*, ctx, 0x0);
    if (owner == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cc7880));  // "... GetProperPetPos context unavailable"
    sub_14088bf60(cap[1], static_cast<std::int32_t>(a2), static_cast<std::int32_t>(a3), a4, &out,
                  owner);
    return result;
}
GB_HOOK(0x140886820, gt::avatar::GetProperPetPos_140886820)

// 0x140886910: night vision active?  Returns 1 / 0 in the low byte; on the
// "not in vector" paths the upper bytes of the result keep the bits of the
// world pointer exactly as the original leaves them in esi.
std::uint32_t NightVisionActive_140886910(char* item, char* svc) {
    if (FnEmpty(svc)) ThrowRuntimeError(GB_GP(const char, 0x140cc78c0));  // "Night vision GameLogic owner unavailable"
    char* logic = FnCall<char*>(svc);
    if (GB_FIELD(void*, svc, 0x30) != nullptr) MemberCall<void>(svc, 0x20, logic);
    if (GB_FIELD(void*, logic, 0x10) == nullptr || GB_FIELD(std::uint16_t, item, 0x28) != 0xdf8)
        return 0;
    {
        char* it = GB_FIELD(char*, item, 0x8);
        char* end = GB_FIELD(char*, item, 0x10);
        for (; it != end; it += 4) {
            if (GB_FIELD(std::int16_t, it, 0) == 0xcea) {
                if (GB_FIELD(std::uint8_t, it, 2) != 0) return 1;
                break;
            }
        }
    }
    FnCheck(svc);
    char* world = GB_FIELD(char*, FnCall<char*>(svc), 0x8);
    FnCheck(svc);
    char* logic2 = FnCall<char*>(svc);
    if (GB_FIELD(void*, svc, 0x30) != nullptr) MemberCall<void>(svc, 0x20, logic2);
    char* local = GB_FIELD(char*, logic2, 0x10);
    if (world == nullptr || local == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cc78f0));  // "Night vision retained world/current local owner unavailable"
    std::uint32_t result = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(logic2)) & 0xffffff00u;
    std::int32_t owner = GB_FIELD(std::int32_t, local, 0x24);
    if (GB_FIELD(void*, svc, 0x50) != nullptr) {
        std::int32_t arg = owner;
        MemberCall<void>(svc, 0x40, world, &arg);
    }
    std::int32_t index = GB_FIELD(std::int32_t, world, 0xe8);
    if (index < 0) return result;
    char* begin = GB_FIELD(char*, world, 0x68);
    std::uint64_t count = static_cast<std::uint64_t>((GB_FIELD(char*, world, 0x70) - begin) >> 3) *
                          0xef7bdef7bdef7bdfull;
    std::uint64_t idx = static_cast<std::uint32_t>(index);
    if (idx >= count) VectorRangeCheck(idx, count);
    char* elem = begin + idx * 0xf8;
    if (GB_FIELD(std::uint8_t, elem, 0x1c) == 0)
        ThrowRuntimeError(GB_GP(const char, 0x140cc7930));  // "World lock extra owner unavailable"
    WorldLockExtra extra;
    sub_14075c3c0(&extra, elem);
    if (owner == extra.owner_0c) {
        result = 1;
    } else {
        std::int32_t* p = extra.ids_begin;
        while (p != extra.ids_end && *p != owner) ++p;
        result = (result & 0xffffff00u) | (p != extra.ids_end ? 1u : 0u);
    }
    if (extra.ids_begin != nullptr)
        sub_140af1ff0(extra.ids_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(extra.ids_cap) -
                                                                  reinterpret_cast<char*>(extra.ids_begin)));
    if (extra.str_50.ptr != extra.str_50.buf) sub_140af1ff0(extra.str_50.ptr, extra.str_50.cap + 1);
    if (extra.str_30.ptr != extra.str_30.buf) sub_140af1ff0(extra.str_30.ptr, extra.str_30.cap + 1);
    if (extra.str_10.ptr != extra.str_10.buf) sub_140af1ff0(extra.str_10.ptr, extra.str_10.cap + 1);
    return result;
}
GB_HOOK(0x140886910, gt::avatar::NightVisionActive_140886910)

// 0x1408878d0: std::function invoker -> 0x140886c70(*a2..., *functor).
void InvokeBattleUpdate_1408878d0(void** functor, void* a2, std::uint32_t* a3, std::uint32_t* a4,
                                  std::uint32_t* a5, std::uint32_t* a6) {
    sub_140886c70(a2, *a3, *a4, *a5, *a6, *functor);
}
GB_HOOK(0x1408878d0, gt::avatar::InvokeBattleUpdate_1408878d0)

// 0x140886c70: swap the two pet records of battle half `player` (words at
// base+0x24.. <-> base+0x284.. etc.), refresh the typed pets, mark "`3Swap``"
// and reposition the pet.  `svc` holds the std::functions checked below.
namespace {
struct SwapObjGuard {
    void* obj;
    bool armed;
    ~SwapObjGuard() {
        if (armed) sub_1407c7e00(obj);
    }
};
}  // namespace

void SwapBattlePets_140886c70(std::uint8_t* logic, std::uint32_t player, std::uint32_t expect,
                              std::int32_t minimum, std::uint32_t a5, char* svc) {
    if (player > 1 || logic[0] == 0) return;
    std::uint32_t b = (0u - player) & 0x16c4u;
    std::uint32_t off_284 = b + 0x284;
    if (expect != sub_140809a20(logic, off_284)) return;
    sub_1407eb300(svc + 0x60, GB_GP(const char, 0x140cc7281));   // "typed pet"
    sub_1407eb300(svc + 0xc0, GB_GP(const char, 0x140cc7953));   // "battle std::string"
    sub_1407eb300(svc + 0xe0, GB_GP(const char, 0x140cc749a));   // "GetActiveTimingSystem"
    sub_1407eb300(svc + 0x100, GB_GP(const char, 0x140cc74b0));  // "GetTick"
    sub_14080a880(logic, b + 0x16cc, 0xffffffffu);
    sub_14080a880(logic, b + 0x16c8, a5);

    alignas(16) std::uint8_t zero_init[0x22c];
    std::memset(zero_init, 0, sizeof(zero_init));
    alignas(16) std::uint8_t init[0x22c];
    std::memcpy(init, zero_init, sizeof(init));
    alignas(16) std::uint8_t obj[0x270];
    sub_1407c8220(obj, init);
    SwapObjGuard obj_guard{obj, true};
    OrigString text;
    InitEmpty(&text);
    ArmedStrDtor text_guard{&text, true};

    // "typed pet" (svc+0x60): (key, byte) -> pet object
    auto typed = [&](std::uint32_t key, std::uint32_t byte_off) -> void* {
        std::uint32_t k = key;
        std::uint32_t v = logic[byte_off];
        if (GB_FIELD(void*, svc, 0x70) == nullptr) sub_140b99cb0();
        return MemberCall<void*>(svc, 0x60, &k, &v);
    };
    // "battle std::string" (svc+0xc0): key -> std::string*
    auto battle_string = [&](std::uint32_t key) -> OrigString* {
        std::uint32_t k = key;
        if (GB_FIELD(void*, svc, 0xd0) == nullptr) sub_140b99cb0();
        return MemberCall<OrigString*>(svc, 0xc0, &k);
    };

    std::uint32_t s24 = sub_140809a20(logic, b + 0x24);
    std::uint32_t s26c = sub_140809a20(logic, b + 0x26c);
    std::uint32_t s28 = sub_140809a20(logic, b + 0x28);
    std::uint32_t s270 = sub_140809a20(logic, b + 0x270);
    std::uint32_t s2c = sub_140809a20(logic, b + 0x2c);
    std::uint32_t s274 = sub_140809a20(logic, b + 0x274);
    sub_140ad2440(&text, battle_string(b + 0x20));
    std::uint32_t s30 = sub_140809a20(logic, b + 0x30);
    std::uint32_t s34 = sub_140809a20(logic, b + 0x34);
    std::uint32_t byte_76 = b + 0x76;
    sub_1407c8d20(typed(b + 0x38, byte_76), obj);
    std::uint32_t s264 = sub_140809a20(logic, b + 0x264);
    std::uint32_t s278 = sub_140809a20(logic, b + 0x278);
    std::uint32_t s27c = sub_140809a20(logic, b + 0x27c);

    sub_14080a880(logic, b + 0x24, sub_140809a20(logic, off_284));
    sub_14080a880(logic, b + 0x26c, sub_140809a20(logic, b + 0x4cc));
    sub_14080a880(logic, b + 0x28, sub_140809a20(logic, b + 0x288));
    sub_14080a880(logic, b + 0x270, sub_140809a20(logic, b + 0x4d0));
    sub_14080a880(logic, b + 0x2c, sub_140809a20(logic, b + 0x28c));
    sub_14080a880(logic, b + 0x274, sub_140809a20(logic, b + 0x4d4));
    {
        OrigString* other = battle_string(b + 0x280);
        OrigString copy;
        copy.ptr = copy.buf;
        sub_1400883a0(&copy, other->ptr, other->len);
        StrDtor dcopy{&copy};
        sub_140ad2440(battle_string(b + 0x20), &copy);
    }
    sub_14080a880(logic, b + 0x30, sub_140809a20(logic, b + 0x290));
    sub_14080a880(logic, b + 0x34, sub_140809a20(logic, b + 0x294));
    std::uint32_t byte_2d6 = b + 0x2d6;
    void* second = typed(b + 0x298, byte_2d6);
    sub_1407c8d20(second, typed(b + 0x38, byte_76));
    sub_14080a880(logic, b + 0x264, sub_140809a20(logic, b + 0x4c4));
    sub_14080a880(logic, b + 0x278, sub_140809a20(logic, b + 0x4d8));
    sub_14080a880(logic, b + 0x27c, sub_140809a20(logic, b + 0x4dc));

    sub_14080a880(logic, off_284, s24);
    sub_14080a880(logic, b + 0x4cc, s26c);
    sub_14080a880(logic, b + 0x288, s28);
    sub_14080a880(logic, b + 0x4d0, s270);
    sub_14080a880(logic, b + 0x28c, s2c);
    sub_14080a880(logic, b + 0x4d4, s274);
    sub_140ad2440(battle_string(b + 0x280), &text);
    sub_14080a880(logic, b + 0x290, s30);
    sub_14080a880(logic, b + 0x294, s34);
    sub_1407c8d20(obj, typed(b + 0x298, byte_2d6));
    sub_14080a880(logic, b + 0x4c4, s264);
    sub_14080a880(logic, b + 0x4d8, s278);
    sub_14080a880(logic, b + 0x4dc, s27c);

    const std::uint32_t* raise = GB_GP(const std::uint32_t, 0x140cc7c10);  // {0x26c, 0x270, 0x274}
    for (const std::uint32_t* p = raise; p != raise + 3; ++p) {
        std::uint32_t off = b + *p;
        if (minimum > static_cast<std::int32_t>(sub_140809a20(logic, off)))
            sub_14080a880(logic, off, static_cast<std::uint32_t>(minimum));
    }
    if (GB_FIELD(void*, svc, 0xf0) == nullptr) sub_140b99cb0();
    std::uint32_t ts = MemberCall<std::uint32_t>(svc, 0xe0);
    if (GB_FIELD(void*, svc, 0x110) == nullptr) sub_140b99cb0();
    std::uint32_t tick = MemberCall<std::uint32_t>(svc, 0x100, &ts);
    sub_14080a880(logic, b + 0x16d4, tick);
    {
        OrigString* mark = battle_string(b + 0x16d0);
        sub_140acf670(mark, 0, mark->len, GB_GP(const char, 0x140cc7966), 8);
    }
    std::uint64_t pos = 0;
    PetPosOut out;
    out.result = &pos;
    out.zero_08 = 0;
    out.zero_10 = 0;
    sub_14088bf60(logic, static_cast<std::int32_t>(player), 0, 2, &out, svc);
    std::uint64_t pos_copy = pos;
    sub_14085a660(typed(b + 0x38, byte_76), 2, &pos_copy);

    std::uint32_t px = sub_140809a20(logic, b + 0x12bc);
    std::uint32_t py = sub_140809a20(logic, b + 0x12c0);
    float dx;
    float dx_alt;
    if (sub_140809a20(logic, off_284) == 0x6f6) {
        dx = GB_G(float, 0x140cc7c68);      // 48.0f
        dx_alt = GB_G(float, 0x140cc7c6c);  // -48.0f
    } else {
        dx = GB_G(float, 0x140cc7c70);      // 16.0f
        dx_alt = GB_G(float, 0x140cc7c74);  // -16.0f
    }
    if (logic[b + 0x12f0] == 0) dx = dx_alt;
    std::uint8_t kind = logic[byte_2d6];
    typed(b + 0x298, byte_2d6);
    bool jitter = false;
    if (kind <= 0x1e) {
        if ((0x40800e00ull >> kind) & 1)
            jitter = true;
        else if (static_cast<std::uint8_t>(kind | 1) == 5)
            jitter = true;
        else if (static_cast<std::uint8_t>(kind | 2) == 3)
            jitter = true;
    }
    float dy;
    if (jitter) {
        if (GB_FIELD(void*, svc, 0xb0) != nullptr) {
            float lo = -4.0f, hi = 4.0f;
            MemberCall<void>(svc, 0xa0, &lo, &hi);
        }
        float r1 = sub_14075f560(svc, GB_G(float, 0x140cc7c80), GB_G(float, 0x140cc7db0));  // -4, 4
        if (GB_FIELD(void*, svc, 0xb0) != nullptr) {
            float lo = -4.0f, hi = 4.0f;
            MemberCall<void>(svc, 0xa0, &lo, &hi);
        }
        float r2 = sub_14075f560(svc, GB_G(float, 0x140cc7c80), GB_G(float, 0x140cc7db0));
        dx = dx + r1;
        dy = r2 + 0.0f;
    } else {
        dy = 0.0f;
    }
    float pair[2];
    pair[0] = BitsToFloat(px) + dx;
    pair[1] = dy + BitsToFloat(py);
    sub_14085a660(typed(b + 0x298, byte_2d6), 1, pair);

    // normal-path destruction (inline in the original)
    sub_140acf650(&text);
    text_guard.armed = false;
    GB_FIELD(char*, obj, 0x0) = GB_G(char*, 0x140d08070) + 0x10;
    sub_1407c7e80(obj, 0, 0x51c130);
    char* sp = GB_FIELD(char*, obj, 0x248);
    if (sp != reinterpret_cast<char*>(obj) + 0x258) sub_140af1ff0(sp, GB_FIELD(std::uint64_t, obj, 0x258) + 1);
    obj_guard.armed = false;
}
GB_HOOK(0x140886c70, gt::avatar::SwapBattlePets_140886c70)

// 0x140887910: GameLogicComponent::PlayPositioned(<local player position>, sound).
void PlayPetSound_140887910(char* svc, const char* sound) {
    void* fn = sub_140887ce0(svc + 0x80, GB_GP(const char, 0x140cc71ab));  // "GetGameLogic"
    FnCheck(fn);
    std::uint32_t logic = FnCall<std::uint32_t>(fn);
    fn = sub_140887ce0(svc + 0x80, GB_GP(const char, 0x140cc71ab));
    FnCheck(fn);
    std::uint32_t logic2 = FnCall<std::uint32_t>(fn);
    fn = sub_140887ce0(svc + 0xa0, GB_GP(const char, 0x140cc73a4));  // "GetLocalPlayer"
    std::uint32_t arg_logic = logic2;
    FnCheck(fn);
    std::uint32_t player = FnCall<std::uint32_t>(fn, &arg_logic);
    void* word = sub_140887ce0(svc + 0xc0, GB_GP(const char, 0x140cc796f));  // "NetAvatar word read"
    std::uint32_t p12 = player, o12 = 0xc;
    FnCheck(word);
    std::uint32_t w12 = FnCall<std::uint32_t>(word, &p12, &o12);
    std::uint32_t p16 = player, o16 = 0x10;
    FnCheck(word);
    std::uint32_t w16 = FnCall<std::uint32_t>(word, &p16, &o16);
    std::uint32_t p4 = player, o4 = 4;
    FnCheck(word);
    std::uint32_t w4 = FnCall<std::uint32_t>(word, &p4, &o4);
    std::uint32_t p8 = player, o8 = 8;
    FnCheck(word);
    std::uint32_t w8 = FnCall<std::uint32_t>(word, &p8, &o8);
    float half = GB_G(float, 0x140cc7c7c);  // 0.5f
    float x = BitsToFloat(w12) * half + BitsToFloat(w4);
    float y = BitsToFloat(w8) + half * BitsToFloat(w16);
    void* play = sub_140887ce0(svc + 0xe0, GB_GP(const char, 0x140cc73c8));  // "GameLogicComponent::PlayPositioned"

    OrigString name;
    name.ptr = name.buf;
    std::uint64_t len = std::strlen(sound);
    std::uint64_t n = len;
    if (len > 0xf) {
        name.ptr = sub_140ad2550(&name, &len, 0);
        name.cap = len;
        std::memcpy(name.ptr, sound, n);
    } else if (len == 1) {
        name.buf[0] = sound[0];
    } else if (len != 0) {
        std::memcpy(name.buf, sound, n);
    }
    name.ptr[len] = 0;
    name.len = len;
    StrDtor dname{&name};

    std::uint32_t arg_logic2 = logic;
    float pos[2] = {x, y};
    FnCheck(play);
    FnCall<void>(play, &arg_logic2, pos, &name);
}
GB_HOOK(0x140887910, gt::avatar::PlayPetSound_140887910)

// 0x140887c00 / 0x140887c40 / 0x140887c80: std::function _M_manager of
// locally stored, trivially copyable functors.
std::uint64_t FunctorManager_140887c00(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07930);  // &typeid(functor)
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
GB_HOOK(0x140887c00, gt::avatar::FunctorManager_140887c00)

std::uint64_t FunctorManager_140887c40(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07a10);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
GB_HOOK(0x140887c40, gt::avatar::FunctorManager_140887c40)

std::uint64_t FunctorManager_140887c80(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07af0);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
GB_HOOK(0x140887c80, gt::avatar::FunctorManager_140887c80)

// 0x140887cc0: std::function invoker -> 0x140873060(a2, a3, *a4, *functor).
void InvokePetDraw_140887cc0(void** functor, void* a2, void* a3, float* a4) {
    sub_140873060(a2, a3, *a4, *functor);
}
GB_HOOK(0x140887cc0, gt::avatar::InvokePetDraw_140887cc0)

// 0x140887ce0: pet battle power service accessor.
void* RequirePowerService_140887ce0(void* fn, const char* name) {
    return RequireService(fn, name, GB_GP(const char, 0x140cc7de0));  // "Original pet battle power "
}
GB_HOOK(0x140887ce0, gt::avatar::RequirePowerService_140887ce0)

// 0x140887e10: PetRenderData::SetActionExtended(args).
void SetPetActionExtended_140887e10(void** cap, std::int32_t a2, std::int32_t a3, float a4,
                                    std::uint64_t a5, std::uint64_t a6, std::int32_t a7) {
    PetActionArgs args;
    std::memcpy(args.head + 0x0, &a2, 4);
    std::memcpy(args.head + 0x4, &a3, 4);
    std::memcpy(args.head + 0x8, &a4, 4);
    std::memcpy(args.head + 0xc, &a5, 8);
    std::memcpy(args.head + 0x14, &a6, 8);
    std::memcpy(args.head + 0x1c, &a7, 4);
    InitEmpty(&args.name);
    StrDtor dname{&args.name};
    args.value_40 = 0;
    InitEmpty(&args.text);
    StrDtor dtext{&args.text};
    args.value_68 = 0;
    sub_140ad2440(&args.name, static_cast<char*>(cap[0]) + 0xe0);
    args.value_40 = *static_cast<std::int32_t*>(cap[1]);
    sub_140ad2440(&args.text, cap[2]);
    args.value_68 = GB_FIELD(std::uint32_t, *static_cast<char**>(cap[3]), 0xd4);
    void* fn = sub_140887ce0(static_cast<char*>(cap[4]) + 0x188,
                             GB_GP(const char, 0x140cc7e10));  // "PetRenderData::SetActionExtended"
    FnCheck(fn);
    FnCall<void>(fn, &args);
}
GB_HOOK(0x140887e10, gt::avatar::SetPetActionExtended_140887e10)

// 0x140887f70: pet battle power effect lambda.  cap[0] -> service block;
// *mode == 0: horns effect at the player position, *mode == 1: six squish
// particles; *player selects the 0x16c4-byte battle half.
void PetPowerEffect_140887f70(void** cap, void* logic, std::int32_t* mode, void* /*unused*/,
                              std::uint32_t* player) {
    char* svc = static_cast<char*>(cap[0]);
    std::uint32_t pl = *player;
    std::int32_t m = *mode;
    if (m == 1) {
        if (pl > 1) ThrowOutOfRange(GB_GP(const char, 0x140cc7e31));  // "pet battle player index"
        std::uint32_t base = (0u - pl) & 0x16c4u;
        if (sub_140809a20(logic, base + 0x18) == 0) {
            void* tile = sub_140887ce0(svc + 0x60, GB_GP(const char, 0x140cc7e50));  // "Tile::GetCenterInWorldCoordinates"
            std::uint32_t t = sub_140809a20(logic, base + 0x1c);
            FnCheck(tile);
            FnCall<std::uint64_t>(tile, &t);
        }
        for (std::int32_t i = 6; i != 0; --i) {
            void* fn = sub_140887ce0(svc, GB_GP(const char, 0x140cc7e72));  // "GetWorldRenderer"
            FnCheck(fn);
            std::uint32_t renderer = FnCall<std::uint32_t>(fn);
            std::uint32_t px = sub_140809a20(logic, base + 0x44);
            std::uint32_t py = sub_140809a20(logic, base + 0x48);
            void* rnd = sub_140887ce0(svc + 0x40, GB_GP(const char, 0x140cc7e83));  // "RandomRangeFloat"
            float lo1 = 0.0f, hi1 = 360.0f;
            FnCheck(rnd);
            float angle = FnCall<float>(rnd, &lo1, &hi1);
            float lo2 = 20.0f, hi2 = 60.0f;
            FnCheck(rnd);
            float speed = FnCall<float>(rnd, &lo2, &hi2);
            void* add = sub_140887ce0(svc + 0x20, GB_GP(const char, 0x140cc7e94));  // "ParticleSystem::Add"
            std::uint32_t a_ren = renderer;
            std::int32_t a_id = 0xae;
            std::uint32_t a_x = px;
            std::uint32_t a_y = py;
            float a_angle = angle;
            float a_speed = speed;
            std::int32_t a_z0 = 0;
            std::int32_t a_z1 = 0;
            FnCheck(add);
            FnCall<std::uint64_t>(add, &a_ren, &a_id, &a_x, &a_y, &a_angle, &a_speed, &a_z0, &a_z1);
        }
        sub_140887910(svc, GB_GP(const char, 0x140cc7ea8));  // "audio/squish.wav"
        return;
    }
    if (m != 0) return;
    if (pl > 1) ThrowOutOfRange(GB_GP(const char, 0x140cc7e31));
    std::uint32_t base = (0u - pl) & 0x16c4u;
    std::uint32_t net = sub_140809a20(logic, base + 0x18);
    std::uint32_t x_bits;
    float y;
    if (net == 0) {
        void* tile = sub_140887ce0(svc + 0x60, GB_GP(const char, 0x140cc7e50));
        std::uint32_t t = sub_140809a20(logic, base + 0x1c);
        FnCheck(tile);
        std::uint64_t pos = FnCall<std::uint64_t>(tile, &t);
        x_bits = static_cast<std::uint32_t>(pos);
        y = BitsToFloat(static_cast<std::uint32_t>(pos >> 32));
    } else {
        void* word = sub_140887ce0(svc + 0xc0, GB_GP(const char, 0x140cc7eb9));  // "NetAvatar word read"
        std::uint32_t p16 = net, o16 = 0x10;
        FnCheck(word);
        std::uint32_t w16 = FnCall<std::uint32_t>(word, &p16, &o16);
        std::uint32_t p12 = net, o12 = 0xc;
        FnCheck(word);
        std::uint32_t w12 = FnCall<std::uint32_t>(word, &p12, &o12);
        std::uint32_t p4 = net, o4 = 4;
        FnCheck(word);
        std::uint32_t w4 = FnCall<std::uint32_t>(word, &p4, &o4);
        std::uint32_t p8 = net, o8 = 8;
        FnCheck(word);
        std::uint32_t w8 = FnCall<std::uint32_t>(word, &p8, &o8);
        float half = GB_G(float, 0x140cc85c8);  // 0.5f
        y = BitsToFloat(w16) * half + BitsToFloat(w8);
        x_bits = FloatToBits(BitsToFloat(w4) + half * BitsToFloat(w12));
    }
    y = y - GB_G(float, 0x140cc85cc);  // 192.0f
    void* fn = sub_140887ce0(svc, GB_GP(const char, 0x140cc7e72));
    FnCheck(fn);
    std::uint32_t renderer = FnCall<std::uint32_t>(fn);
    void* add = sub_140887ce0(svc + 0x20, GB_GP(const char, 0x140cc7e94));
    std::uint32_t a_ren = renderer;
    std::int32_t a_id = 0xc4;
    std::uint32_t a_x = x_bits;
    float a_y = y;
    std::uint32_t a_5 = 0x42b40000u;  // 90.0f
    std::uint32_t a_6 = 0x43400000u;  // 192.0f
    std::int32_t a_z0 = 0;
    std::int32_t a_z1 = 0;
    FnCheck(add);
    FnCall<std::uint64_t>(add, &a_ren, &a_id, &a_x, &a_y, &a_5, &a_6, &a_z0, &a_z1);
    sub_140887910(svc, GB_GP(const char, 0x140cc7ecd));  // "audio/cumbia_horns.wav"
}
GB_HOOK(0x140887f70, gt::avatar::PetPowerEffect_140887f70)

// 0x140888500: ClientPetBattle tick service accessor.
void* RequireTickService_140888500(void* fn, const char* name) {
    return RequireService(fn, name, GB_GP(const char, 0x140cc7ee8));  // "Original ClientPetBattle tick "
}
GB_HOOK(0x140888500, gt::avatar::RequireTickService_140888500)

// 0x140888630: ParticleSystem::Add(renderer, id, x, y, a5, a6, a7, 0, 0).
std::uint64_t ParticleAdd_140888630(char* svc, std::int32_t renderer, std::int32_t id, float x,
                                    float y, std::int32_t a6, std::int32_t a7) {
    void* fn = sub_140888500(svc + 0x20, GB_GP(const char, 0x140cc7e94));  // "ParticleSystem::Add"
    std::int32_t v_ren = renderer;
    std::int32_t v_id = id;
    float v_x = x;
    float v_y = y;
    std::int32_t v_6 = a6;
    std::int32_t v_7 = a7;
    std::int32_t z0 = 0;
    std::int32_t z1 = 0;
    FnCheck(fn);
    return FnCall<std::uint64_t>(fn, &v_ren, &v_id, &v_x, &v_y, &v_6, &v_7, &z0, &z1);
}
GB_HOOK(0x140888630, gt::avatar::ParticleAdd_140888630)

// 0x140888700: RandomRangeFloat(lo, hi).
float RandomRangeFloat_140888700(char* svc, float lo, float hi) {
    void* fn = sub_140888500(svc + 0x40, GB_GP(const char, 0x140cc7e83));  // "RandomRangeFloat"
    float v_lo = lo;
    float v_hi = hi;
    FnCheck(fn);
    return FnCall<float>(fn, &v_lo, &v_hi);
}
GB_HOOK(0x140888700, gt::avatar::RandomRangeFloat_140888700)

// 0x140888760: GetWorldRenderer().
std::uint64_t GetWorldRenderer_140888760(char* svc) {
    void* fn = sub_140888500(svc, GB_GP(const char, 0x140cc7e72));  // "GetWorldRenderer"
    FnCheck(fn);
    return FnCall<std::uint64_t>(fn);
}
GB_HOOK(0x140888760, gt::avatar::GetWorldRenderer_140888760)

// 0x140888790: ClientPetBattle render service accessor.
void* RequireRenderService_140888790(void* fn, const char* name) {
    return RequireService(fn, name, GB_GP(const char, 0x140cc7f08));  // "Original ClientPetBattle render "
}
GB_HOOK(0x140888790, gt::avatar::RequireRenderService_140888790)

// 0x1408888c0: RTFont draw.  cap[0] -> int font base, cap[1] -> service block.
void FontDraw_1408888c0(void** ctx, std::int32_t font, std::uint8_t flag, float x, float y,
                        const OrigString* text, std::int32_t v10, float scale, std::int32_t v14) {
    FontDrawArgs args;
    args.font_id = 0x124 * *static_cast<std::int32_t*>(ctx[0]) + font + 0x1f8;
    args.x = x;
    args.y = y;
    args.scale = scale;
    args.value_10 = v10;
    args.value_14 = v14;
    args.flag_18 = flag;
    args.flag_19 = 0;
    InitEmpty(&args.text);
    StrDtor dtext{&args.text};
    sub_140ad2440(&args.text, text);
    void* fn = sub_140888790(static_cast<char*>(ctx[1]) + 0x1c8, GB_GP(const char, 0x140cc7f29));  // "RTFont draw"
    FnCheck(fn);
    FnCall<void>(fn, &args);
}
GB_HOOK(0x1408888c0, gt::avatar::FontDraw_1408888c0)

// 0x1408889c0: GetBaseApp().
std::uint64_t GetBaseApp_1408889c0(char* svc) {
    void* fn = sub_140888790(svc + 0x48, GB_GP(const char, 0x140cc7f35));  // "GetBaseApp"
    FnCheck(fn);
    return FnCall<std::uint64_t>(fn);
}
GB_HOOK(0x1408889c0, gt::avatar::GetBaseApp_1408889c0)

// 0x1408889f0: WorldCamera::GetViewScreenRect(GetCamera()) (struct return).
void* GetViewScreenRect_1408889f0(void* result, char** svc) {
    void* fn = sub_140888790(*svc + 0x128, GB_GP(const char, 0x140cc7f40));  // "GetCamera"
    FnCheck(fn);
    std::uint32_t cam = FnCall<std::uint32_t>(fn);
    void* rect = sub_140888790(*svc + 0x148, GB_GP(const char, 0x140cc7f50));  // "WorldCamera::GetViewScreenRect"
    std::uint32_t v_cam = cam;
    FnCheck(rect);
    reinterpret_cast<void (*)(void*, void*, void*)>(GB_FIELD(void*, rect, 0x18))(result, rect, &v_cam);
    return result;
}
GB_HOOK(0x1408889f0, gt::avatar::GetViewScreenRect_1408889f0)

// 0x140888a70: iPadMapX(v).
float IPadMapX_140888a70(char* svc, float v) {
    void* fn = sub_140888790(svc + 0xe8, GB_GP(const char, 0x140cc7f6f));  // "iPadMapX"
    float v_in = v;
    FnCheck(fn);
    return FnCall<float>(fn, &v_in);
}
GB_HOOK(0x140888a70, gt::avatar::IPadMapX_140888a70)

// 0x140888ac0: pet name label lambda (draws the owner's name above the pet
// with a fading alpha for 5000 ticks after the battle event).
void PetNameLabel_140888ac0(void** cap, std::int32_t owner, std::uint32_t tick_off,
                            std::uint32_t net_off, std::uint32_t tile_off) {
    std::int32_t start = static_cast<std::int32_t>(sub_140809a20(cap[0], tick_off));
    char* svc_a = *static_cast<char**>(cap[1]);
    char* svc_b = static_cast<char*>(cap[2]);
    void* fn = sub_140888790(svc_a + 0x48, GB_GP(const char, 0x140cc7f35));  // "GetBaseApp"
    FnCheck(fn);
    std::uint32_t app = FnCall<std::uint32_t>(fn);
    void* get_tick = sub_140888790(svc_b + 0x88, GB_GP(const char, 0x140cc7f78));  // "GetTick"
    void* timing = sub_140888790(svc_b + 0x68, GB_GP(const char, 0x140cc7f80));  // "BaseApp::GetActiveTimingSystem"
    std::uint32_t v_app = app;
    FnCheck(timing);
    std::uint32_t ts = FnCall<std::uint32_t>(timing, &v_app);
    FnCheck(get_tick);
    std::int32_t now = static_cast<std::int32_t>(FnCall<std::uint32_t>(get_tick, &ts)) - 0x1388;
    if (now >= start) return;

    void* owner_fn = sub_140888790(*static_cast<char**>(cap[3]) + 8, GB_GP(const char, 0x140cc7f9f));  // "std::string owner"
    std::int32_t v_owner = owner;
    FnCheck(owner_fn);
    OrigString* name = FnCall<OrigString*>(owner_fn, &v_owner);
    if (name->len == 0) return;

    fn = sub_140888790(*static_cast<char**>(cap[1]) + 0x48, GB_GP(const char, 0x140cc7f35));
    FnCheck(fn);
    std::uint32_t app2 = FnCall<std::uint32_t>(fn);
    char* b = static_cast<char*>(cap[2]);
    std::uint32_t v_app2 = app2;
    if (GB_FIELD(void*, b, 0x78) == nullptr) sub_140b99cb0();
    std::uint32_t ts2 = MemberCall<std::uint32_t>(b, 0x68, &v_app2);
    if (GB_FIELD(void*, b, 0x98) == nullptr) sub_140b99cb0();
    std::int32_t tick = static_cast<std::int32_t>(MemberCall<std::uint32_t>(b, 0x88, &ts2));
    std::int32_t start2 = static_cast<std::int32_t>(sub_140809a20(cap[0], tick_off));
    std::uint32_t net = sub_140809a20(cap[0], net_off);
    fn = sub_140888790(static_cast<char*>(cap[2]) + 0x128, GB_GP(const char, 0x140cc7f40));  // "GetCamera"
    FnCheck(fn);
    std::uint32_t cam = FnCall<std::uint32_t>(fn);
    char* svc_b2 = static_cast<char*>(cap[2]);

    float sx;
    float sy;
    if (net == 0) {
        void* tile = sub_140888790(svc_b2 + 0x188, GB_GP(const char, 0x140cc7e50));  // "Tile::GetCenterInWorldCoordinates"
        std::uint32_t t = sub_140809a20(cap[0], tile_off);
        FnCheck(tile);
        std::uint64_t world = FnCall<std::uint64_t>(tile, &t);
        void* w2s = sub_140888790(static_cast<char*>(cap[2]) + 0x168,
                                  GB_GP(const char, 0x140cc7fc1));  // "WorldCamera::WorldToScreen"
        std::uint32_t v_cam = cam;
        FnCheck(w2s);
        std::uint64_t screen = FnCall<std::uint64_t>(w2s, &v_cam, &world);
        sx = BitsToFloat(static_cast<std::uint32_t>(screen));
        sy = BitsToFloat(static_cast<std::uint32_t>(screen >> 32)) + GB_G(float, 0x140cc8610);  // + 32.0f
    } else {
        char* field = svc_b2 + 0x1a8;
        void* f = sub_140888790(field, GB_GP(const char, 0x140cc7fb1));  // "NetAvatar field"
        std::uint32_t p12 = net, o12 = 0xc;
        FnCheck(f);
        std::uint32_t w12 = FnCall<std::uint32_t>(f, &p12, &o12);
        f = sub_140888790(field, GB_GP(const char, 0x140cc7fb1));
        std::uint32_t p4 = net, o4 = 4;
        FnCheck(f);
        std::uint32_t w4 = FnCall<std::uint32_t>(f, &p4, &o4);
        f = sub_140888790(field, GB_GP(const char, 0x140cc7fb1));
        std::uint32_t p8 = net, o8 = 8;
        FnCheck(f);
        std::uint32_t w8 = FnCall<std::uint32_t>(f, &p8, &o8);
        f = sub_140888790(field, GB_GP(const char, 0x140cc7fb1));
        std::uint32_t p16 = net, o16 = 0x10;
        FnCheck(f);
        std::uint32_t w16 = FnCall<std::uint32_t>(f, &p16, &o16);
        float wx = BitsToFloat(w12) * GB_G(float, 0x140cc85c8) + BitsToFloat(w4);  // * 0.5f
        float wy = BitsToFloat(w16) + BitsToFloat(w8);
        void* w2s = sub_140888790(static_cast<char*>(cap[2]) + 0x168, GB_GP(const char, 0x140cc7fc1));
        float world[2] = {wx, wy};
        std::uint32_t v_cam = cam;
        FnCheck(w2s);
        std::uint64_t screen = FnCall<std::uint64_t>(w2s, &v_cam, world);
        sx = BitsToFloat(static_cast<std::uint32_t>(screen));
        sy = BitsToFloat(static_cast<std::uint32_t>(screen >> 32));
    }

    void* mapx = sub_140888790(*static_cast<char**>(cap[4]) + 0xe8, GB_GP(const char, 0x140cc7f6f));  // "iPadMapX"
    float three = 3.0f;
    FnCheck(mapx);
    float lift = FnCall<float>(mapx, &three);
    std::int32_t elapsed = tick - start2;
    float remain = static_cast<float>(start2 + 0x1388 - tick);
    fn = sub_140888790(*static_cast<char**>(cap[1]) + 0x48, GB_GP(const char, 0x140cc7f35));
    FnCheck(fn);
    std::uint32_t app3 = FnCall<std::uint32_t>(fn);
    float y = static_cast<float>(elapsed) / GB_G(float, 0x140cc85d4) + lift;  // / 100.0f
    float alpha = remain / GB_G(float, 0x140cc85d8) * *static_cast<float*>(cap[5]);  // / 5000.0f
    y = y + sy;
    float shadow = *static_cast<float*>(cap[7]);
    sub_1408888c0(cap[6], app3, 1, shadow + sx, y + shadow, name, 5, alpha, 0x96);
    fn = sub_140888790(*static_cast<char**>(cap[1]) + 0x48, GB_GP(const char, 0x140cc7f35));
    FnCheck(fn);
    std::uint32_t app4 = FnCall<std::uint32_t>(fn);
    sub_1408888c0(cap[6], app4, 0, sx, y, name, 5, alpha, -1);
}
GB_HOOK(0x140888ac0, gt::avatar::PetNameLabel_140888ac0)

// 0x1408890a0: initialise a battle pet object from its metadata.  svc holds
// std::functions: +0x00 metadata storage, +0x20 resource owner, +0x40
// application owner, +0x60 surface size, +0x80 surface create, +0x100
// particle owner; +0x120 is passed to 0x14077abe0.
std::uint64_t InitBattlePet_1408890a0(char* pet, std::uint32_t id, void* src, char* svc) {
    if (FnEmpty(svc)) ThrowRuntimeError(GB_GP(const char, 0x140cc7fe0));  // "Pet metadata owner unavailable"
    char* storage = FnCall<char*>(svc);
    if (storage == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cc8000));  // "Pet metadata storage unavailable"
    char* meta = static_cast<char*>(sub_140793310(storage, id));
    sub_1407c7f50(pet, 0x3c, id);
    if (meta == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cc8028));  // "Original pet invalid metadata dereference"
    char* vec_begin = GB_FIELD(char*, storage, 0x8);
    const std::uint32_t* zero_a = GB_GP(const std::uint32_t, 0x140cc85b0);
    std::uint32_t v6c = sub_14073eba0(meta, 0x6c);
    sub_1407c81a0(pet, 0x3e, v6c);
    GB_FIELD(char*, pet, 0x240) = meta;
    for (const std::uint32_t* p = zero_a; p != zero_a + 4; ++p) sub_1407c7e80(pet, *p, 0);
    sub_1407c7e80(pet, 0x5c, 0x3c23d70au);  // 0.01f

    // std::map<uint32_t, ...> at meta+0xf0: lower_bound(100)
    char* header = meta + 0xf0;
    char* node = GB_FIELD(char*, meta, 0xf8);
    char* found = header;
    bool have_surface = false;
    if (node != nullptr) {
        while (node != nullptr) {
            char* left = GB_FIELD(char*, node, 0x10);
            char* right = GB_FIELD(char*, node, 0x18);
            if (GB_FIELD(std::uint32_t, node, 0x20) > 0x63) {
                found = node;
                node = left;
            } else {
                node = right;
            }
        }
        if (found != header && GB_FIELD(std::uint32_t, found, 0x20) <= 0x64 &&
            GB_FIELD(void*, found, 0x30) != nullptr)
            have_surface = true;
    }

    if (have_surface) {
        std::uint64_t meta_off = static_cast<std::uint64_t>(meta - vec_begin);
        if (GB_FIELD(void*, svc, 0x30) == nullptr || GB_FIELD(void*, svc, 0x50) == nullptr)
            ThrowRuntimeError(GB_GP(const char, 0x140cc8058));  // "Pet resource/application owners unavailable"
        char* resources = MemberCall<char*>(svc, 0x20);
        if (GB_FIELD(void*, svc, 0x50) == nullptr) sub_140b99cb0();
        char* files = MemberCall<char*>(svc, 0x40);
        if (GB_FIELD(char*, storage, 0x8) != vec_begin ||
            meta_off >= static_cast<std::uint64_t>(GB_FIELD(char*, storage, 0x10) - vec_begin))
            ThrowRuntimeError(GB_GP(const char, 0x140cc8088));  // "Original pet metadata lifetime invalidated"
        OrigString name;
        sub_140741100(&name, meta);
        StrDtor dname{&name};
        if (FnEmpty(resources) || GB_FIELD(void*, files, 0x58) == nullptr)
            ThrowRuntimeError(GB_GP(const char, 0x140cc80b8));  // "Pet resource/file providers unavailable"
        {
            OrigString path;
            sub_1407926c0(&path, &name, files);
            StrDtor dpath{&path};
            std::uint8_t flag = 0;
            FnCheck(resources);
            std::uint32_t res = FnCall<std::uint32_t>(resources, &path, &flag);
            sub_1407c7e80(pet, 0x38, res);
        }
        if (sub_1407c7fe0(pet, 0x38) != 0) {
            if (GB_FIELD(void*, svc, 0x90) == nullptr || GB_FIELD(void*, svc, 0x70) == nullptr)
                ThrowRuntimeError(GB_GP(const char, 0x140cc80e0));  // "Pet surface methods unavailable"
            std::uint32_t surf = sub_1407c7fe0(pet, 0x38);
            std::uint8_t flag2 = 0;
            if (GB_FIELD(void*, svc, 0x90) == nullptr) sub_140b99cb0();
            MemberCall<void>(svc, 0x80, &surf, &flag2);
            std::uint32_t surf2 = sub_1407c7fe0(pet, 0x38);
            std::int32_t w = 0x20;
            std::int32_t h = 0x20;
            if (GB_FIELD(void*, svc, 0x70) == nullptr) sub_140b99cb0();
            MemberCall<void>(svc, 0x60, &surf2, &w, &h);
        }
    } else {
        sub_1407c7e80(pet, 0x38, 0);
    }

    const std::uint32_t* zero_b = GB_GP(const std::uint32_t, 0x140cc8598);
    for (const std::uint32_t* p = zero_b; p != zero_b + 3; ++p) sub_1407c7e80(pet, *p, 0);
    std::uint32_t x = sub_1407ca770(src, 0xddc);
    sub_1407c7e80(pet, 0xc, x);
    std::uint32_t y = sub_1407ca770(src, 0xde0);
    sub_1407c7e80(pet, 0x10, y);
    sub_1407c7e80(pet, 0x64, 0);
    sub_1407c7e80(pet, 0x68, x);
    sub_1407c7e80(pet, 0x6c, y);
    sub_1407c7e80(pet, 0x70, x);
    sub_1407c7e80(pet, 0x74, y);
    if (GB_FIELD(void*, svc, 0x110) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cc8100));  // "Pet particle owner unavailable"
    void* particles = MemberCall<void*>(svc, 0x100);
    std::uint32_t px = sub_1407c7fe0(pet, 0xc);
    std::uint32_t py = sub_1407c7fe0(pet, 0x10);
    return sub_14077abe0(particles, 1, BitsToFloat(px), BitsToFloat(py) - GB_G(float, 0x140cc86f0),  // - 16.0f
                         0, 0x3f800000, 0, 0, svc + 0x120, 0);
}
GB_HOOK(0x1408890a0, gt::avatar::InitBattlePet_1408890a0)

// 0x1408896a0: byte at +4 of the first of the ten 12-byte battle slots of
// `player` whose word equals `value`; 0 when none matches.
std::uint32_t BattleSlotFlag_1408896a0(std::uint8_t* battle, std::uint32_t player, std::int32_t value) {
    std::uint32_t base = player * 0x16c4u;
    for (std::uint32_t k = 0; k < 10; ++k) {
        std::uint32_t off = base + 0x1650u + 12u * k;
        if (off > 0x2da4u) ThrowOutOfRange(GB_GP(const char, 0x140cc811f));  // "battle word"
        if (GB_FIELD(std::int32_t, battle, off) == value) {
            std::uint32_t off2 = base + 12u * k + 0x1654u;
            if (off2 == 0x2da8u) ArrayAtCheck(0x2da8, 0x2da8);
            return battle[off2];
        }
    }
    return 0;
}
GB_HOOK(0x1408896a0, gt::avatar::BattleSlotFlag_1408896a0)

// 0x140889870: spawn a particle near the pet when its battle slot flag is set.
void PetSlotParticle_140889870(void** cap, std::int32_t value, std::int32_t id, std::int32_t a6,
                               std::int32_t a7) {
    void** slot = static_cast<void**>(cap[0]);
    if (sub_1408896a0(slot[0], *static_cast<std::uint32_t*>(slot[1]), value) == 0) return;
    void* fn = sub_140888500(*static_cast<char**>(cap[1]), GB_GP(const char, 0x140cc7e72));  // "GetWorldRenderer"
    FnCheck(fn);
    std::uint32_t renderer = FnCall<std::uint32_t>(fn);
    void* rnd = sub_140888500(*static_cast<char**>(cap[2]) + 0x40, GB_GP(const char, 0x140cc7e83));  // "RandomRangeFloat"
    float lo1 = -8.0f, hi1 = 8.0f;
    FnCheck(rnd);
    float r1 = FnCall<float>(rnd, &lo1, &hi1);
    rnd = sub_140888500(*static_cast<char**>(cap[2]) + 0x40, GB_GP(const char, 0x140cc7e83));
    float lo2 = -8.0f, hi2 = 8.0f;
    FnCheck(rnd);
    float r2 = FnCall<float>(rnd, &lo2, &hi2);
    float y = r2 + *static_cast<float*>(cap[3]);
    float x = *static_cast<float*>(cap[5]) + r1;
    void* add = sub_140888500(*static_cast<char**>(cap[4]) + 0x20, GB_GP(const char, 0x140cc7e94));  // "ParticleSystem::Add"
    std::uint32_t v_ren = renderer;
    std::int32_t v_id = id;
    float v_x = x;
    float v_y = y;
    std::int32_t v_6 = a6;
    std::int32_t v_7 = a7;
    std::int32_t z0 = 0;
    std::int32_t z1 = 0;
    FnCheck(add);
    FnCall<std::uint64_t>(add, &v_ren, &v_id, &v_x, &v_y, &v_6, &v_7, &z0, &z1);
}
GB_HOOK(0x140889870, gt::avatar::PetSlotParticle_140889870)

// 0x14088bb50: does `player` have a flagged slot of kind 2 (checked first)
// or of kind 12?  Slot k: word at base+0x1650+12k (slot 0 read through
// 0x140809a20), flag byte at base+0x1654+12k.
bool BattleHasFlaggedSlot_14088bb50(std::uint8_t* battle, std::uint32_t player) {
    std::uint32_t base = player * 0x16c4u;
    std::int32_t t0 = static_cast<std::int32_t>(sub_140809a20(battle, base + 0x1650u));
    std::uint32_t k = 0;
    std::uint32_t off;
    bool found2 = false;
    if (t0 == 2) {
        found2 = true;
    } else {
        for (k = 1; k < 10; ++k) {
            off = base + 0x1650u + 12u * k;
            if (off > 0x2da4u) ThrowOutOfRange(GB_GP(const char, 0x140cc811f));  // "battle word"
            if (GB_FIELD(std::int32_t, battle, off) == 2) {
                found2 = true;
                break;
            }
        }
    }
    if (found2) {
        off = base + 0x1654u + 12u * k;
        if (off > 0x2da7u) ArrayAtCheck(off, 0x2da8);
        if (battle[off] != 0) return true;
        if (t0 == 12) {
            k = 0;
            goto found12;
        }
        for (k = 1; k < 10; ++k) {
            off = base + 0x1650u + 12u * k;
            if (off > 0x2da4u) ThrowOutOfRange(GB_GP(const char, 0x140cc811f));
            if (GB_FIELD(std::int32_t, battle, off) == 12) goto found12;
        }
        return false;
    }
    // no kind-2 slot: every word offset was validated above
    if (t0 == 12) {
        k = 0;
        goto found12;
    }
    if (GB_FIELD(std::int32_t, battle, base + 0x165cu) == 12) return battle[base + 0x1660u] != 0;
    for (k = 2; k < 10; ++k) {
        off = base + 0x1650u + 12u * k;
        if (k >= 3 && off > 0x2da4u) ThrowOutOfRange(GB_GP(const char, 0x140cc811f));
        if (GB_FIELD(std::int32_t, battle, off) == 12) goto found12;
    }
    return false;
found12:
    off = base + 0x1654u + 12u * k;
    if (off > 0x2da7u) ArrayAtCheck(off, 0x2da8);
    return battle[off] != 0;
}
GB_HOOK(0x14088bb50, gt::avatar::BattleHasFlaggedSlot_14088bb50)

}  // namespace gt::avatar
