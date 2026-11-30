/*
 * execinfo.h: the call stack of the current thread (backtrace), of
 * Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published backtrace(3) documentation.
 */
#ifndef _EXECINFO_H_
#define _EXECINFO_H_

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

__BEGIN_DECLS

int	backtrace(void **, int);
char	**backtrace_symbols(void * const *, int);
void	backtrace_symbols_fd(void * const *, int, int);

__END_DECLS

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _EXECINFO_H_ */
