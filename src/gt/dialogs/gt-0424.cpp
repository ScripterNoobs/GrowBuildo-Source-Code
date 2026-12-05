// Batch gt-0424 (index 423): gt-app function 0x1406c94f0..0x1406d1bec.
//
// 0x1406c94f0  dialog document parser: builds the 0xf8-byte dialog document
//              (struct return in rcx) from a parsed JSON value, checking it
//              against the validated runtime scope (r8):
//                "scope" "height" "primitives" "skin" "design_width" "scroll"
//              primitives / scroll.primitives are parsed one by one with
//              0x1406c5300 into a 0x220-byte temporary and push_back-moved into
//              std::vector<DialogPrimitive> (inlined _M_realloc_append); the
//              optional "skin" object sets the colours/sizes and the
//              opening/closing animation options (0x1406c76f0).
//
// Translated from the disassembly (out/cache/text.dis) with the ida-full
// Hex-Rays output as a hint.  About 30 KB of the original body are the
// inlined std::string / shared_ptr / vector move constructors of the
// primitive (SSO byte-copy ladders); they are reproduced by
// MovePrimitive() below with the same field-by-field effects.
//
// Exceptions (LSDA of 0x1406c94f0, call-site table checked):
//   * before the document is initialised nothing is cleaned up;
//   * while "bounce" is constructed only primitives (+0x08) is destroyed
//     (0x1402bbac0), while "ease_in" is constructed also the +0x60 string;
//   * afterwards the whole document is destroyed (0x14029ac90) after the live
//     temporaries (key strings, the temporary primitive via 0x1402c9270,
//     the skin style string); a failing std::invalid_argument constructor
//     frees its exception object (__cxa_free_exception).
// These are reproduced with RAII guards; the original landing pads end in
// _Unwind_Resume, which is what the compiler emits for them as well.
//
// Layouts: ../../include_pending/batch_423_types.hpp.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_423_types.hpp"

using gt::dialogs::b423::DialogAnimOptions;
using gt::dialogs::b423::DialogDocument;
using gt::dialogs::b423::DialogPrimitive;
using gt::dialogs::b423::JsonMapNode;
using gt::dialogs::b423::JsonObject;
using gt::dialogs::b423::JsonValue;
using gt::dialogs::b423::KeyList;
using gt::dialogs::b423::PrimitiveVec;
using gt::dialogs::b423::SpCtrl;
using gt::dialogs::b423::Str;
using gt::dialogs::b423::StrView;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_140075c40(Str* s, const char* lit, void* alloc);         // std::string(const char*, const allocator&)
void sub_140acf650(Str* s);                                       // string::_M_dispose
bool sub_140076850(const Str* s, const char* lit);                // string == const char*
void* sub_140aec260(void* x);                                     // _Rb_tree_increment
void sub_140077ce0(SpCtrl* ctrl);                                 // _Sp_counted_base::_M_release_last_use (cold)

// original code
JsonObject* sub_1406c48c0(const JsonValue* v);                    // value as object (throws otherwise)
void sub_1406c5160(JsonObject* obj, const KeyList* allowed);      // reject keys outside the list
JsonMapNode* sub_140666100(JsonObject* obj, const char* key, std::uint64_t len);  // map find
JsonValue* sub_140666010(JsonObject* obj, const Str* key);        // map at
JsonValue* sub_1406c5260(JsonObject* obj, const Str* key);        // required member
std::uint64_t sub_1406c4a20(const JsonValue* v);                  // scope value
std::uint32_t sub_1406c4a90(const JsonValue* v);                  // colour value
std::uint8_t sub_1406c4b20(const JsonValue* v);                   // bool value
double sub_1406c4b80(const JsonValue* v);                         // number value
void* sub_1406c4920(Str* out, const JsonValue* v);                // string value (struct return)
void* sub_1406c5300(DialogPrimitive* out, const void* value);     // parse one primitive
void sub_1406c76f0(JsonObject* obj, DialogAnimOptions* anim);     // opening/closing options
void sub_1402c9270(DialogPrimitive* p);                           // ~DialogPrimitive
void sub_1402bbac0(PrimitiveVec* v);                              // ~vector<DialogPrimitive>
void sub_14029ac90(DialogDocument* d);                            // ~DialogDocument
}

