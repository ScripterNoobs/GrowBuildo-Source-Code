// gt-0541 (batch 540) - client Lua scripting: Lua package manifest, loader and
// Lua transfer frame decoder.
//
// 0x140958670  validate a LuaPackageManifest (id, version, api, entry,
//              activation, record counts, permissions, requires, modules,
//              assets, case-folded path collisions, file/directory prefixes).
// 0x140959c90  decode a binary "LUT2" Lua transfer frame (protocol version 2).
// 0x14095a720  validate a loaded LuaPackage (asset sources vs declarations,
//              file count, encoded byte budget); returns the asset byte total.
// 0x14095ac60  parse a text package manifest into a LuaPackageManifest.
// 0x14095d8c0  resolve a package-relative entry under the package root (rejects
//              entries escaping it) and read it with a byte budget.
// 0x14095de00  build a LuaPackage from a root path and a manifest.
// 0x140961ee0  build a LuaPackage for a loose "<name>.lua" script file.
//
// sub_140b97868 throws std::invalid_argument("Lua package: " + msg) and never
// returns.  Inline libstdc++ string / vector / rb-tree code of the original is
// written out on the raw layouts; out-of-line instantiations are the ORIGINAL
// functions (sub_<va>).
#include <cstdint>
#include <cstring>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_559_types.hpp"  // gt::lua_bridge::StrView
#include "../../include_pending/batch_539_types.hpp"  // FsPath, LuaAutoPackage
#include "../../include_pending/batch_540_types.hpp"

using gt::inventory::CxxString;
using gt::lua_bridge::LuaAssetSource;
using gt::lua_bridge::LuaModuleSource;
using gt::lua_bridge::LuaPackage;
using gt::lua_bridge::LuaPackageManifest;
using gt::lua_bridge::LuaPkgStrPair;
using gt::lua_bridge::RbInsertResult;
using gt::lua_bridge::RbSet;
using gt::lua_bridge::StrView;
using gt::lua_bridge::RawVec;
using gt::lua_bridge::FsPath;
using gt::lua_bridge::FsPathCmpt;

extern "C" {
// Lua package helpers
[[noreturn]] void sub_140b97868(const StrView* msg);                 // throw invalid_argument("Lua package: " + msg)
bool sub_140954d70(const StrView* sv);                               // package version check
bool sub_140954c50(const StrView* sv);                               // portable relative path check
bool sub_140076850(const CxxString* s, const char* t);               // s == t (strlen + memcmp)
// std::set<std::string_view> (nodes 0x30, key {len, ptr} at +0x20)
void sub_14070fb90(RbInsertResult* out, RbSet* set, const StrView* key);  // insert
void sub_14070f9e0(void* root);                                      // _M_erase
// std::set<std::string> (nodes 0x40, key std::string at +0x20)
void sub_14016dbe0(void** out_pair, RbSet* set, const char* p, std::uint64_t n);  // _M_get_insert_unique_pos
void sub_14015e090(RbInsertResult* out, RbSet* set, CxxString* key); // insert(string&&)
void sub_14049fbb0(RbInsertResult* out, RbSet* set, CxxString* key); // insert(string&&)
void* sub_140478300(RbSet* set, const char* p, std::uint64_t n);     // find
void sub_14008c280(void* root);                                      // _M_erase
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec260(void* node);                                     // _Rb_tree_increment
// std::string
void sub_1400883a0(CxxString* s, const char* p, std::uint64_t n);    // _M_construct<true>(const char*, size_t)
void sub_140acf650(CxxString* s);                                    // _M_dispose
std::uint64_t sub_140a3ad40(const CxxString* s, char c, std::uint64_t pos);  // find(char, size_t)
char* sub_140ad2550(CxxString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
// runtime
void* sub_140af2030(std::uint64_t size);                             // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
// exceptions / runtime (fn 0x140959c90)
void* sub_140af2120(std::uint64_t size);                             // __cxa_allocate_exception
void sub_140af2410(void* e);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);      // __cxa_throw
void sub_140abd5c0(void* e, const char* what);                       // runtime_error(const char*)
void sub_140ac6080(void* e, const char* what);                       // invalid_argument(const char*)
void sub_140ac61e0(void* e);                                         // invalid_argument::~invalid_argument
void sub_14071b880(void* e);                                         // truncated-record exception dtor
[[noreturn]] void sub_140b99a30(const char* what);                   // std::__throw_length_error
[[noreturn]] void sub_140b71110();                                   // throw logic_error (null string construction)
// Lua transfer frame
std::uint32_t sub_14071e9b0(void* reader);                           // read u32 LE
void sub_14071d270(void* out_span, void* reader, std::uint64_t n);   // read n bytes -> {ptr, len}
std::uint16_t sub_14093dfc0(void* reader);                           // read u16 LE
void sub_1406e6d30(void* frame);                                     // frame destructor
void sub_1409547c0(void* frame, void* limits);                       // validate frame against limits
void sub_140088440(CxxString* s, const char* b, const char* e, int); // _M_construct<const char*>
void sub_140ad3540(CxxString* dst, CxxString* src);                  // string::operator=(string&&)
// std::filesystem / std::wstring (fn 0x14095d8c0)
void sub_140ad3860(gt::platform::CxxWString* s);                     // wstring::_M_dispose
wchar_t* sub_140ad68f0(gt::platform::CxxWString* s, std::uint64_t* cap, std::uint64_t old_cap);  // wstring::_M_create
void sub_1406323f0(gt::lua_bridge::FsPath* p);                       // path::~path()
void sub_140a2f180(std::uintptr_t* deleter, std::uintptr_t impl);    // path::_List::_Impl_deleter::operator()
void sub_140a9d6d0(std::uintptr_t* dst, const std::uintptr_t* src);  // path::_List::_List(const _List&)
void sub_140a9d820(std::uintptr_t* list);                            // path::_List::_List()
void sub_140a9c5d0(gt::lua_bridge::FsPath* p);                       // path::_M_split_cmpts()
void sub_140632950(gt::platform::CxxWString* out, const char* b, const char* e);  // UTF-8 range -> path pathname
gt::lua_bridge::FsPath* sub_140a9fd10(gt::lua_bridge::FsPath* self, const gt::lua_bridge::FsPath* p);  // path::operator/=
void sub_140957130(gt::lua_bridge::FsPath* p, bool more);            // per-component package path check
const gt::lua_bridge::FsPathCmpt* sub_140a2f260(const std::uintptr_t* list);  // path::_List::begin() const
const gt::lua_bridge::FsPathCmpt* sub_140a2f230(const std::uintptr_t* list);  // path::_List::end() const
gt::lua_bridge::FsPath* sub_140aa2200(gt::lua_bridge::FsPath* out, const gt::lua_bridge::FsPath* p);  // filesystem::canonical
int sub_140a2f280(const gt::lua_bridge::FsPath* self, const gt::lua_bridge::FsPath* other);  // path::compare
void* sub_1409574d0(void* out, const gt::lua_bridge::FsPath* p, std::uint64_t budget);  // read package file
// fn 0x140961ee0
gt::lua_bridge::FsPath* sub_140957b70(gt::lua_bridge::FsPath* out, const gt::lua_bridge::FsPath* in, bool flag);  // resolve package path
void sub_140632db0(gt::lua_bridge::FsPath* out, const char* s);      // path(const char(&)[N])
void sub_140a2e420(void* out_pair, const gt::lua_bridge::FsPath* p); // path::_M_find_extension
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);               // std::__throw_out_of_range_fmt
void sub_140643810(CxxString* out, const gt::lua_bridge::WStrView* sv);  // UTF-16 -> UTF-8 std::string
gt::lua_bridge::LuaAutoPackage* sub_140958080(gt::lua_bridge::LuaAutoPackage* out, const CxxString* name,
                                              const CxxString* entry);  // automatic package descriptor
void sub_14062e910(gt::lua_bridge::LuaAutoPackage* p);               // package descriptor destructor
gt::lua_bridge::FsPath* sub_140a2d080(gt::lua_bridge::FsPath* out, const gt::lua_bridge::FsPath* p);  // path::parent_path
gt::lua_bridge::LuaPackage* sub_14095de00(gt::lua_bridge::LuaPackage* out, const gt::lua_bridge::FsPath* root,
                                          gt::lua_bridge::LuaAutoPackage* manifest, std::uint64_t budget);  // load package
// fn 0x14095de00
CxxString* sub_140ad2390(CxxString* s, const char* p, std::uint64_t n);  // string::_M_append
void sub_140ad2260(CxxString* s, std::uint64_t n);                   // string::reserve
void sub_140087fa0(CxxString* out, const char* p, std::uint64_t n, const char* t);  // string(p, n) + t
void sub_14062eb40(gt::lua_bridge::LuaPackage* p);                   // LuaPackage destructor
void* sub_14095d8c0(CxxString* out, const gt::lua_bridge::FsPath* root, const CxxString* rel,
                    std::uint64_t budget);                           // read package entry
// fn 0x14095ac60
void sub_140158c50(CxxString* out, const char* p, std::uint64_t n);  // std::string(string_view)
int sub_1406334d0(const StrView* a, const StrView* b);               // string_view compare
CxxString* sub_140acf670(CxxString* s, std::uint64_t pos, std::uint64_t n1, const char* p, std::uint64_t n2);  // string::_M_replace
}

