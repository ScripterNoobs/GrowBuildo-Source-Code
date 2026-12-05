// Batch gt-0268 (work/batches.json index 267): gt-app functions at
// 0x1403db5a0..0x1403dd426.
//
//  * 0x1403db5a0..0x1403db9e0: libstdc++ std::function _M_manager instances for
//    empty / 8-byte locally stored lambdas (op 0 __get_type_info,
//    1 __get_functor_ptr, 2 __clone_functor).
//  * 0x1403dba30: builds "<name>|<x/32>|<y/32>" and hands it with the category
//    "sound" to 0x1403d4040.
//  * 0x1403dc080: boost::function functor_manager for the lambda in
//    App::VerifyGeigerNetwork() (typeinfo 0x140c41180).
//  * 0x1403dc100: atexit destructor of a static object (base via the
//    pointer slot 0x140d04ae0).
//  * 0x1403dc2f0: calls the function-local static std::function at
//    0x140def1a0 (guard 0x140def180) with a std::string.  0x1403dc400
//    ("teamcolor "), 0x1403dc7b0 ("logmsg ") and 0x1403dca50 ("setup ...")
//    build command strings for it.
//  * 0x1403dc8b0/0x1403dc910/0x1403dca50/0x1403dd250/0x1403dd270: name label
//    surface token helpers (strings "name label surface token is null",
//    "name label sheet not loaded ...", "wrench"/"sheet").
//
// Translated from the objdump listing (out/cache/text.dis); Hex-Rays was used
// only as a hint (it merged unrelated landing pads in 0x1403dca50).
#include <cstddef>
#include <cstdint>
#include <cstring>

// std::__throw_length_error is not mapped to a runtime symbol; bind the
// inline libstdc++ string code to the original instance (0x140b99a30).  Must
// precede the first declaration in <bits/functexcept.h>.
namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
int sub_140af2500(void* guard);                           // __cxa_guard_acquire
void sub_140af2630(void* guard);                          // __cxa_guard_release
void sub_140af2480(void* guard);                          // __cxa_guard_abort
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);            // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                              // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
int sub_140001460(void (*fn)());                          // atexit
bool sub_140a847f0(const void* a, const void* b);         // boost typeinfo equality

// original code
void sub_140001520(void* out_str, int v);                 // std::to_string(int)
void sub_1403d4040(const std::string* category, const std::string* text);
void sub_140305160(const char* fmt, ...);                 // printf-style log to stderr
void sub_140006e40(void* p);
void sub_1400014a0(void* p);
void sub_1403db4e0();                                     // atexit dtor of the static std::function
void sub_1403dc2f0(const std::string* s);
void* sub_1403dc8b0(void* token);
void* sub_1403dc990();
void sub_1403dca50(void* token, int a, int b);
void sub_1405d4300(void* obj);
std::uint64_t sub_1401ce400(void* p);
int sub_1405c3b10();
}

