// Batch gt-0027 (batch index 26): 0x140088b80 .. 0x14008baf0.
//
// Contents (identified from the code shape, names are descriptive):
//  * boost::signals2 garbage_collecting_lock destructor (0x140088b80) and two
//    signal helpers that run a call under such a lock (0x14008a7d0/0x14008b3b0);
//  * boost::detail::shared_count assignment (0x14008a950);
//  * std::unique_ptr<T /*0xf8 bytes*/> reset/destructor (0x14008aa10/0x14008aa50);
//  * a dozen std::function _M_manager instances for empty / pointer-sized lambdas;
//  * App helper lambdas reading App fields (graphic_detail Variant, clock, ...);
//  * std::vector<std::string>::_M_realloc_append (0x14008a470);
//  * several container destructors (rb-tree _M_erase, a struct of strings/vectors/deque).
//
// Deferred (original code keeps running): the three boost::signals2
// operator()/connect instantiations 0x140088ca0, 0x140089660, 0x14008a020.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

int memcmp(const void*, const void*, std::size_t);
void* memcpy(void*, const void*, std::size_t);

void* __cxa_allocate_exception(std::size_t);
void __cxa_free_exception(void*);
[[noreturn]] void __cxa_throw(void*, void*, void (*)(void*));

void sub_140088b80(void* lock);                         // garbage_collecting_lock::~garbage_collecting_lock
void sub_140088ca0(void* signal_impl, void* variant);  // signal<void(Variant*)>::operator()
void sub_14009f950(void* a1, void* a2, void* lock, void* a3);
void sub_140b6df20(void* auto_buffer);
void sub_140077ce0(void* counted_base);                 // sp_counted_base::release (slow path)
void sub_1405f0550(void* obj);                          // destructor of the 0xf8-byte object
void* sub_1405cfad0(void* variant_db, void* name);      // VariantDB::GetVar(const std::string&)
void sub_140acf650(void* str);                          // std::string::_M_dispose
void* sub_1401d8ec0(void* p);
std::uint32_t sub_14035cbb0(void* p, void* q);
void* sub_1403838b0(void* p, std::uint64_t id);
void sub_140abd5c0(void* exc, const char* what);        // std::runtime_error::runtime_error(const char*)
void sub_140aa5ba0(void* exc, const char* what);        // std::logic_error::logic_error(const char*)
void sub_1405faaa0(void* out, void* p);
std::uint64_t sub_1405fab70(void* p, void* vec2);
std::uint64_t sub_1402e60c0(void* p, std::uint32_t b);
void* sub_140008d50();                                  // GetApp()
void sub_14073e8b0(void* out_vec, std::int32_t a, void* b);
std::uint64_t sub_1405bd990(void* vec, void* pos, void* src, std::int32_t n);
std::uint64_t sub_1402f63c0(void* p, void* q);
[[noreturn]] void sub_140b99a30(const char* what);      // std::__throw_length_error
}
// std::string::_M_create(size_type&, size_type) - bound by name to the original.
extern "C" char* _ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_createERyy(void* self, std::uint64_t* cap,
                                                                                    std::uint64_t old_cap);
extern "C" void sub_1400ac5f0(void* node);

