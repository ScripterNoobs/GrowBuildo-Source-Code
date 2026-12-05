// Batch gt-0341 (index 340): 0x14054c790 .. 0x140556af6.
// LUA_INSTANCE test-harness code: native-click diagnostics, the recursive
// entity-name lookup, the "native Enter" attempt lambdas, the auto-walk lambda
// that presses SDLK_LEFT/SDLK_RIGHT (0x40000050/0x4000004f) toward the nearest
// marker record, the std::vector<MarkerRecord> push_back/_M_realloc_append,
// the destructor of the harness state block, failure teardown and the
// instance barrier file helpers (log strings "LUA_INSTANCE_*", "instance
// barrier").
//
// Translated from rebuild-asm/text/chunks/14054c790.asm, cross-checked with
// the ida-full Hex-Rays output.  Landing pads (string disposal, shared_ptr
// release, exception object release) are reproduced with RAII in the same
// order.  Functions 0x14054c790, 0x14054e3d0, 0x140551d50 and 0x140553c60 are
// not converted in this pass (see manifest) and are called through their
// original entries.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_340_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                   // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* exc);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);       // __cxa_throw
[[noreturn]] void sub_140b99a30(const char* what);                         // std::__throw_length_error
void sub_140abd5c0(void* exc, const char* what);                           // runtime_error(const char*)
void sub_140abd6b0(void* exc, const void* what);                           // runtime_error(const string&)
void sub_140abd840(void* exc);                                             // ~runtime_error()
void sub_1400883a0(void* str, const char* s, std::uint64_t n);             // string::_M_construct<true>(s, n)
void sub_140088440(void* str, const char* b, const char* e, int tag);      // string::_M_construct(b, e, fwd)
void sub_140075c40(void* str, const char* s, void* alloc);                 // string(const char*, alloc)
void sub_140acf650(void* str);                                             // string::_M_dispose
void sub_140085a30(void* out, const char* lhs, const void* rhs);           // operator+(const char*, const string&)
void sub_140077ce0(void* ctrl);                                            // _Sp_counted_base::_M_release_last_use_cold
std::int64_t sub_140acb700();                                              // clock now()
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);
__declspec(dllimport) std::uint32_t __stdcall GetFileAttributesA(const char* path);
__declspec(dllimport) std::uint32_t __stdcall GetLastError();
int* gb340_errno() __asm__("_errno");
int _stat64i32(const char* path, void* st);
int _open(const char* path, int flags, ...);
int _close(int fd);

// game code
void* sub_140008d50();
void sub_140305160(const char* fmt, ...);
void sub_1405c0d60(const char* fmt, ...);
void sub_1403d12d0(void* obj);
void sub_1403d7940(void* obj);
void sub_1403d7cd0(void* obj);
std::uint8_t sub_140674890(void* owner, void* name, std::uint64_t handle, void* out);
void sub_1400057b0(void* ctrl);
void sub_140088ca0(void* target, void* state);
std::uint64_t sub_14054e3d0(void* closure, void* obj);
std::uint64_t sub_14054fe90(void* closure, const char* reason);
void sub_140550380(void* vec, const void* rec);
void sub_14006c750(void* obj, std::uint32_t key);
void sub_140073d70(void* obj, std::uint32_t key);
void sub_14006c8d0(void* obj);
void sub_1400ed0b0(void* obj, float a, float b);
void sub_140006e40(void* obj);
void sub_14054a8a0(void* out, void* ctx, const void* name);
void* sub_140478300(void* set, const char* s, std::uint64_t n);
void sub_14049fbb0(void* result, void* set, const void* name);
}

