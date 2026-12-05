// Batch gt-0437 (index 436), client Lua part: gt-app functions in
// 0x14071fd60..0x140720fca.
//
// Translated from out/cache/text.dis (objdump of the original .text) with the
// ida-full Hex-Rays output as a hint:
//   * 0x14071fd60: builds a local message record (type byte 2, a copy of the
//     owner block at +0xc0, three ints), encodes it with 0x140955280 and
//     replaces the owner's vector<vector<uint8_t>> at +0x1c0 with the single
//     encoded result (inlined push_back / _M_realloc_append);
//   * six std::function _M_manager instances of heap-stored lambdas of
//     gt::lua::ClientLuaHost (names from their typeinfo symbols):
//       StartImpl(...)::{lambda(std::string_view)#1}             0x1407209b0
//       Implementation::ReplicaServices(...)::{lambda(unsigned long long)#1} 0x140720ae0
//       ...::{lambda(gt::lua::ReplicaReadRequest const&)#1}      0x140720c20
//       ...::{lambda(unsigned long long)#2}                       0x140720cf0
//       ...::{lambda(unsigned long long)#3}                       0x140720e30
//       ...::{lambda()#1}                                         0x140720f00
//     op 0 = type_info, 1 = functor pointer, 2 = clone (new + copy, the
//     shared_ptr control block gets an atomic add-ref that traps on
//     0x7fffffff, strings via _M_construct), 3 = destroy; always returns 0.
//     The clone landing pads (release / string dispose + sized delete, then
//     _Unwind_Resume) are reproduced with RAII guards.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_436_types.hpp"

using gt::b436::ByteVector;
using gt::b436::String;

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);                    // operator delete(void*, size_t)
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void sub_140acf650(String* s);                                   // basic_string::_M_dispose
void sub_1400883a0(String* s, const char* p, std::uint64_t n);   // basic_string::_M_construct(p, p + n)
void sub_140955280(ByteVector* out, void* msg, void* ctx);       // message encoder
void sub_1406e6d30(void* msg);                                   // message record destructor
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
}

namespace gt::lua_bridge {
namespace {

inline void AddRefTrap(void* ctrl) {
    // lock xadd [ctrl+8], 1; old value 0x7fffffff -> ud2
    int old = __atomic_fetch_add(reinterpret_cast<int*>(static_cast<char*>(ctrl) + 8), 1, __ATOMIC_SEQ_CST);
    if (old == 0x7fffffff) __builtin_trap();
}

// Landing-pad helpers of the clone paths.
struct FreeGuard {  // operator delete(p, n)
    void* p;
    std::uint64_t n;
    ~FreeGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};

struct ReleaseFreeGuard {  // release the control block at p+off, then delete(p, n)
    char* p;
    std::uint64_t n;
    std::uint64_t off;
    ~ReleaseFreeGuard() {
        if (p != nullptr) {
            void* c = *reinterpret_cast<void**>(p + off);
            if (c != nullptr) sub_1400057b0(c);
            sub_140af1ff0(p, n);
        }
    }
};

struct StrDisposeGuard {
    String* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Manager of a heap-stored {ptr, shared_ptr ctrl} lambda (16 bytes).
inline std::uint64_t ManagerPtrCtrl16(void** dest, void** source, int op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
        return 0;
    }
    if (op == 1) {
        *dest = *source;
    } else if (op == 2) {
        char* src = static_cast<char*>(*source);
        char* p = static_cast<char*>(sub_140af2030(0x10));
        std::memcpy(p, src, 0x10);
        void* c = *reinterpret_cast<void**>(src + 8);
        if (c != nullptr) AddRefTrap(c);
        *dest = p;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            void* c = *reinterpret_cast<void**>(p + 8);
            if (c != nullptr) sub_1400057b0(c);
            sub_140af1ff0(p, 0x10);
        }
    }
    return 0;
}

}  // namespace

