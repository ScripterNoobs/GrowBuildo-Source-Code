// Batch gt-0376 (work/batches.json index 375): one gt-app function at
// 0x1405e19e0 (subsystem "world / tiles / rendering").
// Destructor-like teardown of an object that registers itself in a
// function-local static std::vector<void*> (guard 0x140dedd98, storage
// 0x140dedd80, atexit dtor sub_1405d9190).  Clears the "current" pointer at
// 0x140ded7e8 (global object 0x140dec480 + 0x1368) when it points at self,
// zeroes self+0, erases self from the registry vector and destroys the two
// std::string members at +0x48 and +0x28 (SSO buffers at +0x58 / +0x38).
// Translated from the disassembly; Hex-Rays dropped the memmove arguments
// and invented a double return value (the function tail-jumps to
// operator delete and returns nothing meaningful).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_375_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
int sub_140af2500(void* guard);                           // __cxa_guard_acquire
void sub_140af2630(void* guard);                          // __cxa_guard_release
int sub_140001460(void (*fn)());                          // atexit wrapper
void sub_1405d9190();                                     // registry vector dtor

}

namespace gt::world {

namespace {
struct PtrVec {           // std::vector<void*> layout
    void** begin;
    void** end;
    void** cap;
};
}  // namespace

void sub_1405e19e0(void* self)
{
    // global object 0x140dec480, field +0x1368
    if (GB_G(void*, 0x140ded7e8) == self)
        GB_G(void*, 0x140ded7e8) = nullptr;
    *static_cast<std::uint32_t*>(self) = 0;

    PtrVec& vec = GB_G(PtrVec, 0x140dedd80);
    if (GB_G(std::uint8_t, 0x140dedd98) == 0) {
        if (sub_140af2500(GB_GP(std::uint8_t, 0x140dedd98)) != 0) {
            vec.cap = nullptr;
            vec.begin = nullptr;
            vec.end = nullptr;
            sub_140001460(&sub_1405d9190);
            sub_140af2630(GB_GP(std::uint8_t, 0x140dedd98));
        }
    }

    void** last = vec.end;
    void** it = vec.begin;
    std::int64_t bytes = reinterpret_cast<char*>(last) - reinterpret_cast<char*>(it);
    if (bytes != 0) {
        std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3);
        std::uint64_t i = 0;
        for (;;) {
            if (*it == self) break;
            ++i;
            ++it;
            if (i >= count) goto strings;
        }
        void** next = it + 1;
        void** new_end;
        if (last == next) {
            new_end = next;
        } else {
            std::int64_t rest = reinterpret_cast<char*>(last) - reinterpret_cast<char*>(next);
            if (rest > 8) {
                std::memmove(it, next, static_cast<std::uint64_t>(rest));
                new_end = vec.end;
            } else {
                if (rest == 8) *it = it[1];
                new_end = last;
            }
        }
        vec.end = new_end - 1;
    }

strings:
    char* p48 = GB_FIELD(char*, self, 0x48);
    if (p48 != static_cast<char*>(self) + 0x58)
        sub_140af1ff0(p48, GB_FIELD(std::uint64_t, self, 0x58) + 1);
    char* p28 = GB_FIELD(char*, self, 0x28);
    if (p28 != static_cast<char*>(self) + 0x38)
        sub_140af1ff0(p28, GB_FIELD(std::uint64_t, self, 0x38) + 1);
}

}  // namespace gt::world

GB_HOOK(0x1405e19e0, gt::world::sub_1405e19e0)
