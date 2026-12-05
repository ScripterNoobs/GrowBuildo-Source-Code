// Batch gt-0537 (index 536): Lua release package validation helpers
// ("Lua release: ..." exceptions built by 0x140b97760).
//
//  0x140945d70  validates a release package descriptor: file/dependency counts,
//               per-file path checks (0x140943350), strictly ordered paths,
//               case-insensitive uniqueness (std::set<std::string> of lowercased
//               paths), "exactly one entry", aggregate byte limit, no file path
//               that is also a directory prefix, strictly ordered dependencies,
//               then builds the derived state (0x140943fb0 / 0x14062eda0) and
//               runs 0x140958670 on a copy with its name vector cleared.
//  0x1409464a0  offer check: nonce[0x00..0x20), token[0x20..0x30),
//               digest[0x30..0x50), digest[0x54..0x74) must each be nonzero.
//  0x140946660  SHA-256 of a byte span through BCrypt (CNG).
#include <cstddef>
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_536_types.hpp"

using gt::enet::RawString;
using gt::lua_bridge::ReleaseByteSpan;
using gt::lua_bridge::ReleaseDependency;
using gt::lua_bridge::ReleaseErrorView;
using gt::lua_bridge::ReleaseFileEntry;
using gt::lua_bridge::ReleasePackage;
using gt::lua_bridge::ReleasePackageState;
using gt::lua_bridge::ReleaseSetInsertResult;
using gt::lua_bridge::ReleaseSha256;
using gt::lua_bridge::ReleaseStringSet;

extern "C" {
[[noreturn]] void sub_140b97760(const ReleaseErrorView* msg);       // throw "Lua release: <msg>"
std::uint8_t sub_140943350(ReleaseFileEntry* entry, std::uint64_t limit);  // per-file path/size check
void* sub_14015e090(ReleaseSetInsertResult* ret, ReleaseStringSet* set, RawString* key);  // set<string>::insert
void* sub_140478300(ReleaseStringSet* set, const char* p, std::uint64_t n);  // set<string>::find
void sub_14008c280(void* root);                                     // set<string>::_M_erase
ReleasePackageState* sub_140943fb0(ReleasePackageState* ret, ReleasePackage* pkg);
ReleasePackageState* sub_14062eda0(ReleasePackageState* dst, const ReleasePackageState* src);  // copy ctor
void sub_14062e910(ReleasePackageState* s);                         // destructor
void sub_140958670(ReleasePackageState* s);
[[noreturn]] void sub_140b71110();  // __throw_logic_error("basic_string: construction from null is not valid")
std::uint64_t sub_140a3ad40(const RawString* s, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_140ad2440(RawString* dst, const RawString* src);           // string::_M_assign
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(RawString* s);                                   // string::_M_dispose
void* sub_140aec260(void* node);                                    // _Rb_tree_increment
void sub_140af1ff0(void* p, std::uint64_t n);                       // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t n);                               // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                            // __cxa_allocate_exception
void sub_140af2410(void* e);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);     // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                   // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                     // std::runtime_error::~runtime_error
int memcmp(const void* a, const void* b, std::uint64_t n);
void* memcpy(void* d, const void* s, std::uint64_t n);
void* memset(void* d, int c, std::uint64_t n);
// bcrypt.dll import thunks (called directly, as the original does)
long BCryptOpenAlgorithmProvider(void** alg, const wchar_t* id, const wchar_t* impl, unsigned long flags);
long BCryptGetProperty(void* obj, const wchar_t* prop, void* out, unsigned long cb, unsigned long* res,
                       unsigned long flags);
long BCryptCreateHash(void* alg, void** hash, void* obj, unsigned long cb_obj, void* secret,
                      unsigned long cb_secret, unsigned long flags);
long BCryptHashData(void* hash, const void* in, unsigned long cb, unsigned long flags);
long BCryptFinishHash(void* hash, void* out, unsigned long cb, unsigned long flags);
long BCryptDestroyHash(void* hash);
long BCryptCloseAlgorithmProvider(void* alg, unsigned long flags);
}

