/* stb_vorbis_upstream.c - pristine stb_vorbis v1.22
 * (third_party/stb/stb-1ee679ca2e/stb_vorbis.c, stb master@1ee679ca2e,
 * sha256 4c7cb2ff1f7011e9d67950446b7eb9ca044f2e464d76bfbb0b84dd2e23e65636;
 * LOCK.json variant "stb-1ee679ca2e") built as ONE C translation unit, plus
 * non-static entry points for the static functions / GCC clones that exist as
 * separate functions in the original image.  The GB_HOOK records live in
 * stb_vorbis_hooks.cpp (hooks are C++ only).  Rationale, VA map and evidence:
 * third_party/stb_vorbis-SWAP.md, third_party/stb_vorbis-map.tsv.
 *
 * Version: the image's stb_vorbis is v1.22, NOT the v1.25 contained in the
 * other stb checkout (stb-6b5799bae8): sizeof(stb_vorbis) is 0x770 (memset
 * in 0x14031af70), stb_vorbis_decode_filename returns -1 / -2 (v1.25 returns
 * -error / -VORBIS_outofmem), and upstream v1.22 compiled with this toolchain
 * reproduces 14 of the 27 original functions instruction for instruction
 * (normalized disassembly; the rest differ only by LTO inlining).
 *
 * Why C: the original float32_unpack (0x140310670) calls the double ldexp
 * (mingwex 0x1409d9fc0) - a C++ TU would pick the float overload - and C
 * matches the original code exactly.  Build configuration of the original:
 * stock (no STB_VORBIS_* option macros), NDEBUG (no _assert calls), fopen
 * (not fopen_s: mingw-w64 does not define __STDC_WANT_SECURE_LIB__ for C).
 * The tree's common flags already define NDEBUG.
 *
 * Library state: stb_vorbis v1.22 keeps no mutable static data on the path
 * the client uses (everything lives in the malloc'ed stb_vorbis object); the
 * read-only 'vorbis' signature array (original copy 0x140b9b260) and the
 * float tables are only read.  crc_table is not reachable from
 * stb_vorbis_decode_filename (pushdata/seek only) and does not exist in the
 * image.  Once every one of the 27 original entries is hooked, the only live
 * stb_vorbis code is this TU.
 */
#include <gb/libswap.h>
#if GB_STB_VORBIS_SWAP

#include <stddef.h>

/* ------------------------------------------------------------ pristine source
 * Included by path relative to this file: the other stb checkout
 * (stb-6b5799bae8, v1.25) is on the system include path. */
#include "../../third_party/stb/stb-1ee679ca2e/stb_vorbis.c"

/* ------------------------------------------------------------ layout identity
 * Offsets read from the original stb_vorbis code (none of these structures
 * is visible to app code; the app only receives channels/sample_rate and the
 * malloc'ed sample buffer from stb_vorbis_decode_filename). */
_Static_assert(sizeof(stb_vorbis) == 0x770, "memset(&p, 0, 0x770) in 0x14031af70 (vorbis_init)");
_Static_assert(offsetof(stb_vorbis, sample_rate) == 0x0, "*sample_rate = *(int*)v (0x14031f8b0)");
_Static_assert(offsetof(stb_vorbis, channels) == 0x4, "*channels = v->channels (0x14031f8b0)");
_Static_assert(offsetof(stb_vorbis, f) == 0x30, "fgetc(z->f) (0x140310b40)");
_Static_assert(offsetof(stb_vorbis, close_on_free) == 0x3c, "p.close_on_free = 1 (0x14031afd2)");
_Static_assert(offsetof(stb_vorbis, stream) == 0x40, "z->stream (0x140310b40)");
_Static_assert(offsetof(stb_vorbis, stream_end) == 0x50, "z->stream_end (0x140310b40)");
_Static_assert(offsetof(stb_vorbis, alloc) == 0x80, "alloc.alloc_buffer == NULL -> free(v) (0x14031f8b0)");
_Static_assert(offsetof(stb_vorbis, eof) == 0x98, "z->eof = 1 (0x140310b40)");
_Static_assert(offsetof(stb_vorbis, error) == 0x9c, "error(f, VORBIS_invalid_stream) (0x140311b30)");
_Static_assert(offsetof(stb_vorbis, acc) == 0x6f4 && offsetof(stb_vorbis, valid_bits) == 0x6f8,
               "f->acc / f->valid_bits (0x140321d80)");
_Static_assert(offsetof(Codebook, lookup_type) == 25 && offsetof(Codebook, sparse) == 27,
               "c->lookup_type (0x140311b30), c->sparse (0x140311710)");

/* ------------------------------------------------------------ static entry points
 * One per original static function / GCC clone (stb_vorbis-SWAP.md table B).
 * Clones that dropped an unused parameter (.isra), constant-propagated an
 * argument (.constprop) or were split off after a guard (.part) are served by
 * the full upstream function with the missing argument supplied here; for
 * every input the clone accepts the result is identical. */
