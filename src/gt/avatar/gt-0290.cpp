// Batch gt-0290 (index 289): gt-app functions at 0x140428950..0x1404290e0
// (avatar / players / pets).  std::function _M_manager / _M_invoker bodies of
// lambdas created in NativeWorldView::DrawPetBattlesUnguarded,
// NativeWorldView::VerifyPetBattleRender, NativeWorldView::VerifyBattleHUD,
// App::OnBetaSwitch and App::VerifyPetBattleNetwork (lambda types identified from
// the typeinfo objects the managers return).  Translated from the assembly
// (rebuild-asm/text/chunks/1404231c0.asm, lines 4504..5100), cross-checked with
// Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::avatar {

namespace {

// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor (8-byte functor
// stored locally); op 3 __destroy_functor does nothing.  Always returns false
// (xor eax,eax).
inline std::uint32_t ManagerLocal8(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Same, 16-byte functor stored locally (movdqu/movups clone).
inline std::uint32_t ManagerLocal16(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

// Empty (captureless) functor: only ops 0 and 1 do anything.
inline std::uint32_t ManagerEmpty(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

}  // namespace

// ---- NativeWorldView::DrawPetBattlesUnguarded(...)::{lambda(PetRenderer&,...)#1} inner lambdas

// _M_invoker: float lambda(void) returning captured_object->+0x13fc
float Invoker_140428950(void** functor) {
    return F<float>(*functor, 0x13fc);
}

// _M_manager: ...DrawPetBattlesUnguarded...{lambda()#8}
std::uint32_t Manager_140428960(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c523a0));
}

// _M_manager: ...DrawPetBattlesUnguarded...{lambda()#9}
std::uint32_t Manager_1404289a0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52390));
}

// _M_manager: ...DrawPetBattlesUnguarded...{lambda(gt::PetRendererLine const&)#1}
std::uint32_t Manager_1404289e0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52380));
}

// ---- NativeWorldView::VerifyPetBattleRender(gt::WorldState&, gt::ItemDatabase const&, gt::PlayerItems const&)

// _M_invoker: lambda returning the captured pointer
void* Invoker_140428a10(void** functor) {
    return *functor;
}

// _M_manager: VerifyPetBattleRender::{lambda()#1}
std::uint32_t Manager_140428a20(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52370));
}

// _M_invoker: lambda returning the captured pointer
void* Invoker_140428a60(void** functor) {
    return *functor;
}

// _M_manager: VerifyPetBattleRender::{lambda()#2}
std::uint32_t Manager_140428a70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52360));
}

// _M_invoker: lambda(int key): std::map<int, T*> at captured+0x1b18 (header;
// root at +0x1b20); lower_bound(key) and, if found, return found->second->+0x12b8.
// Not found returns the value left in rax (0 on every not-found path).
std::uint64_t Invoker_140428ab0(void** functor, const std::int32_t* key) {
    char* owner = static_cast<char*>(*functor);
    char* node = F<char*>(owner, 0x1b20);
    if (node == nullptr) return 0;
    char* header = owner + 0x1b18;
    const std::int32_t k = *key;
    char* best = header;
    do {
        char* left = F<char*>(node, 0x10);
        char* right = F<char*>(node, 0x18);
        if (k > F<std::int32_t>(node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == best) return 0;
    if (k < F<std::int32_t>(best, 0x20)) return 0;
    return F<std::uint64_t>(F<char*>(best, 0x28), 0x12b8);
}

// _M_manager: VerifyPetBattleRender::{lambda(int)#1}
std::uint32_t Manager_140428b20(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52350));
}

// _M_manager: VerifyPetBattleRender::{lambda(int, unsigned int)#1}
std::uint32_t Manager_140428b60(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52340));
}

// _M_manager: VerifyPetBattleRender::{lambda(int)#2} (16-byte functor)
std::uint32_t Manager_140428ba0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal16(dest, src, op, GB_GP(void, 0x140c52330));
}

// _M_manager: VerifyPetBattleRender::{lambda(float, float, std::string const&)#1}
std::uint32_t Manager_140428be0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c522e0));
}

