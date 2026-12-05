// Batch gt-0198 (index 197, avatar / players / pets): 0x1402aa9f0, the
// "player picker" / "item picker" overlay builder.  Translated from
// text/chunks/14029f8f0.asm and out/cache/text.dis (Hex-Rays has 34 warnings
// here: it drops the xmm0 float argument/return of sub_1405f2d90 and
// sub_1405c47e0, the float arguments of sub_1405f63c0 / sub_1405f7ba0 and the
// rcx argument of sub_140294e90, so every call was rebuilt from the assembly).
//
// Owner object (opaque, reached with GB_FIELD):
//   +0x030  pointer passed to sub_1402c18b0(.., 1) in item mode
//   +0x1f8  T** (entity holder; *holder is the parent entity)
//   +0x2b8  picker root entity (0xf8 bytes, owned)
//   +0x2c0  byte  is_item_picker
//   +0x2c1  byte  (cleared)
//   +0x2c4  int32 sub_1400eeb70() timestamp
//   +0x2d0  std::string (a3)
//   +0x2f0  std::string (a4)
//   +0x48d  byte  (cleared)
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);            // operator delete(void*, size_t)
void sub_140acf650(void* str);                              // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);             // basic_string::_M_assign
void sub_140075c40(void* str, const char* s, void* alloc);  // basic_string(const char*, const alloc&)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);  // basic_string::_M_construct(p, p+n)
void sub_140001ae0(void* counted);                          // sp_counted_base weak release

// original code
void* sub_140294e90(void* self);
int sub_1400eeb70();
void sub_140781170(void* out, void* name);
void sub_1405eecb0(void* ent, void* vec2, std::uint32_t a, std::uint32_t b);
void sub_1405f16a0(void* ent, std::uint32_t b);
void sub_1405ea620(void* ent, void* name);
void sub_1405f0550(void* ent);
float sub_1405f2d90(float v);
float sub_1405c47e0(float v);
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float a, float b, void* text);
void* sub_1405f7ba0(void* parent, void* name, float a, float b, const char* text, std::uint64_t text_len);
void sub_1405f2600(void* ent, int a, float b);
void sub_1405f2fa0(void* ent);
void sub_1405f47c0(void* ent);
void sub_1405fa930(void* out_vec2, void* ent);
void sub_1405faaa0(void* out_vec2, void* ent);
void* sub_1405f7010(void* parent, void* pos, void* size, std::uint32_t color);
void sub_1400f8280(void* ent, const char* file, std::uint32_t color);
void sub_1405e9a20(void* parent, void* child);
void sub_1405f1f50(void* out_rect, void* ent, int flag);
void* sub_1405cff00(void* vars, void* name);
void sub_1402b9bc0(void* out_fn, void* bound);
void sub_14008b3b0(void* out_conn, void* sig, void* fn);
void sub_1400040b0(void* fn);
std::uint64_t sub_1405ed760(void* ent, int v);
std::uint64_t sub_1402c18b0(void* p, int v);
void sub_1402a2600();
}

