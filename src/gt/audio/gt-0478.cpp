// Batch gt-0478 (index 477): 0x1407f6a80 .. 0x1407f710b, subsystem "audio".
//
// 0x1407f6a80 is a constructor (this in rcx, returns nothing meaningful; rax is
// left holding the end of the offset table). Translated from the assembly
// (Hex-Rays had 18 warnings and dropped the arguments of sub_1407ab180):
//
//   * *this = a2; the sub-object at +0x08 (three std::function slots at
//     +0x08/+0x28/+0x48, pointer +0x90, std::function +0x98, int +0x88) is
//     zeroed and the three std::function members are copy-assigned from the
//     three std::function objects of a4 (+0x00/+0x20/+0x40) with the inline
//     libstdc++ copy-and-swap (manager op 2 = clone, op 3 = destroy).
//   * a 0xc0-byte object is created with sub_1407db920(obj, a2, this+8),
//     fields +0xb8..+0x1b8 are initialised, *(obj+0x48) =
//     sub_1407ca770(*this, 0xeb8), sub_140790240(this+0xc0, *this).
//   * for each of the 10 uint32 offsets at 0x140cb8560 (ending at the literal
//     "audio/notes/piano_" at 0x140cb8588): copy 0x15c bytes from
//     ((*this)->+0x1200 ?: *this) + off into a new 0x170-byte object
//     (+0x160/+0x168 zeroed); if (off - 0x10a5) <= 0x15b (unsigned 64-bit)
//     throw std::runtime_error("embedded emitter requires complete storage");
//     otherwise +0x160 = source pointer and the object is inserted into the
//     std::map<uint32, unique_ptr<...>> at +0x180 unless the key already
//     exists (then it is freed).
//
// Exception cleanups follow the LSDA call-site table (all entries are
// cleanups, action 0):
//   clone calls     -> destroy the temporary std::function, then sub-object +8
//   new(0xc0)       -> sub-object +8
//   ctor 1407db920  -> delete obj (0xc0), sub-object +8
//   0x...6df1-6e62  -> map nodes (sub_140284ee0), vector +0x120 (sized delete),
//                      delete *(this+0xb8) (0xc0), sub-object +8
//   runtime_error ctor -> __cxa_free_exception, sub_140b72b20(elem), then as above
//   __cxa_throw     -> sub_140b72b20(elem), then as above
//   map insert      -> sub_140b72b20(uptr) if non-null, then as above
//   element dtor    -> operator delete(elem, 0x170), __cxa_call_terminate
//                      (noexcept destructor: reproduced with a noexcept helper)
// The sub-object +8 is destroyed by sub_1401910a0 before _Unwind_Resume.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* what);                // std::runtime_error::runtime_error(const char*)
void sub_140ac61e0(void* self);                                  // std::runtime_error::~runtime_error
void sub_1407db920(void* obj, void* a2, void* sub8);
std::int32_t sub_1407ca770(void* a, std::uint32_t id);
void sub_140790240(void* self, void* a);
void sub_14078eee0(void* map, void* hint, std::uint32_t key, void** uptr);
void sub_140b72b20(void* elem);                                  // unique_ptr deleter (dtor + delete 0x170)
void sub_140284ee0(void* node);                                  // map _M_erase (recursive node free)
void sub_1401910a0(void* sub8);                                  // destroys the sub-object at +8
void sub_1407ab180(void* p, std::uint32_t v);
void sub_1407a7ee0(void* elem, std::int32_t id, std::int32_t v);
}

