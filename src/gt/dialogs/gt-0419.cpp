// Batch gt-0419 (index 418): gt-app functions at 0x1406ab6d0..0x1406b5ca8.
//
// Translated from the disassembly (out/cache/text.dis, rebuild-asm chunk
// 1406ab6d0.asm) with the ida-full Hex-Rays output as a hint.  Contents:
//   0x1406ab6d0  particle model clock step (fixed 60 Hz sub-steps, ceil inlined)
//   0x1406ab9f0  dialog package name validation
//   0x1406abae0  dialog identifier character check ([a-z0-9._-] style bitset)
//   0x1406abce0  dialog opening/closing animation option validation
//   0x1406acb10/0x1406acc50/0x1406acd90
//                std::function _M_manager of the three lambdas of
//                gt::lua::MakeClientLuaSceneBindings(shared_ptr<ClientLuaScene>, std::string)
//   0x1406b18e0  forwarding wrapper of 0x1406ae0e0 (struct return)
//   0x1406b1920  particle model source replace (shared_ptr move-assign)
//   0x1406b1a80  dialog timer sampling ("progress"/"countdown")
//   0x1406b1be0  dialog viewport scale (min(w,h)/768 clamped to [0.5, 3))
//   0x1406b1ca0/0x1406b1f10  dialog native row element rectangles
//   0x1406b2050  dialog text split into UTF-8 scalars (vector<string> result)
//   0x1406b3a20  re-entrancy guard
//   0x1406b3a80  dialog binding entry check through the native helpers
//   0x1406b41e0  dialog clock update
//   0x1406b4290  dialog registry erase (map<uint64_t, 0xe0 node>)
// Landing pads reproduced with RAII guards in the original order: the
// exception object is freed when its constructor throws, the particle/dialog
// busy flags are cleared where the original clears them, partially built
// strings/vectors are destroyed.
// Layouts: ../../include_pending/batch_418_types.hpp.
#include <cstdint>
#include <cstring>

#include <emmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_418_types.hpp"

using gt::dialogs::b418::DialogAnimOptions;
using gt::dialogs::b418::DialogBindEntry;
using gt::dialogs::b418::DialogModel;
using gt::dialogs::b418::DialogNode;
using gt::dialogs::b418::DialogRect;
using gt::dialogs::b418::DialogRowElement;
using gt::dialogs::b418::DialogTimer;
using gt::dialogs::b418::DialogTimerSample;
using gt::dialogs::b418::ParticleModel;
using gt::dialogs::b418::ParticleStepParams;
using gt::dialogs::b418::RbNode;
using gt::dialogs::b418::SceneLambdaCapture;
using gt::dialogs::b418::Str;
using gt::dialogs::b418::StrVector;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140aa9170(void* self, const char* msg);                  // logic_error-derived ctor (typeinfo *0x140d06a50)
void sub_140aa92d0(void* self);                                   // its destructor
std::int64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_1400883a0(Str* s, const char* p, std::uint64_t n);       // string::_M_construct(p, n)
void sub_140acf650(Str* s);                                       // string::_M_dispose
bool sub_140076850(const Str* s, const char* lit);                // string == const char*
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (import thunk)
RbNode* sub_140aec260(RbNode* x);                                 // _Rb_tree_increment
RbNode* sub_140aec890(RbNode* z, RbNode* header);                 // _Rb_tree_rebalance_for_erase
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use (cold)

// original code
void sub_1406ab2e0(RbNode* root);                                 // particle map _M_erase
void sub_1406a84d0(ParticleModel* model, void* item, double dt, ParticleStepParams* params);
void sub_1406ae0e0(void* result, std::uint64_t a2, void* a3, std::uint64_t a4, std::uint64_t a5);
void sub_14015d8b0(StrVector* vec, Str* s);                       // vector<string>::emplace_back(string&&)
void sub_1400776c0(StrVector* vec);                               // vector<string>::~vector
void sub_140648050(void* result, void* src);
bool sub_140646770(void* a, void* b, std::uint64_t c, void* d, void* e);
bool sub_140647f20(void* a, void* b, std::uint64_t c, void* d, void* e);
}

