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
    Float32 ascent;
    Float32 descent;
    Float32 leading;
    Float32 avgAdvanceWidth;
    Float32 maxAdvanceWidth;
    Float32 minLeftSideBearing;
    Float32 minRightSideBearing;
    Float32 stemWidth;
    Float32 stemHeight;
    Float32 capHeight;
    Float32 xHeight;
    Float32 italicAngle;
    Float32 underlinePosition;
    Float32 underlineThickness;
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
    Float32Point vector[1];
};

struct ATSUCurvePaths {
    UInt32 contours;
    ATSUCurvePath contour[1];
};

struct ATSGlyphIdealMetrics {
    Float32Point advance;
    Float32Point sideBearing;
    Float32Point otherSideBearing;
};

struct ATSGlyphScreenMetrics {
    Float32Point deviceAdvance;
    Float32Point topLeft;
    UInt32 height;
    UInt32 width;
    Float32Point sideBearing;
    Float32Point otherSideBearing;
};

typedef ATSGlyphRef GlyphID;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSTYPES__ */
