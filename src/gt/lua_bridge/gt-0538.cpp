// Batch gt-0538 (index 537): client Lua scripting, Lua release package
// manifest code at 0x140946970..0x14094d7ee.
//
// Converted here: 0x14094d750, the aggregate file count of a Lua release.
// The release object holds a std::vector of 0x98-byte package records at
// +0x10/+0x18; every package holds a std::vector of 0x90-byte file records at
// +0x60/+0x68 (same strides as the validator 0x140946970 and the binary
// reader 0x140948100, which are not converted in this pass).
//
// The Hex-Rays JUMPOUT is the noreturn tail of the overflow path:
//   e = __cxa_allocate_exception(16);
//   <logic_error-derived ctor 0x140aa9170>(e, "Lua release: file count overflow")
//     (landing pad: __cxa_free_exception(e); _Unwind_Resume)
//   __cxa_throw(e, *(void**)0x140d06a50 /*typeinfo*/, 0x140aa92d0 /*dtor*/)
// The message literal is the original one at 0x140cd7428.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa9170(void* e, const char* what);  // std::logic_error-derived ctor (vtable 0x140d12fd0)
void sub_140aa92d0(void* e);                    // its destructor
}

namespace gt::lua_bridge {
namespace {

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

}  // namespace

// 0x14094d750: sum over packages of (files_end - files_begin) / 0x90 with an
// unsigned carry check ("add rax,rdx; jc").  The difference is shifted
// arithmetically (sar 4) and multiplied by the inverse of 9 (0x8e38e38e38e38e39),
// exactly like the original.
std::uint64_t ReleaseFileCount_14094d750(const void* release) {
    std::uintptr_t it = GB_FIELD(std::uintptr_t, release, 0x10);
    const std::uintptr_t end = GB_FIELD(std::uintptr_t, release, 0x18);
    std::uint64_t total = 0;
    for (; it != end; it += 0x98) {
        // layout: package +0x60 files.begin, +0x68 files.end (std::vector<0x90-byte record>)
        const std::int64_t diff = static_cast<std::int64_t>(GB_FIELD(std::uintptr_t, it, 0x68) -
                                                            GB_FIELD(std::uintptr_t, it, 0x60));
        const std::uint64_t n = static_cast<std::uint64_t>(diff >> 4) * 0x8e38e38e38e38e39ull;
        const std::uint64_t sum = total + n;
        if (sum < total) {
            void* e = sub_140af2120(0x10);
            {
                ExcGuard g{e};
                // "Lua release: file count overflow"
                sub_140aa9170(e, GB_GP(const char, 0x140cd7428));
                g.e = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
        }
        total = sum;
    }
    return total;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14094d750, gt::lua_bridge::ReleaseFileCount_14094d750)