namespace gt::options {
namespace {

using Byte = std::uint8_t;

template <class T>
inline T& F(const void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}

// boost::detail::sp_counted_base::release() with the devirtualised destroy()
// check exactly as the original emits it (destroy == default -> delete this).
inline void SpRelease(Byte* pi) {
    if (__atomic_sub_fetch(&F<std::int32_t>(pi, 8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);  // dispose()
        if (__atomic_sub_fetch(&F<std::int32_t>(pi, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            auto destroy = GB_VCALL(void(void*), pi, 0x18);
            if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610))  // &sp_counted_base::destroy
                GB_VCALL(void(void*), pi, 0x8)(pi);                           // virtual ~T() (deleting)
            else
                destroy(pi);
        }
    }
}

// boost::signals2::detail::garbage_collecting_lock<mutex> (auto_buffer of 10
// shared_ptr<void> inline, followed by capacity/buffer/size and the mutex).
struct GcLock {
    Byte storage[0xa0];
    std::uint64_t capacity;  // +0xa0
    Byte* buffer;            // +0xa8
    std::uint64_t size;      // +0xb0
    void* cs;                // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, cs) == 0xb8);

// Element destruction of the auto_buffer (reverse order) + deallocation.
inline void GcBufferDestroy(std::uint64_t capacity, Byte* buf, std::uint64_t size) {
    if (buf == nullptr) return;
    if (size != 0) {
        Byte* lo = buf - 0x10;
        Byte* p = buf + (size - 1) * 0x10;
        if (lo < p) {
            do {
                Byte* pi = F<Byte*>(p, 8);
                if (pi) SpRelease(pi);
                p -= 0x10;
            } while (lo < p);
        }
    }
    if (capacity > 10) ::operator delete(buf, capacity << 4);
}

// std::function manager for a pointer-sized locally stored functor.
inline std::uint64_t PtrFunctorManager(void** dest, void** src, int op, void* typeinfo) {
    if (op == 0) {
        *dest = typeinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

struct SsoString {
    char* p;
    std::uint64_t len;
    char buf[16];
};
static_assert(sizeof(SsoString) == 0x20);

struct StringDisposeGuard {
    SsoString* s;
    ~StringDisposeGuard() { sub_140acf650(s); }  // basic_string::_M_dispose
};

// Variant* v = VariantDB::GetVar("graphic_detail"); default-initialise to float 0
// and emit its change signal if it was unset; returns v->GetFloat().
inline float GraphicDetail(Byte* app) {
    SsoString name;
    name.p = name.buf;
    std::memcpy(name.buf, "graphic_detail", 14);
    name.buf[14] = 0;
    name.len = 14;
    StringDisposeGuard guard{&name};
    Byte* v = static_cast<Byte*>(sub_1405cfad0(app + 0xd5a8, &name));
    float result;
    if (F<std::int32_t>(v, 0) != 0) {
        result = F<float>(v, 0x10);
    } else {
        Byte* sig = F<Byte*>(v, 0x40);
        F<std::int32_t>(v, 0) = 1;
        F<std::int32_t>(v, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), v);
            result = F<float>(v, 0x10);
        } else {
            result = 0.0f;
        }
    }
    return result;  // guard disposes the string
}

// Runs a1 = f(a1, a2, lock, a3) under a garbage_collecting_lock on a2's mutex.
inline void* RunUnderGcLock(void* a1, Byte* a2, void* a3) {
    GcLock lock;
    lock.capacity = 10;
    lock.buffer = lock.storage;
    lock.size = 0;
    lock.cs = F<void*>(a2, 0x18);
    EnterCriticalSection(lock.cs);
    {
        struct Pad {
            GcLock* l;
            bool armed;
            ~Pad() {
                if (armed) sub_140088b80(l);
            }
        } pad{&lock, true};
        sub_14009f950(a1, a2, &lock, a3);
        pad.armed = false;
    }
    LeaveCriticalSection(lock.cs);
    {
        struct Pad2 {
            GcLock* l;
            bool armed;
            ~Pad2() {
                if (armed && l->buffer != nullptr) sub_140b6df20(l);
            }
        } pad2{&lock, true};
        GcBufferDestroy(lock.capacity, lock.buffer, lock.size);
        pad2.armed = false;
    }
    return a1;
}

}  // namespace

// 0x140088b80: garbage_collecting_lock::~garbage_collecting_lock()
void GcLock_Destroy(GcLock* self) {
    LeaveCriticalSection(self->cs);
    Byte* buf = self->buffer;
    if (buf == nullptr) return;
    std::uint64_t n = self->size;
    if (n != 0) {
        Byte* lo = buf - 0x10;
        Byte* p = buf + (n - 1) * 0x10;
        if (lo < p) {
            do {
                Byte* pi = F<Byte*>(p, 8);
                if (pi) SpRelease(pi);
                p -= 0x10;
            } while (lo < p);
        }
        buf = self->buffer;
    }
    std::uint64_t cap = self->capacity;
    if (cap > 10) ::operator delete(buf, cap << 4);
}

// 0x140089620: operator==(const std::string&, const std::string&)
bool StringEquals(const SsoString* a, const SsoString* b) {
    std::uint64_t n = a->len;
    if (n != b->len) return false;
    if (n == 0) return true;
    return memcmp(a->p, b->p, n) == 0;
}

// 0x140089fb0: std::map<std::pair<int, unsigned>, ...>::find (header at +8, root at +0x10,
// key int at node+0x20, unsigned at node+0x24).
Byte* PairMapFind(Byte* self, std::int32_t k1, std::uint32_t k2) {
    Byte* x = F<Byte*>(self, 0x10);
    Byte* end = self + 8;
    Byte* y = end;
    while (x != nullptr) {
        std::int32_t a = F<std::int32_t>(x, 0x20);
        if (a < k1 || (a == k1 && F<std::uint32_t>(x, 0x24) < k2)) {
            x = F<Byte*>(x, 0x18);
        } else {
            y = x;
            x = F<Byte*>(x, 0x10);
        }
    }
    if (end == y) return y;
    std::int32_t a = F<std::int32_t>(y, 0x20);
    if (a > k1) return end;
    if (a != k1) return y;
    if (k2 >= F<std::uint32_t>(y, 0x24)) return y;
    return end;
}

// 0x14008a470: std::vector<std::string>::_M_realloc_append(const std::string&)
void StringVector_ReallocAppend(Byte** self, const SsoString* value) {
    Byte* old_end = self[1];
    Byte* old_begin = self[0];
    std::uint64_t used = static_cast<std::uint64_t>(old_end - old_begin);
    std::int64_t count = static_cast<std::int64_t>(used) >> 5;
    if (count == 0x3ffffffffffffffLL) sub_140b99a30(GB_GP(const char, 0x140bc2859));  // "vector::_M_realloc_append"
    std::uint64_t grow = count != 0 ? static_cast<std::uint64_t>(count) : 1;
    std::uint64_t n = grow + static_cast<std::uint64_t>(count);
    if (n > 0x3ffffffffffffffULL) n = 0x3ffffffffffffffULL;
    std::uint64_t bytes = n << 5;
    Byte* nb = static_cast<Byte*>(::operator new(bytes));
    SsoString* elem = reinterpret_cast<SsoString*>(nb + used);

    struct Pad {
        Byte* p;
        std::uint64_t n;
        bool armed;
        ~Pad() {
            if (armed) ::operator delete(p, n);
        }
    } pad{nb, bytes, true};

    std::uint64_t len = value->len;
    const char* src = value->p;
    char* dst = elem->buf;
    elem->p = dst;
    std::uint64_t len_slot = len;
    std::uint64_t stored_len;
    if (len > 0xf) {
        dst = _ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_createERyy(elem, &len_slot, 0);
        elem->p = dst;
        std::uint64_t c = len_slot;
        F<std::uint64_t>(elem, 0x10) = c;
        if (c == 0) {
            *dst = *src;
            stored_len = len_slot;
        } else if (c + 1 == 0) {
            stored_len = ~0ULL;
        } else {
            memcpy(dst, src, c + 1);
            stored_len = len_slot;
        }
    } else if (len != 0) {
        memcpy(dst, src, len + 1);
        stored_len = len_slot;
    } else {
        *dst = *src;
        stored_len = len_slot;
    }
    pad.armed = false;
    elem->len = stored_len;

    Byte* out = nb;
    for (Byte* s = old_begin; s != old_end; s += 0x20, out += 0x20) {
        SsoString* d = reinterpret_cast<SsoString*>(out);
        const SsoString* o = reinterpret_cast<const SsoString*>(s);
        d->p = d->buf;
        if (o->p != o->buf) {
            d->p = o->p;
            F<std::uint64_t>(d, 0x10) = F<std::uint64_t>(o, 0x10);
            d->len = o->len;
        } else {
            memcpy(d->buf, o->buf, static_cast<std::uint32_t>(o->len + 1));
            d->len = o->len;
        }
    }
    Byte* new_end = out + 0x20;
    if (old_begin != nullptr) ::operator delete(old_begin, static_cast<std::size_t>(self[2] - old_begin));
    self[0] = nb;
    self[1] = new_end;
    self[2] = nb + bytes;
}

// 0x14008a7d0 / 0x14008b3b0: call 0x14009f950 under a2's garbage-collecting lock.
void* RunLocked_a7d0(void* a1, Byte* a2, void* a3) { return RunUnderGcLock(a1, a2, a3); }
void* RunLocked_b3b0(void* a1, Byte* a2, void* a3) { return RunUnderGcLock(a1, a2, a3); }

// 0x14008a950: boost::detail::shared_count::operator=(const shared_count&)
Byte** SharedCount_Assign(Byte** self, Byte* const* other) {
    Byte* tmp = *other;
    Byte* old = *self;
    if (old == tmp) return self;
    if (tmp != nullptr) {
        if (__atomic_fetch_add(&F<std::int32_t>(tmp, 8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff) __builtin_trap();
        old = *self;
    }
    if (old != nullptr) {
        if (F<std::uint64_t>(old, 8) == 0x100000001ULL) {
            F<std::uint64_t>(old, 8) = 0;
            GB_VCALL(void(void*), old, 0x10)(old);  // dispose()
            GB_VCALL(void(void*), old, 0x18)(old);  // destroy()
        } else if (__atomic_sub_fetch(&F<std::int32_t>(old, 8), 1, __ATOMIC_SEQ_CST) == 0) {
            sub_140077ce0(old);
        }
    }
    *self = tmp;
    return self;
}

// 0x14008aa10: std::unique_ptr<T>::reset(T*)  (sizeof(T) == 0xf8)
void UniquePtrF8_Reset(void** self, void* p) {
    void* old = *self;
    *self = p;
    if (old != nullptr) {
        sub_1405f0550(old);
        ::operator delete(old, 0xf8);
    }
}

// 0x14008aa50: std::unique_ptr<T>::~unique_ptr / release+delete (sizeof(T) == 0xf8)
void UniquePtrF8_Clear(void** self) {
    void* old = *self;
    *self = nullptr;
    if (old != nullptr) {
        sub_1405f0550(old);
        ::operator delete(old, 0xf8);
    }
}

// std::function managers (op 0: typeinfo, 1: functor ptr, 2: clone).
std::uint64_t FnMgr_aac0(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc52b8)); }
std::uint64_t FnMgr_ab00(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc52a8)); }
std::uint64_t FnMgr_ab40(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc5298)); }
std::uint64_t FnMgr_abe0(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc5278)); }
std::uint64_t FnMgr_ac20(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc5268)); }
std::uint64_t FnMgr_ac60(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc5258)); }
std::uint64_t FnMgr_ad20(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc4d28)); }
std::uint64_t FnMgr_ad60(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc49d8)); }
std::uint64_t FnMgr_adb0(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc49c8)); }
std::uint64_t FnMgr_adf0(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc49b8)); }
std::uint64_t FnMgr_aea0(void** d, void** s, int op) { return PtrFunctorManager(d, s, op, GB_GP(void, 0x140bc49a8)); }

