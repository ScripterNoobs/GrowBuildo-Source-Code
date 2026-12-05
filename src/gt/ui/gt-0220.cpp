// Batch gt-0220 (index 219, 0x140305160 .. 0x140306800): notification popup
// helpers (stderr log, click handlers, NOTIFICATION_LAYOUT JSON dump) and the
// bitmap_write screenshot helper (glReadPixels -> SDL surface -> BMP).
//
// Every function was checked against text/chunks/140305152.asm /
// out/cache/text.dis; Hex-Rays dropped several arguments (ostream inserts,
// GetPos2D/GetSize2D hidden result pointers, the Vec2 -> JSON helper).
//
//   0x140305160  LogMsg: vsnprintf into 4 KiB, fprintf(stderr, "%s\n")
//   0x1403051d0  VariantList click handler: move entity by size2d.y/2 + H
//   0x1403053f0  VariantList click handler for the notification tip
//   0x140305610  NOTIFICATION_LAYOUT JSON dump (inlined std::ostringstream,
//                precision 9)
//   0x140306800  bitmap_write(path, w, h)
//
// Proton layouts used here (GB_FIELD access):
//   Variant (shared/util/Variant.h): +0x00 m_type, +0x08 m_pVoid,
//     +0x10 m_var, +0x40 m_pSig_onChanged; sizeof 0x48.
//     Types: 1 FLOAT, 3 VECTOR2, 5 UINT32, 6 ENTITY.
//   VariantList: Variant[...] at +0x00 (Get(1) at +0x48).
//   Entity: +0x28 std::string m_name, +0x48 (ptr, +0x10 = panel entity),
//     +0x78 VariantDB.
//   EntityComponent: +0x40 VariantDB; OverlayRender component +0xc8 = data
//     with two floats at +0x7c / +0x80.
//   Globals: *0x140d099a0 / *0x140d099b0 = int32 screen width / height.
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

#define F(T, B, O) GB_FIELD(T, B, O)

