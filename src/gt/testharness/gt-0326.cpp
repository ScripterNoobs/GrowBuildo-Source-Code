// Batch gt-0326 (index 325): one gt-app function, 0x1404f6ea0..0x1404f78b5.
//
// Native test harness case body for the "LuaImagePixelFixture" GUI fixture:
// registers a native texture ("add_native_pixel_<n>"), mounts an image row in
// a fresh 0xf8-byte GUI object, simulates two input events through the
// harness input object (closure+0x8, vtable slot 0x20), hands the row to the
// caller's std::function, checks rendered pixels (sub_1404f27e0), unregisters
// "test.native_texture" and checks that the row is dropped.  Called directly
// (std ABI) from the test driver 0x140513xxx..0x1405150bc with
// rcx = closure {fixture*, input*}, rdx = texture source, r8 = std::function*.
//
// Translated from the ida-full Hex-Rays output and cross-checked against
// out/cache/text.dis (Hex-Rays reported 31 warnings; it mis-typed the return
// value as double - the function returns nothing meaningful).  All std::string
// handling is done on the raw object layout with the ORIGINAL out-of-line
// members, exactly as the binary does.  Landing pads are reproduced with
// guard objects in the same destruction order as the original pads
// (0x1404f7765 / 0x1404f7787 / 0x1404f7794 chains).

#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_325_types.hpp"

using gt::testharness::b325::DialogArgs;
using gt::testharness::b325::DialogArgsCopy;
using gt::testharness::b325::EaResult;
using gt::testharness::b325::RawSp;
using gt::testharness::b325::RawStr;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                       // operator new
void sub_140af1ff0(void* p, std::uint64_t size);               // operator delete(void*, size_t)
void sub_1400057b0(void* ctrl);                                // _Sp_counted_base::_M_release
void sub_140acf650(RawStr* s);                                 // std::string::_M_dispose
RawStr* sub_140acf670(RawStr* s, std::uint64_t pos, std::uint64_t n1, const char* src,
                      std::uint64_t n2);                       // std::string::_M_replace
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140ad2260(RawStr* s, std::uint64_t n);                // std::string::reserve
RawStr* sub_140ad2390(RawStr* s, const char* src, std::uint64_t n);  // std::string::_M_append
[[noreturn]] void sub_140b99a30(const char* what);             // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                             // std::__throw_bad_function_call
void* sub_140af2120(std::uint64_t size);                       // __cxa_allocate_exception
void sub_140af2410(void* e);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                 // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                   // std::logic_error::~logic_error

// original code
void sub_140077b60(RawStr* s, std::uint32_t len, std::uint64_t value);  // to_string body
std::uint64_t sub_1404f3440(void* fixture, RawStr* name, void* source);
void sub_1404ea290(EaResult* out, RawSp* sp, RawStr* text);
void sub_140290fc0(EaResult* r);                               // ~EaResult
void sub_1405ea620(void* gui, RawStr* name);                   // GUI object ctor
void sub_1405f0550(void* gui);                                 // GUI object dtor body
void sub_14007d7e0(void** holder);                             // ~unique_ptr<GUI>
void sub_1404f37d0(DialogArgsCopy* out, DialogArgs* in);
void sub_14029b150(void* args);                                // ~DialogArgs
void* sub_140588c40(void* gui, RawSp* sp, EaResult* r, void* size2f, float width,
                    DialogArgsCopy* args);
void* sub_1404ea6d0(void* row);
std::uint8_t sub_1404ea790(void* row);
void sub_1404e9520(std::uint8_t ok, const char* what);         // harness check
void sub_1404af100();
void sub_1404a7190(void* gui);
void sub_1404f27e0(float x, float y, std::int32_t r, std::int32_t g, std::int32_t b);
void sub_1406b7a70(void* registry, RawStr* name, std::uint64_t handle);
}

