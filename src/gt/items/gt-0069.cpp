// Batch gt-0069 (index 68): gt-app functions at 0x1401240c0..0x140125f30
// (subsystem "items.dat / item database").
//
// 0x1401240c0: picks one of two u32 fields (+0x1cc / +0x1d4) of the lazily
//              constructed application singleton (*[0x140d04b70], 0x115f0
//              bytes, constructor 0x1400111d0) depending on a flag byte
//              (+0x1e4) of the object returned by 0x140008d50.
// 0x140124170: inlined (noexcept) destructor of a large game object.  It
//              first stops two worker objects (+0x13a8, +0x13b0) and a queue
//              object (+0x1440), optionally deletes the cached "items.dat"
//              file and the directories created for it, then destroys every
//              member in reverse declaration order (strings, vectors,
//              std::function, boost shared_ptr holders with vtables, ...).
//
// Translated from the objdump of out/base.exe (0x140124170..0x140125f30) –
// Hex-Rays dropped most arguments (sized deletes, rdx of 0x1405d8180) and
// mis-placed several offsets; the assembly is authoritative.  Members are not
// identified, all fields are reached through GB_FIELD with observed offsets.
#include <cstdint>
#include <cstdio>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                   // string::reserve
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);   // string::_M_append
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                          // string::_M_replace
std::uint64_t sub_140a3aed0(const void* str, char c, std::uint64_t pos);  // string::rfind(char, pos)
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99eb0(int err);                         // std::__throw_system_error
[[noreturn]] void sub_140b99670();                                // std::terminate (joinable thread dtor)
void sub_140ace5a0(void* thread);                                 // std::thread::join
int pthread_mutex_lock(void* m);
int pthread_mutex_unlock(void* m);
int pthread_mutex_destroy(void* m);
int _rmdir(const char* path);

// original code
void* sub_140008d50();
void sub_1400111d0(void* app);                                    // application object constructor
void sub_140541480(void* self);
void sub_1405d8180(void* registry, void* obj);
void sub_140087fa0(void* out_str, const char* data, std::uint64_t len, const char* suffix);
void sub_140007050(void* p);
void sub_1400776c0(void* vec_of_strings);                         // vector<string> destructor
void sub_1403eb9e0(void* tree, void* node);                       // _Rb_tree::_M_erase (right subtree)
void sub_140622840(void* p);
void sub_14008c280(void* node);
void sub_14016da50(void* first_iter, void* last_iter);           // deque element destruction
void sub_1400055f0(void* p);
void sub_1407fb8e0(void* p);
void sub_1408e7070(void* p);
void sub_140005120(void* p);
void sub_140006940(void* p);
void sub_140082e60(void* p);
void sub_1405bc1b0(void* p);
void sub_1405db880(void* p);
void sub_1405d1320(void* p);
void sub_1405f0550(void* p);
void sub_1400057b0(void* p);
void sub_1406e4110(void* p, std::uint32_t v);
void sub_14071df70(void* p);
void sub_1406303a0(void* p);
void sub_1406323f0(void* p);
void sub_1407272d0(void* p);
void sub_1407092c0(void* p);
void sub_140001a90(void* ctrl);                                   // sp_counted_base::release
}

namespace gt::items {
namespace {

using gt::inventory::CxxString;

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}

inline char* P(void* base, std::uint64_t off) { return static_cast<char*>(base) + off; }

// Inline std::string destructor (sized delete of capacity + 1).
inline void StrDtor(void* s_) {
    CxxString* s = static_cast<CxxString*>(s_);
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Inline std::vector<T> storage release (begin at +0, end_of_storage at +0x10).
inline void VecFree(void* v) {
    char* b = F<char*>(v, 0);
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(v, 0x10) - b));
}

// Inline std::function destructor: manager(&f, &f, __destroy_functor).
using Manager = bool (*)(void*, void*, int);
inline void FnDtor(void* f) {
    Manager m = F<Manager>(f, 0x10);
    if (m != nullptr) m(f, f, 3);
}