namespace gt::ui {
namespace {
struct Vec2 {
    float x;
    float y;
};
static_assert(sizeof(Vec2) == 8);

struct Str {
    char* p;
    u64 len;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(sizeof(Str) == 0x20);
}  // namespace
}  // namespace gt::ui

using gt::ui::Str;
using gt::ui::Vec2;

extern "C" {
int sub_140305160(const char* fmt, ...);                                    // LogMsg -> stderr
int sub_1409d58e0(char* buf, u64 size, const char* fmt, va_list va);        // vsnprintf
int sub_1409d2b30(void* file, const char* fmt, ...);                        // fprintf
void* sub_140088ca0(void* sig_impl, void* variant);                         // signal(Variant*) invoke
void* sub_1405e9310(void* ent, Str* name);                                  // Entity::GetEntityByName
void* sub_1405e98f0(void* ent, Str* name);                                  // Entity::GetComponentByName
char* sub_1405cfad0(void* var_db, Str* name);                               // VariantDB::GetVar
Vec2* sub_1405faaa0(Vec2* out, void* ent);                                  // GetPos2DEntity
Vec2* sub_1405fa930(Vec2* out, void* ent);                                  // GetSize2DEntity
void* sub_1405f1340(void* ent);
void* sub_1405ef120(void* ent, Vec2* v, int arg);
void* sub_1405f3f70(void* ent, int ms, int delay);
void* sub_1405f3ae0(void* ent, int a, int ms, int b, int c);
u32 sub_1405bf190();                                                        // GetTick
Str* sub_140303340(Str* out, const Vec2* v);                                // Vec2 -> "[x,y]"
void* sub_140008d50();                                                      // GetApp
char* sub_14062d9c0(void* p);
char* sub_14062d950(void* p);
void* sub_140075c40(Str* s, const char* text, void* alloc);                 // string(const char*)
void sub_1400883a0(Str* s, const char* p, u64 n);                           // string::_M_construct
char* sub_140ad2550(Str* s, u64* cap, u64 old_cap);                         // string::_M_create
void sub_140acf650(Str* s);                                                 // string::_M_dispose
void sub_140acf670(Str* s, u64 pos, u64 n1, const char* p, u64 n2);         // string::_M_replace
void sub_140ad2440(Str* dst, const Str* src);                               // string::_M_assign
void sub_140ae79c0(void* ios);                                              // ios_base::ios_base
void sub_140ae7a60(void* ios);                                              // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                                    // basic_ios::init
void sub_140ace190(void* loc);                                              // locale::locale
void sub_140ace280(void* loc);                                              // locale::~locale
void sub_140ae3bf0(void* oss);                                              // ~basic_ostringstream
void* sub_140aeb180(void* os, const char* s, i64 n);                        // __ostream_insert
void* sub_140a8c550(void* os, double v);                                    // ostream::_M_insert<double>
void* sub_140a8b4b0(void* os, char c);                                      // ostream::put
void* sub_140a8db10(void* os, int v);                                       // ostream << int
void* sub_140a8cca0(void* os, u32 v);                                       // ostream << unsigned
[[noreturn]] void sub_140b99a30(const char* msg);                           // __throw_length_error
void* sub_140af2030(u64 size);                                              // operator new
void sub_140af1ff0(void* p, u64 size);                                      // operator delete(void*, size_t)
void* __acrt_iob_func(unsigned idx);

struct SDL_SurfaceGb;
__declspec(dllimport) void __stdcall glReadPixels(int x, int y, int w, int h, unsigned format,
                                                  unsigned type, void* pixels);
SDL_SurfaceGb* SDL_CreateRGBSurfaceWithFormat(u32 flags, int w, int h, int depth, u32 format);
void* SDL_RWFromFile(const char* file, const char* mode);
int SDL_SaveBMP_RW(SDL_SurfaceGb* s, void* dst, int freedst);
void SDL_FreeSurface(SDL_SurfaceGb* s);
}

namespace gt::ui {
namespace {

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::string local: built by 0x140075c40 (or by hand), destroyed inline on
// the normal path or by out-of-line _M_dispose; landing pads use _M_dispose.
struct StrL {
    Str s;
    bool live;
    StrL() : live(true) {
        s.p = s.buf;
        s.len = 0;
        s.buf[0] = 0;
    }
    explicit StrL(const char* text) : live(true) {
        char a;
        sub_140075c40(&s, text, &a);
    }
    ~StrL() {
        if (live) sub_140acf650(&s);
    }
    void Destroy() {
        StrDestroyInline(&s);
        live = false;
    }
    void Dispose() {
        sub_140acf650(&s);
        live = false;
    }
};

inline void VariantFireChanged(char* v) {
    char* sig = F(char*, v, 0x40);
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 0x8), v);
}

// Variant::GetEntity() as inlined: TYPE_UNUSED -> Set((Entity*)NULL).
inline char* VariantGetEntity(char* v) {
    if (F(std::int32_t, v, 0x00) == 0) {
        char* sig = F(char*, v, 0x40);
        F(std::int32_t, v, 0x00) = 6;
        F(void*, v, 0x08) = nullptr;
        if (sig == nullptr) return nullptr;
        sub_140088ca0(F(void*, sig, 0x8), v);
    }
    return F(char*, v, 0x08);
}

// Variant::GetVector2() as inlined: TYPE_UNUSED -> Set(CL_Vec2f(0,0)).
inline Vec2 VariantGetVector2(char* v) {
    if (F(std::int32_t, v, 0x00) == 0) {
        F(std::int32_t, v, 0x00) = 3;
        F(u64, v, 0x10) = 0;
        VariantFireChanged(v);
    }
    return F(Vec2, v, 0x10);
}

// Variant::GetUINT32() as inlined.
inline u32 VariantGetUINT32(char* v) {
    if (F(std::int32_t, v, 0x00) == 0) {
        F(std::int32_t, v, 0x00) = 5;
        F(u32, v, 0x10) = 0;
        VariantFireChanged(v);
    }
    return F(u32, v, 0x10);
}

// Variant::GetFloat() as inlined.
inline float VariantGetFloat(char* v) {
    if (F(std::int32_t, v, 0x00) == 0) {
        F(std::int32_t, v, 0x00) = 1;
        F(u32, v, 0x10) = 0;
        VariantFireChanged(v);
    }
    return F(float, v, 0x10);
}

// Inlined std::ostringstream (GCC __cxx11), 0x180 bytes on the stack
// (same layout as gt-0219 0x140303340).
struct OSS {
    u64 os_vptr;         // +0x00
    u64 sb_vptr;         // +0x08
    u64 sb_ptrs[6];      // +0x10 eback gptr egptr pbase pptr epptr
    u64 sb_locale;       // +0x40
    u32 sb_mode;         // +0x48
    u32 pad_4c;
    Str sb_str;          // +0x50
    u64 ios[0x110 / 8];  // +0x70 basic_ios<char>
};
static_assert(offsetof(OSS, sb_locale) == 0x40);
static_assert(offsetof(OSS, sb_str) == 0x50);
static_assert(offsetof(OSS, ios) == 0x70);
static_assert(sizeof(OSS) == 0x180);

struct OssVt {
    u64 oss;
    u64 vtt1;
    u64 vtt2;
};

inline OssVt OssConstruct(OSS* s) {
    OssVt v;
    v.oss = *GB_G(u64*, 0x140d08cf0);
    char* ios = reinterpret_cast<char*>(s->ios);
    sub_140ae79c0(ios);
    std::memset(ios + 0xe8, 0, 0x20);
    F(u16, ios, 0xe0) = 0;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    F(u64, ios, 0xd8) = 0;
    u64* vtt = *GB_G(u64**, 0x140d07dd0);
    v.vtt1 = vtt[1];
    v.vtt2 = vtt[2];
    s->os_vptr = v.vtt1;
    F(u64, s, F(i64, v.vtt1, -0x18)) = v.vtt2;
    sub_140ae89c0(ios, nullptr);
    s->os_vptr = v.oss + 0x18;
    s->sb_vptr = *GB_G(u64*, 0x140d08f30) + 0x10;
    for (int i = 0; i < 6; ++i) s->sb_ptrs[i] = 0;
    F(u64, ios, 0) = v.oss + 0x40;
    sub_140ace190(&s->sb_locale);
    s->sb_mode = 0x10;
    s->sb_str.buf[0] = 0;
    s->sb_vptr = *GB_G(u64*, 0x140d08cc0) + 0x10;
    s->sb_str.p = s->sb_str.buf;
    s->sb_str.len = 0;
    sub_140ae89c0(ios, &s->sb_vptr);
    return v;
}

inline void OssDestroy(OSS* s, const OssVt& v) {
    char* ios = reinterpret_cast<char*>(s->ios);
    s->os_vptr = v.oss + 0x18;
    F(u64, ios, 0) = v.oss + 0x40;
    StrDestroyInline(&s->sb_str);
    s->sb_vptr = *GB_G(u64*, 0x140d08f30) + 0x10;
    sub_140ace280(&s->sb_locale);
    s->os_vptr = v.vtt1;
    F(u64, s, F(i64, v.vtt1, -0x18)) = v.vtt2;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
}

struct OssGuard {
    OSS* s;
    ~OssGuard() {
        if (s != nullptr) sub_140ae3bf0(s);
    }
};

// os << c (inlined operator<<(ostream&, char)); returns the stream used next.
inline void* PutChar(void* os, char c) {
    char tmp = c;
    i64 vb = F(i64, F(u64, os, 0), -0x18);
    if (F(u64, os, vb + 0x10) != 0) return sub_140aeb180(os, &tmp, 1);
    sub_140a8b4b0(os, c);
    return os;
}

inline void* Ins(void* os, const char* s, i64 n) { return sub_140aeb180(os, s, n); }
inline void* InsStr(void* os, const Str& s) {
    return sub_140aeb180(os, s.p, static_cast<i64>(s.len));
}

}  // namespace

