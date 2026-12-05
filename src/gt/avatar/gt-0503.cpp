// Batch gt-0503 (index 502): gt-app functions at 0x14086abc0..0x140873060
// (avatar / players / pets, world / tiles / rendering).  Translated from
// rebuild-asm/text/chunks/14086abc0.asm and the ida-full Hex-Rays output.
//
// Most functions here are lambda bodies: the first argument is the closure
// object holding pointers to captured state.  Callbacks stored in captures
// are std::function objects (libstdc++ layout: 16 bytes _Any_data,
// +0x10 _M_manager, +0x18 _M_invoker).  Pet/render state objects are byte
// buffers whose live storage is either the object itself or an override
// pointer at +0x1200 (render state) / +0x160 (0x170-byte pet record); every
// access re-reads that pointer exactly like the original.
//
// The three large bodies (0x14086abc0, 0x14086f700, 0x140873060) are listed as
// skipped in work/manifest/batch_502.json.
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                    // __cxa_allocate_exception
void sub_140af2410(void* exc);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);        // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                          // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                            // exception ctor (const char*)
void sub_140ac61e0(void* exc);                                              // its dtor
void sub_140aa9330(void* exc, const char* what);                            // exception ctor (const char*)
void sub_140aa9490(void* exc);                                              // its dtor

void sub_1407a9030(void* rec);                                              // pet record init (after copy)
std::uint32_t sub_1407a7e70(void* rec, std::uint32_t off);                  // read 32-bit field
std::uint64_t sub_1407a7ee0(void* rec, std::uint32_t off, std::uint32_t v); // write 32-bit field
void sub_1407ab180(void* owner, std::uint32_t id);                          // release id at owner
void sub_140b953c0(void* rec);                                              // pet record destructor
void sub_140b72b20(void* rec);                                              // owning-pointer destroy (pad)
void* sub_14078eee0(void* map, void* hint, std::uint32_t key, void** holder); // map emplace_hint(key, unique_ptr&&)
void sub_140001e00(void* fns3);                                             // ~{3 x std::function}
std::uint64_t sub_140871b40(void* self, std::uint32_t key);                 // PetRecord_GetOrCreate

std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t hi);    // uniform int
float sub_14075f560(void* rng, float lo, float hi);                        // uniform float
std::uint32_t sub_1407ca770(void* obj, std::uint32_t off);                  // read 32-bit field
std::uint64_t sub_1407c7fe0(void* obj, std::uint64_t off);                  // read 32-bit field (bits in eax)
std::uint64_t sub_1407c7e80(void* obj, std::uint64_t off, std::uint64_t v); // write 32-bit field
void sub_14077abe0(void* owner, std::int32_t id, float a, float b, float c, float d,
                   std::int32_t e, std::int32_t f, void* fns3, void* extra);
}

