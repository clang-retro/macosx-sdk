/*
 * copyfile.h: copy a file with its data, metadata, extended attributes
 * and access control list, of Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published copyfile(3) documentation.
 */
#ifndef _COPYFILE_H_
#define _COPYFILE_H_

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

__BEGIN_DECLS

struct _copyfile_state;
typedef struct _copyfile_state *copyfile_state_t;
typedef uint32_t copyfile_flags_t;

int		copyfile(const char *from, const char *to,
		    copyfile_state_t state, copyfile_flags_t flags);
int		fcopyfile(int from_fd, int to_fd,
		    copyfile_state_t state, copyfile_flags_t flags);

copyfile_state_t copyfile_state_alloc(void);
int		copyfile_state_free(copyfile_state_t state);
int		copyfile_state_get(copyfile_state_t state, uint32_t flag, void *dst);
int		copyfile_state_set(copyfile_state_t state, uint32_t flag, const void *src);

/* The keys of copyfile_state_get and copyfile_state_set. */
#define COPYFILE_STATE_SRC_FD		1
#define COPYFILE_STATE_SRC_FILENAME	2
#define COPYFILE_STATE_DST_FD		3
#define COPYFILE_STATE_DST_FILENAME	4
#define COPYFILE_STATE_QUARANTINE	5

/* The flags: what to copy. */
#define COPYFILE_ACL		(1<<0)
#define COPYFILE_STAT		(1<<1)
#define COPYFILE_XATTR		(1<<2)
#define COPYFILE_DATA		(1<<3)

#define COPYFILE_SECURITY	(COPYFILE_STAT | COPYFILE_ACL)
#define COPYFILE_METADATA	(COPYFILE_SECURITY | COPYFILE_XATTR)
#define COPYFILE_ALL		(COPYFILE_METADATA | COPYFILE_DATA)

/* The flags: how to copy. */
#define COPYFILE_CHECK		(1<<16)
#define COPYFILE_EXCL		(1<<17)
#define COPYFILE_NOFOLLOW_SRC	(1<<18)
#define COPYFILE_NOFOLLOW_DST	(1<<19)
#define COPYFILE_MOVE		(1<<20)
#define COPYFILE_UNLINK		(1<<21)
#define COPYFILE_NOFOLLOW	(COPYFILE_NOFOLLOW_SRC | COPYFILE_NOFOLLOW_DST)

#define COPYFILE_PACK		(1<<22)
#define COPYFILE_UNPACK		(1<<23)

#define COPYFILE_VERBOSE	(1<<30)

__END_DECLS

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _COPYFILE_H_ */