// 0x140305160: printf-style log to stderr ("%s\n").
int LogMsg(const char* fmt, ...) {
    char buf[4104];
    va_list va;
    va_start(va, fmt);
    sub_1409d58e0(buf, 4096, fmt, va);
    va_end(va);
    void* err = __acrt_iob_func(2);
    return sub_1409d2b30(err, GB_GP(const char, 0x140c1f691), buf);
}

// 0x1403051d0: click handler (VariantList*): logs, then moves the clicked
// entity to (0, size2d.y * 0.5 + screen height) and fades.
void* OnEntityClickedMove(char* vlist) {
    char* ent = VariantGetEntity(vlist + 0x48);
    {
        StrL name;
        sub_1400883a0(&name.s, F(const char*, ent, 0x28), F(u64, ent, 0x30));
        sub_140305160(GB_GP(const char, 0x140c1f695), name.s.p);
        name.Destroy();
    }
    sub_1405f1340(ent);
    std::int32_t g = **GB_GP(std::int32_t*, 0x140d099b0);
    float h;
    {
        StrL key;
        std::memcpy(key.s.buf, "size2d", 7);
        key.s.len = 6;
        h = VariantGetVector2(sub_1405cfad0(ent + 0x78, &key.s)).y;
        key.Destroy();
    }
    Vec2 pos;
    pos.x = 0.0f;
    pos.y = h * GB_G(float, 0x140c203a4) + static_cast<float>(g);
    sub_1405ef120(ent, &pos, 0);
    return sub_1405f3f70(ent, 600, 0);
}

