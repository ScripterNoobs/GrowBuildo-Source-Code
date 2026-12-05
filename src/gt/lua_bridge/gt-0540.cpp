// gt-0540 (batch 539) — client Lua scripting: package path / package id helpers.
//
// 0x140957b70  resolve a package path: absolute(p), reject ".." components while
//              rebuilding it component by component (each prefix checked by
//              0x140957130), return canonical(absolute(p)).
// 0x140957e60  exists(symlink_status(p, ec)) with ENOENT mapped to false and
//              any other error thrown as std::runtime_error
//              "Lua package: cannot inspect <p>: <ec.message()>".
// 0x140958080  build the automatic package descriptor for a script name:
//              id "local.<name lowercased, '-'/'.' -> '_'>" (prefixed "p_" when
//              it does not start with a letter), version "1.0.0", entry "startup".
// std::filesystem / std::string members are the ORIGINAL out-of-line
// instances; the inline parts (path destructor, string move) are written out
// on the raw layouts exactly as the original inlines them.
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_559_types.hpp"  // gt::lua_bridge::StrView
#include "../../include_pending/batch_539_types.hpp"

using gt::inventory::CxxString;
using gt::lua_bridge::ErrorCode;
using gt::lua_bridge::FsPath;
using gt::lua_bridge::FsPathCmpt;
using gt::lua_bridge::LuaAutoPackage;
using gt::lua_bridge::StrView;
using gt::lua_bridge::WStrView;

extern "C" {
// std::filesystem
FsPath* sub_140aa1410(FsPath* out, const FsPath* p);                 // filesystem::absolute(const path&)
FsPath* sub_140aa2200(FsPath* out, const FsPath* p);                 // filesystem::canonical(const path&)
void sub_140a9d820(std::uintptr_t* list);                            // path::_List::_List()
const FsPathCmpt* sub_140a2f260(const std::uintptr_t* list);         // path::_List::begin() const
const FsPathCmpt* sub_140a2f230(const std::uintptr_t* list);         // path::_List::end() const
int sub_140a2f280(const FsPath* self, const FsPath* other);          // path::compare(const path&) const
void sub_140a2f180(std::uintptr_t* deleter, std::uintptr_t impl);    // path::_List::_Impl_deleter::operator()
FsPath* sub_140a9fd10(FsPath* self, const FsPath* p);                // path::operator/=(const path&)
void sub_140632db0(FsPath* out, const char* s);                      // path(const char(&)[N])
void sub_1406323f0(FsPath* p);                                       // path::~path()
std::uint64_t sub_140a92450(const FsPath* p, ErrorCode* ec);         // filesystem::symlink_status(p, ec) -> file_status
void sub_140957130(FsPath* p, bool flag);                            // per-component package path check
// error categories
const void* sub_140ac9ab0();                                         // std::system_category()
const void* sub_140ac9ac0();                                         // std::generic_category()
// std::string
void sub_140643810(CxxString* out, const WStrView* sv);              // UTF-16 -> UTF-8 std::string
CxxString* sub_140ad1580(CxxString* s, std::uint64_t pos, const char* t);  // string::insert(size_t, const char*)
void sub_140ad27c0(CxxString* dst, CxxString* src);                  // string(string&&)
CxxString* sub_140ad0ee0(CxxString* s, const char* t);               // string::append(const char*)
void sub_140077ea0(CxxString* out, CxxString* a, const CxxString* b);  // operator+(string&&, const string&)
void sub_140acf650(CxxString* s);                                    // string::_M_dispose
void sub_1400883a0(CxxString* s, const char* p, std::uint64_t n);    // string::_M_construct<true>(const char*, size_t)
std::uint64_t sub_140a3ad40(const CxxString* s, char c, std::uint64_t pos);  // string::find(char, size_t)
CxxString* sub_140acf670(CxxString* s, std::uint64_t pos, std::uint64_t n1,
                         const char* t, std::uint64_t n2);           // string::_M_replace
CxxString* sub_140ad2440(CxxString* s, const CxxString* src);        // string::_M_assign
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
// exceptions
void* sub_140af2120(std::uint64_t size);                             // __cxa_allocate_exception
void sub_140af2410(void* e);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140abd6b0(void* e, const CxxString* what);                  // runtime_error(const string&)
void sub_140abd840(void* e);                                         // runtime_error::~runtime_error
[[noreturn]] void sub_140b97868(const StrView* sv);                  // throw invalid_argument("Lua package: " + sv)
// misc
bool sub_140954c50(const StrView* sv);                               // portable filename check
void sub_14062e910(LuaAutoPackage* p);                               // LuaAutoPackage destructor
}