namespace gt::dialogs {

namespace {

struct ExFreeGuard418 {
    void* p;
    ~ExFreeGuard418() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument418(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard418 g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError418(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard418 g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowLengthError418(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard418 g{ex};
    sub_140aa9170(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

inline std::uint32_t Load32(const char* p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
inline std::uint16_t Load16(const char* p) {
    std::uint16_t v;
    std::memcpy(&v, p, 2);
    return v;
}
inline std::uint64_t Load64(const char* p) {
    std::uint64_t v;
    std::memcpy(&v, p, 8);
    return v;
}
inline std::uint64_t Bits(double d) {
    std::uint64_t v;
    std::memcpy(&v, &d, 8);
    return v;
}
inline double FromBits(std::uint64_t v) {
    double d;
    std::memcpy(&d, &v, 8);
    return d;
}

// |x| <= DBL_MAX, false for NaN (ucomisd + jb).
inline bool Finite418(double x) {
    return __builtin_fabs(x) <= 1.7976931348623157e308;
}

// Clears the particle model busy flag while armed (landing pad 0x1406ab921).
struct ParticleBusyGuard {
    ParticleModel* m;
    ~ParticleBusyGuard() {
        if (m != nullptr) m->busy = 0;
    }
};

// Destroys the result vector while armed (landing pad 0x1406b2377).
struct VectorGuard418 {
    StrVector* v;
    ~VectorGuard418() {
        if (v != nullptr) sub_1400776c0(v);
    }
};

// Disposes the temporary scalar string while armed (landing pad 0x1406b23fc).
struct StrGuard418 {
    Str* s;
    ~StrGuard418() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Clone landing pad of the scene lambda managers (0x1406acc20).
struct SceneCloneGuard {
    SceneLambdaCapture* block;
    ~SceneCloneGuard() {
        if (block != nullptr) {
            if (block->ctrl != nullptr) sub_1400057b0(block->ctrl);
            sub_140af1ff0(block, 0x30);
        }
    }
};

inline std::uint64_t SceneManager(void** dest, void* const* source, int op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
        return 0;
    }
    if (op == 1) {
        *dest = *source;
        return 0;
    }
    if (op == 2) {
        SceneLambdaCapture* src = static_cast<SceneLambdaCapture*>(*source);
        SceneLambdaCapture* dst = static_cast<SceneLambdaCapture*>(sub_140af2030(0x30));
        std::memcpy(dst, src, 16);  // movdqu: object + ctrl
        void* ctrl = dst->ctrl;
        if (ctrl != nullptr) {
            std::int32_t old = __atomic_fetch_add(
                reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1, __ATOMIC_SEQ_CST);
            if (old == 0x7fffffff) __builtin_trap();
        }
        SceneCloneGuard guard{dst};
        dst->name.p = dst->name.buf;
        sub_1400883a0(&dst->name, src->name.p, src->name.n);
        guard.block = nullptr;
        *dest = dst;
        return 0;
    }
    if (op == 3) {
        SceneLambdaCapture* p = static_cast<SceneLambdaCapture*>(*dest);
        if (p != nullptr) {
            sub_140acf650(&p->name);
            if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
            sub_140af1ff0(p, 0x30);
        }
    }
    return 0;
}

inline std::uint64_t NodeKey(const RbNode* n) {
    return reinterpret_cast<const DialogNode*>(n)->key;
}

}  // namespace

// 0x1406ab6d0: advance the particle model to clock `now` in 60 Hz sub-steps.
void ParticleModel_Step(ParticleModel** self, std::int64_t now) {
    ParticleModel* m = *self;
    if (m->busy != 0) {
        ThrowLogicError418(GB_GP(const char, 0x140c98dd0));  // "particle model is not reentrant"
    }
    m->busy = 1;
    ParticleBusyGuard busy{m};
    if (now < 0) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c98e68));  // "particle world/clock exceeds signed range"
    }
    if (m->clock_state != 1) {
        sub_1406ab2e0(m->header.parent);
        m->header.parent = nullptr;
        m->header.left = &m->header;
        m->header.right = &m->header;
        m->count = 0;
    } else {
        std::uint64_t last = m->last_clock;
        std::uint64_t unow = static_cast<std::uint64_t>(now);
        if (unow < last) {
            ThrowInvalidArgument418(GB_GP(const char, 0x140c98e98));  // "particle clock moved backwards"
        }
        std::uint64_t delta = unow - last;
        if (delta > 0x64) m->overrun_count = m->overrun_count + 1;
        if (delta > 0x64) delta = 0x64;
        double t = static_cast<double>(static_cast<std::int64_t>(delta)) / 1000.0;
        double x = 60.0 * t;
        std::int64_t n;
        if (__builtin_fabs(x) < 4503599627370496.0) {
            // inlined ceil(): trunc, +1.0 when x > trunc, sign of x OR-ed in
            std::int64_t tr = _mm_cvttsd_si64(_mm_set_sd(x));
            double d = static_cast<double>(tr);
            double add = !(x <= d) ? 1.0 : 0.0;
            double c = FromBits(Bits(d + add) | (Bits(x) & 0x8000000000000000ull));
            n = _mm_cvttsd_si64(_mm_set_sd(c));
        } else {
            n = _mm_cvttsd_si64(_mm_set_sd(x));
        }
        std::int32_t steps = static_cast<std::int32_t>(n);
        if (steps != 0) {
            ParticleStepParams params;
            if (m->source != nullptr) {
                const char* src = static_cast<const char*>(*m->source) + 0x18;
                std::memcpy(&params, src, sizeof(params));
            } else {
                std::memset(&params, 0, sizeof(params));
                params.value_38 = 1.0;
            }
            RbNode* hdr = &m->header;
            std::uint32_t usteps = static_cast<std::uint32_t>(steps);
            std::int32_t i = 0;
            do {
                RbNode* node = m->header.left;
                if (node == hdr) break;
                double dt = t / static_cast<double>(static_cast<std::int64_t>(usteps));
                do {
                    sub_1406a84d0(m, reinterpret_cast<char*>(node) + 0x28, dt, &params);
                    node = sub_140aec260(node);
                } while (hdr != node);
                ++i;
            } while (i != steps);
        }
    }
    busy.m = nullptr;
    m->clock_state = 1;
    m->last_clock = static_cast<std::uint64_t>(now);
    m->busy = 0;
}

// 0x1406ab9f0: dialog package must be 1..128 bytes, contain '.', and only
// [A-Za-z0-9._-] style characters.  Returns the end pointer (rax).
const char* DialogPackage_Validate(const Str* package) {
    std::uint64_t len = package->n;
    if (len == 0 || len > 0x80 || sub_140a3ad40(package, '.', 0) == -1) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c98eb8));  // "dialog registration requires a qualified package"
    }
    const char* c = package->p;
    const char* end = c + len;
    do {
        std::uint32_t ch = static_cast<unsigned char>(*c);
        if (static_cast<std::uint8_t>((ch & 0xffffffdfu) - 0x41u) > 0x19u) {
            std::uint8_t d = static_cast<std::uint8_t>(ch - 0x2du);
            if (d > 0x32u || ((0xfffbffffffffe004ull >> d) & 1u) != 0) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c98ef0));  // "dialog package contains an invalid character"
            }
        }
        ++c;
    } while (end != c);
    return c;
}

