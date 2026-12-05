// Batch gt-0557 (work/batches.json index 556): gt-app functions at
// 0x140b81590..0x140b84d00 - mostly inlined destructors of harness /
// Lua-host records (std::string members, vectors, a std::deque, std::function
// members), two std::function call wrappers with catch(...), the Lua host
// request entry, and two noreturn exception throwers (std::system_error
// "Windows cache ...", std::bad_variant_access).
//
// Translated from the disassembly (rebuild-asm/text/chunks/140b7ded0.asm)
// with the ida-full Hex-Rays output as a hint only (it drops the size
// argument of several operator delete calls and the argument of tail calls).
// Owner structs are not identified, so every field is reached through
// GB_FIELD at the observed offset.
//
// Recurring layouts:
//   std::__cxx11::string (0x20): +0 ptr, +8 len, +0x10 local buffer/capacity
//   std::function (0x20):        +0 _Any_data, +0x10 manager, +0x18 invoker
//   "value" element:             variant whose signed index byte is at
//                                +0x30 from its storage; 0xff = empty,
//                                0..3 trivial, 5 = vector<56-byte value>,
//                                6 = tree (sub_1406336a0), else std::string.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140acf650(void* str);                                   // std::string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, const allocator&)
void sub_1400883a0(void* str, const void* p, std::uint64_t n);   // std::string::_M_construct(p, p + n)
void* sub_140ad0ee0(void* str, const char* s);                   // std::string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                        // std::string(std::string&&)
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);  // std::string::insert(pos, const char*)
void* sub_140ac9ab0();                                           // std::system_category()
void sub_140158d20(void* out, const char* p, std::uint64_t n, void* rhs);  // string concat
void sub_140abd6b0(void* e, void* str);                          // std::runtime_error(const std::string&)
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // std::logic_error::~logic_error
void sub_140aa9b10(void* e);                                     // std::system_error::~system_error
void sub_14073d640(void* e);                                     // std::bad_variant_access::~bad_variant_access
void sub_140077ce0(void* cb);                                    // _Sp_counted_base::_M_release_last_use

// original code
void sub_140633530(void* v);
void sub_140633600(void* v);
void sub_1406336a0(void* tree_root);
void sub_1402bbac0(void* p);
void sub_140645fe0(void* m, void* p, void* v);
void sub_1406474b0(void* m, void* p, void* v);
void sub_1406e4110(void* self, int flag);
void sub_14071df70(void* p);
void sub_1406ff040(void* self, void* req);
void sub_140933030(void* rt);
void sub_1406feb70(void* self, void* req, int flag);
void sub_140b8246c(void* deque, void* quad);
void sub_140b81e3a(void* quad);
}

namespace gt::testharness {
namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    u64 len;
    char buf[16];
};

using FnMgr = void (*)(void* dest, void* src, int op);
using FnInvoke1 = void (*)(void* fn, void* arg);

// Inlined std::string destructor at base+off.
inline void DisposeStr(char* base, u64 off) {
    char* s = base + off;
    char* p = F(char*, s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F(u64, s, 0x10) + 1);
}

// Inlined std::function destructor (manager at +0x10, op 3 = destroy).
inline void DestroyFn(char* fn) {
    FnMgr m = F(FnMgr, fn, 0x10);
    if (m != nullptr) m(fn, fn, 3);
}

// Inlined std::vector<T> storage release: begin at +off, end-of-storage at +off+0x10.
inline void FreeVec(char* base, u64 off) {
    char* b = F(char*, base, off);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, base, off + 0x10) - b));
}

// Inlined variant destructor, "trivial 5" form: case 5 calls sub_140633530.
inline void DestroyValueA(char* storage) {
    std::int64_t idx = static_cast<signed char>(F(u8, storage, 0x30));
    if (static_cast<u8>(idx) == 0xff || static_cast<u64>(idx) <= 3) return;
    if (idx == 5) {
        sub_140633530(storage);
    } else if (idx == 6) {
        sub_1406336a0(F(void*, storage, 0x10));
    } else {
        DisposeStr(storage, 0);
    }
}

