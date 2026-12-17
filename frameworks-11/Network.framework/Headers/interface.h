/*
 * interface.h: the network interfaces of the system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_INTERFACE_H__
#define __NW_INTERFACE_H__

#include <Network/object.h>

NW_OBJECT_DECL(nw_interface);

/* The kind of an interface. */
typedef enum {
	nw_interface_type_other = 0,
	nw_interface_type_wifi = 1,
	nw_interface_type_cellular = 2,
	nw_interface_type_wired = 3,
	nw_interface_type_loopback = 4
} nw_interface_type_t;

__NW_BEGIN
nw_interface_type_t nw_interface_get_type(nw_interface_t interface);
const char *nw_interface_get_name(nw_interface_t interface);
uint32_t nw_interface_get_index(nw_interface_t interface);
__NW_END

#endif
