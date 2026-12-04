/*
 * FullPOSIXPath.h: get the POSIX path of an FSSpec.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __FULLPOSIXPATH__
#define __FULLPOSIXPATH__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Gets the full POSIX path of the item that an FSSpec identifies. */
extern OSErr FSpGetFullPOSIXPath(const FSSpec *inSpec, char **outFullPath);

#ifdef __cplusplus
}
#endif

#endif /* __FULLPOSIXPATH__ */