// 0x1403053f0: click handler for the notification tip (VariantList*).
void* OnNotificationClicked(char* vlist) {
    char* ent = VariantGetEntity(vlist + 0x48);
    {
        StrL name;
        sub_1400883a0(&name.s, F(const char*, ent, 0x28), F(u64, ent, 0x30));
        sub_140305160(GB_GP(const char, 0x140c1f695), name.s.p);
        name.Destroy();
    }
    sub_1405f1340(ent);
    void* image;
    {
        StrL key;
        u64 cap = 0x11;
        key.s.p = sub_140ad2550(&key.s, &cap, 0);
        key.s.cap = cap;
        std::memcpy(key.s.p, "NotificationImage", 17);
        key.s.p[cap] = 0;
        key.s.len = cap;
        image = sub_1405e9310(ent, &key.s);
        key.Destroy();
    }
    void* tap;
    {
        StrL key;
        std::memcpy(key.s.buf, "NotificationTap", 16);
        key.s.len = 15;
        tap = sub_1405e9310(ent, &key.s);
        key.live = false;  // the original never frees this SSO string
    }
    u32 tick = sub_1405bf190();
    if (tap != nullptr) {
        sub_1405f3ae0(tap, 1, 300, 0, static_cast<int>(tick));
        sub_1405f3f70(tap, 300, static_cast<int>(tick));
    }
    Vec2 img_pos;
    sub_1405faaa0(&img_pos, image);
    float y = static_cast<float>(**GB_GP(std::int32_t*, 0x140d099b0));
    Vec2 img_size;
    sub_1405fa930(&img_size, image);
    y = y + img_size.y;
    Vec2 pos;
    pos.x = img_pos.x;
    pos.y = y;
    sub_1405ef120(image, &pos, 0);
    sub_1405f3ae0(ent, 0, 600, 0, 0);
    return sub_1405f3f70(ent, 600, 0);
}

