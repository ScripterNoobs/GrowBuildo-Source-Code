// Batch gt-0083 (index 82): gt-app functions at 0x140169780..0x140169ee6.
// std::function _M_manager / _M_invoke instances for lambdas created inside
// NativeConnectMenu::HandleTankPacket(unsigned char*, unsigned int) and
// NativeConnectMenu::CheckItemCache() (typeinfo names read from the manager
// "get type info" branch), plus a few invokers of other lambdas in the same
// code range (logging, sound, std::string sink).  Translated from
// text/chunks/14015df90.asm and the ida-full Hex-Rays output.
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.  Managers return false (xor eax,eax).
// Invokers receive (const _Any_data& functor, Args&&...) - reference
// arguments arrive as pointers and are forwarded unchanged.
#include <cstdint>
#include <cstring>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);            // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                              // std::logic_error::~logic_error

// original code
std::uint64_t sub_140305160(const char* fmt, ...);        // printf-style logger
void sub_140162410(void* self, void* a2, std::uint32_t a3);
std::uint64_t sub_14015bfc0(void* self, void* a2, void* a3, void* a4, std::uint8_t a5);
}

namespace gt::enet {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using Invoker0 = std::uint64_t (*)(void*);
using InvokerRefFloat = std::uint64_t (*)(void*, void*, float*);

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Manager for a functor stored locally (16 bytes, trivially copyable).
inline bool LocalManager(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 0x10);
    }
    return false;
}

// Manager for a heap-stored functor of `size` bytes (trivially copyable).
inline bool HeapManager(void** dest, void* const* src, int op, const void* ti, std::uint64_t size) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* from = *src;
        void* p = sub_140af2030(size);
        std::memcpy(p, from, size);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, size);
    }
    return false;
}

}  // namespace

// 0x140169780: lambda capturing {int* value, Obj* obj}: *value == obj->+0x11b8.
bool Invoke_169780(void* const* functor) {
    const std::int32_t* value = static_cast<const std::int32_t*>(functor[0]);
    char* obj = static_cast<char*>(functor[1]);
    return *value == F(std::int32_t, obj, 0x11b8);
}

// 0x1401697a0: NativeConnectMenu::HandleTankPacket lambda #14 manager (local).
bool HandleTankPacket_Lambda14_Manager(void** dest, void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(const char, 0x140be2a68));
}

// 0x1401697e0: NativeConnectMenu::HandleTankPacket lambda #15 manager (local).
bool HandleTankPacket_Lambda15_Manager(void** dest, void* src, int op) {
    return LocalManager(dest, src, op, GB_GP(const char, 0x140be2a58));
}

// 0x140169820: lambda (heap capture {bool* enabled, Obj* obj, int* y, int* x})
// returning a 6-byte value through a hidden result pointer: a 248-byte tile
// record of obj->+0x1098 at index (*y * obj->+0x1068 + *x).
std::uint8_t* Invoke_169820(std::uint8_t* result, void* const* functor) {
    void* const* cap = static_cast<void* const*>(functor[0]);
    F(std::uint16_t, result, 4) = 0;
    F(std::uint32_t, result, 0) = 0;
    if (*static_cast<const std::uint8_t*>(cap[0]) != 0) {
        char* obj = static_cast<char*>(cap[1]);
        std::uint32_t idx = static_cast<std::uint32_t>(*static_cast<const std::int32_t*>(cap[2])) *
                                F(std::uint32_t, obj, 0x1068) +
                            static_cast<std::uint32_t>(*static_cast<const std::int32_t*>(cap[3]));
        char* rec = F(char*, obj, 0x1098) + static_cast<std::uint64_t>(idx) * 0xf8;
        F(std::uint32_t, result, 0) = F(std::uint32_t, rec, 0x14);
        std::uint16_t w = F(std::uint16_t, rec, 0x1a);
        std::uint8_t b = F(std::uint8_t, rec, 0xc0);
        F(std::uint8_t, result, 4) = static_cast<std::uint8_t>(w);
        F(std::uint8_t, result, 5) = b;
    }
    return result;
}

