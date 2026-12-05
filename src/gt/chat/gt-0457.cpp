// Batch gt-0457 (index 456): gt-app functions at 0x140791f90..0x14079334b.
//
// * tile flag helpers (+0x1a flags, +0xf2 checksum = flags + (+0x14) + the
//   global u16 at *[0x140d055c0]) and the LCG that refreshes that u16;
// * adventure tile index validation ("adventure tile index");
// * audio asset name helpers: mp3 -> ogg rewrite (0x1407920f0), the
//   "_beta." / prefix probing resolver (0x1407926c0) and the lives suffix
//   (" `1(N lives)``" / " `4(last life!)``") name decoration (0x140792240);
// * positioned audio playback ("Original positioned audio ... unavailable");
// * item scalar sum (0x140793280) and a 280-byte-element vector accessor.
//
// Translated from out/cache/text.dis and the ida-full Hex-Rays output.  All
// Hex-Rays JUMPOUTs are noreturn throw helpers followed by their landing pads
// (string disposal, std::function destruction, exception-object release);
// these are reproduced with guards in the same order.  Inline libstdc++ string
// moves are written out byte for byte as the binary does them.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_456_types.hpp"

using gt::chat::b456::AssetNameOpts;
using gt::chat::b456::PositionedAudioApp;
using gt::chat::b456::PositionedAudioCtx;
using gt::chat::b456::PositionedAudioManager;
using gt::chat::b456::StdFunctionRep;
using gt::chat::b456::StdStringRep;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_140acf650(void* str);                                    // string::_M_dispose
StdStringRep* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                            std::uint64_t n2);                    // string::_M_replace
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
StdStringRep* sub_140ad2390(void* str, const char* s, std::uint64_t n);     // string::_M_append
StdStringRep* sub_140ad0ee0(void* str, const char* s);            // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                         // string(string&&)
std::uint64_t sub_140a3aed0(const void* str, char c, std::uint64_t pos);     // string::rfind(char, pos)
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                     // string::find(const char*, pos, n)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);    // string _M_construct(p, n)
void sub_140088440(void* str, const char* beg, const char* end, std::uint64_t tag);  // _M_construct(beg, end)
void sub_140077ea0(void* result, const void* a, const void* b);   // operator+(const string&, const string&)
void sub_140075c40(void* str, const char* s, void* alloc);        // string(const char*, const allocator&)
void sub_140001520(void* str, std::int32_t value);                // std::to_string(int)

// game
StdStringRep* sub_1407920f0(StdStringRep* result, const StdStringRep* name, const AssetNameOpts* opts);
StdStringRep* sub_1407926c0(StdStringRep* result, const StdStringRep* name, AssetNameOpts* opts);
std::uint32_t sub_14073eba0(const void* item, std::uint64_t off);  // item scalar u32 read (bounds 0xe4)
}

