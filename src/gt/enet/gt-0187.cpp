// Batch gt-0187 (index 186): ENet / packet handling (weak) part.
// Translated from text/chunks/14027d9c0.asm (lines 1151..) + ida-full Hex-Rays.
//
// 25 of the 40 functions are LTO-emitted std::function _M_manager instances
// (op 0 __get_type_info, op 1 __get_functor_ptr, op 2 __clone_functor copying
// 0/8/16 bytes, op 3 destroy no-op; always return false). The other 15 are
// _M_invoke bodies of the corresponding lambdas.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);  // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a80(const char* what);      // std::__throw_out_of_range
void* sub_1405cc450(void* result, std::int32_t a, std::uint32_t b, std::uint32_t c);
void* sub_1407e3b80(void* result, void* arg);
}

namespace gt::enet {
namespace {

template <std::uint64_t TI, bool kIndirect, int kClone>
inline bool LocalManager187(void* dst, void* src, int op) {
    if (op == 0) {
        if constexpr (kIndirect) {
            *static_cast<void**>(dst) = GB_G(void*, TI);
        } else {
            *static_cast<void**>(dst) = GB_GP(void, TI);
        }
    } else if (op == 1) {
        *static_cast<void**>(dst) = src;
    } else if (op == 2) {
        if constexpr (kClone == 16) {
            std::memcpy(dst, src, 16);
        } else if constexpr (kClone == 8) {
            *static_cast<void**>(dst) = *static_cast<void**>(src);
        }
    }
    return false;
}

// libstdc++ _Rb_tree node of std::map<int, V>: left +0x10, right +0x18,
// key +0x20, value +0x28. Header (end()) is at map+0x8, root at map+0x10.
inline char* RbLeft(char* n) { return GB_FIELD(char*, n, 0x10); }
inline char* RbRight(char* n) { return GB_FIELD(char*, n, 0x18); }
inline std::int32_t RbKey(char* n) { return GB_FIELD(std::int32_t, n, 0x20); }

// lower_bound(key) starting at root; returns header when no node has key >= k.
inline char* RbLowerBound(char* root, char* header, std::int32_t key) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (RbKey(x) < key) {
            x = RbRight(x);
        } else {
            y = x;
            x = RbLeft(x);
        }
    }
    return y;
}

}  // namespace

