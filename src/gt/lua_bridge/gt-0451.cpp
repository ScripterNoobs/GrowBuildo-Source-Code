// gt-0451 — std::function managers/invokers and small property accessors of
// the client Lua scripting host, a rb-tree (std::string payload) subtree
// eraser, a static std::string destructor and a split-by-char helper.
// 0x140770830 (36.8 KB registration/rendering routine) is skipped,
// see work/manifest/batch_450.json.
//
// layout: rb-tree node (size 0x48): +0x10 left, +0x18 right,
//   +0x28 std::string (ptr +0x28, size +0x30, local buf/capacity +0x38).
// layout: captured object for the forwarding invokers: std::function at
//   +0x40 (_M_manager +0x50, _M_invoker +0x58); one at +0x90 (+0xa0, +0xa8).
#include <cstdint>
#include <string>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                  // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);              // std::__throw_out_of_range_fmt
std::uint64_t sub_140a3ad40(const void* s, char c, std::uint64_t pos);  // std::string::find(char, size_t)
void sub_14015d8b0(void* vec, void* str);                          // std::vector<std::string>::emplace_back(std::string&&)
void sub_1400776c0(void* vec);                                      // std::vector<std::string>::~vector
void sub_140779f90(void* node);                                     // rb-tree _M_erase (this batch)
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // std::string::_M_create
void sub_140acf650(void* str);                                      // std::string::_M_dispose
void* memcpy(void* dst, const void* src, std::uint64_t n);          // CRT import thunk 0x1409e1470
}

namespace gt::lua_bridge {

// 0x140779840: return the captured pointer (functor stored in place).
void* CapturedPointer(void* const* self) { return *self; }

// 0x140779850: float property getter, field +0x54 of the captured object.
float GetFloat54(void* const* self) { return GB_FIELD(float, *self, 0x54); }

// 0x140779860: float property setter, field +0x54.
void SetFloat54(void* const* self, const float* value) { GB_FIELD(float, *self, 0x54) = *value; }

// 0x140779870: byte property getter, field +0x58 (movzx eax).
std::uint32_t GetByte58(void* const* self) { return GB_FIELD(std::uint8_t, *self, 0x58); }

// 0x140779880: byte property setter, field +0x58 from a 32-bit source (low byte stored).
void SetByte58(void* const* self, const std::int32_t* value) {
    GB_FIELD(std::uint8_t, *self, 0x58) = static_cast<std::uint8_t>(*value);
}

// 0x140779cd0: int32 read of the in-place functor storage.
std::int32_t ReadInt32(const std::int32_t* self) { return *self; }

// std::_Function_base::_M_manager for a locally stored 8-byte functor.
// op: 0 get_type_info, 1 get_functor_ptr, 2 clone, 3 destroy (no-op).
template <std::uint64_t TypeInfoVa>
bool Manager8(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TypeInfoVa);
    } else if (op == 1) {
        *dest = const_cast<void**>(src);
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x140779ce0: same for a 4-byte functor (clone copies 32 bits).
bool Manager4(void** dest, const std::int32_t* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140caa2a0);
    } else if (op == 1) {
        *dest = const_cast<std::int32_t*>(src);
    } else if (op == 2) {
        *reinterpret_cast<std::int32_t*>(dest) = *src;
    }
    return false;
}

// _M_invoker of a lambda capturing an object pointer and calling the
// std::function member at +Off (tail call, arguments forwarded unchanged).
// The forwarded signature is not proven; the integer registers rdx/r8/r9 are
// passed through as in the original tail jump.
template <std::uint64_t Off>
std::uint64_t ForwardInvoke(void* const* self, void* a1, void* a2, void* a3) {
    char* obj = static_cast<char*>(*self);
    if (GB_FIELD(void*, obj, Off + 0x10) == nullptr)
        sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, void*, void*, void*);
    return GB_FIELD(Inv, obj, Off + 0x18)(obj + Off, a1, a2, a3);
}

// 0x140779f60: static std::string destructor (string object at 0x140df0ee0).
void DestroyStaticString_140df0ee0() {
    char* p = GB_G(char*, 0x140df0ee0);
    if (p != GB_GP(char, 0x140df0ef0))
        sub_140af1ff0(p, GB_G(std::uint64_t, 0x140df0ef0) + 1);
}

// 0x140779f90: _Rb_tree::_M_erase for nodes holding a std::string at +0x28
// (the binary unrolls the recursion eight levels deep; same order).
void EraseStringTree(void* node) {
    char* x = static_cast<char*>(node);
    while (x != nullptr) {
        sub_140779f90(GB_FIELD(void*, x, 0x18));
        char* left = GB_FIELD(char*, x, 0x10);
        char* data = GB_FIELD(char*, x, 0x28);
        if (data != x + 0x38)
            sub_140af1ff0(data, GB_FIELD(std::uint64_t, x, 0x38) + 1);
        sub_140af1ff0(x, 0x48);
        x = left;
    }
}

namespace {
struct VecGuard {
    void* vec;
    ~VecGuard() { if (vec) sub_1400776c0(vec); }
};
// std::__cxx11::string object (GCC layout) built in place like the inlined substr.
struct LocalString {
    char* ptr;
    std::uint64_t len;
    union { char buf[16]; std::uint64_t cap; };
};
struct StrGuard {
    LocalString* str;
    ~StrGuard() { if (str) sub_140acf650(str); }   // landing pad: _M_dispose
};
}  // namespace

