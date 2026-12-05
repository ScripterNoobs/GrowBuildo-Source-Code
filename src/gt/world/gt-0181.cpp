// gt-0181 (batch index 180): NativeWorldView lambda std::function managers and
// invokers (ProcessCheckpointTile, Update, WithTextContext,
// ReceiveAvatarSettings, UpdateReceiver, ProcessAvatarSurface,
// ProcessAvatarTileEffects).  Lambda identities come from the RTTI typeinfo
// names referenced by each manager's "get type info" branch.  Translated from
// text/chunks/1402719f0.asm, objdump of out/base.exe and ida-full Hex-Rays.
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.  All managers return 0 (false).
//
// Closure / object layouts are not owned by a header yet; fields are reached
// with GB_FIELD at the observed offsets.
#include <cstdint>
#include <cstring>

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
[[noreturn]] void sub_140b99a80(const char* what);        // std::__throw_out_of_range

// original code
std::uint32_t sub_14073e870(const void* p);               // returns *(uint32_t*)p
void sub_1401ed840(void* self, float a, float b, void* p4);
}

namespace gt::world {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

inline void* TypeInfo(std::uint64_t va) { return GB_GP(char, va); }

// Locally stored functor of 8 bytes (op 2 copies one qword).
inline std::uint64_t LocalManager8(void** d, void** s, int op, void* ti) {
    if (op == 0) {
        *d = ti;
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        *d = *s;
    }
    return 0;
}

// Empty functor stored locally (op 2/3 do nothing).
inline std::uint64_t LocalManagerEmpty(void** d, void* s, int op, void* ti) {
    if (op == 0) {
        *d = ti;
        return 0;
    }
    if (op == 1) *d = s;
    return 0;
}

// Heap stored functor of N bytes.
template <std::uint64_t N>
inline std::uint64_t HeapManager(void** d, void** s, int op, void* ti) {
    if (op == 0) {
        *d = ti;
        return 0;
    }
    if (op == 1) {
        *d = *s;
    } else if (op == 2) {
        void* src = *s;
        void* p = sub_140af2030(N);
        std::memcpy(p, src, N);
        *d = p;
    } else if (op == 3) {
        void* p = *d;
        if (p != nullptr) sub_140af1ff0(p, N);
    }
    return 0;
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace

// 0x140275af0: 16-byte local functor; type info from the .refptr slot 0x140d06fb0.
std::uint64_t Lambda_d06fb0_Manager(void** d, void** s, int op) {
    if (op == 0) {
        *d = GB_G(void*, 0x140d06fb0);
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        std::memcpy(d, s, 16);
    }
    return 0;
}

// 0x140275b30: invoker returning (*functor) + 0x1960.
char* Invoke_275b30(char** d) { return *d + 0x1960; }

// 0x140275b40..0x140275c20: ProcessCheckpointTile::{lambda()#1..#4}
std::uint64_t CheckpointLambda1_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140c0f2e0)); }
std::uint64_t CheckpointLambda2_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140c0f2d0)); }
// 0x140275bc0 / 0x140275c10: invokers returning the captured pointer.
void* Invoke_275bc0(void** d) { return *d; }
std::uint64_t CheckpointLambda3_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140c0f2c0)); }
void* Invoke_275c10(void** d) { return *d; }
std::uint64_t CheckpointLambda4_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140c0f2b0)); }
// 0x140275c60: ProcessCheckpointTile::{lambda()#5} (empty)
std::uint64_t CheckpointLambda5_Manager(void** d, void* s, int op) { return LocalManagerEmpty(d, s, op, TypeInfo(0x140c0f2a0)); }
// 0x140275c90 / 0x140275cd0: ProcessCheckpointTile::{lambda(gt::WorldTileData&)#1,#2}
std::uint64_t CheckpointTileLambda1_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140c0f290)); }
std::uint64_t CheckpointTileLambda2_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140c0f280)); }
// 0x140275d10: empty functor; type info from the .refptr slot 0x140d07060.
std::uint64_t EmptyLambda_d07060_Manager(void** d, void* s, int op) {
    return LocalManagerEmpty(d, s, op, GB_G(void*, 0x140d07060));
}

