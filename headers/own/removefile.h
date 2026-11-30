/*
 * removefile.h: remove files and directory trees, also with secure
 * overwrite, of Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published removefile(3) documentation.
 */
#ifndef __REMOVEFILE_H__
#define __REMOVEFILE_H__

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

__BEGIN_DECLS

struct _removefile_state;
typedef struct _removefile_state *removefile_state_t;
typedef uint32_t removefile_flags_t;

/* The flags of removefile. */
#define REMOVEFILE_RECURSIVE		(1<<0)
#define REMOVEFILE_KEEP_PARENT		(1<<1)
#define REMOVEFILE_SECURE_7_PASS	(1<<2)
#define REMOVEFILE_SECURE_35_PASS	(1<<3)
#define REMOVEFILE_SECURE_1_PASS	(1<<4)

/* The keys of removefile_state_get and removefile_state_set. */
#define REMOVEFILE_STATE_CONFIRM_CALLBACK	1
#define REMOVEFILE_STATE_CONFIRM_CONTEXT	2
#define REMOVEFILE_STATE_ERROR_CALLBACK		3
#define REMOVEFILE_STATE_ERROR_CONTEXT		4
#define REMOVEFILE_STATE_ERRNO			5
#define REMOVEFILE_STATE_STATUS_CALLBACK	6
#define REMOVEFILE_STATE_STATUS_CONTEXT		7

/* The values that a callback returns. */
#define REMOVEFILE_PROCEED	0
#define REMOVEFILE_SKIP		1
#define REMOVEFILE_STOP		2

typedef int (*removefile_callback_t)(removefile_state_t state,
    const char *path, void *context);

removefile_state_t removefile_state_alloc(void);
int	removefile_state_free(removefile_state_t state);
int	removefile_state_get(removefile_state_t state, uint32_t key, void *dst);
int	removefile_state_set(removefile_state_t state, uint32_t key, const void *value);

int	removefile(const char *path, removefile_state_t state,
	    removefile_flags_t flags);
int	removefile_cancel(removefile_state_t state);

__END_DECLS

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* __REMOVEFILE_H__ */
