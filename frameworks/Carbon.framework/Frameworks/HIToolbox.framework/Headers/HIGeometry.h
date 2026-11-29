/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIGeometry*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HIGEOMETRY__
#define __HIGEOMETRY__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef CGPoint HIPoint;

typedef CGSize HISize;

typedef CGRect HIRect;

typedef UInt32 HICoordinateSpace;

enum {
    kHICoordSpace72DPIGlobal = 1,
    kHICoordSpaceScreenPixel = 2,
    kHICoordSpaceWindow = 3,
    kHICoordSpaceView = 4,
};

extern void HIPointConvert(HIPoint *ioPoint, HICoordinateSpace inSourceSpace, void *inSourceObject, HICoordinateSpace inDestinationSpace, void *inDestinationObject) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void HIRectConvert(HIRect *ioRect, HICoordinateSpace inSourceSpace, void *inSourceObject, HICoordinateSpace inDestinationSpace, void *inDestinationObject) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void HISizeConvert(HISize *ioSize, HICoordinateSpace inSourceSpace, void *inSourceObject, HICoordinateSpace inDestinationSpace, void *inDestinationObject) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern float HIGetScaleFactor(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HIGEOMETRY__ */