// Inlined variant destructor, "expanded 5" form: the vector<56-byte value> of
// case 5 is walked inline.
inline void DestroyValueB(char* storage) {
    std::int64_t idx = static_cast<signed char>(F(u8, storage, 0x30));
    if (static_cast<u8>(idx) == 0xff || static_cast<u64>(idx) <= 3) return;
    if (idx == 5) {
        char* end = F(char*, storage, 8);
        for (char* it = F(char*, storage, 0); end != it; it += 0x38) {
            if (F(u8, it, 0x30) != 0xff) sub_140633600(it);
        }
        FreeVec(storage, 0);
    } else if (idx == 6) {
        sub_1406336a0(F(void*, storage, 0x10));
    } else {
        DisposeStr(storage, 0);
    }
}

}  // namespace

// 0x140b81590: destroys the std::string members at +0x138, +0x118, +0xc8,
// +0xa8, +0x88, +0x60, +0x28 (reverse declaration order).
void Dtor_81590(char* self) {
    DisposeStr(self, 0x138);
    DisposeStr(self, 0x118);
    DisposeStr(self, 0xc8);
    DisposeStr(self, 0xa8);
    DisposeStr(self, 0x88);
    DisposeStr(self, 0x60);
    DisposeStr(self, 0x28);
}

// 0x140b81690: destructor - vector<0x48 rec{str,str}> at +0xb0, string +0x90,
// vector<0xc0 rec{5 strings}> at +0x70, strings +0x50, +0x30.
void Dtor_81690(char* self) {
    char* end = F(char*, self, 0xb8);
    for (char* it = F(char*, self, 0xb0); end != it; it += 0x48) {
        DisposeStr(it, 0x20);
        DisposeStr(it, 0);
    }
    FreeVec(self, 0xb0);
    DisposeStr(self, 0x90);
    end = F(char*, self, 0x78);
    for (char* it = F(char*, self, 0x70); end != it; it += 0xc0) {
        DisposeStr(it, 0x98);
        DisposeStr(it, 0x60);
        DisposeStr(it, 0x40);
        DisposeStr(it, 0x20);
        DisposeStr(it, 0);
    }
    FreeVec(self, 0x70);
    DisposeStr(self, 0x50);
    DisposeStr(self, 0x30);
}

// 0x140b81830: invokes the std::function at +0xb0 with one pointer argument
// while the re-entrancy flag at +0x1c0 is set; exceptions are swallowed.
void InvokeGuarded_81830(char* self, void* arg) {
    u8 saved = F(u8, self, 0x1c0);
    F(u8, self, 0x1c0) = 1;
    if (F(u64, self, 0xc0) != 0) {
        void* tmp = arg;
        try {
            F(FnInvoke1, self, 0xc8)(self + 0xb0, &tmp);
        } catch (...) {
        }
    }
    F(u8, self, 0x1c0) = saved;
}

// 0x140b81890: replays the pending 0x18-byte entries {?, value, flag} of
// obj (+0x148..+0x150) into the sink at self+0xf8 (exceptions swallowed per
// entry), then clears the vector.  Returns the vector begin (rax).
char* FlushPending_81890(char* self, char* obj) {
    if (F(u64, self, 0xf8) != 0) {
        char* it = F(char*, obj, 0x148);
        char* end = F(char*, obj, 0x150);
        for (; end != it; it += 0x18) {
            void* v = F(void*, it, 8);
            void* m = F(void*, self, 0xf8);
            try {
                if (F(u8, it, 0x10) != 0)
                    sub_140645fe0(m, obj + 0x10, v);
                else
                    sub_1406474b0(m, obj + 0x10, v);
            } catch (...) {
            }
        }
    }
    char* b = F(char*, obj, 0x148);
    if (b != F(char*, obj, 0x150)) F(char*, obj, 0x150) = b;
    return b;
}