namespace gt::lua_bridge {

namespace {

[[noreturn]] inline void Fail(std::uint64_t len, std::uint64_t va) {
    StrView sv{len, GB_GP(const char, va)};
    sub_140b97868(&sv);
}

inline void StrSetEmpty(CxxString* s) {
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}

// Inline basic_string destructor / free of a heap buffer.
inline void StrFree(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Inline basic_string(basic_string&&) into a fresh object; the source is left empty.
inline void StrMoveNew(CxxString* d, CxxString* s) {
    d->ptr = d->buf;
    std::uint64_t n = s->length;
    if (s->ptr == s->buf) {
        unsigned cnt = static_cast<unsigned>(n + 1) & 0x3f;
        for (unsigned i = 0; i < cnt; ++i) d->buf[i] = s->buf[i];
    } else {
        d->ptr = s->ptr;
        d->capacity = s->capacity;
    }
    d->length = n;
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->length = 0;
}

inline void AsciiLower(CxxString* s) {
    char* p = s->ptr;
    char* e = s->ptr + s->length;
    for (; p != e; ++p) {
        if (static_cast<std::uint8_t>(*p - 'A') <= 25) *p = static_cast<char>(*p + 32);
    }
}

// std::string(p, n) into *tmp, lower-cased in place, then moved into *out.
inline void LowerCopy(CxxString* tmp, CxxString* out, const char* p, std::uint64_t n) {
    tmp->ptr = tmp->buf;
    sub_1400883a0(tmp, p, n);
    AsciiLower(tmp);
    StrMoveNew(out, tmp);
}

inline bool IsLower(char c) { return static_cast<std::uint8_t>(c - 'a') <= 25; }
inline bool IsDigit(char c) { return static_cast<std::uint8_t>(c - '0') <= 9; }

// Dot-separated segments [a-z][a-z0-9_]*; no empty segment, no leading or
// trailing '.'.  need_dot: at least two segments.  Length already checked.
bool DottedName(const char* p, std::uint64_t n, bool need_dot) {
    const char* e = p + n;
    bool seen_dot = false;
    for (;;) {
        if (!IsLower(*p)) return false;  // also rejects '.'
        ++p;
        for (;;) {
            if (p == e) return need_dot ? seen_dot : true;
            char c = *p;
            if (c == '.') break;
            if (!IsLower(c) && !IsDigit(c) && c != '_') return false;
            ++p;
        }
        ++p;  // skip '.'
        if (p == e) return false;
        seen_dot = true;
    }
}

inline void SetInit(RbSet* s) {
    s->color = 0;
    s->parent = nullptr;
    s->left = &s->color;
    s->right = &s->color;
    s->count = 0;
}

struct SvSetGuard {  // landing pad: std::set<std::string_view> destructor
    RbSet* s;
    ~SvSetGuard() { sub_14070f9e0(s->parent); }
};
struct StrSetGuard {  // landing pad: std::set<std::string> destructor
    RbSet* s;
    ~StrSetGuard() { sub_14008c280(s->parent); }
};
struct StrDisposeGuard {  // landing pad: basic_string::_M_dispose
    CxxString* s;
    bool armed;
    ~StrDisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};

// compare(a, b) of basic_string_view / basic_string: memcmp of the common
// length, then the length difference clamped to int.
inline int CompareKeys(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = blen <= alen ? blen : alen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<int>(-0x7fffffff - 1);
    return static_cast<int>(d);
}

inline std::uint64_t Bytes(const void* b, const void* e) {
    return static_cast<std::uint64_t>(reinterpret_cast<const char*>(e) - reinterpret_cast<const char*>(b));
}

}  // namespace

// 0x140958670
void LuaPackageManifest_Validate(const LuaPackageManifest* m) {
    std::uint64_t idlen = m->id.length;
    if (idlen - 1 > 0x7f || !DottedName(m->id.ptr, idlen, true)) Fail(0x1c, 0x140cd7bf5);  // "invalid qualified package id"
    {
        StrView sv{m->version.length, m->version.ptr};
        if (!sub_140954d70(&sv)) Fail(0x17, 0x140cd7c12);  // "invalid package version"
    }
    if (m->api != 1) Fail(0x17, 0x140cd7c2a);  // "unsupported API version"
    {
        StrView sv{m->entry.length, m->entry.ptr};
        if (!sub_140954c50(&sv)) Fail(0x26, 0x140cd7c48);  // "entry must be a portable relative path"
    }
    bool startup = sub_140076850(&m->activation, GB_GP(const char, 0x140cd7bed));  // "startup"
    if (!startup) Fail(0x1d, 0x140cd7c6f);  // "unsupported activation policy"

    CxxString* pb = m->permissions.begin;
    CxxString* pe = m->permissions.end;
    std::int64_t perm_bytes = reinterpret_cast<char*>(pe) - reinterpret_cast<char*>(pb);
    if (perm_bytes > 0xf40) Fail(0x19, 0x140cd7c8d);  // "too many manifest records"
    std::uint64_t nperm = static_cast<std::uint64_t>(perm_bytes >> 5);
    std::uint64_t nreq = static_cast<std::uint64_t>(
        (reinterpret_cast<char*>(m->requires_.end) - reinterpret_cast<char*>(m->requires_.begin)) >> 6);
    if (122 - nperm < nreq) Fail(0x19, 0x140cd7c8d);
    std::uint64_t mod_bytes = Bytes(m->modules.begin, m->modules.end);
    if (122 - (nreq + nperm) < static_cast<std::uint64_t>(static_cast<std::int64_t>(mod_bytes) >> 6))
        Fail(0x19, 0x140cd7c8d);
    if (mod_bytes > 0x1000) Fail(0x18, 0x140cd7ca7);  // "too many package modules"
    if (reinterpret_cast<char*>(m->assets.end) - reinterpret_cast<char*>(m->assets.begin) > 0x3fc0)
        Fail(0x17, 0x140cd7cc0);  // "too many package assets"

    RbInsertResult ins;

    // permissions: std::set<std::string_view> at [rsp+0x170]
    RbSet perms;
    SetInit(&perms);
    SvSetGuard g_perms{&perms};
    for (CxxString* s = pb; s != pe; ++s) {
        std::uint64_t n = s->length;
        const char* p = s->ptr;
        bool known;
        if (n == 3 && p[0] == 'l' && p[1] == 'o' && p[2] == 'g') {
            known = true;
        } else if (n == 12 && std::memcmp(p, "context.read", 12) == 0) {
            known = true;
        } else if (n == 10 && std::memcmp(p, "world.read", 10) == 0) {
            known = true;
        } else {
            static constexpr std::uint64_t kNames[] = {
                0x140cd7cf4, 0x140cd7d00, 0x140cd7d0e, 0x140cd7d18, 0x140cd7d22, 0x140cd7d2d,
                0x140cd7d3a, 0x140cd7d48, 0x140cd7d54, 0x140cd7d63, 0x140cd7d72, 0x140cd7d7e,
                0x140cd7d8e, 0x140cd7d9d, 0x140cd7dab, 0x140cd7db5, 0x140cd7dc0, 0x140cd7dcd,
                0x140cd7ddd, 0x140cd7de9, 0x140cd7df6, 0x140cd7e05, 0x140cd7e0e, 0x140cd7e1a,
                0x140cd7e24, 0x140cd7e2e, 0x140cd7e39, 0x140cd7e45, 0x140cd7e53, 0x140cd7e63,
            };  // "player.read" .. "physics.platform"
            known = false;
            for (std::uint64_t va : kNames) {
                if (sub_140076850(s, GB_GP(const char, va))) {
                    known = true;
                    break;
                }
            }
            if (!known) Fail(0x12, 0x140cd7e74);  // "unknown permission"
            p = s->ptr;
        }
        StrView key{n, p};
        sub_14070fb90(&ins, &perms, &key);
        if (!ins.inserted) Fail(0x14, 0x140cd7e87);  // "duplicate permission"
    }

    // requires: std::set<std::string_view> at [rsp+0x140]
    RbSet deps;
    SetInit(&deps);
    SvSetGuard g_deps{&deps};
    for (LuaPkgStrPair* d = m->requires_.begin; d != m->requires_.end; ++d) {
        std::uint64_t n = d->first.length;
        if (n - 1 > 0x7f || !DottedName(d->first.ptr, n, startup)) Fail(0x23, 0x140cd7ea0);
        StrView ver{d->second.length, d->second.ptr};
        if (!sub_140954d70(&ver)) Fail(0x23, 0x140cd7ea0);  // "invalid dependency identity/version"
        StrView key{n, d->first.ptr};
        sub_14070fb90(&ins, &deps, &key);
        if (!ins.inserted) Fail(0x14, 0x140cd7ec4);  // "duplicate dependency"
    }

    // modules: names at [rsp+0x110], entries at [rsp+0xe0]
    RbSet mod_names;
    SetInit(&mod_names);
    SvSetGuard g_mod_names{&mod_names};
    RbSet mod_entries;
    SetInit(&mod_entries);
    SvSetGuard g_mod_entries{&mod_entries};
    for (LuaPkgStrPair* md = m->modules.begin; md != m->modules.end; ++md) {
        std::uint64_t n = md->first.length;
        if (n - 1 > 0x7f || !DottedName(md->first.ptr, n, false)) Fail(0x13, 0x140cd7ed9);  // "invalid module name"
        std::uint64_t elen = md->second.length;
        const char* ep = md->second.ptr;
        StrView ev{elen, ep};
        if (!sub_140954c50(&ev)) Fail(0x2d, 0x140cd7ef0);  // "module entry must be a portable relative path"
        if (elen == m->entry.length) {
            if (elen == 0 || std::memcmp(ep, m->entry.ptr, elen) == 0)
                Fail(0x22, 0x140cd7f20);  // "module entry duplicates main entry"
        }
        StrView kn{n, md->first.ptr};
        sub_14070fb90(&ins, &mod_names, &kn);
        if (!ins.inserted) Fail(0x15, 0x140cd7f43);  // "duplicate module name"
        StrView ke{md->second.length, md->second.ptr};
        sub_14070fb90(&ins, &mod_entries, &ke);
        if (!ins.inserted) Fail(0x16, 0x140cd7f59);  // "duplicate module entry"
    }

    // case-folded paths: std::set<std::string> at [rsp+0xb0]
    CxxString t90;  // [rsp+0x90]
    CxxString t70;  // [rsp+0x70]
    RbSet paths;
    void* header = &paths.color;
    LowerCopy(&t90, &t70, m->entry.ptr, m->entry.length);
    StrSetEmpty(&t90);
    SetInit(&paths);
    StrSetGuard g_paths{&paths};
    StrDisposeGuard g90{&t90, true};
    StrDisposeGuard g70{&t70, true};
    {
        void* pos[2];
        sub_14016dbe0(pos, &paths, t70.ptr, t70.length);
        void* parent = pos[1];
        if (parent != nullptr) {
            bool left = pos[0] != nullptr || parent == header;
            if (!left) {
                const CxxString* pk = reinterpret_cast<const CxxString*>(static_cast<char*>(parent) + 0x20);
                left = CompareKeys(t70.ptr, t70.length, pk->ptr, pk->length) < 0;
            }
            char* node = static_cast<char*>(sub_140af2030(0x40));
            CxxString* nk = reinterpret_cast<CxxString*>(node + 0x20);
            nk->ptr = nk->buf;
            try {
                sub_1400883a0(nk, t70.ptr, t70.length);
            } catch (...) {
                sub_140af1ff0(node, 0x40);
                throw;
            }
            sub_140aecde0(left, node, parent, header);
            ++paths.count;
        }
        g70.armed = false;
        sub_140acf650(&t70);
        StrFree(&t90);
    }
    for (LuaPkgStrPair* md = m->modules.begin; md != m->modules.end; ++md) {
        LowerCopy(&t90, &t70, md->second.ptr, md->second.length);
        g70.armed = true;
        sub_14015e090(&ins, &paths, &t70);
        bool inserted = ins.inserted;
        StrFree(&t70);
        StrSetEmpty(&t70);
        g70.armed = false;
        StrFree(&t90);
        StrSetEmpty(&t90);
        if (!inserted) Fail(0x21, 0x140cd7f70);  // "case-folded source path collision"
    }
    for (LuaPkgStrPair* a = m->assets.begin; a != m->assets.end; ++a) {
        StrView pv{a->first.length, a->first.ptr};
        if (!sub_140954c50(&pv)) Fail(0x20, 0x140cd7fe8);  // "invalid asset path or media type"
        std::uint64_t ml = a->second.length;
        const char* mt = a->second.ptr;
        bool ok;
        if (ml == 9) {
            ok = std::memcmp(mt, "image/png", 9) == 0 || std::memcmp(mt, "audio/ogg", 9) == 0 ||
                 std::memcmp(mt, "audio/wav", 9) == 0;
        } else if (ml == 10) {
            ok = std::memcmp(mt, "image/jpeg", 10) == 0;
        } else if (ml == 16) {
            ok = std::memcmp(mt, "application/json", 16) == 0;
        } else if (ml == 24) {
            ok = std::memcmp(mt, "application/octet-stream", 24) == 0;
        } else {
            ok = false;
        }
        if (!ok) Fail(0x20, 0x140cd7fe8);
        LowerCopy(&t90, &t70, a->first.ptr, a->first.length);
        g70.armed = true;
        if (t70.length >= 16 && std::memcmp(t70.ptr, "package.manifest", 16) == 0 &&
            (t70.length == 16 || t70.ptr[16] == '/'))
            Fail(0x23, 0x140cd8030);  // "asset path exposes package manifest"
        sub_14049fbb0(&ins, &paths, &t70);
        if (!ins.inserted) Fail(0x27, 0x140cd8058);  // "case-folded asset/source path collision"
        StrFree(&t70);
        StrSetEmpty(&t70);
        g70.armed = false;
    }
    // file/directory prefix collisions
    for (void* it = paths.left; it != header; it = sub_140aec260(it)) {
        const CxxString* key = reinterpret_cast<const CxxString*>(static_cast<char*>(it) + 0x20);
        std::uint64_t pos = 0;
        for (;;) {
            std::uint64_t f = sub_140a3ad40(key, '/', pos);
            if (f == ~0ull) break;
            std::uint64_t n = key->length;
            if (f <= n) n = f;
            // inline basic_string(key, 0, f)
            t90.ptr = t90.buf;
            if (n > 0xf) {
                std::uint64_t cap = n;
                t90.ptr = sub_140ad2550(&t90, &cap, 0);
                t90.capacity = cap;
                std::memcpy(t90.ptr, key->ptr, n);
            } else if (n == 1) {
                t90.buf[0] = key->ptr[0];
            } else if (n != 0) {
                std::memcpy(t90.ptr, key->ptr, n);
            }
            t90.ptr[n] = 0;
            t90.length = n;
            void* hit = sub_140478300(&paths, t90.ptr, n);
            StrFree(&t90);
            StrSetEmpty(&t90);
            if (hit != header) Fail(0x1f, 0x140cd8080);  // "file/directory prefix collision"
            pos = f + 1;
        }
    }
    g90.armed = false;  // t90 is empty here; the original has no _M_dispose on the normal path
}


namespace {

inline bool AssetDeclMatches(const LuaPkgStrPair* d, const LuaAssetSource* src) {
    std::uint64_t n = src->path.length;
    if (d->first.length != n) return false;
    if (n != 0 && std::memcmp(d->first.ptr, src->path.ptr, n) != 0) return false;
    std::uint64_t m = d->second.length;
    if (m != src->media_type.length) return false;
    return m == 0 || std::memcmp(d->second.ptr, src->media_type.ptr, m) == 0;
}

struct SvSetGuardArmed {  // landing pad only: std::set<std::string_view> destructor
    RbSet* s;
    bool armed;
    ~SvSetGuardArmed() {
        if (armed) sub_14070f9e0(s->parent);
    }
};

}  // namespace

// 0x14095a720: checks the loaded asset sources against the manifest
// declarations (same set, each declaration once), the total file count and
// the encoded byte budget; returns the total asset byte count.
std::uint64_t LuaPackage_ValidateSources(const LuaPackage* pkg) {
    LuaPackageManifest_Validate(&pkg->manifest);
    const LuaAssetSource* src = pkg->assets.begin;
    const LuaAssetSource* src_end = pkg->assets.end;
    const LuaPkgStrPair* db = pkg->manifest.assets.begin;
    const LuaPkgStrPair* de = pkg->manifest.assets.end;
    std::int64_t ndecl = (reinterpret_cast<const char*>(de) - reinterpret_cast<const char*>(db)) >> 6;
    std::int64_t nsrc = ((reinterpret_cast<const char*>(src_end) - reinterpret_cast<const char*>(src)) >> 3) *
                        static_cast<std::int64_t>(0x2e8ba2e8ba2e8ba3ull);
    if (ndecl != nsrc) Fail(0x2a, 0x140cd81b0);  // "asset source set differs from declarations"
    std::int64_t nmod = (reinterpret_cast<const char*>(pkg->manifest.modules.end) -
                         reinterpret_cast<const char*>(pkg->manifest.modules.begin)) >> 6;
    if (static_cast<std::uint64_t>(ndecl + nmod + 1) > 0x100)
        Fail(0x2b, 0x140cd81e0);  // "package source/asset file count exceeds 256"
    RbSet seen;
    SetInit(&seen);
    std::uint64_t total = 0;
    if (src_end == src) return total;
    SvSetGuardArmed guard{&seen, true};
    for (;;) {
        const LuaPkgStrPair* d = db;
        while (d != de && !AssetDeclMatches(d, src)) ++d;
        if (d == de) Fail(0x2e, 0x140cd8210);  // "asset source/declaration mismatch or duplicate"
        StrView key{src->path.length, src->path.ptr};
        RbInsertResult ins;
        sub_14070fb90(&ins, &seen, &key);
        if (!ins.inserted) Fail(0x2e, 0x140cd8210);
        std::int64_t size = reinterpret_cast<const char*>(src->data.end) - reinterpret_cast<const char*>(src->data.begin);
        if (size > 0x40000 || 0x400000 - total < static_cast<std::uint64_t>(size))
            Fail(0x22, 0x140cd8240);  // "asset encoded byte budget exceeded"
        total += static_cast<std::uint64_t>(size);
        ++src;
        if (src == src_end) break;
        db = pkg->manifest.assets.begin;
        de = pkg->manifest.assets.end;
    }
    guard.armed = false;
    // inline ~set: _M_erase(root) with the first level unrolled
    char* x = static_cast<char*>(seen.parent);
    while (x != nullptr) {
        sub_14070f9e0(*reinterpret_cast<void**>(x + 0x18));
        char* y = *reinterpret_cast<char**>(x + 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
    return total;
}


namespace {

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception + ctor(const char*) + __cxa_throw; the exception
// object is freed when the constructor throws (original landing pads).
[[noreturn]] void ThrowTruncated() {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140abd5c0(ex, GB_GP(const char, 0x140cd80a0));  // "truncated binary record"
    g.p = nullptr;
    *static_cast<char**>(ex) = GB_G(char*, 0x140d08000) + 0x10;
    sub_140af2760(ex, GB_G(void*, 0x140d06850), reinterpret_cast<void*>(&sub_14071b880));
}

[[noreturn]] void ThrowInvalidArgument(std::uint64_t msg_va) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, GB_GP(const char, msg_va));
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

struct FrameGuard {  // landing pad: frame destructor 0x1406e6d30
    void* f;
    ~FrameGuard() {
        if (f != nullptr) sub_1406e6d30(f);
    }
};

struct ByteReader {  // {data, size, pos}
    const std::uint8_t* data;
    std::uint64_t size;
    std::uint64_t pos;
};
struct ByteSpan {
    const std::uint8_t* ptr;
    std::uint64_t len;
};

}  // namespace

// 0x140959c90: decode a "LUT2" Lua transfer frame into *out (layout:
// LuaTransferDescriptor, batch_538) and validate it with 0x1409547c0.
// The 0x7c-byte header is copied verbatim to out+4..out+0x7c; the kind byte
// selects the trailing payload.
std::uint8_t* LuaTransferFrame_Decode(std::uint8_t* out, const ByteSpan* in, void* limits) {
    const std::uint8_t* d = in->ptr;
    std::uint64_t n = in->len;
    if (n > 0x4200) ThrowInvalidArgument(0x140cd775a);  // "Lua transfer frame too large"
    if (n <= 3) ThrowTruncated();
    std::uint32_t magic = static_cast<std::uint32_t>(d[1]) << 8 | static_cast<std::uint32_t>(d[2]) << 16 | d[0] |
                          static_cast<std::uint32_t>(d[3]) << 24;
    if (magic != 0x3254554c) ThrowInvalidArgument(0x140cd80b8);  // "unsupported Lua transfer protocol"
    if (n - 4 <= 1) ThrowTruncated();
    std::uint16_t ver;
    std::memcpy(&ver, d + 4, 2);
    if (ver != 2) ThrowInvalidArgument(0x140cd80b8);

    out[0] = 6;
    GB_FIELD(std::uint64_t, out, 0x78) = 0xffffffff00000000ull;
    GB_FIELD(std::uint32_t, out, 0x54) = 0;
    GB_FIELD(std::uint32_t, out, 0x80) = 0;
    GB_FIELD(std::uint64_t, out, 0x98) = 0;
    CxxString* code = &GB_FIELD(CxxString, out, 0xa0);
    code->ptr = code->buf;
    code->buf[0] = 0;
    code->length = 0;
    std::memset(out + 0x04, 0, 0x50);
    std::memset(out + 0x58, 0, 0x20);
    std::memset(out + 0x88, 0, 0x10);
    FrameGuard guard{out};

    if (n == 6) ThrowTruncated();
    std::uint8_t kind = d[6];
    out[0] = kind;
    if (n == 7) ThrowTruncated();
    if (d[7] != 0) ThrowInvalidArgument(0x140cd80e0);  // "noncanonical Lua transfer reserved byte"
    if (n - 8 <= 0x1f) ThrowTruncated();
    if (n - 0x28 <= 0xf) ThrowTruncated();
    if (n - 0x38 <= 0x1f) ThrowTruncated();
    if (n - 0x58 <= 3) ThrowTruncated();
    if (n - 0x5c <= 0x1f) ThrowTruncated();
    std::memcpy(out + 0x04, d + 0x08, 0x78);

    std::uint64_t end;
    std::uint64_t pos;
    switch (kind) {
    case 1: {
        ByteReader r{d, n, 0x7c};
        GB_FIELD(std::uint32_t, out, 0x78) = sub_14071e9b0(&r);
        end = r.size;
        pos = r.pos;
        break;
    }
    case 2: {
        ByteReader r{d, n, 0x7c};
        GB_FIELD(std::uint32_t, out, 0x7c) = sub_14071e9b0(&r);
        std::uint32_t v = sub_14071e9b0(&r);
        end = r.size;
        pos = r.pos;
        GB_FIELD(std::uint32_t, out, 0x80) = v;
        break;
    }
    case 3: {
        ByteReader r{d, n, 0x7c};
        GB_FIELD(std::uint32_t, out, 0x7c) = sub_14071e9b0(&r);
        GB_FIELD(std::uint32_t, out, 0x80) = sub_14071e9b0(&r);
        std::uint32_t len = sub_14071e9b0(&r);
        if (len - 1 > 0x3fff) ThrowInvalidArgument(0x140cd8108);  // "Lua chunk size outside limit"
        ByteSpan sp;
        sub_14071d270(&sp, &r, len);
        // inline vector<uint8_t>::_M_assign_aux(sp.ptr, sp.ptr + sp.len) at out+0x88
        std::uint8_t*& vb = GB_FIELD(std::uint8_t*, out, 0x88);
        std::uint8_t*& ve = GB_FIELD(std::uint8_t*, out, 0x90);
        std::uint8_t*& vc = GB_FIELD(std::uint8_t*, out, 0x98);
        std::uint8_t* b = vb;
        std::int64_t cnt = static_cast<std::int64_t>(sp.len);
        const std::uint8_t* src = sp.ptr;
        end = r.size;
        pos = r.pos;
        std::uint64_t capb = static_cast<std::uint64_t>(vc - b);
        if (capb < static_cast<std::uint64_t>(cnt)) {
            if (cnt < 0) sub_140b99a30(GB_GP(const char, 0x140cd8128));  // "cannot create std::vector larger than max_size()"
            std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(cnt)));
            std::memcpy(nb, src, static_cast<std::uint64_t>(cnt));
            if (b != nullptr) sub_140af1ff0(b, capb);
            vb = nb;
            ve = nb + cnt;
            vc = nb + cnt;
        } else {
            std::uint8_t* e = ve;
            std::int64_t sz = e - b;
            if (static_cast<std::uint64_t>(sz) < static_cast<std::uint64_t>(cnt)) {
                if (sz > 1) {
                    std::memmove(b, src, static_cast<std::uint64_t>(sz));
                    e = ve;
                } else if (sz == 1) {
                    *b = *src;
                    e = ve;
                }
                std::int64_t rest = cnt - sz;
                if (rest > 0)
                    e = static_cast<std::uint8_t*>(std::memcpy(e, src + sz, static_cast<std::uint64_t>(rest))) + rest;
                ve = e;
            } else {
                std::uint8_t* ne = b;
                if (cnt > 1) {
                    ne = static_cast<std::uint8_t*>(std::memmove(b, src, static_cast<std::uint64_t>(cnt))) + cnt;
                } else if (cnt == 1) {
                    *b = *src;
                    ne = b + 1;
                }
                if (ve != ne) ve = ne;
            }
        }
        break;
    }
    case 4:
    case 5:
        pos = 0x7c;
        end = n;
        break;
    case 6: {
        ByteReader r{d, n, 0x7c};
        std::uint16_t len = sub_14093dfc0(&r);
        end = r.size;
        std::uint64_t at = r.pos;
        if (len > 0x80) ThrowInvalidArgument(0x140cd8159);  // "Lua failure code too large"
        if (end - at < len) ThrowTruncated();
        CxxString tmp;
        tmp.ptr = tmp.buf;
        if (len == 0) {
            tmp.buf[0] = 0;
            tmp.length = 0;
        } else {
            const char* p = reinterpret_cast<const char*>(d) + at;
            if (p == nullptr) sub_140b71110();
            sub_140088440(&tmp, p, p + len, 0);
        }
        pos = len + at;
        sub_140ad3540(code, &tmp);
        sub_140acf650(&tmp);
        break;
    }
    default:
        ThrowInvalidArgument(0x140cd766a);  // "unknown Lua transfer kind"
    }
    if (pos != end) ThrowInvalidArgument(0x140cd8174);  // "trailing Lua transfer bytes"
    sub_1409547c0(out, limits);
    guard.f = nullptr;
    return out;
}


namespace {

struct WStrDisposeGuard {  // landing pad: wstring::_M_dispose
    gt::platform::CxxWString* s;
    ~WStrDisposeGuard() {
        if (s != nullptr) sub_140ad3860(s);
    }
};

struct PathGuard {  // landing pad: path::~path (0x1406323f0)
    FsPath* p;
    ~PathGuard() {
        if (p != nullptr) sub_1406323f0(p);
    }
};

// Inline ~path as emitted by the original: _M_cmpts first, then _M_pathname.
inline void PathDestroyInline(FsPath* p) {
    if (p->cmpts != 0) sub_140a2f180(&p->cmpts, p->cmpts);
    if (p->name.ptr != p->name.buf) sub_140af1ff0(p->name.ptr, p->name.capacity * 2 + 2);
}

// Inline basic_string<wchar_t> copy of src into a fresh *d (ptr already = buf).
inline void WStrCopyInline(gt::platform::CxxWString* d, const wchar_t* p, std::uint64_t n, std::uint64_t* tmp_cap) {
    *tmp_cap = n;
    d->ptr = d->buf;
    if (n > 7) {
        d->ptr = sub_140ad68f0(d, tmp_cap, 0);
        n = *tmp_cap;
        d->capacity = n;
        if (n == 0) {
            d->ptr[0] = p[0];
        } else if (n + 1 != 0) {
            std::memcpy(d->ptr, p, (n + 1) * 2);
        } else {
            n = ~0ull;
        }
    } else if (n != 0) {
        std::memcpy(d->buf, p, (n + 1) * 2);
    } else {
        d->buf[0] = p[0];
    }
    d->length = n;
}

}  // namespace

// 0x14095d8c0: resolve the package-relative path `rel` under `root`
// (each component appended and checked by 0x140957130), canonicalise it,
// require that it lies strictly below root, then load it via 0x1409574d0
// with the byte budget.  Returns out.
void* LuaPackage_ReadEntry(void* out, const FsPath* root, const CxxString* rel, std::uint64_t budget) {
    std::uint64_t tmp_cap;
    FsPath full;  // [rsp+0x90]
    WStrCopyInline(&full.name, root->name.ptr, root->name.length, &tmp_cap);
    PathGuard g_full{nullptr};
    {
        WStrDisposeGuard g_name{&full.name};
        sub_140a9d6d0(&full.cmpts, &root->cmpts);
        g_name.s = nullptr;
    }
    g_full.p = &full;

    FsPath relp;  // [rsp+0x60]
    PathGuard g_rel{nullptr};
    sub_140632950(&relp.name, rel->ptr, rel->ptr + rel->length);
    {
        WStrDisposeGuard g_name{&relp.name};
        sub_140a9d820(&relp.cmpts);
        g_name.s = nullptr;
    }
    g_rel.p = &relp;
    sub_140a9c5d0(&relp);

    // for (auto& c : relp) { full /= c; check(full, next(it) != end); }
    if ((relp.cmpts & 3) != 0) {
        if (relp.name.length != 0) {
            sub_140a9fd10(&full, &relp);
            sub_140957130(&full, false);
        }
    } else {
        const FsPathCmpt* cur = sub_140a2f260(&relp.cmpts);
        while (cur != sub_140a2f230(&relp.cmpts)) {
            sub_140a9fd10(&full, &cur->path);
            bool more = cur + 1 != sub_140a2f230(&relp.cmpts);
            sub_140957130(&full, more);
            ++cur;
        }
    }

    FsPath canon;  // [rsp+0x30]
    sub_140aa2200(&canon, &full);
    PathGuard g_canon{&canon};

    // canon must have root as a proper prefix (component-wise).
    bool c_single = (canon.cmpts & 3) != 0;
    bool c_at_end = c_single ? canon.name.length == 0 : false;
    const FsPathCmpt* ci = c_single ? nullptr : sub_140a2f260(&canon.cmpts);
    bool r_single = (root->cmpts & 3) != 0;
    bool r_at_end = r_single ? root->name.length == 0 : false;
    const FsPathCmpt* ri = r_single ? nullptr : sub_140a2f260(&root->cmpts);
    for (;;) {
        bool r_end = r_single ? r_at_end : ri == sub_140a2f230(&root->cmpts);
        if (r_end) {
            bool c_end = c_single ? c_at_end : ci == sub_140a2f230(&canon.cmpts);
            if (c_end) Fail(0x1a, 0x140cd846a);  // "entry escapes package root"
            break;
        }
        const FsPath* cp;
        if (c_single) {
            if (c_at_end) Fail(0x1a, 0x140cd846a);
            cp = &canon;
        } else {
            if (sub_140a2f230(&canon.cmpts) == ci) Fail(0x1a, 0x140cd846a);
            cp = &ci->path;
        }
        const FsPath* rp = r_single ? root : &ri->path;
        if (sub_140a2f280(rp, cp) != 0) Fail(0x1a, 0x140cd846a);
        if (r_single) r_at_end = true; else ++ri;
        if (c_single) c_at_end = true; else ++ci;
    }

    sub_1409574d0(out, &canon, budget);
    g_canon.p = nullptr;
    g_rel.p = nullptr;
    g_full.p = nullptr;
    PathDestroyInline(&canon);
    PathDestroyInline(&relp);
    PathDestroyInline(&full);
    return out;
}



namespace {

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;
constexpr std::uint64_t kSlash = 0x140cd8485;          // "/"
constexpr std::uint64_t kAppendErr = 0x140cd7adf;      // "basic_string::append"
constexpr std::uint64_t kReserveErr = 0x140cd8487;     // "vector::reserve"
constexpr std::uint64_t kReallocErr = 0x140cd82bb;     // "vector::_M_realloc_append"

// dst_new = std::move(src.append(p, n)), with append's inline length check.
inline void AppendMoveNew(CxxString* dst_new, CxxString* src, const char* p, std::uint64_t n) {
    if (kStrMax - src->length < n) sub_140b99a30(GB_GP(const char, kAppendErr));
    CxxString* r = sub_140ad2390(src, p, n);
    StrMoveNew(dst_new, r);
}

// Inline std::string(p, n) into a fresh *d (copies n + 1 bytes incl. terminator).
inline void StrCopyNew(CxxString* d, const char* p, std::uint64_t n) {
    d->ptr = d->buf;
    if (n > 0xf) {
        std::uint64_t cap = n;
        d->ptr = sub_140ad2550(d, &cap, 0);
        d->capacity = cap;
        n = cap;
        if (n == 0) {
            d->ptr[0] = p[0];
        } else if (n + 1 != 0) {
            std::memcpy(d->ptr, p, n + 1);
        } else {
            n = ~0ull;
        }
    } else if (n != 0) {
        std::memcpy(d->buf, p, n + 1);
    } else {
        d->buf[0] = p[0];
    }
    d->length = n;
}

struct PackageGuard {  // landing pad: LuaPackage destructor 0x14062eb40
    LuaPackage* p;
    ~PackageGuard() {
        if (p != nullptr) sub_14062eb40(p);
    }
};

template <class T>
inline std::uint64_t VecBytes(const RawVec<T>& v) {
    return static_cast<std::uint64_t>(reinterpret_cast<const char*>(v.end) - reinterpret_cast<const char*>(v.begin));
}

inline void RelocateModule(LuaModuleSource* d, LuaModuleSource* s) {
    StrMoveNew(&d->name, &s->name);
    StrMoveNew(&d->source, &s->source);
    StrMoveNew(&d->chunk, &s->chunk);
    StrFree(&s->chunk);
    StrFree(&s->source);
    StrFree(&s->name);
}

inline void RelocateAsset(LuaAssetSource* d, LuaAssetSource* s) {
    StrMoveNew(&d->path, &s->path);
    StrMoveNew(&d->media_type, &s->media_type);
    d->data = s->data;
    StrFree(&s->media_type);
    StrFree(&s->path);
}

template <class T, void (*Reloc)(T*, T*)>
void VecReserve(RawVec<T>* v, std::uint64_t n) {
    std::uint64_t capn = static_cast<std::uint64_t>(v->cap - v->begin);
    if (capn >= n) return;
    T* old_b = v->begin;
    T* old_e = v->end;
    std::uint64_t bytes = n * sizeof(T);
    T* nb = static_cast<T*>(sub_140af2030(bytes));
    T* d = nb;
    for (T* s = old_b; s != old_e; ++s, ++d) Reloc(d, s);
    std::uint64_t cap_bytes = static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(old_b));
    if (old_b != nullptr) sub_140af1ff0(old_b, cap_bytes);
    v->begin = nb;
    v->end = reinterpret_cast<T*>(reinterpret_cast<char*>(nb) + (reinterpret_cast<char*>(old_e) - reinterpret_cast<char*>(old_b)));
    v->cap = reinterpret_cast<T*>(reinterpret_cast<char*>(nb) + bytes);
}

// _M_realloc_append: construct the new element (via Make) first, then relocate.
template <class T, void (*Reloc)(T*, T*), class Make>
void VecReallocAppend(RawVec<T>* v, std::uint64_t max_n, Make make) {
    T* old_b = v->begin;
    T* old_e = v->end;
    std::uint64_t n = static_cast<std::uint64_t>(old_e - old_b);
    if (n == max_n) sub_140b99a30(GB_GP(const char, kReallocErr));
    std::uint64_t len = n + (n != 0 ? n : 1);
    if (len > max_n) len = max_n;
    std::uint64_t bytes = len * sizeof(T);
    T* nb = static_cast<T*>(sub_140af2030(bytes));
    make(nb + n);
    T* d = nb;
    for (T* s = old_b; s != old_e; ++s, ++d) Reloc(d, s);
    std::uint64_t cap_bytes = static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(old_b));
    if (old_b != nullptr) sub_140af1ff0(old_b, cap_bytes);
    v->begin = nb;
    v->end = d + 1;
    v->cap = reinterpret_cast<T*>(reinterpret_cast<char*>(nb) + bytes);
}

