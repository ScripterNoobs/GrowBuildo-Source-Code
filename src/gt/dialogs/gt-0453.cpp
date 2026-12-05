// gt-0453 (batches.json index 452): audio list helpers, GenericDialog / Lua
// dialog element helpers, emoticon mood parsing, picker name parsing.
// Translated 1:1 from the original machine code (Hex-Rays output cross-checked
// against the disassembly in out/cache/text.dis).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_452_types.hpp"

using gt::inventory::CxxString;
using gt::b452::StdFunction;

extern "C" {
// runtime / libstdc++ (bound to the original instances)
void* sub_140af2030(std::uint64_t n);                                    // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                            // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // string::_M_create
void sub_140acf650(void* str);                                           // string::_M_dispose
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);  // string::find
void sub_140ad2300(void* str, std::uint64_t pos, std::uint64_t n);       // string::_M_erase
void sub_140ad2440(void* dst, const void* src);                          // string::_M_assign
void sub_140ad3540(void* dst, void* src);                                // string::operator=(string&&)
void sub_140ae6730(void* node, void* pos);                               // _List_node_base::_M_hook
[[noreturn]] void sub_140b99940(const char* msg);                        // __throw_logic_error
[[noreturn]] void sub_140b99a30(const char* msg);                        // __throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                   // __throw_out_of_range_fmt
void* memcpy(void* d, const void* s, std::size_t n);
std::size_t strlen(const char* s);
int memcmp(const void* a, const void* b, std::size_t n);

// original code
bool sub_140076850(const void* str, const char* s);                      // std::string == const char*
void sub_140088440(void* str, const char* beg, const char* end, int tag);  // string::_M_construct(range)
void sub_140289570(void* obj, std::uint64_t arg);
void* sub_1402c3f30(const CxxString* first, const CxxString* last, CxxString* dest);  // uninitialized_copy
bool sub_14077a3e0(const void* str);
void sub_140779cd0();   // std::function invoker   (address only)
bool sub_140779ce0(void* dst, const void* src, int op);  // std::function manager
std::uint64_t sub_1407e6280(void* entry, void* a2, int a3, StdFunction* fn, std::uint32_t a5);
std::uint64_t sub_1407e6650(void* entry, void* a2, StdFunction* fn, std::uint32_t a4);
}