// 0x140275d40: forwards the captured object and two floats (by reference).
void Invoke_275d40(void** d, const float* a, const float* b, void* p4) {
    sub_1401ed840(*d, *a, *b, p4);
}

// 0x140275d60: invoker of a heap closure {ctx, obj, out}.  Looks up
// obj's std::map<int,...> (header obj+0x148) by key obj+0x188; then the
// ctx std::map<int,...> (header ctx+0x1b18) by the found node's +0x48.
// Fills *out and returns out (nullptr when the first lookup fails).
void* Invoke_275d60(void*** d) {
    void** cl = *d;
    char* obj = static_cast<char*>(cl[1]);
    char* ctx = static_cast<char*>(cl[0]);
    char* node = F(char*, obj, 0x150);
    F(std::int32_t, ctx, 0x29c) += 1;
    if (node == nullptr) return nullptr;
    char* hdr = obj + 0x148;
    std::int32_t key = F(std::int32_t, obj, 0x188);
    char* y = hdr;
    do {
        char* left = F(char*, node, 0x10);
        char* right = F(char*, node, 0x18);
        if (key > F(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            y = node;
            node = left;
        }
    } while (node != nullptr);
    if (hdr == y || key < F(std::int32_t, y, 0x20)) return nullptr;

    char* n2 = F(char*, ctx, 0x1b20);
    char* out = static_cast<char*>(cl[2]);
    std::int32_t key2 = F(std::int32_t, y, 0x48);
    std::uint32_t v0, v1, v2, v3;
    std::uint16_t w;
    std::uint32_t e;
    std::uint8_t b;
    char* p = nullptr;
    if (n2 != nullptr) {
        char* hdr2 = ctx + 0x1b18;
        char* y2 = hdr2;
        do {
            char* left = F(char*, n2, 0x10);
            char* right = F(char*, n2, 0x18);
            if (key2 > F(std::int32_t, n2, 0x20)) {
                n2 = right;
            } else {
                y2 = n2;
                n2 = left;
            }
        } while (n2 != nullptr);
        if (hdr2 != y2 && key2 >= F(std::int32_t, y2, 0x20)) {
            p = F(char*, F(char*, y2, 0x28), 0x12b8);
        }
    }
    if (p != nullptr) {
        v0 = F(std::uint32_t, p, 0x4);
        v1 = F(std::uint32_t, p, 0x8);
        v2 = sub_14073e870(p + 0xc);
        v3 = sub_14073e870(p + 0x10);
        w = F(std::uint16_t, p, 0x11d);
        e = sub_14073e870(p + 0x12c);
        b = F(std::uint8_t, p, 0x1054);
    } else {
        v0 = F(std::uint32_t, y, 0x50);
        v1 = F(std::uint32_t, y, 0x54);
        v2 = F(std::uint32_t, y, 0x58);
        v3 = F(std::uint32_t, y, 0x5c);
        w = F(std::uint16_t, y, 0xa2);
        e = F(std::uint32_t, y, 0xb8);
        b = F(std::uint8_t, y, 0x2f2);
    }
    F(char*, out, 0x0) = y + 0x28;
    F(std::int32_t, out, 0x8) = key2;
    F(std::uint16_t, out, 0x1c) = w;
    F(std::uint32_t, out, 0x20) = e;
    F(std::uint8_t, out, 0x24) = b;
    F(std::uint32_t, out, 0xc) = v0;
    F(std::uint32_t, out, 0x10) = v1;
    F(std::uint32_t, out, 0x14) = v2;
    F(std::uint32_t, out, 0x18) = v3;
    return out;
}

// Heap-stored closures.
// 0x140275f30: Update::{lambda()#6}
std::uint64_t UpdateLambda6_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f8e8)); }
// 0x140275fc0: WithTextContext::{lambda()#6}
std::uint64_t WithTextContextLambda6_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f6e8)); }
// 0x140276050: ReceiveAvatarSettings::{lambda(unsigned int, std::string const&)#1}
std::uint64_t ReceiveAvatarSettingsLambdaStr_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f648)); }
// 0x1402760e0: ReceiveAvatarSettings::{lambda(u64,u32,float x5,int)#1}
std::uint64_t ReceiveAvatarSettingsLambda8_Manager(void** d, void** s, int op) { return HeapManager<0x28>(d, s, op, TypeInfo(0x140c0f618)); }
// 0x140276180: UpdateReceiver::{lambda()#3}
std::uint64_t UpdateReceiverLambda3_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f5c8)); }
// 0x140276210..0x1402764e0: UpdateReceiver::{lambda(NetAvatar&)#3..#7}, {lambda(NetAvatar&,WorldTileData&)#1}
std::uint64_t UpdateReceiverAvatar3_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f5a8)); }
std::uint64_t UpdateReceiverAvatar4_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f598)); }
std::uint64_t UpdateReceiverAvatar5_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f588)); }
std::uint64_t UpdateReceiverAvatar6_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f578)); }
std::uint64_t UpdateReceiverAvatar7_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f568)); }
std::uint64_t UpdateReceiverAvatarTile1_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f558)); }
// 0x140276570: {lambda(NetAvatar&,WorldTileData&)#2}
std::uint64_t UpdateReceiverAvatarTile2_Manager(void** d, void** s, int op) { return HeapManager<0x28>(d, s, op, TypeInfo(0x140c0f548)); }
// 0x140276610: {lambda(NetAvatar&,WorldTileData&,int)#1}
std::uint64_t UpdateReceiverAvatarTileInt1_Manager(void** d, void** s, int op) { return HeapManager<0x28>(d, s, op, TypeInfo(0x140c0f538)); }
// 0x1402766b0: {lambda(NetAvatar&,int,int,int)#1}
std::uint64_t UpdateReceiverAvatarInt3_Manager(void** d, void** s, int op) { return HeapManager<0x28>(d, s, op, TypeInfo(0x140c0f528)); }
// 0x140276750: {lambda(NetAvatar&)#8}
std::uint64_t UpdateReceiverAvatar8_Manager(void** d, void** s, int op) { return HeapManager<0x28>(d, s, op, TypeInfo(0x140c0f518)); }
// 0x1402767f0: {lambda(NetAvatar&)#9}
std::uint64_t UpdateReceiverAvatar9_Manager(void** d, void** s, int op) { return HeapManager<0x20>(d, s, op, TypeInfo(0x140c0f508)); }
// 0x140276880: {lambda(NetAvatar&)#10}
std::uint64_t UpdateReceiverAvatar10_Manager(void** d, void** s, int op) { return HeapManager<0x28>(d, s, op, TypeInfo(0x140c0f4e0)); }
// 0x140276920: {lambda(NetAvatar&,std::string const&)#1}
std::uint64_t UpdateReceiverAvatarStr1_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f4d0)); }
// 0x1402769b0: {lambda(NetAvatar&,UpdatePacket&,unsigned char,UpdatePacket&)#1}
std::uint64_t UpdateReceiverAvatarPacket1_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f490)); }
// 0x140276a40: ProcessAvatarSurface::{lambda(unsigned int, std::string const&)#1}
std::uint64_t ProcessAvatarSurfaceLambda1_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f3a0)); }
// 0x140276ad0: ProcessAvatarTileEffects::{lambda(NetAvatarConstructOwner&,WorldTileData&)#1}
std::uint64_t ProcessAvatarTileEffectsLambda1_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140c0f380)); }