template <class T>
inline void VecMoveFresh(RawVec<T>* d, RawVec<T>* s) {
    *d = *s;
    s->begin = nullptr;
    s->end = nullptr;
    s->cap = nullptr;
}

}  // namespace

// 0x14095de00: build a LuaPackage from a package root and a (validated)
// manifest: moves the manifest in, reads the main entry and every module
// source (shared byte budget), builds the "<id>/<version>/<entry>" chunk
// names, reads every asset (4 MiB total, 256 KiB each) and validates the
// result with 0x14095a720.
LuaPackage* LuaPackage_Load(LuaPackage* out, const FsPath* root, LuaPackageManifest* m, std::uint64_t budget) {
    LuaPackageManifest_Validate(m);

    LuaPackageManifest* om = &out->manifest;
    StrSetEmpty(&om->id);
    StrSetEmpty(&om->version);
    StrSetEmpty(&om->entry);
    StrSetEmpty(&om->activation);
    StrSetEmpty(&out->entry_source);
    StrSetEmpty(&out->entry_chunk);
    om->permissions = {};
    om->requires_ = {};
    om->modules = {};
    om->assets = {};
    out->modules = {};
    out->assets = {};
    om->api = 1;

    StrMoveNew(&om->id, &m->id);
    StrMoveNew(&om->version, &m->version);
    om->api = m->api;
    StrMoveNew(&om->entry, &m->entry);
    VecMoveFresh(&om->permissions, &m->permissions);
    VecMoveFresh(&om->requires_, &m->requires_);
    StrMoveNew(&om->activation, &m->activation);
    VecMoveFresh(&om->modules, &m->modules);
    VecMoveFresh(&om->assets, &m->assets);
    PackageGuard g_out{out};

    // main entry
    {
        CxxString src;  // [rsp+0xf0]
        sub_14095d8c0(&src, root, &om->entry, budget);
        StrFree(&out->entry_source);
        StrMoveNew(&out->entry_source, &src);
        StrFree(&src);
    }
    // entry chunk name: id + "/" + version + "/" + entry
    {
        CxxString t0, t1, t2, t3;  // [rsp+0xf0], [0xd0], [0xb0], [0x90]
        sub_140087fa0(&t0, om->id.ptr, om->id.length, GB_GP(const char, kSlash));
        StrDisposeGuard g0{&t0, true};
        AppendMoveNew(&t1, &t0, om->version.ptr, om->version.length);
        StrDisposeGuard g1{&t1, true};
        AppendMoveNew(&t2, &t1, GB_GP(const char, kSlash), 1);
        StrDisposeGuard g2{&t2, true};
        AppendMoveNew(&t3, &t2, om->entry.ptr, om->entry.length);
        StrDisposeGuard g3{&t3, true};
        sub_140ad3540(&out->entry_chunk, &t3);
        g3.armed = g2.armed = g1.armed = g0.armed = false;
        StrFree(&t3);
        StrFree(&t2);
        StrFree(&t1);
        StrFree(&t0);
    }

    // modules
    std::uint64_t remaining = out->entry_source.length;
    {
        std::uint64_t mbytes = VecBytes(om->modules);
        if (mbytes > 0x5555555555555540ull) sub_140b99a30(GB_GP(const char, kReserveErr));
        VecReserve<LuaModuleSource, &RelocateModule>(&out->modules, mbytes >> 6);
    }
    LuaPkgStrPair* mod_end = om->modules.end;
    remaining = budget - remaining;
    for (LuaPkgStrPair* md = om->modules.begin; md != mod_end; ++md) {
        CxxString src;  // [rsp+0x70]
        sub_14095d8c0(&src, root, &md->second, remaining);
        StrDisposeGuard g_src{&src, true};
        std::uint64_t srclen = src.length;
        CxxString name;  // [rsp+0xf0]
        StrCopyNew(&name, md->first.ptr, md->first.length);
        StrDisposeGuard g_name{&name, true};
        CxxString source;  // [rsp+0x110]
        StrMoveNew(&source, &src);
        StrDisposeGuard g_source{&source, true};
        CxxString c0, c1, c2, chunk;  // [rsp+0xd0], [0xb0], [0x90], [0x130]
        StrSetEmpty(&c0);
        StrDisposeGuard g0{&c0, true};
        std::uint64_t idlen = om->id.length;
        const char* idp = om->id.ptr;
        sub_140ad2260(&c0, idlen + 1);
        if (kStrMax - c0.length < idlen) sub_140b99a30(GB_GP(const char, kAppendErr));
        sub_140ad2390(&c0, idp, idlen);
        if (c0.length == kStrMax) sub_140b99a30(GB_GP(const char, kAppendErr));
        sub_140ad2390(&c0, GB_GP(const char, kSlash), 1);
        AppendMoveNew(&c1, &c0, om->version.ptr, om->version.length);
        StrDisposeGuard g1{&c1, true};
        AppendMoveNew(&c2, &c1, GB_GP(const char, kSlash), 1);
        StrDisposeGuard g2{&c2, true};
        AppendMoveNew(&chunk, &c2, md->second.ptr, md->second.length);
        StrDisposeGuard g_chunk{&chunk, true};

        auto make = [&](LuaModuleSource* e) {
            StrMoveNew(&e->name, &name);
            StrMoveNew(&e->source, &source);
            StrMoveNew(&e->chunk, &chunk);
        };
        if (out->modules.end != out->modules.cap) {
            make(out->modules.end);
            ++out->modules.end;
        } else {
            VecReallocAppend<LuaModuleSource, &RelocateModule>(&out->modules, 0x155555555555555ull, make);
        }
        g_chunk.armed = g2.armed = g1.armed = g0.armed = false;
        g_source.armed = g_name.armed = g_src.armed = false;
        StrFree(&name);
        StrFree(&c2);
        StrFree(&c1);
        StrFree(&c0);
        StrFree(&src);
        remaining -= srclen;
    }

    // assets
    {
        std::uint64_t abytes = VecBytes(om->assets);
        if (abytes > 0x5d1745d1745d1740ull) sub_140b99a30(GB_GP(const char, kReserveErr));
        VecReserve<LuaAssetSource, &RelocateAsset>(&out->assets, abytes >> 6);
    }
    LuaPkgStrPair* asset_end = om->assets.end;
    std::uint64_t used = 0;
    for (LuaPkgStrPair* a = om->assets.begin; a != asset_end; ++a) {
        std::uint64_t limit = 0x400000 - used;
        if (used - 0x3c0001 >= 0x40000) limit = 0x40000;
        CxxString data;  // [rsp+0xd0]
        sub_14095d8c0(&data, root, &a->first, limit);
        StrDisposeGuard g_data{&data, true};
        std::uint64_t datalen = data.length;
        CxxString path;  // [rsp+0xf0]
        StrCopyNew(&path, a->first.ptr, a->first.length);
        StrDisposeGuard g_path{&path, true};
        CxxString media;  // [rsp+0x110]
        StrCopyNew(&media, a->second.ptr, a->second.length);
        StrDisposeGuard g_media{&media, true};
        RawVec<std::uint8_t> bytes;  // [rsp+0x130]
        if (data.length != 0) {
            std::uint64_t n = data.length;
            std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(n));
            bytes.begin = p;
            bytes.end = p + n;
            bytes.cap = p + n;
            std::memcpy(p, data.ptr, n);
        } else {
            bytes.begin = nullptr;
            bytes.end = nullptr;
            bytes.cap = nullptr;
        }
        auto make = [&](LuaAssetSource* e) {
            StrMoveNew(&e->path, &path);
            StrMoveNew(&e->media_type, &media);
            e->data = bytes;
            bytes.begin = nullptr;
            bytes.end = nullptr;
            bytes.cap = nullptr;
        };
        if (out->assets.end != out->assets.cap) {
            make(out->assets.end);
            ++out->assets.end;
        } else {
            VecReallocAppend<LuaAssetSource, &RelocateAsset>(&out->assets, 0x1745d1745d1745dull, make);
        }
        g_media.armed = g_path.armed = g_data.armed = false;
        StrFree(&media);
        StrFree(&path);
        StrFree(&data);
        used += datalen;
    }

    LuaPackage_ValidateSources(out);
    g_out.p = nullptr;
    return out;
}