// 0x14008abb0: std::function manager for App::Init()::{lambda()#5} (empty functor, no clone).
std::uint64_t FnMgr_AppInitLambda5(void** d, void* s, int op) {
    if (op == 0) {
        *d = GB_GP(void, 0x140bc5288);
        return 0;
    }
    if (op == 1) *d = s;
    return 0;
}

// 0x14008ab80: lrand48-style generator on a 48-bit global state.
std::uint64_t Rand48Next() {
    std::uint64_t& st = GB_G(std::uint64_t, 0x140b9b0d0);
    std::uint64_t v = (0x5deece66dULL * st + 0xb) & 0xffffffffffffULL;
    st = v;
    return v >> 0x11;
}

// 0x14008aca0: lambda: app state predicate.
std::uint32_t AppIdlePredicate(Byte** cap) {
    Byte* app = *cap;
    if (F<std::int32_t>(app, 0xe08) != 6) return 0;
    std::uint32_t b = F<Byte>(app, 0xedbc);
    if (b == 0) return b;
    if (F<std::uint64_t>(app, 0xb6e8) != 0) return 0;
    if (F<std::uint64_t>(app, 0xb980) != 0) return 0;
    Byte* p = F<Byte*>(app, 0xba28);
    if (p != nullptr && F<Byte>(p, 0x1b9) != 0) return 0;
    if (F<std::uint64_t>(app, 0xba30) != 0) return 0;
    std::uint64_t* q = F<std::uint64_t*>(app, 0xbab8);
    if (q != nullptr && *q != 0) return 0;
    if (F<std::uint64_t>(app, 0xd648) != 0) return 0;
    return F<std::uint64_t>(app, 0xc590) == 0 ? 1u : 0u;
}

