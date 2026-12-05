// Batch gt-0304 (batch index 303): gt-app functions 0x140464a80..0x14047070d
// (native live-steam self test / HUD rect log / test fixture helpers).
//
// Translated from text/chunks/140464a80.asm (asm_line 3908..7204) and
// out/cache/text.dis; Hex-Rays used as a hint only.
//
//   0x140469800  code/sub -> packed (uint3 kind, int32 count) lookup
//   0x1404698e0  2-D accessor into a vector of 248-byte cells (range checked)
//   0x140469940  join the uint32 keys of an rb-tree with "/" (std::to_string)
//   0x140469d50  static destructor (vectors of trees, via .refptr 0x140d04b40)
//   0x140469e70  static destructor (vector of 0x118-byte records at 0x140def9c8)
//   0x140469f20  static destructor (vector storage at 0x140def988)
//   0x140469f50  static destructor (std::string at 0x140def8c0)
//   0x140469f80  static destructor (std::string at 0x140def8e0)
//   0x140469fb0  "Native live steam FAIL phase%u stage%u: %s | events..." + fflush(stdout)
//   0x14046a080  float bit pattern -> std::string "0x%08x"
//   0x14046a250  uint32[2] -> std::string "0x%08x,0x%08x" (p[0], p[1])
//   0x14046a7e0  static destructor of the std::ostringstream at 0x140defa00
//   0x14046a890  static destructor of a std::weak_ptr at 0x140def960 (lock + call)
//   0x14046a990  boost::function functor manager for a pointer-sized functor
//   0x14046aa10  boost::function invoker -> 0x1402d6f70(obj + 0xc038)
//   0x14046aa20  GT_HUD_RECT_LOG: append text to the in/out rect log buffers
//   0x14046d020  callback hub: events 1 / 3 (begin) / 4 (end) with source mask
//   0x14046d170  std::vector<std::string>::emplace_back(const char*)
//   0x14046d510  list of unbound "connect_.*"/"worlds_.*" callbacks (277 checks)
//
// Skipped (see manifest): 0x140464a80, 0x1404683d0, 0x14046abb0.
#include <cstddef>
#include <cstdint>

// The inline std::string code (append/replace length checks) calls
// std::__throw_length_error; bind it to the original instance.
namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <cstdio>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_303_types.hpp"

extern "C" {
// runtime (original instances)
void sub_140af1ff0(void* p, std::uint64_t n);                                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t n);                                          // operator new(size_t)
[[noreturn]] void sub_140b99a30(const char* what);                             // __throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                         // __throw_out_of_range_fmt
char* sub_140ad2550(gt::b303::RawStr303* s, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");                                // strlen (CRT thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");                // memcpy (CRT thunk)
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);           // snprintf
char* sub_1409e1638(const char* name) __asm__("getenv");                                     // getenv (CRT thunk)
int sub_1409e1348(void* stream) __asm__("fflush");                                           // fflush (CRT thunk)
int sub_140af2500(std::uint64_t* guard);                                       // __cxa_guard_acquire
void sub_140af2630(std::uint64_t* guard);                                      // __cxa_guard_release
bool sub_140a847f0(const void* a, const void* b);                              // std::type_info::operator==
void* sub_140aec260(void* node);                                               // std::_Rb_tree_increment
void sub_140ace280(void* loc);                                                 // std::locale::~locale
void sub_140ae7a60(void* base);                                                // std::ios_base::~ios_base
void sub_140075c40(gt::b303::RawStr303* s, const char* text, void* alloc);     // std::string(const char*, alloc)
void sub_1400776c0(gt::b303::StrVec303* v);                                    // std::vector<std::string>::~vector

// game code
void sub_1405c0d60(const char* fmt, ...);                                      // log printf
void sub_14009d720(void* node);                                                // rb-tree _M_erase (subtree)
void sub_1400b61f0(void* node);                                                // rb-tree _M_erase (subtree)
void sub_140006cb0(void* obj);
void sub_140001a90(gt::b303::SpCounted303* cb);                                // _Sp_counted_base::_M_release
void sub_1402d6f70(void* obj);
void sub_14046d170(gt::b303::StrVec303* v, const char* text);                  // emplace_back (this file)
}


namespace gt::testharness {

using gt::b303::CallbackHub303;
using gt::b303::FnSlot303;
using gt::b303::FunctionBuffer303;
using gt::b303::RawStr303;
using gt::b303::SpCounted303;
using gt::b303::StrVec303;

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// snprintf(buf, 16, "0x%08x", v) turned into a std::string (inline ctor).
inline std::string Hex08(std::uint32_t v) {
    char buf[16];
    sub_1409d5840(buf, 16, GB_GP(const char, 0x140c5b00c), v);  // "0x%08x"
    return std::string(buf);
}

// Invoke a std::function<void()> slot when it is non-empty.
inline void CallSlot(FnSlot303* f) {
    if (f->manager != nullptr) reinterpret_cast<void (*)(void*)>(f->invoker)(f->storage);
}

// _Sp_counted_base::_M_destroy dispatch as inlined by the original:
// the default _M_destroy (0x1400014a0) is replaced by the deleting destructor.
inline void SpDestroy(SpCounted303* cb) {
    const std::uintptr_t* vt = *reinterpret_cast<const std::uintptr_t* const*>(cb);
    auto destroy = reinterpret_cast<void (*)(SpCounted303*)>(vt[3]);
    if (GB_RUNTIME_TO_VA(destroy) == 0x1400014a0ull)
        reinterpret_cast<void (*)(SpCounted303*)>(vt[1])(cb);
    else
        destroy(cb);
}

}  // namespace

// 0x140469800: (code, sub) -> { kind & 7 (low byte), count (high dword) }.
std::uint64_t PackedKindForCode(std::int32_t code, std::uint8_t sub) {
    std::uint32_t kind;
    std::uint64_t count;
    if (code == 0x106) {
        kind = 4;
        count = 4;
    } else if (code == 0x200) {
        switch (sub) {
        case 1: kind = 4; count = 2; break;
        case 2: kind = 3; count = 2; break;
        case 7: kind = 3; count = 1; break;
        case 9: kind = 4; count = 1; break;
        case 12: kind = 2; count = 1; break;
        case 13: kind = 1; count = 1; break;
        default: kind = 0; count = 1; break;
        }
    } else if (code == 0x104) {
        kind = 3;
        count = 4;
    } else {
        kind = 0;
        count = 1;
    }
    return (count << 32) | (kind & 7u);
}

