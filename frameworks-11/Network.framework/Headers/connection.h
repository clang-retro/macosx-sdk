/*
 * connection.h: a bidirectional data connection to an endpoint.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_CONNECTION_H__
#define __NW_CONNECTION_H__

#include <Network/parameters.h>
#include <Network/content_context.h>
#include <Network/path.h>
#include <Network/error.h>
#include <dispatch/dispatch.h>

NW_OBJECT_DECL(nw_connection);

typedef enum {
	nw_connection_state_invalid = 0,
	nw_connection_state_waiting = 1,
	nw_connection_state_preparing = 2,
	nw_connection_state_ready = 3,
	nw_connection_state_failed = 4,
	nw_connection_state_cancelled = 5
} nw_connection_state_t;

typedef void (^nw_connection_state_changed_handler_t)(nw_connection_state_t state, nw_error_t error);
typedef void (^nw_connection_boolean_event_handler_t)(bool value);
typedef void (^nw_connection_path_event_handler_t)(nw_path_t path);
typedef void (^nw_connection_receive_completion_t)(dispatch_data_t content, nw_content_context_t context,
                                                   bool is_complete, nw_error_t error);
typedef void (^nw_connection_send_completion_t)(nw_error_t error);

/* The send completions with a special meaning. */
extern const nw_connection_send_completion_t _nw_connection_send_idempotent_content;
#define NW_CONNECTION_SEND_IDEMPOTENT_CONTENT (_nw_connection_send_idempotent_content)

__NW_BEGIN
NW_RETURNS_RETAINED nw_connection_t nw_connection_create(nw_endpoint_t endpoint, nw_parameters_t parameters);
NW_RETURNS_RETAINED nw_endpoint_t nw_connection_copy_endpoint(nw_connection_t connection);
NW_RETURNS_RETAINED nw_parameters_t nw_connection_copy_parameters(nw_connection_t connection);
void nw_connection_set_state_changed_handler(nw_connection_t connection, nw_connection_state_changed_handler_t handler);
void nw_connection_set_viability_changed_handler(nw_connection_t connection, nw_connection_boolean_event_handler_t handler);
void nw_connection_set_better_path_available_handler(nw_connection_t connection, nw_connection_boolean_event_handler_t handler);
void nw_connection_set_path_changed_handler(nw_connection_t connection, nw_connection_path_event_handler_t handler);
/* Call it before nw_connection_start. */
void nw_connection_set_queue(nw_connection_t connection, dispatch_queue_t queue);
void nw_connection_start(nw_connection_t connection);
void nw_connection_restart(nw_connection_t connection);
void nw_connection_cancel(nw_connection_t connection);
void nw_connection_force_cancel(nw_connection_t connection);
void nw_connection_cancel_current_endpoint(nw_connection_t connection);
void nw_connection_receive(nw_connection_t connection, uint32_t minimum_incomplete_length, uint32_t maximum_length,
                           nw_connection_receive_completion_t completion);
void nw_connection_receive_message(nw_connection_t connection, nw_connection_receive_completion_t completion);
void nw_connection_send(nw_connection_t connection, dispatch_data_t content, nw_content_context_t context,
                        bool is_complete, nw_connection_send_completion_t completion);
void nw_connection_batch(nw_connection_t connection, dispatch_block_t batch_block);
/* Returns a description of the connection. The caller frees it. */
char *nw_connection_copy_description(nw_connection_t connection);
NW_RETURNS_RETAINED nw_path_t nw_connection_copy_current_path(nw_connection_t connection);
NW_RETURNS_RETAINED nw_protocol_metadata_t nw_connection_copy_protocol_metadata(nw_connection_t connection,
                                                                               nw_protocol_definition_t definition);
uint32_t nw_connection_get_maximum_datagram_size(nw_connection_t connection);
__NW_END

#endif