namespace gt::dialogs {

namespace {

template <typename T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::function::~function / _Function_base dtor.
inline void FnDestroy(StdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}
// std::function copy-constructor (manager op 2 = __clone_functor).
inline void FnCopy(StdFunction* dst, const StdFunction* src) {
    dst->manager = nullptr;
    dst->invoker = nullptr;
    dst->storage[0] = 0;
    dst->storage[1] = 0;
    if (src->manager != nullptr) {
        src->manager(dst, src, 2);
        dst->manager = src->manager;
        dst->invoker = src->invoker;
    }
}

struct FnGuard {
    StdFunction* f;
    ~FnGuard() {
        if (f != nullptr) FnDestroy(f);
    }
};

}  // namespace

// 0x14077cb40: notify the move callback (std::function at +0x7218) and offset
// every 56-byte entry of type 197 with the given id by (dx, dy).
std::uint64_t OffsetEntriesById(void* self, std::int32_t id, float dx, float dy) {
    if (F<void*>(self, 0x7228) != nullptr) {
        std::int32_t id_copy = id;
        float x_copy = dx;
        float y_copy = dy;
        using Inv = void (*)(void*, std::int32_t*, float*, float*);
        F<Inv>(self, 0x7230)(static_cast<char*>(self) + 0x7218, &id_copy, &x_copy, &y_copy);
    }
    char* e = static_cast<char*>(self) + 0xd8;
    char* end = static_cast<char*>(self) + 0x70d8;
    do {
        if (F<std::int32_t>(e, 0) == 197 && F<std::int32_t>(e, 0x30) == id) {
            F<float>(e, 0x4) = F<float>(e, 0x4) + dx;
            F<float>(e, 0x8) = F<float>(e, 0x8) + dy;
            F<float>(e, 0x24) = F<float>(e, 0x24) + dx;
            F<float>(e, 0x28) = F<float>(e, 0x28) + dy;
        }
        e += 0x38;
    } while (e != end);
    return reinterpret_cast<std::uint64_t>(end);
}

// 0x14077cc00: number of 56-byte entries (512 at +0xd8) whose type == value.
std::uint64_t CountEntriesOfType(void* self, std::uint32_t value) {
    std::uint64_t count = 0;
    char* e = static_cast<char*>(self) + 0xd8;
    char* end = static_cast<char*>(self) + 0x70d8;
    do {
        if (F<std::uint32_t>(e, 0) == value) ++count;
        e += 0x38;
    } while (e != end);
    return count;
}

// 0x14077cca0: copy-construct a struct of three std::function members.
void CopyFunctionTriple(StdFunction* dst, const StdFunction* src) {
    FnGuard g0{nullptr}, g1{nullptr}, g2{nullptr};
    g0.f = &dst[0];
    FnCopy(&dst[0], &src[0]);
    g1.f = &dst[1];
    FnCopy(&dst[1], &src[1]);
    g2.f = &dst[2];
    FnCopy(&dst[2], &src[2]);
    g2.f = nullptr;
    g1.f = nullptr;
    g0.f = nullptr;
}

// 0x14077cdf0: destroy the five std::function members at +0x08..+0x88 (reverse order).
void DestroyFunctionFive(void* self) {
    char* b = static_cast<char*>(self);
    FnDestroy(reinterpret_cast<StdFunction*>(b + 0x88));
    FnDestroy(reinterpret_cast<StdFunction*>(b + 0x68));
    FnDestroy(reinterpret_cast<StdFunction*>(b + 0x48));
    FnDestroy(reinterpret_cast<StdFunction*>(b + 0x28));
    FnDestroy(reinterpret_cast<StdFunction*>(b + 0x08));
}

// 0x14077d3c0: arrow/tail position relative to a point (hidden result pointer).
gt::b452::DialogArrowPos* ArrowPos(gt::b452::DialogArrowPos* out, float x, float y, std::uint8_t flag) {
    float nx;
    if (flag != 0) {
        nx = (x - 8.0f) + -0.0f;
    } else {
        nx = (x + 8.0f) + 0.0f;
    }
    float ny = (y - 23.0f) + 0.0f;
    out->flag = flag;
    out->x = nx;
    out->y = ny;
    return out;
}

// 0x14077d410: find the first emoticon contained in the text and store its mood.
std::uint64_t EmoteMoodFromText(gt::b452::EmoteMood* out, const void* text) {
    struct Entry {
        std::uint64_t str_va;
        std::int32_t mood;
    };
    static constexpr Entry kTable[21] = {
        {0x140ca8e6f, 1},  {0x140ca8e72, 1}, {0x140ca8e75, 1},  {0x140ca8e79, 13}, {0x140ca8e7c, 13},
        {0x140ca8e80, 5},  {0x140ca8e84, 8}, {0x140ca8e87, 8},  {0x140ca8e8b, 8},  {0x140ca8e8f, 14},
        {0x140ca8e92, 2},  {0x140ca8e95, 3}, {0x140ca8e98, 3},  {0x140ca8e9b, 4},  {0x140ca8e9e, 4},
        {0x140ca8ea1, 9},  {0x140ca8ea5, 9}, {0x140ca8ea9, 9},  {0x140ca8ead, 0},  {0x140ca8eb0, 10},
        {0x140ca8eb3, 10},
    };
    std::uint64_t len = 2;
    int i = 0;
    for (;;) {
        const char* s = ::gb_image_base + (kTable[i].str_va - GB_IMAGE_BASE);
        if (sub_140a3ac60(text, s, 0, len) != ~0ull) {
            std::int32_t mood = kTable[i].mood;
            out->mood = mood;
            out->factor = (mood == 13) ? 1.0f : 3.0f;
            return static_cast<std::uint32_t>(mood);
        }
        ++i;
        if (i == 21) break;
        len = strlen(::gb_image_base + (kTable[i].str_va - GB_IMAGE_BASE));
    }
    std::uint32_t cur = static_cast<std::uint32_t>(out->mood);
    if (cur == 0) {
        *reinterpret_cast<std::uint64_t*>(out) = 0x4040000000000006ull;
        return 0x4040000000000006ull;
    }
    return cur;
}

// 0x14077d6c0: strip every emoticon of the table at 0x140caa2c0 (19 entries)
// from the string, then move-construct the result from it.
CxxString* StripEmoticons(CxxString* out, CxxString* text) {
    const char* const* table = GB_GP(const char* const, 0x140caa2c0);
    const char* const* table_end = table + 19;
    for (const char* const* it = table; it != table_end; ++it) {
        const char* src = *it;
        CxxString s;
        s.ptr = s.buf;
        struct Guard {
            CxxString* s;
            ~Guard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } guard{&s};
        if (src == nullptr) sub_140b99940(GB_GP(const char, 0x140ca8eb8));
        std::uint64_t n = strlen(src);
        std::uint64_t cap = n;
        if (n > 0xf) {
            s.ptr = static_cast<char*>(sub_140ad2550(&s, &cap, 0));
            s.capacity = cap;
            memcpy(s.ptr, src, n);
            n = cap;
            s.ptr[n] = 0;
        } else if (n == 1) {
            s.buf[0] = src[0];
            s.buf[1] = 0;
        } else if (n == 0) {
            s.buf[0] = 0;
        } else {
            memcpy(s.ptr, src, n);
            n = cap;
            s.ptr[n] = 0;
        }
        s.length = n;
        std::uint64_t pos = 0;
        for (;;) {
            pos = sub_140a3ac60(text, s.ptr, pos, n);
            if (pos == ~0ull) break;
            std::uint64_t size = text->length;
            n = s.length;
            if (size < pos)
                sub_140b99ad0(GB_GP(const char, 0x140ca8c58), GB_GP(const char, 0x140ca8eea), pos, size);
            if (n != 0) {
                std::uint64_t cnt = size - pos;
                if (cnt > n) cnt = n;
                sub_140ad2300(text, pos, cnt);
                n = s.length;
            }
        }
        guard.s = nullptr;
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
    }
    out->ptr = out->buf;
    std::uint64_t len;
    if (text->ptr != text->buf) {
        out->ptr = text->ptr;
        out->capacity = text->capacity;
        len = text->length;
    } else {
        len = text->length;
        memcpy(out->buf, text->buf, len + 1);
    }
    out->length = len;
    text->ptr = text->buf;
    text->buf[0] = 0;
    text->length = 0;
    return out;
}

// 0x14077da30: std::string copy-construct from the string member at +0x58.
CxxString* CopyStringAt58(CxxString* out, void* obj) {
    std::uint64_t n = F<std::uint64_t>(obj, 0x60);
    std::uint64_t len = n;
    char* dst = out->buf;
    out->ptr = dst;
    const char* src = F<const char*>(obj, 0x58);
    std::uint64_t m;
    if (n <= 0xf) {
        m = n + 1;
        if (n == 0) {
            *dst = *src;
            out->length = len;
            return out;
        }
    } else {
        dst = static_cast<char*>(sub_140ad2550(out, &len, 0));
        out->ptr = dst;
        out->capacity = len;
        if (len == 0) {
            *dst = *src;
            out->length = len;
            return out;
        }
        m = len + 1;
        if (m == 0) {
            out->length = ~0ull;
            return out;
        }
    }
    memcpy(dst, src, m);
    out->length = len;
    return out;
}

// 0x14077dae0: std::list lookup by the int key at node+0x14; returns &node->value or null.
void* ListFindByKey(void* head, std::int32_t key) {
    void* n = F<void*>(head, 0);
    if (head == n) return nullptr;
    while (F<std::int32_t>(n, 0x14) != key) {
        n = F<void*>(n, 0);
        if (head == n) return nullptr;
    }
    return static_cast<char*>(n) + 0x10;
}

namespace {
// Body of the 192-byte list node constructor inlined twice in 0x14077db10.
void* NewEntryNode() {
    char* node = static_cast<char*>(sub_140af2030(0xc0));
    std::memset(node + 0x80, 0, 0x40);
    for (std::uint32_t i = 0; i < 0x80; i += 0x40) std::memset(node + i + 0x10, 0, 0x40);
    F<std::uint64_t>(node, 0x10) = ~0ull;
    struct Guard {
        char* p;
        ~Guard() {
            if (p != nullptr) sub_140af1ff0(p, 0xc0);
        }
    } guard{node};
    sub_140289570(node + 0x18, 0);
    guard.p = nullptr;
    F<char*>(node, 0x68) = node + 0x78;
    F<std::uint64_t>(node, 0xb8) = 0xfbe3a5ff9f7d27ffull;
    F<std::uint8_t>(node, 0x78) = 0;
    F<std::uint64_t>(node, 0x70) = 0;
    F<std::uint64_t>(node, 0x88) = 0;
    F<std::uint8_t>(node, 0x90) = 0;
    F<std::uint64_t>(node, 0x94) = 0;
    F<std::uint64_t>(node, 0xac) = 0x3f800000;
    F<std::uint32_t>(node, 0xb4) = 0;
    std::memset(node + 0x9c, 0, 0x10);
    return node;
}
}  // namespace

// 0x14077db10: find (or create) the entry with the given key in the list, feed
// it the payload with a callback carrying a8, and set its grid position.
void* AddEntryPayload(void* list, std::uint16_t key, std::uint8_t gx, std::uint8_t gy, void* payload,
                      std::uint8_t append, std::uint8_t only_new, std::int32_t cb_arg,
                      std::uint32_t extra) {
    std::uint32_t k = key;
    char* first = F<char*>(list, 0);
    char* entry = nullptr;
    char* n = first;
    if (first != list) {
        do {
            if (F<std::uint32_t>(n, 0x14) == k) {
                entry = n + 0x10;
                break;
            }
            n = F<char*>(n, 0);
        } while (n != list);
    }
    if (entry != nullptr) {
        if (only_new != 0) return nullptr;
    } else if (append != 0) {
        void* node = NewEntryNode();
        sub_140ae6730(node, list);
        char* last = F<char*>(list, 8);
        F<std::uint64_t>(list, 0x10) += 1;
        entry = last + 0x10;
    } else {
        void* node = NewEntryNode();
        sub_140ae6730(node, first);
        char* front = F<char*>(list, 0);
        F<std::uint64_t>(list, 0x10) += 1;
        entry = front + 0x10;
    }
    StdFunction fn;
    fn.storage[0] = static_cast<std::uint32_t>(cb_arg);
    fn.storage[1] = 0;
    fn.manager = &sub_140779ce0;
    fn.invoker = reinterpret_cast<void*>(&sub_140779cd0);
    {
        FnGuard g{&fn};
        if (F<std::uint64_t>(entry, 0x38) == F<std::uint64_t>(entry, 0x18))
            sub_1407e6280(entry, payload, 0, &fn, extra);
        else
            sub_1407e6650(entry, payload, &fn, extra);
        g.f = nullptr;
    }
    FnDestroy(&fn);
    float fx = static_cast<float>(static_cast<std::int32_t>(gx));
    F<std::uint32_t>(entry, 4) = k;
    float fy = static_cast<float>(static_cast<std::int32_t>(gy));
    F<float>(entry, 0x84) = fx * 32.0f + 16.0f;
    F<float>(entry, 0x88) = fy * 32.0f + 0.0f;
    return entry;
}

// 0x14077dec0: map a Lua dialog command name to its element kind.
gt::b452::DialogElementKind* DialogElementKindFor(gt::b452::DialogElementKind* out, void* cmd) {
    const CxxString* name = static_cast<const CxxString*>(cmd);
    std::uint64_t len = name->length;
    const char* p = name->ptr;
    if (len == 10) {
        if (memcmp(p, "add_button", 10) == 0) goto button;
    } else if (len == 21) {
        if (memcmp(p, "add_small_font_button", 21) == 0) goto button;
    } else if (len == 14 && memcmp(p, "add_url_button", 14) == 0) {
        goto button;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8f09))) {  // add_image_button
        if (F<std::uint64_t>(F<void*>(cmd, 0x20), 8) == 0) {
            out->kind = GB_GP(const char, 0x140ca8f46);  // image
            out->extra = 0xffffffffull;
            return out;
        }
        goto button;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8f4c))) {  // add_label_with_icon_button
        out->extra = 4;
        out->kind = GB_GP(const char, 0x140ca8f3f);  // button
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8f67)) ||  // add_label
        sub_140076850(cmd, GB_GP(const char, 0x140ca8f71)) ||  // add_label_with_icon
        sub_140076850(cmd, GB_GP(const char, 0x140ca8f85))) {  // add_label_with_ele_icon
        out->kind = GB_GP(const char, 0x140ca8fa9);  // label
        out->extra = 0xffffffffull;
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8f9d)) ||  // add_textbox
        sub_140076850(cmd, GB_GP(const char, 0x140ca8faf))) {  // add_smalltext
        out->kind = GB_GP(const char, 0x140ca8fcc);  // text_box
        out->extra = 0xffffffffull;
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8fbd))) {  // add_text_input
        out->extra = 0;
        out->kind = GB_GP(const char, 0x140ca8fd5);  // text_input
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8fe0)) ||  // add_checkbox
        sub_140076850(cmd, GB_GP(const char, 0x140ca8fed))) {  // dud_checkbox
        out->extra = 0;
        out->kind = GB_GP(const char, 0x140ca900c);  // checkbox
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca8ffa))) {  // add_player_picker
        out->extra = 0;
        out->kind = GB_GP(const char, 0x140ca9015);  // player_picker
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca9023))) {  // add_item_picker
        out->extra = 0;
        out->kind = GB_GP(const char, 0x140ca9033);  // item_picker
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca903f))) {  // add_player_info
        out->kind = GB_GP(const char, 0x140ca904f);  // player_info
        out->extra = 0xffffffffull;
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca905b)) ||  // add_achieve
        sub_140076850(cmd, GB_GP(const char, 0x140ca9067))) {  // add_achieve_button
        out->kind = GB_GP(const char, 0x140ca9085);  // achievement
        out->extra = 0xffffffffull;
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca907a))) {  // add_spacer
        out->kind = GB_GP(const char, 0x140ca9091);  // spacer
        out->extra = 0xffffffffull;
        return out;
    }
    if (sub_140076850(cmd, GB_GP(const char, 0x140ca9098))) {  // end_dialog
        out->kind = GB_GP(const char, 0x140ca90a3);  // footer
        out->extra = 0xffffffffull;
        return out;
    }
    out->kind = nullptr;
    out->extra = 0xffffffffull;
    return out;