// 0x14071fd60
void sub_14071fd60(char* self, std::int32_t a2, std::int32_t a3) {
    alignas(16) std::uint8_t msg[0xc0];
    std::int32_t v130 = GB_FIELD(std::int32_t, self, 0x130);
    ByteVector* first = GB_FIELD(ByteVector*, self, 0x1c0);
    ByteVector* last = GB_FIELD(ByteVector*, self, 0x1c8);

    // vector at msg+0x88 = {0,0,0}; string at msg+0xa0 empty (local buffer).
    String* mstr = reinterpret_cast<String*>(msg + 0xa0);
    ByteVector* mvec = reinterpret_cast<ByteVector*>(msg + 0x88);
    mvec->begin = nullptr;
    mvec->end = nullptr;
    GB_FIELD(std::int32_t, msg, 0x78) = 0;
    mvec->cap = nullptr;
    mstr->data = mstr->buf;
    mstr->buf[0] = 0;
    mstr->length = 0;
    msg[0] = 2;
    std::memcpy(msg + 0x04, self + 0xc0, 0x70);
    GB_FIELD(std::int32_t, msg, 0x74) = v130;
    GB_FIELD(std::int32_t, msg, 0x7c) = a2;
    GB_FIELD(std::int32_t, msg, 0x80) = a3;

    // clear(): free every element's storage, end = begin
    if (first != last) {
        for (ByteVector* it = first; it != last; ++it) {
            if (it->begin != nullptr)
                sub_140af1ff0(it->begin, static_cast<std::uint64_t>(it->cap - it->begin));
        }
        GB_FIELD(ByteVector*, self, 0x1c8) = first;
    }

    struct MsgGuard {
        void* m;
        ~MsgGuard() {
            if (m != nullptr) sub_1406e6d30(m);
        }
    } mg{msg};

    alignas(16) std::uint64_t ctx[5];
    std::memcpy(ctx, self + 0x28, 0x28);
    ByteVector out;
    sub_140955280(&out, msg, ctx);

    ByteVector* end = GB_FIELD(ByteVector*, self, 0x1c8);
    ByteVector* cap = GB_FIELD(ByteVector*, self, 0x1d0);
    if (end != cap) {
        end->cap = out.cap;
        end->begin = out.begin;
        end->end = out.end;
        GB_FIELD(ByteVector*, self, 0x1c8) = end + 1;
    } else {
        ByteVector* old = GB_FIELD(ByteVector*, self, 0x1c0);
        std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(old);
        std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3) * 0xaaaaaaaaaaaaaaabull;
        if (count == 0x555555555555555ull) sub_140b99a30(GB_GP(const char, 0x140c9f26f));  // "vector::_M_realloc_append"
        std::uint64_t grow = count != 0 ? count : 1;
        std::uint64_t n = count + grow;
        if (n > 0x555555555555555ull) n = 0x555555555555555ull;
        std::uint64_t nbytes = n * 24;
        char* mem;
        {
            struct OutGuard {
                ByteVector* v;
                ~OutGuard() {
                    if (v != nullptr && v->begin != nullptr)
                        sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
                }
            } og{&out};
            mem = static_cast<char*>(sub_140af2030(nbytes));
            og.v = nullptr;
        }
        ByteVector* nv = reinterpret_cast<ByteVector*>(mem);
        ByteVector* slot = reinterpret_cast<ByteVector*>(mem + bytes);
        slot->cap = out.cap;
        slot->begin = out.begin;
        slot->end = out.end;
        ByteVector* nend;
        if (end == old) {
            nend = nv + 1;
        } else {
            ByteVector* d = nv;
            for (ByteVector* s = old; s != end; ++s, ++d) *d = *s;
            nend = d + 1;
        }
        if (old != nullptr)
            sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(old)));
        GB_FIELD(ByteVector*, self, 0x1c0) = nv;
        GB_FIELD(ByteVector*, self, 0x1c8) = nend;
        GB_FIELD(char*, self, 0x1d0) = mem + nbytes;
    }

    mg.m = nullptr;
    if (mstr->data != mstr->buf) sub_140af1ff0(mstr->data, mstr->capacity + 1);
    if (mvec->begin != nullptr) sub_140af1ff0(mvec->begin, static_cast<std::uint64_t>(mvec->cap - mvec->begin));
}

