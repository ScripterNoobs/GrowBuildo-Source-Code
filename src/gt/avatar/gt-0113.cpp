// Batch gt-0113 (index 112, 0x1401c0dc0 .. 0x1401c9c70), "avatar / players / pets (weak)".
//
// Converted here:
//   0x1401c5b70  (re)binds the native particle-pet frame objects and std::function callbacks
//   0x1401c61c0  empty function (`ret`)
//   0x1401c61d0  operator delete(p, 0x10) tail call (deleting destructor of a 16-byte object)
//   0x1401c61e0  forwarder: (**(obj+8))->sub_140378640(int, float); throws
//                std::logic_error("native particle pet frame unavailable") when null
// Deferred (left as original code, see manifest batch_112.json):
//   0x1401c0dc0, 0x1401c6250, 0x1401c9c70.
//
// std::function objects (libstdc++): 16 bytes _Any_data, _M_manager at +0x10,
// _M_invoker at +0x18.  Manager op 3 == __destroy_functor.  The original
// assigns new lambdas by building a temporary, swapping and destroying the old
// one, sometimes skipping the destroy when the old manager is a known trivial
// one; that is reproduced literally.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using FnManager = std::uint64_t (*)(void* dest, void* src, int op);

struct FnSlot {                 // std::function<...> storage
    void* d0;                   // +0x00 _Any_data word 0
    void* d1;                   // +0x08 _Any_data word 1
    FnManager manager;          // +0x10 _M_manager
    void* invoker;              // +0x18 _M_invoker
};
static_assert(offsetof(FnSlot, d0) == 0x00);
static_assert(offsetof(FnSlot, d1) == 0x08);
static_assert(offsetof(FnSlot, manager) == 0x10);
static_assert(offsetof(FnSlot, invoker) == 0x18);
static_assert(sizeof(FnSlot) == 0x20);

}  // namespace

extern "C" {
void* sub_140af2030(std::uint64_t size);                       // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);               // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                       // __cxa_allocate_exception
void sub_140af2410(void* e);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                 // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                   // std::logic_error::~logic_error

void sub_14038a790(void* obj);                                 // destructor of the 0xe28-byte object
void sub_140365cc0(void* obj, void* key, void* arg);           // ctor of the 0x4f0-byte object
void sub_14024b2a0(void* obj);                                 // destructor of the 0x4f0-byte object
void sub_140386c90(void* obj, void* frame, void* arg, void* key, FnSlot* fa, FnSlot* fb);  // ctor (0xe28)
std::uint64_t sub_140378640(void* obj, std::uint32_t a, float b);

// lambda managers / invokers referenced by address
std::uint64_t sub_140240c20(void*, void*, int);
void sub_140240ba0();
std::uint64_t sub_140240c60(void*, void*, int);
void sub_1402410e0();
std::uint64_t sub_140260470(void*, void*, int);
void sub_140262690();
std::uint64_t sub_1402604b0(void*, void*, int);
void sub_140264360();
std::uint64_t sub_140260500(void*, void*, int);
void sub_1402604f0();
std::uint64_t sub_140373f80(void*, void*, int);
std::uint64_t sub_140260540(void*, void*, int);
void sub_140268db0();
std::uint64_t sub_140260580(void*, void*, int);
void sub_140260570();
std::uint64_t sub_1402605c0(void*, void*, int);
void sub_140263470();
std::uint64_t sub_140260600(void*, void*, int);
void sub_1402645b0();
}

