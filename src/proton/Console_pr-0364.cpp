// Batch pr-0364 (index 363), Proton SDK: shared/Manager/Console.cpp part
// (Console deleting destructor and its std::deque<std::string> map growth).
//
// Console layout: +0x00 vptr, +0x08 boost::signals2::signal (vptr +0x08,
//   pimpl px +0x10, pn +0x18), +0x28 std::deque<std::string> m_log
//   (map +0x28, map_size +0x30, start{cur,first,last,node} +0x38..+0x50,
//    finish{cur,first,last,node} +0x58..+0x70); sizeof == 0x78.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_363_types.hpp"

extern "C" {
void* memmove(void* dst, const void* src, std::size_t n);
}

namespace proton {

using b363::At;
using b363::RawString;

namespace {

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

inline void DestroyRange(RawString* first, RawString* last) {
    for (; first != last; ++first) StrDispose(first);
}

}  // namespace

// 0x1405cd5b0  Console deleting destructor
void Console_DeletingDtor(void* self)
{
    RawString** finishNode = At<RawString**>(self, 0x70);
    RawString* finishCur = At<RawString*>(self, 0x58);
    RawString* finishFirst = At<RawString*>(self, 0x60);
    RawString* startCur = At<RawString*>(self, 0x38);
    At<void*>(self, 0) = b363::VtblFromRefptr(0x140d07f90);
    RawString* startLast = At<RawString*>(self, 0x48);
    RawString** startNode = At<RawString**>(self, 0x50);

    // std::deque<std::string>::_M_destroy_data_aux
    RawString** node = startNode + 1;
    if (node < finishNode) {
        do {
            RawString* buf = *node;
            DestroyRange(buf, buf + 16);
            ++node;
        } while (node < finishNode);
        DestroyRange(startCur, startLast);
        DestroyRange(finishFirst, finishCur);
    } else if (finishNode == startNode) {
        DestroyRange(startCur, finishCur);
    } else {
        DestroyRange(startCur, startLast);
        DestroyRange(finishFirst, finishCur);
    }

    // ~_Deque_base
    void* map = At<void*>(self, 0x28);
    if (map != nullptr) {
        RawString** n = At<RawString**>(self, 0x50);
        RawString** end = At<RawString**>(self, 0x70) + 1;
        for (; n < end; ++n) sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(At<void*>(self, 0x28), At<std::uint64_t>(self, 0x30) * 8);
    }

    // ~signal: vptr, release pimpl shared_ptr
    void* ctrl = At<void*>(self, 0x18);
    At<void*>(self, 8) = b363::VtblFromRefptr(0x140d08c20);
    if (ctrl != nullptr &&
        __atomic_sub_fetch(&At<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        if (__atomic_sub_fetch(&At<std::int32_t>(ctrl, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            using Destroy = void (*)(void*);
            Destroy d = GB_VCALL(void(void*), ctrl, 0x18);
            if (d == &sub_1400014a0)
                GB_VCALL(void(void*), ctrl, 0x8)(ctrl);
            else
                d(ctrl);
        }
    }
    sub_140af1ff0(self, 0x78);
}

// 0x1405cec00  std::deque<std::string>::_M_reallocate_map(1, false)  (constprop)
void ConsoleDeque_ReallocateMapBack(void* dq)
{
    std::uint8_t* finishNode = At<std::uint8_t*>(dq, 0x48);
    std::uint8_t* startNode = At<std::uint8_t*>(dq, 0x28);
    std::uint64_t mapSize = At<std::uint64_t>(dq, 8);
    std::int64_t span = finishNode - startNode;     // (old_num_nodes - 1) * 8
    std::uint64_t oldm1 = static_cast<std::uint64_t>(span >> 3);
    std::uint64_t newNum = oldm1 + 2;
    std::uint64_t bytes = static_cast<std::uint64_t>(finishNode + 8 - startNode);
    std::uint8_t** newStart;

    if (newNum * 2 < mapSize) {
        newStart = At<std::uint8_t**>(dq, 0) + ((mapSize - newNum) >> 1);
        if (reinterpret_cast<std::uint8_t*>(newStart) < startNode) {
            if (static_cast<std::int64_t>(bytes) > 8)
                memmove(newStart, startNode, bytes);
            else if (bytes == 8)
                *newStart = *reinterpret_cast<std::uint8_t**>(startNode);
        } else {
            std::uint8_t* dst = reinterpret_cast<std::uint8_t*>(newStart) + span + 8 - bytes;
            if (static_cast<std::int64_t>(bytes) > 8)
                memmove(dst, startNode, bytes);
            else if (bytes == 8)
                *reinterpret_cast<std::uint8_t**>(dst) = *reinterpret_cast<std::uint8_t**>(startNode);
        }
    } else {
        std::uint64_t grow = mapSize != 0 ? mapSize : 1;
        std::uint64_t t = grow + mapSize;
        std::uint64_t newMapSize = t + 2;
        std::uint8_t** newMap = static_cast<std::uint8_t**>(sub_140af2030(newMapSize * 8));
        newStart = newMap + ((t - oldm1) >> 1);
        if (static_cast<std::int64_t>(bytes) > 8)
            memmove(newStart, startNode, bytes);
        else if (bytes == 8)
            *newStart = *reinterpret_cast<std::uint8_t**>(startNode);
        sub_140af1ff0(At<void*>(dq, 0), mapSize * 8);
        At<std::uint8_t**>(dq, 0) = newMap;
        At<std::uint64_t>(dq, 8) = newMapSize;
    }

    std::uint8_t* first = *newStart;
    At<std::uint8_t*>(dq, 0x18) = first;
    At<std::uint8_t**>(dq, 0x28) = newStart;
    std::uint8_t** finish = reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(newStart) + span);
    At<std::uint8_t*>(dq, 0x20) = first + 0x200;
    std::uint8_t* ffirst = *finish;
    At<std::uint8_t**>(dq, 0x48) = finish;
    At<std::uint8_t*>(dq, 0x38) = ffirst;
    At<std::uint8_t*>(dq, 0x40) = ffirst + 0x200;
}

}  // namespace proton

GB_HOOK(0x1405cd5b0, proton::Console_DeletingDtor)
GB_HOOK(0x1405cec00, proton::ConsoleDeque_ReallocateMapBack)