// 0x140276b60: std::map<unsigned, T*>::at on (*functor)+0x338 with key
// (*a3) * 0x15c + a2->+0x48 (32-bit arithmetic).
void* Invoke_276b60(char** d, char* a2, const std::int32_t* a3) {
    char* self = *d;
    char* node = F(char*, self, 0x340);
    if (node != nullptr) {
        std::uint32_t key = static_cast<std::uint32_t>(*a3 * 0x15c) + F(std::uint32_t, a2, 0x48);
        char* hdr = self + 0x338;
        char* y = hdr;
        do {
            char* left = F(char*, node, 0x10);
            char* right = F(char*, node, 0x18);
            if (F(std::uint32_t, node, 0x20) >= key) {
                y = node;
                node = left;
            } else {
                node = right;
            }
        } while (node != nullptr);
        if (y != hdr && key >= F(std::uint32_t, y, 0x20)) return F(void*, y, 0x28);
    }
    sub_140b99a80(GB_GP(const char, 0x140c0a960));  // "map::at"
}

namespace {
// std::map<int, T*>::at on the ctx map (header ctx+0x1b18).
inline char* CtxMapAt(char* ctx, std::int32_t key) {
    char* node = F(char*, ctx, 0x1b20);
    if (node != nullptr) {
        char* hdr = ctx + 0x1b18;
        char* y = hdr;
        do {
            char* left = F(char*, node, 0x10);
            char* right = F(char*, node, 0x18);
            if (key <= F(std::int32_t, node, 0x20)) {
                y = node;
                node = left;
            } else {
                node = right;
            }
        } while (node != nullptr);
        if (hdr != y && key >= F(std::int32_t, y, 0x20)) return F(char*, y, 0x28);
    }
    sub_140b99a80(GB_GP(const char, 0x140c0a960));  // "map::at"
}
}  // namespace