// 0x1407209b0: _M_manager of ClientLuaHost::StartImpl(...)::{lambda(std::string_view)#1}
// functor (0x48 bytes): +0x00 qword, +0x08 std::string, +0x28 std::string.
std::uint64_t StartImpl_LambdaStringView_Manager(void** dest, void** source, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140ca00f0);
        return 0;
    }
    if (op == 1) {
        *dest = *source;
    } else if (op == 2) {
        char* src = static_cast<char*>(*source);
        char* p = static_cast<char*>(sub_140af2030(0x48));
        FreeGuard fg{p, 0x48};
        String* s8 = reinterpret_cast<String*>(p + 0x08);
        std::uint64_t n8 = reinterpret_cast<String*>(src + 0x08)->length;
        GB_FIELD(std::uint64_t, p, 0) = GB_FIELD(std::uint64_t, src, 0);
        s8->data = s8->buf;
        sub_1400883a0(s8, reinterpret_cast<String*>(src + 0x08)->data, n8);
        StrDisposeGuard sg{s8};
        String* s28 = reinterpret_cast<String*>(p + 0x28);
        s28->data = s28->buf;
        String* src28 = reinterpret_cast<String*>(src + 0x28);
        sub_1400883a0(s28, src28->data, src28->length);
        sg.s = nullptr;
        fg.p = nullptr;
        *dest = p;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            sub_140acf650(reinterpret_cast<String*>(p + 0x28));
            sub_140acf650(reinterpret_cast<String*>(p + 0x08));
            sub_140af1ff0(p, 0x48);
        }
    }
    return 0;
}

// 0x140720ae0: _M_manager of ReplicaServices(...)::{lambda(unsigned long long)#1}
// functor (0x40 bytes): +0x00 16 bytes, +0x10 shared_ptr control block,
// +0x18 qword, +0x20 std::string.
std::uint64_t ReplicaServices_LambdaU64_1_Manager(void** dest, void** source, int op) {
    switch (op) {
    case 0:
        *dest = GB_GP(char, 0x140ca0140);
        return 0;
    case 1:
        *dest = *source;
        return 0;
    case 2: {
        char* src = static_cast<char*>(*source);
        char* p = static_cast<char*>(sub_140af2030(0x40));
        std::memcpy(p, src, 0x10);
        void* c = GB_FIELD(void*, src, 0x10);
        GB_FIELD(void*, p, 0x10) = c;
        if (c != nullptr) AddRefTrap(c);
        ReleaseFreeGuard g{p, 0x40, 0x10};
        String* s20 = reinterpret_cast<String*>(p + 0x20);
        GB_FIELD(std::uint64_t, p, 0x18) = GB_FIELD(std::uint64_t, src, 0x18);
        s20->data = s20->buf;
        String* src20 = reinterpret_cast<String*>(src + 0x20);
        sub_1400883a0(s20, src20->data, src20->length);
        g.p = nullptr;
        *dest = p;
        return 0;
    }
    default:
        break;
    }
    if (op != 3) return 0;
    char* p = static_cast<char*>(*dest);
    if (p == nullptr) return 0;
    sub_140acf650(reinterpret_cast<String*>(p + 0x20));
    void* c = GB_FIELD(void*, p, 0x10);
    if (c != nullptr) sub_1400057b0(c);
    sub_140af1ff0(p, 0x40);
    return 0;
}

