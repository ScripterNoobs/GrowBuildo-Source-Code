// gt-0548: store-button entry helpers (StoreButtonEntry, 0xe0 bytes) used by
// 0x1409bc300, plus Lua 5.4 lexer pieces that share the address range
// (llex / luaX_next / esccheck cold part - library code, skipped, see the
// batch manifest).
//
//   0x1409b93a0  StoreButtonEntry default construction
//   0x1409b94e0  std::vector<StoreButtonEntry>::push_back(StoreButtonEntry&&)
//                (with the inlined _M_realloc_append)
//   0x1409bb330  std::vector<StoreButtonRecord18>::_M_assign_aux(first, last)
//
// The vectors are handled through their raw begin/end/cap layout so that the
// throw paths call the original std::__throw_length_error (0x140b99a30), which
// the original image does not export under its mangled name.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include <utility>

#include <gb/hook.hpp>
#include "../../include_pending/batch_547_types.hpp"

extern "C" [[noreturn]] void sub_140b99a30(const char* what);  // std::__throw_length_error

namespace gt::inventory {

namespace {

// Inline move construction of one element (string moves steal heap buffers or
// copy the local buffer; the records vector is stolen and zeroed).
inline void StoreButtonEntry_MoveConstruct(StoreButtonEntry* d, StoreButtonEntry* s) {
    d->value_00 = s->value_00;
    new (&d->string_08) std::string(std::move(s->string_08));
    new (&d->string_28) std::string(std::move(s->string_28));
    d->value_48 = s->value_48;
    new (&d->string_50) std::string(std::move(s->string_50));
    new (&d->texture_70) std::string(std::move(s->texture_70));
    d->value_90 = s->value_90;
    d->records_98 = s->records_98;
    s->records_98.begin = nullptr;
    s->records_98.end = nullptr;
    s->records_98.cap = nullptr;
    d->flag_b0 = s->flag_b0;
    new (&d->string_b8) std::string(std::move(s->string_b8));
    d->value_d8 = s->value_d8;
}

// Element destructor (same order as 0x14063ae30).
inline void StoreButtonEntry_Destroy(StoreButtonEntry* s) {
    s->string_b8.~basic_string();
    if (s->records_98.begin != nullptr)
        ::operator delete(s->records_98.begin,
                          static_cast<std::size_t>(reinterpret_cast<char*>(s->records_98.cap) -
                                                   reinterpret_cast<char*>(s->records_98.begin)));
    s->texture_70.~basic_string();
    s->string_50.~basic_string();
    s->string_28.~basic_string();
    s->string_08.~basic_string();
}

}  // namespace

// 0x1409b93a0 (308 bytes): construct a StoreButtonEntry in place.
void StoreButtonEntry_Construct(StoreButtonEntry* self) {
    self->value_00 = 10;
    new (&self->string_08) std::string();
    new (&self->string_28) std::string();
    self->value_48 = 0;
    new (&self->string_50) std::string();
    new (&self->texture_70) std::string("interface/large/store_buttons.rttex", 35);
    self->value_90 = 0;
    self->records_98.begin = nullptr;
    self->records_98.end = nullptr;
    self->records_98.cap = nullptr;
    self->flag_b0 = true;
    new (&self->string_b8) std::string();
    self->value_d8 = 0;
}

// 0x1409b94e0 (7752 bytes): vector<StoreButtonEntry>::push_back(T&&).
void StoreButtonEntryVec_PushBack(StoreButtonEntryVec* vec, StoreButtonEntry* value) {
    StoreButtonEntry* end = vec->end;
    if (end != vec->cap) {
        StoreButtonEntry_MoveConstruct(end, value);
        vec->end = end + 1;
        return;
    }

    // _M_realloc_append
    constexpr std::size_t kMaxSize = 0x92492492492492ull;  // PTRDIFF_MAX / 0xe0
    StoreButtonEntry* old_begin = vec->begin;
    std::size_t size = static_cast<std::size_t>(end - old_begin);
    if (size == kMaxSize)
        sub_140b99a30("vector::_M_realloc_append");
    std::size_t len = size + (size != 0 ? size : 1);
    if (len > kMaxSize)
        len = kMaxSize;
    std::size_t bytes = len * sizeof(StoreButtonEntry);
    StoreButtonEntry* new_begin = static_cast<StoreButtonEntry*>(::operator new(bytes));

    StoreButtonEntry_MoveConstruct(new_begin + size, value);

    StoreButtonEntry* dst = new_begin;
    for (StoreButtonEntry* src = old_begin; src != end; ++src, ++dst) {
        StoreButtonEntry_MoveConstruct(dst, src);
        StoreButtonEntry_Destroy(src);
    }
    StoreButtonEntry* new_end = dst + 1;

    if (old_begin != nullptr)
        ::operator delete(old_begin,
                          static_cast<std::size_t>(reinterpret_cast<char*>(vec->cap) -
                                                   reinterpret_cast<char*>(old_begin)));
    vec->end = new_end;
    vec->begin = new_begin;
    vec->cap = reinterpret_cast<StoreButtonEntry*>(reinterpret_cast<char*>(new_begin) + bytes);
}

// 0x1409bb330 (325 bytes): vector<StoreButtonRecord18>::_M_assign_aux for a
// forward range [first, last) (memmove-based std::copy with the one-element
// special case, memcpy-based uninitialized copy).
void StoreButtonRecord18Vec_Assign(StoreButtonRecord18Vec* vec, const StoreButtonRecord18* first,
                                   const StoreButtonRecord18* last) {
    char* begin = reinterpret_cast<char*>(vec->begin);
    const char* f = reinterpret_cast<const char*>(first);
    const char* l = reinterpret_cast<const char*>(last);
    std::ptrdiff_t n = l - f;  // bytes
    std::ptrdiff_t cap_bytes = reinterpret_cast<char*>(vec->cap) - begin;

    if (static_cast<std::size_t>(cap_bytes) < static_cast<std::size_t>(n)) {
        if (static_cast<std::size_t>(n) > 0x7ffffffffffffff8ull)
            sub_140b99a30("cannot create std::vector larger than max_size()");
        char* p = static_cast<char*>(::operator new(static_cast<std::size_t>(n)));
        std::memcpy(p, f, static_cast<std::size_t>(n));
        if (begin != nullptr)
            ::operator delete(begin, static_cast<std::size_t>(cap_bytes));
        vec->begin = reinterpret_cast<StoreButtonRecord18*>(p);
        vec->end = reinterpret_cast<StoreButtonRecord18*>(p + n);
        vec->cap = reinterpret_cast<StoreButtonRecord18*>(p + n);
        return;
    }

    char* cur_end = reinterpret_cast<char*>(vec->end);
    std::ptrdiff_t size_bytes = cur_end - begin;
    if (static_cast<std::size_t>(size_bytes) >= static_cast<std::size_t>(n)) {
        char* new_end = begin;
        if (n > 0x18) {
            new_end = begin + n;
            std::memmove(begin, f, static_cast<std::size_t>(n));
            cur_end = reinterpret_cast<char*>(vec->end);
        } else if (n == 0x18) {
            *reinterpret_cast<StoreButtonRecord18*>(begin) = *first;
            new_end = begin + 0x18;
        }
        if (new_end != cur_end)
            vec->end = reinterpret_cast<StoreButtonRecord18*>(new_end);
        return;
    }

    const char* mid = f + size_bytes;
    if (size_bytes > 0x18) {
        std::memmove(begin, f, static_cast<std::size_t>(size_bytes));
        cur_end = reinterpret_cast<char*>(vec->end);
    } else if (size_bytes == 0x18) {
        *reinterpret_cast<StoreButtonRecord18*>(begin) = *first;
    }
    std::ptrdiff_t rest = l - mid;
    if (rest > 0)
        cur_end = static_cast<char*>(std::memcpy(cur_end, mid, static_cast<std::size_t>(rest))) + rest;
    vec->end = reinterpret_cast<StoreButtonRecord18*>(cur_end);
}

}  // namespace gt::inventory

GB_HOOK(0x1409b93a0, gt::inventory::StoreButtonEntry_Construct)
GB_HOOK(0x1409b94e0, gt::inventory::StoreButtonEntryVec_PushBack)
GB_HOOK(0x1409bb330, gt::inventory::StoreButtonRecord18Vec_Assign)
