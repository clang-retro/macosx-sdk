/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/QDPictToCGContext*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __QDPICTTOCGCONTEXT__
#define __QDPICTTOCGCONTEXT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreGraphics/CoreGraphics.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct QDPict *QDPictRef;

extern QDPictRef QDPictCreateWithProvider(CGDataProviderRef provider) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern QDPictRef QDPictCreateWithURL(CFURLRef url) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern QDPictRef QDPictRetain(QDPictRef pictRef) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void QDPictRelease(QDPictRef pictRef) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern CGRect QDPictGetBounds(QDPictRef pictRef) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void QDPictGetResolution(QDPictRef pictRef, float *xRes, float *yRes) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus QDPictDrawToCGContext(CGContextRef ctx, CGRect rect, QDPictRef pictRef) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QDPICTTOCGCONTEXT__ */