button:
    out->extra = 0;
    out->kind = GB_GP(const char, 0x140ca8f3f);  // button
    return out;
}

// 0x14077e310: atoi with saturation to int32 (skips \t..\r and spaces, optional sign).
std::int32_t ParseIntSaturated(const char* s) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(s);
    unsigned char c = *p;
    for (;;) {
        while (static_cast<unsigned char>(c - 9) <= 4) c = *++p;
        if (c != 32) break;
        c = *++p;
    }
    bool neg;
    std::int64_t r;
    if ((static_cast<unsigned char>(c - 43) & 0xfd) == 0) {
        neg = (c == 45);
        c = p[1];
        if (static_cast<unsigned char>(c - 48) > 9) {
            r = 0;
            goto done;
        }
        ++p;
    } else {
        neg = false;
        if (static_cast<unsigned char>(c - 48) > 9) return 0;
    }
    r = 0;
    do {
        r = static_cast<std::int64_t>(static_cast<std::int8_t>(c - 48)) + 10 * r;
        if (r > 0x80000000ll) r = 0x80000000ll;
        c = *++p;
    } while (static_cast<unsigned char>(c - 48) <= 9);
done:
    std::int64_t nr = -r;
    if (nr > 0x7fffffffll) nr = 0x7fffffffll;
    if (r < -0x80000000ll) r = -0x80000000ll;
    if (r > 0x7fffffffll) r = 0x7fffffffll;
    if (neg) return static_cast<std::int32_t>(nr);
    return static_cast<std::int32_t>(r);
}

