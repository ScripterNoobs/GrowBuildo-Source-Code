// Batch gt-0553 (work/batches.json index 552, 0x140b70549..0x140b71ecc):
// out-of-line destructors of test/verification harness objects (std::function
// members destroyed via _M_manager(p, p, __destroy_functor), std::map/_Rb_tree
// erase loops, std::list<shared_ptr<...>> owners, std::vector of strings),
// the two "native guard" exception counters, std::__stoa's _Save_errno
// destructor, boost::throw_exception<bad_function_call> and the
// basic_string(nullptr) logic_error thrower.
// Translated from out/cache/text.dis (authoritative); the ida-full Hex-Rays
// output was only a hint (it drops arguments of the logger calls, types the
// sized operator delete tail calls as "double" and the plain destructor chains
// as returning the last manager result, while the binary returns nothing
// meaningful there).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                      // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140abd700(void* dst, const void* src);               // std::runtime_error copy ctor
void sub_1400dc830(void* self);                               // ~wrapexcept<bad_function_call>
[[noreturn]] void sub_140b99940(const char* what);            // std::__throw_logic_error
void sub_1400014a0(void* self);                               // _Sp_counted_base::_M_destroy (default)
void sub_14010ba20(void* self);                               // deleting dtor checked for devirtualisation
void sub_140622750(void* self);
void sub_1400adbe0(void* node);                               // _Rb_tree::_M_erase
void sub_1400add90(void* node);                               // _Rb_tree::_M_erase
void sub_1400adf40(void* node);                               // _Rb_tree::_M_erase
void sub_140244880(void* node);                               // _Rb_tree::_M_erase
void sub_1402441c0(void* node);                               // _Rb_tree::_M_erase
void sub_14009cac0(void* node);                               // _Rb_tree::_M_erase
void sub_14009c910(void* node);                               // _Rb_tree::_M_erase
void sub_140245420(void* node);                               // _Rb_tree::_M_erase
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // std::string(const char*)
void* sub_140ad0ee0(void* str, const char* s);                // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                     // string(string&&)
void sub_140acf650(void* str);                                // string::_M_dispose
void sub_14015e090(void* result, void* set, void* key);       // set<string>::insert(string&&) -> pair<it,bool>
std::uint64_t sub_140305160(const char* fmt, ...);            // harness logger
}

__declspec(dllimport) int* __cdecl _errno();