// 0x140169880: lambda capturing Obj*: &obj->vec_f88[*index] (280-byte
// elements) or nullptr when out of range.
char* Invoke_169880(void* const* functor, const std::uint16_t* index) {
    char* obj = static_cast<char*>(functor[0]);
    std::uint64_t i = *index;
    char* begin = F(char*, obj, 0xf88);
    char* end = F(char*, obj, 0xf90);
    std::uint64_t count = static_cast<std::uint64_t>((end - begin) >> 3) * 0xaf8af8af8af8af8bULL;
    char* p = begin + i * 0x118;
    if (i >= count) p = nullptr;
    return p;
}

// 0x1401698d0: NativeConnectMenu::CheckItemCache lambda #6 manager (heap, 0x18).
bool CheckItemCache_Lambda6_Manager(void** dest, void* const* src, int op) {
    return HeapManager(dest, src, op, GB_GP(const char, 0x140be2fb8), 0x18);
}

// 0x140169960: NativeConnectMenu::CheckItemCache lambda #7 manager (heap, 0x18).
bool CheckItemCache_Lambda7_Manager(void** dest, void* const* src, int op) {
    return HeapManager(dest, src, op, GB_GP(const char, 0x140be2fa8), 0x18);
}

// 0x1401699f0: NativeConnectMenu::HandleTankPacket lambda #16 manager (heap, 0x28).
bool HandleTankPacket_Lambda16_Manager(void** dest, void* const* src, int op) {
    return HeapManager(dest, src, op, GB_GP(const char, 0x140be2a48), 0x28);
}

// 0x140169a90: NativeConnectMenu::HandleTankPacket lambda #17 manager (heap, 0x28).
bool HandleTankPacket_Lambda17_Manager(void** dest, void* const* src, int op) {
    return HeapManager(dest, src, op, GB_GP(const char, 0x140be2a38), 0x28);
}

// 0x140169b30: NativeConnectMenu::HandleTankPacket lambda #18 manager (heap, 0x28).
bool HandleTankPacket_Lambda18_Manager(void** dest, void* const* src, int op) {
    return HeapManager(dest, src, op, GB_GP(const char, 0x140be2a28), 0x28);
}

// 0x140169bd0: NativeConnectMenu::HandleTankPacket lambda #19 manager (heap, 0x20).
bool HandleTankPacket_Lambda19_Manager(void** dest, void* const* src, int op) {
    return HeapManager(dest, src, op, GB_GP(const char, 0x140be2a18), 0x20);
}

// 0x140169c60 / 0x140169c70 / 0x140169c80 / 0x140169c90: log one string ("%s").
std::uint64_t LogString_169c60(void* /*functor*/, const char* const* text) {
    return sub_140305160(GB_GP(const char, 0x140be0580), *text);
}
std::uint64_t LogString_169c70(void* /*functor*/, const char* const* text) {
    return sub_140305160(GB_GP(const char, 0x140be0580), *text);
}
std::uint64_t LogString_169c80(void* /*functor*/, const char* const* text) {
    return sub_140305160(GB_GP(const char, 0x140be0580), *text);
}
std::uint64_t LogString_169c90(void* /*functor*/, const char* const* text) {
    return sub_140305160(GB_GP(const char, 0x140be0580), *text);
}

// 0x140169ca0: log(fmt, a, b).
std::uint64_t LogFormat_169ca0(void* /*functor*/, const char* const* fmt, const std::uint32_t* a,
                               const std::uint32_t* b) {
    return sub_140305160(*fmt, *a, *b);
}

// 0x140169cc0: ++counter (+0x2c of the captured object), log "unknown var
// type" (rdx is forwarded unchanged, as in the original tail call).
std::uint64_t UnknownVarType_169cc0(void* const* functor, void* a1) {
    char* obj = static_cast<char*>(functor[0]);
    F(std::uint32_t, obj, 0x2c) += 1;
    return sub_140305160(GB_GP(const char, 0x140be0583), a1);
}

// 0x140169ce0: forward to the std::function at +0x6c0 of the captured owner;
// throws std::logic_error when it is empty.
std::uint64_t OnRemoveUpdateHighScores_169ce0(void* const* functor) {
    char* obj = static_cast<char*>(functor[0]);
    if (F(void*, obj, 0x6d0) != nullptr) {
        auto inv = F(Invoker0, obj, 0x6d8);
        return inv(obj + 0x6c0);
    }
    // "OnRemove BattleStatus::UpdateHighScores owner unavailable"
    ThrowLogicError(GB_GP(const char, 0x140be0598));
}

