// Batch gt-0340 (index 339): local helper types for the native Lua instance
// verification harness functions at 0x14054bae0 .. 0x14054c570.
#pragma once
#include <cstdint>
#include <cstring>

extern "C" {
void sub_140acf650(void* str);     // basic_string::_M_dispose
void sub_14000ecb0(void* slot);    // signals2 slot destructor
void sub_140078310(void* slot);    // slot tracked-vector dtor
}

namespace gt::b339 {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}
template <class T>
inline const T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(base) + off);
}

// libstdc++ __cxx11::basic_string<char> (32 bytes).
struct RawString {
    char* p;
    std::uint64_t n;
    char buf[16];
};
static_assert(sizeof(RawString) == 0x20, "string layout");

struct Float2 {
    float x;
    float y;
};

// boost::function inline destructor: tagged manager pointer, op 2 = destroy.
inline void DestroyBoostFunction(std::uint8_t* fn) {
    std::uint64_t vt = F<std::uint64_t>(fn, 0x0);
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ull);
        if (m != nullptr) m(fn + 8, fn + 8, 2);
    }
}

// Unwind cleanup of a string local.
struct StrDisposeGuard {
    void* s;
    bool armed;
    ~StrDisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Unwind cleanup around boost::function move into a signals2 slot:
// destroys the temporary function, the slot's function and the slot's
// tracked vector (landing pads of 0x14054bb30).
struct SlotBuildGuard {
    std::uint8_t* tmp_fn;
    std::uint8_t* slot;
    bool armed;
    ~SlotBuildGuard() {
        if (!armed) return;
        DestroyBoostFunction(tmp_fn);
        DestroyBoostFunction(slot + 0x18);
        sub_140078310(slot);
    }
};

// Unwind cleanup of a fully constructed slot.
struct SlotGuard {
    std::uint8_t* slot;
    bool armed;
    ~SlotGuard() {
        if (armed) sub_14000ecb0(slot);
    }
};

}  // namespace gt::b339
