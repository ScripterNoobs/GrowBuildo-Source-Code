// Batch gt-0542 (index 541): two std::swap<T> instantiations for a
// { std::string, std::string } element (0x40 bytes), used by sort/heap helpers
// (callers 0x140963516.., 0x14096587d..). Both bodies are the inlined generic
// swap: T tmp = move(a); a = move(b); b = move(tmp); ~tmp. The inlined
// std::string move ctor / move assignment call memcpy (import thunk
// 0x1409e1470) for long local copies and operator delete(void*, size_t)
// (0x140af1ff0) when the temporaries own heap storage.
#include <utility>
#include <gb/hook.hpp>
#include "../../include_pending/batch_541_types.hpp"

namespace gt::lua_bridge {

void SwapStringPair_140962a80(StringPair40* a, StringPair40* b) {
    StringPair40 tmp = std::move(*a);
    *a = std::move(*b);
    *b = std::move(tmp);
}

// Identical code for a second instantiation of the same element layout.
void SwapStringPair_140962f40(StringPair40* a, StringPair40* b) {
    StringPair40 tmp = std::move(*a);
    *a = std::move(*b);
    *b = std::move(tmp);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140962a80, gt::lua_bridge::SwapStringPair_140962a80)
GB_HOOK(0x140962f40, gt::lua_bridge::SwapStringPair_140962f40)