namespace gt::avatar {
namespace {

// std::__cxx11::string layout (GCC 16 ABI).
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

// Result of sub_140781170 (0x38 bytes at rsp+0xb0): std::string at +8,
// two ints at +0x28/+0x2c and a byte at +0x30.
struct PickerLayout {
    std::uint64_t value_0;
    RawString str_8;
    std::uint32_t value_28;
    std::uint32_t value_2c;
    std::uint8_t value_30;
    std::uint8_t pad_31[7];
};
static_assert(sizeof(PickerLayout) == 0x38);

struct Vec2 {
    float x, y;
};

struct BoundMemFn {  // boost::bind(&T::fn, self): pmf ptr, adj, this
    void* fn;
    std::uint64_t adj;
    void* self;
};

struct alignas(16) FnStorage {  // boost::function object built by sub_1402b9bc0
    std::uint8_t bytes[0x40];
};

struct Connection {  // boost::signals2::connection (weak_ptr)
    void* px;
    void* counted;
};

inline float C(std::uint64_t va) { return *reinterpret_cast<const volatile float*>(GB_GP(const float, va)); }

}  // namespace

// 0x1402aa9f0
std::uint64_t ShowPicker(char* self, char is_item, void* name_a, std::uint64_t* text_b) {
    void** holder = GB_FIELD(void**, self, 0x1f8);
    if (holder == nullptr || *holder == nullptr || GB_FIELD(void*, self, 0x2b8) != nullptr)
        return reinterpret_cast<std::uint64_t>(holder);

    std::uint8_t alloc_tag[8];
    RawString s;          // rsp+0x90
    PickerLayout lay;     // rsp+0xb0

    sub_140294e90(self);
    sub_140ad2440(self + 0x2d0, name_a);
    sub_140ad2440(self + 0x2f0, text_b);
    GB_FIELD(char, self, 0x2c0) = is_item;
    GB_FIELD(std::uint8_t, self, 0x2c1) = 0;
    GB_FIELD(std::int32_t, self, 0x2c4) = sub_1400eeb70();
    GB_FIELD(std::uint8_t, self, 0x48d) = 0;
    sub_140075c40(&s, is_item ? GB_GP(const char, 0x140c15790) : GB_GP(const char, 0x140c15781), alloc_tag);
    try {
        sub_140781170(&lay, &s);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    sub_140acf650(&s);
    try {
        Vec2 v;
        v.y = 0.0f;
        v.x = static_cast<float>(*GB_G(int*, 0x140d099a0));
        void* parent = GB_FIELD(void*, self, 0x1f8);
        if (parent != nullptr) parent = *static_cast<void**>(parent);
        sub_1405eecb0(parent, &v, lay.value_28, lay.value_2c);
        parent = GB_FIELD(void*, self, 0x1f8);
        if (parent != nullptr) parent = *static_cast<void**>(parent);
        sub_1405f16a0(parent, lay.value_30);
    } catch (...) {
        sub_140acf650(&lay.str_8);
        throw;
    }
    sub_140acf650(&lay.str_8);

    void* root = sub_140af2030(0xf8);
    RawString nm;  // rsp+0xb0
    try {
        sub_140075c40(&nm, is_item ? GB_GP(const char, 0x140c15abd) : GB_GP(const char, 0x140c15ac6), &s);
    } catch (...) {
        sub_140af1ff0(root, 0xf8);
        throw;
    }
    try {
        sub_1405ea620(root, &nm);
    } catch (...) {
        sub_140acf650(&nm);
        sub_140af1ff0(root, 0xf8);
        throw;
    }
    void* old = GB_FIELD(void*, self, 0x2b8);
    GB_FIELD(void*, self, 0x2b8) = root;
    if (old != nullptr) {
        try {
            sub_1405f0550(old);
        } catch (...) {
            sub_140acf650(&nm);
            throw;
        }
        sub_140af1ff0(old, 0xf8);
    }
    sub_140acf650(&nm);

    const float scale = sub_1405f2d90(C(0x140c15ed4));  // xmm7

    float k;  // xmm5 / xmm6
    if (is_item != 0) {
        s.ptr = s.buf;
        sub_1400883a0(&s, reinterpret_cast<const char*>(text_b[0]), text_b[1]);
        k = C(0x140c15e58);
    } else {
        sub_140075c40(&s, GB_GP(const char, 0x140c15ad1), alloc_tag);
        k = C(0x140c15f30);
    }
    const float k6 = k;
    const float fy = static_cast<float>(*GB_G(int*, 0x140d099b0)) * k;
    const float fx = static_cast<float>(*GB_G(int*, 0x140d099a0)) * C(0x140c15e68);

    void* label;
    try {
        RawString lbl;
        sub_140075c40(&lbl, GB_GP(const char, 0x140c15982), alloc_tag);
        try {
            label = sub_1405f63c0(GB_FIELD(void*, self, 0x2b8), lbl.ptr, lbl.len, fx, fy, &s);
        } catch (...) {
            sub_140acf650(&lbl);
            throw;
        }
        sub_140acf650(&lbl);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    sub_140acf650(&s);

    sub_1405f2600(label, 1, scale);
    sub_1405f2fa0(label);
    {
        Vec2 sz, pos;
        sub_1405fa930(&sz, label);
        const float w = sz.x;
        sub_1405faaa0(&pos, label);
        Vec2 p, z;
        const float ox = C(0x140c15e68) * w + C(0x140c15f60);
        p.x = pos.x - ox;
        p.y = pos.y - C(0x140c15f34);
        z.x = w + C(0x140c15f50);
        z.y = sz.y + C(0x140c15f54);
        void* box = sub_1405f7010(GB_FIELD(void*, self, 0x2b8), &p, &z, 0x9f7d27a0u);
        sub_1400f8280(box, GB_GP(const char, 0x140c15ade), 0xccb887ffu);
        sub_1405e9a20(GB_FIELD(void*, self, 0x2b8), box);
    }
    float rect[4];  // rsp+0x50
    sub_1405f1f50(rect, label, 0);

    float by = static_cast<float>(*GB_G(int*, 0x140d099b0));
    const float bx = static_cast<float>(*GB_G(int*, 0x140d099a0)) * C(0x140c15e68);
    if (is_item != 0) {
        const float r = sub_1405c47e0(C(0x140c15ec4));
        const float d = rect[3] - rect[1];
        by = by * k6;
        by = by + r;
        by = by + d;
        by = by + C(0x140c15f38);
    } else {
        by = by * C(0x140c15f3c);
    }

    void* button;
    sub_140075c40(&s, GB_GP(const char, 0x140c15af7), alloc_tag);
    try {
        RawString bn;
        sub_140075c40(&bn, GB_GP(const char, 0x140c15afe), alloc_tag);
        try {
            button = sub_1405f7ba0(GB_FIELD(void*, self, 0x2b8), &bn, bx, by, s.ptr, s.len);
        } catch (...) {
            sub_140acf650(&bn);
            throw;
        }
        sub_140acf650(&bn);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    sub_140acf650(&s);

    sub_1405f2600(button, 1, scale);
    sub_1405f2fa0(button);
    sub_1405f47c0(button);
    {
        Vec2 sz, pos;
        sub_1405fa930(&sz, button);
        const float w = sz.x;
        sub_1405faaa0(&pos, button);
        Vec2 p, z;
        const float ox = C(0x140c15e68) * w + C(0x140c15ec4);
        p.x = pos.x - ox;
        p.y = pos.y - C(0x140c15f40);
        z.x = w + C(0x140c15f60);
        z.y = sz.y + C(0x140c15f64);
        void* box = sub_1405f7010(GB_FIELD(void*, self, 0x2b8), &p, &z, 0x703f0ffu);
        sub_1400f8280(box, GB_GP(const char, 0x140c15b0c), 0x703f0ffu);
        sub_1405e9a20(GB_FIELD(void*, self, 0x2b8), box);
    }

    sub_140075c40(&s, GB_GP(const char, 0x140c15971), alloc_tag);
    try {
        char* var = static_cast<char*>(sub_1405cff00(static_cast<char*>(button) + 0x78, &s));
        BoundMemFn b;
        b.fn = reinterpret_cast<void*>(&sub_1402a2600);
        b.adj = 0;
        b.self = self;
        FnStorage fn;
        sub_1402b9bc0(&fn, &b);
        Connection conn;
        try {
            sub_14008b3b0(&conn, GB_FIELD(void*, var, 0x18), &fn);
        } catch (...) {
            sub_1400040b0(&fn);
            throw;
        }
        if (conn.counted != nullptr) sub_140001ae0(conn.counted);
        sub_1400040b0(&fn);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    sub_140acf650(&s);

    const std::uint64_t r = sub_1405ed760(GB_FIELD(void*, self, 0x2b8), 1);
    if (is_item != 0) return sub_1402c18b0(GB_FIELD(void*, self, 0x30), 1);
    return r;
}

}  // namespace gt::avatar

GB_HOOK(0x1402aa9f0, gt::avatar::ShowPicker)