// 0x140720c20: _M_manager of ReplicaServices(...)::{lambda(gt::lua::ReplicaReadRequest const&)#1}
// functor (0x18 bytes): +0x00 pointer, +0x08 shared_ptr control block, +0x10 qword.
std::uint64_t ReplicaServices_LambdaReadRequest_Manager(void** dest, void** source, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140ca0130);
        return 0;
    }
    if (op == 1) {
        *dest = *source;
    } else if (op == 2) {
        char* src = static_cast<char*>(*source);
        char* p = static_cast<char*>(sub_140af2030(0x18));
        std::memcpy(p, src, 0x10);
        void* c = GB_FIELD(void*, src, 0x08);
        if (c != nullptr) AddRefTrap(c);
        GB_FIELD(std::uint64_t, p, 0x10) = GB_FIELD(std::uint64_t, src, 0x10);
        *dest = p;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            void* c = GB_FIELD(void*, p, 0x08);
            if (c != nullptr) sub_1400057b0(c);
            sub_140af1ff0(p, 0x18);
        }
    }
    return 0;
}

// 0x140720cf0: _M_manager of ReplicaServices(...)::{lambda(unsigned long long)#2}
// functor (0x38 bytes): +0x00 16 bytes, +0x10 shared_ptr control block,
// +0x18 std::string.
std::uint64_t ReplicaServices_LambdaU64_2_Manager(void** dest, void** source, int op) {
    switch (op) {
    case 0:
        *dest = GB_GP(char, 0x140ca0120);
        return 0;
    case 1:
        *dest = *source;
        return 0;
    case 2: {
        char* src = static_cast<char*>(*source);
        char* p = static_cast<char*>(sub_140af2030(0x38));
        std::memcpy(p, src, 0x10);
        void* c = GB_FIELD(void*, src, 0x10);
        GB_FIELD(void*, p, 0x10) = c;
        if (c != nullptr) AddRefTrap(c);
        ReleaseFreeGuard g{p, 0x38, 0x10};
        String* s18 = reinterpret_cast<String*>(p + 0x18);
        String* src18 = reinterpret_cast<String*>(src + 0x18);
        s18->data = s18->buf;
        sub_1400883a0(s18, src18->data, src18->length);
        g.p = nullptr;
        *dest = p;
        return 0;
    }
    default:
        break;
    }
    if (op != 3) return 0;
    char* p = static_cast<char*>(*dest);
    if (p == nullptr) return 0;
    sub_140acf650(reinterpret_cast<String*>(p + 0x18));
    void* c = GB_FIELD(void*, p, 0x10);
    if (c != nullptr) sub_1400057b0(c);
    sub_140af1ff0(p, 0x38);
    return 0;
}

// 0x140720e30: _M_manager of ReplicaServices(...)::{lambda(unsigned long long)#3}
// functor (0x10 bytes): {pointer, shared_ptr control block}.
std::uint64_t ReplicaServices_LambdaU64_3_Manager(void** dest, void** source, int op) {
    return ManagerPtrCtrl16(dest, source, op, GB_GP(char, 0x140ca0110));
}

// 0x140720f00: _M_manager of ReplicaServices(...)::{lambda()#1}
// functor (0x10 bytes): {pointer, shared_ptr control block}.
std::uint64_t ReplicaServices_LambdaVoid_Manager(void** dest, void** source, int op) {
    return ManagerPtrCtrl16(dest, source, op, GB_GP(char, 0x140ca0100));
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14071fd60, gt::lua_bridge::sub_14071fd60)
GB_HOOK(0x1407209b0, gt::lua_bridge::StartImpl_LambdaStringView_Manager)
GB_HOOK(0x140720ae0, gt::lua_bridge::ReplicaServices_LambdaU64_1_Manager)
GB_HOOK(0x140720c20, gt::lua_bridge::ReplicaServices_LambdaReadRequest_Manager)
GB_HOOK(0x140720cf0, gt::lua_bridge::ReplicaServices_LambdaU64_2_Manager)
GB_HOOK(0x140720e30, gt::lua_bridge::ReplicaServices_LambdaU64_3_Manager)
GB_HOOK(0x140720f00, gt::lua_bridge::ReplicaServices_LambdaVoid_Manager)