// 0x14008ada0: lambda returning app->u32 at +0xebe8.
std::uint32_t AppField_ebe8(Byte** cap) { return F<std::uint32_t>(*cap, 0xebe8); }

// 0x14008ae30: lambda: std::set<int> (header at app+0xed78) contains *key.
bool AppIntSetContains(Byte** cap, const std::int32_t* key) {
    Byte* app = *cap;
    Byte* x = F<Byte*>(app, 0xed80);
    if (x == nullptr) return false;
    Byte* end = app + 0xed78;
    std::int32_t k = *key;
    Byte* y = end;
    while (x != nullptr) {
        Byte* l = F<Byte*>(x, 0x10);
        Byte* r = F<Byte*>(x, 0x18);
        if (k > F<std::int32_t>(x, 0x20)) {
            x = r;
        } else {
            y = x;
            x = l;
        }
    }
    if (end == y) return false;
    return k >= F<std::int32_t>(y, 0x20);
}

// 0x14008aee0: lambda: GetVar("graphic_detail")->GetFloat()
float AppGraphicDetail(Byte** cap) { return GraphicDetail(*cap); }

// 0x14008afb0: lambda: copies app+0xe598 to +0xa90 and graphic_detail to +0xa94, returns app+0xa90.
Byte* AppUpdateGraphicDetail(Byte** cap) {
    Byte* app = *cap;
    F<std::uint32_t>(app, 0xa90) = F<std::uint32_t>(app, 0xe598);
    float v;
    {
        SsoString name;
        name.p = name.buf;
        name.buf[14] = 0;
        name.len = 14;
        std::memcpy(name.buf, "graphic_detail", 14);
        StringDisposeGuard guard{&name};
        Byte* var = static_cast<Byte*>(sub_1405cfad0(app + 0xd5a8, &name));
        if (F<std::int32_t>(var, 0) != 0) {
            v = F<float>(var, 0x10);
        } else {
            Byte* sig = F<Byte*>(var, 0x40);
            F<std::int32_t>(var, 0) = 1;
            F<std::int32_t>(var, 0x10) = 0;
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), var);
                v = F<float>(var, 0x10);
            } else {
                v = 0.0f;
            }
        }
        F<float>(*cap, 0xa94) = v;
    }
    return *cap + 0xa90;
}