// 0x1404698e0: &cells[x + y * width] with vector::_M_range_check.
void* CellAt(void* self, std::int32_t x, std::int32_t y) {
    std::uint64_t idx = static_cast<std::uint64_t>(F<std::uint32_t>(self, 0x38)) *
                            static_cast<std::uint64_t>(static_cast<std::int64_t>(y)) +
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(x));
    std::uint8_t* b = F<std::uint8_t*>(self, 0x68);
    std::uint8_t* e = F<std::uint8_t*>(self, 0x70);
    std::uint64_t size = static_cast<std::uint64_t>((e - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= size)
        sub_140b99ad0(GB_GP(const char, 0x140c5aef8), idx, size);  // "vector::_M_range_check: ..."
    return b + idx * 0xf8;
}

// 0x140469940: keys of a std::set<uint32_t>-like tree joined with "/".
std::string JoinTreeKeys(const void* tree) {
    std::string out;
    void* const header = const_cast<std::uint8_t*>(static_cast<const std::uint8_t*>(tree)) + 8;
    void* node = F<void*>(tree, 0x18);
    while (node != header) {
        std::uint32_t v = F<std::uint32_t>(node, 0x20);
        std::string num = std::to_string(v);
        const char* sep = GB_GP(const char, 0x140c5af44);  // ""
        std::uint64_t n = 0;
        if (out.size() != 0) {
            n = 1;
            sep = GB_GP(const char, 0x140c5af42);  // "/"
        }
        std::string part = std::move(num.replace(0, 0, sep, n));
        out.append(part);
        node = sub_140aec260(node);
    }
    return out;
}

// 0x140469d50: static destructor (object reached through .refptr 0x140d04b40).
void DestroyTreeTables() {
    std::uint8_t* o = GB_G(std::uint8_t*, 0x140d04b40);
    std::uint8_t* end = F<std::uint8_t*>(o, 0x50);
    std::uint8_t* e = F<std::uint8_t*>(o, 0x48);
    if (end != e) {
        do {
            for (std::uint8_t* n = F<std::uint8_t*>(e, 0x38); n != nullptr;) {
                sub_14009d720(F<void*>(n, 0x18));
                std::uint8_t* nx = F<std::uint8_t*>(n, 0x10);
                sub_140af1ff0(n, 0x28);
                n = nx;
            }
            std::uint8_t* ie = F<std::uint8_t*>(e, 0x10);
            std::uint8_t* ib = F<std::uint8_t*>(e, 0x8);
            if (ie != ib) {
                do {
                    for (std::uint8_t* n = F<std::uint8_t*>(ib, 0x18); n != nullptr;) {
                        sub_14009d720(F<void*>(n, 0x18));
                        std::uint8_t* nx = F<std::uint8_t*>(n, 0x10);
                        sub_140af1ff0(n, 0x28);
                        n = nx;
                    }
                    ib += 0x38;
                } while (ie != ib);
                ib = F<std::uint8_t*>(e, 0x8);
            }
            if (ib != nullptr)
                sub_140af1ff0(ib, static_cast<std::uint64_t>(F<std::uint8_t*>(e, 0x18) - ib));
            e += 0x60;
        } while (end != e);
    }
    std::uint8_t* vb = F<std::uint8_t*>(o, 0x48);
    if (vb != nullptr)
        sub_140af1ff0(vb, static_cast<std::uint64_t>(F<std::uint8_t*>(o, 0x58) - vb));
    std::uint8_t* wb = F<std::uint8_t*>(o, 0x30);
    if (wb != nullptr)
        sub_140af1ff0(wb, static_cast<std::uint64_t>(F<std::uint8_t*>(o, 0x40) - wb));
}

// 0x140469e70: static destructor of the vector<0x118-byte record> at 0x140def9c8.
void DestroyRecordTable() {
    std::uint8_t* end = GB_G(std::uint8_t*, 0x140def9d0);
    std::uint8_t* r = GB_G(std::uint8_t*, 0x140def9c8);
    if (end != r) {
        do {
            for (std::uint8_t* n = F<std::uint8_t*>(r, 0xf8); n != nullptr;) {
                std::uint8_t* cur = n;
                sub_1400b61f0(F<void*>(n, 0x18));
                char* sp = F<char*>(cur, 0x28);
                n = F<std::uint8_t*>(n, 0x10);
                if (sp != reinterpret_cast<char*>(cur + 0x38))
                    sub_140af1ff0(sp, F<std::uint64_t>(cur, 0x38) + 1);
                sub_140af1ff0(cur, 0x48);
            }
            r += 0x118;
        } while (end != r);
        r = GB_G(std::uint8_t*, 0x140def9c8);
    }
    if (r != nullptr)
        sub_140af1ff0(r, static_cast<std::uint64_t>(GB_G(std::uint8_t*, 0x140def9d8) - r));
}

// 0x140469f20: static destructor (vector storage at 0x140def988).
void DestroyVector_def988() {
    std::uint8_t* b = GB_G(std::uint8_t*, 0x140def988);
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(GB_G(std::uint8_t*, 0x140def998) - b));
}

// 0x140469f50: static destructor of the std::string at 0x140def8c0.
void DestroyString_def8c0() {
    char* p = GB_G(char*, 0x140def8c0);
    if (p != GB_GP(char, 0x140def8d0)) sub_140af1ff0(p, GB_G(std::uint64_t, 0x140def8d0) + 1);
}

// 0x140469f80: static destructor of the std::string at 0x140def8e0.
void DestroyString_def8e0() {
    char* p = GB_G(char*, 0x140def8e0);
    if (p != GB_GP(char, 0x140def8f0)) sub_140af1ff0(p, GB_G(std::uint64_t, 0x140def8f0) + 1);
}

// 0x140469fb0: native live steam failure report, then fflush(stdout).
int ReportLiveSteamFail(const void* t, const char* what) {
    sub_1405c0d60(GB_GP(const char, 0x140c5af60),  // "Native live steam FAIL phase%u stage%u: %s | events[0]=%u ..."
                  GB_G(std::uint32_t, 0x140b9b848), GB_G(std::uint32_t, 0x140b9b84c), what,
                  F<std::uint32_t>(t, 0x10624), F<std::uint32_t>(t, 0x10628),
                  F<std::uint32_t>(t, 0x1062c), F<std::uint32_t>(t, 0x10630),
                  F<std::uint32_t>(t, 0x10634), F<std::uint32_t>(t, 0x10638),
                  F<std::uint32_t>(t, 0x10664), F<std::uint32_t>(t, 0x10680),
                  F<std::uint32_t>(t, 0x10684), F<std::uint32_t>(t, 0x106b0),
                  F<std::uint32_t>(t, 0x10710), F<std::uint32_t>(t, 0x106ac),
                  F<std::uint32_t>(t, 0x106a8),
                  static_cast<std::uint32_t>(F<std::uint8_t>(t, 0x10620)));
    return sub_1409e1348(__acrt_iob_func(1));
}

// 0x14046a080: bit pattern of a float as "0x%08x".
std::string FloatBitsHex(float v) {
    std::uint32_t bits;
    __builtin_memcpy(&bits, &v, 4);
    return Hex08(bits);
}

