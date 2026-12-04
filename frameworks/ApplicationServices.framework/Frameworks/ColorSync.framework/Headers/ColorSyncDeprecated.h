/*
 * ColorSyncDeprecated.h: color world functions of the old ColorSync Manager that Mac OS X 10.6
 * added. Mac OS X 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * ColorSync Manager documentation.
 */
#ifndef COLORSYNC_COLORSYNCDEPRECATED_H_
#define COLORSYNC_COLORSYNCDEPRECATED_H_

#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>
#include <ColorSync/CMApplication.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return the signature of the CMM of the color world CW. */
UInt32 CWGetCMMSignature(CMWorldRef cw) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#if !__LP64__
/* Set the preferred CMM to the CMM with the signature CMMTYPE. Only for 32-bit code. */
CMError CMSetPreferredCMM(OSType cmmType) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

/* Set the property KEY of the color world CW to VALUE. */
void CWColorWorldSetProperty(CMWorldRef cw, CFStringRef key, CFTypeRef value) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the property KEY of the color world CW, or NULL. */
const void *CWColorWorldGetProperty(CMWorldRef cw, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