// 0x140276bf0: map.at(a2->+0x20)->+0x12b8: packs (+0x100 << 32) | byte +0x12c.
std::uint64_t Invoke_276bf0(char** d, char* a2) {
    char* v = CtxMapAt(*d, F(std::int32_t, a2, 0x20));
    char* p = F(char*, v, 0x12b8);
    std::uint64_t hi = F(std::uint32_t, p, 0x100);
    std::uint64_t lo = F(std::uint8_t, p, 0x12c);
    return (hi << 32) | lo;
}

// 0x140276c80: a2->+0x10 == nullptr -> nullptr; else map.at(it->+0x20)->+0x12b8.
void* Invoke_276c80(char** d, char* a2) {
    char* c = F(char*, a2, 0x10);
    if (c == nullptr) return nullptr;
    char* v = CtxMapAt(*d, F(std::int32_t, c, 0x20));
    return F(void*, v, 0x12b8);
}

// 0x140276d10: checks the packet sender's bound actor id (bytes +0x111c..f
// of the owner, or of its +0x1200 override) against *a2; returns closure[0].
void* Invoke_276d10(void*** d, const std::int32_t* a2) {
    void** cl = *d;
    char* a = F(char*, static_cast<char*>(cl[2]), 0x1470);
    char* p = F(char*, a, 0x1200);
    if (p == nullptr) p = a;
    std::uint32_t id = static_cast<std::uint32_t>(F(std::uint8_t, p, 0x111d)) << 8;
    id |= static_cast<std::uint32_t>(F(std::uint8_t, p, 0x111e)) << 16;
    id |= F(std::uint8_t, p, 0x111c);
    id |= static_cast<std::uint32_t>(F(std::uint8_t, p, 0x111f)) << 24;
    if (static_cast<std::uint32_t>(*a2) == id) return cl[0];
    // "packet sender lacks bound actor owner"
    ThrowLogicError(GB_GP(const char, 0x140c0a968));
}

// 0x140276dc0: if (*closure[0])->+0x12c8 exists and closure[1]->+0xf4 == *a2,
// sets its byte +0x83 to 1; otherwise throws.
void* Invoke_276dc0(void*** d, const std::int32_t* a2) {
    std::int32_t v = *a2;
    void** cl = *d;
    char* obj = F(char*, static_cast<char*>(cl[0]), 0x12c8);
    if (obj != nullptr && F(std::int32_t, static_cast<char*>(cl[1]), 0xf4) == v) {
        F(std::uint8_t, obj, 0x83) = 1;
        return obj;
    }
    // "surface packet sender owner unavailable"
    ThrowLogicError(GB_GP(const char, 0x140c0a990));
}

}  // namespace gt::world

