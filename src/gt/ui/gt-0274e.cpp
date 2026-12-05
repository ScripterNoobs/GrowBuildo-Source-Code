// Batch gt-0274 (work/batches.json index 273), part E: native macOS platform
// manager constructor.
//
//  * 0x1403f0820  constructor: base fields (+0x08..+0x108), ten std::function
//                 callbacks (+0x110..+0x22f, managers from the table at
//                 0x140c438f0), the function registry sub-object at +0x250
//                 ("GetCurrentNetworkType"), and the "Flurry" ad provider placeholder
//                 ("native-macos-platform-unavailable") appended to the provider
//                 list at +0xf0.
//
// Translated from the objdump listing (out/cache/text.dis).
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
char* sub_140ad2550(void* self, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140075c40(void* out_str, const char* s, void* alloc);    // std::string(const char*, const allocator&)
void sub_140ae6730(void* node, void* pos);                        // _List_node_base::_M_hook
std::uint64_t sub_140305160(const char* fmt, ...);                // self-test logger
std::uint64_t sub_1405c0d60(const char* fmt, ...);                // failure logger
void sub_140082ae0(void* p);
void sub_140088ca0(void* a, void* b);
void sub_140622750(void* p);
void sub_140622840(void* self);
void sub_140001a90(void* counted);                                // sp_counted_base::release
std::uint32_t sub_14083c300(void* reg, const char* name);
void sub_14083fea0(void* reg, std::uint32_t id, std::uint32_t a, std::uint32_t b, std::uint32_t c);
void sub_1403ebdd0(void* p);
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, i64 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Manager = u64 (*)(void* dst, void* src, int op);

struct FnRaw {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(FnRaw) == 0x20);

// member = std::function(lambda capturing `cap`): the old target is moved to a
// temporary and destroyed, unless its manager is `skip_va` (the compiler knew
// that manager's destroy operation to be a no-op).
inline void AssignFn(char* t, i64 off, void* cap, Manager mgr, u64 inv_va, u64 skip_va) {
    FnRaw* m = reinterpret_cast<FnRaw*>(t + off);
    FnRaw tmp;
    tmp.storage[0] = m->storage[0];
    tmp.storage[1] = m->storage[1];
    m->storage[0] = cap;
    m->storage[1] = nullptr;
    tmp.mgr = m->mgr;
    tmp.inv = m->inv;
    m->mgr = mgr;
    m->inv = ::gb_image_base + (inv_va - GB_IMAGE_BASE);
    if (tmp.mgr != nullptr && (skip_va == 0 || GB_RUNTIME_TO_VA(reinterpret_cast<void*>(tmp.mgr)) != skip_va))
        tmp.mgr(&tmp, &tmp, 3);
}

// Exception cleanup of the base part (+0x08..+0x108) after the provider list exists.
void DestroyBasePart(char* t) {
    char* head = t + 0xf0;
    for (char* n = F<char*>(t, 0xf0); n != head;) {
        char* nx = F<char*>(n, 0);
        sub_140af1ff0(n, 0x18);
        n = nx;
    }
    sub_140acf650(t + 0xc0);
    sub_140acf650(t + 0xa0);
    char* vt = GB_G(char*, 0x140d08a80);
    F<char*>(t, 0x68) = vt + 0x10;
    if (F<void*>(t, 0x78) != nullptr) sub_140001a90(F<void*>(t, 0x78));
    F<char*>(t, 0x50) = vt + 0x10;
    if (F<void*>(t, 0x60) != nullptr) sub_140001a90(F<void*>(t, 0x60));
    sub_140622750(t + 8);
}

}  // namespace