namespace gt::audio {
namespace {

using FnManager = bool (*)(void* dst, const void* src, std::int32_t op);

// libstdc++ std::function layout (_Any_data 16 bytes, manager, invoker).
struct FnSlot {
    std::uint64_t s0;
    std::uint64_t s1;
    FnManager mgr;
    void* inv;
};
static_assert(sizeof(FnSlot) == 0x20);

// std::function::operator=(const function&): function(src).swap(*dst).
inline void FnAssign(FnSlot* dst, const FnSlot* src) {
    FnSlot tmp{0, 0, nullptr, nullptr};
    struct TmpGuard {
        FnSlot* t;
        ~TmpGuard() {
            if (t->mgr != nullptr) t->mgr(t, t, 3);
        }
    } guard{&tmp};
    if (src->mgr != nullptr) {
        src->mgr(&tmp, src, 2);
        tmp.mgr = src->mgr;
        tmp.inv = src->inv;
    }
    FnSlot old = *dst;
    *dst = tmp;
    tmp = old;
}

// Inlined ~unique_ptr<elem> + sized delete. The destructor is noexcept: if its
// body throws, the original frees the storage and calls __cxa_call_terminate.
inline void ElemDelete(char* e) noexcept {
    struct DelGuard {
        char* p;
        ~DelGuard() { ::operator delete(p, 0x170); }
    } g{e};
    void* p168 = GB_FIELD(void*, e, 0x168);
    if (p168 != nullptr) {
        char* base = GB_FIELD(char*, e, 0x160);
        if (base == nullptr) base = e;
        std::uint32_t v = GB_FIELD(std::uint32_t, base, 0xa4);
        if (v != 0) {
            sub_1407ab180(p168, v);
            sub_1407a7ee0(e, 0xa4, 0);
        }
    }
}

}  // namespace

void sub_1407f6a80(char* self, void* a2, std::int32_t a3, FnSlot* a4) {
    GB_FIELD(void*, self, 0x00) = a2;
    char* sub8 = self + 0x08;
    GB_FIELD(std::uint64_t, self, 0x18) = 0;
    GB_FIELD(std::uint64_t, self, 0x20) = 0;
    GB_FIELD(std::uint64_t, self, 0x38) = 0;
    GB_FIELD(std::uint64_t, self, 0x40) = 0;
    GB_FIELD(std::uint64_t, self, 0x58) = 0;
    GB_FIELD(std::uint64_t, self, 0x60) = 0;
    GB_FIELD(std::uint64_t, self, 0x78) = 0;
    GB_FIELD(std::uint64_t, self, 0x80) = 0;
    GB_FIELD(std::uint64_t, self, 0x90) = 0;
    GB_FIELD(std::uint64_t, self, 0xa8) = 0;
    GB_FIELD(std::uint64_t, self, 0xb0) = 0;
    for (std::size_t o : {0x08u, 0x28u, 0x48u, 0x68u, 0x98u}) {
        GB_FIELD(std::uint64_t, self, o) = 0;
        GB_FIELD(std::uint64_t, self, o + 8) = 0;
    }
    GB_FIELD(std::int32_t, self, 0x88) = a3;

    // Landing pad 0x1407f70a2: destroy the sub-object at +8, then resume.
    struct Sub8Guard {
        char* p;
        bool on;
        ~Sub8Guard() {
            if (on) sub_1401910a0(p);
        }
    } sub8_guard{sub8, true};

    FnAssign(reinterpret_cast<FnSlot*>(self + 0x08), &a4[0]);
    FnAssign(reinterpret_cast<FnSlot*>(self + 0x28), &a4[1]);
    FnAssign(reinterpret_cast<FnSlot*>(self + 0x48), &a4[2]);

    char* obj = static_cast<char*>(::operator new(0xc0));
    {
        struct ObjGuard {
            char* p;
            bool on;
            ~ObjGuard() {
                if (on) ::operator delete(p, 0xc0);
            }
        } og{obj, true};
        sub_1407db920(obj, a2, sub8);
        og.on = false;
    }

    GB_FIELD(std::uint8_t, obj, 0x51) = 1;
    GB_FIELD(std::uint16_t, self, 0xf4) = 0;
    GB_FIELD(char*, self, 0x100) = obj + 0x94;
    void* root0 = GB_FIELD(void*, self, 0x00);
    GB_FIELD(std::uint16_t, self, 0x138) = 0;
    GB_FIELD(void*, self, 0x158) = GB_FIELD(void*, self, 0x90);
    GB_FIELD(char*, self, 0xb8) = obj;
    GB_FIELD(char*, self, 0xc0) = obj;
    GB_FIELD(std::uint32_t, self, 0xe8) = 0;
    GB_FIELD(std::uint64_t, self, 0xec) = 0;
    GB_FIELD(std::uint32_t, self, 0xf8) = 0;
    GB_FIELD(std::uint64_t, self, 0x140) = 0;
    GB_FIELD(std::uint32_t, self, 0x148) = 0;
    GB_FIELD(char*, self, 0x150) = self + 0xc0;
    GB_FIELD(char*, self, 0x160) = self + 0x138;
    GB_FIELD(std::uint8_t, self, 0x168) = 0;
    GB_FIELD(std::uint64_t, self, 0x16c) = 0;
    GB_FIELD(std::uint64_t, self, 0x174) = 0;
    char* header = self + 0x188;
    GB_FIELD(std::uint32_t, self, 0x188) = 0;
    GB_FIELD(std::uint64_t, self, 0x190) = 0;
    GB_FIELD(char*, self, 0x198) = header;
    GB_FIELD(char*, self, 0x1a0) = header;
    GB_FIELD(std::uint64_t, self, 0x1a8) = 0;
    GB_FIELD(std::int32_t, self, 0x1b0) = a3;
    GB_FIELD(std::uint32_t, self, 0x1b4) = 0;
    GB_FIELD(std::uint8_t, self, 0x1b8) = 0;
    for (std::size_t o : {0xc8u, 0xd8u, 0x108u, 0x118u, 0x128u}) {
        GB_FIELD(std::uint64_t, self, o) = 0;
        GB_FIELD(std::uint64_t, self, o + 8) = 0;
    }

    // Landing pad 0x1407f6ffe: map nodes, vector +0x120, object +0xb8.
    struct MembersGuard {
        char* s;
        bool on;
        ~MembersGuard() {
            if (!on) return;
            sub_140284ee0(GB_FIELD(void*, s, 0x190));
            char* vb = GB_FIELD(char*, s, 0x120);
            if (vb != nullptr)
                ::operator delete(vb, static_cast<std::size_t>(GB_FIELD(char*, s, 0x130) - vb));
            void* o = GB_FIELD(void*, s, 0xb8);
            if (o != nullptr) ::operator delete(o, 0xc0);
        }
    } members_guard{self, true};

    std::int32_t r = sub_1407ca770(root0, 0xeb8);
    GB_FIELD(std::int32_t, GB_FIELD(char*, self, 0xb8), 0x48) = r;
    sub_140790240(self + 0xc0, GB_FIELD(void*, self, 0x00));
    GB_FIELD(char*, self, 0x140) = self + 0x148;

    const std::uint32_t* it = GB_GP(const std::uint32_t, 0x140cb8560);
    const std::uint32_t* end = GB_GP(const std::uint32_t, 0x140cb8588);
    do {
        char* root = GB_FIELD(char*, self, 0x00);
        std::uint64_t off = *it;
        std::uint32_t key = *it;
        char* src = GB_FIELD(char*, root, 0x1200);
        if (src == nullptr) src = root;
        alignas(16) unsigned char buf[0x15c];
        std::memcpy(buf, src + off, 0x15c);
        char* e = static_cast<char*>(::operator new(0x170));
        std::memcpy(e, buf, 0x15c);
        GB_FIELD(std::uint64_t, e, 0x160) = 0;
        GB_FIELD(std::uint64_t, e, 0x168) = 0;
        char* store = GB_FIELD(char*, root, 0x1200);
        if (store == nullptr) store = root;
        char* data = store + off;
        if (off - 0x10a5 <= 0x15b) {
            struct ElemGuard {
                char* p;
                ~ElemGuard() { sub_140b72b20(p); }
            } eg{e};
            void* ex = sub_140af2120(0x10);
            {
                struct ExGuard {
                    void* p;
                    bool on;
                    ~ExGuard() {
                        if (on) sub_140af2410(p);
                    }
                } xg{ex, true};
                sub_140ac6080(ex, GB_GP(const char, 0x140cb7df8));  // "embedded emitter requires complete storage"
                xg.on = false;
            }
            sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
        }
        GB_FIELD(char*, e, 0x160) = data;

        // std::map<uint32,...>::lower_bound(key)
        char* pos = header;
        char* x = GB_FIELD(char*, self, 0x190);
        bool found = false;
        if (x != nullptr) {
            do {
                if (GB_FIELD(std::uint32_t, x, 0x20) < key) {
                    x = GB_FIELD(char*, x, 0x18);
                } else {
                    pos = x;
                    x = GB_FIELD(char*, x, 0x10);
                }
            } while (x != nullptr);
            found = (pos != header) && !(key < GB_FIELD(std::uint32_t, pos, 0x20));
        }
        if (found) {
            ::operator delete(e, 0x170);
        } else {
            void* uptr = e;
            {
                // landing pad 0x1407f6fe9: delete the still-owned element
                struct UptrGuard {
                    void** p;
                    bool on;
                    ~UptrGuard() {
                        if (on && *p != nullptr) sub_140b72b20(*p);
                    }
                } ug{&uptr, true};
                sub_14078eee0(self + 0x180, pos, key, &uptr);
                ug.on = false;
            }
            if (uptr != nullptr) ElemDelete(static_cast<char*>(uptr));
        }
        ++it;
    } while (it != end);

    // normal completion: members stay constructed
    members_guard.on = false;
    sub8_guard.on = false;
}

}  // namespace gt::audio

GB_HOOK(0x1407f6a80, gt::audio::sub_1407f6a80)