// 0x140780b00: "crime_edit" / "prezgob" / "surgery" dialogs, else 0x14077a3e0.
bool IsSpecialDialogName(const CxxString* name) {
    std::uint64_t len = name->length;
    const char* p = name->ptr;
    if (len == 10) {
        if (F<std::uint64_t>(const_cast<char*>(p), 0) == 0x64655f656d697263ull &&
            F<std::uint16_t>(const_cast<char*>(p), 8) == 0x7469)
            return true;
    } else if (len == 7) {
        if (F<std::uint32_t>(const_cast<char*>(p), 0) == 0x7a657270u &&
            F<std::uint32_t>(const_cast<char*>(p), 3) == 0x626f677au)
            return true;
        if (F<std::uint32_t>(const_cast<char*>(p), 0) == 0x67727573u &&
            F<std::uint32_t>(const_cast<char*>(p), 3) == 0x79726567u)
            return true;
    }
    return sub_14077a3e0(name);
}

// 0x140781170: parse "player_picker_<name>" / "item_picker_<name>".
gt::b452::PickerName* ParsePickerName(gt::b452::PickerName* out, const CxxString* src) {
    out->name.buf[0] = 0;
    out->name.length = 0;
    std::uint64_t len = src->length;
    out->is_player_picker = 0;
    out->is_item_picker = 0;
    out->name.ptr = out->name.buf;
    out->value_28 = 0x100000190ull;
    out->flag_30 = 1;
    if (len == 0) return out;
    struct Guard {
        CxxString* s;
        ~Guard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } guard{&out->name};
    const char* p = src->ptr;
    std::uint64_t m = len <= 0xe ? len : 0xe;
    CxxString tmp;
    if (memcmp(p, GB_GP(const char, 0x140ca912f), m) != 0 || static_cast<std::uint32_t>(m) != 0xe) {
        std::uint64_t m2 = len <= 0xc ? len : 0xc;
        std::uint32_t d = static_cast<std::uint32_t>(m2 - 0xc);
        if ((static_cast<std::uint32_t>(memcmp(p, GB_GP(const char, 0x140ca913e), m2)) | d) != 0) {
            guard.s = nullptr;
            return out;
        }
        out->is_player_picker = 1;
        out->is_item_picker = 1;
        if (len <= 0xb)
            sub_140b99ad0(GB_GP(const char, 0x140ca8c58), GB_GP(const char, 0x140ca8c40), 0xcull, len);
        tmp.ptr = tmp.buf;
        sub_140088440(&tmp, p + 0xc, p + len, 0);
        sub_140ad3540(&out->name, &tmp);
        if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);
        guard.s = nullptr;
        return out;
    }
    out->is_player_picker = 1;
    if (len <= 0xd)
        sub_140b99ad0(GB_GP(const char, 0x140ca8c58), GB_GP(const char, 0x140ca8c40), 0xeull, len);
    std::uint64_t n = len - 0xe;
    std::uint64_t cap = n;
    tmp.ptr = tmp.buf;
    if (n > 0xf) {
        tmp.ptr = static_cast<char*>(sub_140ad2550(&tmp, &cap, 0));
        tmp.capacity = cap;
        memcpy(tmp.ptr, p + 0xe, n);
        n = cap;
    } else if (n == 1) {
        tmp.buf[0] = p[0xe];
    } else if (n != 0) {
        memcpy(tmp.ptr, p + 0xe, n);
        n = cap;
    }
    tmp.ptr[n] = 0;
    tmp.length = n;
    // inlined std::string::operator=(std::string&&)
    char* d = out->name.ptr;
    char* local = out->name.buf;
    char* rest;
    if (tmp.ptr == tmp.buf) {
        if (n != 0) {
            if (n == 1)
                d[0] = tmp.buf[0];
            else
                memcpy(d, tmp.buf, n);
            n = tmp.length;
            d = out->name.ptr;
        }
        d[n] = 0;
        rest = tmp.ptr;
        out->name.length = n;
    } else if (d == local) {
        out->name.ptr = tmp.ptr;
        out->name.length = n;
        out->name.capacity = tmp.capacity;
        tmp.ptr = tmp.buf;
        rest = tmp.buf;
    } else {
        std::uint64_t old_cap = out->name.capacity;
        out->name.ptr = tmp.ptr;
        out->name.length = n;
        out->name.capacity = tmp.capacity;
        if (d != nullptr) {
            tmp.ptr = d;
            tmp.capacity = old_cap;
            rest = d;
        } else {
            tmp.ptr = tmp.buf;
            rest = tmp.buf;
        }
    }
    rest[0] = 0;
    if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);
    guard.s = nullptr;
    return out;
}