namespace gt::testharness {
namespace {

using Manager = bool (*)(void* dest, void* src, int op);
using VoidFn = void (*)(void*);

template <typename T>
inline T& At(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// std::function<...> at f: if (_M_manager) _M_manager(_M_functor, _M_functor, __destroy_functor)
inline void DestroyFunction(char* f) {
    Manager m = At<Manager>(f, 0x10);
    if (m != nullptr) m(f, f, 3);
}

template <int... Offs>
inline void DestroyFunctions(char* self) {
    (DestroyFunction(self + Offs), ...);
}

// _Rb_tree::_M_erase loop over the root: erase(right) via the out-of-line
// helper, then delete the node and continue with the left child.
inline void EraseTree(char* node, void (*erase)(void*), std::uint64_t node_size) {
    while (node != nullptr) {
        erase(At<void*>(node, 0x18));
        char* left = At<char*>(node, 0x10);
        sub_140af1ff0(node, node_size);
        node = left;
    }
}

// inlined _Sp_counted_base<_S_atomic>::_M_release
inline void SpRelease(char* c) {
    if (__atomic_sub_fetch(&At<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        void** vt = At<void**>(c, 0);
        reinterpret_cast<VoidFn>(vt[2])(c);                   // _M_dispose
        if (__atomic_sub_fetch(&At<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
            vt = At<void**>(c, 0);
            void* destroy = vt[3];
            if (destroy == reinterpret_cast<void*>(&sub_1400014a0))
                reinterpret_cast<VoidFn>(vt[1])(c);           // devirtualised delete this
            else
                reinterpret_cast<VoidFn>(destroy)(c);         // _M_destroy
        }
    }
}

// inlined std::string destructor (SSO buffer at s+0x10)
inline void StrFree(char* s) {
    char* p = At<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, At<std::uint64_t>(s, 0x10) + 1);
}

struct StrDisposeGuard {
    gt::enet::RawString* s;
    ~StrDisposeGuard() { sub_140acf650(s); }
};

struct InsertResult {
    void* it;
    char second;
    std::uint8_t unknown_9[7];
};

// Object (0x50 bytes): std::list<shared_ptr<...>> at +0 (node 0x20, control
// block at node+0x18) and a std::map whose root is at +0x28 (node 0x38).
inline void DestroyListMapOwner(char* self, void (*erase)(void*)) {
    if (self == nullptr) return;
    EraseTree(At<char*>(self, 0x28), erase, 0x38);
    char* it = At<char*>(self, 0);
    while (self != it) {
        char* node = it;
        it = At<char*>(it, 0);
        char* ctrl = At<char*>(node, 0x18);
        if (ctrl != nullptr) SpRelease(ctrl);
        sub_140af1ff0(node, 0x20);
    }
    sub_140af1ff0(self, 0x50);
}

}  // namespace

void sub_140b70549(char* self) { DestroyListMapOwner(self, &sub_1400adbe0); }
void sub_140b70604(char* self) { DestroyListMapOwner(self, &sub_1400add90); }
void sub_140b706bf(char* self) { DestroyListMapOwner(self, &sub_1400adf40); }

// boost::throw_exception<boost::bad_function_call>(e)
[[noreturn]] void ThrowBadFunctionCall(const void* e) {
    char* vt_main = GB_GP(char, 0x140bd04d8);
    void* vt_clone = GB_G(void*, 0x140bd0510);
    char* ex = static_cast<char*>(sub_140af2120(0x40));
    At<void*>(ex, 0) = GB_GP(char, 0x140bd0458);
    sub_140abd700(ex + 8, e);
    At<void*>(ex, 0) = vt_clone;
    At<void*>(ex, 8) = vt_main;
    At<std::int64_t>(ex, 0x38) = -1;
    At<void*>(ex, 0x18) = vt_main + 0x28;
    At<std::uint64_t>(ex, 0x20) = 0;
    At<std::uint64_t>(ex, 0x28) = 0;
    At<std::uint64_t>(ex, 0x30) = 0;
    sub_140af2760(ex, GB_GP(char, 0x140bd0400), reinterpret_cast<void*>(&sub_1400dc830));
}

// std::__stoa _Save_errno::~_Save_errno
int* SaveErrnoDtor(const std::int32_t* saved) {
    int* r = _errno();
    if (*r == 0) {
        std::int32_t v = *saved;
        r = _errno();
        *r = v;
    }
    return r;
}

void sub_140b70b80(char* self) { DestroyFunctions<0xa0, 0x80, 0x60, 0x40, 0x20, 0x00>(self); }
void sub_140b70c30(char* self) { DestroyFunctions<0x80, 0x60, 0x40, 0x20, 0x00>(self); }

// "%s: %s (native guard; counted, #%u)"
void NativeGuardCountedNumbered(char* self, std::uint32_t* counter, const char* name,
                                void* exc, char force) {
    ++*counter;
    const char* what = GB_VCALL(const char*(void*), exc, 0x10)(exc);
    char inserted;
    {
        char alloc;
        gt::enet::RawString s0;
        sub_140075c40(&s0, name, &alloc);
        StrDisposeGuard g0{&s0};
        void* r = sub_140ad0ee0(&s0, GB_GP(const char, 0x140bdaabc));
        gt::enet::RawString s1;
        sub_140ad27c0(&s1, r);
        StrDisposeGuard g1{&s1};
        r = sub_140ad0ee0(&s1, what);
        gt::enet::RawString s2;
        sub_140ad27c0(&s2, r);
        StrDisposeGuard g2{&s2};
        InsertResult res;
        sub_14015e090(&res, self + 0x2ed8, &s2);
        inserted = static_cast<char>(res.second | force);
    }
    if (inserted != 0) {
        std::uint32_t count = *counter;
        const char* w = GB_VCALL(const char*(void*), exc, 0x10)(exc);
        sub_140305160(GB_GP(const char, 0x140bdaac0), name, w, count);
    }
}

void sub_140b70e10(char* self) { DestroyFunctions<0x60, 0x40, 0x20, 0x00>(self); }

// std::vector<{std::string; std::string; ...}> (element 0x48) destructor
void sub_140b70e7e(char* vec) {
    char* end = At<char*>(vec, 8);
    for (char* e = At<char*>(vec, 0); end != e; e += 0x48) {
        StrFree(e + 0x20);
        StrFree(e);
    }
    char* begin = At<char*>(vec, 0);
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<std::uint64_t>(At<char*>(vec, 0x10) - begin));
}

// std::unique_ptr<T> destructor, T is 0x310 bytes
void sub_140b70ef4(char** holder) {
    char* x = *holder;
    if (x == nullptr) return;
    StrFree(x + 0x2e8);
    StrFree(x + 0x2c8);
    void* vptr = GB_G(char*, 0x140d08a90) + 0x10;
    char* p = x + 0x2a0;
    do {
        char* obj = At<char*>(p, 0x10);
        if (obj != nullptr) {
            void* fn = At<void**>(obj, 0)[1];
            if (fn == reinterpret_cast<void*>(&sub_14010ba20)) {
                char* ctrl = At<char*>(obj, 0x10);
                At<void*>(obj, 0) = vptr;
                if (ctrl != nullptr) SpRelease(ctrl);
                sub_140af1ff0(obj, 0x18);
            } else {
                reinterpret_cast<VoidFn>(fn)(obj);
            }
        }
        char* sp = At<char*>(p, -0x10);
        if (sp != p) sub_140af1ff0(sp, At<std::uint64_t>(p, 0) + 1);
        p -= 0x48;
    } while (x + 0x60 != p);
    sub_140622750(x + 0x30);
    char* ctrl = At<char*>(x, 8);
    if (ctrl != nullptr) SpRelease(ctrl);
    sub_140af1ff0(x, 0x310);
}

// std::vector<{std::string; ...}> (element 0x28) destructor
void sub_140b7106a(char* vec) {
    char* end = At<char*>(vec, 8);
    for (char* e = At<char*>(vec, 0); end != e; e += 0x28) StrFree(e);
    char* begin = At<char*>(vec, 0);
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<std::uint64_t>(At<char*>(vec, 0x10) - begin));
}

// std::vector<bool>-style storage reset (_M_deallocate)
void sub_140b710d0(char* v) {
    char* p = At<char*>(v, 0);
    if (p != nullptr) {
        sub_140af1ff0(p, static_cast<std::uint64_t>(At<char*>(v, 0x20) - p));
        At<std::uint64_t>(v, 0) = 0;
        At<std::uint32_t>(v, 8) = 0;
        At<std::uint64_t>(v, 0x10) = 0;
        At<std::uint32_t>(v, 0x18) = 0;
        At<std::uint64_t>(v, 0x20) = 0;
    }
}

[[noreturn]] void ThrowStringFromNull() {
    sub_140b99940(GB_GP(const char, 0x140be5dc0));  // "basic_string: construction from null is not valid"
}

void sub_140b71130(char* self) {
    StrFree(self + 0x40);
    StrFree(self + 0x20);
    StrFree(self);
}

void sub_140b71190(char* self) { DestroyFunctions<0x60, 0x40, 0x20, 0x00>(self); }

// "%s: %s (native guard; counted, the feature is retried on the next frame)"
void NativeGuardCountedRetry(char* self, std::uint32_t* counter, const char* name, void* exc) {
    ++*counter;
    const char* what = GB_VCALL(const char*(void*), exc, 0x10)(exc);
    char inserted;
    {
        char alloc;
        gt::enet::RawString s0;
        sub_140075c40(&s0, name, &alloc);
        StrDisposeGuard g0{&s0};
        void* r = sub_140ad0ee0(&s0, GB_GP(const char, 0x140be690c));
        gt::enet::RawString s1;
        sub_140ad27c0(&s1, r);
        StrDisposeGuard g1{&s1};
        r = sub_140ad0ee0(&s1, what);
        gt::enet::RawString s2;
        sub_140ad27c0(&s2, r);
        StrDisposeGuard g2{&s2};
        InsertResult res;
        sub_14015e090(&res, self + 0x10f8, &s2);
        inserted = res.second;
    }
    if (inserted != 0) {
        const char* w = GB_VCALL(const char*(void*), exc, 0x10)(exc);
        sub_140305160(GB_GP(const char, 0x140be6910), name, w);
    }
}

void sub_140b71320(char* self) { DestroyFunctions<0x20, 0x00>(self); }
void sub_140b71360(char* self) { DestroyFunctions<0x60, 0x40, 0x20, 0x00>(self); }
void sub_140b713d0(char* self) { DestroyFunctions<0x20, 0x00>(self); }
void sub_140b7140e(char* self) { DestroyFunctions<0x30, 0x10>(self); }

void sub_140b7144e(char* self) {
    DestroyFunction(self + 0x30);
    EraseTree(At<char*>(self, 0x10), &sub_140244880, 0x30);
}

void sub_140b7149c(char* self) {
    DestroyFunctions<0x348, 0x328>(self);
    EraseTree(At<char*>(self, 0x308), &sub_140244880, 0x30);
    EraseTree(At<char*>(self, 0x2d8), &sub_1402441c0, 0x30);
    DestroyFunctions<0x2a8, 0x288, 0x268, 0x248, 0x228>(self);
    EraseTree(At<char*>(self, 0x208), &sub_14009cac0, 0x30);
    DestroyFunction(self + 0x1d8);
    EraseTree(At<char*>(self, 0x1b8), &sub_14009c910, 0x30);
    DestroyFunctions<0x188, 0x168, 0x148, 0x128, 0x100, 0xe0, 0xc0, 0xa0, 0x80, 0x60, 0x40,
                     0x20, 0x00>(self);
}

void sub_140b717c0(char* self) { DestroyFunctions<0x40, 0x20, 0x00>(self); }
void sub_140b71816(char* self) { DestroyFunctions<0x80, 0x60, 0x40, 0x20, 0x00>(self); }
void sub_140b718a2(char* self) { DestroyFunctions<0xc0, 0xa0, 0x80, 0x60, 0x40, 0x20, 0x00>(self); }

void sub_140b7196a(char* self) {
    DestroyFunction(self + 0x80);
    EraseTree(At<char*>(self, 0x60), &sub_140245420, 0x30);
    DestroyFunctions<0x30, 0x10>(self);
}

void sub_140b719f2(char* self) { DestroyFunctions<0x20, 0x00>(self); }
void sub_140b71a30(char* self) { DestroyFunctions<0x30, 0x10>(self); }
void sub_140b71a70(char* self) { DestroyFunctions<0x68, 0x48, 0x28, 0x08>(self); }

void sub_140b71ae0(char* self) {
    DestroyFunction(self + 0x338);
    EraseTree(At<char*>(self, 0x58), &sub_140245420, 0x30);
    DestroyFunctions<0x28, 0x08>(self);
}

void sub_140b71b70(char* self) { DestroyFunctions<0x40, 0x20, 0x00>(self); }
void sub_140b71bc6(char* self) { DestroyFunctions<0x20, 0x00>(self); }

void sub_140b71c04(char* self) {
    DestroyFunction(self + 0x80);
    StrFree(self + 0x50);
}

void sub_140b71c50(char* self) { DestroyFunctions<0xc8, 0xa8, 0x88, 0x68, 0x48, 0x28, 0x08>(self); }
void sub_140b71d20(char* self) { DestroyFunctions<0x40, 0x20, 0x00>(self); }
void sub_140b71d76(char* self) { DestroyFunctions<0x60, 0x40, 0x20, 0x00>(self); }
void sub_140b71de4(char* self) { DestroyFunctions<0xa0, 0x80, 0x60, 0x40, 0x20, 0x00>(self); }
void sub_140b71e8e(char* self) { DestroyFunctions<0x20, 0x00>(self); }

}  // namespace gt::testharness

