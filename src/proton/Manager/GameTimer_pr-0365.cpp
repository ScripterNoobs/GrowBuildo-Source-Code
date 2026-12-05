// Batch pr-0365 (index 364), Proton SDK shared/Manager/GameTimer.cpp.
//
//  * 0x1405d1760  GetSystemTimeAccurateRangeChecked(): function statics
//                 tick 0x140df0b10, lasttick 0x140df0b14, guard 0x140df0b18;
//                 GetSystemTimeAccurate() inlined (QPC block behind refptr
//                 0x140d098f0: +0 freq, +8 start, +0x10 counter, +0x18 last ms).
//  * 0x1405d1850  GameTimer::SetLockedTimestepMS(int)   (g_lastGameTime store
//                 removed by LTO; m_tickHistory.clear() inlined)
//  * 0x1405d18e0  GameTimer::~GameTimer()   (vtable 0x140ba71d0 slot 0)
//  * 0x1405d1960  GameTimer::Update()       (deque<float> push_back/pop_front,
//                 _M_reallocate_map inlined, all as in the binary)
//  * 0x1405d1ed0  GameTimer::Reset()
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_364_types.hpp"

extern "C" {
__declspec(dllimport) int __stdcall QueryPerformanceCounter(std::int64_t* count);
int __cxa_guard_acquire(std::uint64_t* g);
void __cxa_guard_release(std::uint64_t* g);
void __cxa_guard_abort(std::uint64_t* g);
std::uint32_t sub_1405d1760();
}

namespace proton {

using namespace proton::b364;

namespace {

inline std::int64_t SystemTimeAccurate() {
    char* q = GB_G(char*, 0x140d098f0);
    QueryPerformanceCounter(&F<std::int64_t>(q, 0x10));
    std::int64_t r = (F<std::int64_t>(q, 0x10) - F<std::int64_t>(q, 0x8)) * 1000 / F<std::int64_t>(q, 0);
    F<std::int64_t>(q, 0x18) = r;
    return r;
}

// deque<float>::clear() as inlined (frees nodes start.node+1 .. finish.node,
// finish = start); stores to the timer fields are done by the callers.
inline void FreeTailNodes(void* self, char** from, char** end) {
    while (from < end) {
        sub_140af1ff0(*from, 0x200);
        ++from;
    }
}

}  // namespace

std::uint32_t GetSystemTimeAccurateRangeChecked()
{
    std::uint64_t* guard = GB_GP(std::uint64_t, 0x140df0b18);
    std::uint32_t& tick = GB_G(std::uint32_t, 0x140df0b10);
    std::uint32_t& lasttick = GB_G(std::uint32_t, 0x140df0b14);
    if (__atomic_load_n(reinterpret_cast<std::uint8_t*>(guard), __ATOMIC_ACQUIRE) == 0 &&
        __cxa_guard_acquire(guard) != 0) {
        OnUnwind g{[&] { __cxa_guard_abort(guard); }};
        lasttick = static_cast<std::uint32_t>(SystemTimeAccurate());
        g.disarm();
        __cxa_guard_release(guard);
    }
    std::uint32_t thisTick = static_cast<std::uint32_t>(SystemTimeAccurate());
    std::uint32_t change = thisTick - lasttick;
    lasttick = thisTick;
    std::uint32_t c = 100;
    if (change <= c) c = change;
    tick = c + tick;
    return tick;
}

void GameTimer_SetLockedTimestepMS(void* self, std::int32_t ms)
{
    std::uint64_t s0 = F<std::uint64_t>(self, 0x40), s1 = F<std::uint64_t>(self, 0x48);
    std::uint64_t s2 = F<std::uint64_t>(self, 0x50), s3 = F<std::uint64_t>(self, 0x58);
    char** end = F<char**>(self, 0x78) + 1;
    char** from = reinterpret_cast<char**>(s3) + 1;
    F<std::int32_t>(self, 0x84) = ms;
    F<std::int32_t>(self, 0x80) = 0;
    F<std::int32_t>(self, 0x18) = 0;
    F<std::uint64_t>(self, 0x1c) = 0;
    F<std::uint64_t>(self, 0x8) = 0;
    F<std::uint64_t>(self, 0x10) = 0;
    FreeTailNodes(self, from, end);
    F<std::uint64_t>(self, 0x60) = s0;
    F<std::uint64_t>(self, 0x68) = s1;
    F<std::uint64_t>(self, 0x70) = s2;
    F<std::uint64_t>(self, 0x78) = s3;
}

void GameTimer_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07fb0) + 0x10;
    if (F<void*>(self, 0x30) != nullptr) {
        char** n = F<char**>(self, 0x58);
        char** end = F<char**>(self, 0x78) + 1;
        while (n < end) {
            sub_140af1ff0(*n, 0x200);
            ++n;
        }
        sub_140af1ff0(F<void*>(self, 0x30), F<std::uint64_t>(self, 0x38) << 3);
    }
}