// 0x140781900: per-item value lookup (default 200).
std::uint32_t ItemValueForId(std::int32_t id) {
    if (id <= 3038) {
        if (id > 2999) {
            switch (id) {
                case 3000: return 15;
                case 3026: return 30;
                case 3030: return 50;
                case 3032: return 90;
                case 3034: return 120;
                case 3036: return 160;
                case 3038: return 70;
                default: return 200;
            }
        }
        return 200;
    }
    if (id > 3458) {
        if (id == 3814) return 160;
        if (id > 3814) {
            if (id == 3820) return 150;
            return id == 5100 ? 150 : 200;
        }
        if (id == 3620) return 150;
        if (id > 3620) return id == 3746 ? 150 : 200;
        if (id == 3544) return 150;
        return id == 3550 ? 150 : 200;
    }
    if (id <= 3433) {
        if (id == 3226) return 180;
        if (id <= 3226) {
            if (id == 3222) return 120;
            return id == 3224 ? 150 : 200;
        }
        return 200;
    }
    std::uint64_t bit = 1ull << ((static_cast<std::uint8_t>(id) - 106) & 63);
    if ((bit & 0x10055) != 0) return 150;
    if ((bit & 0x440000) != 0) return 100;
    if (id != 3458) return 200;
    return 50;
}