// 0x1406abae0: 1..64 characters, each a-z or one of the bitset characters
// in [45, 95] (0x43ffffff01ffb >> (c - 45)).
bool DialogIdentifier_IsValid(const Str* s) {
    std::uint64_t len = s->n;
    if (len == 0 || len > 0x40) return false;
    const char* p = s->p;
    const char* end = p + len;
    for (; p != end; ++p) {
        signed char c = static_cast<signed char>(*p);
        if (c > 0x5f) {
            if (static_cast<std::uint8_t>(c - 0x61) > 0x19u) break;
        } else {
            if (c <= 0x2c) break;
            std::uint32_t bit = static_cast<std::uint32_t>(static_cast<unsigned char>(c)) - 0x2du;
            if (((0x43ffffff01ffbull >> bit) & 1u) == 0) break;
        }
    }
    return end == p;
}

// 0x1406abce0: validate opening/closing animation options.
void DialogAnimOptions_Validate(const DialogAnimOptions* o) {
    if (o->has_opening != 0) {
        const Str* mode = &o->opening_mode;
        std::uint64_t len = o->opening_mode.n;
        bool bad;
        if (len == 6) {
            const char* s = o->opening_mode.p;
            if ((Load32(s) == 0x6e756f62u && Load16(s + 4) == 0x6563u) ||       // "bounce"
                (Load32(s) == 0x656e696cu && Load16(s + 4) == 0x7261u) ||       // "linear"
                sub_140076850(mode, GB_GP(const char, 0x140c98f2b)) ||         // "smooth"
                sub_140076850(mode, GB_GP(const char, 0x140c98f32)) ||         // "ease_out"
                sub_140076850(mode, GB_GP(const char, 0x140c98f3b))) {         // "none"
                bad = static_cast<std::uint32_t>(o->opening_ms - 0x50) > 0xb68u;
            } else {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c98f40));  // "unknown dialog opening mode"
            }
        } else {
            if (!sub_140076850(mode, GB_GP(const char, 0x140c98f2b)) &&
                !sub_140076850(mode, GB_GP(const char, 0x140c98f32)) &&
                !sub_140076850(mode, GB_GP(const char, 0x140c98f3b))) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c98f40));  // "unknown dialog opening mode"
            }
            if (len == 4 && Load32(o->opening_mode.p) == 0x656e6f6eu) {  // "none"
                bad = o->opening_ms != 0;
            } else {
                bad = static_cast<std::uint32_t>(o->opening_ms - 0x50) > 0xb68u;
            }
        }
        if (bad) {
            ThrowInvalidArgument418(GB_GP(const char, 0x140c98f60));  // "dialog opening duration must be80..3000ms, ..."
        }
    } else {
        if (!(o->opening_ms == 1000 && o->opening_mode.n == 6 && Load32(o->opening_mode.p) == 0x6e756f62u &&
              Load16(o->opening_mode.p + 4) == 0x6563u)) {
            ThrowInvalidArgument418(GB_GP(const char, 0x140c98fa0));  // "dialog opening duration requires an opening mode"
        }
    }

    if (o->has_closing != 0) {
        const Str* mode = &o->closing_mode;
        std::uint64_t len = o->closing_mode.n;
        bool bad;
        if (len == 6) {
            const char* s = o->closing_mode.p;
            if ((Load32(s) == 0x656e696cu && Load16(s + 4) == 0x7261u) ||       // "linear"
                (Load32(s) == 0x6f6f6d73u && Load16(s + 4) == 0x6874u) ||       // "smooth"
                sub_140076850(mode, GB_GP(const char, 0x140c98fd1)) ||         // "ease_in"
                sub_140076850(mode, GB_GP(const char, 0x140c98f3b))) {         // "none"
                bad = static_cast<std::uint32_t>(o->closing_ms - 0x50) > 0xb68u;
            } else {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c98fd9));  // "unknown dialog closing mode"
            }
        } else {
            if (!sub_140076850(mode, GB_GP(const char, 0x140c98fd1)) &&
                !sub_140076850(mode, GB_GP(const char, 0x140c98f3b))) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c98fd9));  // "unknown dialog closing mode"
            }
            if (len == 4 && Load32(o->closing_mode.p) == 0x656e6f6eu) {  // "none"
                bad = o->closing_ms != 0;
            } else {
                bad = static_cast<std::uint32_t>(o->closing_ms - 0x50) > 0xb68u;
            }
        }
        if (bad) {
            ThrowInvalidArgument418(GB_GP(const char, 0x140c98ff8));  // "dialog closing duration must be80..3000ms, ..."
        }
    } else {
        if (!(o->closing_ms == 500 && o->closing_mode.n == 7 && Load32(o->closing_mode.p) == 0x65736165u &&
              Load32(o->closing_mode.p + 3) == 0x6e695f65u)) {  // "ease_in"
            ThrowInvalidArgument418(GB_GP(const char, 0x140c99038));  // "dialog closing duration requires a closing mode"
        }
    }
}

