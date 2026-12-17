/*
 * endpoint.h: the local and remote ends of a connection: a host and a
 * port, an address, or a Bonjour service.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_ENDPOINT_H__
#define __NW_ENDPOINT_H__

#include <Network/object.h>
#include <sys/socket.h>

NW_OBJECT_DECL(nw_endpoint);

typedef enum {
	nw_endpoint_type_invalid = 0,
	nw_endpoint_type_address = 1,
	nw_endpoint_type_host = 2,
	nw_endpoint_type_bonjour_service = 3
} nw_endpoint_type_t;

__NW_BEGIN
nw_endpoint_type_t nw_endpoint_get_type(nw_endpoint_t endpoint);
/* A host name (or an address as text) and a port (as text). */
NW_RETURNS_RETAINED nw_endpoint_t nw_endpoint_create_host(const char *hostname, const char *port);
const char *nw_endpoint_get_hostname(nw_endpoint_t endpoint);
/* The returned string is the caller's to free. */
char *nw_endpoint_copy_port_string(nw_endpoint_t endpoint);
uint16_t nw_endpoint_get_port(nw_endpoint_t endpoint);
NW_RETURNS_RETAINED nw_endpoint_t nw_endpoint_create_address(const struct sockaddr *address);
/* The returned string is the caller's to free. */
char *nw_endpoint_copy_address_string(nw_endpoint_t endpoint);
const struct sockaddr *nw_endpoint_get_address(nw_endpoint_t endpoint);
NW_RETURNS_RETAINED nw_endpoint_t nw_endpoint_create_bonjour_service(const char *name, const char *type,
                                                                     const char *domain);
const char *nw_endpoint_get_bonjour_service_name(nw_endpoint_t endpoint);
const char *nw_endpoint_get_bonjour_service_type(nw_endpoint_t endpoint);
const char *nw_endpoint_get_bonjour_service_domain(nw_endpoint_t endpoint);
__NW_END

#endif