// _M_invoker: ++*captured_counter
std::int32_t* Invoker_140428c20(void** functor) {
    std::int32_t* counter = static_cast<std::int32_t*>(*functor);
    *counter += 1;
    return counter;
}

// _M_manager: VerifyPetBattleRender::{lambda(unsigned int, std::string const&, int, unsigned int)#1}
std::uint32_t Manager_140428c30(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c522d0));
}

// _M_manager: VerifyPetBattleRender::{lambda()#5}
std::uint32_t Manager_140428c70(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c522c0));
}

// _M_manager: VerifyPetBattleRender::{lambda(unsigned int)#1}
std::uint32_t Manager_140428ca0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c522b0));
}

// _M_manager: VerifyPetBattleRender::{lambda()#6}
std::uint32_t Manager_140428cd0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c522a0));
}

// _M_manager: VerifyPetBattleRender::{lambda()#7}
std::uint32_t Manager_140428d00(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52290));
}

// _M_invoker: ++*captured_counter
std::int32_t* Invoker_140428d30(void** functor) {
    std::int32_t* counter = static_cast<std::int32_t*>(*functor);
    *counter += 1;
    return counter;
}

// _M_manager: VerifyPetBattleRender::{lambda(bool)#1}
std::uint32_t Manager_140428d40(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52280));
}

// _M_invoker: empty lambda body
void Invoker_140428d80() {}

// _M_manager: VerifyPetBattleRender::{lambda(unsigned char)#1}
std::uint32_t Manager_140428d90(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52270));
}

// ---- NativeWorldView::VerifyBattleHUD()

// _M_invoker: empty lambda body
void Invoker_140428dc0() {}

// _M_manager: VerifyBattleHUD::{lambda(std::string const&, int)#1}
std::uint32_t Manager_140428dd0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52260));
}

// _M_invoker: empty lambda body
void Invoker_140428e00() {}

// _M_manager: VerifyBattleHUD::{lambda()#1}
std::uint32_t Manager_140428e10(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52250));
}

// _M_manager: VerifyBattleHUD::{lambda()#2}
std::uint32_t Manager_140428e40(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52240));
}

// ---- App::OnBetaSwitch(bool, gt::CommandVariant&)

// _M_manager: OnBetaSwitch::{lambda(int, std::string const&, int, int)#1}
std::uint32_t Manager_140428e80(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52230));
}

// _M_manager: OnBetaSwitch::{lambda()#2}
std::uint32_t Manager_140428eb0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52200));
}

// _M_manager: OnBetaSwitch::{lambda(std::string const&)#1}
std::uint32_t Manager_140428ee0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52220));
}

// _M_manager: OnBetaSwitch::{lambda()#1}
std::uint32_t Manager_140428f20(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c52210));
}

// _M_invoker: empty lambda body
void Invoker_140428f60() {}

// _M_manager: OnBetaSwitch::{lambda(std::string const&)#2}
std::uint32_t Manager_140428f70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c521f0));
}

// _M_manager: OnBetaSwitch::{lambda(unsigned long long)#1}
std::uint32_t Manager_140428fb0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c521e0));
}

// _M_manager: OnBetaSwitch::{lambda(bool)#1}
std::uint32_t Manager_140428ff0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c521d0));
}

// _M_manager: OnBetaSwitch::{lambda()#3}
std::uint32_t Manager_140429030(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c521c0));
}

// _M_manager: OnBetaSwitch::{lambda(unsigned long long)#2}
std::uint32_t Manager_140429070(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140c521b0));
}

// ---- App::VerifyPetBattleNetwork()

// _M_manager: VerifyPetBattleNetwork::{lambda(unsigned int, int, int, int)#1}
std::uint32_t Manager_1404290b0(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52180));
}

