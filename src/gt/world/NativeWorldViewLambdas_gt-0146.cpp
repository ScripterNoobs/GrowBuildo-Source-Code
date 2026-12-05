// Batch gt-0146 (index 145): four NativeWorldView std::function invokers at
// 0x14025a160..0x14025a3f1 (text/chunks/14024e4c0.asm line 12383 ff.).
// Translated from the disassembly; Hex-Rays lost the float/stack arguments
// and rendered the landing pads as JUMPOUTs.
//
// std::function layout (GCC): _Any_data storage +0x00, _M_manager +0x10,
// _M_invoker +0x18.  The captured object (*functor) holds a
// std::function<void(Event&)> at +0x20 (manager +0x30, invoker +0x38).
//
// Event (0x58 bytes, built by 0x140793ae0): byte type +0x00 (= 0x19),
// u32 +0x08, u32 +0x14, floats +0x18/+0x1c/+0x20/+0x24, self pointer +0x38,
// std::vector storage begin +0x40 / finish +0x48 / end_of_storage +0x50
// (freed with sized operator delete in the landing pad / epilogue).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
// original code
void* sub_140793ae0(void* ev, float a, float b, float c, float d, std::int32_t e, std::int32_t f);
void sub_140213aa0(void* self, void* msg, void* a3, std::uint64_t a4, std::uint64_t a5);
}

namespace gt::world {

namespace {

struct alignas(8) Event58 {
    std::uint8_t bytes[0x58];
    ~Event58() {
        std::uint8_t* begin = *reinterpret_cast<std::uint8_t**>(bytes + 0x40);
        if (begin != nullptr) {
            std::uint8_t* eos = *reinterpret_cast<std::uint8_t**>(bytes + 0x50);
            sub_140af1ff0(begin, static_cast<std::uint64_t>(eos - begin));
        }
    }
};

using EventInvoker = void (*)(void* storage, void* ev);

inline void DispatchEvent(std::uint8_t* cap, Event58& ev) {
    if (*reinterpret_cast<void**>(cap + 0x30) == nullptr) sub_140b99cb0();
    EventInvoker inv = *reinterpret_cast<EventInvoker*>(cap + 0x38);
    inv(cap + 0x20, ev.bytes);
}

}  // namespace

// 0x14025a160: invoker of a void() lambda capturing six references
// (capture block *functor: [0] msg, [1] &ptr->{+4,+8}, [2] a3, [3] a4, [4] a5, [5] self).
void Lambda_14025a160(void** functor) {
    void** cap = static_cast<void**>(*functor);
    std::uint8_t* msg = static_cast<std::uint8_t*>(cap[0]);
    std::uint64_t a4 = reinterpret_cast<std::uint64_t>(cap[3]);
    std::uint8_t* src = *static_cast<std::uint8_t**>(cap[1]);
    *reinterpret_cast<std::uint32_t*>(msg + 0x28) = *reinterpret_cast<std::uint32_t*>(src + 4);
    void* a3 = cap[2];
    *reinterpret_cast<std::uint32_t*>(msg + 0x2c) = *reinterpret_cast<std::uint32_t*>(src + 8);
    sub_140213aa0(cap[5], msg, a3, a4, reinterpret_cast<std::uint64_t>(cap[4]));
}

// 0x14025a1a0: invoker (float&&, float&&, float&&, float&&, int&&, int&&)
void Lambda_14025a1a0(void** functor, float* a, float* b, float* c, float* d,
                      std::int32_t* e, std::int32_t* f) {
    std::uint8_t* cap = static_cast<std::uint8_t*>(*functor);
    Event58 ev;
    sub_140793ae0(ev.bytes, *a, *b, *c, *d, *e, *f);
    DispatchEvent(cap, ev);
}

// 0x14025a260: invoker with an unused first argument
void Lambda_14025a260(void** functor, void* /*unused*/, float* a, float* b, float* c,
                      float* d, std::int32_t* e, std::int32_t* f) {
    std::uint8_t* cap = static_cast<std::uint8_t*>(*functor);
    Event58 ev;
    sub_140793ae0(ev.bytes, *a, *b, *c, *d, *e, *f);
    DispatchEvent(cap, ev);
}

// 0x14025a330: identical body to 0x14025a260 (different lambda type)
void Lambda_14025a330(void** functor, void* /*unused*/, float* a, float* b, float* c,
                      float* d, std::int32_t* e, std::int32_t* f) {
    std::uint8_t* cap = static_cast<std::uint8_t*>(*functor);
    Event58 ev;
    sub_140793ae0(ev.bytes, *a, *b, *c, *d, *e, *f);
    DispatchEvent(cap, ev);
}

}  // namespace gt::world

GB_HOOK(0x14025a160, gt::world::Lambda_14025a160)
GB_HOOK(0x14025a1a0, gt::world::Lambda_14025a1a0)
GB_HOOK(0x14025a260, gt::world::Lambda_14025a260)
GB_HOOK(0x14025a330, gt::world::Lambda_14025a330)