namespace {

struct ManifestGuard {  // landing pad: manifest destructor 0x14062e910
    LuaPackageManifest* m;
    ~ManifestGuard() {
        if (m != nullptr) sub_14062e910(reinterpret_cast<gt::lua_bridge::LuaAutoPackage*>(m));
    }
};

struct FieldVec {  // std::vector<std::string_view>
    StrView* begin;
    StrView* end;
    StrView* cap;
};

struct FieldVecGuard {  // landing pad: operator delete(begin, cap - begin)
    FieldVec* v;
    ~FieldVecGuard() {
        if (v != nullptr) sub_140af1ff0(v->begin, Bytes(v->begin, v->cap));
    }
};

void FieldPush(FieldVec* v, std::uint64_t len, const char* ptr) {
    if (v->end != v->cap) {
        v->end->len = len;
        v->end->ptr = ptr;
        ++v->end;
        return;
    }
    std::uint64_t used = Bytes(v->begin, v->end);
    std::uint64_t n = used >> 4;
    if (n == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, kReallocErr));
    std::uint64_t len_n = n + (n != 0 ? n : 1);
    if (len_n > 0x7ffffffffffffffull) len_n = 0x7ffffffffffffffull;
    std::uint64_t bytes = len_n << 4;
    StrView* nb = static_cast<StrView*>(sub_140af2030(bytes));
    StrView* slot = reinterpret_cast<StrView*>(reinterpret_cast<char*>(nb) + used);
    slot->ptr = ptr;
    slot->len = len;
    StrView* d = nb;
    for (StrView* s = v->begin; s != v->end; ++s, ++d) *d = *s;
    if (v->begin != nullptr) sub_140af1ff0(v->begin, Bytes(v->begin, v->cap));
    v->begin = nb;
    v->end = d + 1;
    v->cap = reinterpret_cast<StrView*>(reinterpret_cast<char*>(nb) + bytes);
}

