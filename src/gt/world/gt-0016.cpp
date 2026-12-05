// Batch gt-0016 (index 15): five gt-app functions at 0x140050020..0x1400504ab,
// translated from text/chunks/140044600.asm (lines 9639..9960) and the
// ida-full Hex-Rays output.  Layouts are touched through GB_FIELD with the
// observed offsets (owner struct not identified yet).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);
void sub_14006ca50(void* self);
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140006cb0(void* px);
void sub_140001a90(void* counted);  // sp_counted_base::release()
void sub_1400014a0(void* counted);  // sp_counted_base::destroy() default (delete this)
}

namespace gt::world {

// 0x140050020: walks the std::list whose header is at self+0xf0.  For every
// node whose u16 at +0x10 equals the int at other+0xcc24, the u32 at node+0x20
// must be present in the std::map/set whose header is at other+0xb4a0
// (lower_bound with unsigned compare); a missing key returns 0 at once.
// Returns 1 if at least one node matched (and all matches were found).
std::int32_t sub_140050020(void* self, void* other) {
    auto* head = reinterpret_cast<char*>(self) + 0xf0;
    char* node = GB_FIELD(char*, self, 0xf0);
    if (node == head) return 0;
    const std::int32_t wanted = GB_FIELD(std::int32_t, other, 0xcc24);
    char* const map_header = reinterpret_cast<char*>(other) + 0xb4a0;
    std::int32_t found = 0;
    for (;;) {
        if (static_cast<std::int32_t>(GB_FIELD(std::uint16_t, node, 0x10)) == wanted) {
            char* cur = GB_FIELD(char*, other, 0xb4a8);  // root
            if (cur == nullptr) return 0;
            const std::uint32_t key = GB_FIELD(std::uint32_t, node, 0x20);
            char* best = map_header;
            while (cur != nullptr) {
                char* left = GB_FIELD(char*, cur, 0x10);
                char* right = GB_FIELD(char*, cur, 0x18);
                if (GB_FIELD(std::uint32_t, cur, 0x20) < key) {
                    cur = right;
                } else {
                    best = cur;
                    cur = left;
                }
            }
            if (map_header == best) return 0;
            if (key < GB_FIELD(std::uint32_t, best, 0x20)) return 0;
            found = 1;
        }
        node = GB_FIELD(char*, node, 0);
        if (head == node) return found;
    }
}

// 0x1400500f0 / 0x140050210 (identical bodies): click handler.  Marks
// (*holder)+0x11448, notifies sub_1405d3270(0, x, y, 0), and when the object
// has no +0xc298 pointer and its state (+0xe08) is negative or > 6 except 9,
// tests the point scaled to a 1024x768 virtual screen against the rectangle
// [340,684] x [580,633] and calls sub_14006ca50.  Then clears the mark and
// tail-calls sub_1405d3270(1, x, y, 0) with the point re-read.
static std::uint64_t ClickHandlerBody(void** holder, const float* pt) {
    char* obj = static_cast<char*>(*holder);
    const float y = pt[1];
    const float x = pt[0];
    GB_FIELD(std::uint8_t, obj, 0x11448) = 1;
    sub_1405d3270(0, x, y, 0);
    if (GB_FIELD(std::uint64_t, obj, 0xc298) == 0) {
        const std::int32_t state = GB_FIELD(std::int32_t, obj, 0xe08);
        bool test = false;
        if (state != 0) {
            if (state > 6) {
                test = (state != 9);
            } else {
                test = !(state > 0);
            }
        }
        if (test) {
            // screen width/height ints, reached through the pointers at
            // 0x140d099a0 / 0x140d099b0 (-> 0x140dec2b8 / 0x140dec2bc)
            const float sx = (x * 1024.0f) / static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
            if (sx >= 340.0f && sx <= 684.0f) {
                const float sy = (y * 768.0f) / static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
                if (sy >= 580.0f && sy <= 633.0f) sub_14006ca50(obj);
            }
        }
    }
    const float y2 = pt[1];
    const float x2 = pt[0];
    GB_FIELD(std::uint8_t, *holder, 0x11448) = 0;
    return sub_1405d3270(1, x2, y2, 0);
}

std::uint64_t sub_1400500f0(void** holder, const float* pt, void*) {
    return ClickHandlerBody(holder, pt);
}

std::uint64_t sub_140050210(void** holder, const float* pt, void*) {
    return ClickHandlerBody(holder, pt);
}

// 0x140050330: static destructor of the global std::vector<std::string> at
// 0x140dec3e0 (begin) / 0x140dec3e8 (end) / 0x140dec3f0 (end of storage).
void sub_140050330() {
    char* const end = GB_G(char*, 0x140dec3e8);
    char* it = GB_G(char*, 0x140dec3e0);
    if (end != it) {
        do {
            char* data = GB_FIELD(char*, it, 0);
            if (data != it + 0x10) sub_140af1ff0(data, GB_FIELD(std::uint64_t, it, 0x10) + 1);
            it += 0x20;
        } while (end != it);
        it = GB_G(char*, 0x140dec3e0);
    }
    if (it != nullptr) {
        sub_140af1ff0(it, static_cast<std::uint64_t>(GB_G(char*, 0x140dec3f0) - it));
    }
}

namespace {
using CountedFn = void (*)(void*);
inline void CountedDestroy(char* counted) {
    void* vtbl = GB_FIELD(void*, counted, 0);
    auto destroy = GB_FIELD(CountedFn, vtbl, 0x18);
    if (destroy == &sub_1400014a0) {
        GB_FIELD(CountedFn, vtbl, 0x8)(counted);
    } else {
        destroy(counted);
    }
}

// Landing pad of the original: release the locked reference if
// sub_140006cb0 unwinds.
struct ReleaseOnUnwind {
    char* counted;
    ~ReleaseOnUnwind() {
        if (counted != nullptr) sub_140001a90(counted);
    }
};
}  // namespace

// 0x1400503b0: static destructor of a global boost::weak_ptr (px at
// 0x140dec430, pn at 0x140dec438).  Locks it (use_count increment if not
// zero); if alive and px != 0 calls sub_140006cb0(px), then drops the
// temporary shared reference; finally releases the weak reference.
void sub_1400503b0() {
    char* pn = GB_G(char*, 0x140dec438);
    if (pn == nullptr) return;
    auto* use = reinterpret_cast<std::int32_t*>(pn + 8);
    std::int32_t v = __atomic_load_n(use, __ATOMIC_RELAXED);
    bool locked = false;
    for (;;) {
        if (v == 0) break;
        if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
            locked = true;
            break;
        }
    }
    if (locked) {
        void* px = GB_G(void*, 0x140dec430);
        if (px == nullptr) {
            sub_140001a90(pn);
        } else {
            {
                ReleaseOnUnwind guard{pn};
                sub_140006cb0(px);
                guard.counted = nullptr;
            }
            if (__atomic_sub_fetch(use, 1, __ATOMIC_SEQ_CST) == 0) {
                GB_VCALL(void(void*), pn, 0x10)(pn);
                if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(pn + 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
                    CountedDestroy(pn);
                }
            }
        }
    }
    char* w = GB_G(char*, 0x140dec438);
    if (w != nullptr && __atomic_sub_fetch(reinterpret_cast<std::int32_t*>(w + 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        CountedDestroy(w);
    }
}

}  // namespace gt::world

GB_HOOK(0x140050020, gt::world::sub_140050020)
GB_HOOK(0x1400500f0, gt::world::sub_1400500f0)
GB_HOOK(0x140050210, gt::world::sub_140050210)
GB_HOOK(0x140050330, gt::world::sub_140050330)
GB_HOOK(0x1400503b0, gt::world::sub_1400503b0)