namespace gt::lua_bridge {
namespace {

[[noreturn]] void ReleaseFail(std::uint64_t len, std::uint64_t literal_va_off) {
    ReleaseErrorView v;
    v.len = len;
    v.ptr = GB_GP(const char, 0x140000000ull + literal_va_off);
    sub_140b97760(&v);
}

// Inline libstdc++ disposal of a local std::string.
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Local std::string: normal path disposes inline, unwind path via _M_dispose.
struct LocalString {
    RawString s;
    bool done = false;
    ~LocalString() {
        if (!done) sub_140acf650(&s);
    }
    void Finish() {
        DisposeInline(&s);
        done = true;
    }
};

// Inline std::string(ptr, ptr + n) construction into an empty local string.
inline void ConstructCopy(RawString* s, const char* src, std::uint64_t n) {
    std::uint64_t cap = n;
    char* dst;
    if (n > 0xf) {
        dst = sub_140ad2550(s, &cap, 0);
        s->p = dst;
        s->cap = cap;
    } else if (n == 1) {
        s->buf[0] = src[0];
        s->buf[1] = 0;
        s->n = 1;
        return;
    } else if (n == 0) {
        s->buf[0] = 0;
        s->n = 0;
        return;
    } else {
        dst = s->buf;
    }
    memcpy(dst, src, n);
    s->p[cap] = 0;
    s->n = cap;
}

struct SetGuard {
    ReleaseStringSet* set;
    ~SetGuard() { sub_14008c280(set->header.parent); }
};

struct StateGuard {
    ReleasePackageState* st;
    ~StateGuard() { sub_14062e910(st); }
};

}  // namespace

// 0x140945d70
void ValidateReleasePackage(ReleasePackage* pkg, std::uint64_t max_deps, std::uint64_t max_files,
                            std::uint64_t max_total_bytes, std::uint64_t path_limit) {
    ReleaseFileEntry* const files_end = pkg->files_end;
    ReleaseFileEntry* const files_begin = pkg->files_begin;
    if (files_end == files_begin ||
        max_files < static_cast<std::uint64_t>(
                        (static_cast<std::int64_t>(reinterpret_cast<char*>(files_end) -
                                                   reinterpret_cast<char*>(files_begin)) >> 4)) *
                        0x8e38e38e38e38e39ull ||
        static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<char*>(pkg->deps_end) -
                                                             reinterpret_cast<char*>(pkg->deps_begin)) >> 6) >=
            max_deps) {
        ReleaseFail(0x27, 0xcd7080);  // "package descriptor count exceeds bounds"
    }

    LocalString prev;
    prev.s.p = prev.s.buf;
    prev.s.buf[0] = 0;
    prev.s.n = 0;

    {
    ReleaseStringSet set;
    set.header.color = 0;
    set.header.parent = nullptr;
    set.header.left = &set.header;
    set.header.right = &set.header;
    set.header.node_count = 0;
    SetGuard set_guard{&set};

    std::uint64_t total = 0;
    std::uint64_t entries = 0;
    ReleaseFileEntry* e = files_begin;
    do {
        sub_140943350(e, path_limit);

        std::uint64_t pn = prev.s.n;
        if (pn != 0) {
            std::uint64_t en = e->path.n;
            std::uint64_t m = pn <= en ? pn : en;
            int r = 0;
            if (m != 0) r = memcmp(e->path.p, prev.s.p, m);
            bool ok;
            if (r != 0) {
                ok = r > 0;
            } else {
                std::int64_t d = static_cast<std::int64_t>(en - pn);
                if (d > 0x7fffffffll) {
                    ok = true;
                } else if (d < -0x80000000ll) {
                    ok = false;
                } else {
                    ok = static_cast<std::int32_t>(d) > 0;
                }
            }
            if (!ok) ReleaseFail(0x23, 0xcd70a8);  // "file paths are not strictly ordered"
        }
        sub_140ad2440(&prev.s, &e->path);

        const char* src = e->path.p;
        std::uint64_t n = e->path.n;
        bool inserted;
        {
            LocalString lower;
            lower.s.p = lower.s.buf;
            if (src == nullptr && n != 0) sub_140b71110();
            ConstructCopy(&lower.s, src, n);
            for (char* c = lower.s.p, *end = lower.s.p + lower.s.n; c != end; ++c) {
                std::uint8_t ch = static_cast<std::uint8_t>(*c);
                if (static_cast<std::uint8_t>(ch - 0x41) <= 0x19) *c = static_cast<char>(ch + 0x20);
            }
            ReleaseSetInsertResult res;
            sub_14015e090(&res, &set, &lower.s);
            inserted = res.inserted;
            lower.Finish();
        }
        if (!inserted) ReleaseFail(0x19, 0xcd70cc);  // "case-colliding file paths"

        entries += (e->kind == 1) ? 1 : 0;
        std::uint64_t size = e->size_68;
        if (max_total_bytes - total < size) ReleaseFail(0x24, 0xcd70e8);  // "package exceeds aggregate byte limit"
        ++e;
        total += size;
    } while (files_end != e);

    for (void* node = set.header.left; node != &set.header; node = sub_140aec260(node)) {
        const RawString* name = reinterpret_cast<const RawString*>(static_cast<char*>(node) + 0x20);
        std::uint64_t start = 0;
        for (;;) {
            std::uint64_t pos = sub_140a3ad40(name, '/', start);
            if (pos == ~0ull) break;
            std::uint64_t len = name->n;
            std::uint64_t pn = len > pos ? pos : len;
            void* found;
            {
                LocalString prefix;
                prefix.s.p = prefix.s.buf;
                ConstructCopy(&prefix.s, name->p, pn);
                found = sub_140478300(&set, prefix.s.p, prefix.s.n);
                prefix.Finish();
            }
            if (found != &set.header) ReleaseFail(0x1d, 0xcd710d);  // "file path is also a directory"
            start = pos + 1;
        }
    }

    if (entries != 1) ReleaseFail(0x23, 0xcd7130);  // "package must have exactly one entry"

    ReleaseDependency* d = pkg->deps_begin;
    std::int64_t dbytes = reinterpret_cast<char*>(pkg->deps_end) - reinterpret_cast<char*>(d);
    std::uint64_t dcount = static_cast<std::uint64_t>(dbytes >> 6);
    if (dbytes > 0x40) {
        std::uint64_t i = entries;
        do {
            std::uint64_t ln = d[0].name.n;
            std::uint64_t rn = d[1].name.n;
            std::uint64_t m = ln <= rn ? ln : rn;
            int r = 0;
            if (m != 0) r = memcmp(d[0].name.p, d[1].name.p, m);
            bool bad;
            if (r != 0) {
                bad = r >= 0;
            } else {
                std::int64_t diff = static_cast<std::int64_t>(ln - rn);
                if (diff > 0x7fffffffll) {
                    bad = true;
                } else if (diff < -0x80000000ll) {
                    bad = false;
                } else {
                    bad = static_cast<std::int32_t>(diff) >= 0;
                }
            }
            if (bad) ReleaseFail(0x25, 0xcd7158);  // "dependencies are not strictly ordered"
            ++i;
            ++d;
        } while (i < dcount);
    }

    ReleasePackageState state;
    sub_140943fb0(&state, pkg);
    StateGuard state_guard{&state};
    ReleasePackageState copy;
    sub_14062eda0(&copy, &state);
    StateGuard copy_guard{&copy};

    RawString* nb = copy.names_begin;
    RawString* ne = copy.names_end;
    if (nb != ne) {
        for (RawString* s = nb; s != ne; ++s) DisposeInline(s);
        copy.names_end = nb;
    }
    sub_140958670(&copy);
    }  // copy_guard, state_guard, set_guard run here (same calls as the original normal path)
    prev.Finish();
}

