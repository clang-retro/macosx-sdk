/*
 * mach_msg_server_idling.h: a Mach message server loop with an idle function.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __MACH_MSG_SERVER_IDLING__
#define __MACH_MSG_SERVER_IDLING__

#include <mach/mach.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Receives and handles Mach messages. It calls the idle function when no message comes before the timeout. */
extern mach_msg_return_t mach_msg_server_idling(boolean_t (*demux)(mach_msg_header_t *, mach_msg_header_t *), boolean_t (*idle)(void), mach_msg_timeout_t timeout, mach_msg_size_t max_size, mach_port_t rcv_name, mach_msg_options_t options);

#ifdef __cplusplus
}
#endif

#endif /* __MACH_MSG_SERVER_IDLING__ */