// Object with vtable at +0 and a boost::shared_ptr (px +8, pn +0x10): the
// destructor resets the vtable to the class's own (refptr cell + 0x10) and
// releases the control block.
inline void VptrRelease(void* obj, std::uint64_t refptr_va) {
    void* ctrl = F<void*>(obj, 0x10);
    F<char*>(obj, 0) = *GB_GP(char*, refptr_va) + 0x10;
    if (ctrl != nullptr) sub_140001a90(ctrl);
}

// Worker object at +0x13a8 / +0x13b0: mutex +0x20, state {+0x28 int,
// +0x30 string, +0x50 string, +0x70 int}, generation +0x78,
// std::atomic<bool> stop +0x80, std::thread +0x88.
// stop.exchange(true); join; lock; state = State{}; ++generation; unlock.
inline void StopWorker(char* w) {
    __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(w + 0x80), 1, __ATOMIC_SEQ_CST);
    if (F<std::uint64_t>(w, 0x88) != 0) sub_140ace5a0(w + 0x88);
    int err = pthread_mutex_lock(w + 0x20);
    if (err != 0) sub_140b99eb0(err);
    std::uint64_t gen = F<std::uint64_t>(w, 0x78);
    // Move-assignment from a value-initialised temporary (both strings empty
    // and local): the target strings keep their buffers and become empty.
    F<std::uint32_t>(w, 0x28) = 0;
    CxxString* s1 = reinterpret_cast<CxxString*>(w + 0x30);
    s1->ptr[0] = 0;
    s1->length = 0;
    CxxString* s2 = reinterpret_cast<CxxString*>(w + 0x50);
    s2->ptr[0] = 0;
    s2->length = 0;
    F<std::uint32_t>(w, 0x70) = 0;
    F<std::uint64_t>(w, 0x78) = gen + 1;
    pthread_mutex_unlock(w + 0x20);
}

// Queue object at +0x1440 (0x48 bytes): mutex +0, flag byte +8, buffer
// {+0x10 begin .. +0x30 end_of_storage}, std::atomic<bool> stop +0x38,
// std::thread +0x40.
inline void StopQueue(char* q) {
    __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(q + 0x38), 1, __ATOMIC_SEQ_CST);
    if (F<std::uint64_t>(q, 0x40) != 0) sub_140ace5a0(q + 0x40);
    int err = pthread_mutex_lock(q);
    if (err != 0) sub_140b99eb0(err);
    char* b = F<char*>(q, 0x10);
    F<std::uint8_t>(q, 0x8) = 0;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(q, 0x30) - b));
    F<std::uint64_t>(q, 0x10) = 0;
    F<std::uint64_t>(q, 0x18) = 0;
    F<std::uint64_t>(q, 0x20) = 0;
    F<std::uint64_t>(q, 0x28) = 0;
    F<std::uint64_t>(q, 0x30) = 0;
    pthread_mutex_unlock(q);
}

inline void InitLocal(CxxString* s) {
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->length = 0;
}