namespace gt::avatar {

// 0x1401c5b70
std::uint64_t sub_1401c5b70(char* self, char* a2, char* key)
{
    char* frame = GB_FIELD(char*, self, 0x1900);
    if (frame == nullptr || key != GB_FIELD(char*, frame, 0x120) ||
        GB_FIELD(std::uint64_t, frame, 0x128) != GB_FIELD(std::uint64_t, key, 0x8)) {
        void* old = GB_FIELD(void*, self, 0x1940);
        GB_FIELD(void*, self, 0x1940) = nullptr;
        if (old != nullptr) {
            sub_14038a790(old);
            sub_140af1ff0(old, 0xe28);
        }
        void* nf = sub_140af2030(0x4f0);
        try {
            sub_140365cc0(nf, key, self + 0x1a18);
        } catch (...) {
            sub_140af1ff0(nf, 0x4f0);
            throw;
        }
        void* prev = GB_FIELD(void*, self, 0x1900);
        GB_FIELD(void*, self, 0x1900) = nf;
        if (prev != nullptr) {
            sub_14024b2a0(prev);
            sub_140af1ff0(prev, 0x4f0);
        }
        GB_FIELD(std::uint8_t, self, 0x1998) = 0;
    }

    if (GB_FIELD(void*, self, 0x1940) == nullptr) {
        void* obj = sub_140af2030(0xe28);
        FnSlot fb{self, nullptr, &sub_140240c60, reinterpret_cast<void*>(&sub_1402410e0)};  // rsp+0x40
        FnSlot fa{self, nullptr, &sub_140240c20, reinterpret_cast<void*>(&sub_140240ba0)};  // rsp+0x60
        try {
            sub_140386c90(obj, GB_FIELD(void*, self, 0x1900), self + 0x1e38, key, &fa, &fb);
        } catch (...) {
            if (fa.manager != nullptr) fa.manager(&fa, &fa, 3);
            if (fb.manager != nullptr) fb.manager(&fb, &fb, 3);
            sub_140af1ff0(obj, 0xe28);
            throw;
        }
        void* old = GB_FIELD(void*, self, 0x1940);
        GB_FIELD(void*, self, 0x1940) = obj;
        if (old != nullptr) {
            sub_14038a790(old);
            sub_140af1ff0(old, 0xe28);
        }
        if (fa.manager != nullptr) fa.manager(&fa, &fa, 3);
        if (fb.manager != nullptr) fb.manager(&fb, &fb, 3);

        FnSlot* s = &GB_FIELD(FnSlot, GB_FIELD(char*, self, 0x1940), 0x568);
        FnSlot tmp = *s;
        s->d0 = self;
        s->d1 = nullptr;
        s->manager = &sub_140260470;
        s->invoker = reinterpret_cast<void*>(&sub_140262690);
        if (tmp.manager != &sub_140260470 && tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
    }

    {
        FnSlot* s = &GB_FIELD(FnSlot, self, 0x9030);
        FnSlot tmp = *s;
        s->d0 = self;
        s->d1 = nullptr;
        s->manager = &sub_1402604b0;
        s->invoker = reinterpret_cast<void*>(&sub_140264360);
        if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
    }

    {
        char* obj = GB_FIELD(char*, self, 0x1940);
        GB_FIELD(char*, obj, 0xa30) = a2;
        // std::map<int, V> find() on the tree at a2+0x148 (header), key at a2+0x188
        char* node = GB_FIELD(char*, a2, 0x150);
        char* found = nullptr;
        if (node != nullptr) {
            char* const header = a2 + 0x148;
            const std::int32_t k = GB_FIELD(std::int32_t, a2, 0x188);
            char* best = header;
            while (node != nullptr) {
                if (k > GB_FIELD(std::int32_t, node, 0x20)) {
                    node = GB_FIELD(char*, node, 0x18);
                } else {
                    best = node;
                    node = GB_FIELD(char*, node, 0x10);
                }
            }
            if (best != header && k >= GB_FIELD(std::int32_t, best, 0x20)) found = best + 0x28;
        }
        GB_FIELD(char*, obj, 0xa38) = found;
    }

    GB_FIELD(char*, GB_FIELD(char*, self, 0x1900), 0x1e0) = a2;
    GB_FIELD(std::int32_t, self, 0x1960) = GB_FIELD(std::int32_t, a2, 0x38);
    GB_FIELD(std::int32_t, self, 0x1964) = GB_FIELD(std::int32_t, a2, 0x3c);
    GB_FIELD(char*, self, 0x1968) = a2 + 0x68;
    GB_FIELD(char*, self, 0x1970) = a2;
    {
        FnSlot* s = &GB_FIELD(FnSlot, self, 0x8f10);
        FnSlot tmp = *s;
        s->d0 = self;
        s->d1 = nullptr;
        s->manager = &sub_140260500;
        s->invoker = reinterpret_cast<void*>(&sub_1402604f0);
        if (tmp.manager != nullptr && tmp.manager != &sub_140373f80) tmp.manager(&tmp, &tmp, 3);
    }
    {
        FnSlot* s = &GB_FIELD(FnSlot, self, 0x8f70);
        FnSlot tmp = *s;
        s->d0 = nullptr;
        s->d1 = nullptr;
        s->manager = &sub_140260540;
        s->invoker = reinterpret_cast<void*>(&sub_140268db0);
        if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
    }
    {
        FnSlot* s = &GB_FIELD(FnSlot, self, 0x1e88);
        FnSlot tmp = *s;
        s->d0 = self;
        s->d1 = nullptr;
        s->manager = &sub_140260580;
        s->invoker = reinterpret_cast<void*>(&sub_140260570);
        if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
    }
    {
        FnSlot* s = &GB_FIELD(FnSlot, GB_FIELD(char*, self, 0x1940), 0x6c8);
        FnSlot tmp = *s;
        s->d0 = self;
        s->d1 = nullptr;
        s->manager = &sub_1402605c0;
        s->invoker = reinterpret_cast<void*>(&sub_140263470);
        if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
    }
    char* obj = GB_FIELD(char*, self, 0x1940);
    FnSlot* s = &GB_FIELD(FnSlot, obj, 0x6e8);
    FnSlot tmp = *s;
    s->d0 = self;
    s->d1 = a2;
    s->manager = &sub_140260600;
    s->invoker = reinterpret_cast<void*>(&sub_1402645b0);
    if (tmp.manager != nullptr) return tmp.manager(&tmp, &tmp, 3);
    return reinterpret_cast<std::uint64_t>(obj);
}

// 0x1401c61c0
void sub_1401c61c0() {}

// 0x1401c61d0
void sub_1401c61d0(void* p) { sub_140af1ff0(p, 0x10); }

// 0x1401c61e0: only the 5th (int) and 6th (float) arguments are used.
std::uint64_t sub_1401c61e0(char* self, void*, void*, void*, std::uint32_t a5, float a6)
{
    void* target = *GB_FIELD(void**, self, 0x8);
    if (target == nullptr) {
        void* e = sub_140af2120(0x10);
        try {
            sub_140aa5ba0(e, GB_GP(const char, 0x140beba20));  // "native particle pet frame unavailable"
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    return sub_140378640(target, a5, a6);
}

}  // namespace gt::avatar

GB_HOOK(0x1401c5b70, gt::avatar::sub_1401c5b70)
// 0x1401c61c0 not hooked: 1-byte `ret` with only 2 bytes before the next function (cannot patch).
GB_HOOK(0x1401c61d0, gt::avatar::sub_1401c61d0)
GB_HOOK(0x1401c61e0, gt::avatar::sub_1401c61e0)
