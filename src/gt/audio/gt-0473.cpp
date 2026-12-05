// Batch gt-0473 (index 472): 0x1407d8360 .. 0x1407e13a0.
//
// Pre-conversion pass: the small std::function helpers in the middle of the
// batch (0x1407dc0a0 .. 0x1407dc410) are converted here. They are the
// _M_manager / _M_invoke instantiations of lambdas captured by
// gt::EmitFaceClothing354a28, gt::EmitHand93_3550e8,
// gt::EmitRawEmotionParticles3558ac and gt::AvatarRenderData::OnGotPunched
// (names from the typeinfo objects the managers return).
//
// Layout of the object the getter/setter lambdas capture (by reference, the
// functor storage holds a pointer to it):
//   +0x1200  pointer to a delegate object; when null the object itself is used
//   +0xe64..+0xe67  four bytes, read/written as one little-endian uint32
//   +0xe7c  one byte
//   +0x111c..+0x111f  four bytes, read as one little-endian uint32
// (layout: opaque, GB_FIELD by observed offset)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // std::logic_error::~logic_error()
}

namespace gt::audio {
namespace {

// obj->[+0x1200] ? obj->[+0x1200] : obj
inline unsigned char* Resolve(unsigned char* obj) {
    unsigned char* d = GB_FIELD(unsigned char*, obj, 0x1200);
    if (d == nullptr) d = obj;
    return d;
}

inline std::uint32_t ReadPacked(const unsigned char* p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[1]) << 8) | (static_cast<std::uint32_t>(p[3]) << 24);
}

// std::function manager of an empty-capture / pointer-capture lambda stored
// locally: 0 = __get_type_info, 1 = __get_functor_ptr, 2 = __clone_functor
// (copies one pointer), 3 = __destroy_functor (nothing).
inline bool ManagerPtr(void** dest, void** source, std::int32_t op, void* typeinfo) {
    if (op == 0) {
        *dest = typeinfo;
        return false;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *source;
    }
    return false;
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

}  // namespace

// _M_invoke: [&obj] { return (uint8)Resolve(obj)->[+0xe7c]; }
std::uint32_t sub_1407dc0a0(unsigned char** functor) {
    return Resolve(*functor)[0xe7c];
}

// _M_invoke: [&obj](int v) { Resolve(obj)->[+0xe7c] = (uint8)v; }
// rax holds the resolved pointer on return.
void* sub_1407dc0c0(unsigned char** functor, std::int32_t* value) {
    std::int32_t v = *value;
    unsigned char* d = Resolve(*functor);
    d[0xe7c] = static_cast<unsigned char>(v);
    return d;
}

// Managers; the typeinfo objects are the original ones.
bool sub_1407dc0e0(void** dest, void** source, std::int32_t op) {  // EmitFaceClothing354a28 lambda()#2
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb66d0));
}
bool sub_1407dc120(void** dest, void** source, std::int32_t op) {  // EmitHand93_3550e8 lambda()#1
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb66c0));
}
bool sub_1407dc160(void** dest, void** source, std::int32_t op) {  // EmitRawEmotionParticles3558ac lambda()#1
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb66b0));
}
bool sub_1407dc1a0(void** dest, void** source, std::int32_t op) {  // EmitRawEmotionParticles3558ac lambda(float)#1
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb66a0));
}
bool sub_1407dc1e0(void** dest, void** source, std::int32_t op) {  // EmitRawEmotionParticles3558ac lambda()#2
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb6690));
}
bool sub_1407dc220(void** dest, void** source, std::int32_t op) {  // EmitRawEmotionParticles3558ac lambda(unsigned)#1
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb6680));
}

// _M_invoke: [&p] { return *p; }  (returns the 8-byte value the captured pointer points to)
std::uint64_t sub_1407dc260(std::uint64_t** functor) {
    return **functor;
}

bool sub_1407dc270(void** dest, void** source, std::int32_t op) {  // AvatarRenderData::OnGotPunched(ctx) lambda()#1
    return ManagerPtr(dest, source, op, GB_GP(void, 0x140cb6670));
}

// AvatarRenderData::OnGotPunched(storage, ctx) lambda()#1: 16-byte local functor.
bool sub_1407dc2b0(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cb6660);
        return false;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        std::memcpy(dest, source, 16);  // movdqu/movups
    }
    return false;
}

// _M_invoke: [&obj] { return packed bytes +0xe64..+0xe67 } — the 32-bit value
// is returned in xmm0 (movd xmm0, edx).
float sub_1407dc350(unsigned char** functor) {
    std::uint32_t v = ReadPacked(Resolve(*functor) + 0xe64);
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}

// _M_invoke: [&ref](uint32 v) { write the four bytes +0xe64..+0xe67 }.
// The delegate pointer is re-read before every byte store; rax = the object.
void* sub_1407dc3a0(unsigned char*** functor, std::uint32_t* value) {
    std::uint32_t v = *value;
    unsigned char* obj = **functor;
    Resolve(obj)[0xe64] = static_cast<unsigned char>(v);
    Resolve(obj)[0xe65] = static_cast<unsigned char>(v >> 8);
    Resolve(obj)[0xe66] = static_cast<unsigned char>(v >> 16);
    Resolve(obj)[0xe67] = static_cast<unsigned char>(v >> 24);
    return obj;
}

// _M_invoke: hurt-sound lambda. functor[0] -> object, functor[1] -> object
// holding a std::function<?(unsigned*)> at +0x28 (manager +0x38, invoker +0x40).
std::uint64_t sub_1407dc410(unsigned char** functor) {
    std::uint32_t id = ReadPacked(Resolve(functor[0]) + 0x111c);
    if (id == 0) return 0;
    unsigned char* holder = functor[1];
    if (GB_FIELD(void*, holder, 0x38) == nullptr) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa5ba0(e, GB_GP(const char, 0x140cb5880));  // "hurt-sound retained parent resolver unavailable"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    std::uint32_t arg = id;
    using Invoke = std::uint64_t (*)(void*, std::uint32_t*);
    return GB_FIELD(Invoke, holder, 0x40)(holder + 0x28, &arg);
}

}  // namespace gt::audio

GB_HOOK(0x1407dc0a0, gt::audio::sub_1407dc0a0)
GB_HOOK(0x1407dc0c0, gt::audio::sub_1407dc0c0)
GB_HOOK(0x1407dc0e0, gt::audio::sub_1407dc0e0)
GB_HOOK(0x1407dc120, gt::audio::sub_1407dc120)
GB_HOOK(0x1407dc160, gt::audio::sub_1407dc160)
GB_HOOK(0x1407dc1a0, gt::audio::sub_1407dc1a0)
GB_HOOK(0x1407dc1e0, gt::audio::sub_1407dc1e0)
GB_HOOK(0x1407dc220, gt::audio::sub_1407dc220)
GB_HOOK(0x1407dc260, gt::audio::sub_1407dc260)
GB_HOOK(0x1407dc270, gt::audio::sub_1407dc270)
GB_HOOK(0x1407dc2b0, gt::audio::sub_1407dc2b0)
GB_HOOK(0x1407dc350, gt::audio::sub_1407dc350)
GB_HOOK(0x1407dc3a0, gt::audio::sub_1407dc3a0)
GB_HOOK(0x1407dc410, gt::audio::sub_1407dc410)
