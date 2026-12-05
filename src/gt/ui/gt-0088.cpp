// Batch gt-0088 (index 87): std::function managers / invokers of lambdas in
// NativeConnectMenu::CheckLoadedItemFiles, CheckItemCache, StartNextAsset and
// ZoomMenusToDefaultSizes (names from the RTTI typeinfo referenced in the
// manager "get type info" branch).  Translated from
// text/chunks/140169ef0.asm (lines 8510..9130) and ida-full Hex-Rays output.
//
// std::function manager ops (GCC): 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.  All functors here are stored locally
// in _Any_data and trivially copyable, so destroy is a no-op.  Some managers
// read the typeinfo pointer from a .refptr slot (mov rax,[rel slot]) instead of
// forming it with lea; those read the slot with GB_G like the original.
//
// The captured NativeConnectMenu* (first word of the functor) is not owned by a
// struct header yet; its fields are reached by byte offset:
//   layout: NativeConnectMenu +0x890 (ptr), +0x970 (u8), +0xf48 (ptr),
//           +0x1308 (u32), +0x13b8 (u8)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::ui {
namespace {

inline void* TypeInfo(std::uint64_t va) { return GB_GP(char, va); }

inline const std::uint8_t* Bytes(const void* p) { return static_cast<const std::uint8_t*>(p); }

// Locally stored empty functor: clone is a no-op.
inline std::uint64_t ManagerEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// Locally stored trivially copyable 8-byte functor.
inline std::uint64_t Manager8(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Locally stored trivially copyable 16-byte functor (movdqu/movups clone).
inline std::uint64_t Manager16(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

}  // namespace

// --- NativeConnectMenu::CheckLoadedItemFiles / CheckItemCache -------------
// 0x140172690: CheckLoadedItemFiles()::{lambda(std::string const&)#1}
std::uint64_t CheckLoadedItemFiles_LambdaStr1_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be59f8)); }
// 0x1401726c0: CheckItemCache()::{lambda(std::string const&)#1}
std::uint64_t CheckItemCache_LambdaStr1_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be59e8)); }

// 0x1401726f0: invoker of a lambda capturing the menu.
std::uint32_t sub_1401726f0(void** functor) {
    const std::uint8_t* menu = Bytes(*functor);
    if (menu[0x13b8] != 0) return 0;
    void* const* p = *reinterpret_cast<void* const* const*>(menu + 0x890);
    if (p != nullptr) {
        const std::uint8_t* q = Bytes(*p);
        if (q[0x22b] != 0 && q[0x228] != 0) return 0;
    }
    return *reinterpret_cast<const std::uint32_t*>(menu + 0x1308);
}

// 0x140172730: CheckItemCache()::{lambda()#1}
std::uint64_t CheckItemCache_Lambda1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be59d8)); }
// 0x140172770: CheckItemCache()::{lambda(std::string const&)#2}
std::uint64_t CheckItemCache_LambdaStr2_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be59c8)); }
// 0x1401727b0: typeinfo via .refptr 0x140d07390
std::uint64_t sub_1401727b0(void** d, void** s, int op) { return Manager8(d, s, op, GB_G(void*, 0x140d07390)); }
// 0x1401727f0: CheckItemCache()::{lambda(unsigned int,unsigned int)#1}
std::uint64_t CheckItemCache_LambdaUU1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be59b8)); }
// 0x140172830: CheckItemCache()::{lambda(unsigned int,bool)#1} (16 bytes)
std::uint64_t CheckItemCache_LambdaUB1_Manager(void** d, void* s, int op) { return Manager16(d, s, op, TypeInfo(0x140be59a8)); }
// 0x140172870: CheckItemCache()::{lambda()#2}
std::uint64_t CheckItemCache_Lambda2_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5998)); }

// 0x1401728b0: invoker: captured menu's +0xf48 pointer is non-null.
std::uint64_t sub_1401728b0(void** functor) {  // setnz; movzx eax,al
    return *reinterpret_cast<void* const*>(Bytes(*functor) + 0xf48) != nullptr ? 1 : 0;
}

