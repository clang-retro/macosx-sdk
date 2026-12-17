/*
 * path.h: the state of a network path, and the monitor of the paths of
 * the system (path_monitor.h includes this file).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_PATH_H__
#define __NW_PATH_H__

#include <Network/endpoint.h>
#include <Network/interface.h>
#include <dispatch/dispatch.h>

NW_OBJECT_DECL(nw_path);
NW_OBJECT_DECL(nw_path_monitor);

typedef enum {
	nw_path_status_invalid = 0,
	nw_path_status_satisfied = 1,
	nw_path_status_unsatisfied = 2,
	nw_path_status_satisfiable = 3
} nw_path_status_t;

typedef bool (^nw_path_enumerate_interfaces_block_t)(nw_interface_t interface);
typedef void (^nw_path_monitor_cancel_handler_t)(void);
typedef void (^nw_path_monitor_update_handler_t)(nw_path_t path);

__NW_BEGIN
nw_path_status_t nw_path_get_status(nw_path_t path);
void nw_path_enumerate_interfaces(nw_path_t path, nw_path_enumerate_interfaces_block_t enumerate_block);
bool nw_path_is_equal(nw_path_t path, nw_path_t other_path);
bool nw_path_is_expensive(nw_path_t path);
bool nw_path_has_ipv4(nw_path_t path);
bool nw_path_has_ipv6(nw_path_t path);
bool nw_path_has_dns(nw_path_t path);
bool nw_path_uses_interface_type(nw_path_t path, nw_interface_type_t interface_type);
NW_RETURNS_RETAINED nw_endpoint_t nw_path_copy_effective_local_endpoint(nw_path_t path);
NW_RETURNS_RETAINED nw_endpoint_t nw_path_copy_effective_remote_endpoint(nw_path_t path);

NW_RETURNS_RETAINED nw_path_monitor_t nw_path_monitor_create(void);
NW_RETURNS_RETAINED nw_path_monitor_t nw_path_monitor_create_with_type(nw_interface_type_t required_interface_type);
void nw_path_monitor_set_cancel_handler(nw_path_monitor_t monitor, nw_path_monitor_cancel_handler_t cancel_handler);
void nw_path_monitor_set_update_handler(nw_path_monitor_t monitor, nw_path_monitor_update_handler_t update_handler);
void nw_path_monitor_set_queue(nw_path_monitor_t monitor, dispatch_queue_t queue);
void nw_path_monitor_start(nw_path_monitor_t monitor);
void nw_path_monitor_cancel(nw_path_monitor_t monitor);
__NW_END

#endif
