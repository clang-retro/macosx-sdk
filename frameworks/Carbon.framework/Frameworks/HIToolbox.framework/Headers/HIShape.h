/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIShape*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HISHAPE__
#define __HISHAPE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/HIGeometry.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef const struct __HIShape *HIShapeRef;

typedef struct __HIShape *HIMutableShapeRef;

extern CFTypeID HIShapeGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIShapeRef HIShapeCreateEmpty(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern HIShapeRef HIShapeCreateWithQDRgn(RgnHandle inRgn) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIShapeRef HIShapeCreateWithRect(const HIRect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIShapeRef HIShapeCreateCopy(HIShapeRef inShape) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIShapeRef HIShapeCreateIntersection(HIShapeRef inShape1, HIShapeRef inShape2) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIShapeRef HIShapeCreateDifference(HIShapeRef inShape1, HIShapeRef inShape2) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIShapeRef HIShapeCreateUnion(HIShapeRef inShape1, HIShapeRef inShape2) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIShapeIsEmpty(HIShapeRef inShape) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIShapeIsRectangular(HIShapeRef inShape) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIShapeContainsPoint(HIShapeRef inShape, const HIPoint *inPoint) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIShapeIntersectsRect(HIShapeRef inShape, const HIRect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern HIRect * HIShapeGetBounds(HIShapeRef inShape, HIRect *outRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeGetAsQDRgn(HIShapeRef inShape, RgnHandle outRgn) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeReplacePathInCGContext(HIShapeRef inShape, CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeSetQDClip(HIShapeRef inShape, CGrafPtr inPort) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIMutableShapeRef HIShapeCreateMutable(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIMutableShapeRef HIShapeCreateMutableCopy(HIShapeRef inOrig) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeSetEmpty(HIMutableShapeRef inShape) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeIntersect(HIShapeRef inShape1, HIShapeRef inShape2, HIMutableShapeRef outResult) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeDifference(HIShapeRef inShape1, HIShapeRef inShape2, HIMutableShapeRef outResult) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeUnion(HIShapeRef inShape1, HIShapeRef inShape2, HIMutableShapeRef outResult) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIShapeOffset(HIMutableShapeRef inShape, float inDX, float inDY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HISHAPE__ */