// Delete <dir>items.dat and every directory prefix of the listed sub paths.
void RemoveItemsCache(char* self) {
    const CxxString* dir = reinterpret_cast<const CxxString*>(self + 0x32c0);
    CxxString tmp;
    sub_140087fa0(&tmp, dir->ptr, dir->length, GB_GP(const char, 0x140bd9fa0));  // dir + "items.dat"
    ::remove(tmp.ptr);
    sub_140acf650(&tmp);

    CxxString* it = F<CxxString*>(self, 0x33c0);
    CxxString* end = F<CxxString*>(self, 0x33c8);
    for (; end != it; ++it) {
        std::uint64_t sub_len = it->length;
        std::uint64_t dir_len = dir->length;
        const char* sub_ptr = it->ptr;
        const char* dir_ptr = dir->ptr;
        InitLocal(&tmp);
        sub_140ad2260(&tmp, sub_len + dir_len);
        if (0x7ffffffffffffffeull - tmp.length < dir_len)
            sub_140b99a30(GB_GP(const char, 0x140bd9faa));  // "basic_string::append"
        sub_140ad2390(&tmp, dir_ptr, dir_len);
        if (0x7ffffffffffffffeull - tmp.length < sub_len)
            sub_140b99a30(GB_GP(const char, 0x140bd9faa));
        sub_140ad2390(&tmp, sub_ptr, sub_len);
        ::remove(tmp.ptr);
        StrDtor(&tmp);

        std::uint64_t pos = sub_140a3aed0(it, '/', ~0ull);
        while (pos != ~0ull) {
            // tmp = it->substr(0, pos)
            std::uint64_t n = it->length;
            tmp.ptr = tmp.buf;
            const char* src = it->ptr;
            if (pos <= n) n = pos;
            std::uint64_t len = n;
            if (n <= 0xf) {
                if (n == 1)
                    tmp.buf[0] = src[0];
                else if (n != 0)
                    __builtin_memcpy(tmp.buf, src, n);
            } else {
                tmp.ptr = sub_140ad2550(&tmp, &len, 0);
                tmp.capacity = len;
                __builtin_memcpy(tmp.ptr, src, n);
            }
            tmp.ptr[len] = 0;
            tmp.length = len;
            // path = *dir + std::move(tmp)  (insert at 0, then move out)
            CxxString* r = static_cast<CxxString*>(
                sub_140acf670(&tmp, 0, 0, dir->ptr, dir->length));
            CxxString path;
            path.ptr = path.buf;
            std::uint64_t rlen;
            if (r->ptr == r->buf) {
                rlen = r->length;
                std::uint32_t cnt = static_cast<std::uint32_t>(rlen + 1) & 0x3f;
                for (std::uint32_t i = 0; i < cnt; ++i) path.buf[i] = r->buf[i];
            } else {
                path.ptr = r->ptr;
                path.capacity = r->capacity;
                rlen = r->length;
            }
            path.length = rlen;
            r->ptr = r->buf;
            r->buf[0] = 0;
            r->length = 0;
            _rmdir(path.ptr);
            StrDtor(&path);
            StrDtor(&tmp);
            if (pos == 0) break;
            pos = sub_140a3aed0(it, '/', pos - 1);
        }
    }
    _rmdir(dir->ptr);
}

// Deque storage release: nodes [start.node, finish.node] of node_size bytes,
// then the map (map_size * 8).
inline void DequeFree(char* self, std::uint64_t map_off, std::uint64_t node_size) {
    void** map = F<void**>(self, map_off);
    if (map == nullptr) return;
    void** n = F<void**>(self, map_off + 0x28);           // start._M_node
    void** last = F<void**>(self, map_off + 0x48) + 1;    // finish._M_node + 1
    while (n < last) {
        void* node = *n;
        ++n;
        sub_140af1ff0(node, node_size);
    }
    sub_140af1ff0(F<void*>(self, map_off), F<std::uint64_t>(self, map_off + 8) * 8);
}

void DestroyItemRenderer(char* o) {  // object of 0x2c0 bytes held at **(+0x3298)
    void* node = F<void*>(o, 0x2a0);
    F<char*>(o, 0x250) = GB_GP(char, 0x140bda878);
    while (node != nullptr) {
        char* cur = static_cast<char*>(node);
        sub_1403eb9e0(o + 0x290, F<void*>(cur, 0x18));
        node = F<void*>(cur, 0x10);
        VecFree(cur + 0x40);
        StrDtor(cur + 0x20);
        sub_140af1ff0(cur, 0x58);
    }
    CxxString* e = F<CxxString*>(o, 0x280);
    CxxString* s = F<CxxString*>(o, 0x278);
    for (; e != s; ++s) StrDtor(s);
    VecFree(o + 0x278);
    static constexpr std::uint16_t kFns[] = {0x258, 0x230, 0x210, 0x1f0, 0x1d0, 0x1b0,
                                             0x190, 0x170, 0x150, 0x130, 0x110};
    for (std::uint16_t off : kFns) FnDtor(o + off);
    sub_140622840(o);
    sub_140af1ff0(o, 0x2c0);
}