namespace gt::audio {

namespace {

inline std::uint64_t ManageEmpty(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// std::to_string(int) via the original out-of-line instance, held for RAII.
struct ToStr {
    union {
        std::string s;
    };
    explicit ToStr(int v) { sub_140001520(&s, v); }
    ~ToStr() { s.~basic_string(); }
};

// std::__str_concat (operator+(const string&, const char*) etc.).
inline std::string StrConcat(const char* l, std::size_t ln, const char* r, std::size_t rn) {
    std::string str;
    str.reserve(ln + rn);
    str.append(l, ln);
    str.append(r, rn);
    return str;
}

inline void CallSound(const std::string& category, const std::string& text) {
    sub_1403d4040(&category, &text);
}

// throw std::logic_error(msg) through the original runtime.
[[noreturn]] inline void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        struct FreeOnThrow {
            void* e;
            ~FreeOnThrow() {
                if (e) sub_140af2410(e);
            }
        } guard{e};
        sub_140aa5ba0(e, msg);
        guard.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace

// --- std::function managers -------------------------------------------------
std::uint64_t sub_1403db5a0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41030)); }
std::uint64_t sub_1403db5d0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41160)); }
std::uint64_t sub_1403db600(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_G(void*, 0x140d06ac0)); }
std::uint64_t sub_1403db630(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41040)); }
std::uint64_t sub_1403db660(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41050)); }
std::uint64_t sub_1403db690(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41060)); }
std::uint64_t sub_1403db6c0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41150)); }
std::uint64_t sub_1403db6f0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41140)); }
std::uint64_t sub_1403db720(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41070)); }
std::uint64_t sub_1403db750(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41090)); }
std::uint64_t sub_1403db780(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41130)); }
std::uint64_t sub_1403db7b0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c410a0)); }
std::uint64_t sub_1403db7e0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c410b0)); }
std::uint64_t sub_1403db810(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41120)); }
std::uint64_t sub_1403db840(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c410c0)); }
std::uint64_t sub_1403db870(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c410d0)); }
std::uint64_t sub_1403db8a0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c410e0)); }
std::uint64_t sub_1403db8d0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c410f0)); }
std::uint64_t sub_1403db900(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41100)); }
std::uint64_t sub_1403db930(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41110)); }

// 0x1403db960
std::uint32_t sub_1403db960() { return 1; }

// 0x1403db970: *(int*)slot 0x140d099a0
std::int32_t sub_1403db970() { return *GB_G(std::int32_t*, 0x140d099a0); }

std::uint64_t sub_1403db980(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c41080)); }
std::uint64_t sub_1403db9b0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c40ff0)); }

// 0x1403db9e0: manager for an 8-byte locally stored lambda.
std::uint64_t sub_1403db9e0(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c41000);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x1403dba20
void sub_1403dba20() {}

// 0x1403dba30: sound "<name>|<(int)(v1/32)>|<(int)(v2/32)>".
void sub_1403dba30(void* /*self*/, float value_xmm1, float value_xmm2, const std::string* name) {
    ToStr ys(static_cast<int>(value_xmm2 * 0.03125f));
    ToStr xs(static_cast<int>(value_xmm1 * 0.03125f));
    CallSound(std::string("sound"),
              ((StrConcat(name->data(), name->size(), "|", 1) + std::move(xs.s)) + "|") +
                  std::move(ys.s));
}

// 0x1403dc080: boost::function functor_manager (App::VerifyGeigerNetwork lambda).
void sub_1403dc080(void* in_buf, void** out_buf, std::uint32_t op) {
    const void* ti = GB_GP(char, 0x140c41180);
    if (op != 4) {
        if (op <= 1) {
            *out_buf = *static_cast<void**>(in_buf);
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(*out_buf, ti);
            *out_buf = eq ? in_buf : nullptr;
            return;
        }
    }
    *out_buf = const_cast<void*>(ti);
    *reinterpret_cast<std::uint16_t*>(reinterpret_cast<std::uint8_t*>(out_buf) + 8) = 0;
}