// 0x14008b0a0: lambda returning {surface id, particle runtime ptr}; throws when unavailable.
std::uint64_t* Particle228ImageSurface(std::uint64_t* out, Byte** cap) {
    struct FreeGuard {
        void* e;
        bool armed;
        ~FreeGuard() {
            if (armed) __cxa_free_exception(e);
        }
    };
    Byte* app = *cap;
    void* surfaces = F<void*>(app, 0x3b20);
    if (surfaces == nullptr) {
        void* e = __cxa_allocate_exception(0x10);
        FreeGuard g{e, true};
        sub_140abd5c0(e, GB_GP(const char, 0x140bc2d20));
        g.armed = false;
        __cxa_throw(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void (*)(void*)>(GB_GP(char, 0x140abd840)));
    }
    void* k = sub_1401d8ec0(app + 0x2220);
    std::uint32_t id = sub_14035cbb0(surfaces, k);
    out[0] = id;
    void* rt = F<void*>(*cap, 0x3b60);
    if (rt == nullptr) {
        void* e = __cxa_allocate_exception(0x10);
        FreeGuard g{e, true};
        sub_140aa5ba0(e, GB_GP(const char, 0x140bc2d68));
        g.armed = false;
        __cxa_throw(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void (*)(void*)>(GB_GP(char, 0x140aa5e20)));
    }
    out[1] = F<std::uint64_t>(sub_1403838b0(rt, id), 8);
    return out;
}