// 0x14077a270: split a std::string at every occurrence of `sep` into a
// std::vector<std::string> returned through the hidden result pointer
// (inlined std::string::substr, out_of_range text from the original).
void* SplitString(void* out, const std::string* s, char sep) {
    std::uint64_t* v = static_cast<std::uint64_t*>(out);
    v[0] = 0; v[1] = 0; v[2] = 0;
    VecGuard guard{out};
    std::uint64_t start = 0;
    for (;;) {
        std::uint64_t pos = sub_140a3ad40(s, sep, start);
        std::uint64_t size = s->size();
        if (size < start)
            sub_140b99ad0(GB_GP(const char, 0x140ca8c58), GB_GP(const char, 0x140ca8c40), start, size);
        const char* src = s->data() + start;
        std::uint64_t n = size - start;
        if (n > pos - start)
            n = pos - start;
        LocalString tmp;
        tmp.ptr = tmp.buf;
        std::uint64_t want = n;
        char* p;
        if (n > 0xf) {
            p = sub_140ad2550(&tmp, &want, 0);
            tmp.ptr = p;
            tmp.cap = want;
            memcpy(p, src, n);
            n = want;
            p = tmp.ptr;
        } else if (n == 1) {
            tmp.buf[0] = *src;
            p = tmp.buf;
        } else if (n == 0) {
            p = tmp.buf;
        } else {
            memcpy(tmp.buf, src, n);
            n = want;
            p = tmp.ptr;
        }
        p[n] = 0;
        tmp.len = n;
        {
            StrGuard sg{&tmp};
            sub_14015d8b0(out, &tmp);
            sg.str = nullptr;
        }
        if (tmp.ptr != tmp.buf)
            sub_140af1ff0(tmp.ptr, tmp.cap + 1);
        if (pos == static_cast<std::uint64_t>(-1)) {
            guard.vec = nullptr;
            return out;
        }
        start = pos + 1;
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140779840, gt::lua_bridge::CapturedPointer)
GB_HOOK(0x140779850, gt::lua_bridge::GetFloat54)
GB_HOOK(0x140779860, gt::lua_bridge::SetFloat54)
GB_HOOK(0x140779870, gt::lua_bridge::GetByte58)
GB_HOOK(0x140779880, gt::lua_bridge::SetByte58)
GB_HOOK(0x140779890, gt::lua_bridge::Manager8<0x140caa458>)
GB_HOOK(0x1407798d0, gt::lua_bridge::Manager8<0x140caa448>)
GB_HOOK(0x140779910, gt::lua_bridge::Manager8<0x140caa438>)
GB_HOOK(0x140779950, gt::lua_bridge::Manager8<0x140caa428>)
GB_HOOK(0x140779990, gt::lua_bridge::Manager8<0x140caa418>)
GB_HOOK(0x1407799d0, gt::lua_bridge::Manager8<0x140caa408>)
GB_HOOK(0x140779a10, gt::lua_bridge::Manager8<0x140caa3f8>)
GB_HOOK(0x140779a50, gt::lua_bridge::Manager8<0x140caa3e8>)
GB_HOOK(0x140779a90, gt::lua_bridge::Manager8<0x140caa3d8>)
GB_HOOK(0x140779ad0, gt::lua_bridge::Manager8<0x140caa3c8>)
GB_HOOK(0x140779b10, gt::lua_bridge::Manager8<0x140caa3b8>)
GB_HOOK(0x140779b50, gt::lua_bridge::Manager8<0x140caa3a8>)
GB_HOOK(0x140779b90, gt::lua_bridge::Manager8<0x140caa398>)
GB_HOOK(0x140779bd0, gt::lua_bridge::Manager8<0x140caa388>)
GB_HOOK(0x140779c10, gt::lua_bridge::Manager8<0x140caa378>)
GB_HOOK(0x140779c50, gt::lua_bridge::Manager8<0x140caa368>)
GB_HOOK(0x140779c90, gt::lua_bridge::Manager8<0x140caa358>)
// 0x140779cd0 ReadInt32: converted, not hooked (3-byte entry)
GB_HOOK(0x140779ce0, gt::lua_bridge::Manager4)
// Forwarding invokers (0x140779d20..0x140779f30) are converted but not hooked:
// the forwarded call signature (argument registers, xmm0 vs rax return) is unproven.
//   0x140779d20 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779d50 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779d80 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779db0 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779de0 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779e10 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779e40 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779e70 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779ea0 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779ed0 -> gt::lua_bridge::ForwardInvoke<0x90>
//   0x140779f00 -> gt::lua_bridge::ForwardInvoke<0x40>
//   0x140779f30 -> gt::lua_bridge::ForwardInvoke<0x40>
template std::uint64_t gt::lua_bridge::ForwardInvoke<0x40>(void* const*, void*, void*, void*);
template std::uint64_t gt::lua_bridge::ForwardInvoke<0x90>(void* const*, void*, void*, void*);
GB_HOOK(0x140779f60, gt::lua_bridge::DestroyStaticString_140df0ee0)
GB_HOOK(0x140779f90, gt::lua_bridge::EraseStringTree)
GB_HOOK(0x14077a270, gt::lua_bridge::SplitString)
