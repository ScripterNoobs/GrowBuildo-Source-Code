// Batch gt-0295 (index 294): gt-app functions at 0x1404468a0..0x1404470ed.
// Translated from rebuild-asm/text/chunks/140444020.asm (lines 2555..3228) and
// the ida-full Hex-Rays output.
//
// All but one function are libstdc++ std::function<void()> _M_manager
// instantiations for the locally-stored lambdas of App::VerifyW6VariantNetwork()
// (lambda numbers from the RTTI typeinfo names; entries without a name in
// Hex-Rays are numbered by the descending typeinfo stride of 0x10).
//   _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//     op 0 (__get_type_info)  : dest._M_access<const type_info*>() = &typeid(lambda)
//     op 1 (__get_functor_ptr): dest._M_access<lambda*>() = &src
//     op 2 (__clone_functor)  : copy of the stored lambda (only when it has captures)
//     op 3 (__destroy_functor): nothing (trivially destructible, stored locally)
//   returns false (xor eax,eax => rax = 0).
// Three shapes appear: captureless (ops 0/1 only), one 8-byte capture (op 2 copies
// a qword) and one 4-byte capture (op 2 copies a dword).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_294_types.hpp"

namespace gt::app {

namespace {

// op 0 stores the typeinfo address; op 1 stores &src; everything else: no-op.
inline std::int64_t ManagerEmpty(void** dest, void* src, std::int32_t op, const void* tinfo) {
    if (op != 0) {
        if (op == 1) *dest = src;
        return 0;
    }
    *dest = const_cast<void*>(tinfo);
    return 0;
}

inline std::int64_t ManagerQword(void** dest, void** src, std::int32_t op, const void* tinfo) {
    if (op != 0) {
        if (op == 1) {
            *dest = src;
        } else if (op == 2) {
            *dest = *src;
        }
        return 0;
    }
    *dest = const_cast<void*>(tinfo);
    return 0;
}

inline std::int64_t ManagerDword(void** dest, std::uint32_t* src, std::int32_t op, const void* tinfo) {
    if (op != 0) {
        if (op == 1) {
            *dest = src;
        } else if (op == 2) {
            *reinterpret_cast<std::uint32_t*>(dest) = *src;
        }
        return 0;
    }
    *dest = const_cast<void*>(tinfo);
    return 0;
}

}  // namespace

// 0x1404468a0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#8} (inferred from typeinfo stride),
// typeinfo at 0x140c55c20.
std::int64_t VerifyW6VariantNetwork_Lambda8_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55c20));
}

// 0x1404468d0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#9} (RTTI),
// typeinfo at 0x140c55c10.
std::int64_t VerifyW6VariantNetwork_Lambda9_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55c10));
}

// 0x140446900: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#10} (inferred from typeinfo stride),
// typeinfo at 0x140c55c00.
std::int64_t VerifyW6VariantNetwork_Lambda10_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55c00));
}

// 0x140446940: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#11} (inferred from typeinfo stride),
// typeinfo at 0x140c55bf0.
std::int64_t VerifyW6VariantNetwork_Lambda11_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55bf0));
}

// 0x140446980: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#12} (inferred from typeinfo stride),
// typeinfo at 0x140c55be0.
std::int64_t VerifyW6VariantNetwork_Lambda12_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55be0));
}

// 0x1404469c0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#13} (inferred from typeinfo stride),
// typeinfo at 0x140c55bd0.
std::int64_t VerifyW6VariantNetwork_Lambda13_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55bd0));
}

// 0x140446a00: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#14} (RTTI),
// typeinfo at 0x140c55bc0.
std::int64_t VerifyW6VariantNetwork_Lambda14_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55bc0));
}

// 0x140446a30: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#15} (RTTI),
// typeinfo at 0x140c55bb0.
std::int64_t VerifyW6VariantNetwork_Lambda15_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55bb0));
}

// 0x140446a60: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#16} (RTTI),
// typeinfo at 0x140c55ba0.
std::int64_t VerifyW6VariantNetwork_Lambda16_Manager(void** dest, std::uint32_t* src, std::int32_t op) {
    return ManagerDword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55ba0));
}

// 0x140446aa0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#17} (RTTI),
// typeinfo at 0x140c55b90.
std::int64_t VerifyW6VariantNetwork_Lambda17_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b90));
}

// 0x140446ad0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#18} (RTTI),
// typeinfo at 0x140c55b80.
std::int64_t VerifyW6VariantNetwork_Lambda18_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b80));
}

// 0x140446b00: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#19} (RTTI),
// typeinfo at 0x140c55b70.
std::int64_t VerifyW6VariantNetwork_Lambda19_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b70));
}

// 0x140446b30: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#20} (inferred from typeinfo stride),
// typeinfo at 0x140c55b60.
std::int64_t VerifyW6VariantNetwork_Lambda20_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b60));
}

