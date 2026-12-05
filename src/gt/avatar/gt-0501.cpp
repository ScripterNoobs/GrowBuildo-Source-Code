// Batch gt-0501 (index 500): 0x14085b200 .. 0x14085fa70 (avatar / caller metadata).
// Caller-metadata cursor accessors that throw std::runtime_error, a
// std::function key-lookup thunk, the hair / hat draw lambdas and the avatar
// resource rebuild (0x14085c790).  Translated from the assembly
// (out/cache/text.dis), cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <bit>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_500_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140abd5c0(void* exc, const char* what);                        // runtime_error-like ctor (typeinfo @0x140d06a80)
void sub_140abd840(void* exc);                                          // its destructor

// game code
std::uint32_t sub_1407ca770(void* obj, std::uint64_t offset);          // u32 field via +0x1200 override
std::uint8_t sub_14073eb40(void* rec, std::uint64_t kind);              // metadata record byte
void sub_1407a6a30(void* renderer, std::uint32_t item, std::uint32_t variant,
                   gt::avatar::Vec2f pos, gt::avatar::Vec2f scale, std::int32_t mode,
                   std::int32_t color, std::int32_t arg8, std::uint64_t arg9,
                   std::uint32_t arg10, void* owner_fn);
void sub_1408559e0(void* self, std::uint32_t* arg);
void sub_1405e3160();
void sub_14037d6d0(void* out, std::uint64_t p38, std::uint64_t p3a8, void* self58,
                   std::uint64_t a3, std::uint64_t a4, std::uint64_t a5, void* params);
void sub_1401b4ba0(void* params);                                       // ~ResourceParams2c0
void sub_1401bdf50(void* builder);                                      // ~ResourceBuilder165f0
void sub_140791270(void* b, void* a, std::int32_t flag);
void* sub_1407cda80(void* p);
void sub_1407d2cc0(void* p, std::uint32_t id, float f3, float f4, std::uint32_t a5,
                   gt::avatar::Vec2f scale, void* builder);
void sub_1407908c0(void* b);
void* sub_14035d420(void* lookup, std::uint64_t key);                   // map<u32,...> find, value at node+0x28
void sub_1400883a0(gt::avatar::RawString* s, const char* p, std::uint64_t n);  // string _M_construct(p, n)
std::uint64_t sub_140a3ac60(gt::avatar::RawString* s, const char* p, std::uint64_t pos,
                            std::uint64_t n);                           // basic_string::find(const char*, pos, n)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void sub_140acf650(void* str);                                          // ~basic_string()

// std::function manager / invoker pairs stored in the 0x2c0 parameter block
void sub_1408543a0();
void sub_1408543d0();
void sub_1408543e0();
void sub_140854410();
void sub_140854420();
void sub_140854580();
}

