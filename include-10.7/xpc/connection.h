/*
 * xpc/connection.h: the connections of the XPC interface of Mac OS X
 * 10.7. A connection sends messages to a service and gets the replies
 * and the events of the service.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published XPC Services documentation.
 */
#ifndef __XPC_CONNECTION_H__
#define __XPC_CONNECTION_H__

#ifndef __XPC_H__
#error "Include <xpc/xpc.h>, not <xpc/connection.h>."
#endif

__BEGIN_DECLS

/* A connection to a service, and an endpoint that can make one. */
XPC_DECL(xpc_connection);
XPC_DECL(xpc_endpoint);

/* The error dictionaries that the event handler of a connection gets. */
#define XPC_ERROR_CONNECTION_INTERRUPTED XPC_GLOBAL_OBJECT(_xpc_error_connection_interrupted)
#define XPC_ERROR_CONNECTION_INVALID XPC_GLOBAL_OBJECT(_xpc_error_connection_invalid)
#define XPC_ERROR_TERMINATION_IMMINENT XPC_GLOBAL_OBJECT(_xpc_error_termination_imminent)
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_dictionary_s _xpc_error_connection_interrupted;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_dictionary_s _xpc_error_connection_invalid;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_dictionary_s _xpc_error_termination_imminent;

/* The flags of xpc_connection_create_mach_service: listen for the
 * connections to the service, or connect to a service of the system
 * (not of the user). */
#define XPC_CONNECTION_MACH_SERVICE_LISTENER (1 << 0)
#define XPC_CONNECTION_MACH_SERVICE_PRIVILEGED (1 << 1)

/* The block that gets each new connection of a service. */
typedef void (^xpc_connection_handler_t)(xpc_connection_t connection);

/* Make a connection to the service NAME of the application. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_connection_t xpc_connection_create(const char *name, dispatch_queue_t targetq);

/* Make a connection to the Mach service NAME of launchd. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1
xpc_connection_t xpc_connection_create_mach_service(const char *name, dispatch_queue_t targetq, uint64_t flags);

/* Make a connection from an endpoint. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_connection_t xpc_connection_create_from_endpoint(xpc_endpoint_t endpoint);

/* Make an endpoint for a connection. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_endpoint_t xpc_endpoint_create(xpc_connection_t connection);

/* Set the queue of the event handler of a connection. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_connection_set_target_queue(xpc_connection_t connection, dispatch_queue_t targetq);

/* Set the block that gets the messages and the errors of a connection. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_connection_set_event_handler(xpc_connection_t connection, xpc_handler_t handler);

/* Start, stop and cancel a connection. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_connection_suspend(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_connection_resume(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_connection_cancel(xpc_connection_t connection);

/* Send a message. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_connection_send_message(xpc_connection_t connection, xpc_object_t message);

/* Run a block after the messages that were sent before it. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_connection_send_barrier(xpc_connection_t connection, dispatch_block_t barrier);

/* Send a message and get the reply in a block on the queue REPLYQ. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2 XPC_NONNULL4
void xpc_connection_send_message_with_reply(xpc_connection_t connection, xpc_object_t message,
	dispatch_queue_t replyq, xpc_handler_t handler);

/* Send a message and wait for the reply. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_RETURNS_RETAINED XPC_NONNULL_ALL
xpc_object_t xpc_connection_send_message_with_reply_sync(xpc_connection_t connection, xpc_object_t message);

/* The name and the credentials of the remote process. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
const char *xpc_connection_get_name(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
uid_t xpc_connection_get_euid(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
gid_t xpc_connection_get_egid(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
pid_t xpc_connection_get_pid(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
au_asid_t xpc_connection_get_asid(xpc_connection_t connection);

/* The context of a connection, and the function that frees it. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_connection_set_context(xpc_connection_t connection, void *context);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
void *xpc_connection_get_context(xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_connection_set_finalizer_f(xpc_connection_t connection, xpc_finalizer_t finalizer);

__END_DECLS

#endif /* __XPC_CONNECTION_H__ */
