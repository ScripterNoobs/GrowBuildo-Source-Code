// Batch gt-0296 (index 295): 0x1404470f0 .. 0x140447b72.
// std::function managers (_Function_handler::_M_manager) of the lambdas that
// App::VerifyW6VariantNetwork() stores in std::function objects, plus two
// copies of the inlined std::string default constructor.
//  * "local" managers: the lambda is stored inside _Any_data. op 0
//    (__get_type_info) stores the lambda's typeinfo address, op 1
//    (__get_functor_ptr) stores the source _Any_data address; empty lambdas
//    do nothing for op 2/3, lambdas with one 4-/8-byte capture copy it on
//    op 2 (__clone_functor). Always return false.
//  * "heap" managers (0x140447820/940/a60): the 0x20-byte lambda (it holds a
//    std::function by value) lives on the heap; op 2 deep-copies it via the
//    captured function's own manager, op 3 destroys and frees it.
// Lambda names come from the typeinfo names (Hex-Rays symbolication). The
// typeinfos at 0x140c55830/820/810/800/7d0 and 0x140c557a0..0x140c55760 have
// no recovered name; they sit in the same descending table between
// lambda #69/#77 and after #78, the exact lambda numbers are not proven.
// Translated from rebuild-asm/text/chunks/140444020.asm lines 3228-4065,
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);      // operator delete(void*, size_t)
}

namespace gt::store {

namespace {

// Landing pad of the heap clone: destroy the half-built std::function copy
// (manager op 3 when set) and free it, then resume unwinding.
struct HeapFunctionGuard {
    RawStdFunction* f;
    bool armed;
    ~HeapFunctionGuard() {
        if (!armed) return;
        if (f->manager != nullptr) f->manager(f, f, 3);
        sub_140af1ff0(f, 0x20);
    }
};

inline bool HeapFunctionManager(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        auto* from = static_cast<RawStdFunction*>(*src);
        auto* copy = static_cast<RawStdFunction*>(sub_140af2030(0x20));
        copy->manager = nullptr;
        copy->invoker = nullptr;
        copy->storage[0] = 0;
        copy->storage[1] = 0;
        if (from->manager != nullptr) {
            HeapFunctionGuard guard{copy, true};
            from->manager(copy, from, 2);
            guard.armed = false;
            copy->manager = from->manager;
            copy->invoker = from->invoker;
        }
        *dest = copy;
    } else if (op == 3) {
        auto* f = static_cast<RawStdFunction*>(*dest);
        if (f != nullptr) {
            if (f->manager != nullptr) f->manager(f, f, 3);
            sub_140af1ff0(f, 0x20);
        }
    }
    return false;
}

}  // namespace

// 0x140447120 / 0x140447350: std::__cxx11::basic_string<char>::basic_string()
// (empty SSO string); returns this.
void* sub_140447120(std::uint8_t* s) {
    s[0x10] = 0;
    *reinterpret_cast<std::uint8_t**>(s) = s + 0x10;
    *reinterpret_cast<std::uint64_t*>(s + 8) = 0;
    return s;
}
void* sub_140447350(std::uint8_t* s) {
    s[0x10] = 0;
    *reinterpret_cast<std::uint8_t**>(s) = s + 0x10;
    *reinterpret_cast<std::uint64_t*>(s + 8) = 0;
    return s;
}

// 0x1404470f0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#47}
// (typeinfo 0x140c559b0).
bool sub_1404470f0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c559b0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447140: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#48}
// (typeinfo 0x140c559a0).
bool sub_140447140(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c559a0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447170: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#49}
// (typeinfo 0x140c55990).
bool sub_140447170(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55990);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404471a0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#50}
// (typeinfo 0x140c55980).
bool sub_1404471a0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55980);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404471d0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#51}
// (typeinfo 0x140c55960).
bool sub_1404471d0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55960);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447200: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#52}
// (typeinfo 0x140c55950).
bool sub_140447200(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55950);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint32_t*>(dest) = *static_cast<const std::uint32_t*>(src);
    }
    return false;
}

// 0x140447240: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#53}
// (typeinfo 0x140c55940).
bool sub_140447240(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55940);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint32_t*>(dest) = *static_cast<const std::uint32_t*>(src);
    }
    return false;
}

// 0x140447280: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#54}
// (typeinfo 0x140c55930).
bool sub_140447280(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55930);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404472b0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#55}
// (typeinfo 0x140c55920).
bool sub_1404472b0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55920);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404472e0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#56}
// (typeinfo 0x140c55910).
bool sub_1404472e0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55910);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    }
    return false;
}

