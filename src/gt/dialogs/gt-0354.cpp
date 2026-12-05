// Batch gt-0354 (batch index 353): native-handoff dialog test helpers.
//
//   0x1405a03e0  inject a touch "down" at a screen position: updates the app
//                touch record (app+0x9b8), then sends "OnInput" (key "pos2d")
//                to an entity with VariantList(float 0, vector2 pos, uint32 2).
//   0x1405a0980  inject a touch "up" for finger <idx>: resets the per-finger
//                record (app+0x9b8 + idx*0x28) and sends "OnInput" with
//                VariantList(float 1, vector2 pos, uint32 idx).
//   0x1405a0f00  closure: click the named element (position from
//                sub_1402ade20) with down+up and run sub_140597490.
//   0x1405a0f70  closure: same with SDL_Delay(3); throws runtime_error when
//                the selection counter did not advance by exactly one.
//   0x1405a1040  closure: opens the initial dialog via sub_14029f8f0; throws
//                runtime_error when it fails.
//   0x1405a10d0  builds the text-input handoff dialog string.
//   0x1405a1490  builds the navigate handoff dialog string.
//
// Skipped: 0x1405979f0 and 0x14059ed10 (very large self-test harness bodies,
// see the manifest).
//
// Translated from the disassembly (rebuild-asm chunk 1405979f0.asm), Hex-Rays
// used as a hint.  std::string temporaries are raw libstdc++ __cxx11 strings
// handled with the original out-of-line members; Variant/VariantList are the
// Proton layouts (see batch_353_types.hpp).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_353_types.hpp"

extern "C" {
char* sub_140008d50();                                              // app singleton accessor
void sub_140088ca0(void* sig, void* variant);                       // Variant onChanged signal
void sub_140622750(void* variant);                                  // Variant::~Variant
void sub_140ad2440(void* dst, const void* src);                     // basic_string::_M_assign
void sub_140acf650(gt::enet::RawString* s);                         // basic_string::_M_dispose
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* src, std::uint64_t n);  // _M_append
gt::enet::RawString* sub_140ad1580(gt::enet::RawString* s, std::uint64_t pos, const char* src);  // insert
void sub_140ad2260(gt::enet::RawString* s, std::uint64_t n);        // string::reserve
void sub_140001770(gt::enet::RawString* out, std::uint32_t value);  // std::to_string(unsigned)
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // std::string(const char*)
void sub_140077ea0(gt::enet::RawString* out, gt::enet::RawString* lhs,
                   gt::enet::RawString* rhs);                       // operator+(string&&, const string&)
[[noreturn]] void sub_140b99a30(const char* what);                  // __throw_length_error
void sub_1405ec030(void* ent, gt::enet::RawString* fn, void* vl, gt::enet::RawString* key);
void* sub_140af2120(std::uint64_t size);                            // __cxa_allocate_exception
void sub_140af2410(void* obj);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                   // std::runtime_error::runtime_error
void sub_140abd840(void* self);                                     // std::runtime_error::~runtime_error
void* sub_1402ade20(void* out_xy, void* dlg, void* name);           // element position
void sub_1405a03e0(void* ent, void* pos);                           // (this batch)
void sub_1405a0980(void* ent, void* pos, std::uint32_t idx);        // (this batch)
std::uint64_t sub_140597490(void* ent, void* dlg);
void sub_140297e00(void* dlg);
std::uint64_t sub_14029f8f0(void* dlg, void* text, void* arg, std::uint32_t a4, std::int32_t a5,
                            void* parent);
void SDL_Delay(std::uint32_t ms);
}