// MakeClientLuaSceneBindings lambda managers (typeinfo from the original).
// 0x1406acb10: lambda(std::string_view, unsigned long long, gt::lua::Value const&)#1
std::uint64_t SceneBindings_Lambda_SetValue_Manager(void** d, void* const* s, int op) {
    return SceneManager(d, s, op, GB_GP(void, 0x140c99860));
}
// 0x1406acc50: lambda(unsigned long long)#1
std::uint64_t SceneBindings_Lambda_Handle_Manager(void** d, void* const* s, int op) {
    return SceneManager(d, s, op, GB_GP(void, 0x140c99850));
}
// 0x1406acd90: lambda(void)#1
std::uint64_t SceneBindings_Lambda_Void_Manager(void** d, void* const* s, int op) {
    return SceneManager(d, s, op, GB_GP(void, 0x140c99840));
}

// 0x1406b18e0: copies the 16-byte third argument and forwards to 0x1406ae0e0.
void* Forward_1406ae0e0(void* result, const std::uint64_t* a2, const __m128i* a3, const std::uint64_t* a4,
                        std::uint64_t a5) {
    __m128i tmp = _mm_loadu_si128(a3);
    sub_1406ae0e0(result, *a2, &tmp, *a4, a5);
    return result;
}

// 0x1406b1920: replace the particle source (shared_ptr move-assign); a new
// source clears the particle map.
void ParticleModel_SetSource(ParticleModel** self, std::uint64_t* src_pair) {
    ParticleModel* m = *self;
    if (m->busy != 0) {
        ThrowLogicError418(GB_GP(const char, 0x140c98dd0));  // "particle model is not reentrant"
    }
    if (src_pair[0] == reinterpret_cast<std::uint64_t>(m->source)) return;
    sub_1406ab2e0(m->header.parent);
    m->header.parent = nullptr;
    m->header.left = &m->header;
    m->header.right = &m->header;
    m->count = 0;
    ParticleModel* m2 = *self;
    std::uint64_t first = src_pair[0];
    std::uint64_t second = src_pair[1];
    src_pair[0] = 0;
    src_pair[1] = 0;
    void* old = m2->source_ctrl;
    m2->source = reinterpret_cast<void**>(first);
    m2->source_ctrl = reinterpret_cast<void*>(second);
    if (old == nullptr) return;
    std::uint64_t* counts = reinterpret_cast<std::uint64_t*>(static_cast<char*>(old) + 8);
    if (*counts == 0x100000001ull) {
        *counts = 0;
        GB_VCALL(void(void*), old, 0x10)(old);  // _M_dispose
        GB_VCALL(void(void*), old, 0x18)(old);  // _M_destroy
        return;
    }
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(counts), 1, __ATOMIC_SEQ_CST) == 0) {
        sub_140077ce0(old);
    }
}