namespace gt::chat {
namespace {

// ---------------------------------------------------------------- helpers

template <class T>
inline T Ld(const void* p) {
    T v;
    std::memcpy(&v, p, sizeof(T));
    return v;
}
template <class T>
inline void St(void* p, T v) {
    std::memcpy(p, &v, sizeof(T));
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Landing-pad disposal of a local std::string (calls _M_dispose).
struct StrGuard {
    StdStringRep* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Landing-pad destruction of a local std::function (manager op 3).
struct FnGuard {
    StdFunctionRep* f;
    ~FnGuard() {
        if (f != nullptr && f->manager != nullptr)
            reinterpret_cast<bool (*)(void*, const void*, int)>(f->manager)(f, f, 3);
    }
};

inline void StrDisposeInline(StdStringRep* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Inline move construction into a local (SSO bytes copied with (len+1) & 0x3f).
inline void MoveStrLocal(StdStringRep* dst, StdStringRep* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->size + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->size = src->size;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->size = 0;
}

// Inline move construction into the returned string (SSO bytes copied with a
// 32-bit (len+1) count).
inline void MoveStrOut(StdStringRep* dst, StdStringRep* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->size + 1);
        std::memcpy(dst->buf, src->buf, n);
    }
    dst->size = src->size;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->size = 0;
}

inline std::uint16_t GlobalTileKey() {
    return *GB_G(std::uint16_t*, 0x140d055c0);
}

}  // namespace

// ------------------------------------------------------------------ tiles

// 0x140791f90: flags |= bits; checksum = flags + (+0x14) + key.
// Returns (u16)((+0x14) + key) zero-extended.
std::uint32_t TileOrFlags(void* tile, std::uint32_t bits) {
    std::uint16_t flags = static_cast<std::uint16_t>(Ld<std::uint16_t>(static_cast<char*>(tile) + 0x1a) |
                                                     static_cast<std::uint16_t>(bits));
    std::uint16_t key = GlobalTileKey();
    std::uint16_t s = static_cast<std::uint16_t>(key + Ld<std::uint16_t>(static_cast<char*>(tile) + 0x14));
    St<std::uint16_t>(static_cast<char*>(tile) + 0x1a, flags);
    St<std::uint16_t>(static_cast<char*>(tile) + 0xf2, static_cast<std::uint16_t>(flags + s));
    return s;
}

// 0x140791fb0: flags |= 0x40; returns ((u16)(+0x14 + key)) + flags (32-bit).
std::uint32_t TileSetFlag40(void* tile) {
    std::uint16_t key = GlobalTileKey();
    std::uint32_t flags = Ld<std::uint16_t>(static_cast<char*>(tile) + 0x1a);
    std::uint32_t s = static_cast<std::uint16_t>(key + Ld<std::uint16_t>(static_cast<char*>(tile) + 0x14));
    flags |= 0x40;
    std::uint32_t r = s + flags;
    St<std::uint16_t>(static_cast<char*>(tile) + 0x1a, static_cast<std::uint16_t>(flags));
    St<std::uint16_t>(static_cast<char*>(tile) + 0xf2, static_cast<std::uint16_t>(r));
    return r;
}

// 0x140791fe0: flags &= ~bits.  The 32-bit return keeps the upper half of ~bits.
std::uint32_t TileClearFlags(void* tile, std::uint32_t bits) {
    std::uint16_t key = GlobalTileKey();
    std::uint32_t s = static_cast<std::uint16_t>(key + Ld<std::uint16_t>(static_cast<char*>(tile) + 0x14));
    std::uint32_t nb = ~bits;
    std::uint16_t lo = static_cast<std::uint16_t>(Ld<std::uint16_t>(static_cast<char*>(tile) + 0x1a) &
                                                  static_cast<std::uint16_t>(nb));
    std::uint32_t edx = (nb & 0xffff0000u) | lo;
    std::uint32_t r = s + edx;
    St<std::uint16_t>(static_cast<char*>(tile) + 0x1a, lo);
    St<std::uint16_t>(static_cast<char*>(tile) + 0xf2, static_cast<std::uint16_t>(r));
    return r;
}

// 0x140792010: validates a cached adventure tile index (248-byte tiles in the
// vector at +0x68 of the world); stale entries are reset to -1.
std::uint32_t AdventureTileIndexValidate(std::uint32_t* slots, std::uint32_t idx, void* world) {
    std::uint32_t v = slots[idx];
    if (v == 0xffffffffu) return v;
    if (static_cast<std::int32_t>(v) < 0) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));
    std::uint64_t begin = GB_FIELD(std::uint64_t, world, 0x68);
    std::uint64_t end = GB_FIELD(std::uint64_t, world, 0x70);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (static_cast<std::uint64_t>(v) >= count) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));
    std::uint32_t k = Ld<std::uint16_t>(reinterpret_cast<const char*>(begin) +
                                        static_cast<std::uint64_t>(v) * 0xf8 + 0x14);
    if (k - 0x69eu <= 8u) {
        if ((k & 1u) == 0) return v;
    } else {
        if (k == 0x126c) return v;
        if (k == 0x1282) return v;
    }
    slots[idx] = 0xffffffffu;
    return 0xffffffffu;
}