namespace gt::testharness {
namespace {

inline void StrInitLocal(RawStr* s) {
    s->p = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// Inlined ~std::string.
inline void StrFree(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inlined shared_ptr copy add-ref (GCC 16: trap on use-count overflow).
inline void SpAddRef(void* ctrl) {
    if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1,
                           __ATOMIC_ACQ_REL) == 0x7fffffff)
        __builtin_trap();
}

// Literal construction through _M_create (length > 15).
inline void StrFromLiteral(RawStr* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::uint64_t cap = n;
    char* p = sub_140ad2550(s, &cap, 0);
    s->p = p;
    s->cap = cap;
    std::memcpy(p, lit, n);
    std::uint64_t len = n;
    s->p[len] = 0;
    s->len = len;
}

struct StrGuard {  // landing pad: std::string::_M_dispose
    RawStr* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct SpGuard {  // landing pad: release a temporary shared_ptr copy
    void* ctrl;
    bool armed = true;
    ~SpGuard() {
        if (armed && ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

struct EaGuard {  // landing pad: sub_140290fc0
    EaResult* r;
    bool armed = true;
    ~EaGuard() {
        if (armed) sub_140290fc0(r);
    }
};

struct RawGuiGuard {  // landing pad of the new-expression: operator delete(gui, 0xf8)
    void* gui;
    bool armed = true;
    ~RawGuiGuard() {
        if (armed) sub_140af1ff0(gui, 0xf8);
    }
};

struct GuiHolder {  // landing pad: ~unique_ptr<GUI> (sub_14007d7e0)
    void* gui;
    bool armed = true;
    ~GuiHolder() {
        if (armed) {
            void* slot = gui;
            sub_14007d7e0(&slot);
        }
    }
};

struct ArgsGuard {  // landing pad: sub_14029b150
    void* args;
    bool armed = true;
    ~ArgsGuard() {
        if (armed) sub_14029b150(args);
    }
};

[[noreturn]] void ThrowLengthError() { sub_140b99a30(GB_GP(const char, 0x140c6e2f7)); }

[[noreturn]] void ThrowNotReentrant() {
    void* e = sub_140af2120(16);
    {
        struct FreeGuard {
            void* e;
            bool armed = true;
            ~FreeGuard() {
                if (armed) sub_140af2410(e);
            }
        } fg{e};
        sub_140aa5ba0(e, GB_GP(const char, 0x140c6e98d));  // "dialog model is not reentrant"
        fg.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace

// std::function layout passed in r8: _M_manager at +0x10, _M_invoker at +0x18.
struct RowCallback {
    std::uint8_t functor[0x10];
    void* manager;
    void (*invoker)(RowCallback* self, void** arg);
};
static_assert(offsetof(RowCallback, manager) == 0x10);
static_assert(offsetof(RowCallback, invoker) == 0x18);

// 0x1404f6ea0
void sub_1404f6ea0(void** closure, void* source, RowCallback* on_row) {
    char* fixture = static_cast<char*>(closure[0]);

    // name = "add_native_pixel_" + std::to_string(++counter)
    std::uint64_t value = GB_FIELD(std::uint64_t, fixture, 0x570) + 1;
    GB_FIELD(std::uint64_t, fixture, 0x570) = value;
    std::uint32_t digits;
    if (value <= 9) {
        digits = 1;
    } else {
        std::uint64_t v = value;
        digits = 1;
        for (;;) {
            if (v <= 0x63) {
                digits += 1;
                break;
            }
            if (v <= 0x3e7) {
                digits += 2;
                break;
            }
            if (v <= 0x270f) {
                digits += 3;
                break;
            }
            digits += 4;
            if (v <= 0x1869f) break;
            v /= 0x2710u;
        }
    }

    RawStr tmp;
    StrInitLocal(&tmp);
    sub_140077b60(&tmp, digits, value);
    RawStr* ins = sub_140acf670(&tmp, 0, 0, GB_GP(const char, 0x140c6e97b), 17);
    RawStr name;  // frame +0x90
    name.p = name.buf;
    if (ins->p == ins->buf) {
        std::memcpy(name.buf, ins->buf, static_cast<std::uint32_t>(ins->len + 1));
    } else {
        name.p = ins->p;
        name.cap = ins->cap;
    }
    name.len = ins->len;
    ins->p = ins->buf;
    ins->buf[0] = 0;
    ins->len = 0;
    StrFree(&tmp);
    StrGuard name_guard{&name};

    std::uint64_t handle = sub_1404f3440(closure[0], &name, source);

    // text = name + "|\n"
    EaResult row_text;  // frame +0xd0
    {
        RawStr text;  // frame +0xb0
        StrInitLocal(&text);
        StrGuard text_guard{&text};
        std::uint64_t nlen = name.len;
        const char* nptr = name.p;
        sub_140ad2260(&text, nlen + 2);
        if (0x7ffffffffffffffeull - text.len < nlen) ThrowLengthError();
        sub_140ad2390(&text, nptr, nlen);
        if (text.len + 0x8000000000000003ull <= 1) ThrowLengthError();
        sub_140ad2390(&text, GB_GP(const char, 0x140c6e484), 2);

        RawSp sp;  // frame +0x70
        char* fx = static_cast<char*>(closure[0]);
        void* ctrl = GB_FIELD(void*, fx, 0x28);
        sp.ptr = GB_FIELD(void*, fx, 0x20);
        if (ctrl != nullptr) SpAddRef(ctrl);
        sp.ctrl = ctrl;
        {
            SpGuard sp_guard{ctrl};
            sub_1404ea290(&row_text, &sp, &text);
            sp_guard.armed = false;
        }
        if (ctrl != nullptr) sub_1400057b0(ctrl);
        text_guard.armed = false;
        StrFree(&text);
    }
    EaGuard row_text_guard{&row_text};

    // auto gui = std::make_unique<GUI>(std::string("LuaImagePixelFixture"));
    void* gui = sub_140af2030(0xf8);
    {
        RawGuiGuard raw{gui};
        RawStr fname;
        StrFromLiteral(&fname, "LuaImagePixelFixture", 20);
        {
            StrGuard fname_guard{&fname};
            sub_1405ea620(gui, &fname);
            fname_guard.armed = false;
        }
        StrFree(&fname);
        raw.armed = false;
    }
    GuiHolder gui_holder{gui};

    DialogArgs args;  // frame +0x130
    args.q_10 = 0;
    std::memset(args.q_20, 0, sizeof(args.q_20));
    char* fx = static_cast<char*>(closure[0]);
    args.sp_ctrl = nullptr;
    args.q_18 = ~0ull;
    args.q_a0 = ~0ull;
    void* p0 = GB_FIELD(void*, fx, 0x0);
    void* c0 = GB_FIELD(void*, fx, 0x8);
    args.sp_ptr = p0;
    ArgsGuard args_guard{&args};
    if (c0 != nullptr) {
        SpAddRef(c0);
        if (args.sp_ctrl != nullptr) sub_1400057b0(args.sp_ctrl);
        args.sp_ctrl = c0;
        fx = static_cast<char*>(closure[0]);
    }
    char* model = *GB_FIELD(char**, fx, 0x20);
    if (GB_FIELD(std::uint8_t, model, 0x140) != 0) ThrowNotReentrant();
    args.q_18 = GB_FIELD(std::uint64_t, model, 0x130);

    DialogArgsCopy args2;  // frame +0x1e0
    sub_1404f37d0(&args2, &args);
    std::uint64_t size2f = 0x41a0000041a00000ull;  // {20.0f, 20.0f}
    void* row;
    {
        ArgsGuard args2_guard{&args2};
        RawSp sp;  // frame +0x80
        char* fx2 = static_cast<char*>(closure[0]);
        sp.ptr = GB_FIELD(void*, fx2, 0x20);
        void* ctrl = GB_FIELD(void*, fx2, 0x28);
        if (ctrl != nullptr) SpAddRef(ctrl);
        sp.ctrl = ctrl;
        {
            SpGuard sp_guard{ctrl};
            row = sub_140588c40(gui, &sp, &row_text, &size2f, 120.0f, &args2);
            sp_guard.armed = false;
        }
        if (ctrl != nullptr) sub_1400057b0(ctrl);
        args2_guard.armed = false;
        sub_14029b150(&args2);
    }

    std::uint8_t ok = 0;
    if (row != nullptr) ok = sub_1404ea6d0(row) != nullptr;
    sub_1404e9520(ok, GB_GP(const char, 0x140c6e9b0));  // "real image render component is mounted"
    sub_1404e9520(static_cast<std::uint8_t>(sub_1404ea790(row) ^ 1),
                  GB_GP(const char, 0x140c6e9d8));  // "static image row and descendants have no input interception"
    sub_1404af100();

    void* slot;  // frame +0x1e0
    {
        void* input = closure[1];
        alignas(16) float rect[4] = {180.0f, 20.0f, 220.0f, 60.0f};
        alignas(16) float scale[4] = {0.0f, 0.0f, 2.0f, 2.0f};
        slot = nullptr;
        GB_VCALL(void(void*, float*, float*, std::uint32_t, std::int32_t, void**), input, 0x20)(
            input, rect, scale, 0xffffffffu, 0, &slot);
    }
    sub_1404a7190(gui);
    {
        void* input = closure[1];
        alignas(16) float rect[4] = {180.0f, 80.0f, 220.0f, 120.0f};
        alignas(16) float scale[4] = {0.0f, 0.0f, 2.0f, 2.0f};
        slot = nullptr;
        GB_VCALL(void(void*, float*, float*, std::uint32_t, std::int32_t, void**), input, 0x20)(
            input, rect, scale, 0xffffffffu, 0, &slot);
    }

    slot = row;
    if (on_row->manager == nullptr) sub_140b99cb0();
    on_row->invoker(on_row, &slot);

    sub_1404f27e0(200.0f, 40.0f, 21, 43, 65);
    sub_1404f27e0(200.0f, 100.0f, 21, 43, 65);

    char* comp = GB_FIELD(char*, sub_1404ea6d0(row), 0x1f0);
    std::uint8_t healthy = GB_FIELD(std::uint8_t, comp, 0x218);
    if (healthy != 0) {
        healthy = 0;
    } else {
        bool skip = false;
        if (GB_FIELD(std::uint8_t, comp, 0x219) != 0) {
            char** p = GB_FIELD(char**, comp, 0x158);
            if (p != nullptr && GB_FIELD(std::uint8_t, *p, 0x38) != 0) skip = true;  // healthy stays 0
        }
        if (!skip) healthy = GB_FIELD(std::uint64_t, sub_1404ea6d0(row), 0x228) == 1;
    }
    sub_1404e9520(healthy, GB_GP(const char, 0x140c6ea18));  // "native image draw stays healthy and visits once"

    {
        void* registry = GB_FIELD(void*, closure[0], 0x20);
        RawStr tex;
        StrFromLiteral(&tex, "test.native_texture", 19);
        {
            StrGuard tex_guard{&tex};
            sub_1406b7a70(registry, &tex, handle);
            tex_guard.armed = false;
        }
        StrFree(&tex);
    }
    sub_1404af100();
    sub_1404a7190(gui);
    sub_1404f27e0(50.0f, 40.0f, 0, 0, 0);
    sub_1404e9520(GB_FIELD(std::uint64_t, sub_1404ea6d0(row), 0x220) == 0,
                  GB_GP(const char, 0x140c6ea48));  // "unregister suppresses old parsed/native image row immediately"

    // Normal-path teardown (inlined destructors in the original).
    args_guard.armed = false;
    sub_14029b150(&args);
    gui_holder.armed = false;
    sub_1405f0550(gui);
    sub_140af1ff0(gui, 0xf8);
    row_text_guard.armed = false;
    if (row_text.w_begin != nullptr)
        sub_140af1ff0(row_text.w_begin, static_cast<std::uint64_t>(row_text.w_cap - row_text.w_begin));
    for (RawStr* it = row_text.v_begin; it != row_text.v_end; ++it) StrFree(it);
    if (row_text.v_begin != nullptr)
        sub_140af1ff0(row_text.v_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(row_text.v_cap) -
                                                                    reinterpret_cast<char*>(row_text.v_begin)));
    StrFree(&row_text.name);
    name_guard.armed = false;
    StrFree(&name);
}

}  // namespace gt::testharness

GB_HOOK(0x1404f6ea0, gt::testharness::sub_1404f6ea0)