namespace gt::lua_bridge {

namespace {

// Inline ~path as emitted by the original: _M_cmpts first, then _M_pathname.
inline void PathDestroyInline(FsPath* p) {
    if (p->cmpts != 0) sub_140a2f180(&p->cmpts, p->cmpts);
    if (p->name.ptr != p->name.buf) sub_140af1ff0(p->name.ptr, p->name.capacity * 2 + 2);
}

// Landing-pad destructor (0x1406323f0) while the path is live.
struct PathUnwindGuard {
    FsPath* p;
    ~PathUnwindGuard() {
        if (p) sub_1406323f0(p);
    }
};

struct StringGuard {
    CxxString* s;
    ~StringGuard() {
        if (s) sub_140acf650(s);
    }
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj) sub_140af2410(obj);
    }
};

struct AutoPackageGuard {
    LuaAutoPackage* p;
    ~AutoPackageGuard() {
        if (p) sub_14062e910(p);
    }
};

}  // namespace

// 0x140957b70
FsPath* sub_140957b70(FsPath* out, const FsPath* in, bool flag) {
    if (in->name.length == 0) {
        StrView sv{29, GB_GP(const char, 0x140cd7b29)};  // "package path must be nonempty"
        sub_140b97868(&sv);
    }
    FsPath abs;  // [rsp+0x60]
    sub_140aa1410(&abs, in);
    PathUnwindGuard g_abs{&abs};
    FsPath built;  // [rsp+0x30]
    built.name.ptr = built.name.buf;
    built.name.buf[0] = 0;
    built.name.length = 0;
    sub_140a9d820(&built.cmpts);
    PathUnwindGuard g_built{&built};

    const FsPathCmpt* cur;
    bool at_end;
    bool cmp;
    const FsPath* e;
    bool f;
    if ((abs.cmpts & 3) != 0) {
        at_end = abs.name.length == 0;
        cur = nullptr;
    } else {
        at_end = false;
        cur = sub_140a2f260(&abs.cmpts);
    }
    cmp = true;
    if ((abs.cmpts & 3) == 0) goto check_end;

check_single:
    if (at_end == cmp) goto done;

body: {
        FsPath dots;  // [rsp+0x90]
        sub_140632db0(&dots, GB_GP(const char, 0x140cd7b47));  // ".."
        e = (abs.cmpts & 3) != 0 ? &abs : &cur->path;
        int r = sub_140a2f280(e, &dots);
        PathDestroyInline(&dots);
        if (r == 0) {
            StrView sv{44, GB_GP(const char, 0x140cd7b50)};  // "package path cannot contain parent traversal"
            sub_140b97868(&sv);
        }
    }
    e = (abs.cmpts & 3) != 0 ? &abs : &cur->path;
    sub_140a9fd10(&built, e);
    if ((abs.cmpts & 3) != 0) {
        f = flag;
    } else {
        const FsPathCmpt* end = sub_140a2f230(&abs.cmpts);
        if ((abs.cmpts & 3) != 0)
            f = true;
        else
            f = (end != cur + 1) | flag;
    }
    sub_140957130(&built, f);
    if ((abs.cmpts & 3) != 0) goto done;
    ++cur;
    cmp = true;
    if ((abs.cmpts & 3) != 0) goto check_single;

check_end: {
        const FsPathCmpt* end = sub_140a2f230(&abs.cmpts);
        if ((abs.cmpts & 3) != 0) {
            cmp = false;
            goto check_single;
        }
        if (cur != end) goto body;
    }

done:
    sub_140aa2200(out, &abs);
    g_built.p = nullptr;
    PathDestroyInline(&built);
    g_abs.p = nullptr;
    PathDestroyInline(&abs);
    return out;
}