// 0x1406b1a80: sample a "progress"/"countdown" dialog timer at `now`.
void DialogTimer_Sample(DialogTimerSample* out, const DialogTimer* t, std::uint64_t now) {
    std::uint64_t len = t->kind.n;
    bool kind_ok;
    if (len == 8) {
        kind_ok = Load64(t->kind.p) == 0x73736572676f7270ull;  // "progress"
    } else if (len == 9) {
        kind_ok = Load64(t->kind.p) == 0x776f64746e756f63ull && t->kind.p[8] == 'n';  // "countdown"
    } else {
        kind_ok = false;
    }
    std::int32_t total = 0;
    std::uint32_t remaining = 0;
    if (kind_ok) {
        total = t->total_ms;
        remaining = t->remaining_ms;
        kind_ok = static_cast<std::uint32_t>(total - 1) <= 0x493dfu &&
                  static_cast<std::uint32_t>(total) >= remaining && t->value_158 == 0 && t->value_15c == 0;
    }
    if (!kind_ok) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c999f0));  // "dialog timer sampling requires resolved valid timing"
    }
    std::memset(reinterpret_cast<char*>(out) + 4, 0, 8);
    std::memset(reinterpret_cast<char*>(out) + 0xc, 0, 4);
    std::uint32_t left;
    if (now < static_cast<std::uint64_t>(remaining)) {
        left = remaining - static_cast<std::uint32_t>(now);
        out->remaining = left;
    } else {
        out->remaining = 0;
        if (remaining == 0) {
            out->progress = 1.0;
            return;
        }
        left = 0;  // edx still holds the zero value of +0x15c
    }
    double v = 1.0 - static_cast<double>(static_cast<std::int64_t>(left)) / static_cast<double>(total);
    out->progress = (v < 0.99) ? v : 0.99;
}

// 0x1406b1be0: dialog scale for a viewport: min(w, h) / 768, clamped.
double DialogViewport_Scale(double w, double h) {
    if (!Finite418(w) || !Finite418(h) || 0.0 >= w || 0.0 >= h) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c99a28));  // "dialog viewport dimensions must be finite and positive"
    }
    double m = (h < w) ? h : w;  // minsd h, w
    m = m / 768.0;
    if (3.0 > m) {
        return (m > 0.5) ? m : 0.5;  // maxsd m, 0.5
    }
    return 3.0;
}