// ------------------------------------------------------------ asset names

// 0x1407920f0: result = name; for kind 4/9 or (flag_4 && flag_5) every "mp3"
// is replaced by "ogg".
StdStringRep* AssetNameMp3ToOgg(StdStringRep* result, const StdStringRep* name, const AssetNameOpts* opts) {
    std::uint64_t n = name->size;
    char* dst = result->buf;
    result->ptr = dst;
    const char* src = name->ptr;
    std::uint64_t size;
    bool single = false;
    if (n > 15) {
        dst = sub_140ad2550(result, &n, 0);
        result->ptr = dst;
        result->capacity = n;
        if (n == 0) {
            single = true;
        } else if (n + 1 == 0) {
            size = 0xffffffffffffffffull;
            goto stored;
        } else {
            std::memcpy(dst, src, n + 1);
        }
    } else if (n == 0) {
        single = true;
    } else {
        std::memcpy(dst, src, n + 1);
    }
    if (single) dst[0] = src[0];
    size = n;
stored:
    result->size = size;

    if (opts->kind == 4 || opts->kind == 9 || (opts->flag_4 != 0 && opts->flag_5 != 0)) {
        StrGuard g{result};
        std::uint64_t pos = sub_140a3ac60(result, GB_GP(const char, 0x140caca63), 0, 3);  // "mp3"
        while (pos != 0xffffffffffffffffull) {
            std::uint64_t sz = result->size;
            std::uint64_t cnt = sz - pos;
            if (cnt > 3) cnt = 3;
            if (sz < pos)
                sub_140b99ad0(GB_GP(const char, 0x140caca28), GB_GP(const char, 0x140caca11), pos, sz);
            sub_140acf670(result, pos, cnt, GB_GP(const char, 0x140caca5f), 3);  // "ogg"
            pos = sub_140a3ac60(result, GB_GP(const char, 0x140caca63), pos + 3, 3);
        }
        g.s = nullptr;
    }
    return result;
}

// 0x140792240: name decorated with the remaining lives (" `1(N lives)``" or
// " `4(last life!)``") when enabled.
StdStringRep* NameWithLives(StdStringRep* result, const StdStringRep* name, const void* info, char enabled) {
    std::int32_t lives;
    if (enabled == 0 || GB_FIELD(std::uint8_t, info, 0x1b) == 0 ||
        (lives = GB_FIELD(std::int32_t, info, 0x20)) <= 0) {
        std::uint64_t len = name->size;
        result->ptr = result->buf;
        sub_1400883a0(result, name->ptr, len);
        return result;
    }

    StdStringRep num;    // rsp+0x80
    StdStringRep tmp;    // rsp+0x60
    StdStringRep text;   // rsp+0x40
    bool own_tmp;        // dil
    StrGuard g_num{nullptr};
    StrGuard g_tmp{nullptr};
    if (lives != 1) {
        sub_140001520(&num, lives);
        g_num.s = &num;
        StdStringRep* r = sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140caca79), 4);  // " `1("
        MoveStrLocal(&tmp, r);
        g_tmp.s = &tmp;
        if (tmp.size + 0x800000000000000aull <= 8) sub_140b99a30(GB_GP(const char, 0x140caca7e));
        StdStringRep* r2 = sub_140ad2390(&tmp, GB_GP(const char, 0x140caca93), 9);  // " lives)``"
        MoveStrLocal(&text, r2);
        own_tmp = enabled != 0;
    } else {
        char alloc;
        sub_140075c40(&text, GB_GP(const char, 0x140caca67), &alloc);  // " `4(last life!)``"
        own_tmp = false;
    }
    {
        StrGuard g_text{&text};
        StdStringRep* r3 = sub_140acf670(&text, 0, 0, name->ptr, name->size);
        MoveStrOut(result, r3);
        g_text.s = nullptr;
    }
    StrDisposeInline(&text);
    g_tmp.s = nullptr;
    g_num.s = nullptr;
    if (own_tmp) {
        sub_140acf650(&tmp);
        sub_140acf650(&num);
    }
    return result;
}

