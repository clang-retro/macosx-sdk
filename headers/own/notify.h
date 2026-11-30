/*
 * notify.h: the notification center of Mac OS X 10.3 and later. A
 * process posts a notification by name, and other processes get it by
 * a check, a signal, a Mach message or a file descriptor.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published notify(3) documentation.
 */
#ifndef __NOTIFICATION_H__
#define __NOTIFICATION_H__

#include <sys/cdefs.h>
#include <stdint.h>
#include <mach/message.h>

/* The status codes of the notify functions. */
#define NOTIFY_STATUS_OK               0
#define NOTIFY_STATUS_INVALID_NAME     1
#define NOTIFY_STATUS_INVALID_TOKEN    2
#define NOTIFY_STATUS_INVALID_PORT     3
#define NOTIFY_STATUS_INVALID_FILE     4
#define NOTIFY_STATUS_INVALID_SIGNAL   5
#define NOTIFY_STATUS_INVALID_REQUEST  6
#define NOTIFY_STATUS_NOT_AUTHORIZED   7
#define NOTIFY_STATUS_FAILED           1000000

/* A flag for notify_register_mach_port and
   notify_register_file_descriptor: use the port or the descriptor that
   the caller gives. */
#define NOTIFY_REUSE 0x00000001

__BEGIN_DECLS

uint32_t notify_post(const char *name);
uint32_t notify_register_check(const char *name, int *out_token);
uint32_t notify_register_signal(const char *name, int sig, int *out_token);
uint32_t notify_register_mach_port(const char *name, mach_port_t *notify_port,
                                   int flags, int *out_token);
uint32_t notify_register_file_descriptor(const char *name, int *notify_fd,
                                         int flags, int *out_token);
uint32_t notify_check(int token, int *check);
uint32_t notify_cancel(int token);
uint32_t notify_set_state(int token, uint64_t state64);
uint32_t notify_get_state(int token, uint64_t *state64);

__END_DECLS

#endif /* __NOTIFICATION_H__ */
