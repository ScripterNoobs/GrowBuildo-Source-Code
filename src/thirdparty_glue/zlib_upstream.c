/* zlib_upstream.c - pristine zlib 1.4 (third_party/zlib/zlib-1.4, LOCK.json
 * sha256 of zlib-1.4.tar.gz 02dd1597...d584) built as ONE C translation unit,
 * plus non-static entry points for the static functions / GCC clones that
 * exist as separate functions in the original image.  The GB_HOOK records
 * live in zlib_hooks.cpp (hooks are C++ only).  Rationale, VA map and
 * evidence: third_party/zlib-SWAP.md, third_party/zlib-map.tsv.
 *
 * Which files (this TU + the two TUs above): exactly the objects the original links - adler32.c,
 * compress.c, crc32.c, deflate.c, inffast.c, inflate.c, inftrees.c, trees.c,
 * zutil.c (79 functions, every one found in its alphabetical .text$<name>
 * slot).  infback.c, uncompr.c and gz*.c are not in the image: none of their
 * functions (inflateBack*, uncompress*, gz*) exists there.
 *
 * Why C: zlib is C; the original zlib objects were compiled as C (stock
 * zconf.h, no Z_PREFIX, no ZLIB_DLL, no DYNAMIC_CRC_TABLE / BUILDFIXED:
 * crc_table and the fixed inflate tables are const data in .rdata,
 * zlibCompileFlags() returns 0x65 in both builds).  The original was built at
 * -O3 without -fno-strict-aliasing (78 of 79 functions are instruction-for-
 * instruction identical to upstream compiled that way with this toolchain);
 * this TU uses the tree's common C flags, which only make the code more
 * defined (-fwrapv, -fno-strict-aliasing) and do not change behaviour.
 *
 * Library state: none.  zlib keeps no mutable static data in this
 * configuration; every per-stream object is allocated through strm->zalloc
 * (default zcalloc -> malloc, zcfree -> free, the same CRT import thunks the
 * original zcalloc/zcfree jump to).  All read-only tables referenced by the
 * original zlib code are referenced exclusively by the 79 hooked functions
 * (zlib-SWAP.md section 3).
 */
#include <gb/libswap.h>
#if GB_ZLIB_SWAP

#include <stddef.h>

/* ------------------------------------------------------------ pristine source
 * Unity build of 7 of the 9 files.  inffast.c and inftrees.c are compiled as
 * their own TUs (zlib_upstream_inffast.c, zlib_upstream_inftrees.c) because
 * inftrees.h / inflate.h / inffast.h have no include guards and inflate.c
 * already includes them here; neither file has static functions that the
 * hooks need.  zutil.h and deflate.h are guarded. */
#include "adler32.c"
#include "compress.c"
#include "crc32.c"
#include "deflate.c"
#include "inflate.c"
#include "trees.c"
#include "zutil.c"

/* ------------------------------------------------------------ layout identity
 * Original app/curl code allocates z_stream itself and reads its fields
 * (next_in/avail_in/next_out/avail_out/msg); the inflate/deflate state is
 * private to zlib but its size is passed to zalloc.  Offsets/sizes read from
 * the original code: */
_Static_assert(sizeof(z_stream) == 88, "inflateInit2_ 0x140b368f0: cmp $0x58 (stream_size)");
_Static_assert(offsetof(z_stream, state) == 0x28, "strm->state +0x28 (0x140b364c0)");
_Static_assert(offsetof(z_stream, zalloc) == 0x30 && offsetof(z_stream, zfree) == 0x38 &&
               offsetof(z_stream, opaque) == 0x40, "zalloc/zfree/opaque +0x30/+0x38/+0x40");
_Static_assert(offsetof(z_stream, msg) == 0x20, "strm->msg +0x20 (inflateInit2_)");
_Static_assert(sizeof(struct inflate_state) == 7168, "inflateInit2_: ZALLOC(strm, 1, 0x1c00)");
_Static_assert(offsetof(struct inflate_state, mode) == 8, "state->mode +8, HEAD == 16180 (0x3f34)");
_Static_assert(HEAD == 16180, "mode range check lea -0x3f34");
_Static_assert(offsetof(struct inflate_state, window) == 80, "state->window +0x50");
_Static_assert(offsetof(struct inflate_state, codes) == 1376, "state->codes +0x560 (inflateCodesUsed)");
_Static_assert(offsetof(struct inflate_state, lencode) == 112 && offsetof(struct inflate_state, distcode) == 120 &&
               offsetof(struct inflate_state, lenbits) == 128, "inflate_fixed 0x140b38900: +0x70/+0x78/+0x80");

/* ------------------------------------------------------------ static entry points
 * One per original static function / clone (zlib-SWAP.md table B).  With
 * every external entry hooked they are only reachable from hooked code, so
 * these exist for completeness of the swap. */
block_state gb_zlib_deflate_stored(deflate_state* s, int flush) { return deflate_stored(s, flush); } /* 0x140b18580 */
block_state gb_zlib_deflate_fast(deflate_state* s, int flush) { return deflate_fast(s, flush); }     /* 0x140b17790 */
block_state gb_zlib_deflate_slow(deflate_state* s, int flush) { return deflate_slow(s, flush); }     /* 0x140b17dc0 */
void gb_zlib_fill_window(deflate_state* s) { fill_window(s); }                                        /* 0x140b1d6d0 */
uInt gb_zlib_longest_match(deflate_state* s, IPos cur_match) { return longest_match(s, cur_match); } /* 0x140b3a2f0 */
/* 0x140b13940 deflate.part.0: the body of deflate() after its
 * deflateStateCheck()/flush-range test, called only by deflate() and
 * deflateParams() after that test passed; full deflate() is identical for
 * every input the clone receives. */
int gb_zlib_deflate_part0(z_streamp strm, int flush) { return deflate(strm, flush); }
int gb_zlib_updatewindow(z_streamp strm, const Bytef* end, unsigned copy) { return updatewindow(strm, end, copy); } /* 0x140b676b0 */
void gb_zlib_build_tree(deflate_state* s, tree_desc* desc) { build_tree(s, desc); }                  /* 0x140af5f00 */
void gb_zlib_compress_block(deflate_state* s, const ct_data* ltree, const ct_data* dtree) {
    compress_block(s, ltree, dtree); /* 0x140b02180 */
}
/* 0x140b4e5e0 pqdownheap.constprop.0: k == SMALLEST (1) propagated (pqremove) */
void gb_zlib_pqdownheap_smallest(deflate_state* s, ct_data* tree) { pqdownheap(s, tree, SMALLEST); }
void gb_zlib_scan_tree(deflate_state* s, ct_data* tree, int max_code) { scan_tree(s, tree, max_code); } /* 0x140b51aa0 */
void gb_zlib_send_tree(deflate_state* s, ct_data* tree, int max_code) { send_tree(s, tree, max_code); } /* 0x140b56ba0 */

#endif /* GB_ZLIB_SWAP */
