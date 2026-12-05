// Batch gt-0512 (index 511): gt-app functions at 0x14089e9b0..0x1408a3100
// (world / tiles / rendering).  Translated from text/chunks/1408978c0.asm with
// the ida-full Hex-Rays output as a hint.  This pass converts the destructors
// of the tile-renderer component family (same family as batch gt-0515),
// the two owned-pointer reset helpers, the "Background_NightSnow" snowflake
// storage range check and one background draw step (0x1408a16e0).  The large
// rendering bodies are listed as skipped in work/manifest/batch_511.json.
//
// Common layout of the component family (no RTTI names available):
//   +0x00 vtable (from the .refptr slot 0x140d08xxx, +0x10)
//   +0x08 owner object; vslot +0x28 is called with (owner, id) on destruction
//   +0x10 uint32 id
//   +0x18 float (fade value, see 0x1408a16e0)
//   +0x40/+0x58/+0x70/+0x88 handle triples {obj, value, uint8 flag}; release
//         is vslot +0x38 of obj with (obj, value, flag)
//   vectors {begin, end, cap}: freed with operator delete(begin, cap - begin)
//   owned pointers {vtable, alloc, uint32 tag, ...}: released through vslot
//         +0x08 (deleting dtor), then alloc->vslot +0x18 (alloc, tag); the
//         original inlines the deleting dtor when the slot is the known one.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* exc);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*, const allocator&)
void* sub_140ad0ee0(void* str, const char* s);                    // std::string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                         // std::string(std::string&&)
void sub_140acf650(void* str);                                    // std::string::_M_dispose()
void sub_140aa5c90(void* exc, const void* what);                  // std::logic_error(const std::string&)
void sub_140aa5e20(void* exc);                                    // std::logic_error::~logic_error()
void sub_14080fb40(void* self);                                   // deleting dtor (inlined below)
void sub_14089e9b0(void* self);                                   // deleting dtor (inlined below; compared by address)
void sub_1408a1290(void* self, std::int32_t layer, void* arg);
void sub_1408a2a00(void* self);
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

// base part: vtable = base vtable, owner->vslot 0x28 (owner, id)
inline std::uint64_t BaseDtorTail(void* self) {
    void* owner = F<void*>(self, 0x8);
    std::uint32_t id = F<std::uint32_t>(self, 0x10);
    F<void*>(self, 0) = GB_VTBL(0x140d08010);
    return GB_VCALL(std::uint64_t(void*, std::uint32_t), owner, 0x28)(owner, id);
}

// Body of a 0x30-byte object {vtable, alloc, tag, vector<handle triple*> at
// +0x18}: set vtable, pop and release every element (0x18 bytes each), free
// the vector storage, free the object.  This is sub_14089e9b0 and the inlined
// copies of it / of sub_14080fb40.
inline void DeleteTripleList(void* p, std::uint64_t vtbl_refptr_va) {
    F<void*>(p, 0) = reinterpret_cast<void*>(GB_G(char*, vtbl_refptr_va) + 0x10);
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
}

// owned pointer {vtable, alloc, uint32 tag}: deleting dtor (inlined when the
// slot is the known one) + alloc->vslot 0x18 (alloc, tag)
inline void ReleaseOwned(void* p, void* known_dtor, std::uint64_t known_vtbl_refptr) {
    void* alloc = F<void*>(p, 0x8);
    std::uint32_t tag = F<std::uint32_t>(p, 0x10);
    auto slot = GB_VCALL(void(void*), p, 0x8);
    if (reinterpret_cast<void*>(slot) == known_dtor) {
        DeleteTripleList(p, known_vtbl_refptr);
    } else {
        slot(p);
    }
    GB_VCALL(void(void*, std::uint32_t), alloc, 0x18)(alloc, tag);
}

// std::string storage bound to the original out-of-line members
struct OrigStr {
    alignas(8) unsigned char raw[32];
    explicit OrigStr(const char* s) {
        unsigned char alloc;
        sub_140075c40(raw, s, &alloc);
    }
    explicit OrigStr(void* moved_from) { sub_140ad27c0(raw, moved_from); }
    ~OrigStr() { sub_140acf650(raw); }
    OrigStr(const OrigStr&) = delete;
    OrigStr& operator=(const OrigStr&) = delete;
};

struct ExcGuard {
    void* exc;
    ~ExcGuard() {
        if (exc != nullptr) sub_140af2410(exc);
    }
};

}  // namespace

// 0x14089e9b0: deleting destructor of the 0x30-byte handle-list object
void sub_14089e9b0(void* self) {
    DeleteTripleList(self, 0x140d08270);
}

// 0x14089ea60: deleting destructor (object size 0x88)
void sub_14089ea60(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d081b0);
    char* begin = F<char*>(self, 0x70);
    if (begin != nullptr) {
        sub_140af1ff0(begin, static_cast<std::uint64_t>(F<char*>(self, 0x80) - begin));
    }
    void* p = F<void*>(self, 0x58);
    if (p != nullptr) {
        std::uint32_t tag = F<std::uint32_t>(p, 0x10);
        void* alloc = F<void*>(p, 0x8);
        GB_VCALL(void(void*), p, 0x8)(p);
        GB_VCALL(void(void*, std::uint32_t), alloc, 0x18)(alloc, tag);
    }
    ReleaseHandle(self, 0x40);
    BaseDtorTail(self);
    sub_140af1ff0(self, 0x88);
}