// 0x14008b180: lambda: sets an offset vector {0, y - app[+0xc638]} on app+0xc590.
void AppApplyVerticalOffset(Byte** cap) {
    Byte* app = *cap;
    void* target = F<void*>(app, 0xc590);
    if (target == nullptr) return;
    Byte* a = F<Byte*>(app, 0xc500);
    if (a == nullptr) return;
    void* src = F<void*>(a, 0x270);
    alignas(8) float tmp[4];
    float y;
    if (src != nullptr) {
        sub_1405faaa0(tmp, src);
        y = tmp[1];
        target = F<void*>(app, 0xc590);
    } else {
        y = 0.0f;
    }
    y = y - F<float>(app, 0xc638);
    F<std::uint32_t>(tmp, 0) = 0;
    tmp[1] = y;
    sub_1405fab70(target, tmp);
}

// 0x14008b210: lambda forwarding *byte to app+0xc698.
std::uint64_t AppForwardByte_c698(Byte** cap, const std::uint8_t* b) { return sub_1402e60c0(*cap + 0xc698, *b); }

// 0x14008b230: lambda: seconds-of-day clock (base + elapsed ms / 1000) % 86400.
std::int32_t AppClockSecondsOfDay(Byte** cap) {
    struct FunctionTemp {
        Byte functor[0x10];
        std::uint64_t (*manager)(void*, void*, int);
        void* invoker;
        ~FunctionTemp() {
            if (manager) manager(functor, functor, 3);
        }
    };
    Byte* base = *cap;
    std::int32_t start = F<std::int32_t>(base, 0xebf8);
    FunctionTemp tmp;
    std::memset(tmp.functor, 0, sizeof tmp.functor);
    tmp.manager = reinterpret_cast<std::uint64_t (*)(void*, void*, int)>(GB_G(void*, 0x140bc52c8));
    tmp.invoker = GB_GP(void, 0x140170eb0);
    Byte* app = static_cast<Byte*>(sub_140008d50());
    std::uint32_t diff = F<std::uint32_t>(app, 0x1cc) - F<std::uint32_t>(base, 0xebfc);
    std::int32_t sum = static_cast<std::int32_t>(diff / 1000u + static_cast<std::uint32_t>(start));
    return sum % 86400;
}

// 0x14008b2f0: lambda: when enabled and in state 6, appends a built entry to app+0xeb40.
std::uint64_t AppAppendEntry(Byte** cap, void* arg) {
    Byte* app = *cap;
    if (F<Byte>(app, 0x10ea6) == 0) return reinterpret_cast<std::uint64_t>(app);
    if (F<std::int32_t>(app, 0xe628) != 6) return reinterpret_cast<std::uint64_t>(app);
    struct Vec {
        Byte* b;
        Byte* e;
        Byte* c;
    } v;
    sub_14073e8b0(&v, 2, arg);
    struct Pad {
        Byte* b;
        Byte* c;
        ~Pad() {
            if (b) ::operator delete(b, static_cast<std::size_t>(c - b));
        }
    } pad{v.b, v.c};
    return sub_1405bd990(app + 0xeb40, F<void*>(app, 0xeb48), &v, 1);
}