// 0x1403f0820: constructor.
void PlatformManagerCtor(char* t) {
    F<void*>(t, 0) = GB_GP(char, 0x140c43488);
    F<char*>(t, 0x28) = t + 0x38;
    F<u8>(t, 0x38) = 0;
    F<u64>(t, 0x30) = 0;
    F<u32>(t, 8) = 0;
    F<u64>(t, 0x48) = 0;
    try {
        sub_140082ae0(t + 0x50);
    } catch (...) {
        sub_140622750(t + 8);
        throw;
    }
    try {
        sub_140082ae0(t + 0x68);
    } catch (...) {
        char* vt = GB_G(char*, 0x140d08a80);
        F<char*>(t, 0x50) = vt + 0x10;
        if (F<void*>(t, 0x60) != nullptr) sub_140001a90(F<void*>(t, 0x60));
        sub_140622750(t + 8);
        throw;
    }
    F<u8>(t, 0xb0) = 0;
    F<char*>(t, 0xa0) = t + 0xb0;
    F<char*>(t, 0xc0) = t + 0xd0;
    F<u16>(t, 0x8c) = 0;
    F<u64>(t, 0x90) = 0xffffffff00000000ull;
    char* owner = F<char*>(t, 0x48);
    F<u64>(t, 0xa8) = 0;
    F<u8>(t, 0xd0) = 0;
    F<u64>(t, 0xc8) = 0;
    F<u64>(t, 0xe8) = 0;
    F<char*>(t, 0xf8) = t + 0xf0;
    F<char*>(t, 0xf0) = t + 0xf0;
    F<u64>(t, 0x100) = 0;
    F<u8>(t, 0x84) = 0;
    F<u32>(t, 0x88) = 0;
    F<u8>(t, 0x87) = 0;
    F<u8>(t, 0x98) = 0;
    F<u32>(t, 8) = 9;
    F<u32>(t, 0x18) = 0xffffffffu;
    if (owner != nullptr) {
        try {
            sub_140088ca0(F<void*>(owner, 8), t + 8);
        } catch (...) {
            DestroyBasePart(t);
            throw;
        }
    }
    F<u8>(t, 0x86) = 0;
    F<u64>(t, 0xe8) = 0x42c8000044200000ull;  // {640.0f, 100.0f}
    F<u32>(t, 0x80) = 0;
    F<u8>(t, 0xe0) = 0;
    F<u32>(t, 0xe4) = 2;
    F<u32>(t, 0x10c) = 0;
    for (i64 off = 0x110; off <= 0x210; off += 0x20) {  // ten empty std::function members
        F<u64>(t, off) = 0;
        F<u64>(t, off + 8) = 0;
        F<u64>(t, off + 0x10) = 0;
        F<u64>(t, off + 0x18) = 0;
    }
    F<u64>(t, 0x230) = 0;
    F<u64>(t, 0x238) = 0;
    F<u64>(t, 0x240) = 0;
    F<u64>(t, 0x248) = 0;
    // function registry sub-object at +0x250 (destroyed by 0x1403ebdd0)
    F<char*>(t, 0x250) = GB_G(char*, 0x140d081d0) + 0x10;
    F<u64>(t, 0x258) = 0;
    F<u64>(t, 0x260) = 0;
    F<Manager>(t, 0x268) = GB_G(Manager, 0x140c438f0);
    F<void*>(t, 0x270) = GB_GP(char, 0x1403e8d30);
    F<u64>(t, 0x278) = 0;
    F<u64>(t, 0x280) = 0;
    F<u64>(t, 0x288) = 0;
    F<u32>(t, 0x298) = 0;
    F<u64>(t, 0x2a0) = 0;
    F<char*>(t, 0x2a8) = t + 0x298;
    F<char*>(t, 0x2b0) = t + 0x298;
    F<u64>(t, 0x2b8) = 0;

    try {
        u32 id = sub_14083c300(t + 0x250, GB_GP(const char, 0x140c421ec));  // "GetCurrentNetworkType"
        sub_14083fea0(t + 0x250, id, 1, 0x4360f0, 0);

        char* prov = static_cast<char*>(sub_140af2030(0x30));
        F<u8>(prov, 0x20) = 0;
        F<void*>(prov, 0) = GB_GP(char, 0x140c434a8);
        F<char*>(prov, 0x10) = prov + 0x20;
        F<u64>(prov, 0x18) = 0;
        F<u32>(prov, 8) = 2;
        {
            struct Tmp {
                alignas(8) unsigned char b[32];
                bool live = false;
                ~Tmp() {
                    if (live) sub_140acf650(b);
                }
            } tmp;
            F<void*>(tmp.b, 0) = tmp.b + 0x10;
            u64 cap = 0x21;
            char* p = sub_140ad2550(tmp.b, &cap, 0);
            tmp.live = true;
            F<char*>(tmp.b, 0) = p;
            F<u64>(tmp.b, 0x10) = cap;
            std::memcpy(p, GB_GP(const char, 0x140c438d0), 0x20);  // "native-macos-platform-unavailabl"
            p[0x20] = 'e';
            u64 len = cap;
            F<char*>(tmp.b, 0)[len] = 0;
            F<u64>(tmp.b, 8) = len;
            sub_140ad2440(prov + 0x10, tmp.b);
        }
        char* node = static_cast<char*>(sub_140af2030(0x18));
        F<char*>(node, 0x10) = prov;
        sub_140ae6730(node, t + 0xf0);
        F<u64>(t, 0x100) += 1;
        char* vt = F<char*>(prov, 0);
        bool ok = F<bool (*)(void*, void*)>(vt, 0x10)(prov, t);
        auto name_fn = F<void (*)(void*, void*)>(F<char*>(prov, 0), 0x18);
        {
            struct Name {
                alignas(8) unsigned char b[32];
                bool live = false;
                ~Name() {
                    if (live) reinterpret_cast<std::string*>(b)->~basic_string();
                }
            } name;
            if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(name_fn)) == 0x14061f690) {
                char alloc;
                sub_140075c40(name.b, GB_GP(const char, 0x140c42202), &alloc);  // "Flurry"
            } else {
                name_fn(name.b, prov);
            }
            name.live = true;
            if (ok)
                sub_140305160(GB_GP(const char, 0x140c4223a), F<const char*>(name.b, 0));  // "Ad provider %s initialized."
            else
                sub_1405c0d60(GB_GP(const char, 0x140c42210), F<const char*>(name.b, 0));  // "Unable to init ad provider %s, killing it"
        }
        if (!ok) {
            auto dtor = F<void (*)(void*)>(F<char*>(prov, 0), 0x8);
            if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(dtor)) == 0x14061f720) {
                char* sp = F<char*>(prov, 0x10);
                if (sp != prov + 0x20) sub_140af1ff0(sp, F<u64>(prov, 0x20) + 1);
                sub_140af1ff0(prov, 0x30);
            } else {
                dtor(prov);
            }
        }

        const Manager* T = GB_GP(const Manager, 0x140c438f8);
        AssignFn(t, 0x1f0, t, T[3], 0x1403e8150, 0);           // +0x200 = {0x140c43910, 0x1403e8150}
        AssignFn(t, 0x210, t, T[2], 0x1403e81a0, 0x1403e8110);  // {0x140c43908, ...}
        AssignFn(t, 0x230, t, T[1], 0x1403eb260, 0x1403e80d0);  // {0x140c43900, ...}
        AssignFn(t, 0x110, nullptr, T[0], 0x1403ebec0, 0x1403e80a0);
        AssignFn(t, 0x130, t, T[4], 0x1403ef3f0, 0);            // {0x140c43918, ...}
        {
            // +0x150 = copy of the +0x1f0 function.
            FnRaw tmp{{nullptr, nullptr}, nullptr, nullptr};
            Manager mg = nullptr;
            void* iv = nullptr;
            if (F<Manager>(t, 0x200) != nullptr) {
                try {
                    F<Manager>(t, 0x200)(&tmp, t + 0x1f0, 2);
                } catch (...) {
                    if (tmp.mgr != nullptr) tmp.mgr(&tmp, &tmp, 3);
                    throw;
                }
                mg = F<Manager>(t, 0x200);
                iv = F<void*>(t, 0x208);
            }
            FnRaw* m = reinterpret_cast<FnRaw*>(t + 0x150);
            FnRaw old{{m->storage[0], m->storage[1]}, m->mgr, m->inv};
            m->storage[0] = tmp.storage[0];
            m->storage[1] = tmp.storage[1];
            m->mgr = mg;
            m->inv = iv;
            if (old.mgr != nullptr) old.mgr(&old, &old, 3);
        }
        AssignFn(t, 0x170, t, T[7], 0x1403e8090, 0);            // {0x140c43930, ...}
        AssignFn(t, 0x190, t, T[6], 0x1403e9270, 0x1403e8050);  // {0x140c43928, ...}
        AssignFn(t, 0x1b0, nullptr, T[5], 0x1403e85c0, 0x1403e8020);  // {0x140c43920, ...}
        AssignFn(t, 0x1d0, nullptr, T[8], 0x1403f1510, 0);      // {0x140c43938, ...}
    } catch (...) {
        sub_1403ebdd0(t + 0x250);
        for (i64 off = 0x230; off >= 0x110; off -= 0x20) {
            Manager mg = F<Manager>(t, off + 0x10);
            if (mg != nullptr) mg(t + off, t + off, 3);
        }
        sub_140622840(t);
        throw;
    }
}

}  // namespace gt::ui

GB_HOOK(0x1403f0820, gt::ui::PlatformManagerCtor)
