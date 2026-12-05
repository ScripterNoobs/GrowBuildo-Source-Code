// Batch gt-0288 (index 287): gt-app functions at 0x14041d350..0x140420040.
// Translated from text/chunks/140417e70.asm (asm lines 4734..6796) and the
// ida-full Hex-Rays output.  Mostly std::function invokers of lambdas used by
// the pet-battle HUD / particle code:
//   * battle HUD font lookup (font index = (token - 0x100001f8) / 0x124, with
//     the "is a multiple of 0x124 below 0x36c" check the compiler turned into
//     imul 0xc7e3f1f9 / ror 2 / cmp 0xe07038),
//   * a std::vector of 64-byte text-draw records (std::string at +0x20)
//     appended with an inlined _M_realloc_append,
//   * std::map<uint32_t, T*> lookup (node: left +0x10, right +0x18,
//     key +0x20, value +0x28) and std::_Rb_tree::_M_erase for 48-byte nodes.
// The app object ("app" below) is reached with GB_FIELD at observed offsets
// (+0x1900 SDK surface owner, +0x1940 particle runtime).
//
// Skipped: 0x14041de80 (8.6 KB pet-battle render setup, dozens of inlined
// std::function / std::map moves with EH landing pads) and 0x140420040
// (12.7 KB, 7 KB stack frame, positive-sp) - see work/manifest/batch_287.json.
#include <cstdint>
#include <cstring>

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
void sub_140abd5c0(void* e, const char* what);            // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                              // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
void* sub_1400883a0(void* str, const char* p, std::uint64_t len);  // basic_string::_M_construct

// original code
void* sub_1401d8ec0(void* app);
std::uint64_t sub_14035cbb0(void* owner, void* res);
void* sub_1403838b0(void* runtime, std::uint64_t id);
std::uint32_t sub_1405f2ba0(std::uint32_t* out, void* scale, float factor);
void* sub_1405c79c0(void* font, float* out, std::uint64_t text, std::uint32_t len, float scale);
std::uint64_t sub_1405c20c0(void* p);
void* sub_140008d50();
void* sub_1405d58c0(void* p, void* a, std::uint8_t b);
std::uint64_t sub_1405d4b90(void* p, std::uint8_t b);
void* sub_14062d8d0(std::uint64_t index, void* fonts);
void* sub_1405c8140(float* out, void* font, void* str, float scale);
void* sub_1405c0e40(float* out, const float* size, std::int32_t align);
void* sub_1405cae20(void* font, float x, float y, void* str, float scale, std::int32_t color,
                    void* a7, void* a8);
void* sub_1405cbd50(void* font, float x, float y, void* str, float scale, std::int32_t color,
                    void* a7, void* a8);
void* sub_14041de80(void* a1, void* a2, void* a3, void* a4, std::int32_t a5, float a6);
}

