// Batch gt-0017 (index 16): 0x1400504b0 .. 0x140055920.
//
// App-level helpers around the world camera / inventory / quick slots and
// three built-in verification drivers ("Native camera avatar screen",
// "Live desktop DROP" / "Inventory flows", "Native pause network").
// Every std::string is handled exactly like the original inline code:
// construction/append/dispose through the ORIGINAL libstdc++ out-of-line
// members, string literals whose contents matter only are taken from their
// original addresses.  Floating point compares follow the comiss/ucomiss
// parity behaviour of the original (NaN handling noted where it differs
// from the naive C expression).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::PauseVerifyCtx;
using gt::inventory::Vec2f;

// ---- original libstdc++ / CRT members ------------------------------------
// std::__cxx11::basic_string<char>::reserve(size_type)
extern "C" void sub_140ad2260(CxxString* self, std::uint64_t n);
// std::__cxx11::basic_string<char>::_M_append(const char*, size_type)
extern "C" CxxString* sub_140ad2390(CxxString* self, const char* s, std::uint64_t n);
// std::__cxx11::basic_string<char>::_M_create(size_type&, size_type)
extern "C" char* sub_140ad2550(CxxString* self, std::uint64_t* capacity, std::uint64_t old_capacity);
// std::__cxx11::basic_string<char>::_M_dispose()
extern "C" void sub_140acf650(CxxString* self);
// operator delete(void*, size_t)
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);
// std::__throw_length_error(const char*)
extern "C" [[noreturn]] void sub_140b99a30(const char* what);

// ---- original game / engine functions -------------------------------------
extern "C" void sub_140305160(const char* fmt, ...);   // LogMsg
extern "C" void sub_1405c0d60(const char* fmt, ...);   // LogError
extern "C" std::uint64_t sub_1401d9720(void* camera, void* avatar, void* avatar2);
extern "C" Vec2f* sub_1405faaa0(Vec2f* out, void* entity);
extern "C" Vec2f* sub_1405fa930(Vec2f* out, void* entity);
extern "C" float sub_1401536d0(void* p);
extern "C" Vec2f* sub_1402ade20(Vec2f* out, void* menu, CxxString* name);
extern "C" Vec2f* sub_14028aa20(Vec2f* out, void* menu, CxxString* name);
extern "C" bool sub_1402ad230(void* menu);
extern "C" std::uint32_t sub_140008db0(void* menu);
extern "C" void sub_140075c40(CxxString* out, const char* s, void* alloc);
extern "C" void sub_140061ac0(void* app, float x, float y);
extern "C" void sub_1400ed0b0(void* app, float x, float y);
extern "C" void* sub_1402e5470(void* root, const char* name);
extern "C" std::uint32_t sub_1405f3040(void* entity);
extern "C" Vec2f* sub_1405c0e40(Vec2f* out, Vec2f* size, std::uint32_t alignment);
extern "C" std::uint64_t sub_140071a80(void* app, void* a2, std::uint64_t a3, std::uint64_t a4);
extern "C" bool sub_140621c50();
extern "C" std::uint64_t sub_14006ccd0(void* app, std::uint32_t item, std::uint32_t flags);
extern "C" void sub_140062020(void* app, std::uint32_t item, std::uint32_t a3);
extern "C" void* sub_140aec890(void* node, void* header);  // _Rb_tree_rebalance_for_erase
extern "C" std::uint32_t sub_140857740(std::uint32_t item);
extern "C" std::uint64_t sub_14032a580(void* p, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4);
extern "C" void* sub_1400883a0(CxxString* self, const char* p, std::uint64_t n);  // _M_construct<true>
extern "C" std::uint64_t sub_140a3ac60(CxxString* self, const char* s, std::uint64_t pos, std::uint64_t n);
extern "C" char* getenv(const char* name) noexcept;  // import thunk 0x1409e1638
extern "C" void sub_1405d3270(std::uint32_t a1, float x, float y, std::uint32_t a4);
extern "C" void sub_1400057b0(void* ctrl);
extern "C" void sub_140077ce0(void* ctrl);
extern "C" void sub_140072850(void* app, std::uint32_t key);
extern "C" bool sub_1402f7930(void* chat);
extern "C" float sub_1402f7950(void* chat);
extern "C" void* sub_1405cfad0(void* vars, CxxString* name);
extern "C" void sub_140088ca0(void* sig, void* variant);
extern "C" bool sub_14028ab60(void* menu);
extern "C" bool sub_14010cf70(void* p);
extern "C" bool sub_140153620(void* p);
extern "C" void sub_140026e50(void* app);
extern "C" void sub_14006c8d0(void* app);
extern "C" void sub_14006c980(void* app);
extern "C" void sub_14006c810(void* app);
extern "C" std::uint64_t sub_14077cc00(void* p, std::uint32_t kind);