namespace gt::avatar {

namespace {

constexpr std::uint64_t kInv280Over8 = 0xaf8af8af8af8af8bull;  // (x >> 3) * k == x / 0x118

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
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

// throw <class with ctor 0x140abd5c0>(msg)   (typeinfo pointer read from 0x140d06a80)
[[noreturn]] void ThrowRuntimeErrorAlt(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140abd5c0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// &vec[index] of the 0x118-byte records, or nullptr when the cursor is stale.
inline std::uint8_t* CursorRecord(const CallerMetaCursor* cur) {
    CallerMetaVec* vec = cur->vec;
    if (vec != nullptr) {
        std::uint8_t* begin = cur->begin;
        if (begin == vec->begin) {
            std::uint64_t index = cur->index;
            std::uint64_t count =
                static_cast<std::uint64_t>(static_cast<std::int64_t>(vec->end - begin) >> 3) * kInv280Over8;
            if (index < count) return begin + index * 0x118;
        }
    }
    return nullptr;
}

// std::function<void()>::operator() on the function at owner+0xe0.
inline void CallOwnerFunction(std::uint8_t* owner) {
    StdFunctionRaw* fn = reinterpret_cast<StdFunctionRaw*>(owner + 0xe0);
    if (fn->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*)>(fn->invoker)(fn);
}

// std::function<void*(const uint32_t&)>::operator()(src->+0x3c)
inline void* CallLookup(CallerLookup* lk) {
    StdFunctionRaw* fn = lk->fn;
    std::uint32_t key = GB_FIELD(std::uint32_t, lk->src, 0x3c);
    if (fn->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<void* (*)(void*, std::uint32_t*)>(fn->invoker)(fn, &key);
}

}  // namespace

// 0x14085f340: invoke std::function `fn` with the u32 at obj+0x3c.
void* InvokeWithKey3c_14085f340(StdFunctionRaw* fn, std::uint8_t* obj) {
    std::uint32_t key = GB_FIELD(std::uint32_t, obj, 0x3c);
    if (fn->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<void* (*)(void*, std::uint32_t*)>(fn->invoker)(fn, &key);
}
GB_HOOK(0x14085f340, gt::avatar::InvokeWithKey3c_14085f340)

// 0x14085f370: face caller metadata record.
std::uint8_t* FaceCallerMetadata_14085f370(CallerMetaCursor* cur) {
    std::uint8_t* rec = CursorRecord(cur);
    if (rec != nullptr) return rec;
    ThrowRuntimeError(GB_GP(const char, 0x140cc5e60));  // "Face caller metadata storage unavailable"
}
GB_HOOK(0x14085f370, gt::avatar::FaceCallerMetadata_14085f370)

// 0x14085f400: hair caller metadata record.
std::uint8_t* HairCallerMetadata_14085f400(CallerMetaCursor* cur) {
    std::uint8_t* rec = CursorRecord(cur);
    if (rec != nullptr) return rec;
    ThrowRuntimeError(GB_GP(const char, 0x140cc5e90));  // "Hair caller metadata unavailable"
}
GB_HOOK(0x14085f400, gt::avatar::HairCallerMetadata_14085f400)

// 0x14085f490: hat caller metadata record.
std::uint8_t* HatCallerMetadata_14085f490(CallerMetaCursor* cur) {
    std::uint8_t* rec = CursorRecord(cur);
    if (rec != nullptr) return rec;
    ThrowRuntimeError(GB_GP(const char, 0x140cc5eb8));  // "Hat caller metadata unavailable"
}
GB_HOOK(0x14085f490, gt::avatar::HatCallerMetadata_14085f490)

// 0x14085f520: hair draw lambda.
void DrawHair_14085f520(CallerDrawCapture* c, std::int32_t item_base, std::int32_t color, float y_offset,
                        bool lifted, float alpha) {
    CallOwnerFunction(c->owner);
    std::uint8_t* obj = static_cast<std::uint8_t*>(CallLookup(c->lookup));
    Vec2f scale;
    std::memcpy(&scale, c->scale_src + 0x54, sizeof(scale));
    const float sy = scale.y;
    float x = std::bit_cast<float>(sub_1407ca770(obj, 0xe3c));
    x = x * 0.5f;
    x = x * scale.x;
    x = x + *c->x;
    float y0 = *c->y;
    float y;
    if (lifted) {
        color = -1;
        float t = (y_offset + 16.0f) * sy;
        float yb = y0 - t;
        float h = std::bit_cast<float>(sub_1407ca770(obj, 0xe40));
        y = (h * 0.5f) * sy + yb;
        if (!(alpha > 1.0f)) {  // comiss + jbe: NaN also computes
            float v = 255.0f * alpha;
            if (v != v) {
                color = static_cast<std::int32_t>(0xffffff00u);
            } else if (-2147483648.0f >= v) {
                color = 0x7fffff00;
            } else {
                // cvttss2si: out-of-range values give 0x80000000 like the original
                color = _mm_cvttss_si32(_mm_set_ss(v)) - 0x100;
            }
        }
    } else {
        float yb = -16.0f * sy;
        yb = yb + y0;
        float h = std::bit_cast<float>(sub_1407ca770(obj, 0xe40));
        y = (h * 0.5f) * sy + yb;
    }
    Vec2f pos{x, y};
    std::uint8_t* rec = CursorRecord(c->meta);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cc5e90));  // "Hair caller metadata unavailable"
    void* owner_fn = c->owner + 0xe0;
    std::uint32_t v38 = *c->value_38;
    std::uint8_t b37 = sub_14073eb40(rec, 0x25);
    std::uint8_t b36 = sub_14073eb40(rec, 0x24);
    sub_1407a6a30(*c->renderer, static_cast<std::uint32_t>(b36) + static_cast<std::uint32_t>(item_base), b37, pos,
                  scale, 2, color, 0, 0, v38, owner_fn);
}
GB_HOOK(0x14085f520, gt::avatar::DrawHair_14085f520)

// 0x14085f820: hat draw lambda.
void DrawHat_14085f820(CallerDrawCapture* c, std::int32_t item_base, std::int32_t color) {
    CallOwnerFunction(c->owner);
    std::uint8_t* obj = static_cast<std::uint8_t*>(CallLookup(c->lookup));
    Vec2f scale;
    std::memcpy(&scale, c->scale_src + 0x54, sizeof(scale));
    std::uint8_t* src = GB_FIELD(std::uint8_t*, obj, 0x1200);
    if (src == nullptr) src = obj;
    std::uint32_t wbits = static_cast<std::uint32_t>(src[0xe3d]) << 8 | static_cast<std::uint32_t>(src[0xe3e]) << 16 |
                          static_cast<std::uint32_t>(src[0xe3c]) | static_cast<std::uint32_t>(src[0xe3f]) << 24;
    float y0 = -16.0f * scale.y;
    y0 = y0 + *c->y;
    float x0 = *c->x;
    std::uint32_t hbits = sub_1407ca770(obj, 0xe40);
    float px = std::bit_cast<float>(wbits) * 0.5f;
    float py = std::bit_cast<float>(hbits) * 0.5f;
    px = px * scale.x;
    py = py * scale.y;
    px = px + x0;
    py = py + y0;
    Vec2f pos{px, py};
    std::uint8_t* rec = CursorRecord(c->meta);
    if (rec == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140cc5eb8));  // "Hat caller metadata unavailable"
    void* owner_fn = c->owner + 0xe0;
    std::uint32_t v38 = *c->value_38;
    std::uint8_t b37 = sub_14073eb40(rec, 0x25);
    std::uint8_t b36 = sub_14073eb40(rec, 0x24);
    sub_1407a6a30(*c->renderer, static_cast<std::uint32_t>(b36) + static_cast<std::uint32_t>(item_base), b37, pos,
                  scale, 2, color, 0, 0, v38, owner_fn);
}
GB_HOOK(0x14085f820, gt::avatar::DrawHat_14085f820)

namespace {

inline void Put64(std::uint8_t* o, std::size_t off, std::uint64_t v) { GB_FIELD(std::uint64_t, o, off) = v; }
inline void PutPtr(std::uint8_t* o, std::size_t off, const void* v) { GB_FIELD(const void*, o, off) = v; }

// Inline construction of the 0x2c0-byte parameter block as done in 0x14085c790:
// exactly the stores of the original (the 8-byte gap at +0x120 and the upper
// halves of the map-header color words stay unwritten).
void InitParams(std::uint8_t* o) {
    for (std::size_t off = 0; off < 0x120; off += 8) Put64(o, off, 0);
    // std::map headers at +0x128, +0x178, +0x1a8, +0x1d8, +0x270
    GB_FIELD(std::uint32_t, o, 0x128) = 0;
    Put64(o, 0x130, 0);
    PutPtr(o, 0x138, o + 0x128);
    PutPtr(o, 0x140, o + 0x128);
    Put64(o, 0x148, 0);
    for (std::size_t off = 0x150; off < 0x170; off += 8) Put64(o, off, 0);
    GB_FIELD(std::uint32_t, o, 0x178) = 0;
    Put64(o, 0x180, 0);
    PutPtr(o, 0x188, o + 0x178);
    PutPtr(o, 0x190, o + 0x178);
    Put64(o, 0x198, 0);
    GB_FIELD(std::uint32_t, o, 0x1a8) = 0;
    Put64(o, 0x1b0, 0);
    PutPtr(o, 0x1b8, o + 0x1a8);
    PutPtr(o, 0x1c0, o + 0x1a8);
    Put64(o, 0x1c8, 0);
    GB_FIELD(std::uint32_t, o, 0x1d8) = 0;
    Put64(o, 0x1e0, 0);
    PutPtr(o, 0x1e8, o + 0x1d8);
    PutPtr(o, 0x1f0, o + 0x1d8);
    for (std::size_t off = 0x1f8; off < 0x268; off += 8) Put64(o, off, 0);
    GB_FIELD(std::uint32_t, o, 0x270) = 0;
    Put64(o, 0x278, 0);
    PutPtr(o, 0x280, o + 0x270);
    PutPtr(o, 0x288, o + 0x270);
    for (std::size_t off = 0x290; off < 0x2c0; off += 8) Put64(o, off, 0);
}

struct ParamsDtor {
    ResourceParams2c0* p;
    ~ParamsDtor() { sub_1401b4ba0(p); }
};

struct BuilderDtor {
    ResourceBuilder165f0* p;
    bool armed;
    ~BuilderDtor() {
        if (armed) sub_1401bdf50(p);
    }
};

}  // namespace

// 0x14085c790: rebuild the avatar resources through a stack 0x165f0-byte builder.
// Unwind order matches the landing pads: params block, then builder, then the
// first (unused) parameter block.
void RebuildAvatarResources_14085c790(std::uint8_t* self, std::uint32_t* arg, std::uint64_t a3, std::uint64_t a4,
                                      std::uint64_t a5) {
    sub_1408559e0(self, arg);
    sub_1405e3160();
    ResourceParams2c0 keep;
    InitParams(keep.bytes);
    ParamsDtor keep_dtor{&keep};
    ResourceBuilder165f0 builder;
    BuilderDtor builder_dtor{&builder, false};
    {
        ResourceParams2c0 params;
        InitParams(params.bytes);
        PutPtr(params.bytes, 0x78, reinterpret_cast<const void*>(&sub_140854410));
        PutPtr(params.bytes, 0x70, reinterpret_cast<const void*>(&sub_1408543e0));
        PutPtr(params.bytes, 0x98, reinterpret_cast<const void*>(&sub_1408543d0));
        PutPtr(params.bytes, 0x90, reinterpret_cast<const void*>(&sub_1408543a0));
        PutPtr(params.bytes, 0x118, reinterpret_cast<const void*>(&sub_140854580));
        PutPtr(params.bytes, 0x110, reinterpret_cast<const void*>(&sub_140854420));
        ParamsDtor params_dtor{&params};
        sub_14037d6d0(&builder, GB_FIELD(std::uint64_t, self, 0x38), GB_FIELD(std::uint64_t, self, 0x3a8),
                      self + 0x58, a3, a4, a5, &params);
        builder_dtor.armed = true;
    }
    std::uint8_t* res = GB_FIELD(std::uint8_t*, builder.bytes, 0x15a90);
    std::uint8_t* tgt = GB_FIELD(std::uint8_t*, builder.bytes, 0x15a98);
    sub_140791270(tgt, res + 0x440, 1);
    if (GB_FIELD(std::uint64_t, res, 0x128) != GB_FIELD(std::uint64_t, GB_FIELD(std::uint8_t*, res, 0x120), 0x8))
        ThrowRuntimeErrorAlt(GB_GP(const char, 0x140cc2e68));  // "avatar resource metadata owner replaced"
    void* p = sub_1407cda80(res + 0x20);
    sub_1407d2cc0(p, GB_FIELD(std::uint32_t, tgt, 0x15c8), 0.0f, 0.0f, 0, Vec2f{1.0f, 1.0f}, &builder);
    sub_1407908c0(tgt);
    GB_FIELD(std::int32_t, self, 0x4) += 1;
}
GB_HOOK(0x14085c790, gt::avatar::RebuildAvatarResources_14085c790)

namespace {

inline char* SsoBuf(RawString* s) { return s->buf; }

struct NameGuard {
    RawString* s;
    bool armed;
    ~NameGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Move-construct dst (raw storage) from src as the inlined libstdc++ code does
// when relocating vector elements (no reset of src).
inline void RelocateString(RawString* dst, RawString* src) {
    dst->p = SsoBuf(dst);
    if (src->p == SsoBuf(src)) {
        std::memcpy(dst->buf, src->buf, static_cast<std::uint32_t>(src->len + 1));
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = src->len;
}

}  // namespace

// 0x14085b200: collect a named entry for the item in `arg` (name from the
// lookup map at collector+0x38), then forward `arg` to the next std::function.
std::uint64_t CollectNamedEntry_14085b200(CollectCapture** closure, const std::uint8_t* arg) {
    CollectCapture* cap = *closure;
    EntryCollector* col = cap->collector;
    col->total_28 += 1;
    if (cap->flag != 0)
        col->flagged_2c += 1;
    else
        col->plain_34 += 1;

    RawString name;
    name.p = SsoBuf(&name);
    name.len = 0;
    name.buf[0] = 0;
    std::uint64_t q20 = 0;
    std::uint32_t d28 = 0;
    std::uint64_t q2c = 0;
    std::uint8_t flag34 = 0;
    (void)q20; (void)d28; (void)q2c; (void)flag34;
    NameGuard guard{&name, true};

    std::uint64_t key = *reinterpret_cast<const std::uint64_t*>(arg);
    std::uint8_t* found = nullptr;
    if ((key >> 32) == 0) found = static_cast<std::uint8_t*>(sub_14035d420(col->lookup_38, key));
    if (found != nullptr) {
        RawString tmp;
        tmp.p = SsoBuf(&tmp);
        sub_1400883a0(&tmp, GB_FIELD(const char*, found, 0x48), GB_FIELD(std::uint64_t, found, 0x50));
        // name = std::move(tmp)  (name is an empty SSO string here)
        if (tmp.p != SsoBuf(&tmp)) {
            name.p = tmp.p;
            name.len = tmp.len;
            name.cap = tmp.cap;
            tmp.p = SsoBuf(&tmp);
        } else {
            std::uint64_t n = tmp.len;
            if (n != 0) {
                if (n == 1)
                    name.p[0] = tmp.buf[0];
                else
                    std::memcpy(name.p, tmp.buf, static_cast<std::uint32_t>(n));
            }
            name.p[n] = 0;
            name.len = n;
        }
        tmp.p[0] = 0;
        if (tmp.p != SsoBuf(&tmp)) sub_140af1ff0(tmp.p, tmp.cap + 1);
    }

    std::uint8_t flag = cap->flag;
    if (flag != 0) {
        std::uint64_t pos = sub_140a3ac60(&name, GB_GP(const char, 0x140cc32f1), 0, 11);  // "player_face"
        col = cap->collector;
        if (pos != ~0ull) col->face_30 += 1;
        flag = cap->flag;
    } else {
        col = cap->collector;
    }

    NamedEntry38* end = col->end;
    NamedEntry38* begin = col->begin;
    flag34 = flag;
    q20 = *reinterpret_cast<const std::uint64_t*>(arg + 0x8);
    d28 = *reinterpret_cast<const std::uint32_t*>(arg + 0x24);
    std::memcpy(&q2c, arg + 0x10, 8);
    std::int64_t bytes = reinterpret_cast<std::uint8_t*>(end) - reinterpret_cast<std::uint8_t*>(begin);
    if (bytes <= 0x37fc8) {
        if (end != col->cap_end) {
            // emplace_back(std::move(entry)); the local name is left as is.
            end->name.p = SsoBuf(&end->name);
            if (name.p == SsoBuf(&name)) {
                std::memcpy(end->name.buf, name.buf, static_cast<std::uint32_t>(name.len + 1));
            } else {
                end->name.p = name.p;
                end->name.cap = name.cap;
            }
            end->name.len = name.len;
            end->q20 = q20;
            end->d28 = d28;
            end->q2c = q2c;
            end->flag34 = flag34;
            col->end = reinterpret_cast<NamedEntry38*>(reinterpret_cast<std::uint8_t*>(col->end) + 0x38);
            goto call_next;
        }
        // _M_realloc_append
        std::uint64_t n = static_cast<std::uint64_t>(bytes >> 3) * 0x6db6db6db6db6db7ull;
        std::uint64_t grow = n != 0 ? n : 1;
        std::uint64_t alloc = (grow + n) * 0x38;
        std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(alloc));
        NamedEntry38* slot = reinterpret_cast<NamedEntry38*>(nb + bytes);
        slot->name.p = SsoBuf(&slot->name);
        std::uint64_t len = name.len;
        if (name.p == SsoBuf(&name)) {
            std::memcpy(slot->name.buf, name.buf, static_cast<std::uint32_t>(len + 1));
        } else {
            slot->name.p = name.p;
            slot->name.cap = name.cap;
        }
        slot->d28 = d28;
        name.p = SsoBuf(&name);
        slot->name.len = len;
        name.buf[0] = 0;
        name.len = 0;
        slot->flag34 = flag34;
        slot->q20 = q20;
        slot->q2c = q2c;
        NamedEntry38* dst = reinterpret_cast<NamedEntry38*>(nb);
        for (NamedEntry38* src = begin; src != end; ++src, ++dst) {
            RelocateString(&dst->name, &src->name);
            dst->q20 = src->q20;
            dst->d28 = src->d28;
            dst->q2c = src->q2c;
            dst->flag34 = src->flag34;
        }
        NamedEntry38* new_end = dst + 1;
        if (begin != nullptr)
            sub_140af1ff0(begin, reinterpret_cast<std::uint8_t*>(col->cap_end) - reinterpret_cast<std::uint8_t*>(begin));
        col->begin = reinterpret_cast<NamedEntry38*>(nb);
        col->end = new_end;
        col->cap_end = reinterpret_cast<NamedEntry38*>(nb + alloc);
    }
    if (name.p != SsoBuf(&name)) sub_140af1ff0(name.p, name.cap + 1);

call_next:
    if (cap->next.manager == nullptr) sub_140b99cb0();  // landing pad destroys `name`
    guard.armed = false;
    return reinterpret_cast<std::uint64_t (*)(void*, const std::uint8_t*)>(cap->next.invoker)(&cap->next, arg);
}
GB_HOOK(0x14085b200, gt::avatar::CollectNamedEntry_14085b200)

}  // namespace gt::avatar