void DestroyVecOfVecs(char* owner, std::uint64_t off) {
    char* end = F<char*>(owner, off + 8);
    char* it = F<char*>(owner, off);
    for (; end != it; it += 0x18) {
        char* b = F<char*>(it, 0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(it, 0x10) - b));
    }
    VecFree(owner + off);
}

void DestroyWorld(char* w) {  // object of 0x288 bytes held at **(+0x890)
    sub_1406e4110(w, 0);
    void** pp = F<void**>(w, 0xd0);
    if (pp != nullptr) {
        char* inner = static_cast<char*>(*pp);
        if (F<std::uint8_t>(inner, 0x92) != 0)
            F<std::uint8_t>(inner, 0x93) = 1;
        else
            sub_14071df70(inner);
    }
    sub_1406303a0(w + 0x230);
    sub_140acf650(w + 0x1f8);
    sub_14008c280(F<void*>(w, 0x1d8));
    FnDtor(w + 0x1a8);
    for (std::uint64_t off = 0x1a0; off >= 0xe0; off -= 0x10) {
        void* p = F<void*>(w, off);
        if (p != nullptr) sub_1400057b0(p);
    }
    void** holder = F<void**>(w, 0xd0);
    if (holder != nullptr) {
        char* r = static_cast<char*>(*holder);
        if (r != nullptr) {
            sub_1406323f0(r + 0x1d8);
            DestroyVecOfVecs(r, 0x1c0);
            DestroyVecOfVecs(r, 0x1a8);
            sub_1407272d0(r + 0x180);
            VecFree(r + 0x138);
            sub_140acf650(r + 0xa0);
            sub_1406323f0(r);
            sub_140af1ff0(r, 0x200);
        }
        sub_140af1ff0(holder, 8);
    }
    void* p = F<void*>(w, 0xc8);
    if (p != nullptr) {
        sub_1407092c0(p);
        sub_140af1ff0(p, 8);
    }
    sub_1406303a0(w + 0xb0);
    FnDtor(w);
    sub_140af1ff0(w, 0x288);
}

}  // namespace

// ---------------------------------------------------------------------------
std::uint32_t sub_1401240c0() {
    char* sel = static_cast<char*>(sub_140008d50());
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    bool flag = F<std::uint8_t>(sel, 0x1e4) != 0;
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        struct Guard {
            void* p;
            ~Guard() {
                if (p != nullptr) sub_140af1ff0(p, 0x115f0);
            }
        } g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return flag ? F<std::uint32_t>(app, 0x1cc) : F<std::uint32_t>(app, 0x1d4);
}

