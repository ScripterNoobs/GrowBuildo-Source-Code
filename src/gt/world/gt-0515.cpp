// Batch gt-0515 (index 514): gt-app functions at 0x1408af1f0..0x1408b63f0
// (world / tiles / rendering).  Translated from out/cache/text.dis and the
// ida-full Hex-Rays output.  This pass converts the destructors of the
// tile-renderer component family, the small std::function forwarders that read
// "BaseApp delta" / "tile map size" through the app object, and one forwarder
// into 0x1408d4900.  The large rendering bodies are listed as skipped in
// work/manifest/batch_514.json.
//
// Common layout of the component family (no RTTI names available):
//   +0x00 vtable (from the .refptr slot 0x140d08xxx, +0x10)
//   +0x08 owner object; vslot +0x28 is called with (owner, id) on destruction
//   +0x10 uint32 id
//   +0x40/+0x58/+0x70/... handle triples {obj, value, uint8 flag}; release is
//         vslot +0x38 of obj with (obj, value, flag)
//   vectors {begin, end, cap}: freed with operator delete(begin, cap - begin)
//   owned pointers {vtable, alloc, uint32 tag, ...}: released through vslot +0x08
//         (deleting dtor), then alloc->vslot +0x18 (alloc, tag); the original
//         inlines the deleting dtor when the slot is the known one.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void* sub_140408070(void* map, const char* key);                  // returns std::function* (lookup by name)
void sub_14089e9b0(void* self);                                   // deleting dtor (inlined below)
void sub_1408cac70(void* self);                                   // deleting dtor (inlined below)
std::uint64_t sub_140403990(void* app);                           // default vslot +0x98 ("BaseApp delta")
std::uint64_t sub_140403a80(void* app);                           // default vslot +0xa8 ("tile map size")
void sub_1408d4900(void* self);
std::uint64_t sub_1408cb820(void* self, std::uint32_t value);
std::uint64_t sub_1408b0f20(void* self);
std::uint64_t sub_1408b5b10(void* self);
std::uint64_t sub_1408b62c0(void* self);
}

namespace gt::world {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// vtable pointer = *(refptr slot) + 0x10
#define GB_VTBL(VA) (reinterpret_cast<void*>(GB_G(char*, VA) + 0x10))

// handle triple at self+off: obj->vslot 0x38 (obj, value, flag)
inline void ReleaseHandle(void* self, std::size_t off) {
    void* obj = F<void*>(self, off);
    std::uint64_t value = F<std::uint64_t>(self, off + 8);
    std::uint32_t flag = F<std::uint8_t>(self, off + 0x10);
    GB_VCALL(void(void*, std::uint64_t, std::uint32_t), obj, 0x38)(obj, value, flag);
}

// vector {begin, end, cap} at self+off: operator delete(begin, cap - begin)
inline void FreeVector(void* self, std::size_t off) {
    char* begin = F<char*>(self, off);
    if (begin != nullptr) {
        sub_140af1ff0(begin, static_cast<std::uint64_t>(F<char*>(self, off + 0x10) - begin));
    }
}

// base part: vtable = base vtable, owner->vslot 0x28 (owner, id)
inline std::uint64_t BaseDtorTail(void* self) {
    void* owner = F<void*>(self, 0x8);
    std::uint32_t id = F<std::uint32_t>(self, 0x10);
    F<void*>(self, 0) = GB_VTBL(0x140d08010);
    return GB_VCALL(std::uint64_t(void*, std::uint32_t), owner, 0x28)(owner, id);
}

// owned pointer {vtable, alloc, uint32 tag}: plain deleting dtor + dealloc
inline void ReleaseOwnedPlain(void* p) {
    void* alloc = F<void*>(p, 0x8);
    std::uint32_t tag = F<std::uint32_t>(p, 0x10);
    GB_VCALL(void(void*), p, 0x8)(p);
    GB_VCALL(void(void*, std::uint32_t), alloc, 0x18)(alloc, tag);
}

// owned pointer whose deleting dtor may be sub_14089e9b0 (inlined: 0x30-byte
// object with a vector of 0x18-byte handle triples at +0x18)
inline void ReleaseOwned9e9b0(void* p) {
    void* alloc = F<void*>(p, 0x8);
    std::uint32_t tag = F<std::uint32_t>(p, 0x10);
    auto slot = GB_VCALL(void(void*), p, 0x8);
    if (reinterpret_cast<void*>(slot) == reinterpret_cast<void*>(&sub_14089e9b0)) {
        F<void*>(p, 0) = GB_VTBL(0x140d08270);
        char* end = F<char*>(p, 0x20);
        char* begin = F<char*>(p, 0x18);
        while (end != begin) {
            void* elem = *reinterpret_cast<void**>(end - 8);
            F<char*>(p, 0x20) = end - 8;
            if (elem != nullptr) {
                void* obj = F<void*>(elem, 0);
                std::uint64_t value = F<std::uint64_t>(elem, 8);
                std::uint32_t flag = F<std::uint8_t>(elem, 0x10);
                GB_VCALL(void(void*, std::uint64_t, std::uint32_t), obj, 0x38)(obj, value, flag);
                sub_140af1ff0(elem, 0x18);
            }
            end = F<char*>(p, 0x20);
            begin = F<char*>(p, 0x18);
        }
        if (begin != nullptr) {
            sub_140af1ff0(begin, static_cast<std::uint64_t>(F<char*>(p, 0x28) - begin));
        }
        sub_140af1ff0(p, 0x30);
    } else {
        slot(p);
    }
    GB_VCALL(void(void*, std::uint32_t), alloc, 0x18)(alloc, tag);
}

// owned pointer whose deleting dtor may be sub_1408cac70 (inlined: 0x60-byte
// object, vector at +0x40, handle triple at +0x20)
inline void ReleaseOwnedCac70(void* p) {
    void* alloc = F<void*>(p, 0x8);
    std::uint32_t tag = F<std::uint32_t>(p, 0x10);
    auto slot = GB_VCALL(void(void*), p, 0x8);
    if (reinterpret_cast<void*>(slot) == reinterpret_cast<void*>(&sub_1408cac70)) {
        F<void*>(p, 0) = GB_VTBL(0x140d08110);
        FreeVector(p, 0x40);
        ReleaseHandle(p, 0x20);
        sub_140af1ff0(p, 0x60);
    } else {
        slot(p);
    }
    GB_VCALL(void(void*, std::uint32_t), alloc, 0x18)(alloc, tag);
}

// app->vslot(off) with a known default that reads a named std::function
inline std::uint64_t AppNamedValue(void* app, std::size_t slot_off, void* def_fn,
                                   std::size_t map_off, const char* key) {
    auto slot = GB_VCALL(std::uint64_t(void*), app, slot_off);
    if (reinterpret_cast<void*>(slot) != def_fn) return slot(app);
    void* fn = sub_140408070(static_cast<char*>(app) + map_off, key);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*)>(fn, 0x18)(fn);
}

}  // namespace