namespace gt::dialogs {

namespace {

constexpr std::uint64_t kPrimitiveMax = 0x3C3C3C3C3C3C3Cull;  // PTRDIFF_MAX / 544

struct ExFreeGuard423 {
    void* p;
    ~ExFreeGuard423() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument423(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard423 g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// A std::string temporary built from a literal; disposed explicitly where the
// original disposes it, otherwise by the landing pad.
struct KeyStr423 {
    Str s;
    bool live;
    explicit KeyStr423(const char* lit) : live(false) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
        live = true;
    }
    void Dispose() {
        live = false;
        sub_140acf650(&s);
    }
    ~KeyStr423() {
        if (live) sub_140acf650(&s);
    }
    KeyStr423(const KeyStr423&) = delete;
    KeyStr423& operator=(const KeyStr423&) = delete;
};

struct StrGuard423 {
    Str* s;
    ~StrGuard423() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Temporary primitive (rsp+0x110) while it is alive: landing pad 0x1406d1b66.
struct PrimGuard423 {
    DialogPrimitive* p;
    ~PrimGuard423() {
        if (p != nullptr) sub_1402c9270(p);
    }
};

// Partially built document.
struct DocGuard423 {
    DialogDocument* d;
    int stage;  // 0 none, 1 primitives only, 2 + string +0x60, 3 whole document
    ~DocGuard423() {
        if (stage == 3) {
            sub_14029ac90(d);
        } else if (stage == 2) {
            sub_140acf650(&d->anim.opening_mode);
            sub_1402bbac0(&d->primitives);
        } else if (stage == 1) {
            sub_1402bbac0(&d->primitives);
        }
    }
};

// std::string move construction (__cxx11 SSO): local buffers are copied with
// their terminator, heap buffers are stolen; the source becomes empty.
inline void MoveStr(Str* dst, Str* src) {
    std::uint64_t n = src->n;
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::memcpy(dst->buf, src->buf, n + 1);
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->n = n;
    src->p = src->buf;
    src->n = 0;
    src->buf[0] = 0;
}

// DialogPrimitive move constructor as inlined into 0x1406c94f0.
inline void MovePrimitive(DialogPrimitive* dst, DialogPrimitive* src) {
    MoveStr(&dst->s_000, &src->s_000);
    MoveStr(&dst->s_020, &src->s_020);
    MoveStr(&dst->s_040, &src->s_040);
    MoveStr(&dst->s_060, &src->s_060);
    std::memcpy(dst->pod_080, src->pod_080, sizeof dst->pod_080);
    MoveStr(&dst->s_0d0, &src->s_0d0);
    std::memcpy(dst->pod_0f0, src->pod_0f0, sizeof dst->pod_0f0);
    MoveStr(&dst->s_108, &src->s_108);
    std::memcpy(dst->pod_128, src->pod_128, sizeof dst->pod_128);
    MoveStr(&dst->s_130, &src->s_130);
    std::memcpy(dst->pod_150, src->pod_150, sizeof dst->pod_150);
    MoveStr(&dst->s_160, &src->s_160);
    MoveStr(&dst->s_180, &src->s_180);
    std::memcpy(dst->pod_1a0, src->pod_1a0, sizeof dst->pod_1a0);
    dst->sp_ptr = src->sp_ptr;
    dst->sp_ctrl = src->sp_ctrl;
    src->sp_ptr = nullptr;
    src->sp_ctrl = nullptr;
    dst->vec_begin = src->vec_begin;
    dst->vec_end = src->vec_end;
    dst->vec_cap = src->vec_cap;
    src->vec_begin = nullptr;
    src->vec_end = nullptr;
    src->vec_cap = nullptr;
    std::memcpy(dst->pod_1d0, src->pod_1d0, sizeof dst->pod_1d0);
}

// vector<DialogPrimitive>::push_back(DialogPrimitive&&) with the inlined
// _M_realloc_append (new element first, then move+destroy of the old ones).
void PushPrimitive(PrimitiveVec* v, DialogPrimitive* tmp) {
    if (v->finish != v->eos) {
        MovePrimitive(v->finish, tmp);
        v->finish = v->finish + 1;
        return;
    }
    DialogPrimitive* old_start = v->start;
    DialogPrimitive* old_finish = v->finish;
    std::uint64_t bytes = reinterpret_cast<std::uintptr_t>(old_finish) -
                          reinterpret_cast<std::uintptr_t>(old_start);
    std::uint64_t size = 0xF0F0F0F0F0F0F0F1ull * (bytes >> 5);  // bytes / 544
    if (size == kPrimitiveMax) sub_140b99a30("vector::_M_realloc_append");
    std::uint64_t grow = 1;
    if (size != 0) grow = size;
    std::uint64_t len = size + grow;
    if (len > kPrimitiveMax) len = kPrimitiveMax;
    std::uint64_t alloc_bytes = 544 * len;
    DialogPrimitive* fresh = static_cast<DialogPrimitive*>(sub_140af2030(alloc_bytes));
    MovePrimitive(reinterpret_cast<DialogPrimitive*>(reinterpret_cast<char*>(fresh) + bytes), tmp);
    DialogPrimitive* d = fresh;
    for (DialogPrimitive* p = old_start; p != old_finish; ++p, ++d) {
        MovePrimitive(d, p);
        sub_1402c9270(p);
    }
    DialogPrimitive* new_finish = reinterpret_cast<DialogPrimitive*>(reinterpret_cast<char*>(fresh) + bytes) + 1;
    if (old_start != nullptr) {
        sub_140af1ff0(old_start, reinterpret_cast<std::uintptr_t>(v->eos) -
                                     reinterpret_cast<std::uintptr_t>(old_start));
    }
    v->finish = new_finish;
    v->start = fresh;
    v->eos = reinterpret_cast<DialogPrimitive*>(reinterpret_cast<char*>(fresh) + alloc_bytes);
}

// Parses every element of a JSON array (stride 0x38) into tmp and appends it.
void ParsePrimitiveArray(PrimitiveVec* vec, const std::uint8_t* it, const std::uint8_t* end,
                         DialogPrimitive* tmp) {
    for (;;) {
        sub_1406c5300(tmp, it);
        {
            PrimGuard423 g{tmp};
            PushPrimitive(vec, tmp);
            g.p = nullptr;
            sub_1402c9270(tmp);
        }
        it += 56;
        if (end == it) return;
    }
}

inline bool FindKey(JsonObject* obj, const char* lit) {
    KeyStr423 key(lit);
    JsonMapNode* n = sub_140666100(obj, key.s.p, key.s.n);
    bool found = static_cast<void*>(n) != static_cast<void*>(obj->header);
    return found;  // key disposed by its destructor (same point as the original)
}

inline double RequiredNumber(JsonObject* obj, const char* lit) {
    KeyStr423 key(lit);
    double r = sub_1406c4b80(sub_1406c5260(obj, &key.s));
    return r;
}

inline std::uint16_t Load16(const char* p) {
    std::uint16_t v;
    std::memcpy(&v, p, 2);
    return v;
}
inline std::uint32_t Load32(const char* p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
inline std::uint64_t Load64(const char* p) {
    std::uint64_t v;
    std::memcpy(&v, p, 8);
    return v;
}

}  // namespace

DialogDocument* ParseDialogDocument(DialogDocument* out, const JsonValue* json, std::uint64_t scope) {
    JsonObject* obj = sub_1406c48c0(json);
    {
        static constexpr StrView kKeys[] = {
            {5, "scope"}, {6, "height"}, {10, "primitives"},
            {4, "skin"}, {12, "design_width"}, {6, "scroll"},
        };
        KeyList list{kKeys, 6};
        sub_1406c5160(obj, &list);
    }
    {
        KeyStr423 key("scope");
        JsonMapNode* n = sub_140666100(obj, key.s.p, key.s.n);
        key.Dispose();
        if (static_cast<void*>(n) != static_cast<void*>(obj->header) &&
            sub_1406c4a20(&n->value) != scope) {
            ThrowInvalidArgument423("dialog scope differs from validated runtime scope");
        }
    }

    out->primitives.eos = nullptr;
    out->anim.has_opening = 0;
    out->anim.has_closing = 0;
    std::memcpy(&out->height, GB_GP(char, 0x140c9c5c0), 8);           // 32.0
    std::memcpy(&out->background, GB_GP(char, 0x140c9c5d0), 16);      // background/border/close colours
    out->has_skin = 0;
    out->skin_native = 0;
    out->hide_footer = 1;
    out->max_width = 0.0;
    out->primitives.start = nullptr;
    out->primitives.finish = nullptr;
    std::memcpy(&out->border_width, GB_GP(char, 0x140c9c5e0), 16);    // 3.0, 30.0

    DocGuard423 doc{out, 1};
    {
        char alloc;
        sub_140075c40(&out->anim.opening_mode, "bounce", &alloc);
        doc.stage = 2;
        sub_140075c40(&out->anim.closing_mode, "ease_in", &alloc);
        doc.stage = 3;
    }
    double one = GB_G(double, 0x140c9c5b0);  // 1.0
    out->design_width = 0.0;
    out->anim.opening_ms = 1000;
    out->anim.closing_ms = 500;
    out->has_scroll = 0;
    out->scroll_content_height = one;
    out->scroll_primitives.eos = nullptr;
    out->scroll_x = 0.0;
    out->scroll_y = 0.0;
    out->scroll_width = one;
    out->scroll_height = one;
    out->scroll_primitives.start = nullptr;
    out->scroll_primitives.finish = nullptr;

    out->height = RequiredNumber(obj, "height");

    if (FindKey(obj, "design_width")) {
        KeyStr423 key("design_width");
        out->design_width = sub_1406c4b80(sub_140666010(obj, &key.s));
    }

    DialogPrimitive tmp;
    {
        KeyStr423 key("primitives");
        JsonValue* arr = sub_1406c5260(obj, &key.s);
        if (arr->index != 5) {
            key.Dispose();
            ThrowInvalidArgument423("dialog primitives must be a nonempty dense array of at most 16 entries");
        }
        key.Dispose();
        const std::uint8_t* end = arr->arr_end;
        const std::uint8_t* it = arr->arr_begin;
        if (it == end || static_cast<std::int64_t>(end - it) > 896) {
            ThrowInvalidArgument423("dialog primitives must be a nonempty dense array of at most 16 entries");
        }
        ParsePrimitiveArray(&out->primitives, it, end, &tmp);
    }

    if (FindKey(obj, "scroll")) {
        JsonObject* scroll;
        {
            KeyStr423 key("scroll");
            scroll = sub_1406c48c0(sub_140666010(obj, &key.s));
        }
        static constexpr StrView kScrollKeys[] = {
            {1, "x"}, {1, "y"}, {5, "width"},
            {6, "height"}, {14, "content_height"}, {10, "primitives"},
        };
        KeyList list{kScrollKeys, 6};
        sub_1406c5160(scroll, &list);
        out->has_scroll = 1;
        out->scroll_x = RequiredNumber(scroll, "x");
        out->scroll_y = RequiredNumber(scroll, "y");
        out->scroll_width = RequiredNumber(scroll, "width");
        out->scroll_height = RequiredNumber(scroll, "height");
        out->scroll_content_height = RequiredNumber(scroll, "content_height");

        KeyStr423 key("primitives");
        JsonValue* arr = sub_1406c5260(scroll, &key.s);
        if (arr->index != 5) {
            key.Dispose();
            ThrowInvalidArgument423("scroll primitives require a dense array of 1..96 entries");
        }
        key.Dispose();
        const std::uint8_t* end = arr->arr_end;
        const std::uint8_t* it = arr->arr_begin;
        if (it == end || static_cast<std::int64_t>(end - it) > 5376) {
            ThrowInvalidArgument423("scroll primitives require a dense array of 1..96 entries");
        }
        ParsePrimitiveArray(&out->scroll_primitives, it, end, &tmp);
    }

    {
        KeyStr423 skin_key("skin");
        JsonMapNode* found = sub_140666100(obj, skin_key.s.p, skin_key.s.n);
        if (static_cast<void*>(found) == static_cast<void*>(obj->header)) {
            skin_key.Dispose();
            doc.stage = 0;
            return out;
        }
        skin_key.Dispose();
    }

    JsonObject* skin;
    {
        KeyStr423 key("skin");
        skin = sub_1406c48c0(sub_140666010(obj, &key.s));
    }
    void* skin_end = static_cast<void*>(skin->header);

    Str style;
    StrGuard423 style_guard{nullptr};
    {
        KeyStr423 style_key("style");
        if (static_cast<void*>(sub_140666100(skin, style_key.s.p, style_key.s.n)) == skin_end) {
            char alloc;
            sub_140075c40(&style, "custom", &alloc);
            style_guard.s = &style;
        } else {
            KeyStr423 key("style");
            JsonValue* v = sub_140666010(skin, &key.s);
            sub_1406c4920(&style, v);
            style_guard.s = &style;
        }
    }
    if (!sub_140076850(&style, "custom") && !sub_140076850(&style, "native")) {
        ThrowInvalidArgument423("dialog skin style must be custom or native");
    }
    out->has_skin = 1;
    bool native = sub_140076850(&style, "native");
    out->skin_native = native;
    if (native) {
        static constexpr StrView kNativeKeys[] = {
            {5, "style"}, {11, "hide_footer"}, {9, "max_width"}, {7, "opening"},
            {11, "duration_ms"}, {7, "closing"}, {17, "close_duration_ms"},
        };
        KeyList list{kNativeKeys, 7};
        sub_1406c5160(skin, &list);
    } else {
        static constexpr StrView kCustomKeys[] = {
            {5, "style"}, {10, "background"}, {6, "border"}, {12, "border_width"},
            {16, "close_background"}, {11, "close_color"}, {10, "close_size"},
            {11, "hide_footer"}, {9, "max_width"}, {7, "opening"},
            {11, "duration_ms"}, {7, "closing"}, {17, "close_duration_ms"},
        };
        KeyList list{kCustomKeys, 13};
        sub_1406c5160(skin, &list);
    }
    sub_1406c76f0(skin, &out->anim);

    for (JsonMapNode* i = skin->leftmost; static_cast<void*>(i) != skin_end;
         i = static_cast<JsonMapNode*>(sub_140aec260(i))) {
        std::uint64_t len = i->key.n;
        const char* k = i->key.p;
        if (len == 10 && Load64(k) == 0x756f72676b636162ull && Load16(k + 8) == 0x646e) {  // "background"
            out->background = sub_1406c4a90(&i->value);
            continue;
        }
        if (len == 6 && Load32(k) == 0x64726f62u && Load16(k + 4) == 0x7265) {  // "border"
            out->border = sub_1406c4a90(&i->value);
            continue;
        }
        if (sub_140076850(&i->key, "border_width")) {
            out->border_width = sub_1406c4b80(&i->value);
        } else if (sub_140076850(&i->key, "close_background")) {
            out->close_background = sub_1406c4a90(&i->value);
        } else if (sub_140076850(&i->key, "close_color")) {
            out->close_color = sub_1406c4a90(&i->value);
        } else if (sub_140076850(&i->key, "close_size")) {
            out->close_size = sub_1406c4b80(&i->value);
        } else if (sub_140076850(&i->key, "hide_footer")) {
            out->hide_footer = sub_1406c4b20(&i->value);
        } else if (sub_140076850(&i->key, "max_width")) {
            out->max_width = sub_1406c4b80(&i->value);
        }
    }

    style_guard.s = nullptr;
    sub_140acf650(&style);
    doc.stage = 0;
    return out;
}

}  // namespace gt::dialogs

GB_HOOK(0x1406c94f0, gt::dialogs::ParseDialogDocument)
