// Batch gt-0014: 0x1400444f0 (262 bytes).
// Wraps one call of 0x14006b830(obj, std::string*) between two calls of
// 0x140072850(obj, 13) on the object stored at *holder.  The std::string is
// built inline from a C string exactly as the original does (strlen, then
// local buffer or basic_string::_M_create, memcpy, terminator) - without the
// null-pointer check of the std::string(const char*) constructor, which the
// original does not have.  On unwind the original destroys the string with
// basic_string::_M_dispose (0x140acf650); the RAII guard does the same.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {
// layout: std::__cxx11::basic_string<char> (GCC 16 ABI)
struct LocalString {
    char* ptr;               // +0x00
    std::uint64_t length;    // +0x08
    union {
        char buf[16];        // +0x10
        std::uint64_t capacity;
    };
};
static_assert(offsetof(LocalString, length) == 0x08);
static_assert(offsetof(LocalString, buf) == 0x10);
static_assert(sizeof(LocalString) == 0x20);
}  // namespace gt::world

extern "C" std::uint64_t sub_140072850(void* obj, std::int32_t mode);
extern "C" std::uint64_t sub_14006b830(void* obj, gt::world::LocalString* text);
// std::__cxx11::basic_string<char>::_M_create(size_type&, size_type)
extern "C" char* sub_140ad2550(gt::world::LocalString* self, std::uint64_t* capacity,
                               std::uint64_t old_capacity);
// std::__cxx11::basic_string<char>::_M_dispose()
extern "C" void sub_140acf650(gt::world::LocalString* self);

namespace gt::world {

namespace {
struct LocalStringGuard {
    LocalString* s;
    bool armed;
    ~LocalStringGuard() {
        if (armed) sub_140acf650(s);
    }
};
}  // namespace

// 0x1400444f0: the final call to 0x140072850 is a tail jump, so its rax is
// this function's return value.
std::uint64_t sub_1400444f0(void** holder, const char* text) {
    sub_140072850(*holder, 13);
    LocalString s;
    s.ptr = s.buf;
    void* obj = *holder;
    std::uint64_t len = std::strlen(text);
    char* dst;
    if (len > 0xF) {
        std::uint64_t cap = len;
        dst = sub_140ad2550(&s, &cap, 0);
        s.ptr = dst;
        s.capacity = cap;
        std::memcpy(dst, text, len);
        len = cap;
        dst = s.ptr;
    } else if (len == 1) {
        s.buf[0] = text[0];
        dst = s.buf;
    } else if (len == 0) {
        dst = s.buf;
    } else {
        std::memcpy(s.buf, text, len);
        dst = s.ptr;
    }
    dst[len] = 0;
    s.length = len;
    {
        LocalStringGuard guard{&s, true};
        sub_14006b830(obj, &s);
        guard.armed = false;
    }
    if (s.ptr != s.buf) {
        ::operator delete(s.ptr, s.capacity + 1);
    }
    return sub_140072850(*holder, 13);
}

}  // namespace gt::world

GB_HOOK(0x1400444f0, gt::world::sub_1400444f0)
