// pr-0063 (batch index 62): proton-sdk-engine origin, no matching upstream file
// ("target_fps", "window_fullscreen", the JSON keys are not in upstream Proton).
//
// 0x140110400 (1996 bytes): builds a JSON debug snapshot of a settings/menu
//   screen with a std::ostringstream (the original inlines the ostringstream
//   ctor/dtor/str(); here the out-of-line libstdc++ members of the original
//   are used, same observable result). Returns std::string by hidden pointer.
//   Floats are widened with cvtss2sd and written with _M_insert<double>; ints
//   go through 0x140a8cca0 (ostream::operator<<(int) instance).
//   Variant accesses are the inlined Proton Variant::GetFloat/GetUINT32:
//   type at +0, value at +0x10, onChanged signal pointer at +0x40.
// 0x140110bd0 (245 bytes): loads a VariantDB from the file name std::string at
//   (*self)+0x128 and returns the uint32 "window_fullscreen", or 0xFFFFFFFF.
#include <cstdint>
#include <new>
#include <ostream>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {
struct Vec2 {  // CL_Vec2f (returned through a hidden pointer by the callees)
    float x;
    float y;
};
}  // namespace

// GetTick-like timer (returns u32 ms)
extern "C" std::uint32_t sub_1400eeb70();
// GetPos2DEntity(Entity*) -> CL_Vec2f (hidden result pointer)
extern "C" Vec2* sub_1405faaa0(Vec2* out, void* entity);
// GetSize2DEntity(Entity*) -> CL_Vec2f (hidden result pointer)
extern "C" Vec2* sub_1405fa930(Vec2* out, void* entity);
// std::ostream& operator<<(int)
extern "C" std::ostream* sub_140a8cca0(std::ostream* os, int value);
// VariantDB::GetVar(const std::string&) -> Variant*
extern "C" void* sub_1405cfad0(void* variantDb, const std::string* key);
// Variant onChanged signal invoke: (signal impl, Variant*)
extern "C" void sub_140088ca0(void* sigImpl, void* variant);
// VariantDB::VariantDB()
extern "C" void sub_1405cf450(void* variantDb);
// VariantDB::Load(const std::string& fileName, ...) -> bool (al)
extern "C" std::uint8_t sub_1405d0ce0(void* variantDb, void* fileName);
// VariantDB::GetVarIfExists(const std::string&) -> Variant* or null
extern "C" void* sub_1405cf650(void* variantDb, const std::string* key);
// VariantDB::~VariantDB()
extern "C" void sub_1405d7700(void* variantDb);
// std::string::basic_string(const char*) (original instance)
extern "C" void sub_140075c40(void* str, const char* text);
// std::ostringstream::ostringstream() / ~ostringstream() / str() (original instances)
extern "C" void sub_140ae3230(void* oss);
extern "C" void sub_140ae3bf0(void* oss);
extern "C" std::string* sub_140a3c6e0(std::string* out, void* oss);

namespace {
// Original-runtime std::ostringstream in caller storage (frame 0x80..0x1f8);
// the inline ctor/dtor would need libstdc++ vtables that only exist inside
// the original's out-of-line members.
struct OrigOStringStream {
    alignas(16) unsigned char bytes[0x178];
    OrigOStringStream() { sub_140ae3230(bytes); }
    ~OrigOStringStream() { sub_140ae3bf0(bytes); }
    std::ostream* os() { return reinterpret_cast<std::ostream*>(bytes); }
};
// std::string built by the original const char* constructor.
struct OrigString {
    alignas(8) unsigned char bytes[sizeof(std::string)];
    explicit OrigString(const char* text) { sub_140075c40(bytes, text); }
    ~OrigString() { get()->~basic_string(); }
    std::string* get() { return std::launder(reinterpret_cast<std::string*>(bytes)); }
};
}  // namespace