// 0x14008b3a0: lambda forwarding to app+0xc778.
std::uint64_t AppForward_c778(Byte** cap, void* p) { return sub_1402f63c0(*cap + 0xc778, p); }

namespace {
inline void DisposeStr(Byte* s) {
    char* p = F<char*>(s, 0);
    if (p != reinterpret_cast<char*>(s + 0x10)) ::operator delete(p, F<std::uint64_t>(s, 0x10) + 1);
}
}  // namespace

// 0x14008b530: destructor of a record with strings, vectors of records and a deque.
void Record_Destroy(Byte* self) {
    DisposeStr(self + 0x108);
    DisposeStr(self + 0xe8);
    if (F<void*>(self, 0x98) != nullptr) {
        Byte** node = F<Byte**>(self, 0xc0);
        Byte** last = F<Byte**>(self, 0xe0) + 1;
        while (node < last) {
            void* blk = *node;
            ++node;
            ::operator delete(blk, 0x1f8);
        }
        ::operator delete(F<void*>(self, 0x98), F<std::uint64_t>(self, 0xa0) * 8);
    }
    if (Byte* b = F<Byte*>(self, 0x80)) ::operator delete(b, static_cast<std::size_t>(F<Byte*>(self, 0x90) - b));
    if (Byte* b = F<Byte*>(self, 0x68)) ::operator delete(b, static_cast<std::size_t>(F<Byte*>(self, 0x78) - b));
    {
        Byte* e = F<Byte*>(self, 0x58);
        Byte* b = F<Byte*>(self, 0x50);
        for (; e != b; b += 0x70) {
            DisposeStr(b + 0x48);
            DisposeStr(b + 0x20);
            DisposeStr(b);
        }
        b = F<Byte*>(self, 0x50);
        if (b) ::operator delete(b, static_cast<std::size_t>(F<Byte*>(self, 0x60) - b));
    }
    {
        Byte* e = F<Byte*>(self, 0x40);
        Byte* b = F<Byte*>(self, 0x38);
        for (; e != b; b += 0x80) {
            DisposeStr(b + 0x48);
            DisposeStr(b + 0x28);
            DisposeStr(b + 0x8);
        }
        b = F<Byte*>(self, 0x38);
        if (b) ::operator delete(b, static_cast<std::size_t>(F<Byte*>(self, 0x48) - b));
    }
    {
        Byte* e = F<Byte*>(self, 0x28);
        Byte* b = F<Byte*>(self, 0x20);
        for (; e != b; b += 0x48) {
            DisposeStr(b + 0x20);
            DisposeStr(b);
        }
        b = F<Byte*>(self, 0x20);
        if (b) ::operator delete(b, static_cast<std::size_t>(F<Byte*>(self, 0x30) - b));
    }
}

// 0x14008b790 / 0x14008b940: std::_Rb_tree<...>::_M_erase (node size 0x28).
void RbErase28_b790(Byte* x) {
    while (x != nullptr) {
        RbErase28_b790(F<Byte*>(x, 0x18));
        Byte* y = F<Byte*>(x, 0x10);
        ::operator delete(x, 0x28);
        x = y;
    }
}
void RbErase28_b940(Byte* x) {
    while (x != nullptr) {
        RbErase28_b940(F<Byte*>(x, 0x18));
        Byte* y = F<Byte*>(x, 0x10);
        ::operator delete(x, 0x28);
        x = y;
    }
}