// 0x140305610: dumps the notification layout as JSON
// ("NOTIFICATION_LAYOUT %s").
void LogNotificationLayout(char* root, bool tip) {
    char* image;
    {
        StrL key(tip ? GB_GP(const char, 0x140c1f6a7) : GB_GP(const char, 0x140c1f6b9));
        image = static_cast<char*>(sub_1405e9310(root, &key.s));
        key.Destroy();
    }
    char* text;
    if (tip) {
        StrL key(GB_GP(const char, 0x140c1f6d4));
        text = static_cast<char*>(sub_1405e9310(image, &key.s));
        key.Dispose();
    } else {
        StrL key(GB_GP(const char, 0x140c1f6e5));
        text = static_cast<char*>(sub_1405e9310(root, &key.s));
        key.Dispose();
    }
    char* text_box;
    {
        StrL key(GB_GP(const char, 0x140c1f6ea));
        text_box = static_cast<char*>(sub_1405e98f0(text, &key.s));
        key.Destroy();
    }
    char* overlay_data;
    {
        StrL key(GB_GP(const char, 0x140c1f6f8));
        char* overlay = static_cast<char*>(sub_1405e98f0(image, &key.s));
        overlay_data = F(char*, overlay, 0xc8);
        key.Destroy();
    }

    OSS os;
    OssVt vt = OssConstruct(&os);
    OssGuard og{&os};
    F(u64, os.ios, 8) = 9;  // precision
    Ins(&os, GB_GP(const char, 0x140c1f706), 7);  // {"tip":
    if (tip)
        Ins(&os, GB_GP(const char, 0x140c1f6c9), 4);
    else
        Ins(&os, GB_GP(const char, 0x140c1f6ce), 5);
    Ins(&os, GB_GP(const char, 0x140c1f70e), 9);  // ,"width":
    void* s = sub_140a8db10(&os, **GB_GP(std::int32_t*, 0x140d099a0));
    Ins(s, GB_GP(const char, 0x140c1f718), 10);  // ,"height":
    s = sub_140a8db10(s, **GB_GP(std::int32_t*, 0x140d099b0));
    Ins(s, GB_GP(const char, 0x140c1f723), 13);  // ,"rawImage":[
    s = sub_140a8c550(s, static_cast<double>(F(float, overlay_data, 0x7c)));
    s = PutChar(s, ',');
    s = sub_140a8c550(s, static_cast<double>(F(float, overlay_data, 0x80)));
    Ins(s, GB_GP(const char, 0x140c1f731), 17);  // ],"fontHeights":[
    {
        char* app = static_cast<char*>(sub_140008d50());
        char* f = sub_14062d9c0(app + 0x2c0);
        s = sub_140a8c550(s, static_cast<double>(F(std::int16_t, f, 0x12)));
    }
    s = PutChar(s, ',');
    {
        char* app = static_cast<char*>(sub_140008d50());
        char* f = sub_14062d950(app + 0x2c0);
        s = sub_140a8c550(s, static_cast<double>(F(std::int16_t, f, 0x12)));
    }
    Ins(s, GB_GP(const char, 0x140c1f743), 12);  // ],"rootPos":
    {
        Vec2 v_root_pos;
        sub_1405faaa0(&v_root_pos, root);
        StrL j_root_pos;
        j_root_pos.live = false;
        sub_140303340(&j_root_pos.s, &v_root_pos);
        j_root_pos.live = true;
        s = InsStr(s, j_root_pos.s);
        Ins(s, GB_GP(const char, 0x140c1f750), 12);  // ,"imagePos":
        Vec2 v_img_pos;
        sub_1405faaa0(&v_img_pos, image);
        StrL j_img_pos;
        j_img_pos.live = false;
        sub_140303340(&j_img_pos.s, &v_img_pos);
        j_img_pos.live = true;
        s = InsStr(s, j_img_pos.s);
        Ins(s, GB_GP(const char, 0x140c1f75d), 13);  // ,"imageSize":
        Vec2 v_img_size;
        sub_1405fa930(&v_img_size, image);
        StrL j_img_size;
        j_img_size.live = false;
        sub_140303340(&j_img_size.s, &v_img_size);
        j_img_size.live = true;
        s = InsStr(s, j_img_size.s);
        Ins(s, GB_GP(const char, 0x140c1f76b), 14);  // ,"imageScale":
        StrL k_scale(GB_GP(const char, 0x140c1f77a));
        Vec2 v_scale = VariantGetVector2(sub_1405cfad0(image + 0x78, &k_scale.s));
        StrL j_scale;
        j_scale.live = false;
        sub_140303340(&j_scale.s, &v_scale);
        j_scale.live = true;
        s = InsStr(s, j_scale.s);
        Ins(s, GB_GP(const char, 0x140c1f782), 11);  // ,"textPos":
        Vec2 v_text_pos;
        sub_1405faaa0(&v_text_pos, text);
        StrL j_text_pos;
        j_text_pos.live = false;
        sub_140303340(&j_text_pos.s, &v_text_pos);
        j_text_pos.live = true;
        s = InsStr(s, j_text_pos.s);
        Ins(s, GB_GP(const char, 0x140c1f78e), 12);  // ,"textSize":
        Vec2 v_text_size;
        sub_1405fa930(&v_text_size, text);
        StrL j_text_size;
        j_text_size.live = false;
        sub_140303340(&j_text_size.s, &v_text_size);
        j_text_size.live = true;
        s = InsStr(s, j_text_size.s);
        Ins(s, GB_GP(const char, 0x140c1f79b), 8);  // ,"font":
        StrL k_font(GB_GP(const char, 0x140c1f7a4));
        char* db = text_box + 0x40;
        s = sub_140a8cca0(s, VariantGetUINT32(sub_1405cfad0(db, &k_font.s)));
        Ins(s, GB_GP(const char, 0x140c1f7a9), 13);  // ,"fontScale":
        StrL k_font_scale(GB_GP(const char, 0x140c1f7b7));
        s = sub_140a8c550(s, static_cast<double>(VariantGetFloat(sub_1405cfad0(db, &k_font_scale.s))));
        Ins(s, GB_GP(const char, 0x140c1f7c1), 17);  // ,"textAlignment":
        StrL k_align(GB_GP(const char, 0x140c1f7d3));
        sub_140a8cca0(s, VariantGetUINT32(sub_1405cfad0(db, &k_align.s)));
        k_align.Destroy();
        k_font_scale.Destroy();
        k_font.Destroy();
        j_text_size.Destroy();
        j_text_pos.Destroy();
        j_scale.Destroy();
        k_scale.Destroy();
        j_img_size.Destroy();
        j_img_pos.Destroy();
        j_root_pos.Destroy();
    }
    if (tip) {
        char* tap;
        {
            StrL key(GB_GP(const char, 0x140c1f7e1));
            tap = static_cast<char*>(sub_1405e9310(root, &key.s));
            key.Dispose();
        }
        Ins(&os, GB_GP(const char, 0x140c1f7f1), 10);  // ,"tapPos":
        Vec2 v_tap_pos;
        sub_1405faaa0(&v_tap_pos, tap);
        StrL j_tap_pos;
        j_tap_pos.live = false;
        sub_140303340(&j_tap_pos.s, &v_tap_pos);
        j_tap_pos.live = true;
        s = InsStr(&os, j_tap_pos.s);
        Ins(s, GB_GP(const char, 0x140c1f7fc), 12);  // ,"tapScale":
        StrL k_scale(GB_GP(const char, 0x140c1f77a));
        char* db = tap + 0x78;
        Vec2 v_scale = VariantGetVector2(sub_1405cfad0(db, &k_scale.s));
        StrL j_scale;
        j_scale.live = false;
        sub_140303340(&j_scale.s, &v_scale);
        j_scale.live = true;
        s = InsStr(s, j_scale.s);
        Ins(s, GB_GP(const char, 0x140c1f809), 16);  // ,"tapAlignment":
        StrL k_align(GB_GP(const char, 0x140c1f81a));
        s = sub_140a8cca0(s, VariantGetUINT32(sub_1405cfad0(db, &k_align.s)));
        Ins(s, GB_GP(const char, 0x140c1f824), 9);  // ,"color":
        StrL k_color(GB_GP(const char, 0x140c1f82e));
        sub_140a8cca0(s, VariantGetUINT32(sub_1405cfad0(root + 0x78, &k_color.s)));
        k_color.Dispose();
        k_align.Dispose();
        j_scale.Dispose();
        k_scale.Dispose();
        j_tap_pos.Dispose();
    } else {
        char* panel = F(char*, F(char*, root, 0x48), 0x10);
        Ins(&os, GB_GP(const char, 0x140c1f834), 12);  // ,"panelPos":
        Vec2 v_pos;
        sub_1405faaa0(&v_pos, panel);
        StrL j_pos;
        j_pos.live = false;
        sub_140303340(&j_pos.s, &v_pos);
        j_pos.live = true;
        s = InsStr(&os, j_pos.s);
        Ins(s, GB_GP(const char, 0x140c1f841), 13);  // ,"panelSize":
        Vec2 v_size;
        sub_1405fa930(&v_size, panel);
        StrL j_size;
        j_size.live = false;
        sub_140303340(&j_size.s, &v_size);
        j_size.live = true;
        s = InsStr(s, j_size.s);
        Ins(s, GB_GP(const char, 0x140c1f84f), 14);  // ,"panelColor":
        StrL k_color(GB_GP(const char, 0x140c1f82e));
        sub_140a8cca0(s, VariantGetUINT32(sub_1405cfad0(panel + 0x78, &k_color.s)));
        k_color.Dispose();
        j_size.Dispose();
        j_pos.Dispose();
    }
    PutChar(&os, '}');
    {
        StrL out;
        u64 pptr = os.sb_ptrs[4];
        if (pptr != 0) {
            u64 eg = os.sb_ptrs[2];
            u64 hi = pptr;
            if (eg >= pptr) hi = eg;
            if (eg == 0) hi = pptr;
            u64 pbase = os.sb_ptrs[3];
            sub_140acf670(&out.s, 0, 0, reinterpret_cast<const char*>(pbase), hi - pbase);
        } else {
            sub_140ad2440(&out.s, &os.sb_str);
        }
        sub_140305160(GB_GP(const char, 0x140c1f85e), out.s.p);
        out.Destroy();
    }
    og.s = nullptr;
    OssDestroy(&os, vt);
}