// 0x140781ad0: std::vector<std::string>::_M_assign_aux(first, last).
void StringVectorAssign(gt::b452::StringVector* v, const CxxString* first, const CxxString* last) {
    CxxString* cur = v->begin;
    std::uint64_t bytes = reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first);
    const CxxString* it = first;
    if (static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(cur)) < bytes) {
        if (bytes > 0x7fffffffffffffe0ull) sub_140b99a30(GB_GP(const char, 0x140ca9268));
        CxxString* mem = static_cast<CxxString*>(sub_140af2030(bytes));
        {
            struct Guard {
                void* p;
                std::uint64_t n;
                ~Guard() {
                    if (p != nullptr) sub_140af1ff0(p, n);
                }
            } guard{mem, bytes};
            sub_1402c3f30(first, last, mem);
            guard.p = nullptr;
        }
        CxxString* e = v->end;
        CxxString* b = v->begin;
        if (e != b) {
            for (CxxString* s = b; s != e; ++s)
                if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
            b = v->begin;
        }
        if (b != nullptr)
            sub_140af1ff0(b, reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(b));
        v->begin = mem;
        CxxString* ne = reinterpret_cast<CxxString*>(reinterpret_cast<char*>(mem) + bytes);
        v->end = ne;
        v->cap = ne;
        return;
    }
    CxxString* old_end = v->end;
    std::uint64_t have = reinterpret_cast<char*>(old_end) - reinterpret_cast<char*>(cur);
    if (have < bytes) {
        const CxxString* mid = reinterpret_cast<const CxxString*>(reinterpret_cast<const char*>(first) + have);
        if (first != mid) {
            do {
                sub_140ad2440(cur, it);
                ++it;
                ++cur;
            } while (it != mid);
            old_end = v->end;
        }
        v->end = static_cast<CxxString*>(sub_1402c3f30(mid, last, old_end));
        return;
    }
    if (first != last) {
        do {
            sub_140ad2440(cur, it);
            ++it;
            ++cur;
        } while (last != it);
        old_end = v->end;
    }
    if (cur != old_end) {
        for (CxxString* s = cur; s != old_end; ++s)
            if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
        v->end = cur;
    }
}