inline void RelocatePair(LuaPkgStrPair* d, LuaPkgStrPair* s) {
    StrMoveNew(&d->first, &s->first);
    StrMoveNew(&d->second, &s->second);
}

inline void RelocateString(CxxString* d, CxxString* s) { StrMoveNew(d, s); }

// push_back(pair{std::move(a), std::move(b)}) on a vector of 0x40-byte pairs.
void PairPush(RawVec<LuaPkgStrPair>* v, CxxString* a, CxxString* b) {
    auto make = [&](LuaPkgStrPair* e) {
        StrMoveNew(&e->first, a);
        StrMoveNew(&e->second, b);
    };
    if (v->end != v->cap) {
        make(v->end);
        ++v->end;
    } else {
        VecReallocAppend<LuaPkgStrPair, &RelocatePair>(v, 0x1ffffffffffffffull, make);
    }
}

// Inline std::string(p, n) with the null-pointer logic_error check.
inline void StrFromRange(CxxString* d, const char* p, std::uint64_t n) {
    d->ptr = d->buf;
    if (p == nullptr) sub_140b71110();
    if (n > 0xf) {
        std::uint64_t cap = n;
        d->ptr = sub_140ad2550(d, &cap, 0);
        d->capacity = cap;
        std::memcpy(d->ptr, p, n);
        n = cap;
    } else if (n == 1) {
        d->buf[0] = p[0];
    } else if (n != 0) {
        std::memcpy(d->buf, p, n);
    }
    d->ptr[n] = 0;
    d->length = n;
}

