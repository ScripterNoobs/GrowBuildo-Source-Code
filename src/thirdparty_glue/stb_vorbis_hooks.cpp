// stb_vorbis_hooks.cpp - GB_HOOK records that route EVERY function of the
// original stb_vorbis v1.22 code in Growbuildo.exe (27 functions in
// 0x14030bfe0..0x140321fca, interleaved by LTO with app code) to the pristine
// upstream build in stb_vorbis_upstream.c.  The whole library is swapped at
// once; it has no mutable static state on the client's path, so after the
// swap the only live stb_vorbis code is the new TU.  VA map and evidence:
// third_party/stb_vorbis-SWAP.md, third_party/stb_vorbis-map.tsv.
#include <gb/libswap.h>
#if GB_STB_VORBIS_SWAP

#include <cstdint>
#include <cstdio>

#include <gb/hook.hpp>

// Entry points defined in stb_vorbis_upstream.c (C linkage; the stb_vorbis
// structures are opaque here).
extern "C" {
int stb_vorbis_decode_filename(const char* filename, int* channels, int* sample_rate, short** output);

void gb_stbv_imdct_step3_iter0_loop(int n, float* e, int i_off, int k_off, float* A);
void gb_stbv_imdct_step3_inner_r_loop_k16(int lim, float* e, int d0, int k_off, float* A);
void* gb_stbv_setup_malloc(void* f, int sz);
void* gb_stbv_setup_temp_malloc(void* f, int sz);
int gb_stbv_ilog(std::int32_t n);
void gb_stbv_inverse_mdct(float* buffer, int n, void* f, int blocktype);
float gb_stbv_float32_unpack(std::uint32_t x);
int gb_stbv_init_blocksize(void* f, int b, int n);
int gb_stbv_get8(void* z);
std::uint32_t gb_stbv_get32(void* f);
int gb_stbv_start_page_no_capturepattern(void* f);
int gb_stbv_codebook_decode_scalar_raw(void* f, void* c);
int gb_stbv_codebook_decode_start(void* f, void* c);
int gb_stbv_codebook_decode_deinterleave_repeat(void* f, void* c, float** outputs, int ch, int* c_inter_p,
                                                int* p_inter_p, int len, int total_decode);
void gb_stbv_decode_residue(void* f, float** residue_buffers, int ch, int n, int rn, std::uint8_t* do_not_decode);
int gb_stbv_start_packet(void* f);
int gb_stbv_next_segment(void* f);
int gb_stbv_get8_packet_raw(void* f);
int gb_stbv_get32_packet(void* f);
std::uint32_t gb_stbv_get_bits(void* f, int n);
int gb_stbv_vorbis_decode_packet_rest(void* f, int* len, void* m, int left_start, int right_start, int right_end,
                                      int* p_left);
int gb_stbv_vorbis_decode_packet(void* f, int* len, int* p_left, int* p_right);
int gb_stbv_vorbis_finish_frame(void* f, int len, int left, int right);
void gb_stbv_vorbis_deinit(void* p);
void* gb_stbv_open_file_section(std::FILE* file, int* error, unsigned int length);
void gb_stbv_prep_huffman_part(void* f);
}

// --- the only entry reached from outside the set: app 0x1403183a0 (sound
// loader, ".ogg" branch) calls 0x14031f8b0 at 0x1403195b3.
GB_HOOK(0x14031f8b0, stb_vorbis_decode_filename)

// --- statics / clones.  Called only from inside the 27-function set (whole
// .text call graph incl. RIP-relative refs; no pointer or RVA to any of them
// in .data/.rdata/.edata/.tls), so after the hook above they are dead in the
// original; they are hooked anyway so that no original stb_vorbis code can run.
GB_HOOK(0x14030bfe0, gb_stbv_imdct_step3_iter0_loop)               // imdct_step3_iter0_loop
GB_HOOK(0x14030c1c0, gb_stbv_imdct_step3_inner_r_loop_k16)         // imdct_step3_inner_r_loop.constprop.0 (k1=16)
GB_HOOK(0x14030d5e0, gb_stbv_setup_malloc)                         // setup_malloc
GB_HOOK(0x14030d630, gb_stbv_setup_temp_malloc)                    // setup_temp_malloc
GB_HOOK(0x14030d680, gb_stbv_ilog)                                 // ilog
GB_HOOK(0x14030d750, gb_stbv_inverse_mdct)                         // inverse_mdct
GB_HOOK(0x140310670, gb_stbv_float32_unpack)                       // float32_unpack (returns xmm0)
GB_HOOK(0x1403106c0, gb_stbv_init_blocksize)                       // init_blocksize
GB_HOOK(0x140310b40, gb_stbv_get8)                                 // get8
GB_HOOK(0x140310ba0, gb_stbv_get32)                                // get32
GB_HOOK(0x140310d40, gb_stbv_start_page_no_capturepattern)         // start_page_no_capturepattern
GB_HOOK(0x140311710, gb_stbv_codebook_decode_scalar_raw)           // codebook_decode_scalar_raw
GB_HOOK(0x140311b30, gb_stbv_codebook_decode_start)                // codebook_decode_start
GB_HOOK(0x140311e40, gb_stbv_codebook_decode_deinterleave_repeat)  // codebook_decode_deinterleave_repeat
GB_HOOK(0x140312440, gb_stbv_decode_residue)                       // decode_residue
GB_HOOK(0x1403132c0, gb_stbv_start_packet)                         // start_packet
GB_HOOK(0x140313460, gb_stbv_next_segment)                         // next_segment
GB_HOOK(0x140313600, gb_stbv_get8_packet_raw)                      // get8_packet_raw
GB_HOOK(0x140313820, gb_stbv_get32_packet)                         // get32_packet
GB_HOOK(0x140313890, gb_stbv_get_bits)                             // get_bits
GB_HOOK(0x140313b40, gb_stbv_vorbis_decode_packet_rest)            // vorbis_decode_packet_rest.isra (no left_end)
GB_HOOK(0x140314cf0, gb_stbv_vorbis_decode_packet)                 // vorbis_decode_packet
GB_HOOK(0x14031a440, gb_stbv_vorbis_finish_frame)                  // vorbis_finish_frame
GB_HOOK(0x14031a9d0, gb_stbv_vorbis_deinit)                        // vorbis_deinit
GB_HOOK(0x14031af70, gb_stbv_open_file_section)                    // stb_vorbis_open_file_section.constprop (TRUE, NULL)
GB_HOOK(0x140321d80, gb_stbv_prep_huffman_part)                    // prep_huffman.part.0

#endif  // GB_STB_VORBIS_SWAP