namespace {

inline const std::uint8_t* FirstNonzero(const std::uint8_t* p, const std::uint8_t* end) {
    while (p != end && *p == 0) ++p;
    return p;
}

[[noreturn]] void OfferFail() {
    ReleaseFail(0x3c, 0xcd7180);  // "offer needs nonzero nonce, session token and content digests"
}

}  // namespace

// 0x1409464a0: every field must contain a nonzero byte. Returns (rax) the
// address of the first nonzero byte of the last digest.
const std::uint8_t* CheckOfferNonzero(const std::uint8_t* offer) {
    if (FirstNonzero(offer, offer + 0x20) == offer + 0x20) OfferFail();
    if (FirstNonzero(offer + 0x20, offer + 0x30) == offer + 0x30) OfferFail();
    if (FirstNonzero(offer + 0x30, offer + 0x50) == offer + 0x50) OfferFail();
    const std::uint8_t* r = FirstNonzero(offer + 0x54, offer + 0x74);
    if (r == offer + 0x74) OfferFail();
    return r;
}

namespace {

struct AlgHandle {
    void* h;
    ~AlgHandle() {
        if (h != nullptr) BCryptCloseAlgorithmProvider(h, 0);
    }
};

// std::vector<unsigned char>(n) buffer for the hash object.
struct HashObjectBuffer {
    std::uint8_t* p;
    std::uint64_t n;
    ~HashObjectBuffer() { sub_140af1ff0(p, n); }
};

struct HashHandle {
    void* h;
    ~HashHandle() {
        if (h != nullptr) BCryptDestroyHash(h);
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowHashFailed() {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, GB_GP(const char, 0x140cd71d0));  // "Lua release: SHA-256 hashing failed"
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

}  // namespace

// 0x140946660: SHA-256 (BCrypt) of span into out[32]; returns out.
ReleaseSha256* Sha256(ReleaseSha256* out, const ReleaseByteSpan* span) {
    std::uint64_t remaining = span->size;
    const std::uint8_t* data = span->data;
    std::uint64_t total = remaining;
    for (int i = 0; i < 32; ++i) out->bytes[i] = 0;

    AlgHandle alg{nullptr};
    if (BCryptOpenAlgorithmProvider(&alg.h, GB_GP(const wchar_t, 0x140cd71be) /* L"SHA256" */, nullptr, 0) < 0)
        ThrowHashFailed();

    unsigned long obj_len = 0;
    unsigned long got = 0;
    if (BCryptGetProperty(alg.h, GB_GP(const wchar_t, 0x140cd71f4) /* L"ObjectLength" */, &obj_len, 4, &got, 0) <
            0 ||
        got != 4 || obj_len == 0)
        ThrowHashFailed();

    std::uint64_t n = obj_len;
    std::uint8_t* buf = static_cast<std::uint8_t*>(sub_140af2030(n));
    buf[0] = 0;
    if (n - 1 != 0) memset(buf + 1, 0, n - 1);
    HashObjectBuffer obj{buf, n};

    HashHandle hash{nullptr};
    if (BCryptCreateHash(alg.h, &hash.h, buf, obj_len, nullptr, 0, 0) < 0) ThrowHashFailed();

    if (total != 0) {
        do {
            std::uint64_t chunk = remaining <= 0xffffffffull ? remaining : 0xffffffffull;
            if (BCryptHashData(hash.h, data, static_cast<unsigned long>(chunk), 0) < 0) ThrowHashFailed();
            data += chunk;
            remaining -= chunk;
        } while (remaining != 0);
    }
    if (BCryptFinishHash(hash.h, out, 0x20, 0) < 0) ThrowHashFailed();
    return out;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140945d70, gt::lua_bridge::ValidateReleasePackage)
GB_HOOK(0x1409464a0, gt::lua_bridge::CheckOfferNonzero)
GB_HOOK(0x140946660, gt::lua_bridge::Sha256)