// 0x140957e60
bool sub_140957e60(const FsPath* p) {
    ErrorCode ec;  // [rsp+0x30]
    ec.value = 0;
    ec.category = sub_140ac9ab0();
    std::uint64_t st = sub_140a92450(p, &ec);
    ErrorCode cond;  // [rsp+0xc0] error_condition(errc::no_such_file_or_directory)
    cond.value = 2;
    cond.category = sub_140ac9ac0();
    if (GB_VCALL(bool(const void*, int, const ErrorCode*), ec.category, 0x30)(ec.category, ec.value, &cond) ||
        GB_VCALL(bool(const void*, const ErrorCode*, int), cond.category, 0x38)(cond.category, &ec, cond.value))
        return false;
    if (ec.value == 0)
        return static_cast<std::uint8_t>(static_cast<std::uint8_t>(st) + 1) > 1;

    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard eg{exc};
        CxxString msg;  // [rsp+0x60] ec.message()
        GB_VCALL(void(CxxString*, const void*, int), ec.category, 0x20)(&msg, ec.category, ec.value);
        StringGuard g_msg{&msg};
        WStrView wsv{p->name.length, p->name.ptr};
        CxxString s_c0;
        sub_140643810(&s_c0, &wsv);
        StringGuard g_c0{&s_c0};
        CxxString* r = sub_140ad1580(&s_c0, 0, GB_GP(const char, 0x140cd7a75));  // "Lua package: cannot inspect "
        CxxString s_a0;
        sub_140ad27c0(&s_a0, r);
        StringGuard g_a0{&s_a0};
        r = sub_140ad0ee0(&s_a0, GB_GP(const char, 0x140cd7a92));  // ": "
        CxxString s_80;
        sub_140ad27c0(&s_80, r);
        StringGuard g_80{&s_80};
        CxxString s_40;
        sub_140077ea0(&s_40, &s_80, &msg);
        StringGuard g_40{&s_40};
        sub_140abd6b0(exc, &s_40);
        eg.obj = nullptr;
        // scope end disposes s_40, s_80, s_a0, s_c0, msg (original order)
    }
    // typeinfo for std::runtime_error, loaded through the pointer at 0x140d06a80
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

