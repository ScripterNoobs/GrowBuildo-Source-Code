// Batch gt-0367 (index 366, 0x1405d9680 .. 0x1405d9dfc).
//
//   0x1405d9680  std::vector<Pod90>::operator=(const vector&) for a trivially
//                copyable 0x90-byte element (libstdc++ inlined; memmove/memcpy
//                via the CRT import thunks, single-element case copied inline).
//   0x1405d9890  std::vector<unsigned char>::_M_range_insert(pos, first, last)
//                (forward-iterator overload; "vector::_M_range_insert" length
//                error).  The vectorised byte loops of the original are the
//                inlined __uninitialized_move_a / __uninitialized_copy_a of
//                non-overlapping ranges and are written as plain byte loops.
//                Translated from the assembly (Hex-Rays dropped memmove
//                arguments and rendered the final memmove tail-call as JUMPOUT).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_366_types.hpp"

extern "C" {
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");   // memcpy (CRT import thunk)
void* sub_1409e1478(void* d, const void* s, std::uint64_t n) __asm__("memmove");  // memmove (CRT import thunk)
void* sub_140af2030(std::uint64_t n);                                            // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);                                    // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                               // std::__throw_length_error
}

namespace gt::world {

namespace {
// Inlined single-element (0x90 bytes) copy: nine unaligned 16-byte load/store pairs.
inline void copy_pod90(std::uint8_t* d, const std::uint8_t* s) {
    for (int i = 0; i < 0x90; i += 0x10) {
        std::uint8_t tmp[16];
        __builtin_memcpy(tmp, s + i, 16);
        __builtin_memcpy(d + i, tmp, 16);
    }
}
}  // namespace

// 0x1405d9680
void VectorPod90_Assign(RawVector<Pod90>* self, const RawVector<Pod90>* other) {
    if (other == self) return;
    std::uint8_t* src_end = reinterpret_cast<std::uint8_t*>(other->end);   // rax
    std::uint8_t* dst = reinterpret_cast<std::uint8_t*>(self->begin);      // r10
    std::uint8_t* src = reinterpret_cast<std::uint8_t*>(other->begin);     // rdx
    std::uint64_t n = static_cast<std::uint64_t>(src_end - src);            // rsi (bytes)
    std::uint64_t cap = static_cast<std::uint64_t>(
        reinterpret_cast<std::uint8_t*>(self->end_of_storage) - dst);       // r11
    if (cap < n) {
        void* mem = sub_140af2030(n);
        std::uint8_t* nb = static_cast<std::uint8_t*>(sub_1409e1470(mem, src, n));
        if (dst != nullptr) sub_140af1ff0(dst, cap);
        self->begin = reinterpret_cast<Pod90*>(nb);
        self->end_of_storage = reinterpret_cast<Pod90*>(nb + n);
        self->end = reinterpret_cast<Pod90*>(nb + n);
        return;
    }
    std::uint8_t* finish = reinterpret_cast<std::uint8_t*>(self->end);    // rcx
    std::uint64_t size = static_cast<std::uint64_t>(finish - dst);         // r8 / r11
    if (size >= n) {
        if (static_cast<std::int64_t>(n) > 0x90) {
            sub_1409e1478(dst, src, n);
            self->end = reinterpret_cast<Pod90*>(reinterpret_cast<std::uint8_t*>(self->begin) + n);
            return;
        }
        if (n == 0x90) {
            copy_pod90(dst, src);
            self->end = reinterpret_cast<Pod90*>(reinterpret_cast<std::uint8_t*>(self->begin) + 0x90);
            return;
        }
        self->end = reinterpret_cast<Pod90*>(dst + n);
        return;
    }
    if (static_cast<std::int64_t>(size) >= 0x90) {
        if (static_cast<std::int64_t>(size) > 0x90)
            sub_1409e1478(dst, src, size);
        else
            copy_pod90(dst, src);
        finish = reinterpret_cast<std::uint8_t*>(self->end);
        dst = reinterpret_cast<std::uint8_t*>(self->begin);
        src_end = reinterpret_cast<std::uint8_t*>(other->end);
        src = reinterpret_cast<std::uint8_t*>(other->begin);
        size = static_cast<std::uint64_t>(finish - dst);
    }
    std::uint8_t* mid = src + size;
    std::int64_t rest = src_end - mid;
    if (rest > 0) {
        sub_1409e1470(finish, mid, static_cast<std::uint64_t>(rest));
        self->end = reinterpret_cast<Pod90*>(reinterpret_cast<std::uint8_t*>(self->begin) + n);
        return;
    }
    self->end = reinterpret_cast<Pod90*>(dst + n);
}

// 0x1405d9890
void VectorU8_RangeInsert(RawVector<std::uint8_t>* self, std::uint8_t* pos,
                          const std::uint8_t* first, const std::uint8_t* last) {
    if (first == last) return;
    std::uint8_t* old_finish = self->end;                              // r15
    std::uint8_t* old_eos = self->end_of_storage;                      // [rsp+0x28]
    std::uint64_t n = static_cast<std::uint64_t>(last - first);       // r13
    if (static_cast<std::uint64_t>(old_eos - old_finish) >= n) {
        std::uint64_t elems_after = static_cast<std::uint64_t>(old_finish - pos);  // rbx
        if (n < elems_after) {
            std::uint8_t* from = old_finish - n;                       // rdx
            for (std::uint64_t i = 0; i != n; ++i) old_finish[i] = from[i];
            self->end += n;
            std::int64_t mv = from - pos;                              // r8
            std::uint8_t* to = old_finish + (pos - from);              // rcx
            if (mv > 1)
                sub_1409e1478(to, pos, static_cast<std::uint64_t>(mv));
            else if (mv == 1)
                *to = *pos;
            if (static_cast<std::int64_t>(n) > 1)
                sub_1409e1478(pos, first, n);
            else if (n == 1)
                *pos = *first;
            return;
        }
        const std::uint8_t* mid = first + elems_after;
        std::int64_t tail = last - mid;
        std::uint8_t* f;
        if (tail > 0) {
            sub_1409e1470(old_finish, mid, static_cast<std::uint64_t>(tail));
            f = self->end;
        } else {
            f = old_finish;
        }
        f += n - elems_after;
        self->end = f;
        std::uint8_t* r = f;
        if (pos != old_finish) {
            std::uint64_t cnt = static_cast<std::uint64_t>(old_finish - pos);
            for (std::uint64_t i = 0; i != cnt; ++i) f[i] = pos[i];
            r = self->end;
        }
        self->end = r + elems_after;
        if (static_cast<std::int64_t>(elems_after) > 1)
            sub_1409e1478(pos, first, elems_after);
        else if (elems_after == 1)
            *pos = *first;
        return;
    }
    std::uint8_t* old_start = self->begin;                             // rsi
    std::uint64_t size = static_cast<std::uint64_t>(old_finish - old_start);
    if (0x7fffffffffffffffull - size < n)
        sub_140b99a30(GB_GP(const char, 0x140c8d6d5));                 // "vector::_M_range_insert"
    std::uint64_t len = (n >= size ? n : size) + size;                 // r12
    if (len > 0x7fffffffffffffffull) len = 0x7fffffffffffffffull;
    std::uint8_t* new_start = static_cast<std::uint8_t*>(sub_140af2030(len));  // rbx
    std::uint8_t* d = new_start;
    if (pos != old_start) {
        std::uint64_t cnt = static_cast<std::uint64_t>(pos - old_start);
        for (std::uint64_t i = 0; i != cnt; ++i) new_start[i] = old_start[i];
        d = new_start + cnt;
    }
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_1409e1470(d, first, n));
    std::uint8_t* new_finish = p + n;                                  // rdi
    if (pos != old_finish) {
        std::uint64_t rest = static_cast<std::uint64_t>(old_finish - pos);
        std::uint8_t* at = new_finish;
        new_finish += rest;
        sub_1409e1470(at, pos, rest);
    }
    if (old_start != nullptr)
        sub_140af1ff0(old_start, static_cast<std::uint64_t>(old_eos - old_start));
    self->begin = new_start;
    self->end = new_finish;
    self->end_of_storage = new_start + len;
}

}  // namespace gt::world

GB_HOOK(0x1405d9680, gt::world::VectorPod90_Assign)
GB_HOOK(0x1405d9890, gt::world::VectorU8_RangeInsert)
