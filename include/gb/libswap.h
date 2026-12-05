/* gb/libswap.h - build flags for library swaps (pristine upstream code
 * replacing the library code inside the original image).
 *
 * GB_LUA_SWAP  1: every external entry into the original Lua 5.4.8 code is
 *                 hooked to the pristine upstream build in
 *                 src/thirdparty_glue/lua_upstream.cpp (see
 *                 third_party/lua-SWAP.md); the hand-translated Lua API clones
 *                 in src/gt/lua_bridge/gt-0546.cpp are compiled without hooks.
 *              0: no Lua code is compiled; gt-0546.cpp keeps its hooks.
 * Override on the command line with -DGB_LUA_SWAP=0/1 if needed.
 */
#ifndef GB_LIBSWAP_H
#define GB_LIBSWAP_H
#ifndef GB_LUA_SWAP
#define GB_LUA_SWAP 1
#endif
/* GB_CJSON_SWAP 1: all 83 functions of the original cJSON 1.7.10 code (74
 *                  exports + 9 LTO statics/clones) are hooked to the pristine
 *                  upstream build in src/thirdparty_glue/cjson_upstream.c +
 *                  cjson_hooks.cpp (see third_party/cjson-SWAP.md); the
 *                  hand-translated cJSON statics in src/gt/avatar/gt-0314.cpp
 *                  are compiled without hooks.
 *               0: no cJSON code is compiled; gt-0314.cpp keeps its hooks. */
#ifndef GB_CJSON_SWAP
#define GB_CJSON_SWAP 1
#endif
/* GB_ZLIB_SWAP 1: all 79 functions of the original zlib 1.4 code (objects
 *                 adler32 compress crc32 deflate inffast inflate inftrees
 *                 trees zutil; 67 extern + 12 statics/clones) are hooked
 *                 to the pristine upstream build in
 *                 src/thirdparty_glue/zlib_upstream*.c + zlib_hooks.cpp (see
 *                 third_party/zlib-SWAP.md).
 *              0: no zlib code is compiled; the original zlib code runs. */
#ifndef GB_ZLIB_SWAP
#define GB_ZLIB_SWAP 1
#endif
/* GB_ENET_SWAP 0: NOT ENABLED (and not enableable yet).  The original ENet
 *                 code is a Growbuildo fork of zpl-c/enet 2.3.7..2.5.0 (all
 *                 code-equivalent for the image) plus the lsalzman compress.c
 *                 range coder; none of the ENet versions in LOCK.json
 *                 (lsalzman 1.3.18, zpl 2.6.0..2.7.3) is its base, the fork
 *                 adds SOCKS5 proxy / alternative packet header / connect-
 *                 counter features and changes ENetHost, and 8 application
 *                 functions inline enet_time_get (ENet static clock state).
 *                 Evidence, VA map and the complete prerequisite list:
 *                 third_party/enet-SWAP.md, third_party/enet-map.tsv.
 *                 The original ENet code runs unchanged; setting this to 1
 *                 stops the build with #error in enet_upstream.cpp. */
#ifndef GB_ENET_SWAP
#define GB_ENET_SWAP 0
#endif
/* GB_STB_VORBIS_SWAP 1: all 27 functions of the original stb_vorbis v1.22
 *                       code (public stb_vorbis_decode_filename + 26 statics/
 *                       GCC clones, 0x14030bfe0..0x140321fca) are hooked to the
 *                       pristine upstream build in
 *                       src/thirdparty_glue/stb_vorbis_upstream.c +
 *                       stb_vorbis_hooks.cpp (third_party/stb_vorbis-SWAP.md);
 *                       the hand-translated imdct loops in
 *                       src/gt/platform/gt-0226.cpp are compiled without hooks.
 *                    0: no stb_vorbis code is compiled; gt-0226.cpp keeps its
 *                       two hooks and the original stb_vorbis code runs. */
#ifndef GB_STB_VORBIS_SWAP
#define GB_STB_VORBIS_SWAP 1
#endif
/* GB_CURL_SWAP 1: all 1621 functions of the original libcurl 8.23.0 code
 *                 (Schannel/SSPI CMake Release build, 144 objects,
 *                 0x1409e1820..0x140b99390, interleaved with zlib/libstdc++
 *                 by -ffunction-sections) are replaced by the pristine
 *                 upstream build in src/thirdparty_glue/curl_upstream/<file>.c:
 *                 22 public entries hooked in curl_hooks.cpp, 1533 other
 *                 functions hooked from their own TU (GB_CURL_HOOK), 66 GCC
 *                 clones unreachable (third_party/curl-SWAP.md).
 *              0: no curl code is compiled; the original curl code runs. */
#ifndef GB_CURL_SWAP
#define GB_CURL_SWAP 1
#endif
#endif
