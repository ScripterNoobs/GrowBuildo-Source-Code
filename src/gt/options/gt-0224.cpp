// Batch gt-0224 (work/batches.json index 223): two libstdc++/Win32 string
// helpers that LTO placed in the options / platform area.
//
// 0x1403096a0: std::__cxx11::basic_string<char>::_M_construct for
//   std::istreambuf_iterator<char> (input-iterator path): fill the 15-byte
//   local buffer, then grow by _M_create(len + 1, len) / memcpy / sized
//   delete for every further character; streambuf vtable +0x48 underflow,
//   +0x50 uflow.  The iterators arrive by hidden reference (MS x64 by-value
//   aggregate).  Follows the libstdc++ template structure (local fill,
//   grow loop, _Guard disposing a heap buffer when underflow/uflow throws).
//   The ud2 paths in the original are GCC's isolated null-streambuf
//   dereferences (UB in the template); here they remain null dereferences.
//   Returns the data pointer in rax like the original.  Written out by hand
//   (raw string layout) because the inlined libstdc++ template pulls in
//   std::__throw_length_error, which the original image does not contain;
//   _M_create stays the original out-of-line instance @0x140ad2550.
//
// 0x140309d40: std::string from a wide string {const wchar_t* p; size_t n}
//   via WideCharToMultiByte(CP_UTF8): size query, std::string tmp(n, '\0')
//   (_M_construct(size_type, char) @0x140acf8d0), conversion; on success the
//   temporary is moved into the result, otherwise the result is empty.
//   Note: the length used for the result is the queried size, not the
//   second call's return value.
#include <cstdint>
#include <cstring>
#include <iterator>
#include <new>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// std::__cxx11::basic_string<char>::_M_construct(size_type n, char c)
// std::__cxx11::basic_string<char>::_M_create(size_type&, size_type)
char* sub_140ad2550(void* self, std::uint64_t* capacity, std::uint64_t old_capacity);
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf8d0(void* self, std::uint64_t n, char c);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int code_page, unsigned long flags,
                                                       const wchar_t* wide, int wide_len, char* multi,
                                                       int multi_len, const char* default_char,
                                                       int* used_default);
}

namespace gt::options {

// Raw view of a GCC __cxx11 std::string (the libstdc++ members are private).
struct RawString {
    char* p;
    std::uint64_t len;
    union {
        char local[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == sizeof(std::string));

// 0x1403096a0 -- libstdc++ basic_string::_M_construct(InIt, InIt, input_iterator_tag)
char* StringConstructFromIstreambuf(RawString* self, const std::istreambuf_iterator<char>* first,
                                    const std::istreambuf_iterator<char>* last) {
    std::istreambuf_iterator<char> beg = *first;
    std::istreambuf_iterator<char> end = *last;
    std::uint64_t len = 0;
    std::uint64_t capacity = 15;
    self->p = self->local;
    while (!beg.equal(end) && len < capacity) {
        self->local[len++] = *beg;
        ++beg;
    }
    struct Guard {
        RawString* s;
        ~Guard() {
            if (s != nullptr && s->p != s->local) sub_140af1ff0(s->p, s->cap + 1);
        }
    } guard{self};
    while (!beg.equal(end)) {
        if (len == capacity) {
            capacity = len + 1;
            char* another = sub_140ad2550(self, &capacity, len);
            if (len == 1)
                *another = *self->p;
            else if (len != 0)
                std::memcpy(another, self->p, len);
            if (self->p != self->local) sub_140af1ff0(self->p, self->cap + 1);
            self->p = another;
            self->cap = capacity;
        }
        self->p[len++] = *beg;
        ++beg;
    }
    guard.s = nullptr;
    self->len = len;
    self->p[len] = '\0';
    return self->p;
}

}  // namespace gt::options

namespace gt::platform {

// 0x140309d40
std::string* WideToUtf8(std::string* result, const std::wstring* wide) {
    std::uint64_t n = wide->size();
    int size;
    if (n == 0 ||
        (size = WideCharToMultiByte(65001u, 0, wide->data(), static_cast<int>(n), nullptr, 0, nullptr,
                                    nullptr)) <= 0) {
        ::new (static_cast<void*>(result)) std::string();
        return result;
    }
    std::string tmp(static_cast<std::size_t>(static_cast<unsigned int>(size)), '\0');
    int written = WideCharToMultiByte(65001u, 0, wide->data(), static_cast<int>(wide->size()), tmp.data(),
                                      size, nullptr, nullptr);
    if (written != 0) {
        ::new (static_cast<void*>(result)) std::string(std::move(tmp));
        return result;
    }
    ::new (static_cast<void*>(result)) std::string();
    return result;
}

}  // namespace gt::platform

GB_HOOK(0x1403096a0, gt::options::StringConstructFromIstreambuf)
GB_HOOK(0x140309d40, gt::platform::WideToUtf8)
