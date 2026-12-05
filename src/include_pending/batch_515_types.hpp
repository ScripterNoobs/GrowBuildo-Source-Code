// Batch gt-0516 (index 515): small library-ABI layouts used by the converted
// functions at 0x1408b6420..0x1408bb134 (world / tiles / rendering).
// Pending header, merged by the importer.  All names carry the B515 prefix so
// they cannot clash with other pending headers.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world {

// libstdc++ std::__cxx11::basic_string<char> (GCC ABI).
struct B515String {
    char* ptr;                 // +0x00
    std::uint64_t size;        // +0x08
    union {
        std::uint64_t cap;     // +0x10 (heap)
        char buf[16];          // +0x10 (SSO)
    };
};
static_assert(offsetof(B515String, ptr) == 0x0);
static_assert(offsetof(B515String, size) == 0x8);
static_assert(offsetof(B515String, cap) == 0x10);
static_assert(sizeof(B515String) == 0x20);

// std::vector<std::string> (begin, end, end_of_storage).
struct B515StrVec {
    B515String* begin;         // +0x00
    B515String* end;           // +0x08
    B515String* cap;           // +0x10
};
static_assert(offsetof(B515StrVec, begin) == 0x0);
static_assert(offsetof(B515StrVec, end) == 0x8);
static_assert(offsetof(B515StrVec, cap) == 0x10);

// std::vector<std::uint32_t> (begin, end, end_of_storage).
struct B515U32Vec {
    std::uint32_t* begin;      // +0x00
    std::uint32_t* end;        // +0x08
    std::uint32_t* cap;        // +0x10
};
static_assert(offsetof(B515U32Vec, begin) == 0x0);
static_assert(offsetof(B515U32Vec, end) == 0x8);
static_assert(offsetof(B515U32Vec, cap) == 0x10);
static_assert(sizeof(B515U32Vec) == 0x18);

// libstdc++ std::function<...> (GCC ABI): _Any_data, _M_manager, _M_invoker.
struct B515Function {
    void* storage[2];                                  // +0x00 _Any_data
    std::uint64_t (*manager)(void* dst, void* src, int op);  // +0x10
    void* invoker;                                     // +0x18
};
static_assert(offsetof(B515Function, storage) == 0x0);
static_assert(offsetof(B515Function, manager) == 0x10);
static_assert(offsetof(B515Function, invoker) == 0x18);
static_assert(sizeof(B515Function) == 0x20);

// std::pair<_Base_ptr, _Base_ptr> returned through a hidden pointer by
// _Rb_tree::_M_get_insert_unique_pos (0x1407a9fa0).
struct B515PosPair {
    void* first;               // +0x00
    void* second;              // +0x08
};
static_assert(offsetof(B515PosPair, second) == 0x8);
static_assert(sizeof(B515PosPair) == 0x10);

}  // namespace gt::world