namespace gt::testharness {

namespace {

using gt::b340::MarkerRecord;
using gt::b340::MarkerVector;
using gt::b340::NativeClickInfo;
using gt::b340::RawString;

inline void InitEmpty(RawString* s) {
    s->ptr = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// Inline std::string destructor (operator delete(p, cap + 1) unless local).
inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inline std::string move constructor; the local-buffer case copies len + 1
// bytes like the original.  The source is reset to the empty state.
inline void MoveString(RawString* dst, RawString* src) {
    dst->ptr = dst->buf;
    if (src->ptr == src->buf) {
        std::memcpy(dst->buf, src->buf, src->len + 1);
    } else {
        dst->ptr = src->ptr;
        dst->cap = src->cap;
    }
    dst->len = src->len;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

struct StrGuard {
    void* s;
    ~StrGuard() { sub_140acf650(s); }
};

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeErrorStr(const char* prefix, const void* name) {
    void* exc = sub_140af2120(0x10);
    ExcGuard eg{exc, true};
    RawString tmp;
    sub_140085a30(&tmp, prefix, name);
    {
        StrGuard tg{&tmp};
        sub_140abd6b0(exc, &tmp);
    }
    eg.armed = false;
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// std::_Sp_counted_base::_M_release (inline form of the original).
inline void SpRelease(void* ctrl) {
    if (GB_FIELD(std::uint64_t, ctrl, 0x8) == 0x100000001ull) {
        GB_FIELD(std::uint64_t, ctrl, 0x8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, ctrl, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

inline void SpAddRef(void* ctrl) {
    std::int32_t old = __atomic_fetch_add(&GB_FIELD(std::int32_t, ctrl, 0x8), 1, __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}

inline const char* CtxRole() { return GB_G(const char*, 0x140deff90); }
inline const char* CtxStage() { return GB_G(const char*, 0x140deffd0); }

// Copy-constructs a MarkerRecord (strings in order; on a throw the already
// built strings are disposed in reverse order).
struct RecordStrGuard {
    MarkerRecord* dst;
    int built;
    ~RecordStrGuard() {
        RawString* s[8] = {&dst->str_18, &dst->str_38, &dst->str_58, &dst->str_78,
                           &dst->str_98, &dst->str_b8, &dst->str_d8, &dst->str_160};
        for (int i = built - 1; i >= 0; --i) sub_140acf650(s[i]);
    }
};

void CopyRecord(MarkerRecord* dst, const MarkerRecord* src) {
    std::memcpy(dst->head_00, src->head_00, sizeof dst->head_00);
    dst->value_10 = src->value_10;
    RecordStrGuard g{dst, 0};
    RawString* d[7] = {&dst->str_18, &dst->str_38, &dst->str_58, &dst->str_78,
                       &dst->str_98, &dst->str_b8, &dst->str_d8};
    const RawString* s[7] = {&src->str_18, &src->str_38, &src->str_58, &src->str_78,
                             &src->str_98, &src->str_b8, &src->str_d8};
    for (int i = 0; i < 7; ++i) {
        d[i]->ptr = d[i]->buf;
        sub_1400883a0(d[i], s[i]->ptr, s[i]->len);
        g.built = i + 1;
    }
    std::memcpy(dst->pod_f8, src->pod_f8, 0x160 - 0xf8);
    dst->str_160.ptr = dst->str_160.buf;
    sub_1400883a0(&dst->str_160, src->str_160.ptr, src->str_160.len);
    g.built = 0;
    dst->value_180 = src->value_180;
    dst->sp_ptr_188 = src->sp_ptr_188;
    dst->sp_ctrl_190 = src->sp_ctrl_190;
    if (dst->sp_ctrl_190 != nullptr) SpAddRef(dst->sp_ctrl_190);
}

struct NewStorageGuard {
    void* p;
    std::uint64_t bytes;
    bool armed;
    ~NewStorageGuard() {
        if (armed) sub_140af1ff0(p, bytes);
    }
};

}  // namespace

// 0x14054da70: depth-first search for `target` below `node` (children in the
// std::list at node+0x48, child pointer at list node +0x10), visiting at most
// *budget nodes.  When found returns the node name (+0x28) clipped to 128
// bytes with every byte outside [A-Za-z] and the 0x2d-based mask replaced by
// '_', "unnamed" when empty; otherwise an empty string.
RawString* FindNodeName(RawString* result, char* node, char* target, std::uint32_t* budget) {
    if (node == nullptr || target == nullptr || *budget == 0) {
    empty:
        result->buf[0] = 0;
        result->ptr = result->buf;
        result->len = 0;
        return result;
    }
    *budget = *budget - 1;
    if (node == target) {
        RawString full;
        full.ptr = full.buf;
        sub_1400883a0(&full, GB_FIELD(const char*, node, 0x28), GB_FIELD(std::uint64_t, node, 0x30));
        RawString name;
        std::uint64_t n = full.len;
        name.ptr = name.buf;
        if (n > 0x80) n = 0x80;
        {
            StrGuard fg{&full};
            sub_140088440(&name, full.ptr, full.ptr + n, 0);
        }
        StrGuard ng{&name};
        const std::uint64_t mask = 0x4000000003ff9ull;
        char* p = name.ptr;
        char* e = name.ptr + name.len;
        for (; e != p; ++p) {
            std::uint8_t c = static_cast<std::uint8_t>(*p);
            if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) > 0x19) {
                std::uint8_t k = static_cast<std::uint8_t>(c - 0x2d);
                if (k > 0x32 || ((mask >> k) & 1) == 0) *p = '_';
            }
        }
        if (name.len == 0) {
            sub_140075c40(result, "unnamed", &full);
        } else {
            result->ptr = result->buf;
            sub_1400883a0(result, name.ptr, name.len);
        }
        return result;
    }
    char* head = node + 0x48;
    char* it = GB_FIELD(char*, node, 0x48);
    if (head == it) goto empty;
    for (;;) {
        RawString tmp;
        FindNodeName(&tmp, GB_FIELD(char*, it, 0x10), target, budget);
        if (tmp.len != 0) {
            MoveString(result, &tmp);
            sub_140acf650(&tmp);
            return result;
        }
        if (*budget == 0) {
            sub_140acf650(&tmp);
            goto empty;
        }
        DisposeInline(&tmp);
        it = GB_FIELD(char*, it, 0x0);
        if (head == it) goto empty;
    }
}
GB_HOOK(0x14054da70, gt::testharness::FindNodeName)

// 0x14054de50: LUA_INSTANCE_NATIVE_CLICK diagnostic line for one click.
void LogNativeClick(char** closure, const char* event, char* state, RawString* action_name) {
    char* x = *closure;
    if (x == nullptr) return;
    std::uint32_t attempts = GB_FIELD(std::uint32_t, x, 0x84);
    if (attempts > 0xf) return;
    GB_FIELD(std::uint32_t, x, 0x84) = attempts + 1;
    char* app = static_cast<char*>(sub_140008d50());
    std::uint64_t owner = GB_FIELD(std::uint64_t, GB_FIELD(char*, app, 0x9b8), 0x18);

    char info_alloc;
    RawString name;
    if (action_name->len != 0) {
        name.ptr = name.buf;
        sub_1400883a0(&name, action_name->ptr, action_name->len);
    } else if (owner == 0) {
        sub_140075c40(&name, GB_GP(const char, 0x140c7d1b6), &info_alloc);
    } else if (GB_FIELD(std::uint64_t, *closure, 0xb0) == owner) {
        char* xx = *closure;
        name.ptr = name.buf;
        sub_1400883a0(&name, GB_FIELD(const char*, xx, 0x60), GB_FIELD(std::uint64_t, xx, 0x68));
    } else {
        sub_140075c40(&name, GB_GP(const char, 0x140c7d880), &info_alloc);
    }
    StrGuard name_g{&name};

    NativeClickInfo info;
    info.value_10 = 0;
    info.str_18.ptr = info.str_18.buf;
    info.str_18.buf[0] = 0;
    info.str_18.len = 0;
    info.value_00 = 0;
    info.current_rev_08 = 0;
    StrGuard info_str_g{&info.str_18};
    sub_1403d12d0(info.obj_38);
    struct ObjGuard {
        void* o;
        ~ObjGuard() { sub_1403d7940(o); }
    } obj_g{info.obj_38};

    char* xr = *closure;
    void* ctrl = GB_FIELD(void*, xr, 0xc0);
    bool found = false;
    struct CtrlGuard {
        void* c;
        ~CtrlGuard() {
            if (c != nullptr) sub_1400057b0(c);
        }
    } ctrl_g{nullptr};
    if (ctrl != nullptr) {
        std::int32_t* uc = &GB_FIELD(std::int32_t, ctrl, 0x8);
        std::int32_t cur = *uc;
        for (;;) {
            if (cur == 0) {
                ctrl = nullptr;
                break;
            }
            if (__atomic_compare_exchange_n(uc, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) break;
        }
        if (ctrl != nullptr) {
            if (cur == 0x7fffffff) __builtin_trap();
            ctrl_g.c = ctrl;
            if (*uc != 0) {
                void* src = GB_FIELD(void*, xr, 0xb8);
                if (src != nullptr) {
                    std::uint64_t handle = GB_FIELD(std::uint64_t, *closure, 0xa0);
                    RawString key;
                    char alloc_dummy;
                    sub_140075c40(&key, GB_GP(const char, 0x140c7d88b), &alloc_dummy);
                    {
                        struct KeyGuard {
                            RawString* s;
                            ~KeyGuard() { DisposeInline(s); }
                        } kg{&key};
                        found = sub_140674890(src, &key, handle, &info) != 0;
                    }
                }
            }
        }
    }

    float fx;
    float fy;
    if (state == nullptr) {
        fy = 0.0f;
        fx = 0.0f;
    } else if (GB_FIELD(std::int32_t, state, 0x0) == 0) {
        void* tgt = GB_FIELD(void*, state, 0x40);
        GB_FIELD(std::int32_t, state, 0x0) = 3;
        GB_FIELD(std::uint64_t, state, 0x10) = 0;
        if (tgt == nullptr) {
            fy = 0.0f;
            fx = 0.0f;
        } else {
            sub_140088ca0(GB_FIELD(void*, tgt, 0x8), state);
            fy = GB_FIELD(float, state, 0x14);
            fx = GB_FIELD(float, state, 0x10);
        }
    } else {
        fy = GB_FIELD(float, state, 0x14);
        fx = GB_FIELD(float, state, 0x10);
    }

    std::uint32_t record = GB_FIELD(std::uint32_t, *closure, 0x84);
    std::int64_t now = sub_140acb700();
    std::uint32_t tick = GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);

    std::int32_t inside;
    if (state == nullptr) {
        inside = -1;
    } else if (GB_FIELD(std::int32_t, state, 0xd8) != 0) {
        inside = GB_FIELD(std::int32_t, state, 0xe8);
    } else {
        void* tgt = GB_FIELD(void*, state, 0x118);
        GB_FIELD(std::int32_t, state, 0xd8) = 5;
        GB_FIELD(std::int32_t, state, 0xe8) = 0;
        if (tgt == nullptr) {
            inside = 0;
        } else {
            sub_140088ca0(GB_FIELD(void*, tgt, 0x8), state + 0xd8);
            inside = GB_FIELD(std::int32_t, state, 0xe8);
        }
    }

    double dy = static_cast<double>(fy);
    double dx = static_cast<double>(fx);
    std::int64_t wall = now / 1000000;
    char* xl = *closure;
    std::uint32_t owner_match = 0;
    if (owner != 0) owner_match = GB_FIELD(std::uint64_t, xl, 0xb0) == owner;
    const char* owner_name = name.ptr;
    const char* native_entity = GB_FIELD(const char*, xl, 0x60);
    std::uint32_t enabled = 0;
    std::uint64_t current_rev = 0;
    if (found) {
        enabled = info.obj_38[0x125];
        current_rev = info.current_rev_08;
    }
    sub_140305160(GB_GP(const char, 0x140c7d8a8), GB_FIELD(const char*, xl, 0x0),
                  GB_FIELD(const char*, xl, 0x20), GB_FIELD(const char*, xl, 0x40),
                  GB_FIELD(std::uint32_t, xl, 0x80), event, GB_FIELD(std::uint64_t, xl, 0x90),
                  GB_FIELD(std::uint64_t, xl, 0x98), GB_FIELD(std::uint64_t, xl, 0xa0),
                  GB_FIELD(std::uint64_t, xl, 0xa8), current_rev, enabled, native_entity, owner_name,
                  owner_match, dx, dy, inside, tick, static_cast<std::uint64_t>(wall), record);
    fflush(__acrt_iob_func(1));
}
GB_HOOK(0x14054de50, gt::testharness::LogNativeClick)

// 0x14054fe90: native Enter attempt in the lobby; at most three ordinary
// pointer attempts, each logged as LUA_INSTANCE_ENTER_ATTEMPT.
std::uint64_t NativeEnterAttempt(char** closure, const char* reason) {
    if (*reinterpret_cast<std::uint8_t*>(closure[0]) == 0) return 0;
    char* v = closure[1];
    if (GB_FIELD(std::uint64_t, v, 0xba8) != 5) return 0;
    char* s = GB_FIELD(char*, v, 0xba0);
    if (GB_FIELD(std::uint32_t, s, 0x0) != 0x62626f6c) return 0;
    if (GB_FIELD(std::uint8_t, s, 0x4) != 0x79) return 0;
    if (GB_FIELD(std::uint64_t, v, 0x0) == 0) return 0;
    if (GB_FIELD(std::uint8_t, v, 0x48d) == 0) return 0;
    if (GB_G(std::uint32_t, 0x140df0218) > 2) {
        void* exc = sub_140af2120(0x10);
        {
            ExcGuard eg{exc, true};
            sub_140abd5c0(exc, GB_GP(const char, 0x140c7da50));
            eg.armed = false;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    std::uint64_t r = sub_14054e3d0(closure[2], v + 0x330);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t ok = static_cast<std::uint8_t>(r);
    std::uint32_t attempt = GB_G(std::uint32_t, 0x140df0218) + 1;
    char* vv = closure[1];
    GB_G(std::uint8_t, 0x140deff8a) = 0;
    std::uint64_t scope = GB_FIELD(std::uint64_t, vv, 0xb70);
    std::uint64_t view = GB_FIELD(std::uint32_t, closure[3], 0x10e30);
    GB_G(std::uint32_t, 0x140df0218) = attempt;
    GB_G(std::uint64_t, 0x140df0168) = view;
    GB_G(std::uint64_t, 0x140df0170) = scope;
    std::uint64_t handle = GB_FIELD(std::uint64_t, vv, 0x0);
    GB_G(std::uint64_t, 0x140df0178) = handle;
    std::uint64_t revision = GB_FIELD(std::uint64_t, vv, 0x8);
    GB_G(std::uint64_t, 0x140df0180) = revision;
    sub_140305160(GB_GP(const char, 0x140c7da88), CtxRole(), CtxStage(), attempt, reason, view, scope,
                  handle, revision);
    return ok;
}
GB_HOOK(0x14054fe90, gt::testharness::NativeEnterAttempt)

// 0x140550000: retry the native Enter ("modal_retry") while the remembered
// view/scope/handle match and the revision advanced.
std::uint64_t NativeEnterModalRetry(char** closure) {
    if (GB_G(std::uint8_t, 0x140deff8a) == 0) return 0;
    if (*reinterpret_cast<std::uint8_t*>(closure[0]) == 0) return 0;
    if (GB_G(std::uint64_t, 0x140df0168) != GB_FIELD(std::uint32_t, closure[1], 0x10e30)) return 0;
    char* v = closure[2];
    if (GB_FIELD(std::uint64_t, v, 0xb70) != GB_G(std::uint64_t, 0x140df0170)) return 0;
    if (GB_FIELD(std::uint64_t, v, 0x0) != GB_G(std::uint64_t, 0x140df0178)) return 0;
    if (!(GB_G(std::uint64_t, 0x140df0180) < GB_FIELD(std::uint64_t, v, 0x8))) return 0;
    return sub_14054fe90(closure[3], GB_GP(const char, 0x140c7db06));
}
GB_HOOK(0x140550000, gt::testharness::NativeEnterModalRetry)

// 0x140550070: walk toward the marker record nearest to the avatar x by
// holding SDLK_RIGHT (0x4000004f) / SDLK_LEFT (0x40000050); the held key is
// kept in 0x140df0224.
void AutoWalkToMarker(char** closure) {
    auto& held = GB_G(std::uint32_t, 0x140df0224);
    char* own = closure[1];
    MarkerRecord* rb = GB_FIELD(MarkerRecord*, own, 0xb40);
    MarkerRecord* re = GB_FIELD(MarkerRecord*, own, 0xb48);
    char* av;
    if (*reinterpret_cast<std::uint8_t*>(closure[0]) == 0 || rb == re ||
        GB_FIELD(std::uint8_t, own, 0x7bd) == 0 || *reinterpret_cast<std::uint8_t*>(closure[2]) == 0 ||
        (av = *reinterpret_cast<char**>(closure[3]), GB_FIELD(std::uint8_t, av, 0x2f1) == 0) ||
        !(GB_FIELD(float, av, 0xfc) == 0.0f)) {
        if (held != 0) {
            sub_14006c750(**reinterpret_cast<void***>(closure[4]), held);
            held = 0;
        }
        return;
    }
    double best = rb->x_128;
    float ax = GB_FIELD(float, av, 0x50);
    MarkerRecord* it = rb + 1;
    if (re != it) {
        double axd = static_cast<double>(ax);
        do {
            double cand = it->x_128;
            ++it;
            double dcur = __builtin_fabs(best - axd);
            double dcand = __builtin_fabs(cand - axd);
            if (dcand < dcur) best = cand;
        } while (re != it);
    }
    float bx = static_cast<float>(best);
    float d = bx - ax;
    char** sub = reinterpret_cast<char**>(closure[5]);
    float off = !(d >= 0.0f) ? 54.0f : -54.0f;
    void** keyobj = reinterpret_cast<void**>(sub[2]);
    bool clear = true;
    std::uint32_t press = 0;
    if (*reinterpret_cast<std::uint8_t*>(sub[0]) != 0 && *reinterpret_cast<std::uint8_t*>(sub[1]) != 0) {
        char* tgt = *reinterpret_cast<char**>(sub[3]);
        float delta = (bx + off) - GB_FIELD(float, tgt, 0x50);
        if (delta > 10.0f) {
            clear = false;
            if (held != 0x4000004f) press = 0x4000004f;
        } else if (-10.0f > delta) {
            clear = false;
            if (held != 0x40000050) press = 0x40000050;
        }
    }
    if (clear) {
        if (held != 0) {
            sub_14006c750(*keyobj, held);
            held = 0;
        }
    } else if (press != 0) {
        if (held != 0) sub_14006c750(*keyobj, held);
        held = press;
        sub_140073d70(*keyobj, press);
    }
    if (!(68.0f >= __builtin_fabsf(d))) return;
    std::uint64_t now = **reinterpret_cast<std::uint64_t**>(closure[6]);
    if (!(now - GB_G(std::uint64_t, 0x140df0110) > 0x289)) return;
    if (held != 0) {
        sub_14006c750(**reinterpret_cast<void***>(closure[4]), held);
        held = 0;
    }
    if (static_cast<std::uint8_t>(sub_14054e3d0(closure[7], closure[1] + 0x660)) == 0) return;
    GB_G(std::uint64_t, 0x140df0110) = **reinterpret_cast<std::uint64_t**>(closure[6]);
}
GB_HOOK(0x140550070, gt::testharness::AutoWalkToMarker)

// 0x140550380: std::vector<MarkerRecord>::_M_realloc_append(const MarkerRecord&).
void MarkerVectorReallocAppend(MarkerVector* vec, const MarkerRecord* rec) {
    MarkerRecord* old_end = vec->end;
    MarkerRecord* old_begin = vec->begin;
    std::uint64_t bytes_used = reinterpret_cast<char*>(old_end) - reinterpret_cast<char*>(old_begin);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes_used) >> 3) *
                      0xfafafafafafafafbull;
    const std::uint64_t max_n = 0x50505050505050ull;
    if (n == max_n) sub_140b99a30(GB_GP(const char, 0x140c7db12));
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t new_n = grow + n;
    if (new_n > max_n) new_n = max_n;
    std::uint64_t new_bytes = new_n * 0x198;
    MarkerRecord* nb = static_cast<MarkerRecord*>(sub_140af2030(new_bytes));
    {
        NewStorageGuard sg{nb, new_bytes, true};
        CopyRecord(reinterpret_cast<MarkerRecord*>(reinterpret_cast<char*>(nb) + bytes_used), rec);
        sg.armed = false;
    }
    MarkerRecord* d = nb;
    for (MarkerRecord* s = old_begin; s != old_end; ++s, ++d) {
        std::memcpy(d->head_00, s->head_00, sizeof d->head_00);
        d->value_10 = s->value_10;
        MoveString(&d->str_18, &s->str_18);
        MoveString(&d->str_38, &s->str_38);
        MoveString(&d->str_58, &s->str_58);
        MoveString(&d->str_78, &s->str_78);
        MoveString(&d->str_98, &s->str_98);
        MoveString(&d->str_b8, &s->str_b8);
        MoveString(&d->str_d8, &s->str_d8);
        std::memcpy(d->pod_f8, s->pod_f8, 0x160 - 0xf8);
        MoveString(&d->str_160, &s->str_160);
        d->value_180 = s->value_180;
        d->sp_ctrl_190 = nullptr;
        d->sp_ptr_188 = s->sp_ptr_188;
        d->sp_ctrl_190 = s->sp_ctrl_190;
        s->sp_ptr_188 = nullptr;
        s->sp_ctrl_190 = nullptr;
        DisposeInline(&s->str_160);
        DisposeInline(&s->str_d8);
        DisposeInline(&s->str_b8);
        DisposeInline(&s->str_98);
        DisposeInline(&s->str_78);
        DisposeInline(&s->str_58);
        DisposeInline(&s->str_38);
        DisposeInline(&s->str_18);
    }
    ++d;
    if (old_begin != nullptr) {
        sub_140af1ff0(old_begin, reinterpret_cast<char*>(vec->cap) - reinterpret_cast<char*>(old_begin));
    }
    vec->end = d;
    vec->begin = nb;
    vec->cap = reinterpret_cast<MarkerRecord*>(reinterpret_cast<char*>(nb) + new_bytes);
}
GB_HOOK(0x140550380, gt::testharness::MarkerVectorReallocAppend)

// 0x140551770: std::vector<MarkerRecord>::push_back(const MarkerRecord&).
void MarkerVectorPushBack(MarkerVector* vec, const MarkerRecord* rec) {
    MarkerRecord* e = vec->end;
    if (e == vec->cap) {
        sub_140550380(vec, rec);
        return;
    }
    CopyRecord(e, rec);
    vec->end = reinterpret_cast<MarkerRecord*>(reinterpret_cast<char*>(vec->end) + 0x198);
}
GB_HOOK(0x140551770, gt::testharness::MarkerVectorPushBack)

// 0x140551a20: destructor of the harness state block (strings, three
// MarkerRecord vectors at +0xb28/+0xb40/+0xb58, shared_ptr at +0xb18 and the
// six 0x198-strided sub-objects destroyed by 0x1403d7940).
void HarnessStateDestroy(char* self) {
    auto str = [self](std::uint32_t off) { DisposeInline(reinterpret_cast<RawString*>(self + off)); };
    str(0xbe0);
    str(0xbc0);
    str(0xba0);
    sub_1403d7cd0(self + 0xb58);
    sub_1403d7cd0(self + 0xb40);
    sub_1403d7cd0(self + 0xb28);
    void* ctrl = GB_FIELD(void*, self, 0xb20);
    if (ctrl != nullptr) SpRelease(ctrl);
    str(0xaf0);
    str(0xa68);
    str(0xa48);
    str(0xa28);
    str(0xa08);
    str(0x9e8);
    str(0x9c8);
    str(0x9a8);
    sub_1403d7940(self + 0x830);
    str(0x810);
    sub_1403d7940(self + 0x698);
    str(0x678);
    sub_1403d7940(self + 0x500);
    str(0x4e0);
    sub_1403d7940(self + 0x368);
    str(0x348);
    sub_1403d7940(self + 0x1d0);
    str(0x1b0);
    sub_1403d7940(self + 0x38);
    str(0x18);
}
GB_HOOK(0x140551a20, gt::testharness::HarnessStateDestroy)

// 0x1405535c0: LUA_INSTANCE_FAIL teardown: reset the shared state at
// 0x140df00e0, release held keys/buttons, log the failure (and the avatar
// pose when found) and flush stdout/stderr.
void InstanceFail(void** closure, const char* const* reason) {
    void** input = static_cast<void**>(closure[0]);
    char* st = GB_G(char*, 0x140df00e0);
    if (st != nullptr) {
        sub_140006e40(st + 0xc8);
        sub_140006e40(GB_G(char*, 0x140df00e0) + 0xd8);
        sub_140006e40(GB_G(char*, 0x140df00e0) + 0xe8);
        sub_140006e40(GB_G(char*, 0x140df00e0) + 0xf8);
        sub_140006e40(GB_G(char*, 0x140df00e0) + 0x108);
        GB_FIELD(std::uint64_t, GB_G(char*, 0x140df00e0), 0xb0) = 0;
    }
    void* ctrl = GB_G(void*, 0x140df00e8);
    GB_G(void*, 0x140df00e0) = nullptr;
    GB_G(void*, 0x140df00e8) = nullptr;
    if (ctrl != nullptr) SpRelease(ctrl);
    if (GB_G(std::uint32_t, 0x140df0224) != 0) {
        sub_14006c750(*input, GB_G(std::uint32_t, 0x140df0224));
        GB_G(std::uint32_t, 0x140df0224) = 0;
    }
    if (GB_G(std::uint8_t, 0x140deff86) != 0) {
        sub_14006c8d0(*input);
        GB_G(std::uint8_t, 0x140deff86) = 0;
    }
    if (GB_G(std::uint8_t, 0x140deff82) != 0) {
        sub_1400ed0b0(*input, GB_G(float, 0x140df0234), GB_G(float, 0x140df0238));
        GB_G(std::uint8_t, 0x140deff82) = 0;
    }
    GB_G(std::uint8_t, 0x140deff83) = 0;
    sub_140006e40(GB_GP(char, 0x140df00c0));
    sub_140006e40(GB_GP(char, 0x140df00d0));
    sub_1405c0d60(GB_GP(const char, 0x140c7dd88), CtxRole(), CtxStage(), GB_G(std::uint32_t, 0x140df01e0),
                  *reason);
    char* app = static_cast<char*>(closure[1]);
    char* node = GB_FIELD(char*, app, 0xed80);
    if (node != nullptr) {
        char* header = app + 0xed78;
        std::int32_t key = GB_FIELD(std::int32_t, app, 0xedb8);
        char* lb = header;
        while (node != nullptr) {
            if (key > GB_FIELD(std::int32_t, node, 0x20)) {
                node = GB_FIELD(char*, node, 0x18);
            } else {
                lb = node;
                node = GB_FIELD(char*, node, 0x10);
            }
        }
        if (header != lb && !(key < GB_FIELD(std::int32_t, lb, 0x20))) {
            double x = static_cast<double>(GB_FIELD(float, lb, 0x50));
            sub_140305160(GB_GP(const char, 0x140c7ddc0), GB_FIELD(const char*, app, 0xec78),
                          GB_FIELD(std::int32_t, lb, 0x4c), x, static_cast<double>(GB_FIELD(float, lb, 0x54)),
                          static_cast<double>(GB_FIELD(float, lb, 0xf8)),
                          static_cast<double>(GB_FIELD(float, lb, 0xfc)),
                          static_cast<std::int32_t>(GB_FIELD(std::uint8_t, lb, 0x2f1)));
        }
    }
    fflush(__acrt_iob_func(1));
    fflush(__acrt_iob_func(2));
}
GB_HOOK(0x1405535c0, gt::testharness::InstanceFail)

// 0x140553880: is the instance barrier file present?  1 for an empty regular
// file, 0 when it does not exist (errno ENOENT), otherwise throws.
std::uint32_t BarrierExists(void* ctx, const RawString* name) {
    RawString path;
    sub_14054a8a0(&path, ctx, name);
    StrGuard pg{&path};
    const char* p = path.ptr;
    alignas(16) std::uint8_t st[0x30] = {};
    std::uint32_t attrs = GetFileAttributesA(p);
    if (attrs == 0xffffffffu) {
        std::uint32_t err = GetLastError();
        int e;
        if (err == 0x20) {
            e = 0xd;
        } else if (err > 0x20) {
            e = 5;
            if (err == 0xce) e = 0x26;
        } else if (err > 3) {
            e = (err == 5) * 8 + 5;
        } else {
            e = err < 2 ? 5 : 2;
        }
        *gb340_errno() = e;
    } else if ((attrs & 0x400) != 0) {
        *gb340_errno() = 0x72;
    } else if (_stat64i32(p, st) == 0) {
        std::uint16_t mode;
        std::memcpy(&mode, st + 6, 2);
        std::int32_t size;
        std::memcpy(&size, st + 0x14, 4);
        if ((mode & 0xf000) != 0x8000 || size != 0) {
            ThrowRuntimeErrorStr(GB_GP(const char, 0x140c7de18), name);
        }
        return 1;
    }
    if (*gb340_errno() != 2) ThrowRuntimeErrorStr(GB_GP(const char, 0x140c7de50), name);
    return 0;
}
GB_HOOK(0x140553880, gt::testharness::BarrierExists)

// 0x140553aa0: create the instance barrier file once per name (_open with
// _O_CREAT|_O_EXCL|_O_WRONLY, 0600), remember the name and log it.
void BarrierCreate(RawString* name) {
    char* set = GB_GP(char, 0x140df0090);
    char* found = static_cast<char*>(sub_140478300(set, name->ptr, name->len));
    if (GB_GP(char, 0x140df0098) != found) return;
    RawString path;
    sub_14054a8a0(&path, GB_GP(char, gt::b340::kCtxVa), name);
    StrGuard pg{&path};
    int fd = _open(path.ptr, 0x501, 0x180);
    if (fd < 0) ThrowRuntimeErrorStr(GB_GP(const char, 0x140c7de78), name);
    if (_close(fd) != 0) ThrowRuntimeErrorStr(GB_GP(const char, 0x140c7deb0), name);
    std::uint8_t ins[16];
    sub_14049fbb0(ins, set, name);
    sub_140305160(GB_GP(const char, 0x140c7ded0), CtxRole(), CtxStage(), name->ptr);
    fflush(__acrt_iob_func(1));
}
GB_HOOK(0x140553aa0, gt::testharness::BarrierCreate)

}  // namespace gt::testharness
