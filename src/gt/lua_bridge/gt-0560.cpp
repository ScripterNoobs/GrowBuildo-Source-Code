// gt-0560 (batch 559) — client Lua scripting: std::invalid_argument throw helpers.
//
// The Lua bridge reports errors by throwing std::invalid_argument whose
// message is "<prefix>: <detail>". Each builder takes a std::string_view
// (libstdc++ layout {len, ptr}) by hidden reference:
//   std::string msg(sv.ptr, sv.len);            // 0x140158c50 (.isra)
//   msg.insert(0, "<prefix>");                  // 0x140ad1580
//   std::string moved(std::move(msg-ref));      // 0x140ad27c0
//   throw std::invalid_argument(moved);         // 0x140ac60b0 / __cxa_throw
// Landing pads (reproduced with RAII guards, same order): moved string, then
// msg, then __cxa_free_exception, then _Unwind_Resume.
// The 36-byte stubs build a constant string_view and call the builder.
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_559_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* e);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));   // __cxa_throw
void sub_140158c50(void* str, const char* s, std::uint64_t n);             // std::string(const char*, size_t)
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);          // std::string::insert(size_t, const char*)
void sub_140ad27c0(void* dst, void* src);                                  // std::string(std::string&&)
void sub_140acf650(void* str);                                             // std::string::_M_dispose
void sub_140ac60b0(void* e, const void* what);                             // std::invalid_argument(const std::string&)
void sub_140ac6080(void* e, const char* what);                             // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                               // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b97760(const gt::lua_bridge::StrView* sv);        // builder outside this batch
[[noreturn]] void sub_140b97868(const gt::lua_bridge::StrView* sv);
[[noreturn]] void sub_140b97920(const gt::lua_bridge::StrView* sv);
[[noreturn]] void sub_140b979f8(const gt::lua_bridge::StrView* sv);
[[noreturn]] void sub_140b97ad4(const gt::lua_bridge::StrView* sv);
}

namespace gt::lua_bridge {

namespace {

// libstdc++ __cxx11::basic_string storage (32 bytes), manipulated only
// through the original out-of-line members.
struct alignas(8) RawString {
    std::uint8_t bytes[0x20];
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj) sub_140af2410(obj);
    }
};

struct StringGuard {
    RawString* s;
    ~StringGuard() { sub_140acf650(s); }
};

// Common body of 0x140b97868 / 0x140b97920 / 0x140b979f8 / 0x140b97ad4
// (identical code, only the prefix literal differs).
[[noreturn]] inline void ThrowPrefixed(const StrView* sv, const char* prefix) {
    const std::uint64_t len = sv->len;
    const char* ptr = sv->ptr;
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard eg{exc};
        RawString msg;  // [rsp+0x40]
        sub_140158c50(&msg, ptr, len);
        StringGuard g_msg{&msg};
        void* ins = sub_140ad1580(&msg, 0, prefix);
        RawString moved;  // [rsp+0x20]
        sub_140ad27c0(&moved, ins);
        StringGuard g_moved{&moved};
        sub_140ac60b0(exc, &moved);
        eg.obj = nullptr;
        // scope end: dispose moved, then msg (original order)
    }
    // typeinfo for std::invalid_argument, loaded through the pointer at 0x140d06aa0
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

}  // namespace

// 0x140b97868: "Lua package: " + detail
[[noreturn]] void ThrowLuaPackageError(const StrView* sv) {
    ThrowPrefixed(sv, GB_GP(const char, 0x140cd7a67));  // "Lua package: "
}

// 0x140b97920: "Lua transaction: " + detail
[[noreturn]] void ThrowLuaTransactionError(const StrView* sv) {
    ThrowPrefixed(sv, GB_GP(const char, 0x140cd8505));  // "Lua transaction: "
}

