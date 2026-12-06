/*
 * CFUtilities.h: the utility functions of Core Foundation. Mac OS X
 * 10.8 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Foundation documentation.
 */
#if !defined(__COREFOUNDATION_CFUTILITIES__)
#define __COREFOUNDATION_CFUTILITIES__ 1

#include <CoreFoundation/CFBase.h>
#include <CoreFoundation/CFURL.h>

CF_EXTERN_C_BEGIN

/* Return the URL of the home folder of the current user. */
CF_EXPORT CFURLRef CFCopyHomeDirectoryURL(void) __OSX_AVAILABLE_STARTING(__MAC_10_8, __IPHONE_5_0);

CF_EXTERN_C_END

#endif /* ! __COREFOUNDATION_CFUTILITIES__ */
