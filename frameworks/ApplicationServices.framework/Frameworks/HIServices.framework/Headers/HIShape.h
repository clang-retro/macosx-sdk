/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/HIShape*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HISHAPE__
#define __HISHAPE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <QD/Quickdraw.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef CGPoint HIPoint;

typedef CGSize HISize;

typedef CGRect HIRect;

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

extern HIShapeRef HIShapeCreateXor(HIShapeRef inShape1, HIShapeRef inShape2) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HIMutableShapeRef HIShapeCreateMutableWithRect(const HIRect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIShapeSetWithShape(HIMutableShapeRef inDestShape, HIShapeRef inSrcShape) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIShapeXor(HIShapeRef inShape1, HIShapeRef inShape2, HIMutableShapeRef outResult) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIShapeInset(HIMutableShapeRef inShape, CGFloat inDX, CGFloat inDY) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIShapeUnionWithRect(HIMutableShapeRef inShape, const HIRect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    kHIShapeEnumerateInit = 1,
    kHIShapeEnumerateRect = 2,
    kHIShapeEnumerateTerminate = 3,
};

enum {
    kHIShapeParseFromTop = 0,
    kHIShapeParseFromBottom = 1 << 0,
    kHIShapeParseFromLeft = 0,
    kHIShapeParseFromRight = 1 << 1,
    kHIShapeParseFromTopLeft = 0,
    kHIShapeParseFromBottomRight = kHIShapeParseFromBottom | kHIShapeParseFromRight,
};

typedef OSStatus (*HIShapeEnumerateProcPtr)(int inMessage, HIShapeRef inShape, const CGRect *inRect, void *inRefcon);

extern OSStatus HIShapeEnumerate(HIShapeRef inShape, OptionBits inOptions, HIShapeEnumerateProcPtr inProc, void *inRefcon) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HISHAPE__ */