// 0x140446b70: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#21} (inferred from typeinfo stride),
// typeinfo at 0x140c55b50.
std::int64_t VerifyW6VariantNetwork_Lambda21_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b50));
}

// 0x140446bb0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#22} (RTTI),
// typeinfo at 0x140c55b40.
std::int64_t VerifyW6VariantNetwork_Lambda22_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b40));
}

// 0x140446be0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#23} (inferred from typeinfo stride),
// typeinfo at 0x140c55b30.
std::int64_t VerifyW6VariantNetwork_Lambda23_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b30));
}

// 0x140446c20: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#24} (RTTI),
// typeinfo at 0x140c55b20.
std::int64_t VerifyW6VariantNetwork_Lambda24_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b20));
}

// 0x140446c50: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#25} (RTTI),
// typeinfo at 0x140c55b10.
std::int64_t VerifyW6VariantNetwork_Lambda25_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b10));
}

// 0x140446c80: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#26} (RTTI),
// typeinfo at 0x140c55b00.
std::int64_t VerifyW6VariantNetwork_Lambda26_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55b00));
}

// 0x140446cb0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#27} (RTTI),
// typeinfo at 0x140c55af0.
std::int64_t VerifyW6VariantNetwork_Lambda27_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55af0));
}

// 0x140446ce0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#28} (RTTI),
// typeinfo at 0x140c55ae0.
std::int64_t VerifyW6VariantNetwork_Lambda28_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55ae0));
}

// 0x140446d10: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#29} (RTTI),
// typeinfo at 0x140c55ad0.
std::int64_t VerifyW6VariantNetwork_Lambda29_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55ad0));
}

// 0x140446d40: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#30} (RTTI),
// typeinfo at 0x140c55ac0.
std::int64_t VerifyW6VariantNetwork_Lambda30_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55ac0));
}

// 0x140446d70: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#31} (inferred from typeinfo stride),
// typeinfo at 0x140c55ab0.
std::int64_t VerifyW6VariantNetwork_Lambda31_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55ab0));
}

// 0x140446db0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#32} (inferred from typeinfo stride),
// typeinfo at 0x140c55aa0.
std::int64_t VerifyW6VariantNetwork_Lambda32_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55aa0));
}

// 0x140446df0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#33} (inferred from typeinfo stride),
// typeinfo at 0x140c55a90.
std::int64_t VerifyW6VariantNetwork_Lambda33_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a90));
}

// 0x140446e30: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#34} (RTTI),
// typeinfo at 0x140c55a80.
std::int64_t VerifyW6VariantNetwork_Lambda34_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a80));
}

// 0x140446e60: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#35} (RTTI),
// typeinfo at 0x140c55a70.
std::int64_t VerifyW6VariantNetwork_Lambda35_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a70));
}

// 0x140446e90: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#36} (RTTI),
// typeinfo at 0x140c55a60.
std::int64_t VerifyW6VariantNetwork_Lambda36_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a60));
}

// 0x140446ec0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#37} (RTTI),
// typeinfo at 0x140c55a50.
std::int64_t VerifyW6VariantNetwork_Lambda37_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a50));
}

// 0x140446ef0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#38} (RTTI),
// typeinfo at 0x140c55a40.
std::int64_t VerifyW6VariantNetwork_Lambda38_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a40));
}

// 0x140446f20: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#39} (RTTI),
// typeinfo at 0x140c55a30.
std::int64_t VerifyW6VariantNetwork_Lambda39_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a30));
}

// 0x140446f50: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#40} (RTTI),
// typeinfo at 0x140c55a20.
std::int64_t VerifyW6VariantNetwork_Lambda40_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a20));
}

// 0x140446f80: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#41} (RTTI),
// typeinfo at 0x140c55a10.
std::int64_t VerifyW6VariantNetwork_Lambda41_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a10));
}

// 0x140446fc0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#42} (RTTI),
// typeinfo at 0x140c55a00.
std::int64_t VerifyW6VariantNetwork_Lambda42_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c55a00));
}

// std::__cxx11::basic_string<char>::basic_string() (inlined default ctor, out of line):
// _M_p = _M_local_buf, _M_string_length = 0, _M_local_buf[0] = 0. Returns this.
StdStringRaw* sub_140447000(StdStringRaw* self) {
    self->local_buf[0] = 0;
    self->p = self->local_buf;
    self->length = 0;
    return self;
}

// 0x140447020: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#43} (RTTI),
// typeinfo at 0x140c559f0.
std::int64_t VerifyW6VariantNetwork_Lambda43_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c559f0));
}

// 0x140447050: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#44} (RTTI),
// typeinfo at 0x140c559e0.
std::int64_t VerifyW6VariantNetwork_Lambda44_Manager(void** dest, void** src, std::int32_t op) {
    return ManagerQword(dest, src, op, GB_GP(const std::uint8_t, 0x140c559e0));
}