// 0x1407862c0: std::__rotate (random access) for 4-byte elements.
gt::b452::Pair16* RotatePair16(gt::b452::Pair16* first, gt::b452::Pair16* middle, gt::b452::Pair16* last) {
    using gt::b452::Pair16;
    auto swp = [](Pair16* a, Pair16* b) {
        Pair16 t = *a;
        *a = *b;
        *b = t;
    };
    if (first == middle) return last;
    if (middle == last) return first;
    std::int64_t n = last - first;
    std::int64_t k = middle - first;
    if (k == n - k) {
        Pair16* a = first;
        Pair16* b = middle;
        do {
            swp(a, b);
            ++a;
            ++b;
        } while (a != middle);
        return middle;
    }
    Pair16* p = first;
    Pair16* ret = first + (last - middle);
    for (;;) {
        if (k < n - k) {
            Pair16* q = p + k;
            for (std::int64_t i = 0; i < n - k; ++i) {
                swp(p, q);
                ++p;
                ++q;
            }
            n %= k;
            if (n == 0) return ret;
            std::int64_t t = n;
            n = k;
            k = t;
            k = n - k;
        } else {
            k = n - k;
            Pair16* q = p + n;
            p = q - k;
            for (std::int64_t i = 0; i < n - k; ++i) {
                --p;
                --q;
                swp(p, q);
            }
            n %= k;
            if (n == 0) return ret;
            std::int64_t t = n;
            n = k;
            k = t;
        }
    }
}

}  // namespace gt::dialogs

