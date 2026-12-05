/* enet_growbuildo.c - Growbuildo-specific ENet code (counterpart of
 * lua_growbuildo.c / cjson_growbuildo.c / zlib_growbuildo.c).
 *
 * STATUS: empty translation unit.  GB_ENET_SWAP is 0 (the swap is not
 * implemented, third_party/enet-SWAP.md), so no Growbuildo ENet code is
 * compiled here yet and the original image code runs.
 *
 * What belongs here once the swap is implemented (found in the original ENet
 * code, none of it exists in any upstream ENet; details and VAs in
 * enet-SWAP.md section 4 and patches/enet.patch):
 *   - the SOCKS5 (RFC 1928 / RFC 1929) UDP-ASSOCIATE client driven from
 *     enet_host_service (state host+104, TCP socket host+8, relay address
 *     host+36, user/password pointers host+88/+96, 10 s keep-alive host+120,
 *     10-byte relay header host+56 added on send / stripped on receive);
 *   - the alternative 10-byte packet header (host+11136, client format) and
 *     the server header format (host+11144);
 *   - the connect counter (host+11148, incremented in handle_connect) written
 *     every 10 s with fprintf("%d\n") to the file named by host+11160
 *     ("/home/ubuntu/load/%s_%u", filled in enet_host_create);
 *   - the extra proxy socket handling in enet_host_create/enet_host_destroy.
 * Only code that cannot be expressed as a hunk of patches/enet.patch should
 * live here; struct changes and in-function changes stay in the patch.
 */
typedef int gb_enet_growbuildo_no_code;