// 0x140b8191c: destructor - vector at +0x148, member +0x130, strings +0xd0,
// +0xb0, vector<0x220 rec> at +0x58 (vector +0x1b8, shared_ptr ctrl +0x1b0,
// 9 strings), strings +0x30, +0x10.
void Dtor_8191c(char* self) {
    FreeVec(self, 0x148);
    sub_1402bbac0(self + 0x130);
    DisposeStr(self, 0xd0);
    DisposeStr(self, 0xb0);
    char* end = F(char*, self, 0x60);
    for (char* it = F(char*, self, 0x58); end != it; it += 0x220) {
        FreeVec(it, 0x1b8);
        char* cb = F(char*, it, 0x1b0);
        if (cb != nullptr) {
            if (__atomic_load_n(reinterpret_cast<u64*>(cb + 8), __ATOMIC_RELAXED) == 0x100000001ull) {
                F(u64, cb, 8) = 0;
                GB_VCALL(void(void*), cb, 0x10)(cb);
                GB_VCALL(void(void*), cb, 0x18)(cb);
            } else if (__atomic_fetch_sub(reinterpret_cast<std::int32_t*>(cb + 8), 1, __ATOMIC_ACQ_REL) == 1) {
                sub_140077ce0(cb);
            }
        }
        DisposeStr(it, 0x180);
        DisposeStr(it, 0x160);
        DisposeStr(it, 0x130);
        DisposeStr(it, 0x108);
        DisposeStr(it, 0xd0);
        DisposeStr(it, 0x60);
        DisposeStr(it, 0x40);
        DisposeStr(it, 0x20);
        DisposeStr(it, 0);
    }
    FreeVec(self, 0x58);
    DisposeStr(self, 0x30);
    DisposeStr(self, 0x10);
}

// 0x140b81b90: unique_ptr deleter of a 0x60-byte record {string, vector<0x68
// rec{3 strings}> at +0x28, std::function at +0x40}.
void DeleteRecord_81b90(char** holder) {
    char* r = *holder;
    if (r == nullptr) return;
    DestroyFn(r + 0x40);
    char* end = F(char*, r, 0x30);
    for (char* it = F(char*, r, 0x28); end != it; it += 0x68) {
        DisposeStr(it, 0x40);
        DisposeStr(it, 0x20);
        DisposeStr(it, 0);
    }
    FreeVec(r, 0x28);
    DisposeStr(r, 0);
    sub_140af1ff0(r, 0x60);
}

// 0x140b81c70
void Close_81c70(char* self) {
    sub_1406e4110(self, 0);
    char* p = F(char*, self, 0xd0);
    if (p == nullptr) return;
    char* c = F(char*, p, 0);
    if (F(u8, c, 0x92) != 0) {
        F(u8, c, 0x93) = 1;
        return;
    }
    sub_14071df70(c);
}

// 0x140b81cb0: destructor of a 0x80-byte {string key, value at +0x20}.
void DtorKeyValue_81cb0(char* self) {
    DestroyValueA(self + 0x20);
    DisposeStr(self, 0);
}

// 0x140b81d30: std::vector<std::vector<T>> destructor (0x18-byte elements).
void DtorVecVec_81d30(char* self) {
    char* end = F(char*, self, 8);
    for (char* it = F(char*, self, 0); end != it; it += 0x18) FreeVec(it, 0);
    FreeVec(self, 0);
}

// 0x140b81d90: destroys six std::function members (+0xa0 down to +0).
void DtorFns6_81d90(char* self) {
    DestroyFn(self + 0xa0);
    DestroyFn(self + 0x80);
    DestroyFn(self + 0x60);
    DestroyFn(self + 0x40);
    DestroyFn(self + 0x20);
    DestroyFn(self);
}

// 0x140b81e3a: destructor of a four-string record (0x80 bytes).
void DtorQuad_81e3a(char* self) {
    DisposeStr(self, 0x60);
    DisposeStr(self, 0x40);
    DisposeStr(self, 0x20);
    DisposeStr(self, 0);
}