GB_HOOK(0x14077cb40, gt::dialogs::OffsetEntriesById)
GB_HOOK(0x14077cc00, gt::dialogs::CountEntriesOfType)
GB_HOOK(0x14077cca0, gt::dialogs::CopyFunctionTriple)
GB_HOOK(0x14077cdf0, gt::dialogs::DestroyFunctionFive)
GB_HOOK(0x14077d3c0, gt::dialogs::ArrowPos)
GB_HOOK(0x14077d410, gt::dialogs::EmoteMoodFromText)
GB_HOOK(0x14077d6c0, gt::dialogs::StripEmoticons)
GB_HOOK(0x14077da30, gt::dialogs::CopyStringAt58)
GB_HOOK(0x14077dae0, gt::dialogs::ListFindByKey)
GB_HOOK(0x14077db10, gt::dialogs::AddEntryPayload)
GB_HOOK(0x14077dec0, gt::dialogs::DialogElementKindFor)
GB_HOOK(0x14077e310, gt::dialogs::ParseIntSaturated)
GB_HOOK(0x140780b00, gt::dialogs::IsSpecialDialogName)
GB_HOOK(0x140781170, gt::dialogs::ParsePickerName)
GB_HOOK(0x140781900, gt::dialogs::ItemValueForId)
GB_HOOK(0x140781ad0, gt::dialogs::StringVectorAssign)
GB_HOOK(0x1407862c0, gt::dialogs::RotatePair16)
