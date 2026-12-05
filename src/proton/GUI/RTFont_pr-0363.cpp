// Batch pr-0363 (index 362), Proton SDK shared/GUI/RTFont.cpp.
//
// Converted here (checked against rebuild-asm/text/chunks/1405c51a0.asm):
//  * 0x1405c65d0  RTFont::~RTFont()           (vtable 0x140ba7210 slot 0, RTTI)
//  * 0x1405c6690  RTFont deleting destructor   (slot 1, sizeof(RTFont) == 0x1a8)
//  * 0x1405c7890  RTFont::IsFontCode(const char*, FontStateStack*) with the
//                 inlined std::deque<FontState> pop_front/push_front
//                 (push_front_aux is the original 0x1405c7640).
//  * 0x1405c8140  CL_Vec2f RTFont::MeasureText(const string&, float scale)
//  * 0x1405c8180  same, scale constant-propagated to 1.0f
// MeasureText(rtRectf*, const char*, int, float) is 0x1405c79c0 with the LTO
// argument order (this, rtRectf*, const char*, int len, float scale).
#include <cstddef>
#include <cstdint>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_362_types.hpp"

extern "C" {
void sub_140493560(void* node);              // std::_Rb_tree<...>::_M_erase (RTFont map at +0x158)
void sub_1405cd950(void* surf);              // Surface::~Surface (RTFont::m_surf at +0xc0)
void sub_1405c65d0(void* self);              // RTFont::~RTFont
void sub_1405c7640(void* deque, const void* value);  // deque<FontState>::_M_push_front_aux
void sub_1405c79c0(void* self, float* rectOut, const char* text, std::int32_t len, float scale);
}

namespace proton {

namespace {

using b362::FontState;
using b362::RawDeque;

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// libstdc++ basic_string dtor body: free when not using the local buffer.
inline void DestroyString(void* s) {
    char* p = F<char*>(s, 0x0);
    if (p != static_cast<char*>(s) + 0x10)
        ::operator delete(p, F<std::size_t>(s, 0x10) + 1);
}

}  // namespace

// 0x1405c65d0
void RTFont_dtor(void* self)
{
    F<char*>(self, 0x0) = GB_G(char*, 0x140d07f70) + 0x10;  // vtable for RTFont
    DestroyString(static_cast<char*>(self) + 0x188);
    // std::map at +0x158: _M_erase(root)
    char* node = F<char*>(self, 0x168);
    while (node != nullptr) {
        sub_140493560(F<void*>(node, 0x18));
        char* left = F<char*>(node, 0x10);
        ::operator delete(node, 0x28);
        node = left;
    }
    // std::vector<FontState> m_fontStates at +0x138
    char* fs = F<char*>(self, 0x138);
    if (fs != nullptr)
        ::operator delete(fs, static_cast<std::size_t>(F<char*>(self, 0x148) - fs));
    sub_1405cd950(static_cast<char*>(self) + 0xc0);
    // std::vector at +0xa0
    char* v = F<char*>(self, 0xa0);
    if (v != nullptr)
        ::operator delete(v, static_cast<std::size_t>(F<char*>(self, 0xb0) - v));
}

// 0x1405c6690
void RTFont_deleting_dtor(void* self)
{
    sub_1405c65d0(self);
    ::operator delete(self, 0x1a8);
}

// 0x1405c7890
bool RTFont_IsFontCode(void* self, const char* pText, RawDeque<FontState>* pState)
{
    if (pText[0] != '`')
        return false;
    char c = pText[1];
    if (c == 0)
        return true;
    if (c == '`') {
        // if (pState->size() > 1) pState->pop_front();
        std::uint64_t size =
            static_cast<std::uint64_t>(
                ((reinterpret_cast<std::intptr_t>(pState->finish_node) -
                  reinterpret_cast<std::intptr_t>(pState->start_node)) >> 3) -
                (pState->finish_node != nullptr ? 1 : 0)) * 64 +
            static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(pState->finish_cur) -
                                        reinterpret_cast<std::intptr_t>(pState->finish_first)) >> 3) +
            static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(pState->start_last) -
                                        reinterpret_cast<std::intptr_t>(pState->start_cur)) >> 3);
        if (size > 1) {
            FontState* cur = pState->start_cur;
            if (cur != pState->start_last - 1) {
                pState->start_cur = cur + 1;
            } else {
                ::operator delete(pState->start_first, 0x200);
                FontState** node = pState->start_node + 1;
                FontState* first = *node;
                pState->start_node = node;
                pState->start_first = first;
                pState->start_last = reinterpret_cast<FontState*>(reinterpret_cast<char*>(first) + 0x200);
                pState->start_cur = first;
            }
        }
        return true;
    }
    FontState* states = F<FontState*>(self, 0x138);
    std::intptr_t bytes = reinterpret_cast<std::intptr_t>(F<FontState*>(self, 0x140)) -
                          reinterpret_cast<std::intptr_t>(states);
    std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3);
    if (bytes == 0)
        return false;
    for (std::uint32_t i = 0;;) {
        FontState* fs = &states[i];
        if (c == fs->m_triggerChar) {
            // pState->push_front(*fs)
            FontState* cur = pState->start_cur;
            if (cur == pState->start_first) {
                sub_1405c7640(pState, fs);
            } else {
                --cur;
                *reinterpret_cast<std::uint64_t*>(cur) = *reinterpret_cast<const std::uint64_t*>(fs);
                pState->start_cur = cur;
            }
            return true;
        }
        ++i;
        if (static_cast<std::uint64_t>(i) >= count)
            return false;
    }
}

// 0x1405c8140  CL_Vec2f RTFont::MeasureText(const string &text, float scale)
// layout: std::string {char* data +0, size +8}; CL_Vec2f {x, y}
float* RTFont_MeasureTextVec(float* result, void* self, const void* text, float scale)
{
    float r[4];
    sub_1405c79c0(self, r, F<const char*>(const_cast<void*>(text), 0x0),
                  F<std::int32_t>(const_cast<void*>(text), 0x8), scale);
    result[0] = r[2] - r[0];
    result[1] = r[3] - r[1];
    return result;
}

// 0x1405c8180  RTFont::MeasureText(const string &text) (scale == 1.0f)
float* RTFont_MeasureTextVec1(float* result, void* self, const void* text)
{
    float r[4];
    sub_1405c79c0(self, r, F<const char*>(const_cast<void*>(text), 0x0),
                  F<std::int32_t>(const_cast<void*>(text), 0x8), 1.0f);
    result[0] = r[2] - r[0];
    result[1] = r[3] - r[1];
    return result;
}

}  // namespace proton

GB_HOOK(0x1405c65d0, proton::RTFont_dtor)
GB_HOOK(0x1405c6690, proton::RTFont_deleting_dtor)
GB_HOOK(0x1405c7890, proton::RTFont_IsFontCode)
GB_HOOK(0x1405c8140, proton::RTFont_MeasureTextVec)
GB_HOOK(0x1405c8180, proton::RTFont_MeasureTextVec1)