GB_HOOK(0x140b70549, gt::testharness::sub_140b70549)
GB_HOOK(0x140b70604, gt::testharness::sub_140b70604)
GB_HOOK(0x140b706bf, gt::testharness::sub_140b706bf)
GB_HOOK(0x140b709f0, gt::testharness::ThrowBadFunctionCall)
GB_HOOK(0x140b70b50, gt::testharness::SaveErrnoDtor)
GB_HOOK(0x140b70b80, gt::testharness::sub_140b70b80)
GB_HOOK(0x140b70c30, gt::testharness::sub_140b70c30)
GB_HOOK(0x140b70cc0, gt::testharness::NativeGuardCountedNumbered)
GB_HOOK(0x140b70e10, gt::testharness::sub_140b70e10)
GB_HOOK(0x140b70e7e, gt::testharness::sub_140b70e7e)
GB_HOOK(0x140b70ef4, gt::testharness::sub_140b70ef4)
GB_HOOK(0x140b7106a, gt::testharness::sub_140b7106a)
GB_HOOK(0x140b710d0, gt::testharness::sub_140b710d0)
GB_HOOK(0x140b71110, gt::testharness::ThrowStringFromNull)
GB_HOOK(0x140b71130, gt::testharness::sub_140b71130)
GB_HOOK(0x140b71190, gt::testharness::sub_140b71190)
GB_HOOK(0x140b711fe, gt::testharness::NativeGuardCountedRetry)
GB_HOOK(0x140b71320, gt::testharness::sub_140b71320)
GB_HOOK(0x140b71360, gt::testharness::sub_140b71360)
GB_HOOK(0x140b713d0, gt::testharness::sub_140b713d0)
GB_HOOK(0x140b7140e, gt::testharness::sub_140b7140e)
GB_HOOK(0x140b7144e, gt::testharness::sub_140b7144e)
GB_HOOK(0x140b7149c, gt::testharness::sub_140b7149c)
GB_HOOK(0x140b717c0, gt::testharness::sub_140b717c0)
GB_HOOK(0x140b71816, gt::testharness::sub_140b71816)
GB_HOOK(0x140b718a2, gt::testharness::sub_140b718a2)
GB_HOOK(0x140b7196a, gt::testharness::sub_140b7196a)
GB_HOOK(0x140b719f2, gt::testharness::sub_140b719f2)
GB_HOOK(0x140b71a30, gt::testharness::sub_140b71a30)
GB_HOOK(0x140b71a70, gt::testharness::sub_140b71a70)
GB_HOOK(0x140b71ae0, gt::testharness::sub_140b71ae0)
GB_HOOK(0x140b71b70, gt::testharness::sub_140b71b70)
GB_HOOK(0x140b71bc6, gt::testharness::sub_140b71bc6)
GB_HOOK(0x140b71c04, gt::testharness::sub_140b71c04)
GB_HOOK(0x140b71c50, gt::testharness::sub_140b71c50)
GB_HOOK(0x140b71d20, gt::testharness::sub_140b71d20)
GB_HOOK(0x140b71d76, gt::testharness::sub_140b71d76)
GB_HOOK(0x140b71de4, gt::testharness::sub_140b71de4)
GB_HOOK(0x140b71e8e, gt::testharness::sub_140b71e8e)