// 0x1408af1f0: deleting destructor (size 0x88)
void sub_1408af1f0(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d080b0);
    FreeVector(self, 0x70);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    BaseDtorTail(self);
    sub_140af1ff0(self, 0x88);
}

// 0x1408af4f0
void sub_1408af4f0(void* self) {
    void* obj = F<void*>(self, 0x88);
    if (F<void*>(obj, 0x48) == F<void*>(obj, 0x40)) return;
    if (F<std::uint32_t>(obj, 0x38) == 0) return;
    sub_1408d4900(obj);
}

// 0x1408b0b20: destructor (no vtable store of its own)
std::uint64_t sub_1408b0b20(void* self) {
    FreeVector(self, 0xc0);
    FreeVector(self, 0xa8);
    return BaseDtorTail(self);
}

// 0x1408b0b80: destructor
std::uint64_t sub_1408b0b80(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d080a0);
    FreeVector(self, 0x70);
    void* p = F<void*>(self, 0x58);
    if (p != nullptr) ReleaseOwnedPlain(p);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408b0f20: destructor
std::uint64_t sub_1408b0f20_impl(void* self) {
    void* p = F<void*>(self, 0xb8);
    F<void*>(self, 0) = GB_VTBL(0x140d08150);
    F<void*>(self, 0xb8) = nullptr;
    if (p != nullptr) ReleaseOwned9e9b0(p);
    FreeVector(self, 0xd0);
    p = F<void*>(self, 0xb8);
    if (p != nullptr) ReleaseOwned9e9b0(p);
    ReleaseHandle(self, 0xa0);
    ReleaseHandle(self, 0x88);
    ReleaseHandle(self, 0x70);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408b11d0: deleting destructor of 0x1408b0f20 (size 0xe8)
void sub_1408b11d0(void* self) {
    sub_1408b0f20(self);
    sub_140af1ff0(self, 0xe8);
}

// 0x1408b1330
void sub_1408b1330(void* self, const float* value) {
    float x = *value;
    if (x == F<float>(self, 0x24) && x == F<float>(self, 0x28)) return;
    void* app = F<void*>(self, 0x8);
    F<float>(self, 0x24) = x;
    F<float>(self, 0x28) = x;
    std::int32_t d = static_cast<std::int32_t>(
        AppNamedValue(app, 0x98, reinterpret_cast<void*>(&sub_140403990), 0x70,
                      GB_GP(const char, 0x140cca686)));  // "BaseApp delta"
    float f = static_cast<float>(d) / GB_G(float, 0x140ccad60);
    F<float>(self, 0x60) = f + f;
}

// 0x1408b13c0: std::function invoker body, returns the app's "BaseApp delta"
std::uint64_t sub_1408b13c0(void** functor) {
    void* app = F<void*>(*functor, 0x8);
    return AppNamedValue(app, 0x98, reinterpret_cast<void*>(&sub_140403990), 0x70,
                         GB_GP(const char, 0x140cca686));  // "BaseApp delta"
}

// 0x1408b5a70
void sub_1408b5a70(void* self, bool enabled) {
    if (!enabled) return;
    void* app = F<void*>(self, 0x8);
    std::uint64_t sz = AppNamedValue(app, 0xa8, reinterpret_cast<void*>(&sub_140403a80), 0xb0,
                                     GB_GP(const char, 0x140ccaa77));  // "tile map size"
    void* target = F<void*>(self, 0x88);
    F<std::uint64_t>(self, 0x2c) = 0;
    const float* scale = GB_GP(const float, 0x140ccad50);
    float sx = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(sz))) * scale[0];
    float sy = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(sz >> 32))) * scale[1];
    F<float>(self, 0x34) = sx;
    F<float>(self, 0x38) = sy;
    sub_1408cb820(target, 0x1e);  // tail call in the original
}