// 0x140447090: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#45} (RTTI),
// typeinfo at 0x140c559d0.
std::int64_t VerifyW6VariantNetwork_Lambda45_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c559d0));
}

// 0x1404470c0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#46} (RTTI),
// typeinfo at 0x140c559c0.
std::int64_t VerifyW6VariantNetwork_Lambda46_Manager(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const std::uint8_t, 0x140c559c0));
}

}  // namespace gt::app

GB_HOOK(0x1404468a0, gt::app::VerifyW6VariantNetwork_Lambda8_Manager)
GB_HOOK(0x1404468d0, gt::app::VerifyW6VariantNetwork_Lambda9_Manager)
GB_HOOK(0x140446900, gt::app::VerifyW6VariantNetwork_Lambda10_Manager)
GB_HOOK(0x140446940, gt::app::VerifyW6VariantNetwork_Lambda11_Manager)
GB_HOOK(0x140446980, gt::app::VerifyW6VariantNetwork_Lambda12_Manager)
GB_HOOK(0x1404469c0, gt::app::VerifyW6VariantNetwork_Lambda13_Manager)
GB_HOOK(0x140446a00, gt::app::VerifyW6VariantNetwork_Lambda14_Manager)
GB_HOOK(0x140446a30, gt::app::VerifyW6VariantNetwork_Lambda15_Manager)
GB_HOOK(0x140446a60, gt::app::VerifyW6VariantNetwork_Lambda16_Manager)
GB_HOOK(0x140446aa0, gt::app::VerifyW6VariantNetwork_Lambda17_Manager)
GB_HOOK(0x140446ad0, gt::app::VerifyW6VariantNetwork_Lambda18_Manager)
GB_HOOK(0x140446b00, gt::app::VerifyW6VariantNetwork_Lambda19_Manager)
GB_HOOK(0x140446b30, gt::app::VerifyW6VariantNetwork_Lambda20_Manager)
GB_HOOK(0x140446b70, gt::app::VerifyW6VariantNetwork_Lambda21_Manager)
GB_HOOK(0x140446bb0, gt::app::VerifyW6VariantNetwork_Lambda22_Manager)
GB_HOOK(0x140446be0, gt::app::VerifyW6VariantNetwork_Lambda23_Manager)
GB_HOOK(0x140446c20, gt::app::VerifyW6VariantNetwork_Lambda24_Manager)
GB_HOOK(0x140446c50, gt::app::VerifyW6VariantNetwork_Lambda25_Manager)
GB_HOOK(0x140446c80, gt::app::VerifyW6VariantNetwork_Lambda26_Manager)
GB_HOOK(0x140446cb0, gt::app::VerifyW6VariantNetwork_Lambda27_Manager)
GB_HOOK(0x140446ce0, gt::app::VerifyW6VariantNetwork_Lambda28_Manager)
GB_HOOK(0x140446d10, gt::app::VerifyW6VariantNetwork_Lambda29_Manager)
GB_HOOK(0x140446d40, gt::app::VerifyW6VariantNetwork_Lambda30_Manager)
GB_HOOK(0x140446d70, gt::app::VerifyW6VariantNetwork_Lambda31_Manager)
GB_HOOK(0x140446db0, gt::app::VerifyW6VariantNetwork_Lambda32_Manager)
GB_HOOK(0x140446df0, gt::app::VerifyW6VariantNetwork_Lambda33_Manager)
GB_HOOK(0x140446e30, gt::app::VerifyW6VariantNetwork_Lambda34_Manager)
GB_HOOK(0x140446e60, gt::app::VerifyW6VariantNetwork_Lambda35_Manager)
GB_HOOK(0x140446e90, gt::app::VerifyW6VariantNetwork_Lambda36_Manager)
GB_HOOK(0x140446ec0, gt::app::VerifyW6VariantNetwork_Lambda37_Manager)
GB_HOOK(0x140446ef0, gt::app::VerifyW6VariantNetwork_Lambda38_Manager)
GB_HOOK(0x140446f20, gt::app::VerifyW6VariantNetwork_Lambda39_Manager)
GB_HOOK(0x140446f50, gt::app::VerifyW6VariantNetwork_Lambda40_Manager)
GB_HOOK(0x140446f80, gt::app::VerifyW6VariantNetwork_Lambda41_Manager)
GB_HOOK(0x140446fc0, gt::app::VerifyW6VariantNetwork_Lambda42_Manager)
GB_HOOK(0x140447000, gt::app::sub_140447000)
GB_HOOK(0x140447020, gt::app::VerifyW6VariantNetwork_Lambda43_Manager)
GB_HOOK(0x140447050, gt::app::VerifyW6VariantNetwork_Lambda44_Manager)
GB_HOOK(0x140447090, gt::app::VerifyW6VariantNetwork_Lambda45_Manager)
GB_HOOK(0x1404470c0, gt::app::VerifyW6VariantNetwork_Lambda46_Manager)
