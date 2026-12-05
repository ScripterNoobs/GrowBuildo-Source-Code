// batch_363_types.hpp - shared helpers for batch pr-0364 (index 363), Proton SDK
// (Surface, Console, FileManager, VariantDB, MessageManager helpers).
// Layouts are accessed by observed byte offset (GB_FIELD style); no struct
// owned by another subsystem header is redefined here.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>

namespace b363 {

template <typename T>
inline T& At(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}
template <typename T>
inline const T& At(const void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(base) + off);
}

// vtable pointer read through a ".refptr" slot of the original image:
// mov rax,[rip+refptr]; add rax,0x10
inline void* VtblFromRefptr(std::uint64_t refptr_va) {
    return GB_G(std::uint8_t*, refptr_va) + 0x10;
}

// Libstdc++ std::__cxx11::string layout (GCC ABI): ptr, size, {cap | local buf[16]}
struct RawString {
    char* ptr;
    std::uint64_t size;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20, "string size");

}  // namespace b363

extern "C" {
// BaseApp* GetBaseApp()
std::uint8_t* sub_140008d50();
// operator delete(void*, size_t)
void sub_140af1ff0(void* p, std::uint64_t size);
// operator new(size_t)
void* sub_140af2030(std::uint64_t size);
// operator new[](size_t)
void* sub_140af2000(std::uint64_t size);
// operator delete[](void*)
void sub_140af1fd0(void* p);
// boost sp_counted_base::destroy (default implementation, compared by address)
void sub_1400014a0(void* self);
// LogMsg(const char* fmt, ...)
void sub_140305160(const char* fmt, ...);
}