// 0x1408b5b10: destructor
std::uint64_t sub_1408b5b10_impl(void* self) {
    void* p = F<void*>(self, 0x88);
    F<void*>(self, 0) = GB_VTBL(0x140d08160);
    F<void*>(self, 0x88) = nullptr;
    if (p != nullptr) {
        ReleaseOwnedCac70(p);
        p = F<void*>(self, 0x88);
        if (p != nullptr) ReleaseOwnedCac70(p);
    }
    ReleaseHandle(self, 0x70);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408b5cb0: deleting destructor of 0x1408b5b10 (size 0x90)
void sub_1408b5cb0(void* self) {
    sub_1408b5b10(self);
    sub_140af1ff0(self, 0x90);
}

// 0x1408b5ce0: destructor
std::uint64_t sub_1408b5ce0(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d08190);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408b6240: destructor (same class as 0x1408af1f0)
std::uint64_t sub_1408b6240(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d080b0);
    FreeVector(self, 0x70);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408b62c0: destructor
std::uint64_t sub_1408b62c0_impl(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d080c0);
    void* p = F<void*>(self, 0xd0);
    F<void*>(self, 0xd0) = nullptr;
    if (p != nullptr) {
        ReleaseOwnedPlain(p);
        p = F<void*>(self, 0xd0);
        if (p != nullptr) ReleaseOwnedPlain(p);
    }
    FreeVector(self, 0xb8);
    ReleaseHandle(self, 0xa0);
    ReleaseHandle(self, 0x88);
    ReleaseHandle(self, 0x70);
    ReleaseHandle(self, 0x58);
    FreeVector(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408b63f0: deleting destructor of 0x1408b62c0 (size 0xd8)
void sub_1408b63f0(void* self) {
    sub_1408b62c0(self);
    sub_140af1ff0(self, 0xd8);
}

}  // namespace gt::world

GB_HOOK(0x1408af1f0, gt::world::sub_1408af1f0)
GB_HOOK(0x1408af4f0, gt::world::sub_1408af4f0)
GB_HOOK(0x1408b0b20, gt::world::sub_1408b0b20)
GB_HOOK(0x1408b0b80, gt::world::sub_1408b0b80)
GB_HOOK(0x1408b0f20, gt::world::sub_1408b0f20_impl)
GB_HOOK(0x1408b11d0, gt::world::sub_1408b11d0)
GB_HOOK(0x1408b1330, gt::world::sub_1408b1330)
GB_HOOK(0x1408b13c0, gt::world::sub_1408b13c0)
GB_HOOK(0x1408b5a70, gt::world::sub_1408b5a70)
GB_HOOK(0x1408b5b10, gt::world::sub_1408b5b10_impl)
GB_HOOK(0x1408b5cb0, gt::world::sub_1408b5cb0)
GB_HOOK(0x1408b5ce0, gt::world::sub_1408b5ce0)
GB_HOOK(0x1408b6240, gt::world::sub_1408b6240)
GB_HOOK(0x1408b62c0, gt::world::sub_1408b62c0_impl)
GB_HOOK(0x1408b63f0, gt::world::sub_1408b63f0)