namespace gt::avatar {

namespace {

template <typename T>
inline T& F(const void* base, std::size_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline float BitsToF(std::uint32_t b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}

inline std::uint32_t FToBits(float f) {
    std::uint32_t b;
    std::memcpy(&b, &f, 4);
    return b;
}

// Storage of a render-state object: override pointer at +0x1200 or the object.
inline std::uint8_t* Store1200(std::uint8_t* o) {
    std::uint8_t* p = F<std::uint8_t*>(o, 0x1200);
    return p ? p : o;
}

// Storage of a 0x170-byte pet record: override pointer at +0x160 or the record.
inline std::uint8_t* Store160(std::uint8_t* r) {
    std::uint8_t* p = F<std::uint8_t*>(r, 0x160);
    return p ? p : r;
}

// libstdc++ std::map<uint32_t, T> node: left +0x10, right +0x18, key +0x20, value +0x28.
// lower_bound starting at header; returns header when nothing >= key.
inline std::uint8_t* LowerBound(std::uint8_t* root, std::uint8_t* header, std::uint32_t key) {
    std::uint8_t* y = header;
    std::uint8_t* x = root;
    while (x) {
        if (F<std::uint32_t>(x, 0x20) < key) {
            x = F<std::uint8_t*>(x, 0x18);
        } else {
            y = x;
            x = F<std::uint8_t*>(x, 0x10);
        }
    }
    return y;
}

using Manager = std::uint64_t (*)(void* dst, void* src, std::int32_t op);

[[noreturn]] void ThrowAC6080(const char* what) {
    void* e = sub_140af2120(16);
    try {
        sub_140ac6080(e, what);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Inline destruction of a 0x170-byte pet record that never got inserted (noexcept in the original).
void DestroyRecord(std::uint8_t* rec) noexcept {
    if (F<void*>(rec, 0x168) != nullptr) {
        std::uint32_t id = sub_1407a7e70(rec, 0xa4);
        if (id != 0) {
            sub_1407ab180(F<void*>(rec, 0x168), id);
            sub_1407a7ee0(rec, 0xa4, 0);
        }
    }
    sub_140af1ff0(rec, 0x170);
}

// Copy a dword from src storage, then store it byte by byte into dst storage
// (re-reading dst's +0x160 override before each byte store).
inline void CopyDwordBytewise(std::uint8_t* tmp, std::uint8_t* dst, std::uint32_t off) {
    std::uint32_t v;
    std::memcpy(&v, Store160(tmp) + off, 4);
    Store160(dst)[off] = static_cast<std::uint8_t>(v);
    Store160(dst)[off + 1] = static_cast<std::uint8_t>(v >> 8);
    Store160(dst)[off + 2] = static_cast<std::uint8_t>(v >> 16);
    Store160(dst)[off + 3] = static_cast<std::uint8_t>(v >> 24);
}

}  // namespace

// 0x140871b40: get-or-create the pet record for `key` in the map at *self.
// New records are copied from the template at self+0x78 and, when self+0x330
// is set, bound to that owner (+0x168).
std::uint64_t PetRecord_GetOrCreate(std::uint8_t* self, std::uint32_t key) {
    std::uint8_t* map = F<std::uint8_t*>(self, 0);
    std::uint8_t* header = map + 8;
    std::uint8_t* root = F<std::uint8_t*>(map, 0x10);
    std::uint8_t* it = header;
    if (root) {
        it = LowerBound(root, header, key);
        if (header != it && !(key < F<std::uint32_t>(it, 0x20))) return F<std::uint64_t>(it, 0x28);
    }
    void* owner = F<void*>(self, 0x330);
    std::uint8_t* rec = static_cast<std::uint8_t*>(sub_140af2030(0x170));
    try {
        std::memcpy(rec, self + 0x78, 0x15c);
        F<std::uint64_t>(rec, 0x160) = 0;
        F<std::uint64_t>(rec, 0x168) = 0;
        sub_1407a9030(rec);
    } catch (...) {
        sub_140af1ff0(rec, 0x170);
        throw;
    }
    if (owner) F<void*>(rec, 0x168) = owner;

    it = header;
    root = F<std::uint8_t*>(map, 0x10);
    if (root) {
        it = LowerBound(root, header, key);
        if (header != it && !(key < F<std::uint32_t>(it, 0x20))) {
            DestroyRecord(rec);
            return F<std::uint64_t>(it, 0x28);
        }
    }
    void* holder = rec;
    try {
        it = static_cast<std::uint8_t*>(sub_14078eee0(map, it, key, &holder));
    } catch (...) {
        if (holder) sub_140b72b20(holder);
        throw;
    }
    if (holder) DestroyRecord(static_cast<std::uint8_t*>(holder));
    return F<std::uint64_t>(it, 0x28);
}

// 0x140871db0: if `key` is not yet in the map at **cap[0], create the record
// (via 0x140871b40 on *cap[1]) and fill it from the source record produced by
// the std::function at cap[0]+0x338 (or the default at cap[0]+0x1d4).
std::uint64_t PetRecord_EnsureFromSource(void** cap, std::uint32_t key) {
    std::uint8_t* ctx = static_cast<std::uint8_t*>(cap[0]);
    std::uint8_t* map = F<std::uint8_t*>(ctx, 0);
    std::uint8_t* root = F<std::uint8_t*>(map, 0x10);
    if (root) {
        std::uint8_t* header = map + 8;
        std::uint8_t* it = LowerBound(root, header, key);
        if (header != it && !(key < F<std::uint32_t>(it, 0x20))) return 0;
    }
    std::uint8_t* rec = reinterpret_cast<std::uint8_t*>(
        sub_140871b40(*static_cast<void**>(cap[1]), key));
    ctx = static_cast<std::uint8_t*>(cap[0]);

    alignas(16) std::uint8_t src[0x160];   // sret buffer of the source callback
    alignas(16) std::uint8_t tmp[0x170];   // local pet record copy
    if (F<void*>(ctx, 0x348) != nullptr) {
        F<std::uint32_t>(tmp, 0) = key;     // the key argument lives in the tmp slot
        F<void (*)(void*, void*, void*)>(ctx, 0x350)(src, ctx + 0x338, tmp);
    } else {
        std::memcpy(src, ctx + 0x1d4, 0x15c);
    }
    std::memcpy(tmp, src, 0x15c);
    F<std::uint64_t>(tmp, 0x160) = 0;
    F<std::uint64_t>(tmp, 0x168) = 0;
    sub_1407a9030(tmp);
    try {
        Store160(rec)[0] = Store160(tmp)[0];
        Store160(rec)[1] = Store160(tmp)[1];
        for (std::uint32_t o = 4; o != 0x3c; o += 4) CopyDwordBytewise(tmp, rec, o);
        Store160(rec)[0x3c] = Store160(tmp)[0x3c];
        for (std::uint32_t o = 0x40; o != 0xd4; o += 4) CopyDwordBytewise(tmp, rec, o);
        Store160(rec)[0xd4] = Store160(tmp)[0xd4];
        for (std::uint32_t o = 0xd8; o != 0xf0; o += 4) {
            std::uint32_t v;
            std::memcpy(&v, Store160(tmp) + o, 4);
            sub_1407a7ee0(rec, o, v);
        }
        Store160(rec)[0xf0] = Store160(tmp)[0xf0];
        sub_1407a7ee0(rec, 0xf4, sub_1407a7e70(tmp, 0xf4));
        sub_1407a7ee0(rec, 0xf8, sub_1407a7e70(tmp, 0xf8));
        sub_1407a7ee0(rec, 0xfc, sub_1407a7e70(tmp, 0xfc));
        sub_1407a7ee0(rec, 0x100, sub_1407a7e70(tmp, 0x100));
        Store160(rec)[0x104] = Store160(tmp)[0x104];
        for (std::uint32_t o = 0x108; o != 0x158; o += 4) CopyDwordBytewise(tmp, rec, o);
        Store160(rec)[0x158] = Store160(tmp)[0x158];
        std::uint8_t b = Store160(tmp)[0x159];
        std::uint8_t* d = Store160(rec);
        d[0x159] = b;
        if (F<void*>(tmp, 0x168) == nullptr) return reinterpret_cast<std::uint64_t>(d);
        std::uint32_t id = sub_1407a7e70(tmp, 0xa4);
        if (id == 0) return 0;
        sub_1407ab180(F<void*>(tmp, 0x168), id);
        return sub_1407a7ee0(tmp, 0xa4, 0);
    } catch (...) {
        sub_140b953c0(tmp);
        throw;
    }
}

// 0x140872260: random placement of a pet particle around rect r (x0,y0,x1,y1)
// on side `side` (-1 = anywhere inside).
void PetParticle_RandomPlace(float* out, const float* r, std::int32_t side, void* rng) {
    std::int32_t rnd_side = sub_14075f4c0(rng, 0, 4);
    float x0 = r[0];
    float x1 = r[2];
    out[4] = sub_14075f560(rng, 0.0f, 360.0f);
    std::int32_t pick = sub_14075f4c0(rng, 0, 2);
    float y;
    if (side == -1) {
        out[0] = sub_14075f560(rng, r[0], r[2]);
        y = sub_14075f560(rng, r[1], r[3]);
    } else {
        if (pick != 0) side = rnd_side;
        float m = (x1 - x0) * 0.03125f;
        if (side == 2) {
            out[0] = r[0] - m;
            y = sub_14075f560(rng, r[1], r[3]);
        } else if (side == 1) {
            out[0] = sub_14075f560(rng, r[0], r[2]);
            y = m + r[3];
        } else if (side != 0) {
            out[0] = r[2] + m;
            y = sub_14075f560(rng, r[1], r[3]);
        } else {
            out[0] = sub_14075f560(rng, r[0], r[2]);
            y = r[1] - m;
        }
    }
    out[1] = y;
    out[2] = sub_14075f560(rng, -30.0f, 30.0f);
    out[3] = sub_14075f560(rng, 30.0f, 50.0f);
}

// 0x140872410: random placement of a pet particle anywhere inside rect r.
void PetParticle_RandomPlaceInside(float* out, const float* r, void* rng) {
    sub_14075f4c0(rng, 0, 4);
    out[4] = sub_14075f560(rng, 0.0f, 360.0f);
    sub_14075f4c0(rng, 0, 2);
    out[0] = sub_14075f560(rng, r[0], r[2]);
    out[1] = sub_14075f560(rng, r[1], r[3]);
    out[2] = sub_14075f560(rng, -30.0f, 30.0f);
    out[3] = sub_14075f560(rng, 30.0f, 50.0f);
}

// 0x1408724d0: fire a pet beam (effect 0x6d) from the pet position to (x, *cap[1]).
// cap[0] = pet object, cap[1] = float* y, cap[2] = callback block.
std::uint64_t PetBeam_Fire(void** cap, std::int32_t arg, float x) {
    std::uint32_t px = sub_1407ca770(cap[0], 0xe90);
    std::uint32_t py = sub_1407ca770(cap[0], 0xe94);
    float y = *static_cast<float*>(cap[1]);
    std::uint8_t* cb = static_cast<std::uint8_t*>(cap[2]);
    std::int32_t a = arg;
    if (F<void*>(cb, 0x10) != nullptr) F<void (*)(void*, std::int32_t*)>(cb, 0x18)(cb, &a);
    float dx0 = BitsToF(px) - x;
    float dy0 = BitsToF(py) - y;
    float ang = ::atan2f(dy0, dx0) * 180.0f / 3.1415927f;
    float dx = x - BitsToF(sub_1407ca770(cap[0], 0xe90));
    float yy = *static_cast<float*>(cap[1]);
    float dy = yy - BitsToF(sub_1407ca770(cap[0], 0xe94));
    cb = static_cast<std::uint8_t*>(cap[2]);
    if (F<void*>(cb, 0x30) != nullptr) {
        a = arg;
        F<void (*)(void*, std::int32_t*)>(cb, 0x38)(cb + 0x20, &a);
        cb = static_cast<std::uint8_t*>(cap[2]);
    }
    float dist = __builtin_sqrtf(dx * dx + dy * dy);
    if (F<void*>(cb, 0x50) == nullptr) sub_140b99cb0();
    std::uint32_t id = static_cast<std::uint32_t>(F<std::int32_t (*)(void*)>(cb, 0x58)(cb + 0x40) + 0x7c);
    std::uint8_t* c = static_cast<std::uint8_t*>(cap[2]);

    using Notify = std::uint64_t (*)(void*, std::uint32_t*, std::int32_t*, float*, float*, float*, float*,
                                     std::int32_t*, std::int32_t*);
    std::uint32_t idv;
    std::int32_t kind, z0, z1;
    float xv, yv, angv, distv;
    if (F<void*>(c, 0x70) != nullptr) {
        float y2 = *static_cast<float*>(cap[1]);
        idv = id; kind = 0x6d; z0 = 0; z1 = 0;
        xv = x; yv = y2; angv = ang; distv = dist;
        return F<Notify>(c, 0x78)(c + 0x60, &idv, &kind, &xv, &yv, &angv, &distv, &z0, &z1);
    }
    std::uint8_t* header = c + 0x88;
    std::uint8_t* root = F<std::uint8_t*>(c, 0x90);
    // "Original beam pool binding unavailable"
    if (root == nullptr) ThrowAC6080(GB_GP(const char, 0x140cc6940));
    std::uint8_t* it = LowerBound(root, header, id);
    if (header == it || id < F<std::uint32_t>(it, 0x20)) ThrowAC6080(GB_GP(const char, 0x140cc6940));
    void* pool = F<void*>(it, 0x28);
    if (pool == nullptr) ThrowAC6080(GB_GP(const char, 0x140cc6940));
    if (F<void*>(c, 0xc0) != nullptr) {
        float y2 = *static_cast<float*>(cap[1]);
        idv = id; kind = 0x6d; z0 = 0; z1 = 0;
        xv = x; yv = y2; angv = ang; distv = dist;
        F<Notify>(c, 0xc8)(c + 0xb0, &idv, &kind, &xv, &yv, &angv, &distv, &z0, &z1);
    }
    alignas(16) std::uint8_t fns[0x60] = {};   // 3 empty std::function
    float y3 = *static_cast<float*>(cap[1]);
    try {
        sub_14077abe0(pool, 0x6d, x, y3, ang, dist, 0, 0, fns, nullptr);
    } catch (...) {
        sub_140001e00(fns);
        throw;
    }
    if (Manager m = F<Manager>(fns, 0x50)) m(fns + 0x40, fns + 0x40, 3);
    if (Manager m = F<Manager>(fns, 0x30)) m(fns + 0x20, fns + 0x20, 3);
    Manager m0 = F<Manager>(fns, 0x10);
    if (m0 == nullptr) return 0;
    return m0(fns, fns, 3);
}

// 0x140872980: write a 32-bit value into the pet history area (+0xef0) of the
// containing renderer state; small offsets go to the generic writer.
std::uint64_t PetHistory_Write(void** cap, std::uint64_t off_reg, std::uint64_t val_reg) {
    std::uint32_t off = static_cast<std::uint32_t>(off_reg);
    if (off <= 0x228) return sub_1407c7e80(cap[0], off_reg, val_reg);
    std::uint8_t* o = static_cast<std::uint8_t*>(cap[0]);
    std::uint8_t* hist = F<std::uint8_t*>(o, 0x238);
    if (hist == nullptr) hist = o + 8;
    std::uint8_t* base = Store1200(static_cast<std::uint8_t*>(cap[1]));
    if (hist != base + 0xef0 || static_cast<std::uint32_t>(off - 0x30d) <= 0xffffee02u) {
        void* e = sub_140af2120(16);
        try {
            sub_140aa9330(e, GB_GP(const char, 0x140cc6968));  // "Pet history outside containing renderer"
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
    }
    std::uint32_t v = static_cast<std::uint32_t>(val_reg);
    base[static_cast<std::uint32_t>(off + 0xef0)] = static_cast<std::uint8_t>(v);
    Store1200(static_cast<std::uint8_t*>(cap[1]))[static_cast<std::uint32_t>(off + 0xef1)] =
        static_cast<std::uint8_t>(v >> 8);
    Store1200(static_cast<std::uint8_t*>(cap[1]))[static_cast<std::uint32_t>(off + 0xef2)] =
        static_cast<std::uint8_t>(v >> 16);
    std::uint8_t* last = Store1200(static_cast<std::uint8_t*>(cap[1]));
    last[static_cast<std::uint32_t>(off + 0xef3)] = static_cast<std::uint8_t>(v >> 24);
    return reinterpret_cast<std::uint64_t>(last);
}

// 0x140872ab0: move the pet (+0xc/+0x10) towards its target (+0x9c/+0xa0) by
// 350 * dt per axis; snap and clear velocity (+0x14/+0x18) when too far.
std::uint64_t PetFollow_Step(void** cap, float snap_dist) {
    float step = 350.0f * *static_cast<float*>(cap[0]);
    float cx = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0xc)));
    float tx = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0x9c)));
    float nx;
    if (cx > tx) {
        float t = cx - step;
        nx = (tx > t) ? tx : t;   // maxss
    } else {
        float t = cx + step;
        nx = (tx < t) ? tx : t;   // minss
    }
    sub_1407c7e80(*static_cast<void**>(cap[2]), 0xc, FToBits(nx));
    float cy = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0x10)));
    float ty = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0xa0)));
    float ny;
    if (cy > ty) {
        float t = cy - step;
        ny = (ty > t) ? ty : t;
    } else {
        float t = step + cy;
        ny = (ty < t) ? ty : t;
    }
    sub_1407c7e80(*static_cast<void**>(cap[2]), 0x10, FToBits(ny));
    sub_1407c7e80(cap[3], 0x14, 0);
    sub_1407c7e80(cap[3], 0x18, 0);
    float ax = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0xc)));
    float bx = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0x9c)));
    float dx = ax - bx;
    float ay = BitsToF(static_cast<std::uint32_t>(sub_1407c7fe0(*static_cast<void**>(cap[1]), 0x10)));
    std::uint64_t r = sub_1407c7fe0(*static_cast<void**>(cap[1]), 0xa0);
    float dy = ay - BitsToF(static_cast<std::uint32_t>(r));
    float d = __builtin_sqrtf(dx * dx + dy * dy);
    if (d > snap_dist) {
        void* p = cap[3];
        sub_1407c7e80(p, 0xc, static_cast<std::uint32_t>(sub_1407c7fe0(p, 0x9c)));
        p = cap[3];
        sub_1407c7e80(p, 0x10, static_cast<std::uint32_t>(sub_1407c7fe0(p, 0xa0)));
        sub_1407c7e80(cap[3], 0x14, 0);
        return sub_1407c7e80(cap[3], 0x18, 0);
    }
    return r;
}

