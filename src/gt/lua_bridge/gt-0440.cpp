// Batch gt-0440 (index 439): gt-app functions at 0x140734760..0x140735658.
//
// Twelve std::_Function_handler<...>::_M_manager instances, one per lambda of
//   gt::lua::MakeClientLuaCostumeBindings  (shared_ptr<gt::ClientLuaCostumes>,  std::string)
//   gt::lua::MakeClientLuaNameplateBindings(shared_ptr<gt::ClientLuaNameplates>,std::string)
//   gt::lua::MakeClientLuaMotionBindings   (shared_ptr<gt::ClientLuaMotion>,    std::string)
//   gt::lua::MakeClientLuaParticleBindings (shared_ptr<gt::ClientLuaParticles>, std::string)
// lambdas: (std::string_view, unsigned long long, gt::lua::Value const&),
//          (unsigned long long), (void).  Names from the typeinfo symbols.
//
// All twelve are machine-code identical except for the typeinfo address
// returned for __get_type_info.  The functor is heap stored (0x30 bytes):
// {shared_ptr, std::string}.  Operations (r8d): 0 type_info, 1 functor ptr,
// 2 clone, 3 destroy.  The clone path's shared_ptr add-ref traps (ud2) when the
// use count was 0x7fffffff; if the string copy throws, the landing pad releases
// the copied shared_ptr, frees the 0x30 block and resumes unwinding.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_439_types.hpp"

extern "C" void* sub_140af2030(std::size_t n);                    // operator new(size_t)
extern "C" void sub_140af1ff0(void* p, std::size_t n);            // operator delete(void*, size_t)
extern "C" void sub_1400057b0(void* ctrl);                        // _Sp_counted_base::_M_release
extern "C" void sub_140acf650(void* self);                        // basic_string::_M_dispose
extern "C" void* sub_1400883a0(void* self, const char* p, std::uint64_t n);  // basic_string::_M_construct

namespace gt::lua_bridge {
namespace {

// Landing pad of the clone path: active while the string is being copied.
struct CloneGuard {
    B439Capture* block;
    ~CloneGuard() {
        if (block != nullptr) {
            if (block->ctrl != nullptr) sub_1400057b0(block->ctrl);
            sub_140af1ff0(block, 0x30);
        }
    }
};

inline std::uint64_t Manager(void** dest, void* const* source, int op, const void* type_info) {
    if (op == 0) {
        *dest = const_cast<void*>(type_info);
        return 0;
    }
    if (op == 1) {
        *dest = *source;
        return 0;
    }
    if (op == 2) {
        B439Capture* src = static_cast<B439Capture*>(*source);
        B439Capture* dst = static_cast<B439Capture*>(sub_140af2030(0x30));
        std::memcpy(dst, src, 16);  // movdqu: object + ctrl
        void* ctrl = dst->ctrl;
        if (ctrl != nullptr) {
            std::int32_t old = __atomic_fetch_add(
                reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1, __ATOMIC_SEQ_CST);
            if (old == 0x7fffffff) __builtin_trap();
        }
        CloneGuard guard{dst};
        dst->name.data = dst->name.local_buf;
        sub_1400883a0(&dst->name, src->name.data, src->name.length);
        guard.block = nullptr;
        *dest = dst;
        return 0;
    }
    if (op == 3) {
        B439Capture* p = static_cast<B439Capture*>(*dest);
        if (p != nullptr) {
            sub_140acf650(&p->name);
            if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
            sub_140af1ff0(p, 0x30);
        }
    }
    return 0;
}

}  // namespace

// MakeClientLuaCostumeBindings lambdas
std::uint64_t CostumeBindings_Lambda_SetValue_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2988));
}
std::uint64_t CostumeBindings_Lambda_U64_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2978));
}
std::uint64_t CostumeBindings_Lambda_Void_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2968));
}
// MakeClientLuaNameplateBindings lambdas
std::uint64_t NameplateBindings_Lambda_SetValue_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2958));
}
std::uint64_t NameplateBindings_Lambda_U64_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2948));
}
std::uint64_t NameplateBindings_Lambda_Void_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2938));
}
// MakeClientLuaMotionBindings lambdas
std::uint64_t MotionBindings_Lambda_SetValue_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2928));
}
std::uint64_t MotionBindings_Lambda_U64_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2918));
}
std::uint64_t MotionBindings_Lambda_Void_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca2908));
}
// MakeClientLuaParticleBindings lambdas
std::uint64_t ParticleBindings_Lambda_SetValue_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca28f8));
}
std::uint64_t ParticleBindings_Lambda_U64_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca28e8));
}
std::uint64_t ParticleBindings_Lambda_Void_Manager(void** d, void* const* s, int op) {
    return Manager(d, s, op, GB_GP(const char, 0x140ca28d8));
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140734760, gt::lua_bridge::CostumeBindings_Lambda_SetValue_Manager)
GB_HOOK(0x1407348a0, gt::lua_bridge::CostumeBindings_Lambda_U64_Manager)
GB_HOOK(0x1407349e0, gt::lua_bridge::CostumeBindings_Lambda_Void_Manager)
GB_HOOK(0x140734b20, gt::lua_bridge::NameplateBindings_Lambda_SetValue_Manager)
GB_HOOK(0x140734c60, gt::lua_bridge::NameplateBindings_Lambda_U64_Manager)
GB_HOOK(0x140734da0, gt::lua_bridge::NameplateBindings_Lambda_Void_Manager)
GB_HOOK(0x140734ee0, gt::lua_bridge::MotionBindings_Lambda_SetValue_Manager)
GB_HOOK(0x140735020, gt::lua_bridge::MotionBindings_Lambda_U64_Manager)
GB_HOOK(0x140735160, gt::lua_bridge::MotionBindings_Lambda_Void_Manager)
GB_HOOK(0x1407352a0, gt::lua_bridge::ParticleBindings_Lambda_SetValue_Manager)
GB_HOOK(0x1407353e0, gt::lua_bridge::ParticleBindings_Lambda_U64_Manager)
GB_HOOK(0x140735520, gt::lua_bridge::ParticleBindings_Lambda_Void_Manager)