// 0x1407926c0: resolves an audio asset name.  With beta_6 set and a
// ".<ext>" suffix, "<prefix_8><base>_beta.<ext>" is tried first; otherwise the
// mp3->ogg name is prefixed with prefix_28 when the existence predicate
// accepts it, else with prefix_8.
StdStringRep* ResolveAssetName(StdStringRep* result, const StdStringRep* name, AssetNameOpts* opts) {
    using Exists = bool (*)(void* fn, const void* str);
    if (opts->beta_6 != 0) {
        std::uint64_t pos = sub_140a3aed0(name, '.', 0xffffffffffffffffull);
        if (pos != 0xffffffffffffffffull && pos + 1 < name->size) {
            {
                std::uint64_t sz = name->size;
                StdStringRep ext;  // rsp+0x40
                ext.ptr = ext.buf;
                sub_140088440(&ext, name->ptr + (pos + 1), name->ptr + sz, 0);
                StrGuard g_ext{&ext};
                StdStringRep base;  // rsp+0xa0
                std::uint64_t m = pos;
                std::uint64_t sz2 = name->size;
                base.ptr = base.buf;
                if (m > sz2) m = sz2;
                sub_140088440(&base, name->ptr, name->ptr + m, 0);
                StrGuard g_base{&base};
                StdStringRep* r = sub_140acf670(&base, 0, 0, opts->prefix_8.ptr, opts->prefix_8.size);
                StdStringRep t;  // rsp+0x80
                MoveStrLocal(&t, r);
                StrGuard g_t{&t};
                StdStringRep* r2 = sub_140ad0ee0(&t, GB_GP(const char, 0x140caca9d));  // "_beta."
                StdStringRep u;  // rsp+0x60
                sub_140ad27c0(&u, r2);
                StrGuard g_u{&u};
                sub_140077ea0(result, &u, &ext);
                g_u.s = nullptr;
                sub_140acf650(&u);
                g_t.s = nullptr;
                sub_140acf650(&t);
                g_base.s = nullptr;
                sub_140acf650(&base);
                g_ext.s = nullptr;
                sub_140acf650(&ext);
            }
            {
                StrGuard g_res{result};
                if (opts->exists.manager == nullptr) sub_140b99cb0();
                bool ok = reinterpret_cast<Exists>(opts->exists.invoker)(&opts->exists, result);
                g_res.s = nullptr;
                if (ok) return result;
            }
            sub_140acf650(result);
        }
    }

    StdStringRep v68;  // rsp+0xa0
    StdStringRep v65;  // rsp+0x80
    {
        sub_1407920f0(&v68, name, opts);
        StrGuard g68{&v68};
        StdStringRep* r = sub_140acf670(&v68, 0, 0, opts->prefix_28.ptr, opts->prefix_28.size);
        MoveStrLocal(&v65, r);
        g68.s = nullptr;
    }
    StrDisposeInline(&v68);
    {
        StrGuard g65{&v65};
        if (opts->exists.manager == nullptr) sub_140b99cb0();
        bool ok = reinterpret_cast<Exists>(opts->exists.invoker)(&opts->exists, &v65);
        sub_1407920f0(&v68, name, opts);
        StrGuard g68{&v68};
        StdStringRep* r;
        if (ok)
            r = sub_140acf670(&v68, 0, 0, opts->prefix_28.ptr, opts->prefix_28.size);
        else
            r = sub_140acf670(&v68, 0, 0, opts->prefix_8.ptr, opts->prefix_8.size);
        MoveStrOut(result, r);
        g68.s = nullptr;
        g65.s = nullptr;
    }
    StrDisposeInline(&v68);
    StrDisposeInline(&v65);
    return result;
}

// ------------------------------------------------------- positioned audio