// 0x14046a250: "0x%08x,0x%08x" of p[0], p[1] (p[1] is formatted first).
std::string PairHex(const std::uint32_t* p) {
    std::string hi = Hex08(p[1]);
    std::string lo = Hex08(p[0]);
    return (std::move(lo) + ",") + std::move(hi);
}

// 0x14046a7e0: static destructor of the std::ostringstream at 0x140defa00.
void DestroyOstringstream_defa00() {
    std::uintptr_t vt = GB_G(std::uintptr_t, 0x140d08cf0);
    char* sp = GB_G(char*, 0x140defa50);
    GB_G(std::uintptr_t, 0x140defa70) = vt + 0x40;
    GB_G(std::uintptr_t, 0x140defa00) = vt + 0x18;
    if (sp != GB_GP(char, 0x140defa60)) sub_140af1ff0(sp, GB_G(std::uint64_t, 0x140defa60) + 1);
    GB_G(std::uintptr_t, 0x140defa08) = GB_G(std::uintptr_t, 0x140d08f30) + 0x10;
    sub_140ace280(GB_GP(char, 0x140defa40));
    const std::uintptr_t* vtt = GB_G(const std::uintptr_t*, 0x140d07dd0);
    std::uintptr_t v0 = vtt[1];
    std::uintptr_t v1 = vtt[2];
    GB_G(std::uintptr_t, 0x140defa00) = v0;
    std::int64_t vbase = *reinterpret_cast<const std::int64_t*>(v0 - 0x18);
    *reinterpret_cast<std::uintptr_t*>(GB_GP(char, 0x140defa00) + vbase) = v1;
    GB_G(std::uintptr_t, 0x140defa70) = GB_G(std::uintptr_t, 0x140d092a0) + 0x10;
    sub_140ae7a60(GB_GP(char, 0x140defa70));
}

// 0x14046a890: static destructor of the std::weak_ptr {0x140def960, 0x140def968}:
// lock(); if the object exists call 0x140006cb0 on it; release; ~weak_ptr.
void DestroyWeakSingleton() noexcept {
    SpCounted303* cb = GB_G(SpCounted303*, 0x140def968);
    if (cb == nullptr) return;
    std::int32_t cnt = __atomic_load_n(&cb->use_count, __ATOMIC_RELAXED);
    bool locked = false;
    while (cnt != 0) {
        if (__atomic_compare_exchange_n(&cb->use_count, &cnt, cnt + 1, false, __ATOMIC_ACQ_REL,
                                        __ATOMIC_RELAXED)) {
            locked = true;
            break;
        }
    }
    if (locked) {
        void* obj = GB_G(void*, 0x140def960);
        if (obj == nullptr) {
            sub_140001a90(cb);
        } else {
            struct Guard {
                SpCounted303* cb;
                bool armed;
                ~Guard() {
                    if (armed) sub_140001a90(cb);
                }
            } g{cb, true};
            sub_140006cb0(obj);
            g.armed = false;
            if (__atomic_sub_fetch(&cb->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
                GB_VCALL(void(SpCounted303*), cb, 0x10)(cb);  // _M_dispose
                if (__atomic_sub_fetch(&cb->weak_count, 1, __ATOMIC_ACQ_REL) == 0) SpDestroy(cb);
            }
        }
    }
    SpCounted303* w = GB_G(SpCounted303*, 0x140def968);
    if (w != nullptr && __atomic_sub_fetch(&w->weak_count, 1, __ATOMIC_ACQ_REL) == 0) SpDestroy(w);
}

// 0x14046a990: boost::function functor_manager for a pointer-sized, trivially
// copyable functor (clone/move = copy, destroy = no-op, check/get type).
void FunctorManager(const FunctionBuffer303* in, FunctionBuffer303* out, std::uint32_t op) {
    if (op != 4) {
        if (op <= 1) {
            out->ptr = in->ptr;
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(out->ptr, GB_GP(const void, 0x140c5fa08));
            out->ptr = same ? static_cast<const void*>(in) : nullptr;
            return;
        }
    }
    out->ptr = GB_GP(const void, 0x140c5fa08);  // &typeid(functor)
    out->cv_flags = 0;
}

// 0x14046aa10: boost::function invoker: calls 0x1402d6f70(captured + 0xc038).
void FunctorInvoke(void* const* buf) {
    sub_1402d6f70(static_cast<std::uint8_t*>(*buf) + 0xc038);
}

// 0x14046aa20: GT_HUD_RECT_LOG - append text to the "in:" or the other log line.
void HudRectLogAppend(void* /*unused*/, const char* text) {
    std::uint64_t* guard = GB_GP(std::uint64_t, 0x140def930);
    if (*reinterpret_cast<volatile std::uint8_t*>(guard) == 0 && sub_140af2500(guard) != 0) {
        GB_G(bool, 0x140def928) = sub_1409e1638("GT_HUD_RECT_LOG") != nullptr;
        sub_140af2630(guard);
    }
    if (!GB_G(bool, 0x140def928)) return;
    std::string* s;
    if (text[0] == 'i' && text[1] == 'n' && text[2] == ':')
        s = GB_GP(std::string, 0x140def8e0);
    else
        s = GB_GP(std::string, 0x140def8c0);
    std::uint64_t n = s->size();
    if (n > 0x1ff) return;
    if (n != 0) s->push_back(' ');
    s->append(text);
}

// 0x14046d020: callback hub event: low dword = event, high dword = source bit(s).
void CallbackHubEvent(CallbackHub303* h, std::uint64_t ev) {
    std::uint32_t bits = static_cast<std::uint32_t>(ev >> 32);
    std::uint32_t type = static_cast<std::uint32_t>(ev);
    if (type == 3) {
        std::uint32_t m = h->mask_e8;
        if (m != 0) {
            h->mask_e8 = m | bits;
            return;
        }
        h->mask_e8 = bits;
        bool flag = false;
        if (h->query_flag.manager != nullptr)
            flag = reinterpret_cast<bool (*)(void*)>(h->query_flag.invoker)(h->query_flag.storage);
        h->flag_ed = flag;
        h->active_ec = 1;
        CallSlot(&h->on_begin);
    } else if (type == 4) {
        std::uint32_t m = h->mask_e8;
        if ((bits & m) == 0) return;
        m = ~bits & m;
        h->mask_e8 = m;
        if (m != 0) return;
        h->active_ec = 0;
        if (h->flag_ed != 0) {
            h->flag_ed = 0;
            CallSlot(&h->on_end_flag);
        } else {
            CallSlot(&h->on_end);
        }
    } else if (type == 1) {
        CallSlot(&h->on_type1_a);
        CallSlot(&h->on_type1_b);
        CallSlot(&h->on_type1_c);
    }
}

// 0x14046d170: std::vector<std::string>::emplace_back(const char*).
void StrVecEmplaceBack(StrVec303* v, const char* text) {
    RawStr303* e = v->end;
    if (e != v->cap) {
        char* p = e->buf;
        e->p = p;
        std::uint64_t n = sub_1409e1260(text);
        std::uint64_t len = n;
        if (n > 0xf) {
            p = sub_140ad2550(e, &len, 0);
            e->p = p;
            e->cap = len;
            sub_1409e1470(p, text, n);
            n = len;
            p = e->p;
        } else if (n == 1) {
            e->buf[0] = text[0];
        } else if (n != 0) {
            sub_1409e1470(p, text, n);
            n = len;
            p = e->p;
        }
        p[n] = 0;
        e->len = n;
        v->end = v->end + 1;
        return;
    }
    RawStr303* old = v->begin;
    std::int64_t bytes = reinterpret_cast<std::uint8_t*>(e) - reinterpret_cast<std::uint8_t*>(old);
    std::uint64_t count = static_cast<std::uint64_t>(bytes >> 5);
    if (count == 0x3ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c5bc9c));  // "vector::_M_realloc_append"
    std::uint64_t grow = count != 0 ? count : 1;
    std::uint64_t ncap = count + grow;
    if (ncap > 0x3ffffffffffffffull) ncap = 0x3ffffffffffffffull;
    std::uint64_t nbytes = ncap << 5;
    RawStr303* nb = static_cast<RawStr303*>(sub_140af2030(nbytes));
    {
        struct Guard {
            RawStr303* p;
            std::uint64_t n;
            bool armed;
            ~Guard() {
                if (armed) sub_140af1ff0(p, n);
            }
        } g{nb, nbytes, true};
        std::uint8_t alloc_tmp[8];
        sub_140075c40(reinterpret_cast<RawStr303*>(reinterpret_cast<std::uint8_t*>(nb) + bytes), text,
                      alloc_tmp);
        g.armed = false;
    }
    RawStr303* d = nb;
    for (RawStr303* s = old; s != e; ++s, ++d) {
        d->p = d->buf;
        if (s->p != s->buf) {
            d->p = s->p;
            d->cap = s->cap;
        } else {
            std::uint32_t k = static_cast<std::uint32_t>(s->len + 1);
            __builtin_memcpy(d->buf, s->buf, k);
        }
        d->len = s->len;
    }
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(v->cap) -
                                                      reinterpret_cast<std::uint8_t*>(old)));
    v->begin = nb;
    v->end = d + 1;
    v->cap = reinterpret_cast<RawStr303*>(reinterpret_cast<std::uint8_t*>(nb) + nbytes);
}