// 0x140306800: bitmap_write(path, w, h) - reads the GL frame buffer and
// saves it as BMP with rows flipped. Returns sete in the low byte of the
// register that held h (upper bits = bits of h), exactly like the original.
u32 BitmapWrite(const Str* path, std::int32_t w, std::int32_t h) {
    i64 size = static_cast<i64>(w) * static_cast<i64>(h) * 4;
    if (size < 0) sub_140b99a30(GB_GP(const char, 0x140c1f878));
    char* pixels = nullptr;
    if (size != 0) {
        pixels = static_cast<char*>(sub_140af2030(static_cast<u64>(size)));
        pixels[0] = 0;
        std::memset(pixels + 1, 0, static_cast<u64>(size) - 1);
    }
    glReadPixels(0, 0, w, h, 0x1908, 0x1401, pixels);
    SDL_SurfaceGb* surf = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, 0x16762004);
    u32 result;
    if (surf != nullptr) {
        if (h > 0) {
            i64 row_bytes = static_cast<std::int32_t>(static_cast<u32>(w) * 4u);
            i64 step = static_cast<std::int32_t>(static_cast<u32>(-w) * 4u);
            char* src = pixels + static_cast<i64>(static_cast<std::int32_t>((h - 1) * w)) * 4;
            std::int32_t y = 0;
            do {
                char* row = src;
                src += step;
                std::int32_t off = F(std::int32_t, surf, 0x18) * y;
                ++y;
                std::memcpy(F(char*, surf, 0x20) + static_cast<i64>(off), row,
                            static_cast<u64>(row_bytes));
            } while (h != y);
        }
        void* rw = SDL_RWFromFile(path->p, GB_GP(const char, 0x140c1f8a9));
        bool ok = SDL_SaveBMP_RW(surf, rw, 1) == 0;
        result = (static_cast<u32>(h) & 0xffffff00u) | (ok ? 1u : 0u);
        SDL_FreeSurface(surf);
    } else {
        result = 0;
    }
    if (pixels != nullptr) sub_140af1ff0(pixels, static_cast<u64>(size));
    return result;
}

}  // namespace gt::ui

GB_HOOK(0x140305160, gt::ui::LogMsg)
GB_HOOK(0x1403051d0, gt::ui::OnEntityClickedMove)
GB_HOOK(0x1403053f0, gt::ui::OnNotificationClicked)
GB_HOOK(0x140305610, gt::ui::LogNotificationLayout)
GB_HOOK(0x140306800, gt::ui::BitmapWrite)
