/*
 * QTKitDefines.h: the definitions that the headers of QTKit share.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 *
 * QTKit is the Objective-C interface of QuickTime 7. Mac OS X 10.4 with
 * QuickTime 7 and Mac OS X 10.5 have it. The names marked 10.5 came with
 * QuickTime 7.2 and later; this SDK has them only in the sysroot of
 * 10.5 (MAC_OS_X_VERSION_MAX_ALLOWED >= 1050).
 */
#ifndef __QTKITDEFINES__
#define __QTKITDEFINES__

#include <AvailabilityMacros.h>

#ifdef __cplusplus
#define QTKIT_EXTERN extern "C"
#else
#define QTKIT_EXTERN extern
#endif

#endif