namespace {

struct UnboundCheck {
    std::uint32_t offset;   // 8-byte slot (std::function manager) in the checked object
    std::uint64_t name_va;  // original string literal
};

// Extracted mechanically from 0x14046d510 (cmpq $0,off(%rbx); je -> push name).
constexpr UnboundCheck kUnboundChecks[] = {
    {0xe068u, 0x140c5bcb6ull},  // connect_.RenderBuxExists
    {0xe088u, 0x140c5bccfull},  // connect_.SetTrashLabel
    {0xe048u, 0x140c5bce6ull},  // connect_.TrashLabelExists
    {0xe2d0u, 0x140c5bd00ull},  // connect_.avatarRemoving
    {0xe2b0u, 0x140c5bd18ull},  // connect_.avatarSettingsReceived
    {0xe2f0u, 0x140c5bd38ull},  // connect_.avatarSpawned
    {0xe370u, 0x140c5bd4full},  // connect_.battleEntryReceived
    {0xe1e0u, 0x140c5bd6cull},  // connect_.betaSwitchRequested
    {0xe350u, 0x140c5bd89ull},  // connect_.characterReceived
    {0xe240u, 0x140c5bda4ull},  // connect_.chatEmotions
    {0xe430u, 0x140c5bdbaull},  // connect_.clothingReceived
    {0xe200u, 0x140c5bdd4ull},  // connect_.dialogIsOpened
    {0xdd80u, 0x140c5bdecull},  // connect_.fishTankReset
    {0xe3f0u, 0x140c5be03ull},  // connect_.freezeReceived
    {0xe118u, 0x140c5be1bull},  // connect_.iapConfirmed
    {0xde50u, 0x140c5be31ull},  // connect_.itemAvatarRenderer
    {0xe158u, 0x140c5be4dull},  // connect_.killStoreMenu
    {0xe3d0u, 0x140c5be64ull},  // connect_.killedReceived
    {0xde70u, 0x140c5be80ull},  // connect_.loadItemAvatarResources
    {0xe1a0u, 0x140c5bea1ull},  // connect_.localPingAvatar
    {0xdc40u, 0x140c5bebaull},  // connect_.logObserved
    {0xe330u, 0x140c5becfull},  // connect_.movementReceived
    {0xe310u, 0x140c5bee9ull},  // connect_.npcReceived
    {0x100c8u, 0x140c5bf00ull},  // connect_.petBattleOwners_.construct_.constructPlayer
    {0x10108u, 0x140c5bf38ull},  // connect_.petBattleOwners_.construct_.constructRenderer
    {0x100e8u, 0x140c5bf70ull},  // connect_.petBattleOwners_.construct_.destroyPlayer
    {0xfb88u, 0x140c5bfa8ull},  // connect_.petBattleOwners_.damage_.cosine
    {0xfb28u, 0x140c5bfd8ull},  // connect_.petBattleOwners_.damage_.getActiveTimingSystem
    {0xfae8u, 0x140c5c010ull},  // connect_.petBattleOwners_.damage_.getGameLogic
    {0xfb68u, 0x140c5c040ull},  // connect_.petBattleOwners_.damage_.getPet
    {0xfb48u, 0x140c5c070ull},  // connect_.petBattleOwners_.damage_.getTick
    {0xfa88u, 0x140c5c0a0ull},  // connect_.petBattleOwners_.damage_.getWorldRenderer
    {0xfac8u, 0x140c5c0d8ull},  // connect_.petBattleOwners_.damage_.launchPetParticle
    {0xfaa8u, 0x140c5c110ull},  // connect_.petBattleOwners_.damage_.particleSystemAdd
    {0xfb08u, 0x140c5c148ull},  // connect_.petBattleOwners_.damage_.playPositioned
    {0xfba8u, 0x140c5c180ull},  // connect_.petBattleOwners_.damage_.sine
    {0x10580u, 0x140c5c1a8ull},  // connect_.petBattleOwners_.emitterContext_.getWorldRenderer
    {0x105a0u, 0x140c5c1e8ull},  // connect_.petBattleOwners_.emitterContext_.randomFloat
    {0xfdf0u, 0x140c5c220ull},  // connect_.petBattleOwners_.fx_.getGameLogic
    {0xfe10u, 0x140c5c250ull},  // connect_.petBattleOwners_.fx_.getLocalPlayer
    {0xfd70u, 0x140c5c280ull},  // connect_.petBattleOwners_.fx_.getWorldRenderer
    {0xfd90u, 0x140c5c2b0ull},  // connect_.petBattleOwners_.fx_.particleSystemAdd
    {0xfe50u, 0x140c5c2e0ull},  // connect_.petBattleOwners_.fx_.playPositioned
    {0xfdb0u, 0x140c5c310ull},  // connect_.petBattleOwners_.fx_.randomRangeFloat
    {0xfe30u, 0x140c5c340ull},  // connect_.petBattleOwners_.fx_.readActorWord
    {0xfdd0u, 0x140c5c370ull},  // connect_.petBattleOwners_.fx_.tileCenterInWorldCoordinates
    {0xf928u, 0x140c5c3b0ull},  // connect_.petBattleOwners_.heal_.getWorldRenderer
    {0xf948u, 0x140c5c3e8ull},  // connect_.petBattleOwners_.heal_.particleSystemAdd
    {0xf2d8u, 0x140c5c420ull},  // connect_.petBattleOwners_.host.activeTimingSystem
    {0xf1b8u, 0x140c5c458ull},  // connect_.petBattleOwners_.host.actorOwner
    {0xf458u, 0x140c5c488ull},  // connect_.petBattleOwners_.host.backgroundWord
    {0xf1f8u, 0x140c5c4b8ull},  // connect_.petBattleOwners_.host.clothingModified
    {0xf418u, 0x140c5c4e8ull},  // connect_.petBattleOwners_.host.enableTouchControls
    {0xf3b8u, 0x140c5c520ull},  // connect_.petBattleOwners_.host.forceBackground
    {0xf438u, 0x140c5c550ull},  // connect_.petBattleOwners_.host.forcedMusicByte
    {0xf318u, 0x140c5c580ull},  // connect_.petBattleOwners_.host.frameDeltaMs
    {0xf198u, 0x140c5c5b0ull},  // connect_.petBattleOwners_.host.items
    {0xf278u, 0x140c5c5d8ull},  // connect_.petBattleOwners_.host.overlay
    {0xf238u, 0x140c5c600ull},  // connect_.petBattleOwners_.host.particles
    {0xf258u, 0x140c5c630ull},  // connect_.petBattleOwners_.host.particlesV2
    {0xf298u, 0x140c5c660ull},  // connect_.petBattleOwners_.host.playPositioned
    {0xf338u, 0x140c5c690ull},  // connect_.petBattleOwners_.host.positionedAudio
    {0xf358u, 0x140c5c6c0ull},  // connect_.petBattleOwners_.host.random.integer
    {0xf398u, 0x140c5c6f0ull},  // connect_.petBattleOwners_.host.random.raw
    {0xf378u, 0x140c5c720ull},  // connect_.petBattleOwners_.host.random.real
    {0xf2b8u, 0x140c5c750ull},  // connect_.petBattleOwners_.host.sendGame
    {0xf1d8u, 0x140c5c778ull},  // connect_.petBattleOwners_.host.setAvatarItem
    {0xf3d8u, 0x140c5c7a8ull},  // connect_.petBattleOwners_.host.setupSpecific
    {0xf3f8u, 0x140c5c7d8ull},  // connect_.petBattleOwners_.host.stopMusic
    {0xf2f8u, 0x140c5c808ull},  // connect_.petBattleOwners_.host.tick
    {0xf218u, 0x140c5c830ull},  // connect_.petBattleOwners_.host.updateRendererFromNetAvatar
    {0xf178u, 0x140c5c870ull},  // connect_.petBattleOwners_.host.world
    {0xff08u, 0x140c5c898ull},  // connect_.petBattleOwners_.init_.assignEmptyString
    {0xffc8u, 0x140c5c8d0ull},  // connect_.petBattleOwners_.init_.avatarRenderDataInit
    {0xffe8u, 0x140c5c908ull},  // connect_.petBattleOwners_.init_.avatarRenderDataInitFromNetAvatar
    {0x10048u, 0x140c5c950ull},  // connect_.petBattleOwners_.init_.getBattlePetDefList
    {0x10088u, 0x140c5c988ull},  // connect_.petBattleOwners_.init_.getMessageManager
    {0xff28u, 0x140c5c9c0ull},  // connect_.petBattleOwners_.init_.getObjectByNetID
    {0x10028u, 0x140c5c9f8ull},  // connect_.petBattleOwners_.init_.getPet
    {0xff48u, 0x140c5ca20ull},  // connect_.petBattleOwners_.init_.getTileMap
    {0xfee8u, 0x140c5ca50ull},  // connect_.petBattleOwners_.init_.memorySerializeString
    {0x10068u, 0x140c5ca88ull},  // connect_.petBattleOwners_.init_.playPositioned
    {0xfe88u, 0x140c5cab8ull},  // connect_.petBattleOwners_.init_.random.integer
    {0xfec8u, 0x140c5cae8ull},  // connect_.petBattleOwners_.init_.random.raw
    {0xfea8u, 0x140c5cb18ull},  // connect_.petBattleOwners_.init_.random.real
    {0xffa8u, 0x140c5cb48ull},  // connect_.petBattleOwners_.init_.readActorWord
    {0x100a8u, 0x140c5cb78ull},  // connect_.petBattleOwners_.init_.sendGame
    {0x10008u, 0x140c5cba8ull},  // connect_.petBattleOwners_.init_.setParentFacing
    {0xff68u, 0x140c5cbd8ull},  // connect_.petBattleOwners_.init_.tileMapWord
    {0xff88u, 0x140c5cc08ull},  // connect_.petBattleOwners_.init_.tilePosInWorldCoordinates
    {0xf8a8u, 0x140c5cc48ull},  // connect_.petBattleOwners_.petSetup_.getParticles
    {0xf8c8u, 0x140c5cc80ull},  // connect_.petBattleOwners_.petSetup_.random.integer
    {0xf908u, 0x140c5ccb8ull},  // connect_.petBattleOwners_.petSetup_.random.raw
    {0xf8e8u, 0x140c5cce8ull},  // connect_.petBattleOwners_.petSetup_.random.real
    {0xf888u, 0x140c5cd18ull},  // connect_.petBattleOwners_.petSetup_.resources.constructed
    {0xf868u, 0x140c5cd58ull},  // connect_.petBattleOwners_.petSetup_.resources.generic.getItems
    {0xf848u, 0x140c5cd98ull},  // connect_.petBattleOwners_.petSetup_.resources.generic.getSheet
    {0xf7e8u, 0x140c5cdd8ull},  // connect_.petBattleOwners_.petSetup_.resources.getApp
    {0xf7a8u, 0x140c5ce10ull},  // connect_.petBattleOwners_.petSetup_.resources.getItems
    {0xf7c8u, 0x140c5ce48ull},  // connect_.petBattleOwners_.petSetup_.resources.getResources
    {0xf808u, 0x140c5ce88ull},  // connect_.petBattleOwners_.petSetup_.resources.setupSurface
    {0xf828u, 0x140c5cec8ull},  // connect_.petBattleOwners_.petSetup_.resources.smoothing
    {0x10428u, 0x140c5cf00ull},  // connect_.petBattleOwners_.petUpdate_.audio.getApp
    {0x10448u, 0x140c5cf38ull},  // connect_.petBattleOwners_.petUpdate_.audio.getAudio
    {0x10408u, 0x140c5cf70ull},  // connect_.petBattleOwners_.petUpdate_.audio.getGameLogic
    {0x10468u, 0x140c5cfa8ull},  // connect_.petBattleOwners_.petUpdate_.audio.observeLength
    {0x103b8u, 0x140c5cfe8ull},  // connect_.petBattleOwners_.petUpdate_.getParticles
    {0x10378u, 0x140c5d020ull},  // connect_.petBattleOwners_.petUpdate_.math.cosine
    {0x10398u, 0x140c5d058ull},  // connect_.petBattleOwners_.petUpdate_.math.sine
    {0x104a8u, 0x140c5d088ull},  // connect_.petBattleOwners_.petUpdate_.netByte
    {0x10488u, 0x140c5d0b8ull},  // connect_.petBattleOwners_.petUpdate_.netWord
    {0x103e8u, 0x140c5d0e8ull},  // connect_.petBattleOwners_.petUpdate_.particleSound
    {0x10318u, 0x140c5d120ull},  // connect_.petBattleOwners_.petUpdate_.random.integer
    {0x10358u, 0x140c5d158ull},  // connect_.petBattleOwners_.petUpdate_.random.raw
    {0x10338u, 0x140c5d188ull},  // connect_.petBattleOwners_.petUpdate_.random.real
    {0xf748u, 0x140c5d1c0ull},  // connect_.petBattleOwners_.position_.getPet
    {0xf768u, 0x140c5d1f0ull},  // connect_.petBattleOwners_.position_.observeDancing
    {0xf788u, 0x140c5d228ull},  // connect_.petBattleOwners_.position_.observeRandom
    {0xf6e8u, 0x140c5d260ull},  // connect_.petBattleOwners_.position_.random.integer
    {0xf728u, 0x140c5d298ull},  // connect_.petBattleOwners_.position_.random.raw
    {0xf708u, 0x140c5d2c8ull},  // connect_.petBattleOwners_.position_.random.real
    {0xfc10u, 0x140c5d2f8ull},  // connect_.petBattleOwners_.power_.battleString
    {0xfcb0u, 0x140c5d328ull},  // connect_.petBattleOwners_.power_.cosine
    {0xfc30u, 0x140c5d350ull},  // connect_.petBattleOwners_.power_.getActiveTimingSystem
    {0xfbf0u, 0x140c5d388ull},  // connect_.petBattleOwners_.power_.getBattlePetDefList
    {0xfc70u, 0x140c5d3c0ull},  // connect_.petBattleOwners_.power_.getPet
    {0xfc50u, 0x140c5d3e8ull},  // connect_.petBattleOwners_.power_.getTick
    {0xfcf0u, 0x140c5d418ull},  // connect_.petBattleOwners_.power_.getWorldRenderer
    {0xfd30u, 0x140c5d450ull},  // connect_.petBattleOwners_.power_.launchPetParticle
    {0xfbd0u, 0x140c5d488ull},  // connect_.petBattleOwners_.power_.observeProperPetPos
    {0xfd10u, 0x140c5d4c0ull},  // connect_.petBattleOwners_.power_.particleSystemAdd
    {0xfc90u, 0x140c5d4f8ull},  // connect_.petBattleOwners_.power_.randomRangeFloat
    {0xfd50u, 0x140c5d530ull},  // connect_.petBattleOwners_.power_.setActionExtended
    {0xfcd0u, 0x140c5d568ull},  // connect_.petBattleOwners_.power_.sine
    {0xf548u, 0x140c5d590ull},  // connect_.petBattleOwners_.session_.actorWord
    {0xf568u, 0x140c5d5c0ull},  // connect_.petBattleOwners_.session_.backgroundWord
    {0xf688u, 0x140c5d5f8ull},  // connect_.petBattleOwners_.session_.enableTouchControls
    {0xf628u, 0x140c5d630ull},  // connect_.petBattleOwners_.session_.forceBackground
    {0xf588u, 0x140c5d668ull},  // connect_.petBattleOwners_.session_.gameByte
    {0xf508u, 0x140c5d698ull},  // connect_.petBattleOwners_.session_.getAudioManager
    {0xf4c8u, 0x140c5d6d0ull},  // connect_.petBattleOwners_.session_.getGameLogic
    {0xf528u, 0x140c5d700ull},  // connect_.petBattleOwners_.session_.getLocalPlayer
    {0xf4e8u, 0x140c5d738ull},  // connect_.petBattleOwners_.session_.getWorldRenderer
    {0xf608u, 0x140c5d770ull},  // connect_.petBattleOwners_.session_.musicFilename
    {0xf6a8u, 0x140c5d7a8ull},  // connect_.petBattleOwners_.session_.observeInitWeather
    {0xf6c8u, 0x140c5d7e0ull},  // connect_.petBattleOwners_.session_.observeLocalMember
    {0xf5a8u, 0x140c5d818ull},  // connect_.petBattleOwners_.session_.rendererByte
    {0xf5c8u, 0x140c5d848ull},  // connect_.petBattleOwners_.session_.rendererWord
    {0xf648u, 0x140c5d878ull},  // connect_.petBattleOwners_.session_.setupSpecific
    {0xf668u, 0x140c5d8b0ull},  // connect_.petBattleOwners_.session_.stopMusic
    {0xf5e8u, 0x140c5d8e0ull},  // connect_.petBattleOwners_.session_.worldData
    {0x102f8u, 0x140c5d910ull},  // connect_.petBattleOwners_.setAction_.getPet
    {0xfa28u, 0x140c5d940ull},  // connect_.petBattleOwners_.swap_.battleString
    {0xfa48u, 0x140c5d970ull},  // connect_.petBattleOwners_.swap_.getActiveTimingSystem
    {0xfa68u, 0x140c5d9a8ull},  // connect_.petBattleOwners_.swap_.getTick
    {0xf9c8u, 0x140c5d9d0ull},  // connect_.petBattleOwners_.swap_.position.getPet
    {0xf9e8u, 0x140c5da00ull},  // connect_.petBattleOwners_.swap_.position.observeDancing
    {0xfa08u, 0x140c5da38ull},  // connect_.petBattleOwners_.swap_.position.observeRandom
    {0xf968u, 0x140c5da70ull},  // connect_.petBattleOwners_.swap_.position.random.integer
    {0xf9a8u, 0x140c5daa8ull},  // connect_.petBattleOwners_.swap_.position.random.raw
    {0xf988u, 0x140c5dae0ull},  // connect_.petBattleOwners_.swap_.position.random.real
    {0x10188u, 0x140c5db18ull},  // connect_.petBattleOwners_.tick_.avatarByte
    {0x10168u, 0x140c5db48ull},  // connect_.petBattleOwners_.tick_.avatarWord
    {0x10128u, 0x140c5db78ull},  // connect_.petBattleOwners_.tick_.getAppDeltaMs
    {0x101c8u, 0x140c5dba8ull},  // connect_.petBattleOwners_.tick_.getPet
    {0x102b0u, 0x140c5dbd0ull},  // connect_.petBattleOwners_.tick_.particles.getActiveTimingSystem
    {0x10290u, 0x140c5dc10ull},  // connect_.petBattleOwners_.tick_.particles.getPet
    {0x102d0u, 0x140c5dc48ull},  // connect_.petBattleOwners_.tick_.particles.getTick
    {0x10210u, 0x140c5dc80ull},  // connect_.petBattleOwners_.tick_.particles.getWorldRenderer
    {0x10230u, 0x140c5dcc0ull},  // connect_.petBattleOwners_.tick_.particles.particleSystemAdd
    {0x10270u, 0x140c5dd00ull},  // connect_.petBattleOwners_.tick_.particles.random
    {0x10250u, 0x140c5dd38ull},  // connect_.petBattleOwners_.tick_.particles.randomRangeFloat
    {0x101a8u, 0x140c5dd78ull},  // connect_.petBattleOwners_.tick_.petUpdate
    {0x101e8u, 0x140c5dda8ull},  // connect_.petBattleOwners_.tick_.randomRangeFloat
    {0x10148u, 0x140c5dde0ull},  // connect_.petBattleOwners_.tick_.setParentFacing
    {0x10c38u, 0x140c5de10ull},  // connect_.petBattle_.addStatus
    {0x10b78u, 0x140c5de30ull},  // connect_.petBattle_.avatarWord
    {0x10bd8u, 0x140c5de4full},  // connect_.petBattle_.cancel
    {0x10bb8u, 0x140c5de70ull},  // connect_.petBattle_.clientPetBattleInit
    {0x10c78u, 0x140c5de98ull},  // connect_.petBattle_.doDamage
    {0x10c98u, 0x140c5deb5ull},  // connect_.petBattle_.doHeal
    {0x10bf8u, 0x140c5ded0ull},  // connect_.petBattle_.doSwap
    {0x10b38u, 0x140c5def0ull},  // connect_.petBattle_.getClientPetBattleByID
    {0x10b58u, 0x140c5df20ull},  // connect_.petBattle_.getObjectByNetID
    {0x10b98u, 0x140c5df48ull},  // connect_.petBattle_.onClothingModified
    {0x10c58u, 0x140c5df70ull},  // connect_.petBattle_.removeStatus
    {0x10cb8u, 0x140c5df98ull},  // connect_.petBattle_.setWeather
    {0x10cd8u, 0x140c5dfb7ull},  // connect_.petBattle_.specialFX
    {0x10c18u, 0x140c5dfd5ull},  // connect_.petBattle_.usePower
    {0x10b18u, 0x140c5dff8ull},  // connect_.petBattle_.worldPresent
    {0xe138u, 0x140c5e019ull},  // connect_.pinchMod
    {0xe410u, 0x140c5e02bull},  // connect_.positionReceived
    {0xde30u, 0x140c5e048ull},  // connect_.prepareItemCacheVerification
    {0xe0d8u, 0x140c5e06eull},  // connect_.reconnectRequested
    {0xe260u, 0x140c5e090ull},  // connect_.replyTimeoutDisconnected
    {0xe3b0u, 0x140c5e0b8ull},  // connect_.respawnPositionReceived
    {0xe0f8u, 0x140c5e0d9ull},  // connect_.sendIAPIfWeHaveIt
    {0xe390u, 0x140c5e0f4ull},  // connect_.skinReceived
    {0xe178u, 0x140c5e10aull},  // connect_.soundAsMusic
    {0xe1c0u, 0x140c5e120ull},  // connect_.storeMenuActive
    {0xe220u, 0x140c5e139ull},  // connect_.tradeMenuExists
    {0xe450u, 0x140c5e152ull},  // connect_.w6aActorSnapshot
    {0xc078u, 0x140c5e16cull},  // inventoryUI_.CanRecycle
    {0xc058u, 0x140c5e184ull},  // inventoryUI_.CanTouch
    {0xc180u, 0x140c5e19aull},  // inventoryUI_.artifact
    {0xc130u, 0x140c5e1b0ull},  // inventoryUI_.consoleGrabY
    {0xc240u, 0x140c5e1d0ull},  // inventoryUI_.petBattle.avatarNetID
    {0xc1e0u, 0x140c5e1f8ull},  // inventoryUI_.petBattle.gate.avatarBattleID
    {0xc200u, 0x140c5e228ull},  // inventoryUI_.petBattle.gate.getClientPetBattleByID
    {0xc1c0u, 0x140c5e260ull},  // inventoryUI_.petBattle.gate.getLocalPlayer
    {0xc220u, 0x140c5e290ull},  // inventoryUI_.petBattle.getPetByItemID
    {0xc280u, 0x140c5e2b8ull},  // inventoryUI_.petBattle.observeRender
    {0xc260u, 0x140c5e2e0ull},  // inventoryUI_.petBattle.sendPetBattlePacket
    {0xc1a0u, 0x140c5e310ull},  // inventoryUI_.tradeItemSelected
    {0xc098u, 0x140c5e330ull},  // inventoryUI_.zoomMenusToDefaultSizes
    {0xd500u, 0x140c5e355ull},  // options_.canRecycle
    {0xd520u, 0x140c5e369ull},  // options_.isSSupporter
    {0xd560u, 0x140c5e37full},  // options_.sendFilterStatus
    {0xd540u, 0x140c5e399ull},  // options_.serverProtocol
    {0xb9b8u, 0x140c5e3b1ull},  // storePopup_.DispatchParent
    {0xb9d8u, 0x140c5e3ccull},  // storePopup_.Launch
    {0xb598u, 0x140c5e3dfull},  // store_.GetSmartFileName
    {0xb5b8u, 0x140c5e3f7ull},  // store_.HideMenus
    {0xb638u, 0x140c5e408ull},  // store_.LogToConsole
    {0xb658u, 0x140c5e41cull},  // store_.SelectionInputs
    {0xb5f8u, 0x140c5e438ull},  // store_.SetAndBroadcastIconState
    {0xb5d8u, 0x140c5e458ull},  // store_.ShowMenus
    {0xb618u, 0x140c5e470ull},  // store_.TurnSoundBackOnIfNeeded
    {0xc6c0u, 0x140c5e48full},  // touchControls_.tradeMoved_
    {0xc538u, 0x140c5e4aaull},  // tradeMenu_.active_
    {0xc580u, 0x140c5e4bdull},  // tradeMenu_.enableControls_
    {0xc558u, 0x140c5e4d8ull},  // tradeMenu_.overlay_
    {0xc518u, 0x140c5e4ecull},  // tradeMenu_.send_
    {0xc7b8u, 0x140c5e4fdull},  // worldUI_.CurrentGems
    {0xc798u, 0x140c5e512ull},  // worldUI_.chatButton
    {0x3d80u, 0x140c5e528ull},  // worldView_.arcadeApplicationHotkeys_
    {0x2ba8u, 0x140c5e54dull},  // worldView_.backgroundClock_
    {0x23a0u, 0x140c5e570ull},  // worldView_.battleClearForcedMusic
    {0x2380u, 0x140c5e592ull},  // worldView_.battleConsole
    {0x2360u, 0x140c5e5abull},  // worldView_.battleHUDMetrics
    {0x23c0u, 0x140c5e5c7ull},  // worldView_.battlePetHUDLookup
    {0x23e0u, 0x140c5e5e5ull},  // worldView_.battlePetHUDRender
    {0x25c8u, 0x140c5e608ull},  // worldView_.contactExtras_.clock
    {0x2428u, 0x140c5e628ull},  // worldView_.forcedMusicByte
    {0x2468u, 0x140c5e648ull},  // worldView_.musicCrossfade.musicVolume
    {0x2448u, 0x140c5e670ull},  // worldView_.musicCrossfade.smartFileName
    {0x2408u, 0x140c5e698ull},  // worldView_.npcTouchedDeadly
    {0x3ba8u, 0x140c5e6b8ull},  // worldView_.particleMap_.indexedTile
    {0x4068u, 0x140c5e6e0ull},  // worldView_.particles_.getActor
    {0x40d8u, 0x140c5e700ull},  // worldView_.particles_.getCamera
    {0xb1c0u, 0x140c5e720ull},  // worldView_.particles_.getFrameMilliseconds
    {0xb1a0u, 0x140c5e750ull},  // worldView_.particles_.getGameTick
    {0x4118u, 0x140c5e778ull},  // worldView_.particles_.getGrowchTarget
    {0x40f8u, 0x140c5e7a0ull},  // worldView_.particles_.getNetObjects
    {0x40b8u, 0x140c5e7c8ull},  // worldView_.particles_.getParticles
    {0xb140u, 0x140c5e7f0ull},  // worldView_.particles_.getTileMap
    {0xb180u, 0x140c5e818ull},  // worldView_.particles_.getTileMapSize
    {0xb260u, 0x140c5e840ull},  // worldView_.particles_.observeAdd
    {0xb200u, 0x140c5e868ull},  // worldView_.particles_.observeAngle
    {0xb2c0u, 0x140c5e890ull},  // worldView_.particles_.observeCustomPulse
    {0xb240u, 0x140c5e8c0ull},  // worldView_.particles_.observeDistance
    {0xb1e0u, 0x140c5e8e8ull},  // worldView_.particles_.observeFrame
    {0xb280u, 0x140c5e910ull},  // worldView_.particles_.observeMoveBees
    {0xb2a0u, 0x140c5e938ull},  // worldView_.particles_.observeSetFloatWithTarget
    {0xb300u, 0x140c5e968ull},  // worldView_.particles_.observeSmell
    {0xb160u, 0x140c5e990ull},  // worldView_.particles_.observeTileAtWorldPos
    {0xb220u, 0x140c5e9c0ull},  // worldView_.particles_.observeTurnAngle
    {0xb2e0u, 0x140c5e9e8ull},  // worldView_.particles_.observeWorldCollision
    {0x2c80u, 0x140c5ea18ull},  // worldView_.petBattles_.owners.avatar
    {0x2cc0u, 0x140c5ea40ull},  // worldView_.petBattles_.owners.battleString
    {0x2c60u, 0x140c5ea70ull},  // worldView_.petBattles_.owners.pet
    {0x2c20u, 0x140c5ea98ull},  // worldView_.petBattles_.owners.registry
    {0x2ca0u, 0x140c5eac0ull},  // worldView_.petBattles_.owners.renderer
    {0x2c40u, 0x140c5eae8ull},  // worldView_.petBattles_.owners.session
    {0x2598u, 0x140c5eb0eull},  // worldView_.silkwormProbe_
    {0x11058u, 0x140c5eb28ull},  // worlds_.hasFist
    {0x11078u, 0x140c5eb38ull},  // worlds_.selectFist
};

}  // namespace

