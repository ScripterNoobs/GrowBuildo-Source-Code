// Batch gt-0425 (index 424), dialog part: gt::lua::MakeClientLuaDialogBindings
// (std::shared_ptr<gt::ClientLuaDialog>, std::string) and the Lua dialog
// component parser, 0x1406d6ee0..0x1406d88a8.
//
// Translated from the disassembly (out/cache/text.dis) with the ida-full
// Hex-Rays output as a hint.
//   0x1406d6ee0  _M_invoke of lambda(std::string_view, unsigned long long,
//                gt::lua::Value const&)#1 -> 0x1406d1bf0 (struct return)
//   0x1406d6f20  std::function factory of the component-parser lambda
//                (0x38-byte heap functor, manager 0x1406c8810, invoker 0x1406d88a0)
//   0x1406d6ff0  MakeClientLuaDialogBindings: three std::function objects
//   0x1406d7a20/0x1406d7b60/0x1406d7ca0  _M_manager of the three lambdas
//   0x1406d7de0  component parser: set_dialog_live / set_dialog_transition /
//                generic component with row/primitive/content budgets, the
//                whole body inside catch (const std::exception&) that records
//                "Lua dialog component rejected: <what>" (at most 8 entries)
//   0x1406d88a0  _M_invoke of the parser lambda (tail call of 0x1406d7de0)
// Not converted: 0x1406d1bf0 (see manifest).
// Landing pads are reproduced with staged RAII guards in the order of the
// original pads.  Layouts: ../../include_pending/batch_424_types.hpp.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_424_types.hpp"

// catch (const std::exception&): COMDAT replica of the __class_type_info vtable whose
// slots point at the ORIGINAL members (same as src/gt/ui/gt-0075.cpp); type_info
// equality is by name, so this matches the original std::exception typeinfo.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

using gt::b424::ComponentParserCapture;
using gt::b424::ComponentSpec;
using gt::b424::DialogBindings;
using gt::b424::DialogCommand;
using gt::b424::DialogComponent;
using gt::b424::DialogLambdaCapture;
using gt::b424::FnManager;
using gt::b424::StdFunction;
using gt::b424::Str;
using gt::b424::StrVector;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa9170(void* self, const char* msg);                  // std::length_error(const char*)
void sub_140aa92d0(void* self);                                   // ~length_error
std::int64_t sub_140a3ad40(const Str* s, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_1400883a0(Str* s, const char* p, std::uint64_t n);       // string::_M_construct(p, n)
void sub_140088440(Str* s, const char* b, const char* e, int tag);  // string::_M_construct(b, e)
void sub_140075c40(Str* s, const char* lit, void* alloc);         // string(const char*, const allocator&)
void sub_140acf650(Str* s);                                       // string::_M_dispose
bool sub_140076850(const Str* s, const char* lit);                // string == const char*
Str* sub_140ad1580(Str* s, std::uint64_t pos, const char* lit);   // string::insert(pos, const char*)
void sub_140ad27c0(Str* dst, Str* src);                           // string(string&&)
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release
void sub_14015d8b0(StrVector* vec, Str* s);                       // vector<string>::emplace_back(string&&)
void sub_1400776c0(StrVector* vec);                               // vector<string>::~vector
void sub_140088230(StrVector* vec, void* init_list, void* alloc); // vector<string>(initializer_list)

// original code
void sub_1406d1bf0(void* result, DialogLambdaCapture* cap, Str* package, void* sv, std::uint64_t id,
                   const void* value);
void sub_140632440(DialogBindings* b);                            // ~DialogBindings (three std::function)
bool sub_1406c3030(void* dialog, DialogCommand* cmd, StrVector* args, ComponentSpec* spec);
void sub_1406c8ec0(void* out, DialogComponent* comp);             // append component
void sub_140290fc0(DialogComponent* comp);                        // ~DialogComponent
void sub_1402bbac0(void* vec);                                    // ~vector<0x220-byte element>
void sub_14029aed0(ComponentSpec* spec);                          // ~ComponentSpec
void sub_1402ba080(StrVector* dst, StrVector* src);               // vector<string> copy-assign
bool sub_1406d7de0(ComponentParserCapture* cap, DialogCommand* cmd, void* out);
bool sub_1406d7a20(void* dest, const void* src, int op);
bool sub_1406d7b60(void* dest, const void* src, int op);
bool sub_1406d7ca0(void* dest, const void* src, int op);
bool sub_14071ac40(void* dest, const void* src, int op);
}

