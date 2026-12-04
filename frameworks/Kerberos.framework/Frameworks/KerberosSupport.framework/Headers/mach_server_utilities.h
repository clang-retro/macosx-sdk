/*
 * mach_server_utilities.h: find and start the Mach servers of Kerberos.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __MACH_SERVER_UTILITIES__
#define __MACH_SERVER_UTILITIES__

#include <mach/mach.h>
#include <mach/boolean.h>
#include <servers/bootstrap.h>
#include <sys/param.h>

#ifdef __cplusplus
extern "C" {
#endif


/* The maximum size of a message and of a service name. */
#define kMachIPCMaxMsgSize 2048
#define kMachIPCServiceNameMaxLength 256

/* Finds the Mach port of a server with a service name prefix. */
extern kern_return_t mach_lookup_server(const char *inServiceNamePrefix, mach_port_t *outServicePort);

/* Finds the Mach port of a server. It starts the server from its bundle when it does not run. */
extern kern_return_t mach_lookup_and_launch_server(const char *inServiceNamePrefix, const char *inBundleIdentifier, const char *inOffsetPath, const char *inServerBundleName, mach_port_t *outServicePort);

/* Registers a server and runs its message loop with a demultiplexer and an idle function. */
extern kern_return_t mach_server_init(const char *inMachIPCServiceNamePrefix, boolean_t (*inDemuxProc)(mach_msg_header_t *, mach_msg_header_t *), boolean_t (*inIdleProc)(void));

#ifdef __cplusplus
}
#endif

#endif /* __MACH_SERVER_UTILITIES__ */
