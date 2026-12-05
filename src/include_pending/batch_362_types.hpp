// batch_362_types.hpp - layouts observed by batch pr-0363 (index 362).
#pragma once
#include <cstddef>
#include <cstdint>

namespace proton::b362 {

// Proton FontState (shared/GUI/RTFont.h): element of RTFont::m_fontStates and
// of FontStateStack (std::deque<FontState>). Stride 8 proven by the
// "lea rax,[r9+rax*8]" index and the 8-byte deque element moves;
// m_triggerChar compared at +4 in RTFont::IsFontCode.
struct FontState {
    std::uint32_t m_color;       // +0x00
    char m_triggerChar;          // +0x04
    std::uint8_t unknown_05[3];
};
static_assert(offsetof(FontState, m_triggerChar) == 0x4);
static_assert(sizeof(FontState) == 0x8);

// libstdc++ std::deque<T> (GCC __cxx11 ABI, 0x200-byte nodes) seen as raw
// pointers: _M_map, _M_map_size, _M_start{cur,first,last,node},
// _M_finish{cur,first,last,node}.
template <class T>
struct RawDeque {
    T** map;           // +0x00
    std::size_t map_size;  // +0x08
    T* start_cur;      // +0x10
    T* start_first;    // +0x18
    T* start_last;     // +0x20
    T** start_node;    // +0x28
    T* finish_cur;     // +0x30
    T* finish_first;   // +0x38
    T* finish_last;    // +0x40
    T** finish_node;   // +0x48
};
static_assert(offsetof(RawDeque<char>, start_cur) == 0x10);
static_assert(offsetof(RawDeque<char>, start_first) == 0x18);
static_assert(offsetof(RawDeque<char>, start_last) == 0x20);
static_assert(offsetof(RawDeque<char>, start_node) == 0x28);
static_assert(offsetof(RawDeque<char>, finish_cur) == 0x30);
static_assert(offsetof(RawDeque<char>, finish_first) == 0x38);
static_assert(offsetof(RawDeque<char>, finish_node) == 0x48);
static_assert(sizeof(RawDeque<char>) == 0x50);

// boost::function small-object buffer holding a
// boost::_bi::bind_t<void, boost::_mfi::mf{0,1}<...>, list{1,2}<value<T*>...>>:
// the GCC pointer-to-member pair (ptr, adj) followed by the bound object.
struct BoundMemFn {
    std::uintptr_t ptr;   // +0x00 function address, or 1 + vtable offset when odd
    std::intptr_t adj;    // +0x08 this adjustment
    char* obj;            // +0x10 bound object pointer
};
static_assert(offsetof(BoundMemFn, adj) == 0x8);
static_assert(offsetof(BoundMemFn, obj) == 0x10);
static_assert(sizeof(BoundMemFn) == 0x18);

// boost::detail::function::function_buffer as used by functor_manager::manage
// for the type queries (type.type at +0, const/volatile flags at +8/+9).
struct FunctionBufferType {
    const void* type;            // +0x00 (also members.obj_ptr)
    std::uint16_t cv_qualified;  // +0x08 const_qualified, volatile_qualified
};
static_assert(offsetof(FunctionBufferType, cv_qualified) == 0x8);

}  // namespace proton::b362