// 0x1406b1ca0: native row element rectangle; "image"/"image_button"
// elements with fit "contain" keep the content aspect ratio.
DialogRect* DialogRow_ElementRect(DialogRect* out, double aspect, const DialogRowElement* e, double w, double h,
                                  double content_w, double content_h, double unit) {
    if (!Finite418(w) || !Finite418(h) || 0.0 >= w || 0.0 >= h || !Finite418(unit) || 0.0 >= unit) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c99a60));  // "dialog native row dimensions must be finite and positive"
    }
    double rw;
    if (aspect > 0.0) {
        double t = aspect * unit;
        rw = (t < w) ? t : w;
    } else {
        rw = w;
    }
    double x = (w - rw) * 0.5;
    double ox = e->rel_x * rw;
    double ew = rw * e->rel_w;
    x = x + ox;
    double y = e->rel_y * h;
    double eh = h * e->rel_h;
    out->x = x;
    out->y = y;
    out->w = ew;
    out->h = eh;

    std::uint64_t klen = e->kind.n;
    if (klen == 5) {
        if (Load32(e->kind.p) != 0x67616d69u || e->kind.p[4] != 'e') return out;  // "image"
    } else if (klen == 12) {
        if (Load64(e->kind.p) != 0x75625f6567616d69ull || Load32(e->kind.p + 8) != 0x6e6f7474u) return out;
    } else {
        return out;
    }
    if (e->fit.n != 7) return out;
    if (Load32(e->fit.p) != 0x746e6f63u || Load32(e->fit.p + 3) != 0x6e696174u) return out;  // "contain"
    if (!Finite418(content_w) || !Finite418(content_h) || 0.0 >= content_w || 0.0 >= content_h) return out;
    double sh = eh / content_h;
    double sw = ew / content_w;
    double s = (sh < sw) ? sh : sw;  // minsd sh, sw
    double nw = content_w * s;
    double nh = content_h * s;
    out->w = nw;
    out->h = nh;
    double nx = (ew - nw) * 0.5;
    double ny = (eh - nh) * 0.5;
    out->x = nx + x;
    out->y = ny + y;
    return out;
}

// 0x1406b1f10: native row element rectangle using the row's width factor (+0xa8).
DialogRect* DialogRow_ElementRect2(DialogRect* out, const void* row, const DialogRowElement* e, double w, double h,
                                   double unit) {
    if (!Finite418(w) || !Finite418(h) || 0.0 >= w || 0.0 >= h || !Finite418(unit) || 0.0 >= unit) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c99a60));  // "dialog native row dimensions must be finite and positive"
    }
    double f = GB_FIELD(const double, row, 0xa8);
    double rw;
    if (f > 0.0) {
        double t = unit * f;
        rw = (t < w) ? t : w;
    } else {
        rw = w;
    }
    double ew = e->rel_w * rw;
    double x = (w - rw) * 0.5;
    double eh = e->rel_h * h;
    double ox = rw * e->rel_x;
    double y = h * e->rel_y;
    x = x + ox;
    out->w = ew;
    out->h = eh;
    out->x = x;
    out->y = y;
    return out;
}

