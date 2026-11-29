/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ATS/ATSLayoutTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSLAYOUTTYPES__
#define __ATSLAYOUTTYPES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSTypes.h>
#include <ATS/SFNTLayoutTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ATSLayoutRecord ATSLayoutRecord;
typedef struct ATSTrapezoid ATSTrapezoid;
typedef struct ATSJustWidthDeltaEntryOverride ATSJustWidthDeltaEntryOverride;
typedef struct ATSULayoutOperationOverrideSpecifier ATSULayoutOperationOverrideSpecifier;

enum {
    kATSUseGlyphAdvance = 2147483647,
    kATSUseLineHeight = 2147483647,
};
#define kATSNoTracking 0x80000000U

typedef UInt32 ATSLineLayoutOptions;

enum {
    kATSLineNoLayoutOptions = 0,
    kATSLineIsDisplayOnly = 1,
    kATSLineHasNoHangers = 2,
    kATSLineHasNoOpticalAlignment = 4,
    kATSLineKeepSpacesOutOfMargin = 8,
    kATSLineNoSpecialJustification = 16,
    kATSLineLastNoJustification = 32,
    kATSLineFractDisable = 64,
    kATSLineImposeNoAngleForEnds = 128,
    kATSLineFillOutToWidth = 256,
    kATSLineTabAdjustEnabled = 512,
    kATSLineIgnoreFontLeading = 1024,
    kATSLineApplyAntiAliasing = 2048,
    kATSLineNoAntiAliasing = 4096,
    kATSLineDisableNegativeJustification = 8192,
    kATSLineDisableAutoAdjustDisplayPos = 16384,
    kATSLineUseQDRendering = 32768,
    kATSLineDisableAllJustification = 65536,
    kATSLineDisableAllGlyphMorphing = 131072,
    kATSLineDisableAllKerningAdjustments = 262144,
    kATSLineDisableAllBaselineAdjustments = 524288,
    kATSLineDisableAllTrackingAdjustments = 1048576,
    kATSLineDisableAllLayoutOperations = 2031616,
    kATSLineUseDeviceMetrics = 16777216,
    kATSLineBreakToNearestCharacter = 33554432,
};
#define kATSLineAppleReserved 0xFCE00000U

typedef UInt32 ATSStyleRenderingOptions;

enum {
    kATSStyleNoOptions = 0,
    kATSStyleNoHinting = 1,
    kATSStyleApplyAntiAliasing = 2,
    kATSStyleNoAntiAliasing = 4,
    kATSStyleApplyHints = 0,
};
#define kATSStyleAppleReserved 0xFFFFFFF8U

typedef UInt32 ATSGlyphInfoFlags;

enum {
    kATSGlyphInfoAppleReserved = 536608744,
    kATSGlyphInfoIsLTHanger = 1073741824,
    kATSGlyphInfoIsRBHanger = 536870912,
    kATSGlyphInfoTerminatorGlyph = 524288,
    kATSGlyphInfoIsWhiteSpace = 262144,
    kATSGlyphInfoHasImposedWidth = 16,
    kATSGlyphInfoByteSizeMask = 7,
};
#define kATSGlyphInfoIsAttachment 0x80000000U

struct ATSLayoutRecord {
    ATSGlyphRef glyphID;
    ATSGlyphInfoFlags flags;
    ByteCount originalOffset;
    Fixed realPos;
};

struct ATSTrapezoid {
    FixedPoint upperLeft;
    FixedPoint upperRight;
    FixedPoint lowerRight;
    FixedPoint lowerLeft;
};

struct ATSJustWidthDeltaEntryOverride {
    Fixed beforeGrowLimit;
    Fixed beforeShrinkLimit;
    Fixed afterGrowLimit;
    Fixed afterShrinkLimit;
    JustificationFlags growFlags;
    JustificationFlags shrinkFlags;
};

typedef ATSJustWidthDeltaEntryOverride ATSJustPriorityWidthDeltaOverrides[4];

typedef struct ATSGlyphVector *ATSULineRef;

typedef UInt32 ATSULayoutOperationSelector;

enum {
    kATSULayoutOperationNone = 0,
    kATSULayoutOperationJustification = 1,
    kATSULayoutOperationMorph = 2,
    kATSULayoutOperationKerningAdjustment = 4,
    kATSULayoutOperationBaselineAdjustment = 8,
    kATSULayoutOperationTrackingAdjustment = 16,
    kATSULayoutOperationPostLayoutAdjustment = 32,
};
#define kATSULayoutOperationAppleReserved 0xFFFFFFC0U

typedef UInt32 ATSULayoutOperationCallbackStatus;

enum {
    kATSULayoutOperationCallbackStatusHandled = 0,
    kATSULayoutOperationCallbackStatusContinue = 1,
};

typedef OSStatus (*ATSUDirectLayoutOperationOverrideProcPtr)(ATSULayoutOperationSelector iCurrentOperation, ATSULineRef iLineRef, UInt32 iRefCon, void *iOperationCallbackParameterPtr, ATSULayoutOperationCallbackStatus *oCallbackStatus);
typedef ATSUDirectLayoutOperationOverrideProcPtr ATSUDirectLayoutOperationOverrideUPP;
extern ATSUDirectLayoutOperationOverrideUPP NewATSUDirectLayoutOperationOverrideUPP(ATSUDirectLayoutOperationOverrideProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeATSUDirectLayoutOperationOverrideUPP(ATSUDirectLayoutOperationOverrideUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus InvokeATSUDirectLayoutOperationOverrideUPP(ATSULayoutOperationSelector iCurrentOperation, ATSULineRef iLineRef, UInt32 iRefCon, void *iOperationCallbackParameterPtr, ATSULayoutOperationCallbackStatus *oCallbackStatus, ATSUDirectLayoutOperationOverrideUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

struct ATSULayoutOperationOverrideSpecifier {
    ATSULayoutOperationSelector operationSelector;
    ATSUDirectLayoutOperationOverrideUPP overrideUPP;
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSLAYOUTTYPES__ */
