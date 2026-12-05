// Batch 335 (gt-0336) pending types and inline helpers.
//
// Stack/closure layouts used by the App / NativeWorldView offline verification
// harness lambdas at 0x140534440..0x1405355a7 (VerifyLuaMotionNative,
// VerifyLuaInputCaptureNative, VerifyLuaFlappy; names from the typeinfo objects
// the std::function managers return) and App's enter-game readiness check.
// Every out-of-line runtime piece binds to the ORIGINAL instance through its
// sub_<va> symbol.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140acf650(void* str);                                          // string::~basic_string
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140abd840(void* exc);                                          // ~runtime_error()
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
}

namespace gt::b335 {

// std::__cxx11::string layout.
struct RawString {
    char* ptr;          // +0x00
    std::uint64_t len;  // +0x08
    union {
        std::uint64_t cap;
        char buf[16];
    };                  // +0x10
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// std::vector<unsigned char> / opaque vector layout.
struct U8Vec {
    std::uint8_t* b;  // +0x00 begin
    std::uint8_t* e;  // +0x08 end
    std::uint8_t* c;  // +0x10 end of storage
};
static_assert(sizeof(U8Vec) == 0x18);

// std::function<...> layout (GCC): _Any_data[16], _M_manager, _M_invoker.
using FnManager = bool (*)(void* dst, const void* src, std::int32_t op);
struct Fn {
    std::uint64_t storage[2];  // +0x00
    FnManager manager;         // +0x10
    void* invoker;             // +0x18
};
static_assert(offsetof(Fn, manager) == 0x10);
static_assert(offsetof(Fn, invoker) == 0x18);
static_assert(sizeof(Fn) == 0x20);

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Calls the original std::string destructor on unwind (cleanup pad).
struct StrDtorGuard {
    RawString* s;
    ~StrDtorGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

}  // namespace gt::b335