// 0x1406b2050: split dialog text into one std::string per UTF-8 scalar,
// rejecting controls, '`' markup, overlong/surrogate/C1 scalars.
StrVector* DialogText_SplitScalars(StrVector* out, const Str* text) {
    std::uint64_t size = text->n;
    if (size > 0x200) {
        ThrowLengthError418(GB_GP(const char, 0x140c99ab4));  // "dialog text exceeds 512 bytes"
    }
    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    if (size == 0) return out;
    VectorGuard418 vguard{out};
    std::uint64_t i = 0;
    do {
        const char* base = text->p;
        const char* c = base + i;
        std::uint32_t b = static_cast<unsigned char>(*c);
        std::uint64_t len;
        Str tmp;
        std::uint64_t count;
        if ((b & 0x80u) == 0) {
            std::uint8_t lb = static_cast<std::uint8_t>(b);
            if (lb <= 0x1f || lb == 0x7f || lb == 0x60) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c99ad8));  // "dialog text cannot contain controls or native color markup"
            }
            tmp.p = tmp.buf;
            len = 1;
            tmp.buf[0] = *c;
            count = 1;
        } else {
            bool four = false, three = false, two = false;
            std::uint32_t cp;
            if (static_cast<std::uint8_t>(b + 0x3e) <= 0x1d) {
                two = true;
                cp = b & 0x1f;
                len = 2;
            } else if (static_cast<std::uint8_t>(b + 0x20) <= 0xf) {
                three = true;
                cp = b & 0xf;
                len = 3;
            } else if (static_cast<std::uint8_t>(b + 0x10) <= 4) {
                four = true;
                cp = b & 7;
                len = 4;
            } else {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c99b18));  // "dialog text requires valid UTF-8"
            }
            if (size < len + i) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c99b39));  // "truncated dialog UTF-8"
            }
            std::uint32_t c1 = static_cast<unsigned char>(base[i + 1]);
            if (static_cast<std::uint8_t>(c1 & 0xc0u) != 0x80) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c99b50));  // "invalid dialog UTF-8 continuation"
            }
            cp = (c1 & 0x3f) | (cp << 6);
            if (len != 2) {
                std::uint32_t c2 = static_cast<unsigned char>(base[i + 2]);
                if (static_cast<std::uint8_t>(c2 & 0xc0u) != 0x80) {
                    ThrowInvalidArgument418(GB_GP(const char, 0x140c99b50));
                }
                cp = (cp << 6) | (c2 & 0x3f);
                if (len == 4) {
                    std::uint32_t c3 = static_cast<unsigned char>(base[i + 3]);
                    if (static_cast<std::uint8_t>(c3 & 0xc0u) != 0x80) {
                        ThrowInvalidArgument418(GB_GP(const char, 0x140c99b50));
                    }
                    cp = (cp << 6) | (c3 & 0x3f);
                }
            }
            if ((cp <= 0x7f && two) || (cp <= 0x7ff && three) || (cp <= 0xffff && four) || cp > 0x10ffff ||
                cp - 0xd800u <= 0x7ff || cp - 0x80u <= 0x1f) {
                ThrowInvalidArgument418(GB_GP(const char, 0x140c99b78));  // "invalid or control dialog Unicode scalar"
            }
            tmp.p = tmp.buf;
            std::uint64_t rem = size - i;
            count = (rem > len) ? len : rem;
            if (count == 1) {
                tmp.buf[0] = *c;
            } else {
                std::uint32_t n32 = static_cast<std::uint32_t>(count);
                for (std::uint32_t k = 0; k < n32; ++k) tmp.buf[k] = c[k];
            }
        }
        tmp.buf[count] = 0;
        tmp.n = count;
        {
            StrGuard418 sguard{&tmp};
            sub_14015d8b0(out, &tmp);
            sguard.s = nullptr;
        }
        if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
        size = text->n;
        i += len;
    } while (i < size);
    vguard.v = nullptr;
    return out;
}

// 0x1406b3a20
void DialogModel_CheckNotBusy(bool busy) {
    if (busy) {
        ThrowLogicError418(GB_GP(const char, 0x140c9a1fb));  // "dialog model is not reentrant"
    }
}

// 0x1406b3a80: every binding entry of `obj` (vector at +0x148, 24-byte
// elements) must be accepted by the native helper of `self`+0xf8.
bool DialogBindings_Check(void* self, void* obj) {
    DialogBindEntry* first = GB_FIELD(DialogBindEntry*, obj, 0x148);
    if (GB_FIELD(DialogBindEntry*, obj, 0x150) == first) return true;
    void* native = GB_FIELD(void*, self, 0xf8);
    if (native == nullptr || GB_FIELD(std::uint64_t, obj, 0x160) == 0) return false;
    alignas(16) unsigned char state[0xc0];
    sub_140648050(state, native);
    std::uint64_t stamp;
    std::memcpy(&stamp, state + 0x70, 8);
    if (stamp != GB_FIELD(std::uint64_t, obj, 0x160)) return false;
    DialogBindEntry* it = GB_FIELD(DialogBindEntry*, obj, 0x148);
    DialogBindEntry* end = GB_FIELD(DialogBindEntry*, obj, 0x150);
    void* key = static_cast<char*>(obj) + 0x10;
    unsigned char scratch[4];
    for (; it != end; ++it) {
        void* n = GB_FIELD(void*, self, 0xf8);
        bool ok;
        if (it->flag_10 != 0) {
            ok = sub_140646770(n, key, it->value_08, scratch, state);
        } else {
            ok = sub_140647f20(n, key, it->value_08, nullptr, state);
        }
        if (!ok) return false;
    }
    return true;
}

