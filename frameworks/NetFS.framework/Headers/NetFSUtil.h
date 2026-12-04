/*
 * NetFSUtil.h: the utility functions of the NetFS framework (Mac OS X
 * 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published NetFS documentation.
 */
#ifndef _NETFSUTIL_H_
#define _NETFSUTIL_H_

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return a UTF-8 C string copy of the string. Release it with free. */
char *NetFSCFStringtoCString(CFStringRef);
#endif

#ifdef __cplusplus
}
#endif

#endif /* _NETFSUTIL_H_ */
