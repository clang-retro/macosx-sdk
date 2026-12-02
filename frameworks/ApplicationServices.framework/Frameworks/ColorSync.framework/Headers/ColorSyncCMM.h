/*
 * ColorSyncCMM.h: color management modules. Mac OS X 10.7 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * ColorSync Manager documentation.
 */
#ifndef COLORSYNC_COLORSYNCCMM_H_
#define COLORSYNC_COLORSYNCCMM_H_

#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The names of the entry points of a color management module (CMM). */
extern const CFStringRef kCMMInitializeLinkProfileProcName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCMMInitializeTransformProcName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCMMApplyTransformProcName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCMMCreateTransformPropertyProcName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A color management module. */
typedef struct ColorSyncCMM *ColorSyncCMMRef;

/* The function that ColorSyncIterateInstalledCMMs calls for each CMM. Return false to stop. */
typedef bool (*ColorSyncCMMIterateCallback)(ColorSyncCMMRef cmm, void *userInfo);

/* Return the Core Foundation type identifier of ColorSyncCMMRef. */
CFTypeID ColorSyncCMMGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a CMM from the bundle CMMBUNDLE. */
ColorSyncCMMRef ColorSyncCMMCreate(CFBundleRef cmmBundle) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the bundle of CMM, or NULL for the built-in CMM. */
CFBundleRef ColorSyncCMMGetBundle(ColorSyncCMMRef cmm) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the localized name of CMM. */
CFStringRef ColorSyncCMMCopyLocalizedName(ColorSyncCMMRef cmm) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the identifier of CMM. */
CFStringRef ColorSyncCMMCopyCMMIdentifier(ColorSyncCMMRef cmm) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Call CALLBACK for each installed CMM. */
void ColorSyncIterateInstalledCMMs(ColorSyncCMMIterateCallback callBack, void *userInfo) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#endif

#ifdef __cplusplus
}
#endif

#endif