namespace gt::dialogs {

using gt::enet::RawString;

namespace {

constexpr std::uint64_t kMaxSize = 0x7ffffffffffffffeull;

#define Lit(VA) GB_GP(const char, VA)

// std::string local: storage starts as the SSO buffer, disposed with the
// original _M_dispose (also during unwinding).
struct LocalStr {
    RawString s;
    LocalStr() { s.p = s.buf; }
    ~LocalStr() { sub_140acf650(&s); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Inlined basic_string move constructor (from the reference returned by
// _M_append / insert); SSO case copies (len + 1) bytes, count truncated to
// 32 bits like the original `add ecx,1; rep movsb`.
inline void MoveFrom(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::memcpy(dst->buf, src->buf, static_cast<std::uint32_t>(src->n + 1));
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    std::uint64_t n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
    dst->n = n;
}

// _M_check_length(0, n, "basic_string::append") of append(const char*, n).
inline void CheckAppend(const RawString* s, std::uint64_t n) {
    if (kMaxSize - s->n < n) sub_140b99a30(Lit(0x140c87c82));  // "basic_string::append"
}

// std::string("set_dialog_live|1|\n") (inlined _M_construct via _M_create).
inline void ConstructDialogLive(RawString* s) {
    std::uint64_t len = 0x13;
    s->p = sub_140ad2550(s, &len, 0);
    s->cap = len;
    std::memcpy(s->p, "set_dialog_live|1|\n", 19);
    s->p[len] = 0;
    s->n = len;
}

// Proton Variant() as inlined by the original (string empty, no signal).
inline void InitVariant(VariantRaw353* v) {
    v->type = 0;
    v->pad_04 = 0;
    v->pvoid = nullptr;
    std::memset(v->var, 0, sizeof(v->var));
    v->str.p = v->str.buf;
    v->str.n = 0;
    v->str.buf[0] = 0;
    v->sig_on_changed = nullptr;
}

// Variant::operator= (Set): type, m_pVoid, m_var, m_string, then onChanged.
inline void AssignVariant(VariantRaw353* dst, const VariantRaw353* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->var, src->var, sizeof(dst->var));
    sub_140ad2440(&dst->str, &src->str);
    if (dst->sig_on_changed != nullptr)
        sub_140088ca0(GB_FIELD(void*, dst->sig_on_changed, 0x8), dst);
}

inline void DestroyList(VariantListRaw353* vl) {
    for (int i = 7; i >= 0; --i) sub_140622750(&vl->v[i]);
}

// VariantList(Variant(c), Variant(b), Variant(a)) then
// ent->CallFunctionRecursively-style dispatch sub_1405ec030(ent, "OnInput",
// &vl, "pos2d").  c: TYPE_FLOAT, b: TYPE_VECTOR2, a: TYPE_UINT32.
void SendOnInput(void* ent, VariantRaw353* a, VariantRaw353* b, VariantRaw353* c) {
    VariantListRaw353 vl;
    for (int i = 0; i < 8; ++i) InitVariant(&vl.v[i]);
    {
        // Landing pad while the list is filled: list (reverse), then a, b, c.
        struct FillGuard {
            VariantListRaw353* vl;
            VariantRaw353* a;
            VariantRaw353* b;
            VariantRaw353* c;
            bool armed;
            ~FillGuard() {
                if (!armed) return;
                DestroyList(vl);
                sub_140622750(a);
                sub_140622750(b);
                sub_140622750(c);
            }
        } g{&vl, a, b, c, true};
        AssignVariant(&vl.v[0], c);
        AssignVariant(&vl.v[1], b);
        AssignVariant(&vl.v[2], a);
        g.armed = false;
    }
    sub_140622750(a);
    sub_140622750(b);
    sub_140622750(c);

    struct ListGuard {
        VariantListRaw353* vl;
        ~ListGuard() { DestroyList(vl); }
    } gl{&vl};
    LocalStr key;
    LocalStr fn;
    std::memcpy(fn.s.buf, "OnInput", 8);
    std::memcpy(key.s.buf, "pos2d", 6);
    key.s.n = 5;
    fn.s.n = 7;
    sub_1405ec030(ent, &fn.s, &vl, &key.s);
}

inline void ThrowRuntimeError(const char* what) {
    struct ExceptionAllocGuard {
        void* obj;
        ~ExceptionAllocGuard() {
            if (obj != nullptr) sub_140af2410(obj);
        }
    };
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard ge{exc};
        sub_140abd5c0(exc, what);
        ge.obj = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), &sub_140abd840);  // typeinfo for std::runtime_error
}

}  // namespace

// 0x1405a03e0
void InjectTouchDown(void* ent, const float* pos) {
    char* touch = GB_FIELD(char*, sub_140008d50(), 0x9b8);
    GB_FIELD(std::uint16_t, touch, 0x50) = 0;
    std::uint64_t prev = GB_FIELD(std::uint64_t, touch, 0x54);
    std::memset(touch + 0x68, 0, 16);
    GB_FIELD(std::uint64_t, touch, 0x5c) = prev;
    float x = pos[0];
    float y = pos[1];
    GB_FIELD(std::uint8_t, touch, 0x52) = 1;
    GB_FIELD(float, touch, 0x54) = x;
    GB_FIELD(float, touch, 0x58) = y;

    VariantRaw353 a, b, c;
    InitVariant(&a);
    InitVariant(&b);
    InitVariant(&c);
    c.type = 1;  // float 0
    GB_FIELD(std::uint32_t, c.var, 0) = 0;
    b.type = 3;  // vector2 (x, y)
    GB_FIELD(float, b.var, 0) = x;
    GB_FIELD(float, b.var, 4) = y;
    a.type = 5;  // uint32 2
    GB_FIELD(std::uint32_t, a.var, 0) = 2;
    SendOnInput(ent, &a, &b, &c);
}
GB_HOOK(0x1405a03e0, gt::dialogs::InjectTouchDown)

// 0x1405a0980
void InjectTouchUp(void* ent, const std::uint64_t* pos, std::uint32_t idx) {
    char* app = sub_140008d50();
    char* rec = GB_FIELD(char*, app, 0x9b8) + static_cast<std::uint64_t>(idx) * 0x28;
    const float neg1 = GB_G(float, 0x140c87b1c);  // -1.0f
    GB_FIELD(std::uint8_t, rec, 0x2) = 0;
    GB_FIELD(float, rec, 0x4) = neg1;
    GB_FIELD(float, rec, 0x8) = neg1;
    GB_FIELD(float, rec, 0xc) = neg1;
    GB_FIELD(float, rec, 0x10) = neg1;

    VariantRaw353 a, b, c;
    InitVariant(&a);
    InitVariant(&b);
    InitVariant(&c);
    std::uint64_t xy = *pos;
    c.type = 1;  // float 1.0
    GB_FIELD(std::uint32_t, c.var, 0) = 0x3f800000u;
    b.type = 3;  // vector2 (raw 8 bytes)
    GB_FIELD(std::uint64_t, b.var, 0) = xy;
    a.type = 5;  // uint32 idx
    GB_FIELD(std::uint32_t, a.var, 0) = idx;
    SendOnInput(ent, &a, &b, &c);
}
GB_HOOK(0x1405a0980, gt::dialogs::InjectTouchUp)

// 0x1405a0f00: closure { dlg, Entity** target } (name)
std::uint64_t ClickElement(void** cl, void* name) {
    std::uint64_t pos;
    sub_1402ade20(&pos, cl[0], name);
    std::uint64_t tmp = pos;
    sub_1405a03e0(*static_cast<void**>(cl[1]), &tmp);
    tmp = pos;
    sub_1405a0980(*static_cast<void**>(cl[1]), &tmp, 2);
    return sub_140597490(*static_cast<void**>(cl[1]), cl[0]);
}
GB_HOOK(0x1405a0f00, gt::dialogs::ClickElement)

// 0x1405a0f70: closure { int* counter, dlg, name, Entity** target }
std::int32_t* ClickHandoffButton(void** cl) {
    std::int32_t expect = *static_cast<std::int32_t*>(cl[0]) + 1;
    std::uint64_t pos;
    sub_1402ade20(&pos, cl[1], cl[2]);
    std::uint64_t tmp = pos;
    sub_1405a03e0(*static_cast<void**>(cl[3]), &tmp);
    tmp = pos;
    sub_1405a0980(*static_cast<void**>(cl[3]), &tmp, 2);
    SDL_Delay(3);
    sub_140597490(*static_cast<void**>(cl[3]), cl[1]);
    std::int32_t* counter = static_cast<std::int32_t*>(cl[0]);
    if (*counter != expect)
        ThrowRuntimeError(Lit(0x140c87c00));  // "the native handoff button delivered one SDK selection"
    return counter;
}
GB_HOOK(0x1405a0f70, gt::dialogs::ClickHandoffButton)

// 0x1405a1040: closure { dlg, text, arg, Entity** parent }
std::uint64_t OpenInitialHandoffDialog(void** cl) {
    sub_140297e00(cl[0]);
    std::uint64_t r = sub_14029f8f0(cl[0], cl[1], cl[2], 0, 0, *static_cast<void**>(cl[3]));
    if (static_cast<std::uint8_t>(r) == 0)
        ThrowRuntimeError(Lit(0x140c87c38));  // "initial native handoff dialog opens"
    return r;
}
GB_HOOK(0x1405a1040, gt::dialogs::OpenInitialHandoffDialog)

// 0x1405a10d0: "set_dialog_live|1|\n" + (fade ? transition : "") +
// "add_text_input|value|Value|Initial|12|\nend_dialog|" + name +
// "|Cancel||\nadd_quick_exit|\n"
RawString* BuildTextInputHandoffDialog(RawString* out, const char* name, std::uint8_t fade) {
    const char* trans = Lit(0x140c87c81);  // ""
    if (fade != 0) trans = Lit(0x140c87c60);  // "set_dialog_transition|fade|200|\n"
    LocalStr s0;
    ConstructDialogLive(&s0.s);
    std::uint64_t n = std::strlen(trans);
    CheckAppend(&s0.s, n);
    RawString* r = sub_140ad2390(&s0.s, trans, n);
    LocalStr s1;
    MoveFrom(&s1.s, r);
    CheckAppend(&s1.s, 50);
    r = sub_140ad2390(&s1.s, Lit(0x140c87c98), 50);  // "add_text_input|value|Value|Initial|12|\nend_dialog|"
    LocalStr s2;
    MoveFrom(&s2.s, r);
    n = std::strlen(name);
    CheckAppend(&s2.s, n);
    r = sub_140ad2390(&s2.s, name, n);
    LocalStr s3;
    MoveFrom(&s3.s, r);
    CheckAppend(&s3.s, 26);
    r = sub_140ad2390(&s3.s, Lit(0x140c87ccb), 26);  // "|Cancel||\nadd_quick_exit|\n"
    MoveFrom(out, r);
    return out;
}
GB_HOOK(0x1405a10d0, gt::dialogs::BuildTextInputHandoffDialog)

// 0x1405a1490: "set_dialog_live|1|\n"
//   [+ "set_dialog_transition|" + transition + "|" + to_string(ms) + "|\n"]
//   + prefix + "|\nadd_button|navigate|Navigate|noflags|\nend_dialog|" + name
//   + "|Cancel||\nadd_quick_exit|\n"
RawString* BuildNavigateHandoffDialog(RawString* out, const char* name, const char* prefix,
                                      const char* transition, std::uint32_t ms) {
    LocalStr s0;
    ConstructDialogLive(&s0.s);
    if (*transition != 0) {
        LocalStr num;
        sub_140001770(&num.s, ms);
        LocalStr t1;
        char alloc;
        sub_140075c40(&t1.s, transition, &alloc);
        RawString* r = sub_140ad1580(&t1.s, 0, Lit(0x140c87ce6));  // "set_dialog_transition|"
        LocalStr t2;
        MoveFrom(&t2.s, r);
        CheckAppend(&t2.s, 1);
        r = sub_140ad2390(&t2.s, Lit(0x140c87cfd), 1);  // "|"
        LocalStr t3;
        MoveFrom(&t3.s, r);
        LocalStr t4;
        sub_140077ea0(&t4.s, &t3.s, &num.s);
        CheckAppend(&t4.s, 2);
        r = sub_140ad2390(&t4.s, Lit(0x140c87cff), 2);  // "|\n"
        LocalStr t5;
        MoveFrom(&t5.s, r);
        CheckAppend(&s0.s, t5.s.n);
        sub_140ad2390(&s0.s, t5.s.p, t5.s.n);
    }
    std::uint64_t len0 = s0.s.n;
    const char* p0 = s0.s.p;
    std::uint64_t plen = std::strlen(prefix);
    LocalStr s1;
    s1.s.buf[0] = 0;
    s1.s.n = 0;
    sub_140ad2260(&s1.s, len0 + plen);
    CheckAppend(&s1.s, len0);
    sub_140ad2390(&s1.s, p0, len0);
    CheckAppend(&s1.s, plen);
    sub_140ad2390(&s1.s, prefix, plen);
    CheckAppend(&s1.s, 51);
    RawString* r = sub_140ad2390(&s1.s, Lit(0x140c87d08), 51);  // "|\nadd_button|navigate|Navigate|noflags|\nend_dialog|"
    LocalStr s2;
    MoveFrom(&s2.s, r);
    std::uint64_t n = std::strlen(name);
    CheckAppend(&s2.s, n);
    r = sub_140ad2390(&s2.s, name, n);
    LocalStr s3;
    MoveFrom(&s3.s, r);
    CheckAppend(&s3.s, 26);
    r = sub_140ad2390(&s3.s, Lit(0x140c87ccb), 26);  // "|Cancel||\nadd_quick_exit|\n"
    MoveFrom(out, r);
    return out;
}
GB_HOOK(0x1405a1490, gt::dialogs::BuildNavigateHandoffDialog)

}  // namespace gt::dialogs
