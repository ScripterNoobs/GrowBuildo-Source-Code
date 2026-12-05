// gt-0040 — world / tiles / rendering
// 0x1400a8270: lambda-style predicate. Captures {owner*, adventure-tile table*};
// checks whether any of five tile-index slots (owner+0x2f8..+0x308) refers to
// an adventure tile (248-byte records in a std::vector at table+0x68) whose
// u16 at +0x14 equals *id. Out-of-range indices throw
// std::out_of_range("adventure tile index") (vector::at style check).
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140aa9330(void* self, const char* what);            // std::out_of_range::out_of_range(const char*)
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                               // __cxa_free_exception
void sub_140aa9490(void* self);                              // std::out_of_range::~out_of_range
}

namespace gt::world {

namespace {
// Frees the allocated exception if its constructor unwinds (original landing
// pad: __cxa_free_exception + _Unwind_Resume).
struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj) sub_140af2410(obj);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowAdventureTileIndex() {
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard guard{exc};
        sub_140aa9330(exc, GB_GP(const char, 0x140bca770));  // "adventure tile index"
        guard.obj = nullptr;
    }
    // typeinfo for std::out_of_range, loaded through the pointer at 0x140d06a60
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

// layout: owner +0x2f8..+0x308 int32 tile indices (-1 = none)
// layout: table +0x68/+0x70 vector<record[0xf8]> begin/end, record +0x14 u16
inline int SlotState(const void* owner, const void* table, std::uint32_t off, std::int32_t id) {
    std::int32_t idx = GB_FIELD(const std::int32_t, owner, off);
    if (idx == -1) return 0;  // empty slot: continue
    if (idx < 0) ThrowAdventureTileIndex();
    std::uintptr_t begin = GB_FIELD(const std::uintptr_t, table, 0x68);
    std::uintptr_t end = GB_FIELD(const std::uintptr_t, table, 0x70);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    std::uint64_t u = static_cast<std::uint32_t>(idx);
    if (u >= count) ThrowAdventureTileIndex();
    std::uint32_t v = *reinterpret_cast<const std::uint16_t*>(begin + u * 0xf8 + 0x14);
    return v == static_cast<std::uint32_t>(id) ? 1 : 2;  // 1 = match, 2 = mismatch
}
}  // namespace

// layout: capture +0x00 owner*, +0x08 table*
bool AdventureTileSlotsContain(void* const* cap, const std::int32_t* id) {
    std::int32_t want = *id;
    const void* owner = cap[0];
    const void* table = cap[1];
    for (std::uint32_t off = 0x2f8; off < 0x308; off += 4) {
        if (SlotState(owner, table, off, want) == 1) return true;
    }
    // last slot returns the comparison result directly
    int s = SlotState(owner, table, 0x308, want);
    return s == 1;
}

}  // namespace gt::world

GB_HOOK(0x1400a8270, gt::world::AdventureTileSlotsContain)
