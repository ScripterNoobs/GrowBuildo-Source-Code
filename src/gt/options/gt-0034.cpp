// Batch gt-0034 (batch index 33): three helpers of the options/settings area.
//   0x14009bfd0  devirtualised `delete *holder` (unique_ptr reset style)
//   0x14009c050  std::vector<unsigned char>::_M_assign_aux(first, last)
//   0x14009c180  std::vector<Record118>::_M_default_append(n)  (stride 0x118)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_options.hpp>

extern "C" {
void sub_140014ff0(void* self);              // destructor body (object size 0x115f0)
void sub_1405bfad0(void* self);              // destructor body (object size 0xa58)
void* sub_140af2030(std::uint64_t size);     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);  // std::__throw_length_error
}

namespace gt::options {

// 0x14009bfd0: clears the byte behind the pointer stored at 0x140d09940, then
// deletes *holder through its deleting destructor (vtable slot +0x8), with the
// two known final types devirtualised exactly like the original.
void sub_14009bfd0(void** holder) {
    void* obj = *holder;
    *GB_G(std::uint8_t*, 0x140d09940) = 0;
    auto fn = GB_VCALL(void(void*), obj, 0x8);
    if (fn == GB_FNP(void(void*), 0x140015c90)) {
        sub_140014ff0(obj);
        sub_140af1ff0(obj, 0x115f0);
        return;
    }
    if (fn == GB_FNP(void(void*), 0x1405c0190)) {
        sub_1405bfad0(obj);
        sub_140af1ff0(obj, 0xa58);
        return;
    }
    fn(obj);
}

// 0x14009c050: std::vector<unsigned char>::_M_assign_aux(first, last).
void sub_14009c050(RawVector<std::uint8_t>* v, const std::uint8_t* first, const std::uint8_t* last) {
    std::uint8_t* start = v->begin;
    std::uint64_t cap = static_cast<std::uint64_t>(v->end_of_storage - start);
    std::int64_t n = last - first;
    if (cap < static_cast<std::uint64_t>(n)) {
        if (n < 0)
            sub_140b99a30(GB_GP(const char, 0x140bc8090));  // "cannot create std::vector larger than max_size()"
        auto* p = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        std::memcpy(p, first, static_cast<std::size_t>(n));
        if (start != nullptr)
            sub_140af1ff0(start, cap);
        v->begin = p;
        v->end = p + n;
        v->end_of_storage = p + n;
        return;
    }
    std::uint8_t* fin = v->end;
    std::int64_t size = fin - start;
    if (static_cast<std::uint64_t>(size) >= static_cast<std::uint64_t>(n)) {
        std::uint8_t* new_end = start + n;
        if (n > 1) {
            std::memmove(start, first, static_cast<std::size_t>(n));
            fin = v->end;
        } else if (n == 1) {
            *start = *first;
            fin = v->end;
        }
        if (new_end != fin)
            v->end = new_end;
        return;
    }
    const std::uint8_t* mid = first + size;
    if (size > 1) {
        std::memmove(start, first, static_cast<std::size_t>(size));
        fin = v->end;
    } else if (size == 1) {
        *start = *first;
        fin = v->end;
    }
    std::int64_t rem = last - mid;
    if (rem > 0)
        fin = static_cast<std::uint8_t*>(std::memcpy(fin, mid, static_cast<std::size_t>(rem))) + rem;
    v->end = fin;
}

namespace {
inline void ValueInitRecord118(Record118* r) {
    std::memset(r, 0, sizeof(Record118));
    r->tree_0f0.left = &r->tree_0f0;
    r->tree_0f0.right = &r->tree_0f0;
}

inline std::uint64_t Count118(const Record118* a, const Record118* b) {
    std::int64_t bytes = reinterpret_cast<const char*>(b) - reinterpret_cast<const char*>(a);
    return static_cast<std::uint64_t>(bytes >> 3) * 0xaf8af8af8af8af8bull;
}
}  // namespace

// 0x14009c180: std::vector<Record118>::_M_default_append(n). The binary
// assumes n != 0 (do/while loops); returns the new end pointer in rax.
Record118* sub_14009c180(RawVector<Record118>* v, std::uint64_t n) {
    Record118* fin = v->end;
    if (Count118(fin, v->end_of_storage) >= n) {
        Record118* p = fin;
        std::uint64_t k = n;
        do {
            ValueInitRecord118(p);
            ++p;
        } while (--k != 0);
        Record118* r = reinterpret_cast<Record118*>(reinterpret_cast<char*>(fin) + n * 0x118);
        v->end = r;
        return r;
    }
    constexpr std::uint64_t kMax = 0x75075075075075ull;
    Record118* old = v->begin;
    std::int64_t bytes = reinterpret_cast<char*>(fin) - reinterpret_cast<char*>(old);
    std::uint64_t size = static_cast<std::uint64_t>(bytes >> 3) * 0xaf8af8af8af8af8bull;
    if (kMax - size < n)
        sub_140b99a30(GB_GP(const char, 0x140bc80c1));  // "vector::_M_default_append"
    std::uint64_t len = (n >= size ? n : size) + size;
    if (len > kMax)
        len = kMax;
    std::uint64_t alloc = len * 0x118;
    auto* mem = static_cast<char*>(sub_140af2030(alloc));
    auto* p = reinterpret_cast<Record118*>(mem + bytes);
    auto* stop = reinterpret_cast<Record118*>(mem + bytes + n * 0x118);
    do {
        ValueInitRecord118(p);
        ++p;
    } while (p != stop);
    auto* dst = reinterpret_cast<Record118*>(mem);
    for (Record118* src = old; src != fin; ++src, ++dst) {
        std::memcpy(dst->pod_000, src->pod_000, sizeof(dst->pod_000));
        RbTreeHeader& s = src->tree_0f0;
        RbTreeHeader& d = dst->tree_0f0;
        void* root = s.parent;
        if (root != nullptr) {
            d.color = s.color;
            d.parent = root;
            d.left = s.left;
            d.right = s.right;
            d.node_count = s.node_count;
            GB_FIELD(void*, root, 0x8) = &d;  // root->_M_parent = &header
            s.parent = nullptr;
            s.left = &s;
            s.right = &s;
            s.node_count = 0;
        } else {
            d.color = 0;
            d.parent = nullptr;
            d.left = &d;
            d.right = &d;
            d.node_count = 0;
        }
    }
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->end_of_storage) -
                                                      reinterpret_cast<char*>(old)));
    v->begin = reinterpret_cast<Record118*>(mem);
    auto* r = reinterpret_cast<Record118*>(mem + (n + size) * 0x118);
    v->end = r;
    v->end_of_storage = reinterpret_cast<Record118*>(mem + alloc);
    return r;
}

}  // namespace gt::options

GB_HOOK(0x14009bfd0, gt::options::sub_14009bfd0)
GB_HOOK(0x14009c050, gt::options::sub_14009c050)
GB_HOOK(0x14009c180, gt::options::sub_14009c180)