// 0x140872cf0: invoke the pet WorldRenderer std::function at +0xa0 (tail call,
// remaining argument registers forwarded unchanged).
std::uint64_t PetWorldRenderer_Get(std::uint8_t* self, std::uint64_t a, std::uint64_t b, std::uint64_t c) {
    // "Pet WorldRenderer unavailable"
    if (F<void*>(self, 0xb0) == nullptr) ThrowAC6080(GB_GP(const char, 0x140cc6990));
    return F<std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t)>(self, 0xb8)(self + 0xa0, a, b, c);
}

// 0x140872d60: 16-bit field at +6 of the render state of *cap[0].
std::uint32_t RenderState_GetU16At6(void** cap) {
    std::uint8_t* s = Store1200(static_cast<std::uint8_t*>(cap[0]));
    return static_cast<std::uint32_t>(s[6]) | (static_cast<std::uint32_t>(s[7]) << 8);
}

namespace {

// Turn angle `cur` towards `target` by at most `lim_in` (shortest way, wrap at 360).
inline float TurnAngle(float cur, float target, float lim_in) {
    float diff = __builtin_fabsf(target - cur);
    float lim = (diff < lim_in) ? diff : lim_in;  // minss
    if (180.0f > diff) {
        if (target > cur) cur = cur + lim;
        else cur = cur - lim;
    } else if (cur > target) {
        cur = cur + lim;
        while (cur >= 360.0f) cur = cur - 360.0f;
    } else {
        cur = cur - lim;
        if (0.0f > cur) cur = cur + 360.0f;
    }
    return cur;
}

}  // namespace