// _M_invoker: VerifyPetBattleNetwork::{lambda(unsigned int, int, int, int)#1}
// slot = *a (unsigned, must be <= 3); record at 0x140def448 + slot*16:
// {+0 = *b, +4 = *c, +8 = *d, +0xc += 1}.  rax = (slot+4)*16 or slot.
std::uint64_t Invoker_1404290e0(void* /*functor*/, const std::uint32_t* a, const std::int32_t* b,
                                const std::int32_t* c, const std::int32_t* d) {
    std::uint64_t r = *a;
    if (static_cast<std::uint32_t>(r) > 3) return r;
    const std::int32_t vc = *c;
    r = (r + 4) << 4;
    const std::int32_t vb = *b;
    const std::int32_t vd = *d;
    char* rec = GB_GP(char, 0x140def408) + r;
    F<std::int32_t>(rec, 0xc) += 1;
    F<std::int32_t>(rec, 0x8) = vd;
    F<std::int32_t>(rec, 0x0) = vb;
    F<std::int32_t>(rec, 0x4) = vc;
    return r;
}

}  // namespace gt::avatar

GB_HOOK(0x140428950, gt::avatar::Invoker_140428950)
GB_HOOK(0x140428960, gt::avatar::Manager_140428960)
GB_HOOK(0x1404289a0, gt::avatar::Manager_1404289a0)
GB_HOOK(0x1404289e0, gt::avatar::Manager_1404289e0)
GB_HOOK(0x140428a10, gt::avatar::Invoker_140428a10)
GB_HOOK(0x140428a20, gt::avatar::Manager_140428a20)
GB_HOOK(0x140428a60, gt::avatar::Invoker_140428a60)
GB_HOOK(0x140428a70, gt::avatar::Manager_140428a70)
GB_HOOK(0x140428ab0, gt::avatar::Invoker_140428ab0)
GB_HOOK(0x140428b20, gt::avatar::Manager_140428b20)
GB_HOOK(0x140428b60, gt::avatar::Manager_140428b60)
GB_HOOK(0x140428ba0, gt::avatar::Manager_140428ba0)
GB_HOOK(0x140428be0, gt::avatar::Manager_140428be0)
GB_HOOK(0x140428c20, gt::avatar::Invoker_140428c20)
GB_HOOK(0x140428c30, gt::avatar::Manager_140428c30)
GB_HOOK(0x140428c70, gt::avatar::Manager_140428c70)
GB_HOOK(0x140428ca0, gt::avatar::Manager_140428ca0)
GB_HOOK(0x140428cd0, gt::avatar::Manager_140428cd0)
GB_HOOK(0x140428d00, gt::avatar::Manager_140428d00)
GB_HOOK(0x140428d30, gt::avatar::Invoker_140428d30)
GB_HOOK(0x140428d40, gt::avatar::Manager_140428d40)
// not hooked: 1-byte entry (ret), cannot patch
// GB_HOOK(0x140428d80, gt::avatar::Invoker_140428d80)
GB_HOOK(0x140428d90, gt::avatar::Manager_140428d90)
// not hooked: 1-byte entry (ret), cannot patch
// GB_HOOK(0x140428dc0, gt::avatar::Invoker_140428dc0)
GB_HOOK(0x140428dd0, gt::avatar::Manager_140428dd0)
// not hooked: 1-byte entry (ret), cannot patch
// GB_HOOK(0x140428e00, gt::avatar::Invoker_140428e00)
GB_HOOK(0x140428e10, gt::avatar::Manager_140428e10)
GB_HOOK(0x140428e40, gt::avatar::Manager_140428e40)
GB_HOOK(0x140428e80, gt::avatar::Manager_140428e80)
GB_HOOK(0x140428eb0, gt::avatar::Manager_140428eb0)
GB_HOOK(0x140428ee0, gt::avatar::Manager_140428ee0)
GB_HOOK(0x140428f20, gt::avatar::Manager_140428f20)
// not hooked: 1-byte entry (ret), cannot patch
// GB_HOOK(0x140428f60, gt::avatar::Invoker_140428f60)
GB_HOOK(0x140428f70, gt::avatar::Manager_140428f70)
GB_HOOK(0x140428fb0, gt::avatar::Manager_140428fb0)
GB_HOOK(0x140428ff0, gt::avatar::Manager_140428ff0)
GB_HOOK(0x140429030, gt::avatar::Manager_140429030)
GB_HOOK(0x140429070, gt::avatar::Manager_140429070)
GB_HOOK(0x1404290b0, gt::avatar::Manager_1404290b0)
GB_HOOK(0x1404290e0, gt::avatar::Invoker_1404290e0)