// 0x140958080
LuaAutoPackage* sub_140958080(LuaAutoPackage* a1, const CxxString* name, const CxxString* src) {
    a1->id_00.buf[0] = 0;
    a1->version_20.ptr = a1->version_20.buf;
    a1->str_48.ptr = a1->str_48.buf;
    a1->version_20.buf[0] = 0;
    a1->str_48.buf[0] = 0;
    a1->entry_98.buf[0] = 0;
    for (int i = 0; i < 6; ++i) a1->zero_68[i] = 0;
    a1->id_00.ptr = a1->id_00.buf;
    a1->id_00.length = 0;
    a1->version_20.length = 0;
    a1->str_48.length = 0;
    a1->entry_98.ptr = a1->entry_98.buf;
    a1->entry_98.length = 0;
    std::uint64_t nlen = name->length;
    a1->zero_b8[2] = 0;
    a1->zero_b8[5] = 0;
    a1->zero_b8[0] = 0;
    a1->zero_b8[1] = 0;
    a1->zero_b8[3] = 0;
    a1->zero_b8[4] = 0;
    const char* nptr = name->ptr;
    a1->value_40 = 1;
    AutoPackageGuard g_pkg{a1};

    CxxString tmp;  // [rsp+0x60]
    tmp.ptr = tmp.buf;
    sub_1400883a0(&tmp, nptr, nlen);
    std::uint64_t len0 = tmp.length;
    char* ptr0 = tmp.ptr;
    StrView sv{len0, ptr0};
    bool ok = sub_140954c50(&sv);
    if (!ok || sub_140a3ad40(&tmp, '/', 0) != static_cast<std::uint64_t>(-1)) {
        // the original's landing pad here does not dispose tmp
        StrView ev{50, GB_GP(const char, 0x140cd7b80)};  // "automatic package name must be a portable filename"
        sub_140b97868(&ev);
    }
    {
        StringGuard g_tmp{&tmp};
        for (char* i = ptr0; i != ptr0 + len0; ++i) {
            std::uint8_t c = static_cast<std::uint8_t>(*i);
            if (static_cast<std::uint8_t>(c - 'A') <= 25)
                *i = static_cast<char>(c + 32);
            else if (static_cast<std::uint8_t>(c - '-') <= 1)
                *i = '_';
        }
        if (static_cast<std::uint8_t>(static_cast<std::uint8_t>(*tmp.ptr) - 'a') > 25)
            sub_140acf670(&tmp, 0, 0, GB_GP(const char, 0x140cd7bb3), 2);  // "p_"
        sub_140acf670(&tmp, 0, 0, GB_GP(const char, 0x140cd7bb6), 6);      // "local."

        // id: segments of [a-z][a-z0-9_]* joined by '.', 1..128 bytes, at least one '.'
        std::uint64_t len = tmp.length;
        bool dotted = false;
        bool valid = false;
        if (len - 1 <= 0x7f) {
            const char* q = tmp.ptr;
            const char* e = q + len;
            std::uint8_t c = static_cast<std::uint8_t>(*q);
            if (c != '.') {
                for (;;) {
                    if (static_cast<std::uint8_t>(c - 'a') > 25) break;
                    ++q;
                    bool at_dot = false;
                    for (;;) {
                        if (q == e) goto id_end;
                        c = static_cast<std::uint8_t>(*q);
                        if (c == '.') {
                            at_dot = true;
                            break;
                        }
                        if (!(static_cast<std::uint8_t>(c - 'a') <= 25 || static_cast<std::uint8_t>(c - '0') <= 9 ||
                              c == '_'))
                            break;
                        ++q;
                    }
                    if (!at_dot) break;
                    ++q;
                    if (q == e) break;
                    c = static_cast<std::uint8_t>(*q);
                    if (c == '.') break;
                    dotted = ok;
                }
                goto id_fail;
            id_end:
                valid = dotted;
            }
        }
    id_fail:
        if (!valid) {
            StrView ev{38, GB_GP(const char, 0x140cd7bc0)};  // "automatic package id exceeds 128 bytes"
            sub_140b97868(&ev);
        }

        // a1->id_00 = std::string(std::move(tmp))  (inlined move-construct + move-assign)
        CxxString s;  // [rsp+0x40]
        s.ptr = s.buf;
        std::uint64_t n = tmp.length;
        if (tmp.ptr == tmp.buf) {
            unsigned cnt = static_cast<unsigned>((n + 1) & 0x3f);
            for (unsigned k = 0; k < cnt; ++k)
                reinterpret_cast<volatile char*>(s.buf)[k] = tmp.buf[k];
            s.length = n;
            char* d = a1->id_00.ptr;
            tmp.ptr = tmp.buf;
            tmp.buf[0] = 0;
            if (n == 1) {
                d[0] = s.buf[0];
            } else {
                for (std::uint64_t k = 0; k < n; ++k)
                    reinterpret_cast<volatile char*>(d)[k] = s.buf[k];
            }
            a1->id_00.ptr[s.length] = 0;
            a1->id_00.length = s.length;
        } else {
            s.ptr = tmp.ptr;
            s.length = n;
            s.capacity = tmp.capacity;
            tmp.ptr = tmp.buf;
            tmp.buf[0] = 0;
            char* old = a1->id_00.ptr;
            if (old == a1->id_00.buf) {
                a1->id_00.ptr = s.ptr;
                a1->id_00.length = n;
                a1->id_00.capacity = s.capacity;
                s.ptr = s.buf;
            } else {
                std::uint64_t oldcap = a1->id_00.capacity;
                a1->id_00.ptr = s.ptr;
                a1->id_00.length = n;
                a1->id_00.capacity = s.capacity;
                if (old != nullptr) {
                    s.ptr = old;
                    s.capacity = oldcap;
                } else {
                    s.ptr = s.buf;
                }
            }
        }
        s.ptr[0] = 0;
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
        g_tmp.s = nullptr;
        if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);
    }

    sub_140acf670(&a1->version_20, 0, a1->version_20.length, GB_GP(const char, 0x140cd7be7), 5);  // "1.0.0"
    sub_140ad2440(&a1->str_48, src);
    sub_140acf670(&a1->entry_98, 0, a1->entry_98.length, GB_GP(const char, 0x140cd7bed), 7);  // "startup"
    g_pkg.p = nullptr;
    return a1;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140957b70, gt::lua_bridge::sub_140957b70)
GB_HOOK(0x140957e60, gt::lua_bridge::sub_140957e60)
GB_HOOK(0x140958080, gt::lua_bridge::sub_140958080)