// 0x140872da0: rotate the angle stored at byte offset `off` of the render state
// of cap[0] towards `target` by at most `max_step`.
std::uint32_t RenderState_TurnAngle(void** cap, std::uint32_t off, float target, float max_step) {
    std::uint8_t* o = static_cast<std::uint8_t*>(cap[0]);
    std::uint32_t i1 = off + 1, i2 = off + 2, i3 = off + 3;
    std::uint8_t* ov = F<std::uint8_t*>(o, 0x1200);
    std::uint8_t* s = ov ? ov : o;
    std::uint32_t bits = (static_cast<std::uint32_t>(s[i1]) << 8) | (static_cast<std::uint32_t>(s[i2]) << 16) |
                         static_cast<std::uint32_t>(s[off]) | (static_cast<std::uint32_t>(s[i3]) << 24);
    std::uint32_t nb = FToBits(TurnAngle(BitsToF(bits), target, max_step));
    s[off] = static_cast<std::uint8_t>(nb);
    Store1200(o)[i1] = static_cast<std::uint8_t>(nb >> 8);
    Store1200(o)[i2] = static_cast<std::uint8_t>(nb >> 16);
    Store1200(o)[i3] = static_cast<std::uint8_t>(nb >> 24);
    return nb >> 24;
}

// 0x140872ee0: like 0x140872da0, reading from **cap[0] with the step scaled
// by the float at +0xea8 of that state and writing into **cap[1].
std::uint32_t RenderState_TurnAngleScaled(void** cap, std::uint32_t off, float target, float dt) {
    std::uint32_t i1 = off + 1, i2 = off + 2, i3 = off + 3;
    std::uint8_t* s = Store1200(*static_cast<std::uint8_t**>(cap[0]));
    std::uint32_t bits = (static_cast<std::uint32_t>(s[i1]) << 8) | (static_cast<std::uint32_t>(s[i2]) << 16) |
                         static_cast<std::uint32_t>(s[off]) | (static_cast<std::uint32_t>(s[i3]) << 24);
    std::uint32_t sp = (static_cast<std::uint32_t>(s[0xea9]) << 8) | (static_cast<std::uint32_t>(s[0xeaa]) << 16) |
                       static_cast<std::uint32_t>(s[0xea8]) | (static_cast<std::uint32_t>(s[0xeab]) << 24);
    float lim = dt * BitsToF(sp);
    std::uint32_t nb = FToBits(TurnAngle(BitsToF(bits), target, lim));
    std::uint8_t* w = *static_cast<std::uint8_t**>(cap[1]);
    Store1200(w)[off] = static_cast<std::uint8_t>(nb);
    Store1200(w)[i1] = static_cast<std::uint8_t>(nb >> 8);
    Store1200(w)[i2] = static_cast<std::uint8_t>(nb >> 16);
    Store1200(w)[i3] = static_cast<std::uint8_t>(nb >> 24);
    return nb >> 24;
}

}  // namespace gt::avatar

GB_HOOK(0x140871b40, gt::avatar::PetRecord_GetOrCreate)
GB_HOOK(0x140871db0, gt::avatar::PetRecord_EnsureFromSource)
GB_HOOK(0x140872260, gt::avatar::PetParticle_RandomPlace)
GB_HOOK(0x140872410, gt::avatar::PetParticle_RandomPlaceInside)
GB_HOOK(0x1408724d0, gt::avatar::PetBeam_Fire)
GB_HOOK(0x140872980, gt::avatar::PetHistory_Write)
GB_HOOK(0x140872ab0, gt::avatar::PetFollow_Step)
GB_HOOK(0x140872cf0, gt::avatar::PetWorldRenderer_Get)
GB_HOOK(0x140872d60, gt::avatar::RenderState_GetU16At6)
GB_HOOK(0x140872da0, gt::avatar::RenderState_TurnAngle)
GB_HOOK(0x140872ee0, gt::avatar::RenderState_TurnAngleScaled)