inline bool KeyIs(const StrView& k, std::uint64_t n, std::uint64_t lit_va) {
    return k.len == n && std::memcmp(k.ptr, GB_GP(const char, lit_va), n) == 0;
}

}  // namespace

// 0x14095ac60: parse a text package manifest ('\n'-separated records of
// '|'-separated fields, optional trailing '\r', at most 128 records of at
// most 1024 bytes) into *m and validate it with 0x140958670.
LuaPackageManifest* LuaPackageManifest_Parse(LuaPackageManifest* m, const StrView* text) {
    std::uint64_t remaining = text->len;  // [rsp+0x48]
    const char* cur = text->ptr;          // [rsp+0x30]
    if (remaining - 1 > 0x7fff) Fail(0x28, 0x140cd8268);  // "manifest is empty or exceeds 32768 bytes"

    StrSetEmpty(&m->id);
    StrSetEmpty(&m->version);
    m->api = 1;
    StrSetEmpty(&m->entry);
    StrSetEmpty(&m->activation);
    m->permissions = {};
    m->requires_ = {};
    m->modules = {};
    m->assets = {};
    ManifestGuard g_m{m};
    RbSet singletons;  // [rsp+0xb0]
    SetInit(&singletons);
    SvSetGuard g_set{&singletons};
    std::uint64_t records_left = 0x81;

    for (;;) {
        const char* nl = static_cast<const char*>(std::memchr(cur, '\n', remaining));
        std::uint64_t pos;
        std::uint64_t linelen;
        if (nl == nullptr) {
            pos = ~0ull;
            linelen = remaining;
        } else {
            pos = static_cast<std::uint64_t>(nl - cur);
            linelen = remaining;
            if (pos <= remaining) linelen = pos;
            if (linelen == 0) Fail(0x22, 0x140cd8298);  // "empty or oversized manifest record"
        }
        if (cur[linelen - 1] == '\r') {
            if (linelen == 1) Fail(0x22, 0x140cd8298);
            --linelen;
        }
        if (linelen > 0x400) Fail(0x22, 0x140cd8298);
        if (--records_left == 0) Fail(0x19, 0x140cd7c8d);  // "too many manifest records"

        FieldVec fv{nullptr, nullptr, nullptr};
        FieldVecGuard g_fv{&fv};
        {
            const char* p = cur;
            std::uint64_t n = linelen;
            for (;;) {
                std::uint64_t flen;
                std::uint64_t next;
                if (n == 0) {
                    flen = 0;
                    next = ~0ull;
                } else {
                    const char* bar = static_cast<const char*>(std::memchr(p, '|', n));
                    next = static_cast<std::uint64_t>(bar - p);
                    flen = next;
                    if (n <= next) flen = n;
                    if (bar == nullptr) {
                        flen = n;
                        next = ~0ull;
                    }
                }
                FieldPush(&fv, flen, p);
                if (static_cast<std::int64_t>(Bytes(fv.begin, fv.end)) > 0x30)
                    Fail(0x1a, 0x140cd82d5);  // "record has too many fields"
                if (next == ~0ull) break;
                p += next + 1;
                n -= next + 1;
            }
        }
        std::uint64_t fbytes = Bytes(fv.begin, fv.end);
        StrView* f = fv.begin;
        if (fbytes <= 0x10 || f[0].len == 0 || f[1].len == 0) Fail(0x1a, 0x140cd82f0);  // "empty/missing record field"
        std::uint64_t vlen = f[1].len;
        StrView key = f[0];  // [rsp+0xa0]
        bool generic = true;
        if (key.len == 8) {
            if (std::memcmp(f[0].ptr, "requires", 8) == 0) {
                generic = false;
                if (fbytes != 0x30 || f[2].len == 0) Fail(0x23, 0x140cd8310);  // "requires needs id and exact version"
                CxxString id;  // [rsp+0xe0]
                StrFromRange(&id, f[1].ptr, vlen);
                StrDisposeGuard g_id{&id, true};
                CxxString ver;  // [rsp+0x100]
                StrFromRange(&ver, f[2].ptr, f[2].len);
                StrDisposeGuard g_ver{&ver, true};
                PairPush(&m->requires_, &id, &ver);
                g_ver.armed = g_id.armed = false;
                StrFree(&ver);
                StrFree(&id);
            }
        } else if (key.len == 6) {
            if (std::memcmp(f[0].ptr, "module", 6) == 0) {
                generic = false;
                if (fbytes != 0x30 || f[2].len == 0) Fail(0x24, 0x140cd8340);  // "module needs name and relative entry"
                CxxString name;
                sub_140158c50(&name, f[1].ptr, vlen);
                StrDisposeGuard g_name{&name, true};
                CxxString entry;
                sub_140158c50(&entry, f[2].ptr, f[2].len);
                StrDisposeGuard g_entry{&entry, true};
                PairPush(&m->modules, &name, &entry);
                g_entry.armed = g_name.armed = false;
                StrFree(&entry);
                StrFree(&name);
            }
        } else if (key.len == 5) {
            if (std::memcmp(f[0].ptr, "asset", 5) == 0) {
                generic = false;
                if (fbytes != 0x30 || f[2].len == 0) Fail(0x28, 0x140cd8370);  // "asset needs relative path and media type"
                CxxString path;
                sub_140158c50(&path, f[1].ptr, vlen);
                StrDisposeGuard g_path{&path, true};
                CxxString media;
                sub_140158c50(&media, f[2].ptr, f[2].len);
                StrDisposeGuard g_media{&media, true};
                PairPush(&m->assets, &path, &media);
                g_media.armed = g_path.armed = false;
                StrFree(&media);
                StrFree(&path);
            }
        } else if (key.len == 10) {
            if (fbytes != 0x20) Fail(0x1f, 0x140cd83a0);  // "record needs exactly two fields"
            if (std::memcmp(f[0].ptr, "permission", 10) == 0) {
                generic = false;
                RawVec<CxxString>* pv = &m->permissions;
                if (pv->end != pv->cap) {
                    sub_140158c50(pv->end, f[1].ptr, vlen);
                    ++pv->end;
                } else {
                    VecReallocAppend<CxxString, &RelocateString>(
                        pv, 0x3ffffffffffffffull, [&](CxxString* e) { sub_140158c50(e, f[1].ptr, vlen); });
                }
            }
        }
        if (generic) {
            if (fbytes != 0x20) Fail(0x1f, 0x140cd83a0);  // "record needs exactly two fields"
            RbInsertResult ins;
            sub_14070fb90(&ins, &singletons, &key);
            if (!ins.inserted) Fail(0x1a, 0x140cd83cb);  // "duplicate singleton record"
            if (KeyIs(key, 6, 0x140cd83e6)) {  // "format"
                if (!(vlen == 1 && f[1].ptr[0] == '1')) Fail(0x1b, 0x140cd83ed);  // "unsupported manifest format"
            } else if (KeyIs(key, 2, 0x140cd8409)) {  // "id"
                sub_140acf670(&m->id, 0, m->id.length, f[1].ptr, vlen);
            } else if (KeyIs(key, 7, 0x140cd840c)) {  // "version"
                sub_140acf670(&m->version, 0, m->version.length, f[1].ptr, vlen);
            } else if (KeyIs(key, 3, 0x140cd8414)) {  // "api"
                StrView v = f[1];
                if (vlen != 1) Fail(0x17, 0x140cd7c2a);  // "unsupported API version"
                StrView one{1, GB_GP(const char, 0x140cd8418)};  // "1"
                if (sub_1406334d0(&v, &one) != 0) Fail(0x17, 0x140cd7c2a);
            } else if (KeyIs(key, 5, 0x140cd841a)) {  // "entry"
                sub_140acf670(&m->entry, 0, m->entry.length, f[1].ptr, vlen);
            } else if (KeyIs(key, 10, 0x140cd8420)) {  // "activation"
                sub_140acf670(&m->activation, 0, m->activation.length, f[1].ptr, vlen);
            } else {
                Fail(0x17, 0x140cd842b);  // "unknown manifest record"
            }
        }

        g_fv.v = nullptr;
        if (pos == ~0ull) {
            sub_140af1ff0(fv.begin, Bytes(fv.begin, fv.cap));
            break;
        }
        cur += pos + 1;
        sub_140af1ff0(fv.begin, Bytes(fv.begin, fv.cap));
        remaining -= pos + 1;
        if (remaining == 0) break;
    }
    if (singletons.count != 6) Fail(0x21, 0x140cd8448);  // "missing mandatory manifest record"
    LuaPackageManifest_Validate(m);
    g_m.m = nullptr;
    return m;  // g_set: std::set destructor (0x14070f9e0) as in the original epilogue
}