#define GB_MGR(VA, TI, IND, CLONE)                                                                 \
    bool Manager_##VA(void* d, void* s, int op) { return LocalManager187<TI, IND, CLONE>(d, s, op); } \
    GB_HOOK(0x##VA, gt::enet::Manager_##VA)

GB_MGR(14027e8d0, 0x140c14080, false, 0)
GB_MGR(14027e910, 0x140c14070, false, 8)
GB_MGR(14027e950, 0x140c14060, false, 0)
GB_MGR(14027e980, 0x140c14050, false, 8)
GB_MGR(14027ea40, 0x140c14030, false, 8)
GB_MGR(14027ea90, 0x140d06ed0, true, 0)
GB_MGR(14027eac0, 0x140d06ec0, true, 8)
GB_MGR(14027eb20, 0x140c14020, false, 16)
GB_MGR(14027eb90, 0x140c14010, false, 0)
GB_MGR(14027ebc0, 0x140c13ff0, false, 16)
GB_MGR(14027ec00, 0x140c13fe0, false, 16)
GB_MGR(14027ec40, 0x140c13fd0, false, 16)
GB_MGR(14027ed00, 0x140d072f0, true, 8)
GB_MGR(14027ed50, 0x140c13fc0, false, 8)
GB_MGR(14027eda0, 0x140c13fb0, false, 8)
GB_MGR(14027ee60, 0x140c13fa0, false, 8)
GB_MGR(14027eeb0, 0x140c13f90, false, 8)
GB_MGR(14027eef0, 0x140d072e0, true, 8)
GB_MGR(14027ef30, 0x140c13f80, false, 0)
GB_MGR(14027ef60, 0x140c13f70, false, 0)
GB_MGR(14027ef90, 0x140c13f60, false, 0)
GB_MGR(14027efc0, 0x140d072d0, true, 0)
GB_MGR(14027eff0, 0x140c13f50, false, 0)
GB_MGR(14027f060, 0x140c13f40, false, 0)
GB_MGR(14027f090, 0x140c13f30, false, 8)

#undef GB_MGR

// _M_invoke: captured pointer + 0x1e38.
char* sub_14027e900(const void* functor) { return *static_cast<char* const*>(functor) + 0x1e38; }
char* sub_14027eea0(const void* functor) { return *static_cast<char* const*>(functor) + 0x1e38; }

// _M_invoke(functor, const int& key): std::map<int, void*> at captured+0x1b18,
// returns the mapped pointer or null when the key is absent.
void* sub_14027e9c0(const void* functor, const std::int32_t* key) {
    char* obj = *static_cast<char* const*>(functor);
    char* root = GB_FIELD(char*, obj, 0x1b20);
    if (root == nullptr) return nullptr;
    char* header = obj + 0x1b18;
    std::int32_t k = *key;
    char* y = RbLowerBound(root, header, k);
    if (y == header || k < RbKey(y)) return nullptr;
    return GB_FIELD(void*, y, 0x28);
}

// _M_invoke(rcx unused, Obj* const& o): o->+0x1470.
void* sub_14027ea80(const void* /*unused*/, char* const* obj) { return GB_FIELD(void*, *obj, 0x1470); }

// _M_invoke: 16-byte functor {Obj*, const int*}: obj+0x188 == *ref.
bool sub_14027eb00(const void* functor) {
    char* obj = static_cast<char* const*>(functor)[0];
    const std::int32_t* ref = static_cast<const std::int32_t* const*>(functor)[1];
    return GB_FIELD(std::int32_t, obj, 0x188) == *ref;
}

// _M_invoke: 48-bit LCG (drand48 constants) on the state pointed to by a data slot.
std::uint64_t sub_14027eb60() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*state * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// _M_invoke: std::map<int, V> at captured+0x148, key captured+0x188;
// returns &value or null.
void* sub_14027ec80(const void* functor) {
    char* obj = *static_cast<char* const*>(functor);
    char* root = GB_FIELD(char*, obj, 0x150);
    if (root == nullptr) return nullptr;
    char* header = obj + 0x148;
    std::int32_t k = GB_FIELD(std::int32_t, obj, 0x188);
    char* y = RbLowerBound(root, header, k);
    if (y == header) return nullptr;
    if (k >= RbKey(y)) return y + 0x28;
    return nullptr;
}

// _M_invoke: captured->+0x958.
void* sub_14027ed40(const void* functor) {
    return GB_FIELD(void*, *static_cast<char* const*>(functor), 0x958);
}

// _M_invoke: returns the captured pointer.
void* sub_14027ed90(const void* functor) { return *static_cast<void* const*>(functor); }

// _M_invoke: fills a 4-float block at captured+0x9b8 and two scaled ints at +0x9d0.
// (lanes 2/3 of the original divps compute unused values; no visible effect.)
char* sub_14027ede0(const void* functor) {
    char* obj = *static_cast<char* const*>(functor);
    float a = GB_FIELD(float, obj, 0x1a80);
    float y = GB_FIELD(float, obj, 0x1aa4);
    GB_FIELD(std::uint64_t, obj, 0x9c8) = 0;
    char* r = obj + 0x9b8;
    float x = GB_FIELD(float, obj, 0x1aa0);
    GB_FIELD(float, r, 0x0) = x;
    GB_FIELD(float, r, 0x4) = y;
    GB_FIELD(float, r, 0x8) = a;
    GB_FIELD(float, r, 0xc) = a;
    std::int32_t i1 = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t i0 = *GB_G(std::int32_t*, 0x140d099a0);
    GB_FIELD(float, r, 0x18) = static_cast<float>(i0) / a;
    GB_FIELD(float, r, 0x1c) = static_cast<float>(i1) / a;
    return r;
}

// _M_invoke(functor unused, Obj* const& o, const int& w, const int& h).
std::uint32_t sub_14027f020(const void* /*functor*/, char* const* objp, const std::int32_t* wp,
                            const std::int32_t* hp) {
    std::int32_t h = *hp;
    char* obj = *objp;
    std::int32_t w = *wp;
    std::int32_t v = GB_FIELD(std::int32_t, obj, 0x24);
    GB_FIELD(float, obj, 0x7c) = static_cast<float>(w);
    GB_FIELD(float, obj, 0x80) = static_cast<float>(h);
    GB_FIELD(std::int32_t, obj, 0x74) = v / w;
    std::int32_t q = v / h;
    GB_FIELD(std::int32_t, obj, 0x78) = q;
    return static_cast<std::uint32_t>(q);
}

// _M_invoke(functor unused, Obj& o, const unsigned& i): o.vec(+0x68, stride 0xf8).at(i).
char* sub_14027f0d0(const void* /*functor*/, char* obj, const std::uint32_t* idx) {
    std::uint64_t n = *idx;
    char* begin = GB_FIELD(char*, obj, 0x68);
    char* end = GB_FIELD(char*, obj, 0x70);
    std::uint64_t size =
        static_cast<std::uint64_t>((end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (n >= size) sub_140b99ad0(GB_GP(const char, 0x140c0fa00), n, size);
    return begin + n * 0xf8;
}

// _M_invoke with struct return: forwards (*a, *b, *c) to sub_1405cc450.
void* sub_14027f120(void* result, const void* /*functor*/, const std::int32_t* a,
                    const std::uint8_t* b, const std::uint8_t* c) {
    sub_1405cc450(result, *a, *b, *c);
    return result;
}

// _M_invoke(functor, const Node& n): n.+0x10 ? map.at(n.+0x10->+0x20)->+0x12b8 : null.
void* sub_14027f150(const void* functor, const char* arg) {
    char* p = GB_FIELD(char*, arg, 0x10);
    if (p == nullptr) return nullptr;
    char* obj = *static_cast<char* const*>(functor);
    char* root = GB_FIELD(char*, obj, 0x1b20);
    if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140c0fa4a));
    char* header = obj + 0x1b18;
    std::int32_t k = GB_FIELD(std::int32_t, p, 0x20);
    char* y = RbLowerBound(root, header, k);
    if (y == header || k < RbKey(y)) sub_140b99a80(GB_GP(const char, 0x140c0fa4a));
    return GB_FIELD(void*, GB_FIELD(char*, y, 0x28), 0x12b8);
}

// _M_invoke with struct return: sub_1407e3b80(result, arg).
void* sub_14027f1d0(void* result, const void* /*functor*/, void* arg) {
    sub_1407e3b80(result, arg);
    return result;
}

}  // namespace gt::enet

GB_HOOK(0x14027e900, gt::enet::sub_14027e900)
GB_HOOK(0x14027eea0, gt::enet::sub_14027eea0)
GB_HOOK(0x14027e9c0, gt::enet::sub_14027e9c0)
GB_HOOK(0x14027ea80, gt::enet::sub_14027ea80)
GB_HOOK(0x14027eb00, gt::enet::sub_14027eb00)
GB_HOOK(0x14027eb60, gt::enet::sub_14027eb60)
GB_HOOK(0x14027ec80, gt::enet::sub_14027ec80)
GB_HOOK(0x14027ed40, gt::enet::sub_14027ed40)
GB_HOOK(0x14027ed90, gt::enet::sub_14027ed90)
GB_HOOK(0x14027ede0, gt::enet::sub_14027ede0)
GB_HOOK(0x14027f020, gt::enet::sub_14027f020)
GB_HOOK(0x14027f0d0, gt::enet::sub_14027f0d0)
GB_HOOK(0x14027f120, gt::enet::sub_14027f120)
GB_HOOK(0x14027f150, gt::enet::sub_14027f150)
GB_HOOK(0x14027f1d0, gt::enet::sub_14027f1d0)