GB_HOOK(0x140275af0, gt::world::Lambda_d06fb0_Manager)
GB_HOOK(0x140275b30, gt::world::Invoke_275b30)
GB_HOOK(0x140275b40, gt::world::CheckpointLambda1_Manager)
GB_HOOK(0x140275b80, gt::world::CheckpointLambda2_Manager)
GB_HOOK(0x140275bc0, gt::world::Invoke_275bc0)
GB_HOOK(0x140275bd0, gt::world::CheckpointLambda3_Manager)
GB_HOOK(0x140275c10, gt::world::Invoke_275c10)
GB_HOOK(0x140275c20, gt::world::CheckpointLambda4_Manager)
GB_HOOK(0x140275c60, gt::world::CheckpointLambda5_Manager)
GB_HOOK(0x140275c90, gt::world::CheckpointTileLambda1_Manager)
GB_HOOK(0x140275cd0, gt::world::CheckpointTileLambda2_Manager)
GB_HOOK(0x140275d10, gt::world::EmptyLambda_d07060_Manager)
GB_HOOK(0x140275d40, gt::world::Invoke_275d40)
GB_HOOK(0x140275d60, gt::world::Invoke_275d60)
GB_HOOK(0x140275f30, gt::world::UpdateLambda6_Manager)
GB_HOOK(0x140275fc0, gt::world::WithTextContextLambda6_Manager)
GB_HOOK(0x140276050, gt::world::ReceiveAvatarSettingsLambdaStr_Manager)
GB_HOOK(0x1402760e0, gt::world::ReceiveAvatarSettingsLambda8_Manager)
GB_HOOK(0x140276180, gt::world::UpdateReceiverLambda3_Manager)
GB_HOOK(0x140276210, gt::world::UpdateReceiverAvatar3_Manager)
GB_HOOK(0x1402762a0, gt::world::UpdateReceiverAvatar4_Manager)
GB_HOOK(0x140276330, gt::world::UpdateReceiverAvatar5_Manager)
GB_HOOK(0x1402763c0, gt::world::UpdateReceiverAvatar6_Manager)
GB_HOOK(0x140276450, gt::world::UpdateReceiverAvatar7_Manager)
GB_HOOK(0x1402764e0, gt::world::UpdateReceiverAvatarTile1_Manager)
GB_HOOK(0x140276570, gt::world::UpdateReceiverAvatarTile2_Manager)
GB_HOOK(0x140276610, gt::world::UpdateReceiverAvatarTileInt1_Manager)
GB_HOOK(0x1402766b0, gt::world::UpdateReceiverAvatarInt3_Manager)
GB_HOOK(0x140276750, gt::world::UpdateReceiverAvatar8_Manager)
GB_HOOK(0x1402767f0, gt::world::UpdateReceiverAvatar9_Manager)
GB_HOOK(0x140276880, gt::world::UpdateReceiverAvatar10_Manager)
GB_HOOK(0x140276920, gt::world::UpdateReceiverAvatarStr1_Manager)
GB_HOOK(0x1402769b0, gt::world::UpdateReceiverAvatarPacket1_Manager)
GB_HOOK(0x140276a40, gt::world::ProcessAvatarSurfaceLambda1_Manager)
GB_HOOK(0x140276ad0, gt::world::ProcessAvatarTileEffectsLambda1_Manager)
GB_HOOK(0x140276b60, gt::world::Invoke_276b60)
GB_HOOK(0x140276bf0, gt::world::Invoke_276bf0)
GB_HOOK(0x140276c80, gt::world::Invoke_276c80)
GB_HOOK(0x140276d10, gt::world::Invoke_276d10)
GB_HOOK(0x140276dc0, gt::world::Invoke_276dc0)