// 0x1408a16e0: draw step: clear, three layers, fade overlay while +0x18 > 0
void sub_1408a16e0(void* self, void* arg, float level) {
    void* r = F<void*>(self, 0x8);
    alignas(16) unsigned char rect[16];
    GB_VCALL(void(void*, void*), r, 0x90)(rect, r);
    r = F<void*>(self, 0x8);
    GB_VCALL(void(void*, void*, std::uint32_t), r, 0x80)(r, rect, 0x1a1312ffu);
    if (!(0.1f >= level)) {
        sub_1408a1290(self, 0, arg);
        r = F<void*>(self, 0x8);
        GB_VCALL(void(void*), r, 0xd0)(r);
        sub_1408a1290(self, 1, arg);
        sub_1408a1290(self, 2, arg);
        const float k255 = 255.0f;
        float x = F<float>(self, 0x18) * k255;
        if (x != x) return;
        if (!(x >= 2147483648.0f)) {
            if (-2147483648.0f >= x) return;
            if (static_cast<std::int32_t>(x) <= 0) return;
        }
        alignas(16) unsigned char rect2[16];
        r = F<void*>(self, 0x8);
        GB_VCALL(void(void*, void*), r, 0x90)(rect2, r);
        float y = k255 * F<float>(self, 0x18);
        r = F<void*>(self, 0x8);
        auto fill = GB_VCALL(void(void*, void*, std::uint32_t), r, 0x80);
        for (int i = 0; i < 16; ++i) rect[i] = rect2[i];
        std::uint32_t color;
        if (y != y) {
            color = 0xffffff00u;
        } else if (y >= 2147483648.0f) {
            color = 0x7ffffeffu;
        } else if (-2147483648.0f >= y) {
            color = 0x7fffff00u;
        } else {
            color = static_cast<std::uint32_t>(static_cast<std::int32_t>(y) - 0x100);
        }
        fill(r, rect, color);
        r = F<void*>(self, 0x8);
        float cur = F<float>(self, 0x18);
        std::int32_t dt = GB_VCALL(std::int32_t(void*), r, 0x98)(r);
        F<float>(self, 0x18) = static_cast<float>(dt) / -1000.0f + cur;
    }
}

// 0x1408a1860: Background_NightSnow snowflake storage range check
std::uint64_t sub_1408a1860(void* self, std::uint64_t index, const char* where) {
    std::uint64_t count =
        static_cast<std::uint64_t>(
            static_cast<std::int64_t>(F<char*>(self, 0x78) - F<char*>(self, 0x70)) >> 2) *
        0xcccccccccccccccdull;
    if (count < index) {
        void* exc = sub_140af2120(0x10);
        ExcGuard guard{exc};
        {
            OrigStr s1(GB_GP(const char, 0x140cc976d));  // "Background_NightSnow::"
            OrigStr s2(sub_140ad0ee0(s1.raw, where));
            // ": reads Snowflake storage that Init has not built (...)"
            OrigStr s3(sub_140ad0ee0(s2.raw, GB_GP(const char, 0x140cc9788)));
            sub_140aa5c90(exc, s3.raw);
        }
        guard.exc = nullptr;
        sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    return count;
}

// 0x1408a19a0: complete destructor (vtable refptr 0x140d08120)
std::uint64_t sub_1408a19a0(void* self) {
    void* p = F<void*>(self, 0x88);
    F<void*>(self, 0) = GB_VTBL(0x140d08120);
    F<void*>(self, 0x88) = nullptr;
    if (p != nullptr) {
        ReleaseOwned(p, reinterpret_cast<void*>(&::sub_14080fb40), 0x140d08250);
        p = F<void*>(self, 0x88);
        if (p != nullptr) {
            ReleaseOwned(p, reinterpret_cast<void*>(&::sub_14080fb40), 0x140d08250);
        }
    }
    ReleaseHandle(self, 0x70);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408a1bf0: deleting destructor (object size 0x90)
void sub_1408a1bf0(void* self) {
    sub_1408a19a0(self);
    sub_140af1ff0(self, 0x90);
}

// 0x1408a2880: complete destructor (vtable refptr 0x140d08180)
std::uint64_t sub_1408a2880(void* self) {
    F<void*>(self, 0) = GB_VTBL(0x140d08180);
    ReleaseHandle(self, 0x88);
    ReleaseHandle(self, 0x70);
    ReleaseHandle(self, 0x58);
    ReleaseHandle(self, 0x40);
    return BaseDtorTail(self);
}

// 0x1408a2910: owned-pointer holder destructor
void sub_1408a2910(void** holder) {
    void* p = *holder;
    if (p != nullptr) {
        ReleaseOwned(p, reinterpret_cast<void*>(&::sub_14089e9b0), 0x140d08270);
    }
}

// 0x1408a30d0: deleting destructor (object size 0x2078)
void sub_1408a30d0(void* self) {
    sub_1408a2a00(self);
    sub_140af1ff0(self, 0x2078);
}

// 0x1408a3100: owned-pointer holder reset(new)
void sub_1408a3100(void** holder, void* repl) {
    void* p = *holder;
    *holder = repl;
    if (p != nullptr) {
        ReleaseOwned(p, reinterpret_cast<void*>(&::sub_14089e9b0), 0x140d08270);
    }
}

}  // namespace gt::world

GB_HOOK(0x14089e9b0, gt::world::sub_14089e9b0)
GB_HOOK(0x14089ea60, gt::world::sub_14089ea60)
GB_HOOK(0x1408a16e0, gt::world::sub_1408a16e0)
GB_HOOK(0x1408a1860, gt::world::sub_1408a1860)
GB_HOOK(0x1408a19a0, gt::world::sub_1408a19a0)
GB_HOOK(0x1408a1bf0, gt::world::sub_1408a1bf0)
GB_HOOK(0x1408a2880, gt::world::sub_1408a2880)
GB_HOOK(0x1408a2910, gt::world::sub_1408a2910)
GB_HOOK(0x1408a30d0, gt::world::sub_1408a30d0)
GB_HOOK(0x1408a3100, gt::world::sub_1408a3100)