namespace {

struct FindExtResult {  // pair<const string_type*, size_t> from path::_M_find_extension
    const gt::platform::CxxWString* s;
    std::uint64_t pos;
};

// Inline basic_string<wchar_t>(p, n) directly into *d (+ terminator), with
// the original's allocation pattern (_M_create when n > 7).
inline void WStrConstructRange(gt::platform::CxxWString* d, const wchar_t* p, std::uint64_t n) {
    d->ptr = d->buf;
    std::uint64_t bytes = n * 2;
    if (bytes > 0xe) {
        std::uint64_t cap = n;
        d->ptr = sub_140ad68f0(d, &cap, 0);
        d->capacity = cap;
        std::memcpy(d->ptr, p, bytes);
        n = cap;
    } else if (n == 1) {
        d->buf[0] = p[0];
    } else if (n != 0) {
        std::memcpy(d->buf, p, bytes);
    }
    d->ptr[n] = 0;
    d->length = n;
}

inline void PathEmpty(FsPath* p) {
    p->name.ptr = p->name.buf;
    p->name.length = 0;
    p->name.buf[0] = 0;
    sub_140a9d820(&p->cmpts);
}

struct AutoPkgGuard {  // landing pad: package descriptor destructor 0x14062e910
    gt::lua_bridge::LuaAutoPackage* p;
    ~AutoPkgGuard() {
        if (p != nullptr) sub_14062e910(p);
    }
};

}  // namespace