// 0x140447320: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#57}
// (typeinfo 0x140c55900).
bool sub_140447320(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55900);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447370: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#58}
// (typeinfo 0x140c558f0).
bool sub_140447370(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c558f0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404473a0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#59}
// (typeinfo 0x140c558e0).
bool sub_1404473a0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c558e0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404473d0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#60}
// (typeinfo 0x140c558d0).
bool sub_1404473d0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c558d0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447400: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#61}
// (typeinfo 0x140c558c0).
bool sub_140447400(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c558c0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447430: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#62}
// (typeinfo 0x140c558b0).
bool sub_140447430(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c558b0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447460: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#63}
// (typeinfo 0x140c558a0).
bool sub_140447460(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c558a0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447490: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#64}
// (typeinfo 0x140c55890).
bool sub_140447490(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55890);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404474c0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#65}
// (typeinfo 0x140c55880).
bool sub_1404474c0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55880);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    }
    return false;
}

// 0x140447500: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#66}
// (typeinfo 0x140c55870).
bool sub_140447500(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55870);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447530: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#67}
// (typeinfo 0x140c55860).
bool sub_140447530(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55860);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447560: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#68}
// (typeinfo 0x140c55850).
bool sub_140447560(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55850);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447590: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#69}
// (typeinfo 0x140c55840).
bool sub_140447590(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55840);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404475c0: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55830).
bool sub_1404475c0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55830);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404475f0: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55820).
bool sub_1404475f0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55820);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447620: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55810).
bool sub_140447620(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55810);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447650: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55800).
bool sub_140447650(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55800);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447680: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c557d0).
bool sub_140447680(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c557d0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404476b0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#77}
// (typeinfo 0x140c557c0).
bool sub_1404476b0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c557c0);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    }
    return false;
}

// 0x1404476f0: std::function manager of App::VerifyW6VariantNetwork(void)::{lambda(void)#78}
// (typeinfo 0x140c557b0).
bool sub_1404476f0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c557b0);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    }
    return false;
}

// 0x140447730: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c557a0).
bool sub_140447730(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c557a0);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447760: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55790).
bool sub_140447760(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55790);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447790: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55780).
bool sub_140447790(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55780);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404477c0: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55770).
bool sub_1404477c0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55770);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x1404477f0: std::function manager of unnamed App::VerifyW6VariantNetwork lambda
// (typeinfo 0x140c55760).
bool sub_1404477f0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55760);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// 0x140447820: std::function manager of the heap-stored
// App::VerifyW6VariantNetwork(void)::{lambda(int,std::string const&,std::array<gt::WireVariant,6ull> const&)#1}
// (typeinfo 0x140c55740).
bool sub_140447820(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c55740));
}

// 0x140447940: std::function manager of the heap-stored
// App::VerifyW6VariantNetwork(void)::{lambda(int,std::array<gt::WireVariant,6ull> const&)#1}
// (typeinfo 0x140c55730).
bool sub_140447940(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c55730));
}

// 0x140447a60: std::function manager of the heap-stored
// App::VerifyW6VariantNetwork(void)::{lambda(int,std::array<gt::WireVariant,6ull> const&)#2}
// (typeinfo 0x140c55720).
bool sub_140447a60(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c55720));
}

}  // namespace gt::store

GB_HOOK(0x140447120, gt::store::sub_140447120)
GB_HOOK(0x140447350, gt::store::sub_140447350)
GB_HOOK(0x1404470f0, gt::store::sub_1404470f0)
GB_HOOK(0x140447140, gt::store::sub_140447140)
GB_HOOK(0x140447170, gt::store::sub_140447170)
GB_HOOK(0x1404471a0, gt::store::sub_1404471a0)
GB_HOOK(0x1404471d0, gt::store::sub_1404471d0)
GB_HOOK(0x140447200, gt::store::sub_140447200)
GB_HOOK(0x140447240, gt::store::sub_140447240)
GB_HOOK(0x140447280, gt::store::sub_140447280)
GB_HOOK(0x1404472b0, gt::store::sub_1404472b0)
GB_HOOK(0x1404472e0, gt::store::sub_1404472e0)
GB_HOOK(0x140447320, gt::store::sub_140447320)
GB_HOOK(0x140447370, gt::store::sub_140447370)
GB_HOOK(0x1404473a0, gt::store::sub_1404473a0)
GB_HOOK(0x1404473d0, gt::store::sub_1404473d0)
GB_HOOK(0x140447400, gt::store::sub_140447400)
GB_HOOK(0x140447430, gt::store::sub_140447430)
GB_HOOK(0x140447460, gt::store::sub_140447460)
GB_HOOK(0x140447490, gt::store::sub_140447490)
GB_HOOK(0x1404474c0, gt::store::sub_1404474c0)
GB_HOOK(0x140447500, gt::store::sub_140447500)
GB_HOOK(0x140447530, gt::store::sub_140447530)
GB_HOOK(0x140447560, gt::store::sub_140447560)
GB_HOOK(0x140447590, gt::store::sub_140447590)
GB_HOOK(0x1404475c0, gt::store::sub_1404475c0)
GB_HOOK(0x1404475f0, gt::store::sub_1404475f0)
GB_HOOK(0x140447620, gt::store::sub_140447620)
GB_HOOK(0x140447650, gt::store::sub_140447650)
GB_HOOK(0x140447680, gt::store::sub_140447680)
GB_HOOK(0x1404476b0, gt::store::sub_1404476b0)
GB_HOOK(0x1404476f0, gt::store::sub_1404476f0)
GB_HOOK(0x140447730, gt::store::sub_140447730)
GB_HOOK(0x140447760, gt::store::sub_140447760)
GB_HOOK(0x140447790, gt::store::sub_140447790)
GB_HOOK(0x1404477c0, gt::store::sub_1404477c0)
GB_HOOK(0x1404477f0, gt::store::sub_1404477f0)
GB_HOOK(0x140447820, gt::store::sub_140447820)
GB_HOOK(0x140447940, gt::store::sub_140447940)
GB_HOOK(0x140447a60, gt::store::sub_140447a60)