namespace gt::inventory {

namespace {

template <class T>
inline T& At(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}
inline std::uint8_t* P8(const void* base, std::uintptr_t off) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline const char* Str(std::uint64_t va) {
    return GB_GP(const char, va);
}

constexpr std::uint64_t kMaxStr = 0x7ffffffffffffffeull;

// Destroys a string through the original _M_dispose when the scope is left
// (normal path: equivalent to the original inline "free if not local").
struct StrGuard {
    CxxString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void StrInitEmpty(CxxString* s) {
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->length = 0;
}

// Inline std::string(const char*) construction as the original emits it
// (strlen, local buffer or _M_create, memcpy, terminator; no null check).
inline void StrFromCStr(CxxString* s, const char* text) {
    s->ptr = s->buf;
    std::uint64_t len = std::strlen(text);
    std::uint64_t cap = len;
    char* dst;
    if (len > 0xF) {
        dst = sub_140ad2550(s, &cap, 0);
        s->ptr = dst;
        s->capacity = cap;
        std::memcpy(dst, text, len);
        len = cap;
        dst = s->ptr;
    } else if (len == 1) {
        s->buf[0] = text[0];
        dst = s->buf;
    } else if (len == 0) {
        dst = s->buf;
    } else {
        std::memcpy(s->buf, text, len);
        len = cap;
        dst = s->ptr;
    }
    dst[len] = 0;
    s->length = len;
}

constexpr char kDigits[201] =
    "00010203040506070809101112131415161718192021222324252627282930313233343536373839"
    "40414243444546474849505152535455565758596061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

// std::__detail::__to_chars_10_impl
inline void ToChars10(char* first, std::uint32_t len, std::uint32_t val) {
    std::uint32_t pos = len - 1;
    while (val >= 100) {
        std::uint32_t num = (val % 100) * 2;
        val /= 100;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (val >= 10) {
        std::uint32_t num = val * 2;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1400504b0: std::string QuickSlotsToString(holder) -> "[a b c d ]" built
// from the four u16 quick slots at (*holder)+0x32..+0x39 (hidden result).
CxxString* QuickSlotsToString(CxxString* out, void** holder) {
    std::uint8_t* base = static_cast<std::uint8_t*>(*holder);
    const std::uint16_t* it = reinterpret_cast<const std::uint16_t*>(base + 0x32);
    const std::uint16_t* end = reinterpret_cast<const std::uint16_t*>(base + 0x3a);

    CxxString acc;
    acc.ptr = acc.buf;
    acc.length = 1;
    acc.buf[0] = '[';
    acc.buf[1] = 0;
    StrGuard acc_guard{&acc, true};
    do {
        std::uint32_t v = *it;
        std::uint64_t n;
        if (v <= 9) n = 1;
        else if (v <= 99) n = 2;
        else if (v <= 999) n = 3;
        else n = 5 - (v < 10000 ? 1 : 0);
        CxxString num;
        num.ptr = num.buf;
        num.buf[0] = 0;
        num.length = 0;
        StrGuard num_guard{&num, true};
        sub_140ad2260(&num, n);
        ToChars10(num.ptr, static_cast<std::uint32_t>(n), v);
        num.ptr[n] = 0;
        num.length = n;
        CxxString* r = sub_140ad2390(&num, Str(0x140bb5270), 1);  // " "
        // std::string tmp = std::move(*r);
        CxxString tmp;
        tmp.ptr = tmp.buf;
        if (r->ptr != r->buf) {
            tmp.ptr = r->ptr;
            tmp.capacity = r->capacity;
        } else {
            std::uint32_t cnt = static_cast<std::uint32_t>(r->length + 1) & 0x3f;
            for (std::uint32_t i = 0; i < cnt; ++i) tmp.buf[i] = r->buf[i];
        }
        tmp.length = r->length;
        r->length = 0;
        r->buf[0] = 0;
        r->ptr = r->buf;
        StrGuard tmp_guard{&tmp, true};
        if (kMaxStr - acc.length < tmp.length) sub_140b99a30(Str(0x140bb5272));
        sub_140ad2390(&acc, tmp.ptr, tmp.length);
        ++it;
    } while (it != end);

    StrInitEmpty(out);
    StrGuard out_guard{out, true};
    std::uint64_t len = acc.length;
    sub_140ad2260(out, len + 1);
    if (kMaxStr - out->length < len) sub_140b99a30(Str(0x140bb5272));
    sub_140ad2390(out, acc.ptr, len);
    if (out->length == kMaxStr) sub_140b99a30(Str(0x140bb5272));
    sub_140ad2390(out, Str(0x140bb5287), 1);  // "]"
    out_guard.armed = false;
    return out;
}

// ---------------------------------------------------------------------------
// 0x1400509e0: true when the dialog element `name` of the menu at App+0xbb38
// is present (its position x > -9999).
bool DialogElementPresent(void* app, const char* name) {
    void* menu = P8(app, 0xbb38);
    CxxString s;
    StrFromCStr(&s, name);
    Vec2f pos;
    {
        StrGuard g{&s, true};
        sub_1402ade20(&pos, menu, &s);
    }
    return pos.x > -9999.0f;
}

// ---------------------------------------------------------------------------
// 0x140050b00: "Native camera avatar screen" check.  Returns the failure
// message or nullptr (PASS) and logs the full measurement line.
const char* CheckCameraAvatarScreen(void* app, void* world, void* avatar, const char* label) {
    std::uint64_t screen = sub_1401d9720(P8(app, 0x2220), avatar, avatar);
    float zoom = At<float>(app, 0x3ca0);
    float cam_y = At<float>(app, 0x3cc4);
    float ui_console = At<float>(app, 0x3cbc);
    float ui_inventory = At<float>(app, 0x3cb8);
    float scr_w = static_cast<float>(**GB_GP(std::int32_t*, 0x140d099a0));
    float scr_h = static_cast<float>(**GB_GP(std::int32_t*, 0x140d099b0));
    float expected_y = ((ui_console + ui_inventory) * 0.5f) - 32.0f;
    float cam_x = At<float>(app, 0x3cc0);
    bool clamp_t = 0.0f >= cam_y;
    float lim_y = static_cast<float>(At<std::uint32_t>(world, 0x3c)) * 32.0f - scr_h / zoom;
    bool clamp_b = cam_y >= lim_y;
    bool clamp_l = 0.0f >= cam_x;
    float lim_x = static_cast<float>(At<std::uint32_t>(world, 0x38)) * 32.0f - scr_w / zoom;
    bool clamp_r = cam_x >= lim_x;

    Vec2f tmp;
    float inv = 0.0f;
    if (void* e = At<void*>(app, 0xc2a8)) {
        sub_1405faaa0(&tmp, e);
        inv = tmp.y;
    }
    std::uint32_t sx_bits = static_cast<std::uint32_t>(screen);
    std::uint32_t sy_bits = static_cast<std::uint32_t>(screen >> 32);
    float sx, sy;
    std::memcpy(&sx, &sx_bits, 4);
    std::memcpy(&sy, &sy_bits, 4);

    const char* msg;
    if (!(inv + At<float>(app, 0xc31c) == ui_inventory) ||
        !(sub_1401536d0(P8(app, 0xdc00)) == ui_console) || !(ui_inventory > 0.0f)) {
        msg = Str(0x140bb5290);  // camera HUD bounds ... not fed ...
    } else if (!(sx >= 0.0f) || !(scr_w >= sx) || !(sy >= 0.0f) || !(scr_h >= sy)) {
        msg = Str(0x140bb5340);  // avatar is outside the screen ...
    } else {
        msg = nullptr;
        if (!clamp_t && !clamp_b) {
            float d = sy - expected_y;
            if (__builtin_fabsf(d) > 1.5f) {
                msg = Str(0x140bb53f0);  // avatar screen y differs ...
            } else if (0.25f * scr_h > sy || sy > 0.75f * scr_h) {
                msg = Str(0x140bb52f0);  // vertical band
            }
        } else if (0.0f >= cam_y) {
            if (sy > expected_y + 1.5f) msg = Str(0x140bb53b8);  // edge-clamped ...
        } else {
            if (expected_y - 1.5f > sy) msg = Str(0x140bb53b8);
        }
        if (msg == nullptr && !clamp_l && !clamp_r) {
            float d = sx - 0.5f * scr_w;
            if (__builtin_fabsf(d) > 1.5f) msg = Str(0x140bb5378);  // avatar screen x ...
        }
    }
    const char* sep = msg ? Str(0x140bb52e9) : Str(0x140bb52ec);  // ": " / ""
    const char* msg_text = msg ? msg : Str(0x140bb52ec);

    float inv_view;
    if (void* e = At<void*>(app, 0xc2c8)) {
        sub_1405faaa0(&tmp, e);
        inv_view = tmp.y;
        for (void* i = At<void*>(At<void*>(app, 0xc2c8), 0xd0); i != nullptr;) {
            sub_1405faaa0(&tmp, i);
            i = At<void*>(i, 0xd0);
            inv_view = inv_view + tmp.y;
        }
        At<float>(app, 0xc290) = inv_view;
    } else {
        inv_view = At<float>(app, 0xc290);
    }
    double native_console;
    if (At<std::uint64_t>(app, 0xe640) != 0 && At<void*>(app, 0xe690) != nullptr) {
        sub_1405faaa0(&tmp, At<void*>(app, 0xe690));
        native_console = static_cast<double>(tmp.y);
    } else {
        native_console = 0.0;
    }
    float native_inv = 0.0f;
    if (void* e = At<void*>(app, 0xc2a8)) {
        sub_1405faaa0(&tmp, e);
        native_inv = tmp.y;
    }
    native_inv = native_inv + At<float>(app, 0xc31c);

    sub_140305160(Str(0x140bb5448), msg ? Str(0x140bb5437) : Str(0x140bb543c), label,
                  At<std::uint32_t>(world, 0x38), At<std::uint32_t>(world, 0x3c),
                  static_cast<double>(scr_w), static_cast<double>(scr_h), static_cast<double>(zoom),
                  static_cast<double>(At<float>(app, 0x3cc0)),
                  static_cast<double>(At<float>(app, 0x3cc4)),
                  static_cast<double>(At<float>(avatar, 0x28)),
                  static_cast<double>(At<float>(avatar, 0x2c)), static_cast<double>(sx),
                  static_cast<double>(sy), static_cast<double>(expected_y),
                  static_cast<double>(ui_inventory), static_cast<double>(ui_console),
                  static_cast<double>(native_inv), native_console, static_cast<double>(inv_view),
                  static_cast<std::int32_t>(clamp_t), static_cast<std::int32_t>(clamp_b),
                  static_cast<std::int32_t>(clamp_l), static_cast<std::int32_t>(clamp_r), sep,
                  msg_text);
    return msg;
}

// ---------------------------------------------------------------------------
// 0x140051120: world-entry driver: closes the daily news ("gazette") dialog
// with its OK button once it has been shown for > 300 ms.
std::uint32_t WorldEntryCloseGazette(void* app, bool allow_fallback) {
    if (At<std::uint8_t>(app, 0xca08) != 0) return 0;
    void* menu = P8(app, 0xbb38);
    bool active = sub_1402ad230(menu);
    std::uint32_t r = 0;
    if (active && At<std::uint64_t>(app, 0xbf30) == 7) {
        const std::uint8_t* name = At<const std::uint8_t*>(app, 0xbf28);
        std::uint32_t w0, w3;
        std::memcpy(&w0, name, 4);
        std::memcpy(&w3, name + 3, 4);
        if (w0 == 0x657a6167 && w3 == 0x65747465 &&  // "gazette"
            static_cast<std::uint32_t>(At<std::int32_t>(app, 0xd2dc) - 30) > 2) {
            std::int32_t now = At<std::int32_t>(app, 0x1cc);
            std::int32_t& since = GB_G(std::int32_t, 0x140dec3f8);
            if (since == 0) since = (now != 0) ? now : 1;
            std::uint32_t ready = sub_140008db0(menu);
            r = ready;
            if (static_cast<std::uint8_t>(ready) == 0) return active;
            if (static_cast<std::uint32_t>(now - since) <= 0x12c) return r;
            std::uint8_t ready_b = static_cast<std::uint8_t>(ready);
            CxxString s;
            std::uint8_t alloc;
            sub_140075c40(&s, Str(0x140bb5554), &alloc);  // "button_ok"
            Vec2f pos;
            {
                StrGuard g{&s, true};
                sub_1402ade20(&pos, menu, &s);
            }
            if (!(pos.x >= 0.0f)) return ready_b;
            sub_140061ac0(app, pos.x, pos.y);
            sub_1400ed0b0(app, pos.x, pos.y);
            since = 0;
            sub_140305160(Str(0x140bb5560));
            return ready_b;
        }
    }
    GB_G(std::int32_t, 0x140dec3f8) = 0;
    if (!allow_fallback) return 0;
    if (At<std::int32_t>(app, 0xe08) == 6) {
        std::int32_t t = At<std::int32_t>(app, 0xd2f4);
        if (t != 0) r = static_cast<std::uint32_t>(At<std::int32_t>(app, 0x1cc) - t) <= 0x9c3;
    }
    return r;
}

// ---------------------------------------------------------------------------
// 0x140051320: centre of the "TouchRight" widget, clamped to
// [1,1] .. [screenW-1, screenH-2]; (-1,-1) when the widget does not exist.
Vec2f* TouchRightCentre(Vec2f* out, void* app) {
    void* w = sub_1402e5470(P8(app, 0xc698), Str(0x140bb55ae));  // "TouchRight"
    if (w == nullptr) {
        out->x = -1.0f;
        out->y = -1.0f;
        return out;
    }
    Vec2f size;
    sub_1405fa930(&size, w);
    float hx = size.x * 0.5f;
    float hy = size.y * 0.5f;
    std::uint32_t align = sub_1405f3040(w);
    Vec2f off;
    sub_1405c0e40(&off, &size, align);
    Vec2f pos;
    sub_1405faaa0(&pos, w);
    float vx = (pos.x - off.x) + hx;
    float vy = (pos.y - off.y) + hy;
    if (vx < 1.0f) vx = 1.0f;
    if (vy < 1.0f) vy = 1.0f;
    float lx = static_cast<float>(**GB_GP(std::int32_t*, 0x140d099a0)) + -1.0f;
    float ly = static_cast<float>(**GB_GP(std::int32_t*, 0x140d099b0)) + -2.0f;
    if (lx < vx) vx = lx;
    if (ly < vy) vy = ly;
    out->x = vx;
    out->y = vy;
    return out;
}

// ---------------------------------------------------------------------------
// 0x140051440: forward to 0x140071a80(*holder, a2, 0, 0) (tail call).
std::uint64_t ForwardToApp71a80(void** holder, void* a2) {
    return sub_140071a80(*holder, a2, 0, 0);
}

// ---------------------------------------------------------------------------
// 0x140051450: remove the item entry `item` from the App map at +0xcb00 and
// notify +0x3d60 (or forward to 0x14006ccd0 when 0x140621c50 says so).
std::uint64_t RemoveItemEntry(void** holder, std::uint32_t item, std::uint32_t flags) {
    std::uint8_t* app = static_cast<std::uint8_t*>(*holder);
    if (sub_140621c50()) return sub_14006ccd0(app, item, static_cast<std::uint16_t>(flags));
    sub_140062020(app, item, 0);
    std::uint8_t* node = At<std::uint8_t*>(app, 0xcb08);
    if (node == nullptr) return 0;
    std::uint8_t* header = app + 0xcb00;
    std::uint8_t* best = header;
    std::int32_t key = static_cast<std::int32_t>(item);
    while (node != nullptr) {
        if (key > At<std::int32_t>(node, 0x20)) {
            node = At<std::uint8_t*>(node, 0x18);
        } else {
            best = node;
            node = At<std::uint8_t*>(node, 0x10);
        }
    }
    if (header == best || key < At<std::int32_t>(best, 0x20)) return 0;
    void* erased = sub_140aec890(best, header);
    sub_140af1ff0(erased, 0x28);
    At<std::uint64_t>(app, 0xcb20) -= 1;
    std::uint32_t mode = (flags & 3u) * 4u + 1u;
    std::uint32_t arg = (flags & 0xc0u) != 0 ? mode : 0u;
    void* sink = At<void*>(app, 0x3d60);
    if (sink == nullptr) return mode;
    std::uint32_t id = sub_140857740(item);
    return sub_14032a580(sink, id, 0, arg);
}

// ---------------------------------------------------------------------------
// 0x140054fa0: "Native entry delivery counters" check.  Returns the byte at
// App+0xd2c0 (non-zero) when a mismatch is logged, 0 on success.
std::uint32_t CheckEntryDeliveryCounters(void** holder) {
    std::uint8_t* app = static_cast<std::uint8_t*>(*holder);
    std::uint8_t* head = app + 0x4040;
    std::uint64_t has_exit = 0;
    for (std::uint8_t* n = At<std::uint8_t*>(app, 0x4040); n != head; n = At<std::uint8_t*>(n, 0)) {
        if (At<std::int32_t>(n, 0x10) == -1) {
            CxxString s;
            s.ptr = s.buf;
            sub_1400883a0(&s, At<const char*>(n, 0x68), At<std::uint64_t>(n, 0x70));
            std::uint64_t pos;
            {
                StrGuard g{&s, true};
                pos = sub_140a3ac60(&s, Str(0x140bb62b4), 0, 4);  // "EXIT"
            }
            app = static_cast<std::uint8_t*>(*holder);
            has_exit = (pos != ~0ull) ? 1 : 0;
            break;
        }
    }
    std::uint32_t result = At<std::uint8_t>(app, 0xd2c0);
    if (static_cast<std::uint8_t>(result) == 0) return result;

    bool check_env = false;
    if ((At<std::uint8_t>(app, 0xd1ef) != 0 || At<std::uint8_t>(app, 0xd2c8) != 0) &&
        At<std::int32_t>(app, 0xd2b8) == 1) {
        check_env = true;
    } else {
        std::uint64_t bubbles = At<std::uint64_t>(app, 0x4050);
        std::uint32_t labels = At<std::uint32_t>(app, 0xb4fc);
        if (has_exit + 1 == bubbles && bubbles == labels) check_env = true;
    }
    if (check_env) {
        char* env = getenv(Str(0x140bb62b9));  // GT_VERIFY_WRENCH_WORLDLOCK
        app = static_cast<std::uint8_t*>(*holder);
        std::int32_t phase = At<std::int32_t>(app, 0xd2b8);
        std::uint32_t summaries = At<std::uint32_t>(app, 0x10e38);
        std::uint32_t sounds = At<std::uint32_t>(app, 0x10e34);
        std::uint32_t need;
        bool ok = false;
        if (env == nullptr) {
            if (phase == 1) {
                if (summaries == 1) { need = 1; ok = true; }
            } else if (summaries == 2) {
                need = 3;
                ok = true;
            }
        } else {
            if (phase == 1) {
                need = 1;
                if (summaries != 0) ok = true;
            } else if (summaries > 1) {
                need = 3;
                ok = true;
            }
        }
        if (ok && sounds >= need) return 0;
    }
    sub_140305160(Str(0x140bb62d8), At<std::uint32_t>(app, 0xd2b8), At<std::uint64_t>(app, 0x4050),
                  has_exit, At<std::uint32_t>(app, 0xb4fc), At<std::uint32_t>(app, 0x10e38),
                  At<std::uint32_t>(app, 0x10e34));
    return result;
}

// ---------------------------------------------------------------------------
// 0x140055160: move assignment of a 0xf4-byte record (scalars, three
// shared_ptr control blocks, two std::strings, one vector).
namespace {

inline void SpRelease(void* ctrl) {
    if (ctrl == nullptr) return;
    if (At<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        At<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(P8(ctrl, 8)), 1,
                                  __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Moves a 16-byte shared_ptr (ptr, ctrl) and returns the destination's old
// control block, read after the source was cleared (as the original does).
inline void* Move16(std::uint8_t* dst, std::uint8_t* src) {
    std::uint64_t q[2];
    std::memcpy(q, src, 16);
    std::memset(src, 0, 16);
    void* old = At<void*>(dst, 8);
    std::memcpy(dst, q, 16);
    return old;
}

// libstdc++ basic_string::operator=(basic_string&&)
inline void StrMoveAssign(CxxString* d, CxxString* s) {
    if (s->ptr != s->buf) {
        char* old = d->ptr;
        std::uint64_t old_cap = d->capacity;
        bool d_local = old == d->buf;
        d->ptr = s->ptr;
        d->length = s->length;
        d->capacity = s->capacity;
        if (!d_local && old != nullptr) {
            s->ptr = old;
            s->capacity = old_cap;
        } else {
            s->ptr = s->buf;
        }
    } else if (s != d) {
        std::uint64_t n = s->length;
        if (n != 0) {
            if (n == 1) d->ptr[0] = s->ptr[0];
            else std::memcpy(d->ptr, s->ptr, n);
        }
        n = s->length;
        d->ptr[n] = 0;
        d->length = n;
    }
    s->ptr[0] = 0;
    s->length = 0;
}

}  // namespace

std::uint64_t RecordMoveAssign(std::uint8_t* d, std::uint8_t* s) {
    std::uint16_t w0 = At<std::uint16_t>(s, 0);
    std::uint8_t blk[16];
    std::memcpy(blk, s + 4, 16);
    At<std::uint16_t>(d, 0) = w0;
    std::uint16_t w2 = At<std::uint16_t>(s, 2);
    std::memcpy(d + 4, blk, 16);
    At<std::uint16_t>(d, 2) = w2;
    At<std::uint16_t>(d, 0x14) = At<std::uint16_t>(s, 0x14);
    At<std::uint16_t>(d, 0x16) = At<std::uint16_t>(s, 0x16);
    At<std::uint16_t>(d, 0x18) = At<std::uint16_t>(s, 0x18);
    At<std::uint16_t>(d, 0x1a) = At<std::uint16_t>(s, 0x1a);
    At<std::uint8_t>(d, 0x1c) = At<std::uint8_t>(s, 0x1c);
    At<std::uint32_t>(d, 0x20) = At<std::uint32_t>(s, 0x20);

    void* old = Move16(d + 0x28, s + 0x28);
    if (old != nullptr) sub_1400057b0(old);
    old = Move16(d + 0x38, s + 0x38);
    SpRelease(old);
    old = Move16(d + 0x48, s + 0x48);
    SpRelease(old);

    At<std::uint32_t>(d, 0x58) = At<std::uint32_t>(s, 0x58);
    StrMoveAssign(reinterpret_cast<CxxString*>(d + 0x60), reinterpret_cast<CxxString*>(s + 0x60));
    StrMoveAssign(reinterpret_cast<CxxString*>(d + 0x80), reinterpret_cast<CxxString*>(s + 0x80));

    At<std::uint8_t>(d, 0xa0) = At<std::uint8_t>(s, 0xa0);
    std::uint8_t* old_begin = At<std::uint8_t*>(d, 0xa8);
    std::uint8_t* old_eos = At<std::uint8_t*>(d, 0xb8);
    std::memcpy(d + 0xa8, s + 0xa8, 16);
    At<std::uint64_t>(d, 0xb8) = At<std::uint64_t>(s, 0xb8);
    At<std::uint64_t>(s, 0xb8) = 0;
    std::memset(s + 0xa8, 0, 16);
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(old_eos - old_begin));

    At<std::uint8_t>(d, 0xc0) = At<std::uint8_t>(s, 0xc0);
    At<std::uint16_t>(d, 0xc2) = At<std::uint16_t>(s, 0xc2);
    At<std::uint16_t>(d, 0xc4) = At<std::uint16_t>(s, 0xc4);
    At<std::uint32_t>(d, 0xc8) = At<std::uint32_t>(s, 0xc8);
    At<std::uint8_t>(d, 0xcc) = At<std::uint8_t>(s, 0xcc);
    At<std::uint32_t>(d, 0xd0) = At<std::uint32_t>(s, 0xd0);  // float bits
    At<std::uint32_t>(d, 0xd4) = At<std::uint32_t>(s, 0xd4);  // float bits
    At<std::uint8_t>(d, 0xd8) = At<std::uint8_t>(s, 0xd8);
    At<std::uint32_t>(d, 0xdc) = At<std::uint32_t>(s, 0xdc);
    At<std::uint32_t>(d, 0xe0) = At<std::uint32_t>(s, 0xe0);
    At<std::uint8_t>(d, 0xe4) = At<std::uint8_t>(s, 0xe4);
    At<std::uint32_t>(d, 0xe8) = At<std::uint32_t>(s, 0xe8);
    At<std::uint32_t>(d, 0xec) = At<std::uint32_t>(s, 0xec);
    At<std::uint8_t>(d, 0xf0) = At<std::uint8_t>(s, 0xf0);
    std::uint16_t last = At<std::uint16_t>(s, 0xf2);
    At<std::uint16_t>(d, 0xf2) = last;
    return last;
}

// ---------------------------------------------------------------------------
// 0x1400557c0: tap the pause-menu button `name` (menu at App+0xbaa8) and
// advance the pause verification phase.  Returns the App pointer.
void* PauseVerifyTapButton(PauseVerifyCtx* ctx, const char* name) {
    void* menu = P8(ctx->app, 0xbaa8);
    CxxString s;
    StrFromCStr(&s, name);
    Vec2f pos;
    {
        StrGuard g{&s, true};
        sub_14028aa20(&pos, menu, &s);
    }
    sub_140061ac0(ctx->app, pos.x, pos.y);
    std::uint8_t* app = static_cast<std::uint8_t*>(ctx->app);
    At<std::uint8_t>(app, 0x11448) = 0;
    sub_1405d3270(1, pos.x, pos.y, 0);
    app = static_cast<std::uint8_t*>(ctx->app);
    std::uint32_t now = *ctx->now;
    At<std::uint32_t>(app, 0xca0c) += 1;
    At<std::uint32_t>(app, 0xca28) = now;
    return app;
}

// ---------------------------------------------------------------------------
// 0x140055920: "Native pause network verification" state machine.
// Returns 1 = PASS (done), 0 = continue, 0xffffffff = failure (logged).
namespace {
inline std::uint32_t PauseFail(std::uint64_t msg_va) {
    sub_1405c0d60(Str(0x140bb64e0), Str(msg_va));
    return 0xffffffffu;
}
inline bool MenuOpen(std::uint8_t* app) {  // *(App+0xbab8) && **(App+0xbab8)
    std::uint64_t* p = At<std::uint64_t*>(app, 0xbab8);
    return p != nullptr && *p != 0;
}
}  // namespace

std::uint32_t PauseNetworkVerifyStep(std::uint8_t* app) {
    std::uint32_t phase = At<std::uint32_t>(app, 0xca0c);
    if (phase == 17) return 1;
    std::uint8_t* node = At<std::uint8_t*>(app, 0xed80);
    if (node == nullptr) return 0;
    std::uint8_t* header = app + 0xed78;
    std::int32_t key = At<std::int32_t>(app, 0xedb8);
    std::uint8_t* av = header;
    while (node != nullptr) {
        if (key > At<std::int32_t>(node, 0x20)) {
            node = At<std::uint8_t*>(node, 0x18);
        } else {
            av = node;
            node = At<std::uint8_t*>(node, 0x10);
        }
    }
    if (header == av || key < At<std::int32_t>(av, 0x20)) return 0;

    std::uint32_t now = At<std::uint32_t>(app, 0x1cc);
    PauseVerifyCtx ctx{app, &now};
    auto advance = [&](std::uint32_t key_code) {
        sub_140072850(app, key_code);
        At<std::uint32_t>(app, 0xca0c) += 1;
        At<std::uint32_t>(app, 0xca28) = now;
        return 0u;
    };
    auto sub_advance = [&]() {
        At<std::uint32_t>(app, 0xca18) += 1;
        At<std::uint32_t>(app, 0xca28) = now;
        return 0u;
    };
    std::uint32_t elapsed = now - At<std::uint32_t>(app, 0xca28);

    switch (phase) {
    case 0: {
        if (At<std::int32_t>(app, 0xe08) != 6 || At<std::uint8_t>(av, 0x2f1) == 0 ||
            At<std::uint8_t>(av, 0xf4) == 0 || At<std::uint32_t>(av, 0x30) != 0xaac3ffffu)
            return phase;
        if (At<std::uint8_t>(app, 0xf160) != 0) return PauseFail(0x140bb64c0);
        if (At<std::uint64_t>(app, 0xc898) != 0) return PauseFail(0x140bb6506);
        sub_140072850(app, 13);
        void* chat = P8(app, 0xc778);
        if (!sub_1402f7930(chat)) return PauseFail(0x140bb6524);
        sub_140072850(app, 27);
        if (sub_1402f7930(chat) || MenuOpen(app)) return PauseFail(0x140bb6548);
        At<std::uint32_t>(app, 0x3c6c) = 0;
        CxxString s;
        std::uint8_t alloc[32];
        sub_140075c40(&s, Str(0x140bb6538), alloc);  // "tankid_checkbox"
        std::uint8_t* v;
        {
            StrGuard g{&s, true};
            v = static_cast<std::uint8_t*>(sub_1405cfad0(P8(app, 0xd5a8), &s));
        }
        std::uint8_t* sig = At<std::uint8_t*>(v, 0x40);
        if (At<std::int32_t>(v, 0) == 0) {
            At<std::int32_t>(v, 0) = 5;
            At<std::int32_t>(v, 0x10) = 0;
            if (sig != nullptr) {
                sub_140088ca0(At<void*>(sig, 8), v);
                sig = At<std::uint8_t*>(v, 0x40);
            }
        }
        std::int32_t saved = At<std::int32_t>(v, 0x10);
        At<std::int32_t>(v, 0) = 5;
        At<std::int32_t>(v, 0x10) = 1;
        if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), v);
        sub_140072850(app, 27);
        sig = At<std::uint8_t*>(v, 0x40);
        At<std::int32_t>(v, 0x10) = saved;
        At<std::int32_t>(v, 0) = 5;
        if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), v);
        At<std::uint32_t>(app, 0xca0c) += 1;
        At<std::uint32_t>(app, 0xca28) = now;
        return phase;
    }
    case 1: {
        std::int32_t sub = At<std::int32_t>(app, 0xca18);
        if (sub == 0) {
            if (elapsed <= 0x4f) return 0;
            if (!MenuOpen(app) || At<std::uint8_t>(app, 0xbb04) != 0) return PauseFail(0x140bb6585);
            void* menu = P8(app, 0xbaa8);
            if (!sub_14028ab60(menu)) return PauseFail(0x140bb6585);
            std::uint8_t a1, a2;
            CxxString s1;
            sub_140075c40(&s1, Str(0x140bb657e), &a1);  // "growID"
            bool stale;
            {
                StrGuard g1{&s1, true};
                Vec2f p1;
                sub_14028aa20(&p1, menu, &s1);
                if (0.0f > p1.x) {
                    stale = true;
                } else {
                    CxxString s2;
                    sub_140075c40(&s2, Str(0x140bb659c), &a2);  // "mainStore"
                    StrGuard g2{&s2, true};
                    Vec2f p2;
                    sub_14028aa20(&p2, menu, &s2);
                    stale = p2.x >= 0.0f;  // jb: x < 0 or NaN continues
                }
            }
            if (stale) return PauseFail(0x140bb65a8);
            sub_140072850(app, 27);
            if (MenuOpen(app) && At<std::uint8_t>(app, 0xbb04) != 0) return sub_advance();
            return PauseFail(0x140bb65e0);
        }
        if (sub == 1) {
            if (elapsed <= 0x1c1) {
                sub_140072850(app, 27);
                if (!MenuOpen(app) || At<std::uint8_t>(app, 0xbb04) == 0) return PauseFail(0x140bb6600);
                return 0;
            }
            if (elapsed <= 0x257) return 0;
            if (MenuOpen(app)) return PauseFail(0x140bb6626);
            if (0.0f >= sub_1401536d0(P8(app, 0xdc00))) return PauseFail(0x140bb6640);
            if (0.0f >= sub_1402f7950(P8(app, 0xc778))) return PauseFail(0x140bb6640);
            sub_140072850(app, 27);
            return sub_advance();
        }
        if (sub == 2) {
            if (elapsed <= 0x257) return 0;
            if (!MenuOpen(app) || At<std::uint8_t>(app, 0xbb04) != 0) return PauseFail(0x140bb6664);
            void* console = P8(app, 0xdc00);
            if (!(sub_1401536d0(console) == 0.0f)) return PauseFail(0x140bb6664);
            if (!sub_140153620(console)) return PauseFail(0x140bb6678);
            if (sub_1402f7950(P8(app, 0xc778)) > 0.01f) return PauseFail(0x140bb6678);
            sub_140026e50(app);
            if (!(sub_1401536d0(console) == 0.0f)) return PauseFail(0x140bb66a1);
            sub_140072850(app, 27);
            if (MenuOpen(app) && At<std::uint8_t>(app, 0xbb04) == 0) return PauseFail(0x140bb66c0);
            return sub_advance();
        }
        if (elapsed <= 0x257) return 0;
        if (MenuOpen(app)) return PauseFail(0x140bb66e0);
        if (0.0f >= sub_1401536d0(P8(app, 0xdc00))) return PauseFail(0x140bb6700);
        if (0.0f >= sub_1402f7950(P8(app, 0xc778))) return PauseFail(0x140bb6700);
        sub_140072850(app, 27);
        PauseVerifyTapButton(&ctx, Str(0x140bb66f7));  // "Back"
        return 0;
    }
    case 2:
        if (elapsed <= 0x257) return 0;
        if (At<std::int32_t>(app, 0xe08) != 6 || MenuOpen(app)) return PauseFail(0x140bb6725);
        if (0.0f >= sub_1401536d0(P8(app, 0xdc00))) return PauseFail(0x140bb6740);
        if (0.0f >= sub_1402f7950(P8(app, 0xc778))) return PauseFail(0x140bb6740);
        return advance(27);
    case 3:
        if (elapsed > 0x257) PauseVerifyTapButton(&ctx, Str(0x140bb6762));  // "Options"
        return 0;
    case 4:
        if (elapsed <= 0x2bb) return 0;
        if (At<std::int32_t>(app, 0xe08) != 1 || At<std::uint8_t>(app, 0xca00) == 0 ||
            At<std::uint8_t>(app, 0xedbc) == 0 || !sub_14010cf70(P8(app, 0xd4e0)))
            return PauseFail(0x140bb676a);
        if (sub_1401536d0(P8(app, 0xdc00)) == 0.0f) return advance(27);
        return PauseFail(0x140bb6780);
    case 5:
        if (elapsed <= 0x1f3) {
            if (At<std::int32_t>(app, 0xe08) == 6) {
                sub_140072850(app, 27);
                if (MenuOpen(app)) return PauseFail(0x140bb67a0);
            }
            return 0;
        }
        if (elapsed <= 0x257) return 0;
        if (At<std::int32_t>(app, 0xe08) != 6 || At<std::uint8_t>(app, 0xca00) != 0)
            return PauseFail(0x140bb67d0);
        if (0.0f >= sub_1401536d0(P8(app, 0xdc00))) return PauseFail(0x140bb67f8);
        return advance(0x4000004f);
    case 6:
        if (elapsed <= 0x12b) return 0;
        sub_14006c810(app);
        return advance(27);
    case 7:
        if (elapsed <= 0x257) return 0;
        PauseVerifyTapButton(&ctx, Str(0x140bb681a));  // "Respawn"
        return 0;
    case 8:
        if (At<std::uint8_t>(av, 0x31c) != 0 && At<std::int32_t>(av, 0x310) == 2) {
            At<std::uint32_t>(app, 0xca2c) = At<std::uint32_t>(av, 0x50);
            At<std::uint32_t>(app, 0xca30) = At<std::uint32_t>(av, 0x54);
            return advance(0x40000050);
        }
        if (elapsed <= 0x3e8) return 0;
        return PauseFail(0x140bb6822);
    case 9:
        if (elapsed <= 0x577) return 0;
        if (At<std::int32_t>(av, 0x310) != 2 || At<std::uint8_t>(av, 0x31c) == 0 ||
            At<float>(av, 0x50) != At<float>(app, 0xca2c) ||
            At<float>(av, 0x54) != At<float>(app, 0xca30))
            return PauseFail(0x140bb6840);
        if (sub_14077cc00(P8(app, 0x4058), 3) != 1 || At<std::int32_t>(app, 0xb4f8) != 1)
            return PauseFail(0x140bb6860);
        sub_14006c980(app);
        At<std::uint32_t>(app, 0xca0c) += 1;
        At<std::uint32_t>(app, 0xca28) = now;
        return 0;
    case 10: {
        if (elapsed <= 0x3e7) return 0;
        bool ok = At<std::int32_t>(av, 0x310) == 0 && At<std::uint8_t>(av, 0x31c) == 0 &&
                  At<std::uint8_t>(av, 0x2f1) != 0 && At<float>(av, 0x54) == 738.0f;
        if (ok) {
            float x = At<float>(av, 0x50);
            std::int32_t tx = static_cast<std::int32_t>(0.03125f * x);
            ok = x == static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(tx) << 5));
            if (ok) {
                std::uint8_t* tiles = At<std::uint8_t*>(app, 0xec98);
                std::int64_t idx = static_cast<std::int32_t>(tx + 2300);
                ok = At<std::uint16_t>(tiles + idx * 0xf8, 0x14) == 6;
            }
        }
        if (!ok) return PauseFail(0x140bb6888);
        if (At<std::int32_t>(app, 0x3c6c) != 2 || At<std::uint8_t>(app, 0xca09) == 0)
            return PauseFail(0x140bb68b0);
        float vol = At<float>(app, 0x3c78);
        if (!(vol >= 0.0f) || !(1.0f >= vol)) return PauseFail(0x140bb68b0);
        At<std::uint32_t>(app, 0xca28) = now;
        At<std::uint32_t>(app, 0xca0c) = 11;
        return 0;
    }
    case 11:
        if (elapsed <= 0x2bb) return 0;
        return advance(32);
    case 12:
        if (elapsed <= 0x4f) return 0;
        sub_14006c8d0(app);
        // jb after comiss: taken for y < 738 and for NaN
        if (At<std::uint8_t>(av, 0x2f1) == 0 && !(At<float>(av, 0x54) >= 738.0f)) return advance(27);
        return PauseFail(0x140bb68d8);
    case 13:
        if (elapsed <= 0x63) return 0;
        PauseVerifyTapButton(&ctx, Str(0x140bb681a));  // "Respawn"
        return 0;
    case 14:
        if (At<std::uint8_t>(av, 0x31c) == 0 || At<std::int32_t>(av, 0x310) != 2) {
            if (elapsed <= 0x3e8) return 0;
            return PauseFail(0x140bb68ef);
        }
        if (At<std::uint8_t>(av, 0x2f1) != 0 || At<float>(av, 0x54) >= 738.0f)
            return PauseFail(0x140bb6907);
        At<std::uint32_t>(app, 0xca2c) = At<std::uint32_t>(av, 0x50);
        At<std::uint32_t>(app, 0xca30) = At<std::uint32_t>(av, 0x54);
        return advance(0x40000050);
    case 15:
        if (elapsed <= 0x257) return 0;
        if (At<std::int32_t>(av, 0x310) != 2 || At<std::uint8_t>(av, 0x31c) == 0 ||
            At<float>(app, 0xca30) >= At<float>(av, 0x54) ||
            At<float>(av, 0x50) != At<float>(app, 0xca2c))
            return PauseFail(0x140bb6928);
        if (sub_14077cc00(P8(app, 0x4058), 3) <= 1 || At<std::uint32_t>(app, 0xb4f8) <= 1)
            return PauseFail(0x140bb6952);
        sub_14006c980(app);
        At<std::uint32_t>(app, 0xca0c) += 1;
        At<std::uint32_t>(app, 0xca28) = now;
        return 0;
    case 16:
        if (elapsed <= 0x63f) return 0;
        if (At<std::int32_t>(av, 0x310) != 0 || At<std::uint8_t>(av, 0x31c) != 0 ||
            At<std::uint8_t>(av, 0x2f1) == 0 || At<float>(av, 0x54) != 738.0f)
            return PauseFail(0x140bb6970);
        if (At<std::int32_t>(app, 0x3c6c) != 5 || At<std::uint8_t>(app, 0xca09) == 0)
            return PauseFail(0x140bb6ac0);
        sub_140305160(Str(0x140bb6998));
        At<std::uint32_t>(app, 0xca0c) += 1;
        At<std::uint32_t>(app, 0xd2f0) = now;
        return 1;
    default:
        return 0;
    }
}

}  // namespace gt::inventory

GB_HOOK(0x1400504b0, gt::inventory::QuickSlotsToString)
GB_HOOK(0x1400509e0, gt::inventory::DialogElementPresent)
GB_HOOK(0x140050b00, gt::inventory::CheckCameraAvatarScreen)
GB_HOOK(0x140051120, gt::inventory::WorldEntryCloseGazette)
GB_HOOK(0x140051320, gt::inventory::TouchRightCentre)
GB_HOOK(0x140051440, gt::inventory::ForwardToApp71a80)
GB_HOOK(0x140051450, gt::inventory::RemoveItemEntry)
GB_HOOK(0x140054fa0, gt::inventory::CheckEntryDeliveryCounters)
GB_HOOK(0x140055160, gt::inventory::RecordMoveAssign)
GB_HOOK(0x1400557c0, gt::inventory::PauseVerifyTapButton)
GB_HOOK(0x140055920, gt::inventory::PauseNetworkVerifyStep)