// 0x140b979f8: "Lua transaction decoder: " + detail
[[noreturn]] void ThrowLuaTransactionDecoderError(const StrView* sv) {
    ThrowPrefixed(sv, GB_GP(const char, 0x140cd862b));  // "Lua transaction decoder: "
}

// 0x140b97ad4: "Lua value: " + detail
[[noreturn]] void ThrowLuaValueError(const StrView* sv) {
    ThrowPrefixed(sv, GB_GP(const char, 0x140cd894d));  // "Lua value: "
}

// 0x140b97844: builder 0x140b97760 with "oversized string"
[[noreturn]] void ThrowOversizedString() {
    StrView sv{16, GB_GP(const char, 0x140cd770b)};
    sub_140b97760(&sv);
}

// 0x140b979d4: transaction error "aggregate byte limit exceeded"
[[noreturn]] void ThrowAggregateByteLimitExceeded() {
    StrView sv{29, GB_GP(const char, 0x140cd860d)};
    sub_140b97920(&sv);
}

// 0x140b97ab0: transaction decoder error "actual integer required"
[[noreturn]] void ThrowActualIntegerRequired() {
    StrView sv{23, GB_GP(const char, 0x140cd8920)};
    sub_140b979f8(&sv);
}

// 0x140b97b88: value error "individual string limit exceeded"
[[noreturn]] void ThrowIndividualStringLimitExceeded() {
    StrView sv{32, GB_GP(const char, 0x140cd8960)};
    sub_140b97ad4(&sv);
}

// 0x140b97bac: value error "depth limit exceeded"
[[noreturn]] void ThrowDepthLimitExceeded() {
    StrView sv{20, GB_GP(const char, 0x140cd8981)};
    sub_140b97ad4(&sv);
}

// 0x140b97bd0: transaction decoder error "invalid stack index"
[[noreturn]] void ThrowInvalidStackIndex() {
    StrView sv{19, GB_GP(const char, 0x140cd89b4)};
    sub_140b979f8(&sv);
}

// 0x140b97bf4: transaction decoder error "actual string required"
[[noreturn]] void ThrowActualStringRequired() {
    StrView sv{22, GB_GP(const char, 0x140cd89c8)};
    sub_140b979f8(&sv);
}

// 0x140b97c18: transaction decoder error "plain table required"
[[noreturn]] void ThrowPlainTableRequired() {
    StrView sv{20, GB_GP(const char, 0x140cd89df)};
    sub_140b979f8(&sv);
}

// 0x140b97c3c: throw std::invalid_argument(what)
[[noreturn]] void ThrowInvalidArgument(const char* what) {
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard eg{exc};
        sub_140ac6080(exc, what);
        eg.obj = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140b97844, gt::lua_bridge::ThrowOversizedString)
GB_HOOK(0x140b97868, gt::lua_bridge::ThrowLuaPackageError)
GB_HOOK(0x140b97920, gt::lua_bridge::ThrowLuaTransactionError)
GB_HOOK(0x140b979d4, gt::lua_bridge::ThrowAggregateByteLimitExceeded)
GB_HOOK(0x140b979f8, gt::lua_bridge::ThrowLuaTransactionDecoderError)
GB_HOOK(0x140b97ab0, gt::lua_bridge::ThrowActualIntegerRequired)
GB_HOOK(0x140b97ad4, gt::lua_bridge::ThrowLuaValueError)
GB_HOOK(0x140b97b88, gt::lua_bridge::ThrowIndividualStringLimitExceeded)
GB_HOOK(0x140b97bac, gt::lua_bridge::ThrowDepthLimitExceeded)
GB_HOOK(0x140b97bd0, gt::lua_bridge::ThrowInvalidStackIndex)
GB_HOOK(0x140b97bf4, gt::lua_bridge::ThrowActualStringRequired)
GB_HOOK(0x140b97c18, gt::lua_bridge::ThrowPlainTableRequired)
GB_HOOK(0x140b97c3c, gt::lua_bridge::ThrowInvalidArgument)