void gb_stbv_imdct_step3_iter0_loop(int n, float* e, int i_off, int k_off, float* A) {
    imdct_step3_iter0_loop(n, e, i_off, k_off, A); /* 0x14030bfe0 */
}
void gb_stbv_imdct_step3_inner_r_loop_k16(int lim, float* e, int d0, int k_off, float* A) {
    imdct_step3_inner_r_loop(lim, e, d0, k_off, A, 16); /* 0x14030c1c0 (.constprop: k1 = 16) */
}
void* gb_stbv_setup_malloc(vorb* f, int sz) { return setup_malloc(f, sz); }           /* 0x14030d5e0 */
void* gb_stbv_setup_temp_malloc(vorb* f, int sz) { return setup_temp_malloc(f, sz); } /* 0x14030d630 */
int gb_stbv_ilog(int32 n) { return ilog(n); }                                         /* 0x14030d680 */
void gb_stbv_inverse_mdct(float* buffer, int n, vorb* f, int blocktype) {
    inverse_mdct(buffer, n, f, blocktype); /* 0x14030d750 */
}
float gb_stbv_float32_unpack(uint32 x) { return float32_unpack(x); }                  /* 0x140310670 */
int gb_stbv_init_blocksize(vorb* f, int b, int n) { return init_blocksize(f, b, n); } /* 0x1403106c0 */
int gb_stbv_get8(vorb* z) { return get8(z); } /* 0x140310b40 (uint8, zero-extended like the original movzbl) */
uint32 gb_stbv_get32(vorb* f) { return get32(f); }                                    /* 0x140310ba0 */
int gb_stbv_start_page_no_capturepattern(vorb* f) { return start_page_no_capturepattern(f); } /* 0x140310d40 */
int gb_stbv_codebook_decode_scalar_raw(vorb* f, Codebook* c) { return codebook_decode_scalar_raw(f, c); } /* 0x140311710 */
int gb_stbv_codebook_decode_start(vorb* f, Codebook* c) { return codebook_decode_start(f, c); } /* 0x140311b30 */
int gb_stbv_codebook_decode_deinterleave_repeat(vorb* f, Codebook* c, float** outputs, int ch, int* c_inter_p,
                                                int* p_inter_p, int len, int total_decode) {
    return codebook_decode_deinterleave_repeat(f, c, outputs, ch, c_inter_p, p_inter_p, len, total_decode); /* 0x140311e40 */
}
void gb_stbv_decode_residue(vorb* f, float* residue_buffers[], int ch, int n, int rn, uint8* do_not_decode) {
    decode_residue(f, residue_buffers, ch, n, rn, do_not_decode); /* 0x140312440 */
}
int gb_stbv_start_packet(vorb* f) { return start_packet(f); }       /* 0x1403132c0 */
int gb_stbv_next_segment(vorb* f) { return next_segment(f); }       /* 0x140313460 (start_page inlined) */
int gb_stbv_get8_packet_raw(vorb* f) { return get8_packet_raw(f); } /* 0x140313600 */
int gb_stbv_get32_packet(vorb* f) { return get32_packet(f); }       /* 0x140313820 (get8_packet inlined) */
uint32 gb_stbv_get_bits(vorb* f, int n) { return get_bits(f, n); }  /* 0x140313890 */
int gb_stbv_vorbis_decode_packet_rest(vorb* f, int* len, Mode* m, int left_start, int right_start, int right_end,
                                      int* p_left) {
    /* 0x140313b40 (.isra: left_end dropped - upstream marks it STBV_NOTUSED;
     * call site 0x140315188: rcx f, rdx len, r8 mode, r9d left_start,
     * [rsp+20] right_start, [rsp+28] right_end, [rsp+30] p_left). */
    return vorbis_decode_packet_rest(f, len, m, left_start, 0, right_start, right_end, p_left);
}
int gb_stbv_vorbis_decode_packet(vorb* f, int* len, int* p_left, int* p_right) {
    return vorbis_decode_packet(f, len, p_left, p_right); /* 0x140314cf0 (vorbis_decode_initial inlined) */
}
int gb_stbv_vorbis_finish_frame(stb_vorbis* f, int len, int left, int right) {
    return vorbis_finish_frame(f, len, left, right); /* 0x14031a440 */
}
void gb_stbv_vorbis_deinit(stb_vorbis* p) { vorbis_deinit(p); } /* 0x14031a9d0 */
stb_vorbis* gb_stbv_open_file_section(FILE* file, int* error, unsigned int length) {
    /* 0x14031af70: stb_vorbis_open_file_section.constprop (close_on_free = TRUE,
     * alloc = NULL; start_decoder/vorbis_init/vorbis_pump_first_frame inlined) */
    return stb_vorbis_open_file_section(file, TRUE, error, NULL, length);
}
void gb_stbv_prep_huffman_part(vorb* f) {
    /* 0x140321d80: prep_huffman.part.0 = the do/while body; its callers have
     * already tested valid_bits <= 24 and cleared acc when valid_bits == 0,
     * so re-running that (idempotent) head here gives the same result. */
    prep_huffman(f);
}
/* 0x14031f8b0 is the public stb_vorbis_decode_filename (stb_vorbis_open_filename,
 * stb_vorbis_open_file, stb_vorbis_get_frame_short_interleaved,
 * convert_channels_short_interleaved and stb_vorbis_close inlined); it is
 * hooked directly to the upstream definition. */

#endif /* GB_STB_VORBIS_SWAP */
