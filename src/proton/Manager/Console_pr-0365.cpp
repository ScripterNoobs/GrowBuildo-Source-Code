// Batch pr-0365 (index 364), Proton SDK shared/Manager/Console.cpp.
//
//  * 0x1405d1290  Console::Console()       signal ctor (sub_140083290), deque<string>
//                                         zeroed + _M_initialize_map (sub_140252540),
//                                         m_maxLines = 100. On unwind the signal's
//                                         shared_ptr is released (inlined ~signal).
//  * 0x1405d1320  Console::~Console()      (vtable 0x140ba71f0 slot 0) inlined
//                                         ~deque<string> and ~signal.
//  * 0x1405d1510  Console::GetAsSingleString()  result += m_log[i] + "\n" for every
//                                         line; deque size/index arithmetic as the
//                                         binary does it (GCC 16 _Deque_iterator).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_364_types.hpp"

extern "C" {
void sub_140083290(void* sig);                                 // boost::signals2::signal ctor
void sub_140252540(void* deque);                               // deque<string>::_M_initialize_map
void sub_140ad2260(void* s, std::uint64_t n);                  // basic_string::reserve
void sub_140ad2390(void* s, const char* p, std::uint64_t n);   // basic_string::_M_append
}

namespace proton {

using namespace proton::b364;

namespace {
// Full sp_counted_base::release() as inlined by the binary.
inline void SpRelease(void* pn) {
    if (__atomic_sub_fetch(&F<std::int32_t>(pn, 0x8), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto vt = F<std::uintptr_t>(pn, 0);
    F<void (*)(void*)>(reinterpret_cast<void*>(vt), 0x10)(pn);  // dispose()
    WeakRelease(pn);
}
inline void DelStr(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
}  // namespace

void Console_ctor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07f90) + 0x10;
    sub_140083290(At(self, 0x8));
    OnUnwind g{[&] {
        F<std::uintptr_t>(self, 0x8) = GB_G(std::uintptr_t, 0x140d08c20) + 0x10;
        void* pn = F<void*>(self, 0x18);
        if (pn) sub_140001a90(pn);
    }};
    F<std::uint64_t>(self, 0x28) = 0;
    F<std::uint64_t>(self, 0x30) = 0;
    for (std::uintptr_t o = 0x38; o < 0x78; o += 8) F<std::uint64_t>(self, o) = 0;
    sub_140252540(At(self, 0x28));
    g.disarm();
    F<std::int32_t>(self, 0x20) = 100;
}

void Console_dtor(void* self)
{
    char** finishNode = F<char**>(self, 0x70);
    RawString* finishCur = F<RawString*>(self, 0x58);
    RawString* finishFirst = F<RawString*>(self, 0x60);
    RawString* startCur = F<RawString*>(self, 0x38);
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07f90) + 0x10;
    RawString* startLast = F<RawString*>(self, 0x48);
    char** startNode = F<char**>(self, 0x50);

    char** node = startNode + 1;
    if (node < finishNode) {
        do {
            RawString* s = reinterpret_cast<RawString*>(*node);
            RawString* e = reinterpret_cast<RawString*>(*node + 0x200);
            do {
                DelStr(s);
                ++s;
            } while (e != s);
            ++node;
        } while (node < finishNode);
    } else if (finishNode == startNode) {
        for (RawString* s = startCur; finishCur != s; ++s) DelStr(s);
        goto free_map;
    }
    for (RawString* s = startCur; startLast != s; ++s) DelStr(s);
    for (RawString* s = finishFirst; finishCur != s; ++s) DelStr(s);

free_map:
    if (void* map = F<void*>(self, 0x28)) {
        char** n = F<char**>(self, 0x50);
        char** end = F<char**>(self, 0x70) + 1;
        if (n < end) {
            do {
                sub_140af1ff0(*n, 0x200);
                ++n;
            } while (n < end);
            map = F<void*>(self, 0x28);
        }
        sub_140af1ff0(map, F<std::uint64_t>(self, 0x30) * 8);
    }

    void* pn = F<void*>(self, 0x18);
    F<std::uintptr_t>(self, 0x8) = GB_G(std::uintptr_t, 0x140d08c20) + 0x10;
    if (pn) SpRelease(pn);
}

RawString* Console_GetAsSingleString(RawString* result, void* self)
{
    StrInitEmpty(result);
    auto size = [&]() -> std::uint64_t {
        std::uint64_t fnode = F<std::uint64_t>(self, 0x70);
        std::int64_t nodes = static_cast<std::int64_t>(fnode - F<std::uint64_t>(self, 0x50)) >> 3;
        nodes = nodes - 1 + (fnode < 1 ? 1 : 0);
        std::int64_t r = (nodes << 4) +
                         (static_cast<std::int64_t>(F<std::uint64_t>(self, 0x58) - F<std::uint64_t>(self, 0x60)) >> 5) +
                         (static_cast<std::int64_t>(F<std::uint64_t>(self, 0x48) - F<std::uint64_t>(self, 0x38)) >> 5);
        return static_cast<std::uint64_t>(r);
    };
    if (size() == 0) return result;

    OnUnwind rGuard{[&] { sub_140acf650(result); }};
    std::uint32_t i = 0;
    do {
        char* startCur = F<char*>(self, 0x38);
        std::int64_t off = static_cast<std::int64_t>(i) +
                           (static_cast<std::int64_t>(reinterpret_cast<std::uint64_t>(startCur) -
                                                      F<std::uint64_t>(self, 0x40)) >> 5);
        RawString* elem;
        if (off >= 0 && off <= 15) {
            elem = reinterpret_cast<RawString*>(startCur + 32 * static_cast<std::uint64_t>(i));
        } else {
            std::int64_t nodeOff = off >= 0 ? (off >> 4)
                                            : static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) >> 4));
            char** startNode = F<char**>(self, 0x50);
            elem = reinterpret_cast<RawString*>(startNode[nodeOff] + (off - nodeOff * 16) * 32);
        }
        std::uint64_t n = elem->n;
        const char* p = elem->p;

        RawString tmp;
        StrInitEmpty(&tmp);
        OnUnwind tGuard{[&] { sub_140acf650(&tmp); }};
        sub_140ad2260(&tmp, n + 1);
        if (0x7ffffffffffffffeull - tmp.n < n) sub_140b99a30(GB_GP(const char, 0x140c8cce9));
        sub_140ad2390(&tmp, p, n);
        if (tmp.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c8cce9));
        sub_140ad2390(&tmp, GB_GP(const char, 0x140c8ceb0), 1);  // "\n"
        if (0x7ffffffffffffffeull - result->n < tmp.n) sub_140b99a30(GB_GP(const char, 0x140c8cce9));
        sub_140ad2390(result, tmp.p, tmp.n);
        tGuard.disarm();
        DelStr(&tmp);
        ++i;
    } while (static_cast<std::uint64_t>(i) < size());
    rGuard.disarm();
    return result;
}

}  // namespace proton

GB_HOOK(0x1405d1290, proton::Console_ctor)
GB_HOOK(0x1405d1320, proton::Console_dtor)
GB_HOOK(0x1405d1510, proton::Console_GetAsSingleString)
