// Batch 354 (gt-0355) pending helper types.
#pragma once
#include <cstdint>

extern "C" void sub_140af2410(void* obj);  // __cxa_free_exception

namespace gt::dialogs {
namespace {
// Frees an allocated exception object if its constructor throws
// (original landing pad calls __cxa_free_exception).
struct Exc354Guard {
    void* obj;
    ~Exc354Guard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};
}  // namespace
}  // namespace gt::dialogs
