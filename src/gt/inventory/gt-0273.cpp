// Batch gt-0273 (index 272): three small gt-app functions from chunk 1403dd500.
#include <cstdint>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" std::int64_t sub_1407db610(std::int32_t mode, void* a, void* b, void* c);
extern "C" float sub_14075f560(void* functions, float a, float b);
extern "C" void sub_140001e00(void* functions);
// CRT import (api-ms-win-crt-filesystem): stat with 32-bit time, 64-bit size.
extern "C" int _stat64i32(const char* path, void* st);

namespace gt::inventory {

// 0x1403e9270 (71 bytes): selects mode 0/1/2 from *kind and tail-calls
// sub_1407db610(mode, a4, a5, *owner + 0x1f0). The second argument is unused.
std::int64_t sub_1403e9270(void** owner, void* /*unused*/, const std::int32_t* kind,
                           void* a4, void* a5) {
    void* ctx = static_cast<char*>(*owner) + 0x1f0;
    std::int32_t k = *kind;
    if (k == 0) return sub_1407db610(0, a4, a5, ctx);
    if (k == 1) return sub_1407db610(1, a4, a5, ctx);
    return sub_1407db610(2, a4, a5, ctx);
}

// 0x1403e92c0 (49 bytes): returns true when _stat64i32(path.c_str()) succeeds.
// The 0x30-byte stat buffer is zeroed before the call, as in the original.
bool sub_1403e92c0(void* /*unused*/, const std::string* path) {
    alignas(16) std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(*reinterpret_cast<const char* const*>(path), st) == 0;
}

// Three std::function-like slots (32 bytes each: 16 bytes storage, manager
// at +0x10, invoker at +0x18) laid out on the stack and passed to sub_14075f560.
struct FunctionSlot {
    std::uint8_t storage[16];
    void (*manager)(void*, void*, int);
    void* invoker;
};
struct FunctionSlots3 {
    FunctionSlot slot[3];
};

namespace {
// On an exception out of sub_14075f560 the original's landing pad calls
// sub_140001e00(&slots) and resumes unwinding; this guard reproduces that.
struct SlotsUnwindGuard {
    FunctionSlots3* slots;
    bool active;
    ~SlotsUnwindGuard() {
        if (active) sub_140001e00(slots);
    }
};
}  // namespace

// 0x1403e9300 (211 bytes): calls sub_14075f560(&empty slots, *a, *b), then
// destroys slots 2, 1, 0 (manager(op=3)) and returns the float result.
float sub_1403e9300(void* /*unused*/, const float* a, const float* b) {
    alignas(16) FunctionSlots3 slots = {};
    float bv = *b;
    float av = *a;
    SlotsUnwindGuard guard{&slots, true};
    float r = sub_14075f560(&slots, av, bv);
    guard.active = false;
    if (slots.slot[2].manager != nullptr) slots.slot[2].manager(&slots.slot[2], &slots.slot[2], 3);
    if (slots.slot[1].manager != nullptr) slots.slot[1].manager(&slots.slot[1], &slots.slot[1], 3);
    if (slots.slot[0].manager != nullptr) slots.slot[0].manager(&slots.slot[0], &slots.slot[0], 3);
    return r;
}

}  // namespace gt::inventory

GB_HOOK(0x1403e9270, gt::inventory::sub_1403e9270)
GB_HOOK(0x1403e92c0, gt::inventory::sub_1403e92c0)
GB_HOOK(0x1403e9300, gt::inventory::sub_1403e9300)
