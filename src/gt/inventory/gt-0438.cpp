// Batch gt-0438 (index 437), inventory part: 0x140729be0 reads the
// "storefront banner" string value for `key` from a std::map<std::string,
// Value> (node: Value type byte +0x70, 4 = string; string data +0x40,
// length +0x48).  Missing key -> empty string.
// Translated from text/chunks/14071eae0.asm (line 10015..) and Hex-Rays.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

#include "../../include_pending/batch_437_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);       // __cxa_throw
void sub_140ac61e0(void* e);                                          // exception dtor
void sub_140ac60b0(void* exc, const void* what);                      // ctor(const std::string&)
void sub_140085a30(void* out, const char* lhs, const void* rhs);      // operator+(const char*, const string&)
void* sub_140ad0ee0(void* str, const char* s);                        // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                             // string(string&&)
void sub_140acf650(void* str);                                        // string::~string
void* sub_140666100(void* map, const char* key, std::uint64_t len);   // map<string,Value>::find
void sub_1400883a0(void* str, const char* p, std::uint64_t n);        // string::_M_construct(p, p + n)
}

namespace gt::inventory {
namespace {

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

struct StrGuard {
    CxxString s;
    ~StrGuard() { sub_140acf650(&s); }
};

}  // namespace

CxxString* StorefrontBannerString(CxxString* result, char* map, const CxxString* key) {
    char* end = map + 0x8;
    char* node = static_cast<char*>(sub_140666100(map, key->ptr, key->length));
    if (node == end) {
        result->buf[0] = 0;
        result->ptr = result->buf;
        result->length = 0;
        return result;
    }
    std::uint64_t n;
    if (GB_FIELD(std::uint8_t, node, 0x70) != 4 || (n = GB_FIELD(std::uint64_t, node, 0x48)) == 0) {
        ExcGuard g{sub_140af2120(16), true};
        {
            StrGuard a;
            sub_140085a30(&a.s, GB_GP(const char, 0x140ca05a6), key);  // "storefront banner "
            void* r = sub_140ad0ee0(&a.s, GB_GP(const char, 0x140ca05b9));  // " must be a nonempty string"
            StrGuard b;
            sub_140ad27c0(&b.s, r);
            sub_140ac60b0(g.e, &b.s);
        }
        g.armed = false;
        sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    result->ptr = result->buf;
    sub_1400883a0(result, GB_FIELD(const char*, node, 0x40), n);
    return result;
}

}  // namespace gt::inventory

GB_HOOK(0x140729be0, gt::inventory::StorefrontBannerString)