// 0x140792d50: plays a sound attenuated by the distance between `pos` (two
// packed floats) and the centre of the visible rectangle.  Returns 1 when
// played, 0 when out of range.
std::uint32_t PlayPositionedAudio(std::uint64_t pos, const StdStringRep* name, PositionedAudioCtx* ctx) {
    using RefFn = void** (*)(void* fn);
    using VoidFn = void (*)(void* fn);
    using FloatFn = float (*)(void* fn);
    using MgrFn = bool (*)(void* dst, const void* src, int op);
    using PlayFn = std::int32_t (*)(void* fn, const void* name, std::int32_t* a, std::int32_t* b,
                                    std::int32_t* c, std::int32_t* d);
    using SetVolFn = void (*)(void* fn, std::int32_t* id, float* vol);

    float px;
    float py;
    {
        std::uint32_t lo = static_cast<std::uint32_t>(pos);
        std::uint32_t hi = static_cast<std::uint32_t>(pos >> 32);
        std::memcpy(&px, &lo, 4);
        std::memcpy(&py, &hi, 4);
    }

    if (ctx->game_logic.manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cacaa8));  // GameLogic owner unavailable
    const float* rect = reinterpret_cast<const float*>(*reinterpret_cast<RefFn>(ctx->game_logic.invoker)(ctx));
    float x0 = rect[0];
    float y0 = rect[1];
    float x2 = rect[6] + x0;
    float y2 = rect[7] + y0;
    if (ctx->game_logic.manager == nullptr) sub_140b99cb0();
    const float* q = reinterpret_cast<const float*>(*reinterpret_cast<RefFn>(ctx->game_logic.invoker)(ctx));
    const float half = GB_G(const float, 0x140cad790);
    const float pad = GB_G(const float, 0x140cad794);
    float hw = (x2 - x0) * half;
    float h = y2 - y0;
    float ny = half * h;
    ny = ny + q[1];
    ny = ny - py;
    float nx = q[0] + hw;
    nx = nx - px;
    hw = hw + pad;
    h = h + pad;
    nx = nx / hw;
    ny = ny / h;
    if (ctx->notify.manager != nullptr) reinterpret_cast<VoidFn>(ctx->notify.invoker)(&ctx->notify);
    float d = ny * ny + nx * nx;
    const float one = GB_G(const float, 0x140cad760);
    float v = one - __builtin_sqrtf(d);
    if (v > one) {
        v = one;
    } else if (0.0f > v) {
        return 0;
    }

    if (ctx->app.manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cacae0));  // App owner unavailable
    PositionedAudioApp* app =
        reinterpret_cast<PositionedAudioApp*>(reinterpret_cast<RefFn>(ctx->app.invoker)(&ctx->app));
    if (app->volume.manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cacb10));  // setting unavailable
    v = v * reinterpret_cast<FloatFn>(app->volume.invoker)(&app->volume);
    if (v > one) {
        v = one;
    } else if (0.0f > v) {
        return 0;
    }

    if (ctx->manager.manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cacb40));  // manager unavailable
    PositionedAudioManager* mgr =
        reinterpret_cast<PositionedAudioManager*>(reinterpret_cast<RefFn>(ctx->manager.invoker)(&ctx->manager));

    StdFunctionRep play;  // rsp+0x60
    play.storage[0] = nullptr;
    play.storage[1] = nullptr;
    play.manager = nullptr;
    play.invoker = nullptr;
    FnGuard g_play{&play};
    if (mgr->play.manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cacb70));  // Play unavailable
    reinterpret_cast<MgrFn>(mgr->play.manager)(&play, &mgr->play, 2);
    play.manager = mgr->play.manager;
    play.invoker = mgr->play.invoker;
    if (mgr->play.manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cacb70));

    if (ctx->app.manager == nullptr) sub_140b99cb0();
    PositionedAudioApp* app2 =
        reinterpret_cast<PositionedAudioApp*>(reinterpret_cast<RefFn>(ctx->app.invoker)(&ctx->app));
    StdStringRep path;  // rsp+0x80
    sub_1407926c0(&path, name, app2->opts);
    StrGuard g_path{&path};
    std::int32_t a = 0;
    std::int32_t b = 0;
    std::int32_t c = 0;
    std::int32_t e = 0;
    if (play.manager == nullptr) sub_140b99cb0();
    std::int32_t id = reinterpret_cast<PlayFn>(play.invoker)(&play, &path, &a, &b, &c, &e);
    if (ctx->manager.manager == nullptr) sub_140b99cb0();
    PositionedAudioManager* mgr2 =
        reinterpret_cast<PositionedAudioManager*>(reinterpret_cast<RefFn>(ctx->manager.invoker)(&ctx->manager));
    if (mgr2->set_vol.manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cacba0));  // SetVol unavailable
    std::int32_t id_arg = id;
    float vol_arg = v;
    reinterpret_cast<SetVolFn>(mgr2->set_vol.invoker)(&mgr2->set_vol, &id_arg, &vol_arg);
    g_path.s = nullptr;
    StrDisposeInline(&path);
    g_play.f = nullptr;
    if (play.manager != nullptr) reinterpret_cast<MgrFn>(play.manager)(&play, &play, 3);
    return 1;
}

