/*
 * Availability.h: the version numbers of Mac OS X and iPhone OS, and the
 * availability macros of the Mac OS X 10.8 C library and frameworks.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * A declaration with __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_...)
 * is available from Mac OS X 10.7. When the deployment target
 * (__MAC_OS_X_VERSION_MIN_REQUIRED) is earlier, the symbol is a weak
 * import. When the SDK version (__MAC_OS_X_VERSION_MAX_ALLOWED) is
 * earlier, the declaration is unavailable. The iPhone OS version has no
 * effect on Mac OS X.
 */
#ifndef __AVAILABILITY__
#define __AVAILABILITY__

#define __MAC_10_0      1000
#define __MAC_10_1      1010
#define __MAC_10_2      1020
#define __MAC_10_3      1030
#define __MAC_10_4      1040
#define __MAC_10_5      1050
#define __MAC_10_6      1060
#define __MAC_10_7      1070
#define __MAC_10_8      1080
#define __MAC_NA        9999

#define __IPHONE_2_0     20000
#define __IPHONE_2_1     20100
#define __IPHONE_2_2     20200
#define __IPHONE_3_0     30000
#define __IPHONE_3_1     30100
#define __IPHONE_3_2     30200
#define __IPHONE_4_0     40000
#define __IPHONE_4_1     40100
#define __IPHONE_4_2     40200
#define __IPHONE_4_3     40300
#define __IPHONE_5_0     50000
#define __IPHONE_5_1     50100
#define __IPHONE_6_0     60000
#define __IPHONE_NA      99999

#include <AvailabilityInternal.h>

#define __OSX_AVAILABLE_STARTING(_osx, _ios) __AVAILABILITY_INTERNAL##_osx
#define __OSX_AVAILABLE_BUT_DEPRECATED(_osxIntro, _osxDep, _iosIntro, _iosDep) \
	__AVAILABILITY_INTERNAL##_osxIntro##_DEP##_osxDep

#endif /* __AVAILABILITY__ */