// 0x14046d510: returns the names of all callbacks that are not bound (slot
// value zero), in the original check order.
StrVec303* ListUnboundCallbacks(StrVec303* out, const std::uint8_t* src) {
    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    struct Guard {
        StrVec303* v;
        bool armed;
        ~Guard() {
            if (armed) sub_1400776c0(v);
        }
    } g{out, true};
    for (const UnboundCheck& c : kUnboundChecks) {
        if (*reinterpret_cast<const std::uint64_t*>(src + c.offset) == 0)
            sub_14046d170(out, GB_GP(const char, c.name_va));
    }
    g.armed = false;
    return out;
}

}  // namespace gt::testharness

GB_HOOK(0x140469800, gt::testharness::PackedKindForCode)
GB_HOOK(0x1404698e0, gt::testharness::CellAt)
GB_HOOK(0x140469940, gt::testharness::JoinTreeKeys)
GB_HOOK(0x140469d50, gt::testharness::DestroyTreeTables)
GB_HOOK(0x140469e70, gt::testharness::DestroyRecordTable)
GB_HOOK(0x140469f20, gt::testharness::DestroyVector_def988)
GB_HOOK(0x140469f50, gt::testharness::DestroyString_def8c0)
GB_HOOK(0x140469f80, gt::testharness::DestroyString_def8e0)
GB_HOOK(0x140469fb0, gt::testharness::ReportLiveSteamFail)
GB_HOOK(0x14046a080, gt::testharness::FloatBitsHex)
GB_HOOK(0x14046a250, gt::testharness::PairHex)
GB_HOOK(0x14046a7e0, gt::testharness::DestroyOstringstream_defa00)
GB_HOOK(0x14046a890, gt::testharness::DestroyWeakSingleton)
GB_HOOK(0x14046a990, gt::testharness::FunctorManager)
GB_HOOK(0x14046aa10, gt::testharness::FunctorInvoke)
GB_HOOK(0x14046aa20, gt::testharness::HudRectLogAppend)
GB_HOOK(0x14046d020, gt::testharness::CallbackHubEvent)
GB_HOOK(0x14046d170, gt::testharness::StrVecEmplaceBack)
GB_HOOK(0x14046d510, gt::testharness::ListUnboundCallbacks)