// ------------------------------------------------------------------ misc

// 0x140793220: advances the 48-bit LCG at *[0x140d04bc0] and stores
// (state >> 17) % 2227 + 323 into the global tile key u16 at *[0x140d055c0].
std::uint32_t TileKeyReroll() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t s = (*state * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *state = s;
    std::uint64_t hi = s >> 17;
    std::uint32_t quot = static_cast<std::uint32_t>((hi * 0x75b63345ull) >> 42);
    std::uint32_t r = static_cast<std::uint32_t>(hi) - quot * 0x8b3u + 0x143u;
    *GB_G(std::uint16_t*, 0x140d055c0) = static_cast<std::uint16_t>(r);
    return r;
}

// 0x140793280: sum of item scalar fields.
std::uint32_t ItemScalarSum(void* item) {
    std::uint32_t s8 = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(GB_FIELD(std::int8_t, item, 0x2c)));
    std::uint32_t f0 = sub_14073eba0(item, 0);
    std::uint32_t g = *GB_G(std::uint32_t*, 0x140d04fc0);
    std::uint32_t f8 = sub_14073eba0(item, 8);
    std::uint32_t f4 = sub_14073eba0(item, 4);
    std::uint32_t w = GB_FIELD(std::uint16_t, item, 0x36);
    std::uint32_t f30 = sub_14073eba0(item, 0x30);
    return f30 + (w + g + f0 + f8) + s8 + f4 * 2;
}

// 0x140793310: bounds-checked element of a vector of 280-byte records
// (begin +0x8, end +0x10); null when out of range.
void* RecordAt280(void* vec, std::int32_t idx) {
    if (idx < 0) return nullptr;
    std::uint64_t begin = GB_FIELD(std::uint64_t, vec, 0x8);
    std::uint64_t end = GB_FIELD(std::uint64_t, vec, 0x10);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    std::uint64_t i = static_cast<std::uint32_t>(idx);
    if (i >= count) return nullptr;
    return reinterpret_cast<void*>(begin + i * 0x118);
}

}  // namespace gt::chat

GB_HOOK(0x140791f90, gt::chat::TileOrFlags)
GB_HOOK(0x140791fb0, gt::chat::TileSetFlag40)
GB_HOOK(0x140791fe0, gt::chat::TileClearFlags)
GB_HOOK(0x140792010, gt::chat::AdventureTileIndexValidate)
GB_HOOK(0x1407920f0, gt::chat::AssetNameMp3ToOgg)
GB_HOOK(0x140792240, gt::chat::NameWithLives)
GB_HOOK(0x1407926c0, gt::chat::ResolveAssetName)
GB_HOOK(0x140792d50, gt::chat::PlayPositionedAudio)
GB_HOOK(0x140793220, gt::chat::TileKeyReroll)
GB_HOOK(0x140793280, gt::chat::ItemScalarSum)
GB_HOOK(0x140793310, gt::chat::RecordAt280)
