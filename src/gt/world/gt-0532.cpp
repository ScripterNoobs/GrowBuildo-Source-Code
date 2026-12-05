// Batch gt-0532 (index 531): gt-app functions at 0x140922aa0..0x14092dee2.
// Only the two small helpers are translated here (see work/manifest/batch_531.json
// for the four large Lua-bridge argument parsers that are left for a dedicated pass).
// Translated from text/chunks/140922aa0.asm and the ida-full Hex-Rays output.
//
// 0x140928800: std::get<6>(variant) on a variant whose index byte is at +0x30
//   and whose alternative 6 is a std::map<std::string, ...> (header +0x08,
//   leftmost +0x18; node key std::string data +0x20, size +0x28).  Every map key
//   must equal one entry of a {size, data} string_view array; otherwise
//   std::runtime_error("unknown option: " + key) is thrown.  Returns the variant.
// 0x14092bf80: calls the std::function held by **self (a 72-byte trivially
//   destructible result returned through the hidden pointer, argument = the
//   object stored right after the std::function at +0x20) and returns byte
//   +0x38 of the result; 0 when the std::function is empty.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac60b0(void* e, void* what);                         // std::runtime_error::runtime_error(const std::string&)
void sub_140ac61e0(void* e);                                     // std::runtime_error::~runtime_error
void sub_140acf650(void* s);                                     // std::string::~basic_string (_M_dispose)
void* sub_140aec260(void* node);                                 // std::_Rb_tree_increment
// memcmp: the original calls its import thunk 0x1409e1468 (resolves by name)
[[noreturn]] void sub_140b83300(std::uint32_t valueless);        // std::__throw_bad_variant_access(bool)
// original code
void* sub_140085a30(void* out_str, const char* lhs, const void* rhs);  // std::operator+(const char*, const std::string&)
}

namespace gt::world {

namespace {

struct StrView {           // {size, data}
    std::uint64_t size;
    const char* data;
};
static_assert(sizeof(StrView) == 0x10);

struct StrViewList {       // {pointer, count}
    const StrView* items;
    std::uint64_t count;
};

// Cleanup pads of the throw sequence: destroy the message string, then free
// the exception object (only while the constructor has not completed).
struct ThrowGuard {
    void* e;
    void* msg;
    ~ThrowGuard() {
        if (msg != nullptr) sub_140acf650(msg);
        if (e != nullptr) sub_140af2410(e);
    }
};

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

}  // namespace

// 0x140928800
void* CheckKnownOptions_140928800(void* variant, const StrViewList* allowed) {
    std::uint8_t index = F<std::uint8_t>(variant, 0x30);
    const StrView* begin = allowed->items;
    std::uint64_t count = allowed->count;
    if (index != 6) {
        sub_140b83300(index == 0xFF ? 1u : 0u);
    }
    void* node = F<void*>(variant, 0x18);
    void* header = static_cast<char*>(variant) + 0x8;
    if (header == node) return variant;
    const StrView* end = begin + count;
    for (;;) {
        const StrView* it = begin;
        if (end != begin) {
            std::uint64_t len = F<std::uint64_t>(node, 0x28);
            if (len != 0) {
                const void* key = F<const void*>(node, 0x20);
                for (; it != end; ++it) {
                    if (len == it->size && std::memcmp(it->data, key, len) == 0) break;
                }
            } else {
                for (; it != end; ++it) {
                    if (it->size == 0) break;
                }
            }
        }
        if (end == it) {
            void* e = sub_140af2120(0x10);
            alignas(8) unsigned char msg[0x20];
            {
                ThrowGuard g{e, nullptr};
                // "unknown option: "
                sub_140085a30(msg, GB_GP(const char, 0x140cd5089),
                              static_cast<char*>(node) + 0x20);
                g.msg = msg;
                sub_140ac60b0(e, msg);
                g.e = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
        }
        node = sub_140aec260(node);
        if (header == node) return variant;
    }
}

// 0x14092bf80
std::uint64_t CallResultFlag_14092bf80(void** self) {
    char* fn = static_cast<char*>(*self);
    std::uint32_t r = 0;
    if (F<void*>(fn, 0x10) != nullptr) {
        alignas(8) unsigned char result[72];
        using Invoker = void (*)(void* result, void* functor, void* arg);
        F<Invoker>(fn, 0x18)(result, fn, fn + 0x20);
        r = result[0x38];
    }
    return r;
}

}  // namespace gt::world

GB_HOOK(0x140928800, gt::world::CheckKnownOptions_140928800)
GB_HOOK(0x14092bf80, gt::world::CallResultFlag_14092bf80)