namespace proton {

// Inlined Variant::GetFloat()
static inline float VariantGetFloat(void* v) {
    if (GB_FIELD(std::int32_t, v, 0x0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(std::int32_t, v, 0x0) = 1;  // TYPE_FLOAT
        GB_FIELD(std::int32_t, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    return GB_FIELD(float, v, 0x10);
}

// Inlined Variant::GetUINT32()
static inline std::uint32_t VariantGetUINT32(void* v) {
    if (GB_FIELD(std::int32_t, v, 0x0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(std::int32_t, v, 0x0) = 5;  // TYPE_UINT32
        GB_FIELD(std::int32_t, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    return GB_FIELD(std::uint32_t, v, 0x10);
}

// 0x140110400
// Returns std::string through the hidden result pointer.
std::string* SettingsScreen_DebugStateJson(std::string* result, char* self) {
    if (GB_FIELD(void*, self, 0x168) == nullptr) {
        sub_140075c40(result, "{}");
        return result;
    }

    OrigOStringStream ss;
    std::ostream* os = ss.os();
    std::__ostream_insert(*os, "{\"elapsed_ms\":", 14);
    std::uint32_t now = sub_1400eeb70();
    std::ostream* o = sub_140a8cca0(os, static_cast<int>(now - GB_FIELD(std::uint32_t, self, 0x560)));
    std::__ostream_insert(*o, ",\"root_x\":", 10);
    Vec2 v;
    sub_1405faaa0(&v, GB_FIELD(void*, self, 0x168));
    o = &(*o << v.x);
    std::__ostream_insert(*o, ",\"content_y\":", 13);
    sub_1405faaa0(&v, GB_FIELD(void*, self, 0x190));
    o = &(*o << v.y);
    std::__ostream_insert(*o, ",\"viewport_height\":", 19);
    sub_1405fa930(&v, GB_FIELD(void*, self, 0x188));
    o = &(*o << v.y);
    std::__ostream_insert(*o, ",\"back_y\":", 10);
    sub_1405faaa0(&v, GB_FIELD(void*, self, 0x198));
    o = &(*o << v.y);
    std::__ostream_insert(*o, ",\"popup\":", 9);
    if (GB_FIELD(void*, self, 0x170) != nullptr)
        std::__ostream_insert(*o, "true", 4);
    else
        std::__ostream_insert(*o, "false", 5);
    std::__ostream_insert(*o, ",\"leaving\":", 11);
    if (GB_FIELD(std::uint8_t, self, 0x57c) != 0)
        std::__ostream_insert(*o, "true", 4);
    else
        std::__ostream_insert(*o, "false", 5);
    std::__ostream_insert(*o, ",\"personal\":", 12);
    if (GB_FIELD(void*, self, 0x178) != nullptr)
        std::__ostream_insert(*o, "true", 4);
    else
        std::__ostream_insert(*o, "false", 5);
    std::__ostream_insert(*o, ",\"sliders\":[", 12);

    for (std::int64_t i = 0; i != 4; ++i) {
        if (i != 0) *os << ',';
        // layout: slider component pointers at self+0x520[i]; parent entity +0x38, VariantDB +0x40
        Vec2 pos;
        sub_1405faaa0(&pos, GB_FIELD(void*, GB_FIELD(char*, self, 0x520 + i * 8), 0x38));
        std::__ostream_insert(*os, "{\"x\":", 5);
        std::ostream* s = &(*os << pos.x);
        std::__ostream_insert(*s, ",\"y\":", 5);
        s = &(*s << pos.y);
        std::__ostream_insert(*s, ",\"width\":", 9);
        Vec2 size;
        sub_1405fa930(&size, GB_FIELD(void*, GB_FIELD(char*, self, 0x520 + i * 8), 0x38));
        std::ostream* w = &(*s << size.x);
        std::__ostream_insert(*w, ",\"progress\":", 12);
        {
            OrigString key("progress");
            void* var = sub_1405cfad0(GB_FIELD(char*, self, 0x520 + i * 8) + 0x40, key.get());
            float progress = VariantGetFloat(var);
            std::ostream* p = &(*w << progress);
            std::__ostream_insert(*p, "}", 1);
        }
    }

    std::__ostream_insert(*os, "],\"target_fps\":", 15);
    std::uint32_t fps = VariantGetUINT32(GB_FIELD(void*, self, 0x120));
    o = sub_140a8cca0(os, static_cast<int>(fps));
    std::__ostream_insert(*o, "}", 1);
    sub_140a3c6e0(result, ss.bytes);
    return result;
}

namespace {
struct VariantDbStorage {
    alignas(16) unsigned char bytes[0x68];  // stack slot 0x50..0xb8 in the original frame
    VariantDbStorage() { sub_1405cf450(bytes); }
    ~VariantDbStorage() { sub_1405d7700(bytes); }
};
}  // namespace

// 0x140110bd0
std::uint32_t LoadWindowFullscreenSetting(char** self) {
    VariantDbStorage db;
    std::uint32_t result = 0xFFFFFFFFu;
    if (sub_1405d0ce0(db.bytes, *self + 0x128) != 0) {  // layout: std::string file name +0x128
        void* var;
        {
            OrigString key("window_fullscreen");
            var = sub_1405cf650(db.bytes, key.get());
        }
        if (var != nullptr && GB_FIELD(std::int32_t, var, 0x0) == 5)
            result = GB_FIELD(std::uint32_t, var, 0x10);
    }
    return result;
}

}  // namespace proton

GB_HOOK(0x140110400, proton::SettingsScreen_DebugStateJson)
GB_HOOK(0x140110bd0, proton::LoadWindowFullscreenSetting)
