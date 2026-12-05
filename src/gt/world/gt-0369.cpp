// Batch gt-0369 (index 368, 0x1405da5d0 .. 0x1405da8ec).
//
//   0x1405da5d0  std::string::replace(iterator i1, iterator i2, const char* k1,
//                const char* k2) instantiation: builds a temporary string from
//                [k1, k2) (inlined _M_construct) and calls _M_replace. Callers
//                ignore rax, so the function is written as void.
//   0x1405da6f0  GL shader-pipeline teardown: deletes every live program of the
//                variant table at 0x140dec480+0x10c8 (stride 0x28) and of the
//                function-local static std::vector<uint32_t*> at 0x140dedd80
//                (guard 0x140dedd98, atexit dtor sub_1405d9190), resets current
//                program fields, clears glGetError, zeroes the leading word.
//                Returns 0.
//   0x1405da840  boost::function functor_manager<F>::manage for a functor
//                stored in-place as one pointer (typeid at 0x140c8e6c0).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_368_types.hpp"

extern "C" {
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");   // memcpy (CRT import thunk)
void sub_140af1ff0(void* p, std::uint64_t n);                                    // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                           // string::_M_replace
void sub_140acf650(void* str);                                                   // string::_M_dispose
int sub_140af2500(void* guard);                                                  // __cxa_guard_acquire
void sub_140af2630(void* guard);                                                 // __cxa_guard_release
int sub_140001460(void (*fn)());                                                 // atexit
void sub_1405d9190();                                                            // dtor of the static vector
bool sub_140a847f0(const void* self, const void* other);                         // std::type_info::operator==
}

namespace gt::world {

using b368::FunctionBuffer;
using b368::RawString;

namespace {
// Landing pad of 0x1405da5d0: dispose the temporary, then resume unwinding.
struct TempStringGuard {
    RawString* s;
    ~TempStringGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};
}  // namespace

// 0x1405da5d0
void String_ReplaceRange(RawString* self, char* i1, char* i2, const char* k1, const char* k2) {
    RawString tmp;
    tmp.ptr = tmp.local;
    tmp.length = 0;
    std::uint64_t len = static_cast<std::uint64_t>(k2 - k1);
    if (len > 0xf) {
        std::uint64_t cap = len;
        char* p = sub_140ad2550(&tmp, &cap, 0);
        tmp.ptr = p;
        tmp.capacity = cap;
        sub_1409e1470(p, k1, len);
        len = cap;
        tmp.ptr[len] = 0;
    } else if (len == 1) {
        tmp.local[0] = static_cast<char>(*k1);
        tmp.local[1] = 0;
    } else if (len == 0) {
        tmp.local[0] = 0;
    } else {
        sub_1409e1470(tmp.local, k1, len);
        tmp.ptr[len] = 0;
    }
    tmp.length = len;
    {
        TempStringGuard guard{&tmp};
        sub_140acf670(self, static_cast<std::uint64_t>(i1 - self->ptr),
                      static_cast<std::uint64_t>(i2 - i1), tmp.ptr, len);
        guard.s = nullptr;
    }
    if (tmp.ptr != tmp.local) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);
}

// 0x1405da6f0
std::uint64_t ShaderPipeline_DeleteAllPrograms() {
    using PfnDeleteProgram = void (*)(std::uint32_t);
    using PfnUseProgram = void (*)(std::uint32_t);
    using PfnGetError = std::uint32_t (*)();

    std::uint8_t* const pipe = GB_G(std::uint8_t*, 0x140d04970);             // -> 0x140dec480
    PfnDeleteProgram* const del = GB_G(PfnDeleteProgram*, 0x140d04910);      // -> 0x140dee260

    for (std::uint8_t* p = pipe + 0x10c8; p != pipe + 0x1348; p += 0x28) {
        std::uint32_t* prog = reinterpret_cast<std::uint32_t*>(p);
        if (*prog != 0) {
            (*del)(*prog);
            *prog = 0;
        }
    }
    if (*reinterpret_cast<std::uint32_t*>(pipe + 0x1348) != 0) {
        GB_G(PfnUseProgram, 0x140df0b80)(0);
        *reinterpret_cast<std::uint32_t*>(pipe + 0x1348) = 0;
    }
    std::uint8_t* const guard = GB_G(std::uint8_t*, 0x140d04860);            // -> 0x140dedd98
    *reinterpret_cast<std::uint32_t*>(pipe + 0x134c) = 0;

    // layout: std::vector<uint32_t*> { begin, end, end_of_storage }
    std::uint32_t*** vec = GB_G(std::uint32_t***, 0x140d093b0);              // -> 0x140dedd80
    if (*guard == 0) {
        vec = GB_G(std::uint32_t***, 0x140d093b0);
        if (sub_140af2500(guard) != 0) {
            vec[2] = nullptr;
            vec[0] = nullptr;
            vec[1] = nullptr;
            sub_140001460(sub_1405d9190);
            sub_140af2630(guard);
        }
    }
    std::uint32_t** end = vec[1];
    std::uint32_t** begin = vec[0];
    if (end != begin) {
        std::uint64_t i = 0;
        do {
            std::uint32_t* prog = begin[i];
            if (*prog != 0) {
                if (prog == *reinterpret_cast<std::uint32_t**>(pipe + 0x1368))
                    *reinterpret_cast<std::uint32_t**>(pipe + 0x1368) = nullptr;
                (*del)(*prog);
                *prog = 0;
                end = vec[1];
                begin = vec[0];
            }
            ++i;
        } while (i < static_cast<std::uint64_t>((end - begin)));
    }
    GB_G(PfnGetError, 0x140df4e28)();
    *reinterpret_cast<std::uint16_t*>(pipe) = 0;
    return 0;
}

// 0x1405da840
void FunctorManager_Manage(void** in_buffer, FunctionBuffer* out_buffer, int op) {
    switch (op) {
        case 0:  // clone
            out_buffer->obj_ptr = *in_buffer;
            break;
        case 1:  // move
            out_buffer->obj_ptr = *in_buffer;
            *in_buffer = nullptr;
            break;
        case 2:  // destroy
            out_buffer->obj_ptr = nullptr;
            break;
        case 3: {  // check_functor_type
            bool eq = sub_140a847f0(out_buffer->obj_ptr, GB_GP(const void, 0x140c8e6c0));
            out_buffer->obj_ptr = eq ? static_cast<void*>(in_buffer) : nullptr;
            break;
        }
        default:  // get_functor_type_tag
            out_buffer->obj_ptr = const_cast<void*>(GB_GP(const void, 0x140c8e6c0));
            out_buffer->qualifiers = 0;
            break;
    }
}

}  // namespace gt::world

GB_HOOK(0x1405da5d0, gt::world::String_ReplaceRange)
GB_HOOK(0x1405da6f0, gt::world::ShaderPipeline_DeleteAllPrograms)
GB_HOOK(0x1405da840, gt::world::FunctorManager_Manage)