namespace {

// boost::detail::sp_counted_base::release() as inlined in the original.
inline void ReleaseCounted(std::uint8_t* base, std::size_t off) {
    sub_140006e40(base + off);
    std::uint8_t* pi = *reinterpret_cast<std::uint8_t**>(base + off + 8);
    if (pi == nullptr) return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(pi + 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    void** vt = *reinterpret_cast<void***>(pi);
    void (*slot3)(void*) = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (slot3 == &sub_1400014a0) {
        reinterpret_cast<void (*)(void*)>(vt[1])(pi);
    } else {
        slot3(pi);
    }
}

inline void DisposeString(std::uint8_t* s) {
    char* p = *reinterpret_cast<char**>(s);
    if (p != reinterpret_cast<char*>(s + 0x10))
        sub_140af1ff0(p, *reinterpret_cast<std::uint64_t*>(s + 0x10) + 1);
}

}  // namespace

// 0x1403dc100: static destructor.
void sub_1403dc100() {
    std::uint8_t* o = GB_G(std::uint8_t*, 0x140d04ae0);
    ReleaseCounted(o, 0x100);
    ReleaseCounted(o, 0xf0);
    ReleaseCounted(o, 0xe0);
    ReleaseCounted(o, 0xd0);
    DisposeString(o + 0xa0);
    {
        std::uint8_t* end = *reinterpret_cast<std::uint8_t**>(o + 0x58);
        std::uint8_t* it = *reinterpret_cast<std::uint8_t**>(o + 0x50);
        if (end != it) {
            do {
                DisposeString(it + 0x20);
                it += 0x40;
            } while (end != it);
            it = *reinterpret_cast<std::uint8_t**>(o + 0x50);
        }
        if (it != nullptr)
            sub_140af1ff0(it, static_cast<std::uint64_t>(*reinterpret_cast<std::uint8_t**>(o + 0x60) - it));
    }
    {
        std::uint8_t* end = *reinterpret_cast<std::uint8_t**>(o + 0x40);
        std::uint8_t* it = *reinterpret_cast<std::uint8_t**>(o + 0x38);
        if (end != it) {
            do {
                DisposeString(it);
                it += 0x20;
            } while (end != it);
            it = *reinterpret_cast<std::uint8_t**>(o + 0x38);
        }
        if (it != nullptr)
            sub_140af1ff0(it, static_cast<std::uint64_t>(*reinterpret_cast<std::uint8_t**>(o + 0x48) - it));
    }
}

namespace {

// Function-local static std::function<void(const std::string&)> at 0x140def1a0.
inline void EnsureCommandFn() {
    if (GB_G(std::uint8_t, 0x140def180) == 0 && sub_140af2500(GB_GP(char, 0x140def180)) != 0) {
        GB_G(std::uint64_t, 0x140def1b0) = 0;
        GB_G(std::uint64_t, 0x140def1a0) = 0;
        GB_G(std::uint64_t, 0x140def1a8) = 0;
        GB_G(std::uint64_t, 0x140def1b8) = 0;
        sub_140001460(&sub_1403db4e0);
        sub_140af2630(GB_GP(char, 0x140def180));
    }
}

}  // namespace

// 0x1403dc2f0
void sub_1403dc2f0_impl(const std::string* s) {
    EnsureCommandFn();
    if (GB_G(std::uint64_t, 0x140def1b0) == 0) return;
    EnsureCommandFn();
    if (GB_G(std::uint64_t, 0x140def1b0) == 0) sub_140b99cb0();
    using Invoker = void (*)(void*, const std::string*);
    GB_G(Invoker, 0x140def1b8)(GB_GP(char, 0x140def1a0), s);
}

// 0x1403dc400: "teamcolor <n>" command, returns the team colour.
std::uint32_t sub_1403dc400(void* /*self*/, const std::uint8_t* team) {
    std::uint32_t t = *team;
    {
        const std::string cmd = "teamcolor " + std::to_string(t);
        sub_1403dc2f0(&cmd);
    }
    std::uint32_t color = 0x808080ffu;
    if (static_cast<std::uint8_t>(t) <= 3) color = GB_G(std::uint32_t*, 0x140d094b0)[t];
    return color;
}

// 0x1403dc7b0: log the message and send "logmsg <msg>".
void sub_1403dc7b0(void* /*self*/, const std::string* msg) {
    sub_140305160(GB_GP(const char, 0x140c404e2), msg->data());
    std::string cmd = StrConcat("logmsg ", 7, msg->data(), msg->size());
    sub_1403dc2f0(&cmd);
}

// 0x1403dc8b0
void* NameLabelCheckToken(void* token) {
    if (token != nullptr) return token;
    ThrowLogicError(GB_GP(const char, 0x140c404f0));
}

// 0x1403dc910: copy the cell size (+0x7c, +0x80) of the token's surface.
void* NameLabelGetCellSize(void* /*any_data*/, void** token, std::uint32_t* out_w, std::uint32_t* out_h) {
    std::uint8_t* p = static_cast<std::uint8_t*>(*token);
    if (p == nullptr) ThrowLogicError(GB_GP(const char, 0x140c404f0));
    *out_w = *reinterpret_cast<std::uint32_t*>(p + 0x7c);
    *out_h = *reinterpret_cast<std::uint32_t*>(p + 0x80);
    return p;
}

namespace {

inline void* WrenchSheet() {
    if (GB_G(std::uint8_t, 0x140def1c8) == 0 && sub_140af2500(GB_GP(char, 0x140def1c8)) != 0) {
        struct AbortGuard {
            bool armed;
            ~AbortGuard() {
                if (armed) sub_140af2480(GB_GP(char, 0x140def1c8));
            }
        } abort_guard{true};
        std::uint8_t* obj = static_cast<std::uint8_t*>(sub_140af2030(0x88));
        {
            struct DeleteGuard {
                void* p;
                ~DeleteGuard() {
                    if (p) sub_140af1ff0(p, 0x88);
                }
            } del_guard{obj};
            sub_1405d4300(obj);
            del_guard.p = nullptr;
        }
        std::uint64_t zero = 0;
        std::memcpy(obj + 0x7c, &zero, 8);
        GB_G(void*, 0x140def1c0) = obj;
        *reinterpret_cast<char**>(obj) = GB_G(char*, 0x140d07e20) + 0x10;
        std::uint64_t ones = 0x100000001ull;
        std::memcpy(obj + 0x74, &ones, 8);
        abort_guard.armed = false;
        sub_140af2630(GB_GP(char, 0x140def1c8));
    }
    return GB_G(void*, 0x140def1c0);
}

}  // namespace

// 0x1403dc990: function-local static "wrench" sheet surface.
void* NameLabelWrenchSheet() { return WrenchSheet(); }

// 0x1403dca50: SetupAnimBySize-style setup of a name label sheet.
void NameLabelSetupSheet(void* token, std::int32_t cell_w, std::int32_t cell_h) {
    std::uint8_t* s = static_cast<std::uint8_t*>(sub_1403dc8b0(token));
    if (*reinterpret_cast<std::int32_t*>(s + 0x18) == 2000000000 &&
        *reinterpret_cast<std::uint64_t*>(s + 0x50) == 0)
        ThrowLogicError(GB_GP(const char, 0x140c40520));
    s = static_cast<std::uint8_t*>(sub_1403dc8b0(token));
    std::int32_t total = *reinterpret_cast<std::int32_t*>(s + 0x24);
    float fs[2] = {static_cast<float>(cell_w), static_cast<float>(cell_h)};
    std::memcpy(s + 0x7c, fs, 8);
    *reinterpret_cast<std::int32_t*>(s + 0x74) = total / cell_w;
    *reinterpret_cast<std::int32_t*>(s + 0x78) = total / cell_h;
    ToStr hs(cell_h);
    ToStr ws(cell_w);
    void* cur = sub_1403dc8b0(token);
    const char* name = (cur == sub_1403dc990()) ? GB_GP(const char, 0x140c40511)
                                                : GB_GP(const char, 0x140c40518);
    std::string cmd = ((((std::string("setup ", 6) + name) + " ") + std::move(ws.s)) + " ") +
                      std::move(hs.s);
    sub_1403dc2f0(&cmd);
}

// 0x1403dd250: std::function invoker forwarding to 0x1403dca50.
void NameLabelSetupSheetInvoker(void* /*any_data*/, void** token, std::int32_t* w, std::int32_t* h) {
    sub_1403dca50(*token, *w, *h);
}

// 0x1403dd270: {wrench sheet, loaded} pair.
void* NameLabelWrenchSheetLoaded(std::uint8_t* out) {
    *reinterpret_cast<std::uint64_t*>(out + 8) = 0;
    *reinterpret_cast<void**>(out) = WrenchSheet();
    std::uint8_t* s = static_cast<std::uint8_t*>(WrenchSheet());
    bool ok = true;
    if (*reinterpret_cast<std::int32_t*>(s + 0x18) == 2000000000)
        ok = *reinterpret_cast<std::uint64_t*>(s + 0x50) != 0;
    out[8] = ok;
    return out;
}

// 0x1403dd3e0
std::uint64_t sub_1403dd3e0() { return sub_1401ce400(GB_G(void*, 0x140d093a0)); }

// 0x1403dd3f0
bool sub_1403dd3f0() {
    if (*GB_G(std::int32_t*, 0x140d099a0) <= 0x3ff) {
        if (*GB_G(std::int32_t*, 0x140d099b0) <= 0x3ff) return false;
    }
    return sub_1405c3b10() <= 0x111;
}

}  // namespace gt::audio