namespace gt::ui {

namespace {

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

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// Frees a freshly allocated vector buffer when element construction throws
// (original landing pad: operator delete(new, bytes); _Unwind_Resume).
struct StorageGuard {
    void* p;
    std::uint64_t bytes;
    ~StorageGuard() {
        if (p != nullptr) sub_140af1ff0(p, bytes);
    }
};

// Battle HUD font token check shared by 0x14041d460 / 0x14041d880.
inline bool FontTokenValid(std::uint32_t token) {
    if (token <= 0x100001f7u) return false;
    std::uint32_t d = token - 0x100001f8u;
    std::uint32_t m = d * 0xc7e3f1f9u;
    m = (m >> 2) | (m << 30);
    return m <= 0xe07038u;
}

using FontResolveFn = void* (*)(std::uint32_t, void*, std::int32_t, void*);

}  // namespace

// 0x14041d350: { surface id, particle runtime entry +8 } for "Particle228".
// Returns the 16-byte result through the hidden pointer.
std::uint64_t* Particle228ImageSurface(std::uint64_t* result, void** app_ref) {
    void* owner = GB_FIELD(void*, *app_ref, 0x1900);
    if (owner == nullptr) {
        // "Particle228 image surface: avatar/SDK surface resources unavailable"
        ThrowRuntimeError(GB_GP(const char, 0x140c4b8e0));
    }
    void* res = sub_1401d8ec0(*app_ref);
    std::uint64_t id = static_cast<std::uint32_t>(sub_14035cbb0(owner, res));
    result[0] = id;
    void* runtime = GB_FIELD(void*, *app_ref, 0x1940);
    if (runtime == nullptr) {
        // "Particle228 image surface: particle runtime unavailable"
        ThrowLogicError(GB_GP(const char, 0x140c4b928));
    }
    result[1] = GB_FIELD(std::uint64_t, sub_1403838b0(runtime, id), 0x8);
    return result;
}

// 0x14041d430: std::function invoker: *out = sub_1405f2ba0(..., scale, *factor).
std::uint32_t Invoke_41d430(void* /*functor*/, std::uint32_t* out, void* scale, const float* factor) {
    std::uint32_t tmp;
    sub_1405f2ba0(&tmp, scale, *factor);
    *out = tmp;
    return tmp;
}

// 0x14041d460: width of a text run in the battle HUD font of a token.
struct TextRef {
    std::uint64_t text;  // +0x00
    std::uint32_t len;   // +0x08
};

float BattleHudTextWidth(void*** functor, const std::uint32_t* token, const TextRef* text,
                         const float* scale) {
    float s = *scale;
    std::uint32_t t = *token;
    char* base = static_cast<char*>(***reinterpret_cast<void****>(functor));
    if (base == nullptr || !FontTokenValid(t)) {
        // "battle HUD font token owner unavailable"
        ThrowLogicError(GB_GP(const char, 0x140c4b7f0));
    }
    std::uint32_t d = t - 0x100001f8u;
    char* fonts = base + 0x2c0;
    std::uint32_t index = d / 0x124u;
    *GB_G(char**, 0x140d04f40) = fonts;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    FontResolveFn fn = *GB_G(FontResolveFn*, 0x140d04f50);
    void* font = nullptr;
    if (fn != nullptr) {
        font = fn(index, fonts, 3, *GB_G(void**, 0x140d04ea0));
    }
    if (font == nullptr) {
        char* f = fonts + static_cast<std::uint64_t>(index) * 0x1a8;
        if (d >= 0x36c) f = fonts;
        font = f;
    }
    float out[6];
    sub_1405c79c0(font, out, text->text, text->len, s);
    return out[2] - out[0];
}

// 0x14041d5a0: std::function invoker forwarding its argument.
std::uint64_t Invoke_41d5a0(void* /*functor*/, void* arg) {
    return sub_1405c20c0(arg);
}

// 0x14041d5b0: resolve a surface for (arg, flag) through the SDK surface owner.
std::uint64_t Invoke_41d5b0(void** functor, void* arg, const std::uint8_t* flag) {
    std::uint8_t f = *flag;
    void* owner = GB_FIELD(void*, *functor, 0x1900);
    if (owner == nullptr) {
        ThrowLogicError(GB_GP(const char, 0x140c4b960));
    }
    void* mgr = sub_140008d50();
    void* res = sub_1405d58c0(static_cast<char*>(mgr) + 0x810, arg, f);
    return sub_14035cbb0(owner, res);
}

// 0x14041d640: map<uint32_t, T*> lookup at owner+0x388, then sub_1405d4b90.
std::uint64_t Invoke_41d640(void** functor, const std::uint32_t* key, const std::uint8_t* flag) {
    char* owner = GB_FIELD(char*, *functor, 0x1900);
    char* node = GB_FIELD(char*, owner, 0x390);
    std::uint8_t f = *flag;
    if (node != nullptr) {
        char* header = owner + 0x388;
        std::uint32_t k = *key;
        char* lb = header;
        do {
            if (GB_FIELD(std::uint32_t, node, 0x20) < k) {
                node = GB_FIELD(char*, node, 0x18);
            } else {
                lb = node;
                node = GB_FIELD(char*, node, 0x10);
            }
        } while (node != nullptr);
        if (header != lb && k >= GB_FIELD(std::uint32_t, lb, 0x20)) {
            node = GB_FIELD(char*, lb, 0x28);
        }
    }
    return sub_1405d4b90(node, f);
}

// 0x14041d6d0: std::_Rb_tree::_M_erase for 48-byte nodes (the original
// unrolls the right-subtree recursion nine levels; call/free order is the
// same as the plain recursion).
void RbTreeErase48(char* x) {
    while (x != nullptr) {
        RbTreeErase48(GB_FIELD(char*, x, 0x18));
        char* y = GB_FIELD(char*, x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x14041d880: draw a battle HUD text record and append it to the owner's
// vector of 64-byte records (begin +0xac0, end +0xac8, cap +0xad0).
// Record layout: +0x00 u32 token, +0x04 f32 x, +0x08 f32 y, +0x0c f32 scale,
// +0x10 i32 align, +0x14 i32 color, +0x18 u8 mode, +0x19 u8 no_align,
// +0x20 std::string text (data +0x20, size +0x28, SSO buffer +0x30).
namespace {
inline void ConstructRecord(char* dst, const char* src) {
    GB_FIELD(std::uint64_t, dst, 0x00) = GB_FIELD(std::uint64_t, src, 0x00);
    GB_FIELD(std::uint16_t, dst, 0x18) = GB_FIELD(std::uint16_t, src, 0x18);
    GB_FIELD(std::uint64_t, dst, 0x08) = GB_FIELD(std::uint64_t, src, 0x08);
    GB_FIELD(std::uint64_t, dst, 0x10) = GB_FIELD(std::uint64_t, src, 0x10);
    GB_FIELD(char*, dst, 0x20) = dst + 0x30;
    sub_1400883a0(dst + 0x20, GB_FIELD(const char*, src, 0x20), GB_FIELD(std::uint64_t, src, 0x28));
}
}  // namespace

void BattleHudDrawText(void** functor, char* rec) {
    std::uint32_t t = GB_FIELD(std::uint32_t, rec, 0x00);
    char* base = static_cast<char*>(**static_cast<void***>(functor[0]));
    if (base == nullptr || !FontTokenValid(t)) {
        // "battle HUD font token owner unavailable"
        ThrowLogicError(GB_GP(const char, 0x140c4b7f0));
    }
    std::uint64_t index = (t - 0x100001f8u) / 0x124u;
    void* font = sub_14062d8d0(index, base + 0x2c0);
    std::uint8_t mode = GB_FIELD(std::uint8_t, rec, 0x18);
    std::int32_t color = GB_FIELD(std::int32_t, rec, 0x14);
    void* str = rec + 0x20;
    float scale = GB_FIELD(float, rec, 0x0c);
    float y = GB_FIELD(float, rec, 0x08);
    float x = GB_FIELD(float, rec, 0x04);
    if (GB_FIELD(std::uint8_t, rec, 0x19) == 0) {
        std::int32_t align = GB_FIELD(std::int32_t, rec, 0x10);
        if (align != 0) {
            float size[2];
            float off[2];
            sub_1405c8140(size, font, str, scale);
            sub_1405c0e40(off, size, align);
            x = x - off[0];
            y = y - off[1];
        }
    }
    if (mode != 0) {
        sub_1405cbd50(font, x, y, str, scale, color, nullptr, nullptr);
    } else {
        sub_1405cae20(font, x, y, str, scale, color, nullptr, nullptr);
    }

    char* owner = static_cast<char*>(functor[1]);
    char* end = GB_FIELD(char*, owner, 0xac8);
    if (end != GB_FIELD(char*, owner, 0xad0)) {
        ConstructRecord(end, rec);
        GB_FIELD(char*, owner, 0xac8) += 0x40;
        return;
    }

    // _M_realloc_append
    char* begin = GB_FIELD(char*, owner, 0xac0);
    std::int64_t off_bytes = end - begin;
    std::int64_t n = off_bytes >> 6;
    if (n == 0x1ffffffffffffffLL) {
        sub_140b99a30(GB_GP(const char, 0x140c4b892));  // "vector::_M_realloc_append"
    }
    std::uint64_t grow = (n != 0) ? static_cast<std::uint64_t>(n) : 1u;
    std::uint64_t len = grow + static_cast<std::uint64_t>(n);
    if (len > 0x1ffffffffffffffULL) len = 0x1ffffffffffffffULL;
    std::uint64_t bytes = len << 6;
    char* mem = static_cast<char*>(sub_140af2030(bytes));
    {
        StorageGuard g{mem, bytes};
        ConstructRecord(mem + off_bytes, rec);
        g.p = nullptr;
    }
    char* dst = mem;
    if (end != begin) {
        for (char* src = begin; src != end; src += 0x40, dst += 0x40) {
            GB_FIELD(std::uint32_t, dst, 0x00) = GB_FIELD(std::uint32_t, src, 0x00);
            GB_FIELD(float, dst, 0x0c) = GB_FIELD(float, src, 0x0c);
            GB_FIELD(std::uint64_t, dst, 0x04) = GB_FIELD(std::uint64_t, src, 0x04);
            GB_FIELD(std::uint64_t, dst, 0x10) = GB_FIELD(std::uint64_t, src, 0x10);
            GB_FIELD(char*, dst, 0x20) = dst + 0x30;
            GB_FIELD(std::uint16_t, dst, 0x18) = GB_FIELD(std::uint16_t, src, 0x18);
            char* p = GB_FIELD(char*, src, 0x20);
            if (p != src + 0x30) {
                GB_FIELD(char*, dst, 0x20) = p;
                GB_FIELD(std::uint64_t, dst, 0x30) = GB_FIELD(std::uint64_t, src, 0x30);
            } else {
                std::uint32_t cnt = static_cast<std::uint32_t>(GB_FIELD(std::uint64_t, src, 0x28) + 1);
                std::memcpy(dst + 0x30, src + 0x30, cnt);
            }
            GB_FIELD(std::uint64_t, dst, 0x28) = GB_FIELD(std::uint64_t, src, 0x28);
        }
    }
    char* new_end = dst + 0x40;
    if (begin != nullptr) {
        sub_140af1ff0(begin, static_cast<std::uint64_t>(GB_FIELD(char*, owner, 0xad0) - begin));
    }
    GB_FIELD(char*, owner, 0xac0) = mem;
    GB_FIELD(char*, owner, 0xac8) = new_end;
    GB_FIELD(char*, owner, 0xad0) = mem + bytes;
}

// 0x140420010: std::function invoker forwarding to 0x14041de80.
void* Invoke_420010(void** functor, void* a2, void* a3, void** a4, const std::int32_t* a5,
                    const float* a6) {
    return sub_14041de80(*functor, a2, a3, *a4, *a5, *a6);
}

}  // namespace gt::ui

GB_HOOK(0x14041d350, gt::ui::Particle228ImageSurface)
GB_HOOK(0x14041d430, gt::ui::Invoke_41d430)
GB_HOOK(0x14041d460, gt::ui::BattleHudTextWidth)
GB_HOOK(0x14041d5a0, gt::ui::Invoke_41d5a0)
GB_HOOK(0x14041d5b0, gt::ui::Invoke_41d5b0)
GB_HOOK(0x14041d640, gt::ui::Invoke_41d640)
GB_HOOK(0x14041d6d0, gt::ui::RbTreeErase48)
GB_HOOK(0x14041d880, gt::ui::BattleHudDrawText)
GB_HOOK(0x140420010, gt::ui::Invoke_420010)
