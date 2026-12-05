// Batch gt-0071 (index 70): 0x1401305b0 (786 bytes).
// Records a download/network error code on an object: bumps a counter at
// +0x1558, stores the code at +0x3290, builds a std::string from one of five
// original "`4..." error messages, passes it to 0x14012ad30, then resets
// state (0x1405e3610 on +0xb40, toggles +0x32a5, +0xa28 = 1, copies one of
// two app-settings ints into +0x1538, +0x32a7 = 1).
// The string is always built through basic_string::_M_create (the original
// does so even for literal lengths known at compile time); the terminator is
// written at the capacity returned by _M_create, as in the original.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {
// layout: std::__cxx11::basic_string<char> (GCC 16 ABI)
struct ErrString71 {
    char* ptr;               // +0x00
    std::uint64_t length;    // +0x08
    union {
        char buf[16];        // +0x10
        std::uint64_t capacity;
    };
};
static_assert(offsetof(ErrString71, length) == 0x08);
static_assert(offsetof(ErrString71, buf) == 0x10);
static_assert(sizeof(ErrString71) == 0x20);
}  // namespace gt::world

extern "C" char* sub_140ad2550(gt::world::ErrString71* self, std::uint64_t* capacity,
                               std::uint64_t old_capacity);   // basic_string::_M_create
extern "C" void sub_140acf650(gt::world::ErrString71* self);   // basic_string::_M_dispose
extern "C" void sub_14012ad30(void* self, gt::world::ErrString71* text);
extern "C" void sub_1405e3610(void* obj);
extern "C" void* sub_140008d50();

namespace gt::world {

namespace {
struct ErrStringGuard71 {
    ErrString71* s;
    bool armed;
    ~ErrStringGuard71() {
        if (armed) sub_140acf650(s);
    }
};
}  // namespace

std::uint64_t sub_1401305b0(std::uint8_t* self, std::int32_t code) {
    GB_FIELD(std::int32_t, self, 0x1558) += 1;
    GB_FIELD(std::int32_t, self, 0x3290) = code;

    const char* msg;
    std::uint64_t len;
    if (code == 1) {
        msg = GB_GP(const char, 0x140bdaf40);   // "`4Connection timed out. Try Later?"
        len = std::strlen(msg);
    } else if (code == 2) {
        msg = GB_GP(const char, 0x140bdaf68);   // "`4Can't find website.  Bad url or no internet?"
        len = std::strlen(msg);
    } else if (code == 3) {
        msg = GB_GP(const char, 0x140bdaf98);   // "`4Error writing file.  Out of space?"
        len = 0x24;
    } else if (code == 4) {
        msg = GB_GP(const char, 0x140bdafc0);   // "`4Server gave a 404: File not found. Bad url?"
        len = 0x2d;
    } else {
        msg = GB_GP(const char, 0x140bdaf18);   // "`4Unable to connect to the network.``"
        len = std::strlen(msg);
    }

    ErrString71 s;
    s.ptr = s.buf;
    std::uint64_t cap = len;
    char* dst = sub_140ad2550(&s, &cap, 0);
    s.ptr = dst;
    s.capacity = cap;
    std::memcpy(dst, msg, static_cast<std::uint32_t>(len));
    s.ptr[cap] = 0;
    s.length = cap;
    {
        ErrStringGuard71 guard{&s, true};
        sub_14012ad30(self, &s);
        guard.armed = false;
    }
    if (s.ptr != s.buf) {
        ::operator delete(s.ptr, s.capacity + 1);
    }

    sub_1405e3610(self + 0xb40);
    GB_FIELD(std::uint8_t, self, 0x32a5) ^= 1;
    GB_FIELD(std::int32_t, self, 0xa28) = 1;
    std::int32_t v;
    if (GB_FIELD(std::uint8_t, sub_140008d50(), 0x1e4) != 0) {
        v = GB_FIELD(std::int32_t, sub_140008d50(), 0x1cc);
    } else {
        v = GB_FIELD(std::int32_t, sub_140008d50(), 0x1d4);
    }
    GB_FIELD(std::int32_t, self, 0x1538) = v;
    GB_FIELD(std::uint8_t, self, 0x32a7) = 1;
    return static_cast<std::uint32_t>(v);
}

}  // namespace gt::world

GB_HOOK(0x1401305b0, gt::world::sub_1401305b0)
