/*
 * listener.h: an object that takes incoming connections.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_LISTENER_H__
#define __NW_LISTENER_H__

#include <Network/connection.h>
#include <Network/advertise_descriptor.h>

NW_OBJECT_DECL(nw_listener);

typedef enum {
	nw_listener_state_invalid = 0,
	nw_listener_state_waiting = 1,
	nw_listener_state_ready = 2,
	nw_listener_state_failed = 3,
	nw_listener_state_cancelled = 4
} nw_listener_state_t;

typedef void (^nw_listener_state_changed_handler_t)(nw_listener_state_t state, nw_error_t error);
typedef void (^nw_listener_new_connection_handler_t)(nw_connection_t connection);
typedef void (^nw_listener_advertised_endpoint_changed_handler_t)(nw_endpoint_t advertised_endpoint, bool added);

__NW_BEGIN
NW_RETURNS_RETAINED nw_listener_t nw_listener_create_with_port(const char *port, nw_parameters_t parameters);
NW_RETURNS_RETAINED nw_listener_t nw_listener_create(nw_parameters_t parameters);
NW_RETURNS_RETAINED nw_listener_t nw_listener_create_with_connection(nw_connection_t connection,
                                                                     nw_parameters_t parameters);
void nw_listener_set_queue(nw_listener_t listener, dispatch_queue_t queue);
void nw_listener_set_state_changed_handler(nw_listener_t listener, nw_listener_state_changed_handler_t handler);
void nw_listener_set_new_connection_handler(nw_listener_t listener, nw_listener_new_connection_handler_t handler);
void nw_listener_set_advertise_descriptor(nw_listener_t listener, nw_advertise_descriptor_t advertise_descriptor);
void nw_listener_set_advertised_endpoint_changed_handler(nw_listener_t listener,
                                                         nw_listener_advertised_endpoint_changed_handler_t handler);
uint16_t nw_listener_get_port(nw_listener_t listener);
void nw_listener_start(nw_listener_t listener);
void nw_listener_cancel(nw_listener_t listener);
__NW_END

#endif
