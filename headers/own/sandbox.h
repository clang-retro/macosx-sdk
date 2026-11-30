/*
 * sandbox.h: put the current process in a sandbox with a named
 * profile, of Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published sandbox_init(3) documentation.
 */
#ifndef _SANDBOX_H_
#define _SANDBOX_H_

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

__BEGIN_DECLS

/* The flag of sandbox_init: the profile is one of the names below. */
#define SANDBOX_NAMED	0x0001

/* The named profiles. */
extern const char kSBXProfileNoInternet[];
extern const char kSBXProfileNoNetwork[];
extern const char kSBXProfileNoWrite[];
extern const char kSBXProfileNoWriteExceptTemporary[];
extern const char kSBXProfilePureComputation[];

int	sandbox_init(const char *profile, uint64_t flags, char **errorbuf);
void	sandbox_free_error(char *errorbuf);

__END_DECLS

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _SANDBOX_H_ */