void GameTimer_Update(void* self)
{
    std::int32_t locked = F<std::int32_t>(self, 0x84);
    if (locked != 0) {
        std::int32_t t = F<std::int32_t>(self, 0x8) + locked;
        F<std::int32_t>(self, 0x28) = locked;
        F<std::int32_t>(self, 0xc) = t;
        F<std::int32_t>(self, 0x8) = t;
        if (F<std::uint8_t>(self, 0x24) == 0) {
            std::int32_t s = F<std::int32_t>(self, 0x80);
            F<std::int32_t>(self, 0x14) += locked;
            F<std::int32_t>(self, 0x18) += 3;
            F<std::int32_t>(self, 0x80) = locked + s + 3;
        }
        std::int32_t fps = 1000 / locked;
        F<float>(self, 0x2c) = static_cast<float>(locked) / GB_G(float, 0x140c8d660);  // 20.0f
        F<std::int32_t>(self, 0x1c) = fps;
        return;
    }

    std::int32_t now = static_cast<std::int32_t>(sub_1405d1760());
    char** finishNode = F<char**>(self, 0x78);
    F<std::int32_t>(self, 0xc) = now;
    std::int32_t delta = now - F<std::int32_t>(self, 0x8);
    if (delta > 100) delta = 100;
    std::int64_t notNull = finishNode != nullptr ? 1 : 0;
    float fdelta = static_cast<float>(delta);
    F<std::int32_t>(self, 0x28) = delta;

    float* cur = F<float*>(self, 0x60);
    std::int64_t finishCount;  // (finish.cur - finish.first) / 4 after the push
    if (cur != F<float*>(self, 0x70) - 1) {
        *cur = fdelta;
        ++cur;
        finishCount = (reinterpret_cast<std::int64_t>(cur) - F<std::int64_t>(self, 0x68)) >> 2;
    } else {
        // _M_push_back_aux
        char** startNode = F<char**>(self, 0x58);
        std::int64_t nodeBytes = reinterpret_cast<std::int64_t>(finishNode) - reinterpret_cast<std::int64_t>(startNode);
        std::int64_t oldNodesM1 = nodeBytes >> 3;
        std::int64_t sz = ((reinterpret_cast<std::int64_t>(cur) - F<std::int64_t>(self, 0x68)) >> 2) +
                          ((oldNodesM1 - notNull) << 7) +
                          ((F<std::int64_t>(self, 0x50) - F<std::int64_t>(self, 0x40)) >> 2);
        if (sz == 0x1fffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c8ceb8));
        char** map = F<char**>(self, 0x30);
        std::uint64_t mapSize = F<std::uint64_t>(self, 0x38);
        if (mapSize - static_cast<std::uint64_t>((reinterpret_cast<std::int64_t>(finishNode) -
                                                  reinterpret_cast<std::int64_t>(map)) >> 3) <= 1) {
            // _M_reallocate_map(1, false)
            std::uint64_t newNumNodes = static_cast<std::uint64_t>(oldNodesM1 + 2);
            std::int64_t copyBytes = reinterpret_cast<std::int64_t>(finishNode + 1) - reinterpret_cast<std::int64_t>(startNode);
            char** newStart;
            if (newNumNodes * 2 < mapSize) {
                newStart = map + ((mapSize - newNumNodes) >> 1);
                if (copyBytes > 8)
                    newStart = static_cast<char**>(std::memmove(newStart, startNode, static_cast<std::size_t>(copyBytes)));
                else if (copyBytes == 8)
                    *newStart = *startNode;
            } else {
                std::uint64_t grow = mapSize != 0 ? mapSize : 1;
                std::uint64_t n = grow + mapSize;
                std::uint64_t newMapSize = n + 2;
                char** newMap = static_cast<char**>(sub_140af2030(newMapSize * 8));
                newStart = newMap + ((n - static_cast<std::uint64_t>(oldNodesM1)) >> 1);
                if (copyBytes > 8)
                    newStart = static_cast<char**>(std::memmove(newStart, startNode, static_cast<std::size_t>(copyBytes)));
                else if (copyBytes == 8)
                    *newStart = *startNode;
                sub_140af1ff0(map, mapSize * 8);
                F<char**>(self, 0x30) = newMap;
                F<std::uint64_t>(self, 0x38) = newMapSize;
            }
            char* first = *newStart;
            F<char**>(self, 0x58) = newStart;
            finishNode = reinterpret_cast<char**>(reinterpret_cast<char*>(newStart) + nodeBytes);
            F<char*>(self, 0x48) = first;
            F<char*>(self, 0x50) = first + 0x200;
        }
        char* node = static_cast<char*>(sub_140af2030(0x200));
        ++finishNode;
        *finishNode = node;
        *F<float*>(self, 0x60) = fdelta;
        F<char*>(self, 0x70) = node + 0x200;
        F<char**>(self, 0x78) = finishNode;
        F<char*>(self, 0x68) = node;
        notNull = 1;
        cur = reinterpret_cast<float*>(node);
        finishCount = 0;
    }

    char** startNode = F<char**>(self, 0x58);
    float* startLast = F<float*>(self, 0x50);
    F<float*>(self, 0x60) = cur;
    float* startCur = F<float*>(self, 0x40);
    std::int64_t partial = (((reinterpret_cast<std::int64_t>(finishNode) - reinterpret_cast<std::int64_t>(startNode)) >> 3) -
                            notNull) << 7;
    partial += finishCount;
    std::uint64_t size = static_cast<std::uint64_t>(partial + ((reinterpret_cast<std::int64_t>(startLast) -
                                                                reinterpret_cast<std::int64_t>(startCur)) >> 2));
    if (size > 8) {
        // pop_front
        if (startCur == startLast - 1) {
            sub_140af1ff0(F<void*>(self, 0x48), 0x200);
            char** sn = F<char**>(self, 0x58);
            char** fn = F<char**>(self, 0x78);
            startCur = reinterpret_cast<float*>(sn[1]);
            startNode = sn + 1;
            F<char**>(self, 0x58) = startNode;
            F<float*>(self, 0x48) = startCur;
            F<float*>(self, 0x50) = startCur + 0x80;
            std::int64_t r = (reinterpret_cast<std::int64_t>(fn) - reinterpret_cast<std::int64_t>(startNode)) >> 3;
            r = r - 1 + (reinterpret_cast<std::uint64_t>(fn) < 1 ? 1 : 0);
            r = (r << 7) + ((F<std::int64_t>(self, 0x60) - F<std::int64_t>(self, 0x68)) >> 2);
            F<float*>(self, 0x40) = startCur;
            size = static_cast<std::uint64_t>(r + 0x80);
        } else {
            ++startCur;
            std::int64_t d = (reinterpret_cast<std::int64_t>(startLast) - reinterpret_cast<std::int64_t>(startCur)) >> 2;
            F<float*>(self, 0x40) = startCur;
            size = static_cast<std::uint64_t>(partial + d);
        }
    }

    float avg;
    if (size == 0) {
        float z = 0.0f;
        avg = z / z;
    } else {
        std::int64_t base = (reinterpret_cast<std::int64_t>(startCur) - F<std::int64_t>(self, 0x48)) >> 2;
        float sum = 0.0f;
        std::uint32_t i = 0;
        std::uint64_t idx = 0;
        do {
            std::int64_t off = static_cast<std::int64_t>(idx) + base;
            float* p;
            if (off >= 0 && off <= 0x7f) {
                p = startCur + idx;
            } else {
                std::int64_t nodeOff = off >= 0 ? (off >> 7)
                                                : static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) >> 7));
                p = reinterpret_cast<float*>(startNode[nodeOff]) + (off - (nodeOff << 7));
            }
            sum = sum + *p;
            ++i;
            idx = i;
        } while (idx < size);
        avg = sum / static_cast<float>(static_cast<std::int64_t>(size));
    }

    std::int32_t oldDelta = F<std::int32_t>(self, 0x28);
    std::int32_t timeMS = F<std::int32_t>(self, 0xc);
    std::int32_t newDelta = static_cast<std::int32_t>(avg);
    std::int32_t tickDiff = oldDelta - newDelta;
    F<std::int32_t>(self, 0x28) = newDelta;
    if (static_cast<std::uint32_t>(tickDiff - 1) > 3) tickDiff = 0;
    F<std::int32_t>(self, 0x8) = timeMS - tickDiff;
    if (F<std::uint8_t>(self, 0x24) == 0) {
        std::int32_t s = F<std::int32_t>(self, 0x80);
        F<std::int32_t>(self, 0x14) += newDelta;
        F<std::int32_t>(self, 0x18) += 3;
        F<std::int32_t>(self, 0x80) = newDelta + s + 3;
    }
    std::int32_t fpsTemp = F<std::int32_t>(self, 0x20);
    F<float>(self, 0x2c) = static_cast<float>(newDelta) / GB_G(float, 0x140c8d660);
    if (F<std::uint32_t>(self, 0x10) < static_cast<std::uint32_t>(timeMS)) {
        F<std::int32_t>(self, 0x1c) = fpsTemp;
        F<std::int32_t>(self, 0x10) = timeMS + 1000;
        F<std::int32_t>(self, 0x20) = 1;
    } else {
        F<std::int32_t>(self, 0x20) = fpsTemp + 1;
    }
}