// 0x14008baf0: destructor: map (root at +0x28, node 0x38) + list of shared_ptr (node 0x20).
void MapAndSharedList_Destroy(Byte* self) {
    Byte* i = F<Byte*>(self, 0x28);
    while (i != nullptr) {
        sub_1400ac5f0(F<void*>(i, 0x18));
        Byte* n = i;
        i = F<Byte*>(i, 0x10);
        ::operator delete(n, 0x38);
    }
    Byte* j = F<Byte*>(self, 0);
    while (j != self) {
        Byte* node = j;
        j = F<Byte*>(j, 0);
        Byte* pi = F<Byte*>(node, 0x18);
        if (pi) {
            if (__atomic_sub_fetch(&F<std::int32_t>(pi, 8), 1, __ATOMIC_SEQ_CST) == 0) {
                GB_VCALL(void(void*), pi, 0x10)(pi);
                if (__atomic_sub_fetch(&F<std::int32_t>(pi, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
                    auto destroy = GB_VCALL(void(void*), pi, 0x18);
                    if (reinterpret_cast<char*>(destroy) == GB_GP(char, 0x1400014a0))
                        GB_VCALL(void(void*), pi, 0x8)(pi);
                    else
                        destroy(pi);
                }
            }
        }
        ::operator delete(node, 0x20);
    }
}

}  // namespace gt::options

GB_HOOK(0x140088b80, gt::options::GcLock_Destroy)
GB_HOOK(0x140089620, gt::options::StringEquals)
GB_HOOK(0x140089fb0, gt::options::PairMapFind)
GB_HOOK(0x14008a470, gt::options::StringVector_ReallocAppend)
GB_HOOK(0x14008a7d0, gt::options::RunLocked_a7d0)
GB_HOOK(0x14008a950, gt::options::SharedCount_Assign)
GB_HOOK(0x14008aa10, gt::options::UniquePtrF8_Reset)
GB_HOOK(0x14008aa50, gt::options::UniquePtrF8_Clear)
GB_HOOK(0x14008aac0, gt::options::FnMgr_aac0)
GB_HOOK(0x14008ab00, gt::options::FnMgr_ab00)
GB_HOOK(0x14008ab40, gt::options::FnMgr_ab40)
GB_HOOK(0x14008ab80, gt::options::Rand48Next)
GB_HOOK(0x14008abb0, gt::options::FnMgr_AppInitLambda5)
GB_HOOK(0x14008abe0, gt::options::FnMgr_abe0)
GB_HOOK(0x14008ac20, gt::options::FnMgr_ac20)
GB_HOOK(0x14008ac60, gt::options::FnMgr_ac60)
GB_HOOK(0x14008aca0, gt::options::AppIdlePredicate)
GB_HOOK(0x14008ad20, gt::options::FnMgr_ad20)
GB_HOOK(0x14008ad60, gt::options::FnMgr_ad60)
GB_HOOK(0x14008ada0, gt::options::AppField_ebe8)
GB_HOOK(0x14008adb0, gt::options::FnMgr_adb0)
GB_HOOK(0x14008adf0, gt::options::FnMgr_adf0)
GB_HOOK(0x14008ae30, gt::options::AppIntSetContains)
GB_HOOK(0x14008aea0, gt::options::FnMgr_aea0)
GB_HOOK(0x14008aee0, gt::options::AppGraphicDetail)
GB_HOOK(0x14008afb0, gt::options::AppUpdateGraphicDetail)
GB_HOOK(0x14008b0a0, gt::options::Particle228ImageSurface)
GB_HOOK(0x14008b180, gt::options::AppApplyVerticalOffset)
GB_HOOK(0x14008b210, gt::options::AppForwardByte_c698)
GB_HOOK(0x14008b230, gt::options::AppClockSecondsOfDay)
GB_HOOK(0x14008b2f0, gt::options::AppAppendEntry)
GB_HOOK(0x14008b3a0, gt::options::AppForward_c778)
GB_HOOK(0x14008b3b0, gt::options::RunLocked_b3b0)
GB_HOOK(0x14008b530, gt::options::Record_Destroy)
GB_HOOK(0x14008b790, gt::options::RbErase28_b790)
GB_HOOK(0x14008b940, gt::options::RbErase28_b940)
GB_HOOK(0x14008baf0, gt::options::MapAndSharedList_Destroy)
