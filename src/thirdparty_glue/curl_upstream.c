/* curl_upstream.c - entry point of the curl swap (GB_CURL_SWAP,
 * include/gb/libswap.h).
 *
 * The pristine libcurl 8.23.0 sources (third_party/curl/curl-8.23.0, LOCK.json
 * sha256 of curl-8.23.0.tar.xz 8dadd7d2...e6c5) are compiled one C translation
 * unit per upstream source file in src/thirdparty_glue/curl_upstream/ - exactly
 * the 144 objects whose functions are present in Growbuildo.exe (the original is
 * a static libcurl: the linker pulled only referenced objects; not pulled:
 * capsule.c, cf-capsule.c, curl_endian.c, curl_sha512_256.c, easygetopt.c,
 * http2.c, socketpair.c, u32_ptrset.c, version.c).  Unity building is not
 * possible: curl reuses static names across files.
 *
 * Configuration: include/curl_config.h (CMake-generated, see its header) +
 * the CMake target defines (BUILDING_LIBCURL CURL_HIDDEN_SYMBOLS CURL_STATICLIB
 * HAVE_CONFIG_H, _WIN32_WINNT default 0x0601) at the top of every TU.  With
 * that configuration all 1621 original curl functions are instruction-for-
 * instruction identical to upstream compiled with this toolchain at the CMake
 * Release flags (-O3 -DNDEBUG -ffunction-sections), and every call target and
 * every referenced constant matches (third_party/curl-SWAP.md section 1-2).
 *
 * This file only holds identity checks of the configuration.
 */
#include <gb/libswap.h>
#if GB_CURL_SWAP
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#define BUILDING_LIBCURL 1
#define CURL_HIDDEN_SYMBOLS 1
#define CURL_STATICLIB 1
#define HAVE_CONFIG_H 1
#include "../../third_party/curl/curl-8.23.0/lib/curl_setup.h"

_Static_assert(LIBCURL_VERSION_NUM == 0x081700, "curl 8.23.0: 'CLIENT libcurl 8.23.0' @0x140cf4318");
#if !defined(USE_SCHANNEL) || !defined(USE_WINDOWS_SSPI) || defined(USE_OPENSSL)
#error "original TLS backend: Schannel only, with SSPI"
#endif
#if defined(USE_NTLM)
#error "original has no NTLM code (Curl_ntlm_core_*, Curl_auth_*ntlm*, Curl_md4it absent; CURL_ENABLE_NTLM=OFF)"
#endif
#if !defined(HAVE_LIBZ) || !defined(USE_IPV6) || !defined(USE_RESOLV_THREADED)
#error "original: libz content decoding, IPv6, threaded resolver"
#endif
#if !defined(CURL_DISABLE_LDAP) || defined(USE_NGHTTP2) || defined(USE_LIBIDN2) || defined(USE_LIBPSL) \
    || defined(USE_LIBSSH2) || defined(HAVE_BROTLI) || defined(HAVE_ZSTD)
#error "original: no LDAP, nghttp2, libidn2, libpsl, libssh2, brotli, zstd"
#endif

/* zlib: curl's content_encoding.c calls inflateInit2_/inflateInit_/inflate/
 * inflateReset2/inflateEnd.  With GB_ZLIB_SWAP these resolve to the swapped
 * zlib (zlib_upstream.c); without it the zlib names are not linker symbols,
 * so forward to the ORIGINAL zlib 1.4 entries (third_party/zlib-map.tsv) - the
 * same functions the original curl code calls. */
#if !GB_ZLIB_SWAP
#include <zlib.h>
extern int sub_140b33d40(z_streamp, int);
extern int sub_140b36760(z_streamp);
extern int sub_140b368f0(z_streamp, int, const char *, int);
extern int sub_140b369f0(z_streamp, const char *, int);
extern int sub_140b36e50(z_streamp, int);
int inflate(z_streamp s, int f) { return sub_140b33d40(s, f); }
int inflateEnd(z_streamp s) { return sub_140b36760(s); }
int inflateInit2_(z_streamp s, int w, const char *v, int n) { return sub_140b368f0(s, w, v, n); }
int inflateInit_(z_streamp s, const char *v, int n) { return sub_140b369f0(s, v, n); }
int inflateReset2(z_streamp s, int w) { return sub_140b36e50(s, w); }
#endif
#endif /* GB_CURL_SWAP */