// 0x140961ee0: build a LuaPackage for a loose "<name>.lua" script: the
// automatic manifest uses the file stem as package name and the file name as
// entry; the package root is the script's parent directory.
LuaPackage* LuaPackage_LoadLoose(LuaPackage* out, const FsPath* script, std::uint64_t budget) {
    FsPath p;  // [rsp+0xa0]
    sub_140957b70(&p, script, false);
    PathGuard g_p{&p};
    int cmp;
    {
        FsPath lua_ext;  // [rsp+0x130]
        sub_140632db0(&lua_ext, GB_GP(const char, 0x140cd8497));  // ".lua"
        PathGuard g_lua{&lua_ext};
        FindExtResult fe;
        sub_140a2e420(&fe, &p);
        FsPath ext;  // [rsp+0x160] p.extension()
        if (fe.pos == ~0ull || fe.s == nullptr) {
            PathEmpty(&ext);
        } else {
            std::uint64_t len = fe.s->length;
            if (len < fe.pos)
                sub_140b99ad0(GB_GP(const char, 0x140cd7a30), GB_GP(const char, 0x140cd849c), fe.pos, len);
            WStrConstructRange(&ext.name, fe.s->ptr + fe.pos, len - fe.pos);
            {
                WStrDisposeGuard g_name{&ext.name};
                sub_140a9d820(&ext.cmpts);
                PathGuard g_ext{&ext};
                g_name.s = nullptr;
                sub_140a9c5d0(&ext);
                g_ext.p = nullptr;
            }
        }
        {
            PathGuard g_ext{&ext};
            cmp = sub_140a2f280(&ext, &lua_ext);
            g_ext.p = nullptr;
        }
        PathDestroyInline(&ext);
        g_lua.p = nullptr;
        PathDestroyInline(&lua_ext);
    }
    if (cmp != 0) Fail(0x28, 0x140cd84b8);  // "loose package must have a .lua extension"

    // p.filename() -> [rsp+0xd0]
    FsPath fname;
    std::uint64_t tmp_cap;
    const FsPath* src = nullptr;
    if (p.name.length != 0) {
        unsigned type = static_cast<unsigned>(p.cmpts) & 3;
        if (type == 3) {
            src = &p;
        } else if (type == 0 && p.name.ptr[p.name.length - 1] != L'\\') {
            const FsPathCmpt* e = sub_140a2f230(&p.cmpts);
            if ((p.cmpts & 3) != 0) {
                if ((p.cmpts & 3) == 3) src = &p;
            } else if ((~static_cast<unsigned>(e[-1].path.cmpts) & 3) == 0) {
                src = &e[-1].path;
            }
        }
    }
    if (src != nullptr) {
        WStrCopyInline(&fname.name, src->name.ptr, src->name.length, &tmp_cap);
        WStrDisposeGuard g_name{&fname.name};
        sub_140a9d6d0(&fname.cmpts, &src->cmpts);
        g_name.s = nullptr;
    } else {
        PathEmpty(&fname);
    }
    PathGuard g_fname{&fname};

    CxxString name_u8;  // [rsp+0x60]
    {
        gt::lua_bridge::WStrView sv{fname.name.length, fname.name.ptr};
        sub_140643810(&name_u8, &sv);
    }
    StrDisposeGuard g_name_u8{&name_u8, true};

    // p.stem() -> [rsp+0x100]
    FsPath stem;
    {
        FindExtResult fe;
        sub_140a2e420(&fe, &p);
        if (fe.pos == 0 || fe.s == nullptr) {
            PathEmpty(&stem);
        } else {
            std::uint64_t n = fe.pos;
            if (n > fe.s->length) n = fe.s->length;
            WStrConstructRange(&stem.name, fe.s->ptr, n);
            WStrDisposeGuard g_name{&stem.name};
            sub_140a9d820(&stem.cmpts);
            PathGuard g_stem{&stem};
            g_name.s = nullptr;
            sub_140a9c5d0(&stem);
            g_stem.p = nullptr;
        }
    }
    PathGuard g_stem{&stem};

    CxxString stem_u8;  // [rsp+0x80]
    {
        gt::lua_bridge::WStrView sv{stem.name.length, stem.name.ptr};
        sub_140643810(&stem_u8, &sv);
    }
    StrDisposeGuard g_stem_u8{&stem_u8, true};

    gt::lua_bridge::LuaAutoPackage pkg;  // [rsp+0x160]
    sub_140958080(&pkg, &stem_u8, &name_u8);
    AutoPkgGuard g_pkg{&pkg};

    FsPath parent;  // [rsp+0x130]
    sub_140a2d080(&parent, &p);
    PathGuard g_parent{&parent};

    sub_14095de00(out, &parent, &pkg, budget);

    g_parent.p = nullptr;
    PathDestroyInline(&parent);
    g_pkg.p = nullptr;
    sub_14062e910(&pkg);
    g_stem_u8.armed = false;
    StrFree(&stem_u8);
    g_stem.p = nullptr;
    PathDestroyInline(&stem);
    g_name_u8.armed = false;
    StrFree(&name_u8);
    g_fname.p = nullptr;
    PathDestroyInline(&fname);
    g_p.p = nullptr;
    PathDestroyInline(&p);
    return out;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140958670, gt::lua_bridge::LuaPackageManifest_Validate)
GB_HOOK(0x14095a720, gt::lua_bridge::LuaPackage_ValidateSources)
GB_HOOK(0x140959c90, gt::lua_bridge::LuaTransferFrame_Decode)
GB_HOOK(0x14095d8c0, gt::lua_bridge::LuaPackage_ReadEntry)
GB_HOOK(0x140961ee0, gt::lua_bridge::LuaPackage_LoadLoose)
GB_HOOK(0x14095de00, gt::lua_bridge::LuaPackage_Load)
GB_HOOK(0x14095ac60, gt::lua_bridge::LuaPackageManifest_Parse)