// 0x140169d50: PlaySoundAsMusic forwarder to the std::function at +0x568 of
// the captured owner (counter +0x2ab4); throws std::logic_error when empty.
std::uint64_t PlaySoundAsMusic_169d50(void* const* functor, void* a1, const float* a2) {
    char* obj = static_cast<char*>(functor[0]);
    float v = *a2;
    if (F(void*, obj, 0x578) == nullptr) {
        // "PlaySoundAsMusic owner unavailable"
        ThrowLogicError(GB_GP(const char, 0x140be05d8));
    }
    F(std::uint32_t, obj, 0x2ab4) += 1;
    float copy = v;
    auto inv = F(InvokerRefFloat, obj, 0x580);
    return inv(obj + 0x568, a1, &copy);
}

// 0x140169de0: sub_140162410(owner->+0x378, a1, *a2).
void Invoke_169de0(void* const* functor, void* a1, const std::uint32_t* a2) {
    char* obj = static_cast<char*>(functor[0]);
    std::uint32_t v = *a2;
    sub_140162410(F(void*, obj, 0x378), a1, v);
}

// 0x140169e00: if owner->+0x32a6: sub_140162410(owner->+0x70, a1, *a2).
void Invoke_169e00(void* const* functor, void* a1, const std::uint32_t* a2) {
    char* obj = static_cast<char*>(functor[0]);
    if (F(std::uint8_t, obj, 0x32a6) == 0) return;
    sub_140162410(F(void*, obj, 0x70), a1, *a2);
}

// 0x140169e20: sub_14015bfc0(owner->+0x2d0, a1, a2, a3, *a4).
std::uint64_t Invoke_169e20(void* const* functor, void* a1, void* a2, void* a3, const std::uint8_t* a4) {
    char* obj = static_cast<char*>(functor[0]);
    return sub_14015bfc0(F(void*, obj, 0x2d0), a1, a2, a3, *a4);
}

// 0x140169e40: lambda taking a std::string by value that does nothing and
// returns false (the copy is constructed and destroyed).
bool Invoke_169e40(void* /*functor*/, const std::string* s) {
    std::string copy(*s);
    return false;
}

}  // namespace gt::enet

GB_HOOK(0x140169780, gt::enet::Invoke_169780)
GB_HOOK(0x1401697a0, gt::enet::HandleTankPacket_Lambda14_Manager)
GB_HOOK(0x1401697e0, gt::enet::HandleTankPacket_Lambda15_Manager)
GB_HOOK(0x140169820, gt::enet::Invoke_169820)
GB_HOOK(0x140169880, gt::enet::Invoke_169880)
GB_HOOK(0x1401698d0, gt::enet::CheckItemCache_Lambda6_Manager)
GB_HOOK(0x140169960, gt::enet::CheckItemCache_Lambda7_Manager)
GB_HOOK(0x1401699f0, gt::enet::HandleTankPacket_Lambda16_Manager)
GB_HOOK(0x140169a90, gt::enet::HandleTankPacket_Lambda17_Manager)
GB_HOOK(0x140169b30, gt::enet::HandleTankPacket_Lambda18_Manager)
GB_HOOK(0x140169bd0, gt::enet::HandleTankPacket_Lambda19_Manager)
GB_HOOK(0x140169c60, gt::enet::LogString_169c60)
GB_HOOK(0x140169c70, gt::enet::LogString_169c70)
GB_HOOK(0x140169c80, gt::enet::LogString_169c80)
GB_HOOK(0x140169c90, gt::enet::LogString_169c90)
GB_HOOK(0x140169ca0, gt::enet::LogFormat_169ca0)
GB_HOOK(0x140169cc0, gt::enet::UnknownVarType_169cc0)
GB_HOOK(0x140169ce0, gt::enet::OnRemoveUpdateHighScores_169ce0)
GB_HOOK(0x140169d50, gt::enet::PlaySoundAsMusic_169d50)
GB_HOOK(0x140169de0, gt::enet::Invoke_169de0)
GB_HOOK(0x140169e00, gt::enet::Invoke_169e00)
GB_HOOK(0x140169e20, gt::enet::Invoke_169e20)
GB_HOOK(0x140169e40, gt::enet::Invoke_169e40)