// 0x1401728d0: CheckItemCache()::{lambda()#3}
std::uint64_t CheckItemCache_Lambda3_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5988)); }
// 0x140172910: typeinfo via .refptr 0x140d073b0
std::uint64_t sub_140172910(void** d, void** s, int op) { return Manager8(d, s, op, GB_G(void*, 0x140d073b0)); }
// 0x140172950: CheckItemCache()::{lambda()#4}
std::uint64_t CheckItemCache_Lambda4_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be5978)); }
// 0x140172980: CheckItemCache()::{lambda()#5}
std::uint64_t CheckItemCache_Lambda5_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5968)); }
// 0x1401729c0: empty functor, typeinfo via .refptr 0x140d073a0
std::uint64_t sub_1401729c0(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_G(void*, 0x140d073a0)); }
// 0x1401729f0: CheckItemCache()::{lambda(unsigned int)#1}
std::uint64_t CheckItemCache_LambdaU1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5958)); }

// 0x140172a30: invoker: captured menu's byte at +0x970.
std::uint32_t sub_140172a30(void** functor) {  // movzx eax,byte
    return Bytes(*functor)[0x970];
}

// --- NativeConnectMenu::StartNextAsset ------------------------------------
// 0x140172a40: StartNextAsset()::{lambda()#1}
std::uint64_t StartNextAsset_Lambda1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5948)); }
// 0x140172a80: StartNextAsset()::{lambda()#2}
std::uint64_t StartNextAsset_Lambda2_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5938)); }
// 0x140172ac0: StartNextAsset() lambda (typeinfo 0x140be5928)
std::uint64_t StartNextAsset_Lambda_be5928_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5928)); }
// 0x140172b00: StartNextAsset()::{lambda(std::string const&)#2}
std::uint64_t StartNextAsset_LambdaStr2_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be5918)); }
// 0x140172b30: StartNextAsset()::{lambda()#3}
std::uint64_t StartNextAsset_Lambda3_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be5908)); }
// 0x140172b70: StartNextAsset()::{lambda(unsigned long long)#1}
std::uint64_t StartNextAsset_LambdaU64_1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be58f8)); }
// 0x140172bb0: StartNextAsset()::{lambda()#4}
std::uint64_t StartNextAsset_Lambda4_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be58e8)); }
// 0x140172bf0: StartNextAsset()::{lambda(std::string const&)#3}
std::uint64_t StartNextAsset_LambdaStr3_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be58d8)); }
// 0x140172c20: StartNextAsset()::{lambda(std::string const&)#4}
std::uint64_t StartNextAsset_LambdaStr4_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be58c8)); }
// 0x140172c50: empty functor, typeinfo via .refptr 0x140d07400
std::uint64_t sub_140172c50(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_G(void*, 0x140d07400)); }
// 0x140172c80: StartNextAsset()::{lambda(std::string const&)#5}::operator()(std::string const&) const::{lambda(std::string const&)#1}
std::uint64_t StartNextAsset_LambdaStr5_Inner1_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be58b8)); }
// 0x140172cb0: StartNextAsset()::{lambda(std::string const&)#5}
std::uint64_t StartNextAsset_LambdaStr5_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TypeInfo(0x140be58a8)); }
// 0x140172cf0: typeinfo via .refptr 0x140d073f0
std::uint64_t sub_140172cf0(void** d, void** s, int op) { return Manager8(d, s, op, GB_G(void*, 0x140d073f0)); }

// 0x140172d30: invoker returning true.
std::uint64_t sub_140172d30() { return 1; }

// --- NativeConnectMenu::ZoomMenusToDefaultSizes(bool,bool,NativeInventoryMenu*)
// 0x140172d40: {lambda()#1}
std::uint64_t ZoomMenus_Lambda1_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be5898)); }
// 0x140172d70: {lambda(unsigned long long,std::string const&)#1} (16 bytes)
std::uint64_t ZoomMenus_LambdaU64Str1_Manager(void** d, void* s, int op) { return Manager16(d, s, op, TypeInfo(0x140be5888)); }
// 0x140172db0: {lambda(unsigned long long)#1}
std::uint64_t ZoomMenus_LambdaU64_1_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be5878)); }

// 0x140172de0: empty invoker (nullsub_314).
void nullsub_314() {}

// 0x140172df0: {lambda()#2}
std::uint64_t ZoomMenus_Lambda2_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be5868)); }
// 0x140172e20: 16-byte functor, typeinfo via .refptr 0x140d074f0
std::uint64_t sub_140172e20(void** d, void* s, int op) { return Manager16(d, s, op, GB_G(void*, 0x140d074f0)); }
// 0x140172e60: typeinfo via .refptr 0x140d074e0
std::uint64_t sub_140172e60(void** d, void** s, int op) { return Manager8(d, s, op, GB_G(void*, 0x140d074e0)); }