void GameTimer_Reset(void* self)
{
    if (F<std::int32_t>(self, 0x84) != 0) {
        F<std::int32_t>(self, 0x80) = 0;
        std::uint64_t s0 = F<std::uint64_t>(self, 0x40), s1 = F<std::uint64_t>(self, 0x48);
        char** end = F<char**>(self, 0x78) + 1;
        char** from = F<char**>(self, 0x58) + 1;
        F<std::int32_t>(self, 0x18) = 0;
        std::uint64_t s2 = F<std::uint64_t>(self, 0x50), s3 = F<std::uint64_t>(self, 0x58);
        F<std::uint64_t>(self, 0x1c) = 0;
        F<std::uint64_t>(self, 0x8) = 0;
        F<std::uint64_t>(self, 0x10) = 0;
        FreeTailNodes(self, from, end);
        F<std::uint8_t>(self, 0x24) = 0;
        F<std::uint64_t>(self, 0x60) = s0;
        F<std::uint64_t>(self, 0x68) = s1;
        F<std::uint64_t>(self, 0x70) = s2;
        F<std::uint64_t>(self, 0x78) = s3;
    } else {
        std::uint32_t t = sub_1405d1760();
        F<std::uint8_t>(self, 0x24) = 0;
        F<std::uint32_t>(self, 0xc) = t;
        F<std::uint32_t>(self, 0x8) = t;
        F<std::uint64_t>(self, 0x1c) = 0;
        F<std::int32_t>(self, 0x10) = 0;
    }
    F<std::uint32_t>(self, 0x2c) = 0x3f800000u;  // 1.0f
}

}  // namespace proton

GB_HOOK(0x1405d1760, proton::GetSystemTimeAccurateRangeChecked)
GB_HOOK(0x1405d1850, proton::GameTimer_SetLockedTimestepMS)
GB_HOOK(0x1405d18e0, proton::GameTimer_dtor)
GB_HOOK(0x1405d1960, proton::GameTimer_Update)
GB_HOOK(0x1405d1ed0, proton::GameTimer_Reset)