// ---------------------------------------------------------------------------
void sub_140124170(char* self) noexcept {
    StopWorker(F<char*>(self, 0x13a8));
    StopWorker(F<char*>(self, 0x13b0));
    StopQueue(F<char*>(self, 0x1440));
    sub_140541480(self);
    if (F<void*>(self, 0x9a8) != nullptr)
        sub_1405d8180(*GB_GP(void*, 0x140d04a50), F<void*>(self, 0x9a8));
    if (F<std::uint8_t>(self, 0x32a0) != 0 && F<std::uint64_t>(self, 0x32c8) != 0)
        RemoveItemsCache(self);

    sub_140007050(self + 0x3410);
    sub_140007050(self + 0x3400);
    VecFree(self + 0x33e0);
    sub_1400776c0(self + 0x33c0);
    sub_140acf650(self + 0x33a0);
    sub_140acf650(self + 0x3378);
    sub_140acf650(self + 0x3358);
    {
        char* e = F<char*>(self, 0x3348);
        for (char* it = F<char*>(self, 0x3340); e != it; it += 0x48) {
            StrDtor(it + 0x20);
            StrDtor(it);
        }
        VecFree(self + 0x3340);
    }
    sub_140acf650(self + 0x3320);
    sub_140acf650(self + 0x3300);
    sub_140acf650(self + 0x32e0);
    sub_140acf650(self + 0x32c0);
    {
        void** h = F<void**>(self, 0x3298);
        if (h != nullptr) {
            if (*h != nullptr) DestroyItemRenderer(static_cast<char*>(*h));
            sub_140af1ff0(h, 8);
        }
    }
    {
        char* e = F<char*>(self, 0x3280);
        for (char* it = F<char*>(self, 0x3278); e != it; it += 0x40) {
            StrDtor(it + 0x20);
            StrDtor(it);
        }
        VecFree(self + 0x3278);
    }
    sub_140acf650(self + 0x3258);
    sub_14008c280(F<void*>(self, 0x3210));
    {
        alignas(16) std::uint64_t first[4];
        alignas(16) std::uint64_t last[4];
        for (int i = 0; i < 4; ++i) first[i] = F<std::uint64_t>(self, 0x31b8 + 8 * i);
        for (int i = 0; i < 4; ++i) last[i] = F<std::uint64_t>(self, 0x31d8 + 8 * i);
        sub_14016da50(first, last);
    }
    DequeFree(self, 0x31a8, 0x168);
    sub_140acf650(self + 0x3180);
    VecFree(self + 0x3158);
    sub_140acf650(self + 0x3130);
    sub_1400055f0(self + 0x2f08);
    sub_14008c280(F<void*>(self, 0x2ee8));
    sub_1407fb8e0(self + 0x1568);
    sub_140acf650(self + 0x1508);
    sub_140acf650(self + 0x14e8);
    sub_140acf650(self + 0x14c8);
    sub_140acf650(self + 0x14a8);
    sub_140acf650(self + 0x1488);
    sub_140acf650(self + 0x1468);
    sub_140acf650(self + 0x1448);
    StopQueue(F<char*>(self, 0x1440));
    {
        char* q = F<char*>(self, 0x1440);
        if (q != nullptr) {
            if (F<std::uint64_t>(q, 0x40) != 0) sub_140b99670();  // ~thread on a joinable thread
            char* b = F<char*>(q, 0x10);
            if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(q, 0x30) - b));
            pthread_mutex_destroy(q);
            sub_140af1ff0(q, 0x48);
        }
    }
    StrDtor(self + 0x1420);
    StrDtor(self + 0x1400);
    StrDtor(self + 0x13e0);
    StrDtor(self + 0x13c0);
    sub_1408e7070(self + 0x13b0);
    sub_1408e7070(self + 0x13a8);
    sub_140acf650(self + 0x1380);
    sub_140acf650(self + 0x1360);
    sub_140005120(self + 0x11d8);
    sub_140006940(self + 0x1030);
    VecFree(self + 0xfb0);
    sub_140082e60(self + 0xf88);
    if (F<void*>(self, 0xf40) != nullptr) sub_1405bc1b0(F<void*>(self, 0xf40));
    F<std::uint64_t>(self, 0xf40) = 0;
    F<std::uint64_t>(self, 0xf48) = 0;
    F<std::uint32_t>(self, 0xf50) = 0;
    F<std::uint64_t>(self, 0xf58) = 0;
    sub_140acf650(self + 0xf60);
    sub_1405db880(self + 0xd40);
    sub_1405db880(self + 0xb40);
    sub_1400776c0(self + 0xb28);
    sub_1405d1320(self + 0xab0);
    static constexpr std::uint16_t kSprites[] = {0xa40, 0xa38};
    for (std::uint64_t off : kSprites) {
        void* p = F<void*>(self, off);
        if (p != nullptr) {
            sub_1405f0550(p);
            sub_140af1ff0(p, 0xf8);
        }
    }
    DequeFree(self, 0x9d0, 0x1f8);
    {
        void* o = F<void*>(self, 0x9a8);
        if (o != nullptr) GB_VCALL(void(void*), o, 0x8)(o);
    }
    sub_140acf650(self + 0x978);
    sub_140acf650(self + 0x950);
    sub_140acf650(self + 0x910);
    sub_140acf650(self + 0x8f0);
    for (std::uint64_t off = 0x8d0; off >= 0x8a0; off -= 0x10) {
        void* p = F<void*>(self, off);
        if (p != nullptr) sub_1400057b0(p);
    }
    {
        void** h = F<void**>(self, 0x890);
        if (h != nullptr) {
            if (*h != nullptr) DestroyWorld(static_cast<char*>(*h));
            sub_140af1ff0(h, 8);
        }
    }

    // Remaining members in reverse order: vtable+shared_ptr holders
    // (kind 0, refptr cell of the vtable) and std::function (kind 1).
    struct Op {
        std::uint16_t off;
        std::uint8_t kind;
        std::uint64_t refptr;
    };
    static constexpr Op kOps[] = {
        {0x878, 0, 0x140d08bf0}, {0x860, 0, 0x140d08c20},
        {0x840, 1, 0}, {0x820, 1, 0}, {0x800, 1, 0}, {0x7e0, 1, 0}, {0x7c0, 1, 0},
        {0x7a0, 1, 0}, {0x780, 1, 0}, {0x760, 1, 0}, {0x740, 1, 0}, {0x720, 1, 0},
        {0x700, 1, 0}, {0x6e0, 1, 0}, {0x6c0, 1, 0}, {0x6a0, 1, 0},
        {0x688, 0, 0x140d08c20}, {0x670, 0, 0x140d08b40},
        {0x650, 1, 0}, {0x630, 1, 0}, {0x610, 1, 0}, {0x5f0, 1, 0}, {0x5d0, 1, 0},
        {0x5b0, 1, 0}, {0x590, 1, 0}, {0x568, 1, 0}, {0x548, 1, 0}, {0x528, 1, 0},
        {0x508, 1, 0}, {0x4e8, 1, 0}, {0x4c8, 1, 0},
        {0x4b0, 0, 0x140d08b70}, {0x498, 0, 0x140d08bb0},
        {0x478, 1, 0}, {0x458, 1, 0}, {0x438, 1, 0},
        {0x418, 0, 0x140d08b90}, {0x400, 0, 0x140d08bc0}, {0x3e8, 0, 0x140d08ae0},
        {0x3d0, 0, 0x140d08ac0}, {0x3b8, 0, 0x140d08b50}, {0x3a0, 0, 0x140d08c20},
        {0x388, 0, 0x140d08c20}, {0x370, 0, 0x140d08b20}, {0x358, 0, 0x140d08af0},
        {0x340, 0, 0x140d08af0}, {0x328, 0, 0x140d08af0}, {0x310, 0, 0x140d08b00},
        {0x2f8, 0, 0x140d08af0}, {0x2e0, 0, 0x140d08a80}, {0x2c8, 0, 0x140d08b10},
        {0x2b0, 0, 0x140d08c20}, {0x298, 0, 0x140d08b80}, {0x280, 0, 0x140d08ba0},
        {0x260, 1, 0}, {0x240, 1, 0}, {0x220, 1, 0},
        {0x208, 0, 0x140d08af0}, {0x1f0, 0, 0x140d08c20}, {0x1d8, 0, 0x140d08c20},
        {0x1c0, 0, 0x140d08c20}, {0x1a8, 0, 0x140d08ab0}, {0x190, 0, 0x140d08c00},
        {0x170, 1, 0},
        {0x158, 0, 0x140d08c00}, {0x140, 0, 0x140d08aa0}, {0x128, 0, 0x140d08af0},
        {0x110, 0, 0x140d08c10}, {0xf8, 0, 0x140d08ad0}, {0xe0, 0, 0x140d08bd0},
        {0xc8, 0, 0x140d08be0}, {0xb0, 0, 0x140d08b60}, {0x98, 0, 0x140d08c20},
        {0x80, 0, 0x140d08c20}, {0x68, 0, 0x140d08b20}, {0x50, 0, 0x140d08b00},
        {0x30, 1, 0},
        {0x10, 0, 0x140d08b50},
    };
    for (const Op& op : kOps) {
        if (op.kind == 0)
            VptrRelease(self + op.off, op.refptr);
        else
            FnDtor(self + op.off);
    }
    void* ctrl = F<void*>(self, 0x8);
    if (ctrl != nullptr) sub_140001a90(ctrl);
}

}  // namespace gt::items

GB_HOOK(0x1401240c0, gt::items::sub_1401240c0)
GB_HOOK(0x140124170, gt::items::sub_140124170)