// 0x140172ea0: invoker: (float) of the int the .refptr slot 0x140d099b0 points at.
float sub_140172ea0() {
    return static_cast<float>(*GB_G(const std::int32_t*, 0x140d099b0));
}

// 0x140172eb0: {lambda()#3}
std::uint64_t ZoomMenus_Lambda3_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TypeInfo(0x140be5858)); }

}  // namespace gt::ui

GB_HOOK(0x140172690, gt::ui::CheckLoadedItemFiles_LambdaStr1_Manager)
GB_HOOK(0x1401726c0, gt::ui::CheckItemCache_LambdaStr1_Manager)
GB_HOOK(0x1401726f0, gt::ui::sub_1401726f0)
GB_HOOK(0x140172730, gt::ui::CheckItemCache_Lambda1_Manager)
GB_HOOK(0x140172770, gt::ui::CheckItemCache_LambdaStr2_Manager)
GB_HOOK(0x1401727b0, gt::ui::sub_1401727b0)
GB_HOOK(0x1401727f0, gt::ui::CheckItemCache_LambdaUU1_Manager)
GB_HOOK(0x140172830, gt::ui::CheckItemCache_LambdaUB1_Manager)
GB_HOOK(0x140172870, gt::ui::CheckItemCache_Lambda2_Manager)
GB_HOOK(0x1401728b0, gt::ui::sub_1401728b0)
GB_HOOK(0x1401728d0, gt::ui::CheckItemCache_Lambda3_Manager)
GB_HOOK(0x140172910, gt::ui::sub_140172910)
GB_HOOK(0x140172950, gt::ui::CheckItemCache_Lambda4_Manager)
GB_HOOK(0x140172980, gt::ui::CheckItemCache_Lambda5_Manager)
GB_HOOK(0x1401729c0, gt::ui::sub_1401729c0)
GB_HOOK(0x1401729f0, gt::ui::CheckItemCache_LambdaU1_Manager)
GB_HOOK(0x140172a30, gt::ui::sub_140172a30)
GB_HOOK(0x140172a40, gt::ui::StartNextAsset_Lambda1_Manager)
GB_HOOK(0x140172a80, gt::ui::StartNextAsset_Lambda2_Manager)
GB_HOOK(0x140172ac0, gt::ui::StartNextAsset_Lambda_be5928_Manager)
GB_HOOK(0x140172b00, gt::ui::StartNextAsset_LambdaStr2_Manager)
GB_HOOK(0x140172b30, gt::ui::StartNextAsset_Lambda3_Manager)
GB_HOOK(0x140172b70, gt::ui::StartNextAsset_LambdaU64_1_Manager)
GB_HOOK(0x140172bb0, gt::ui::StartNextAsset_Lambda4_Manager)
GB_HOOK(0x140172bf0, gt::ui::StartNextAsset_LambdaStr3_Manager)
GB_HOOK(0x140172c20, gt::ui::StartNextAsset_LambdaStr4_Manager)
GB_HOOK(0x140172c50, gt::ui::sub_140172c50)
GB_HOOK(0x140172c80, gt::ui::StartNextAsset_LambdaStr5_Inner1_Manager)
GB_HOOK(0x140172cb0, gt::ui::StartNextAsset_LambdaStr5_Manager)
GB_HOOK(0x140172cf0, gt::ui::sub_140172cf0)
GB_HOOK(0x140172d30, gt::ui::sub_140172d30)
GB_HOOK(0x140172d40, gt::ui::ZoomMenus_Lambda1_Manager)
GB_HOOK(0x140172d70, gt::ui::ZoomMenus_LambdaU64Str1_Manager)
GB_HOOK(0x140172db0, gt::ui::ZoomMenus_LambdaU64_1_Manager)
// 0x140172de0 not hooked: 1-byte entry (ret) directly followed by the next function.
GB_HOOK(0x140172df0, gt::ui::ZoomMenus_Lambda2_Manager)
GB_HOOK(0x140172e20, gt::ui::sub_140172e20)
GB_HOOK(0x140172e60, gt::ui::sub_140172e60)
GB_HOOK(0x140172ea0, gt::ui::sub_140172ea0)
GB_HOOK(0x140172eb0, gt::ui::ZoomMenus_Lambda3_Manager)