// 0x1406b41e0: monotonic, non-negative dialog clock update.  Returns the model (rax).
DialogModel* DialogModel_SetClock(DialogModel** self, std::int64_t clock) {
    DialogModel* m = *self;
    if (m->busy != 0) {
        ThrowLogicError418(GB_GP(const char, 0x140c9a1fb));  // "dialog model is not reentrant"
    }
    if (static_cast<std::uint64_t>(clock) < m->clock || clock < 0) {
        ThrowInvalidArgument418(GB_GP(const char, 0x140c9a220));  // "dialog clock must be monotonic and signed"
    }
    m->clock = static_cast<std::uint64_t>(clock);
    return m;
}

// 0x1406b4290: erase the dialog registered under (key, package).
std::uint32_t DialogModel_Erase(DialogModel** self, const Str* package, std::uint64_t key) {
    DialogModel* m = *self;
    std::uint32_t was_busy = m->busy;
    if (static_cast<std::uint8_t>(was_busy) != 0) {
        ThrowLogicError418(GB_GP(const char, 0x140c9a1fb));  // "dialog model is not reentrant"
    }
    RbNode* hdr = &m->header;
    m->busy = 1;
    RbNode* y = hdr;
    for (RbNode* x = m->header.parent; x != nullptr;) {
        if (NodeKey(x) < key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    if (hdr == y || key < NodeKey(y)) {
        m->busy = 0;
        return was_busy;
    }
    DialogNode* node = reinterpret_cast<DialogNode*>(y);
    std::uint64_t n = node->package.n;
    if (n != package->n || (n != 0 && sub_1409e1468(node->package.p, package->p, n) != 0)) {
        m->busy = 0;
        return was_busy;
    }
    DialogNode* z = reinterpret_cast<DialogNode*>(sub_140aec890(y, hdr));
    if (z->str_78.p != z->str_78.buf) sub_140af1ff0(z->str_78.p, z->str_78.cap + 1);
    if (z->str_58.p != z->str_58.buf) sub_140af1ff0(z->str_58.p, z->str_58.cap + 1);
    if (z->package.p != z->package.buf) sub_140af1ff0(z->package.p, z->package.cap + 1);
    sub_140af1ff0(z, 0xe0);
    m->count = m->count - 1;
    m->busy = 0;
    return 1;
}

}  // namespace gt::dialogs

GB_HOOK(0x1406ab6d0, gt::dialogs::ParticleModel_Step)
GB_HOOK(0x1406ab9f0, gt::dialogs::DialogPackage_Validate)
GB_HOOK(0x1406abae0, gt::dialogs::DialogIdentifier_IsValid)
GB_HOOK(0x1406abce0, gt::dialogs::DialogAnimOptions_Validate)
GB_HOOK(0x1406acb10, gt::dialogs::SceneBindings_Lambda_SetValue_Manager)
GB_HOOK(0x1406acc50, gt::dialogs::SceneBindings_Lambda_Handle_Manager)
GB_HOOK(0x1406acd90, gt::dialogs::SceneBindings_Lambda_Void_Manager)
GB_HOOK(0x1406b18e0, gt::dialogs::Forward_1406ae0e0)
GB_HOOK(0x1406b1920, gt::dialogs::ParticleModel_SetSource)
GB_HOOK(0x1406b1a80, gt::dialogs::DialogTimer_Sample)
GB_HOOK(0x1406b1be0, gt::dialogs::DialogViewport_Scale)
GB_HOOK(0x1406b1ca0, gt::dialogs::DialogRow_ElementRect)
GB_HOOK(0x1406b1f10, gt::dialogs::DialogRow_ElementRect2)
GB_HOOK(0x1406b2050, gt::dialogs::DialogText_SplitScalars)
GB_HOOK(0x1406b3a20, gt::dialogs::DialogModel_CheckNotBusy)
GB_HOOK(0x1406b3a80, gt::dialogs::DialogBindings_Check)
GB_HOOK(0x1406b41e0, gt::dialogs::DialogModel_SetClock)
GB_HOOK(0x1406b4290, gt::dialogs::DialogModel_Erase)