// 0x140b81eb4: Lua host request entry.  Rejects re-entry with
// std::logic_error("Lua runtime entry is not reentrant"), then queues the
// record {req name, req +0x20 string, "host", source} into self+0x210.
void LuaHostEntry_81eb4(char* self, char* req, RawString* source) {
    sub_1406ff040(self, req);
    char** rtp = F(char**, req, 0xe8);
    char* rt = *rtp;
    if ((F(u8, rt, 0x639) | F(u8, rt, 0x63a)) != 0) {
        void* e = sub_140af2120(0x10);
        try {
            sub_140aa5ba0(e, GB_GP(const char, 0x140c9e6c8));  // "Lua runtime entry is not reentrant"
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    sub_140933030(rt);
    F(u32, *rtp, 0x5f8) = 3;
    sub_1406feb70(self, req, 0);
    F(u8, req, 0xf1) = 1;

    RawString q[4];
    char tmp_alloc;
    q[0].ptr = q[0].buf;
    sub_1400883a0(&q[0], F(char*, req, 0), F(u64, req, 8));
    try {
        q[1].ptr = q[1].buf;
        sub_1400883a0(&q[1], F(char*, req, 0x20), F(u64, req, 0x28));
        try {
            sub_140075c40(&q[2], GB_GP(const char, 0x140c9e9c3), &tmp_alloc);  // "host"
            try {
                q[3].ptr = q[3].buf;
                sub_1400883a0(&q[3], source->ptr, source->len);
            } catch (...) {
                sub_140acf650(&q[2]);
                throw;
            }
        } catch (...) {
            sub_140acf650(&q[1]);
            throw;
        }
    } catch (...) {
        sub_140acf650(&q[0]);
        throw;
    }
    try {
        sub_140b8246c(self + 0x210, q);
    } catch (...) {
        sub_140b81e3a(q);
        throw;
    }
    sub_140b81e3a(q);
}

// 0x140b82040: std::deque<KeyValue> destructor (0x80-byte elements, 0x200
// byte nodes): +0 map, +8 map size, +0x10 start{cur,first,last,node},
// +0x30 finish{cur,first,last,node}.
void DtorDeque_82040(char* self) {
    char* start_node = F(char*, self, 0x28);
    char* finish_node = F(char*, self, 0x48);
    char* finish_cur = F(char*, self, 0x30);
    char* finish_first = F(char*, self, 0x38);
    char* start_cur = F(char*, self, 0x10);
    char* start_last = F(char*, self, 0x20);
    char** node = reinterpret_cast<char**>(start_node + 8);
    if (reinterpret_cast<char*>(node) < finish_node) {
        do {
            char* e = *node;
            char* e_end = e + 0x200;
            do {
                DestroyValueB(e + 0x20);
                DisposeStr(e, 0);
                e += 0x80;
            } while (e != e_end);
            ++node;
        } while (reinterpret_cast<char*>(node) < finish_node);
    } else if (start_node == finish_node) {
        for (char* e = start_cur; finish_cur != e; e += 0x80) {
            if (F(u8, e, 0x50) != 0xff) sub_140633600(e + 0x20);
            DisposeStr(e, 0);
        }
        goto free_map;
    }
    for (char* e = start_cur; start_last != e; e += 0x80) {
        DestroyValueA(e + 0x20);
        DisposeStr(e, 0);
    }
    for (char* e = finish_first; finish_cur != e; e += 0x80) {
        DestroyValueA(e + 0x20);
        DisposeStr(e, 0);
    }
free_map:
    if (F(u64, self, 0) != 0) {
        char** n = F(char**, self, 0x28);
        char** last = reinterpret_cast<char**>(F(char*, self, 0x48) + 8);
        while (n < last) {
            char* p = *n;
            ++n;
            sub_140af1ff0(p, 0x200);
        }
        sub_140af1ff0(F(void*, self, 0), F(u64, self, 8) * 8);
    }
}

// 0x140b822ea: destructor with an engaged-flag member at +0x138 (value at
// +0xf8, string +0x88) and a string at +0x28.
void Dtor_822ea(char* self) {
    if (F(u8, self, 0x138) != 0) {
        F(u8, self, 0x138) = 0;
        if (F(u8, self, 0x128) != 0xff) sub_140633600(self + 0xf8);
        DisposeStr(self, 0x88);
    }
    DisposeStr(self, 0x28);
}

// 0x140b8235e: std::vector<0xd8 rec{string +0x28, value +0x98}> destructor.
void DtorVec_8235e(char* self) {
    char* end = F(char*, self, 8);
    for (char* it = F(char*, self, 0); end != it; it += 0xd8) {
        DestroyValueB(it + 0x98);
        DisposeStr(it, 0x28);
    }
    FreeVec(self, 0);
}

// 0x140b8313c: destructor of {string, std::function at +0x20}.
void Dtor_8313c(char* self) {
    DestroyFn(self + 0x20);
    DisposeStr(self, 0);
}

// 0x140b8317f: throws std::system_error(code, system_category(),
// "Windows cache " + what).
[[noreturn]] void ThrowWindowsCacheError(const char* what, std::int32_t code) {
    void* e = sub_140af2120(0x20);
    RawString s50, s30, s70, s90, sb0;
    void* cat;
    char tmp_alloc;
    try {
        sub_140075c40(&s50, GB_GP(const char, 0x140c9f2f0), &tmp_alloc);  // "Windows cache "
        try {
            void* r = sub_140ad0ee0(&s50, what);
            sub_140ad27c0(&s30, r);
            try {
                cat = sub_140ac9ab0();
                GB_VCALL(void(void*, void*, std::int32_t), cat, 0x20)(&s70, cat, code);
                try {
                    r = sub_140ad1580(&s70, 0, GB_GP(const char, 0x140c9f2ff));  // ": "
                    sub_140ad27c0(&s90, r);
                    try {
                        sub_140158d20(&sb0, s30.ptr, s30.len, &s90);
                        try {
                            sub_140abd6b0(e, &sb0);
                        } catch (...) {
                            sub_140acf650(&sb0);
                            throw;
                        }
                    } catch (...) {
                        sub_140acf650(&s90);
                        throw;
                    }
                } catch (...) {
                    sub_140acf650(&s70);
                    throw;
                }
            } catch (...) {
                sub_140acf650(&s30);
                throw;
            }
        } catch (...) {
            sub_140acf650(&s50);
            throw;
        }
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140acf650(&sb0);
    sub_140acf650(&s90);
    sub_140acf650(&s70);
    F(std::int32_t, e, 0x10) = code;
    F(void*, e, 0x18) = cat;
    F(char*, e, 0) = GB_G(char*, 0x140d08e70) + 0x10;  // std::system_error vtable
    sub_140acf650(&s30);
    sub_140acf650(&s50);
    sub_140af2760(e, GB_G(void*, 0x140d06a70), reinterpret_cast<void*>(&sub_140aa9b10));
}

// 0x140b83300: std::__throw_bad_variant_access(index).
[[noreturn]] void ThrowBadVariantAccess(u32 which) {
    void** e = static_cast<void**>(sub_140af2120(0x10));
    const char* what = GB_GP(const char* const, 0x140ca36a0)[static_cast<u64>(which)];
    e[0] = GB_GP(char, 0x140ca36d0);  // bad_variant_access vtable
    e[1] = const_cast<char*>(what);
    sub_140af2760(e, GB_GP(void, 0x140ca35f0), reinterpret_cast<void*>(&sub_14073d640));
}

// 0x140b83350: on scope exit (unless dismissed at +0x28) writes the saved
// u32 (+8) back to *self+0x84 and moves the std::list<0x18 node> at +0x10
// back into the list at *self; then clears the list at +0x10.
void RestoreList_83350(char* self) {
    if (F(u8, self, 0x28) == 0) {
        char* lst = F(char*, self, 0);
        u32 v = F(u32, self, 8);
        char* n = F(char*, lst, 0);
        F(u32, lst, 0x84) = v;
        while (n != lst) {
            char* c = n;
            n = F(char*, n, 0);
            sub_140af1ff0(c, 0x18);
        }
        F(char*, lst, 0) = lst;
        char* head = self + 0x10;
        F(u64, lst, 0x10) = 0;
        char* first = F(char*, self, 0x10);
        F(char*, lst, 8) = lst;
        if (head != first) {
            char* last = F(char*, self, 0x18);
            F(char*, lst, 0) = first;
            F(char*, lst, 8) = last;
            F(char*, last, 0) = lst;
            F(char*, F(char*, lst, 0), 8) = lst;
            F(u64, lst, 0x10) = F(u64, self, 0x20);
            F(char*, self, 0x18) = head;
            F(char*, self, 0x10) = head;
        }
    }
    char* head = self + 0x10;
    char* n = F(char*, self, 0x10);
    while (n != head) {
        char* c = n;
        n = F(char*, n, 0);
        sub_140af1ff0(c, 0x18);
    }
}

// 0x140b83400: destroys four std::function members (+0x70 down to +0x10).
void DtorFns4_83400(char* self) {
    DestroyFn(self + 0x70);
    DestroyFn(self + 0x50);
    DestroyFn(self + 0x30);
    DestroyFn(self + 0x10);
}

// 0x140b83480: destroys four std::function members (+0x60 down to +0).
void DtorFns4_83480(char* self) {
    DestroyFn(self + 0x60);
    DestroyFn(self + 0x40);
    DestroyFn(self + 0x20);
    DestroyFn(self);
}

namespace {
inline void Dtor0x128(char* r) {
    DisposeStr(r, 0x100);
    DisposeStr(r, 0xe0);
    DisposeStr(r, 0x88);
    DisposeStr(r, 0x68);
    DisposeStr(r, 0x48);
    DisposeStr(r, 0x28);
    DisposeStr(r, 0x8);
}
}  // namespace

// 0x140b834f0: atexit destructor of a global std::vector<0x128 rec>
// (reached through the pointer at 0x140d05030).
void DtorGlobalVec_834f0() {
    char* v = GB_G(char*, 0x140d05030);
    char* end = F(char*, v, 8);
    for (char* it = F(char*, v, 0); end != it; it += 0x128) Dtor0x128(it);
    FreeVec(v, 0);
}

// 0x140b83612: destructor of the 0x128-byte record (7 strings).
void Dtor_83612(char* self) { Dtor0x128(self); }

}  // namespace gt::testharness

GB_HOOK(0x140b81590, gt::testharness::Dtor_81590)
GB_HOOK(0x140b81690, gt::testharness::Dtor_81690)
GB_HOOK(0x140b81830, gt::testharness::InvokeGuarded_81830)
GB_HOOK(0x140b81890, gt::testharness::FlushPending_81890)
GB_HOOK(0x140b8191c, gt::testharness::Dtor_8191c)
GB_HOOK(0x140b81b90, gt::testharness::DeleteRecord_81b90)
GB_HOOK(0x140b81c70, gt::testharness::Close_81c70)
GB_HOOK(0x140b81cb0, gt::testharness::DtorKeyValue_81cb0)
GB_HOOK(0x140b81d30, gt::testharness::DtorVecVec_81d30)
GB_HOOK(0x140b81d90, gt::testharness::DtorFns6_81d90)
GB_HOOK(0x140b81e3a, gt::testharness::DtorQuad_81e3a)
GB_HOOK(0x140b81eb4, gt::testharness::LuaHostEntry_81eb4)
GB_HOOK(0x140b82040, gt::testharness::DtorDeque_82040)
GB_HOOK(0x140b822ea, gt::testharness::Dtor_822ea)
GB_HOOK(0x140b8235e, gt::testharness::DtorVec_8235e)
GB_HOOK(0x140b8313c, gt::testharness::Dtor_8313c)
GB_HOOK(0x140b8317f, gt::testharness::ThrowWindowsCacheError)
GB_HOOK(0x140b83300, gt::testharness::ThrowBadVariantAccess)
GB_HOOK(0x140b83350, gt::testharness::RestoreList_83350)
GB_HOOK(0x140b83400, gt::testharness::DtorFns4_83400)
GB_HOOK(0x140b83480, gt::testharness::DtorFns4_83480)
GB_HOOK(0x140b834f0, gt::testharness::DtorGlobalVec_834f0)
GB_HOOK(0x140b83612, gt::testharness::Dtor_83612)