GB_HOOK(0x1403db5a0, gt::audio::sub_1403db5a0)
GB_HOOK(0x1403db5d0, gt::audio::sub_1403db5d0)
GB_HOOK(0x1403db600, gt::audio::sub_1403db600)
GB_HOOK(0x1403db630, gt::audio::sub_1403db630)
GB_HOOK(0x1403db660, gt::audio::sub_1403db660)
GB_HOOK(0x1403db690, gt::audio::sub_1403db690)
GB_HOOK(0x1403db6c0, gt::audio::sub_1403db6c0)
GB_HOOK(0x1403db6f0, gt::audio::sub_1403db6f0)
GB_HOOK(0x1403db720, gt::audio::sub_1403db720)
GB_HOOK(0x1403db750, gt::audio::sub_1403db750)
GB_HOOK(0x1403db780, gt::audio::sub_1403db780)
GB_HOOK(0x1403db7b0, gt::audio::sub_1403db7b0)
GB_HOOK(0x1403db7e0, gt::audio::sub_1403db7e0)
GB_HOOK(0x1403db810, gt::audio::sub_1403db810)
GB_HOOK(0x1403db840, gt::audio::sub_1403db840)
GB_HOOK(0x1403db870, gt::audio::sub_1403db870)
GB_HOOK(0x1403db8a0, gt::audio::sub_1403db8a0)
GB_HOOK(0x1403db8d0, gt::audio::sub_1403db8d0)
GB_HOOK(0x1403db900, gt::audio::sub_1403db900)
GB_HOOK(0x1403db930, gt::audio::sub_1403db930)
GB_HOOK(0x1403db960, gt::audio::sub_1403db960)
GB_HOOK(0x1403db970, gt::audio::sub_1403db970)
GB_HOOK(0x1403db980, gt::audio::sub_1403db980)
GB_HOOK(0x1403db9b0, gt::audio::sub_1403db9b0)
GB_HOOK(0x1403db9e0, gt::audio::sub_1403db9e0)
// 0x1403dba20 not hooked: 1-byte entry (ret) directly followed by the next function.
GB_HOOK(0x1403dba30, gt::audio::sub_1403dba30)
GB_HOOK(0x1403dc080, gt::audio::sub_1403dc080)
GB_HOOK(0x1403dc100, gt::audio::sub_1403dc100)
GB_HOOK(0x1403dc2f0, gt::audio::sub_1403dc2f0_impl)
GB_HOOK(0x1403dc400, gt::audio::sub_1403dc400)
GB_HOOK(0x1403dc7b0, gt::audio::sub_1403dc7b0)
GB_HOOK(0x1403dc8b0, gt::audio::NameLabelCheckToken)
GB_HOOK(0x1403dc910, gt::audio::NameLabelGetCellSize)
GB_HOOK(0x1403dc990, gt::audio::NameLabelWrenchSheet)
GB_HOOK(0x1403dca50, gt::audio::NameLabelSetupSheet)
GB_HOOK(0x1403dd250, gt::audio::NameLabelSetupSheetInvoker)
GB_HOOK(0x1403dd270, gt::audio::NameLabelWrenchSheetLoaded)
GB_HOOK(0x1403dd3e0, gt::audio::sub_1403dd3e0)
GB_HOOK(0x1403dd3f0, gt::audio::sub_1403dd3f0)
