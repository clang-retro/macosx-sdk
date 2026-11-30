/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ATS/ATSTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSTYPES__
#define __ATSTYPES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FMFontFamilyInstance FMFontFamilyInstance;
typedef struct FMFontFamilyIterator FMFontFamilyIterator;
typedef struct FMFontIterator FMFontIterator;
typedef struct FMFontFamilyInstanceIterator FMFontFamilyInstanceIterator;
typedef struct FMFontDirectoryFilter FMFontDirectoryFilter;
typedef struct FMFilter FMFilter;
typedef struct ATSFontMetrics ATSFontMetrics;
typedef struct ATSUCurvePath ATSUCurvePath;
typedef struct ATSUCurvePaths ATSUCurvePaths;
typedef struct ATSGlyphIdealMetrics ATSGlyphIdealMetrics;
typedef struct ATSGlyphScreenMetrics ATSGlyphScreenMetrics;

typedef UInt32 FMGeneration;

typedef SInt16 FMFontFamily;

typedef SInt16 FMFontStyle;

typedef SInt16 FMFontSize;

typedef UInt32 FMFont;

struct FMFontFamilyInstance {
    FMFontFamily fontFamily;
    FMFontStyle fontStyle;
};

struct FMFontFamilyIterator {
    UInt32 reserved[16];
};

struct FMFontIterator {
    UInt32 reserved[16];
};

struct FMFontFamilyInstanceIterator {
    UInt32 reserved[16];
};

enum {
    kInvalidGeneration = 0,
    kInvalidFontFamily = -1,
    kInvalidFont = 0,
};

enum {
    kFMCurrentFilterFormat = 0,
};

typedef UInt32 FMFilterSelector;

enum {
    kFMFontTechnologyFilterSelector = 1,
    kFMFontContainerFilterSelector = 2,
    kFMGenerationFilterSelector = 3,
    kFMFontFamilyCallbackFilterSelector = 4,
    kFMFontCallbackFilterSelector = 5,
    kFMFontDirectoryFilterSelector = 6,
};

enum {
    kFMTrueTypeFontTechnology = 'true',
    kFMPostScriptFontTechnology = 'typ1',
};

typedef OSStatus (*FMFontFamilyCallbackFilterProcPtr)(FMFontFamily iFontFamily, void *iRefCon);
typedef FMFontFamilyCallbackFilterProcPtr FMFontFamilyCallbackFilterUPP;
extern FMFontFamilyCallbackFilterUPP NewFMFontFamilyCallbackFilterUPP(FMFontFamilyCallbackFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeFMFontFamilyCallbackFilterUPP(FMFontFamilyCallbackFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeFMFontFamilyCallbackFilterUPP(FMFontFamily iFontFamily, void *iRefCon, FMFontFamilyCallbackFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*FMFontCallbackFilterProcPtr)(FMFont iFont, void *iRefCon);
typedef FMFontCallbackFilterProcPtr FMFontCallbackFilterUPP;
extern FMFontCallbackFilterUPP NewFMFontCallbackFilterUPP(FMFontCallbackFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeFMFontCallbackFilterUPP(FMFontCallbackFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeFMFontCallbackFilterUPP(FMFont iFont, void *iRefCon, FMFontCallbackFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct FMFontDirectoryFilter {
    SInt16 fontFolderDomain;
    UInt32 reserved[2];
};

struct FMFilter {
    UInt32 format;
    FMFilterSelector selector;
    union {
        FourCharCode fontTechnologyFilter;
        FSSpec fontContainerFilter;
        FMGeneration generationFilter;
        FMFontFamilyCallbackFilterUPP fontFamilyCallbackFilter;
        FMFontCallbackFilterUPP fontCallbackFilter;
        FMFontDirectoryFilter fontDirectoryFilter;
    } filter;
};

typedef OptionBits ATSOptionFlags;

typedef UInt32 ATSGeneration;

typedef UInt32 ATSFontContainerRef;

typedef UInt32 ATSFontFamilyRef;

typedef UInt32 ATSFontRef;

typedef UInt16 ATSGlyphRef;

typedef Float32 ATSFontSize;

enum {
    kATSGenerationUnspecified = 0,
    kATSFontContainerRefUnspecified = 0,
    kATSFontFamilyRefUnspecified = 0,
    kATSFontRefUnspecified = 0,
};

struct ATSFontMetrics {
    UInt32 version;
#if __LP64__
    CGFloat ascent;
#else
    Float32 ascent;
#endif
#if __LP64__
    CGFloat descent;
#else
    Float32 descent;
#endif
#if __LP64__
    CGFloat leading;
#else
    Float32 leading;
#endif
#if __LP64__
    CGFloat avgAdvanceWidth;
#else
    Float32 avgAdvanceWidth;
#endif
#if __LP64__
    CGFloat maxAdvanceWidth;
#else
    Float32 maxAdvanceWidth;
#endif
#if __LP64__
    CGFloat minLeftSideBearing;
#else
    Float32 minLeftSideBearing;
#endif
#if __LP64__
    CGFloat minRightSideBearing;
#else
    Float32 minRightSideBearing;
#endif
#if __LP64__
    CGFloat stemWidth;
#else
    Float32 stemWidth;
#endif
#if __LP64__
    CGFloat stemHeight;
#else
    Float32 stemHeight;
#endif
#if __LP64__
    CGFloat capHeight;
#else
    Float32 capHeight;
#endif
#if __LP64__
    CGFloat xHeight;
#else
    Float32 xHeight;
#endif
#if __LP64__
    CGFloat italicAngle;
#else
    Float32 italicAngle;
#endif
#if __LP64__
    CGFloat underlinePosition;
#else
    Float32 underlinePosition;
#endif
#if __LP64__
    CGFloat underlineThickness;
#else
    Float32 underlineThickness;
#endif
};

enum {
    kATSItalicQDSkew = (1 << 16) / 4,
    kATSBoldQDStretch = (1 << 16) * 3 / 2,
    kATSRadiansFactor = 1144,
};

typedef UInt16 ATSCurveType;

enum {
    kATSCubicCurveType = 1,
    kATSQuadCurveType = 2,
    kATSOtherCurveType = 3,
};

enum {
    kATSDeletedGlyphcode = 65535,
};

struct ATSUCurvePath {
    UInt32 vectors;
    UInt32 controlBits[1];
#if __LP64__
    CGPoint vector[1];
#else
    Float32Point vector[1];
#endif
};

struct ATSUCurvePaths {
    UInt32 contours;
    ATSUCurvePath contour[1];
};

struct ATSGlyphIdealMetrics {
#if __LP64__
    CGPoint advance;
#else
    Float32Point advance;
#endif
#if __LP64__
    CGPoint sideBearing;
#else
    Float32Point sideBearing;
#endif
#if __LP64__
    CGPoint otherSideBearing;
#else
    Float32Point otherSideBearing;
#endif
};

struct ATSGlyphScreenMetrics {
#if __LP64__
    CGPoint deviceAdvance;
#else
    Float32Point deviceAdvance;
#endif
#if __LP64__
    CGPoint topLeft;
#else
    Float32Point topLeft;
#endif
    UInt32 height;
    UInt32 width;
#if __LP64__
    CGPoint sideBearing;
#else
    Float32Point sideBearing;
#endif
#if __LP64__
    CGPoint otherSideBearing;
#else
    Float32Point otherSideBearing;
#endif
};

typedef ATSGlyphRef GlyphID;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSTYPES__ */