namespace gt::dialogs {

namespace {

struct ExFreeGuard424 {
    void* p;
    ~ExFreeGuard424() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument424(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard424 g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLengthError424(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard424 g{ex};
    sub_140aa9170(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

inline std::uint64_t Load64(const char* p) {
    std::uint64_t v;
    std::memcpy(&v, p, 8);
    return v;
}

inline void AddRefOrTrap(void* ctrl) {
    std::int32_t old = __atomic_fetch_add(
        reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1, __ATOMIC_SEQ_CST);
    if (old == 0x7fffffff) __builtin_trap();  // ud2
}

inline void DisposeInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Clone landing pad of the dialog lambda managers.
struct DialogCloneGuard {
    DialogLambdaCapture* block;
    ~DialogCloneGuard() {
        if (block != nullptr) {
            if (block->ctrl != nullptr) sub_1400057b0(block->ctrl);
            sub_140af1ff0(block, 0x30);
        }
    }
};

inline std::uint64_t DialogLambdaManager(void** dest, void* const* source, int op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
        return 0;
    }
    if (op == 1) {
        *dest = *source;
        return 0;
    }
    if (op == 2) {
        DialogLambdaCapture* src = static_cast<DialogLambdaCapture*>(*source);
        DialogLambdaCapture* dst = static_cast<DialogLambdaCapture*>(sub_140af2030(0x30));
        std::memcpy(dst, src, 16);  // movdqu: object + ctrl
        void* ctrl = dst->ctrl;
        if (ctrl != nullptr) AddRefOrTrap(ctrl);
        DialogCloneGuard guard{dst};
        dst->package.p = dst->package.buf;
        sub_1400883a0(&dst->package, src->package.p, src->package.n);
        guard.block = nullptr;
        *dest = dst;
        return 0;
    }
    if (op == 3) {
        DialogLambdaCapture* p = static_cast<DialogLambdaCapture*>(*dest);
        if (p != nullptr) {
            sub_140acf650(&p->package);
            if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
            sub_140af1ff0(p, 0x30);
        }
    }
    return 0;
}

// Releases a shared_ptr control block on unwind (ctrl may be null).
struct CtrlGuard {
    void* ctrl;
    ~CtrlGuard() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

struct StrDisposeGuard {
    Str* s;
    ~StrDisposeGuard() {
        if (s != nullptr) DisposeInline(s);
    }
};

struct BindingsGuard {
    DialogBindings* b;
    ~BindingsGuard() {
        if (b != nullptr) sub_140632440(b);
    }
};

// One binding of 0x1406d6ff0: shared_ptr copy + package copy moved into a 0x30-byte
// functor, then std::function move-assign into *slot.
void BuildBinding(StdFunction* slot, const void* const* model, const Str* package, FnManager manager,
                  void* invoker, bool check_empty_manager) {
    void* obj = const_cast<void*>(model[0]);
    void* ctrl = const_cast<void*>(model[1]);
    if (ctrl != nullptr) AddRefOrTrap(ctrl);
    CtrlGuard ctrl_guard{ctrl};
    Str tmp;
    tmp.p = tmp.buf;
    sub_1400883a0(&tmp, package->p, package->n);
    StrDisposeGuard tmp_guard{&tmp};
    DialogLambdaCapture* block = static_cast<DialogLambdaCapture*>(sub_140af2030(0x30));
    tmp_guard.s = nullptr;
    block->object = obj;
    block->ctrl = ctrl;
    ctrl_guard.ctrl = nullptr;  // moved into the functor
    block->package.p = block->package.buf;
    std::uint64_t n = tmp.n;
    if (tmp.p == tmp.buf) {
        std::memcpy(block->package.buf, tmp.buf, static_cast<std::uint32_t>(n + 1));
    } else {
        block->package.p = tmp.p;
        block->package.cap = tmp.cap;
    }
    block->package.n = n;
    // std::function move-assign: swap in the new functor, destroy the old one.
    StdFunction old;
    old.functor[0] = slot->functor[0];
    old.functor[1] = slot->functor[1];
    FnManager old_manager = slot->manager;
    old.manager = old_manager;
    old.invoker = slot->invoker;
    tmp.p = tmp.buf;
    slot->functor[0] = block;
    slot->functor[1] = nullptr;
    tmp.buf[0] = 0;
    tmp.n = 0;
    slot->manager = manager;
    slot->invoker = invoker;
    bool call_old = check_empty_manager
                        ? (old_manager != &sub_14071ac40 && old_manager != nullptr)
                        : (old_manager != nullptr);
    if (call_old) {
        old_manager(&old, &old, 3);
        DisposeInline(&tmp);
    }
    // the moved-from local shared_ptr holds no control block any more
}

}  // namespace

// 0x1406d7a20: _M_manager of MakeClientLuaDialogBindings lambda(string_view, u64, Value const&)#1
std::uint64_t DialogBindings_Lambda_Call_Manager(void** dest, void* const* source, int op) {
    return DialogLambdaManager(dest, source, op, GB_GP(void, 0x140c9c528));
}

// 0x1406d7b60: _M_manager of lambda(unsigned long long)#1
std::uint64_t DialogBindings_Lambda_U64_Manager(void** dest, void* const* source, int op) {
    return DialogLambdaManager(dest, source, op, GB_GP(void, 0x140c9c518));
}

// 0x1406d7ca0: _M_manager of lambda(void)#1
std::uint64_t DialogBindings_Lambda_Void_Manager(void** dest, void* const* source, int op) {
    return DialogLambdaManager(dest, source, op, GB_GP(void, 0x140c9c508));
}

// 0x1406d6ee0: _M_invoke of lambda(std::string_view, unsigned long long, Value const&)#1.
void* DialogBindings_Lambda_Call_Invoke(void* result, DialogLambdaCapture** functor, const void* sv,
                                        const std::uint64_t* id, const void* value) {
    DialogLambdaCapture* cap = *functor;
    alignas(16) unsigned char sv_copy[16];
    std::memcpy(sv_copy, sv, 16);
    sub_1406d1bf0(result, cap, &cap->package, sv_copy, *id, value);
    return result;
}

// 0x1406d6f20: std::function<bool(DialogCommand const&, Out&)> holding the
// component-parser lambda {shared_ptr<dialog>, errors*, budgets, markers}.
StdFunction* MakeDialogComponentParser(StdFunction* result, const void* const* model, gt::b424::StrVector* errors) {
    void* ctrl = const_cast<void*>(model[1]);
    void* obj = const_cast<void*>(model[0]);
    if (ctrl != nullptr) AddRefOrTrap(ctrl);
    result->manager = nullptr;
    result->invoker = nullptr;
    result->functor[0] = nullptr;
    result->functor[1] = nullptr;
    CtrlGuard ctrl_guard{ctrl};
    auto* cap = static_cast<ComponentParserCapture*>(sub_140af2030(0x38));
    ctrl_guard.ctrl = nullptr;
    cap->errors = errors;
    cap->content = 0;
    cap->live_seen = 0;
    cap->transition_seen = 0;
    cap->object = obj;
    cap->ctrl = ctrl;
    result->functor[0] = cap;
    cap->rows = 0;
    cap->primitives = 0;
    result->manager = GB_G(FnManager, 0x140c9c5f0);  // 0x1406c8810
    result->invoker = GB_GP(void, 0x1406d88a0);
    return result;
}

// 0x1406d6ff0: gt::lua::MakeClientLuaDialogBindings(shared_ptr<ClientLuaDialog>, std::string)
DialogBindings* MakeClientLuaDialogBindings(DialogBindings* result, const void* const* model, const Str* package) {
    if (model[0] == nullptr || package->n == 0 || package->n > 0x80 ||
        sub_140a3ad40(package, '.', 0) == -1 || sub_140a3ad40(package, '\0', 0) != -1) {
        // "dialog binding requires model and qualified package"
        ThrowInvalidArgument424(GB_GP(const char, 0x140c9c008));
    }
    std::memset(result, 0, sizeof(DialogBindings));
    BindingsGuard guard{result};
    BuildBinding(&result->call, model, package, GB_G(FnManager, 0x140c9c5f8),  // 0x1406d7a20
                 GB_GP(void, 0x1406d6ee0), true);
    BuildBinding(&result->on_close, model, package, GB_G(FnManager, 0x140c9c600),  // 0x1406d7b60
                 GB_GP(void, 0x1406c7690), false);
    BuildBinding(&result->on_void, model, package, GB_G(FnManager, 0x140c9c608),  // 0x1406d7ca0
                 GB_GP(void, 0x1406c7680), false);
    guard.b = nullptr;
    return result;
}

namespace {

// Staged cleanup of the component spec (pads 0x1406d86a6 / 0x1406d8693 / 0x1406d86e3).
struct SpecGuard {
    ComponentSpec* spec;
    int stage;  // 0 rows+str_30+str_10, 1 +effect, 2 full destructor, -1 disarmed
    ~SpecGuard() {
        if (stage == 2) {
            sub_14029aed0(spec);
        } else if (stage >= 0) {
            if (stage == 1) sub_140acf650(&spec->effect_b0);
            sub_1402bbac0(&spec->rows);
            sub_140acf650(&spec->str_30);
            sub_140acf650(&spec->str_10);
        }
    }
};

// Staged cleanup of a component built on the stack.
struct CompGuard {
    DialogComponent* comp;
    Str* temp;   // transition mode copy (may be null)
    int stage;   // 0 nothing, 1 type, 2 temp+type, 3 strings+temp+type, 4 full dtor+temp
    ~CompGuard() {
        switch (stage) {
            case 1:
                sub_140acf650(&comp->type);
                break;
            case 2:
                sub_140acf650(temp);
                sub_140acf650(&comp->type);
                break;
            case 3:
                sub_1400776c0(&comp->strings);
                sub_140acf650(temp);
                sub_140acf650(&comp->type);
                break;
            case 4:
                sub_140290fc0(comp);
                if (temp != nullptr) sub_140acf650(temp);
                break;
            default:
                break;
        }
    }
};

bool ParseComponentBody(ComponentParserCapture* cap, DialogCommand* cmd, void* out) {
    std::uint64_t len = cmd->name.n;
    if (len == 0xf) {
        const char* s = cmd->name.p;
        if (Load64(s) == 0x6c6169645f746573ull && Load64(s + 7) == 0x6576696c5f676f6cull) {
            // set_dialog_live
            const char* err = GB_GP(const char, 0x140c9c058);  // "set_dialog_live requires one unique enabled marker"
            if (cap->live_seen != 0) ThrowInvalidArgument424(err);
            Str* args = cmd->args.begin;
            if (reinterpret_cast<char*>(cmd->args.end) - reinterpret_cast<char*>(args) != 0x40)
                ThrowInvalidArgument424(err);
            bool r = sub_140076850(args, GB_GP(const char, 0x140c9c04c));  // "1"
            if (!r || args[1].n != 0) ThrowInvalidArgument424(err);
            cap->live_seen = 1;
            DialogComponent comp;
            std::memset(&comp, 0, sizeof(comp));
            unsigned char alloc;
            sub_140075c40(&comp.type, GB_GP(const char, 0x140c9c04e), &alloc);  // "LuaLive"
            {
                CompGuard g{&comp, nullptr, 4};
                sub_1406c8ec0(out, &comp);
                g.stage = 0;
            }
            sub_140290fc0(&comp);
            return r;
        }
    } else if (len == 0x15) {
        const char* s = cmd->name.p;
        if (((Load64(s) ^ 0x6c6169645f746573ull) | (Load64(s + 8) ^ 0x736e6172745f676full)) == 0 &&
            Load64(s + 13) == 0x6e6f697469736e61ull) {
            // set_dialog_transition
            const char* err = GB_GP(const char, 0x140c9c0a8);  // "dialog transition requires one mode/duration marker"
            if (cap->transition_seen != 0) ThrowInvalidArgument424(err);
            Str* args = cmd->args.begin;
            if (reinterpret_cast<char*>(cmd->args.end) - reinterpret_cast<char*>(args) != 0x60)
                ThrowInvalidArgument424(err);
            if (args[2].n != 0) ThrowInvalidArgument424(err);
            bool is_none = sub_140076850(args, GB_GP(const char, 0x140c9b8a1));  // "none"
            if (!is_none && !sub_140076850(args, GB_GP(const char, 0x140c9c0dc)) &&     // "fade"
                !sub_140076850(args, GB_GP(const char, 0x140c9c0e1)) &&                // "slide_left"
                !sub_140076850(args, GB_GP(const char, 0x140c9c0ec))) {                // "slide_right"
                ThrowInvalidArgument424(GB_GP(const char, 0x140c9c0f8));  // "unknown dialog transition mode"
            }
            std::uint64_t n = args[1].n;
            const char* p = args[1].p;
            if (n == 0 || n > 3 || (n != 1 && *p == '0'))
                // "dialog transition duration must be canonical decimal"
                ThrowInvalidArgument424(GB_GP(const char, 0x140c9c118));
            const char* e = p + n;
            std::int32_t ms = 0;
            do {
                std::int32_t c = static_cast<signed char>(*p);
                if (static_cast<std::uint8_t>(c - 0x30) > 9)
                    ThrowInvalidArgument424(GB_GP(const char, 0x140c9c150));  // "invalid dialog transition duration"
                ++p;
                ms = c - 0x30 + ms * 10;
            } while (e != p);
            bool bad = is_none ? (ms != 0) : (static_cast<std::uint32_t>(ms - 0x50) > 0x208);
            if (bad)
                // "dialog transition duration outside allowed range"
                ThrowInvalidArgument424(GB_GP(const char, 0x140c9c178));
            cap->transition_seen = 1;
            DialogComponent comp;
            std::memset(&comp, 0, sizeof(comp));
            unsigned char alloc_a, alloc_b;
            sub_140075c40(&comp.type, GB_GP(const char, 0x140c9c1a9), &alloc_a);  // "LuaTransition"
            Str temp;
            CompGuard g{&comp, &temp, 1};
            temp.p = temp.buf;
            sub_1400883a0(&temp, args[0].p, args[0].n);
            g.stage = 2;
            struct {
                Str* p;
                std::uint64_t n;
            } il{&temp, 1};
            sub_140088230(&comp.strings, &il, &alloc_b);
            g.stage = 3;
            auto* ints = static_cast<std::int32_t*>(sub_140af2030(4));
            *ints = ms;
            comp.ints.cap = ints + 1;
            comp.ints.end = ints + 1;
            comp.ints.begin = ints;
            g.stage = 4;
            sub_1406c8ec0(out, &comp);
            g.stage = 0;
            sub_140290fc0(&comp);
            sub_140acf650(&temp);
            return true;
        }
    }

    // generic component
    if (cap->object == nullptr) return false;
    ComponentSpec spec;
    spec.str_30.p = spec.str_30.buf;
    spec.value_a8 = 0;
    spec.value_50 = GB_G(std::uint64_t, 0x140c9c5c0);  // 32.0
    std::memcpy(spec.init_74, GB_GP(const void, 0x140c9c5d0), 16);
    spec.value_70 = 0;
    spec.str_10.p = spec.str_10.buf;
    spec.str_10.buf[0] = 0;
    spec.str_10.n = 0;
    spec.str_30.buf[0] = 0;
    spec.str_30.n = 0;
    spec.rows.cap = nullptr;
    spec.flag_98 = 1;
    spec.value_a0 = 0;
    spec.effect_b0.p = spec.effect_b0.buf;
    spec.value_00 = 0;
    spec.value_08 = 0;
    spec.rows.begin = nullptr;
    spec.rows.end = nullptr;
    std::memcpy(spec.pair_88, GB_GP(const void, 0x140c9c5e0), 16);  // 3.0, 30.0
    SpecGuard sg{&spec, 0};
    const char* bounce = GB_GP(const char, 0x140c9b963);   // "bounce"
    sub_140088440(&spec.effect_b0, bounce, bounce + 6, 0);
    sg.stage = 1;
    const char* ease_in = GB_GP(const char, 0x140c9b96a);  // "ease_in"
    spec.easing_d0.p = spec.easing_d0.buf;
    sub_140088440(&spec.easing_d0, ease_in, ease_in + 7, 0);
    sg.stage = 2;
    double one = GB_G(double, 0x140c9c5b0);  // 1.0
    spec.value_f8 = 0;
    spec.durations_f0 = 0x1f4000003e8ull;  // 1000, 500
    spec.flag_100 = 0;
    spec.value_128 = one;
    spec.prims.cap = nullptr;
    spec.value_108[0] = 0;
    spec.value_108[1] = 0;
    spec.pair_118[0] = one;
    spec.pair_118[1] = one;
    spec.prims.begin = nullptr;
    spec.prims.end = nullptr;
    bool r = sub_1406c3030(cap->object, cmd, &cmd->args, &spec);
    if (r) {
        std::uint64_t content = 0;
        char* rb = spec.rows.begin;
        char* re = spec.rows.end;
        for (char* e = rb; e != re; e += 0x220) {
            std::uint64_t v = *reinterpret_cast<std::uint64_t*>(e + 0x28);
            v += *reinterpret_cast<std::uint64_t*>(e + 0x110);
            content += v;
        }
        char* pb = spec.prims.begin;
        char* pe = spec.prims.end;
        for (char* e = pb; e != pe; e += 0x220) content += *reinterpret_cast<std::uint64_t*>(e + 0x28);
        std::uint64_t count = static_cast<std::uint64_t>((re - rb) >> 5) * 0xf0f0f0f0f0f0f0f1ull +
                              static_cast<std::uint64_t>((pe - pb) >> 5) * 0xf0f0f0f0f0f0f0f1ull;
        if (cap->rows > 0x1f || cap->primitives + count > 0x100 || cap->content + content > 0x1000) {
            // "custom dialog row, primitive or content budget exceeded"
            ThrowLengthError424(GB_GP(const char, 0x140c9c1b8));
        }
        DialogComponent comp;
        std::memset(&comp, 0, sizeof(comp));
        unsigned char alloc;
        sub_140075c40(&comp.type, GB_GP(const char, 0x140c9c1f0), &alloc);  // "LuaComponent"
        {
            CompGuard g{&comp, nullptr, 1};
            sub_1402ba080(&comp.strings, &cmd->args);
            comp.value_50 = spec.value_00;
            g.stage = 4;
            sub_1406c8ec0(out, &comp);
            g.stage = 0;
        }
        sub_140290fc0(&comp);
        std::uint64_t rows = cap->rows;
        std::uint64_t prims = cap->primitives;
        cap->content += content;
        cap->rows = rows + 1;
        cap->primitives = prims + count;
    }
    sg.stage = -1;
    sub_1402bbac0(&spec.prims);
    DisposeInline(&spec.easing_d0);
    DisposeInline(&spec.effect_b0);
    sub_1402bbac0(&spec.rows);
    DisposeInline(&spec.str_30);
    DisposeInline(&spec.str_10);
    return r;
}

}  // namespace

// 0x1406d7de0: Lua dialog component parser (body of the 0x1406d6f20 lambda).
bool DialogComponentParser_Parse(ComponentParserCapture* cap, DialogCommand* cmd, void* out) {
    try {
        return ParseComponentBody(cap, cmd, out);
    } catch (const std::exception& e) {
        StrVector* errors = cap->errors;
        if (reinterpret_cast<char*>(errors->end) - reinterpret_cast<char*>(errors->begin) <= 0xe0) {
            Str what;
            unsigned char alloc;
            sub_140075c40(&what, e.what(), &alloc);
            struct WhatGuard {
                Str* s;
                ~WhatGuard() {
                    if (s != nullptr) sub_140acf650(s);
                }
            } wg{&what};
            Str* ins = sub_140ad1580(&what, 0, GB_GP(const char, 0x140c9c200));  // "Lua dialog component rejected: "
            Str msg;
            sub_140ad27c0(&msg, ins);
            {
                WhatGuard mg{&msg};
                sub_14015d8b0(errors, &msg);
            }
        }
    }
    return false;
}

// 0x1406d88a0: _M_invoke of the component-parser lambda.
bool DialogComponentParser_Invoke(ComponentParserCapture** functor, DialogCommand* cmd, void* out) {
    return sub_1406d7de0(*functor, cmd, out);
}

}  // namespace gt::dialogs

GB_HOOK(0x1406d6ee0, gt::dialogs::DialogBindings_Lambda_Call_Invoke)
GB_HOOK(0x1406d6f20, gt::dialogs::MakeDialogComponentParser)
GB_HOOK(0x1406d6ff0, gt::dialogs::MakeClientLuaDialogBindings)
GB_HOOK(0x1406d7a20, gt::dialogs::DialogBindings_Lambda_Call_Manager)
GB_HOOK(0x1406d7b60, gt::dialogs::DialogBindings_Lambda_U64_Manager)
GB_HOOK(0x1406d7ca0, gt::dialogs::DialogBindings_Lambda_Void_Manager)
GB_HOOK(0x1406d7de0, gt::dialogs::DialogComponentParser_Parse)
GB_HOOK(0x1406d88a0, gt::dialogs::DialogComponentParser_Invoke)
