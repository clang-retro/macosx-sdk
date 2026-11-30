/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/ATSUnicodeTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSUNICODETYPES__
#define __ATSUNICODETYPES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSLayoutTypes.h>
#include <ATS/ATSTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ATSUAttributeInfo ATSUAttributeInfo;
typedef struct ATSUCaret ATSUCaret;
typedef struct ATSUTab ATSUTab;
typedef struct ATSURGBAlphaColor ATSURGBAlphaColor;
typedef struct ATSUGlyphSelector ATSUGlyphSelector;
typedef struct ATSUGlyphInfo ATSUGlyphInfo;
typedef struct ATSUGlyphInfoArray ATSUGlyphInfoArray;
typedef union ATSUBackgroundData ATSUBackgroundData;
typedef struct ATSUUnhighlightData ATSUUnhighlightData;
typedef struct ATSUStyleRunInfo ATSUStyleRunInfo;

typedef struct OpaqueATSUTextLayout *ATSUTextLayout;

typedef struct OpaqueATSUStyle *ATSUStyle;

typedef struct OpaqueATSUFontFallbacks *ATSUFontFallbacks;

typedef Fixed ATSUTextMeasurement;

typedef FMFont ATSUFontID;

typedef UInt16 ATSUFontFeatureType;

typedef UInt16 ATSUFontFeatureSelector;

typedef FourCharCode ATSUFontVariationAxis;

typedef Fixed ATSUFontVariationValue;

typedef UInt32 ATSUAttributeTag;

typedef void *ATSUAttributeValuePtr;

typedef const void *ConstATSUAttributeValuePtr;

enum {
    kATSULineWidthTag = 1,
    kATSULineRotationTag = 2,
    kATSULineDirectionTag = 3,
    kATSULineJustificationFactorTag = 4,
    kATSULineFlushFactorTag = 5,
    kATSULineBaselineValuesTag = 6,
    kATSULineLayoutOptionsTag = 7,
    kATSULineAscentTag = 8,
    kATSULineDescentTag = 9,
    kATSULineLangRegionTag = 10,
    kATSULineTextLocatorTag = 11,
    kATSULineTruncationTag = 12,
    kATSULineFontFallbacksTag = 13,
    kATSULineDecimalTabCharacterTag = 14,
    kATSULayoutOperationOverrideTag = 15,
    kATSULineHighlightCGColorTag = 17,
    kATSUMaxLineTag = 18,
    kATSULineLanguageTag = 10,
    kATSUCGContextTag = 32767,
    kATSUQDBoldfaceTag = 256,
    kATSUQDItalicTag = 257,
    kATSUQDUnderlineTag = 258,
    kATSUQDCondensedTag = 259,
    kATSUQDExtendedTag = 260,
    kATSUFontTag = 261,
    kATSUSizeTag = 262,
    kATSUColorTag = 263,
    kATSULangRegionTag = 264,
    kATSUVerticalCharacterTag = 265,
    kATSUImposeWidthTag = 266,
    kATSUBeforeWithStreamShiftTag = 267,
    kATSUAfterWithStreamShiftTag = 268,
    kATSUCrossStreamShiftTag = 269,
    kATSUTrackingTag = 270,
    kATSUHangingInhibitFactorTag = 271,
    kATSUKerningInhibitFactorTag = 272,
    kATSUDecompositionFactorTag = 273,
    kATSUBaselineClassTag = 274,
    kATSUPriorityJustOverrideTag = 275,
    kATSUNoLigatureSplitTag = 276,
    kATSUNoCaretAngleTag = 277,
    kATSUSuppressCrossKerningTag = 278,
    kATSUNoOpticalAlignmentTag = 279,
    kATSUForceHangingTag = 280,
    kATSUNoSpecialJustificationTag = 281,
    kATSUStyleTextLocatorTag = 282,
    kATSUStyleRenderingOptionsTag = 283,
    kATSUAscentTag = 284,
    kATSUDescentTag = 285,
    kATSULeadingTag = 286,
    kATSUGlyphSelectorTag = 287,
    kATSURGBAlphaColorTag = 288,
    kATSUFontMatrixTag = 289,
    kATSUStyleUnderlineCountOptionTag = 290,
    kATSUStyleUnderlineColorOptionTag = 291,
    kATSUStyleStrikeThroughTag = 292,
    kATSUStyleStrikeThroughCountOptionTag = 293,
    kATSUStyleStrikeThroughColorOptionTag = 294,
    kATSUStyleDropShadowTag = 295,
    kATSUStyleDropShadowBlurOptionTag = 296,
    kATSUStyleDropShadowOffsetOptionTag = 297,
    kATSUStyleDropShadowColorOptionTag = 298,
    kATSUMaxStyleTag = 299,
    kATSULanguageTag = 264,
    kATSUMaxATSUITagValue = 65535,
};

typedef UInt16 ATSUStyleLineCountType;

enum {
    kATSUStyleSingleLineCount = 1,
    kATSUStyleDoubleLineCount = 2,
};

struct ATSUAttributeInfo {
    ATSUAttributeTag fTag;
    ByteCount fValueSize;
};

struct ATSUCaret {
    Fixed fX;
    Fixed fY;
    Fixed fDeltaX;
    Fixed fDeltaY;
};

typedef UInt16 ATSUCursorMovementType;

enum {
    kATSUByCharacter = 0,
    kATSUByTypographicCluster = 1,
    kATSUByWord = 2,
    kATSUByCharacterCluster = 3,
    kATSUByCluster = 1,
};

typedef UInt32 ATSULineTruncation;

enum {
    kATSUTruncateNone = 0,
    kATSUTruncateStart = 1,
    kATSUTruncateEnd = 2,
    kATSUTruncateMiddle = 3,
    kATSUTruncateSpecificationMask = 7,
    kATSUTruncFeatNoSquishing = 8,
};

typedef UInt16 ATSUVerticalCharacterType;

enum {
    kATSUStronglyHorizontal = 0,
    kATSUStronglyVertical = 1,
};

typedef UInt16 ATSUStyleComparison;

enum {
    kATSUStyleUnequal = 0,
    kATSUStyleContains = 1,
    kATSUStyleEquals = 2,
    kATSUStyleContainedBy = 3,
};

typedef UInt16 ATSUFontFallbackMethod;

enum {
    kATSUDefaultFontFallbacks = 0,
    kATSULastResortOnlyFallback = 1,
    kATSUSequentialFallbacksPreferred = 2,
    kATSUSequentialFallbacksExclusive = 3,
};

typedef UInt16 ATSUTabType;

enum {
    kATSULeftTab = 0,
    kATSUCenterTab = 1,
    kATSURightTab = 2,
    kATSUDecimalTab = 3,
    kATSUNumberTabTypes = 4,
};

struct ATSUTab {
    ATSUTextMeasurement tabPosition;
    ATSUTabType tabType;
};

struct ATSURGBAlphaColor {
    float red;
    float green;
    float blue;
    float alpha;
};

typedef UInt16 GlyphCollection;

enum {
    kGlyphCollectionGID = 0,
    kGlyphCollectionAdobeCNS1 = 1,
    kGlyphCollectionAdobeGB1 = 2,
    kGlyphCollectionAdobeJapan1 = 3,
    kGlyphCollectionAdobeJapan2 = 4,
    kGlyphCollectionAdobeKorea1 = 5,
    kGlyphCollectionUnspecified = 255,
};

struct ATSUGlyphSelector {
    GlyphCollection collection;
    GlyphID glyphID;
};

struct ATSUGlyphInfo {
    GlyphID glyphID;
    UInt16 reserved;
    UInt32 layoutFlags;
#if __LP64__
    UniCharArrayOffset charIndex;
#else
    UniCharArrayOffset charIndex;
#endif
    ATSUStyle style;
    Float32 deltaY;
    Float32 idealX;
    SInt16 screenX;
    SInt16 caretX;
};

struct ATSUGlyphInfoArray {
    ATSUTextLayout layout;
    ItemCount numGlyphs;
    ATSUGlyphInfo glyphs[1];
};

typedef UInt32 ATSUHighlightMethod;

enum {
    kInvertHighlighting = 0,
    kRedrawHighlighting = 1,
};

typedef UInt32 ATSUBackgroundDataType;

enum {
    kATSUBackgroundColor = 0,
    kATSUBackgroundCallback = 1,
};

typedef ATSURGBAlphaColor ATSUBackgroundColor;

typedef Boolean (*RedrawBackgroundProcPtr)(ATSUTextLayout iLayout, UniCharArrayOffset iTextOffset, UniCharCount iTextLength, ATSTrapezoid iUnhighlightArea[], ItemCount iTrapezoidCount);
typedef RedrawBackgroundProcPtr RedrawBackgroundUPP;
extern RedrawBackgroundUPP NewRedrawBackgroundUPP(RedrawBackgroundProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeRedrawBackgroundUPP(RedrawBackgroundUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeRedrawBackgroundUPP(ATSUTextLayout iLayout, UniCharArrayOffset iTextOffset, UniCharCount iTextLength, ATSTrapezoid iUnhighlightArea[], ItemCount iTrapezoidCount, RedrawBackgroundUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

union ATSUBackgroundData {
    ATSUBackgroundColor backgroundColor;
    RedrawBackgroundUPP backgroundUPP;
};

struct ATSUUnhighlightData {
    ATSUBackgroundDataType dataType;
    ATSUBackgroundData unhighlightData;
};

enum {
    kATSULeftToRightBaseDirection = 0,
    kATSURightToLeftBaseDirection = 1,
};

enum {
    kATSUStartAlignment = 0,
    kATSUEndAlignment = 1073741824,
    kATSUCenterAlignment = 536870912,
    kATSUNoJustification = 0,
    kATSUFullJustification = 1073741824,
};

enum {
    kATSUInvalidFontID = 0,
};

enum {
    kATSUUseLineControlWidth = 2147483647,
};

enum {
    kATSUNoSelector = 65535,
};

#define kATSUUseGrafPortPenLoc 0xFFFFFFFFU
#define kATSUClearAll 0xFFFFFFFFU

#define kATSUFromTextBeginning 0xFFFFFFFFU
#define kATSUToTextEnd 0xFFFFFFFFU
#define kATSUFromPreviousLayout 0xFFFFFFFEU
#define kATSUFromFollowingLayout 0xFFFFFFFDU

enum {
    kATSUseCaretOrigins = 0,
    kATSUseDeviceOrigins = 1,
    kATSUseFractionalOrigins = 2,
    kATSUseOriginFlags = 3,
};

typedef UInt32 ATSUFlattenedDataStreamFormat;

enum {
    kATSUDataStreamUnicodeStyledText = 'ustl',
};

typedef UInt32 ATSUFlattenStyleRunOptions;

enum {
    kATSUFlattenOptionNoOptionsMask = 0,
};

typedef UInt32 ATSUUnFlattenStyleRunOptions;

enum {
    kATSUUnFlattenOptionNoOptionsMask = 0,
};

struct ATSUStyleRunInfo {
#if __LP64__
    UInt32 runLength;
#else
    UniCharCount runLength;
#endif
#if __LP64__
    UInt32 styleObjectIndex;
#else
    ItemCount styleObjectIndex;
#endif
};

typedef UInt32 ATSUDirectDataSelector;

enum {
    kATSUDirectDataAdvanceDeltaFixedArray = 0,
    kATSUDirectDataBaselineDeltaFixedArray = 1,
    kATSUDirectDataDeviceDeltaSInt16Array = 2,
    kATSUDirectDataStyleIndexUInt16Array = 3,
    kATSUDirectDataStyleSettingATSUStyleSettingRefArray = 4,
    kATSUDirectDataLayoutRecordATSLayoutRecordVersion1 = 100,
    kATSUDirectDataLayoutRecordATSLayoutRecordCurrent = 100,
};

typedef struct ATSStyleSetting *ATSUStyleSettingRef;

typedef OSStatus (*ATSQuadraticNewPathProcPtr)(void *callBackDataPtr);
typedef ATSQuadraticNewPathProcPtr ATSQuadraticNewPathUPP;
extern ATSQuadraticNewPathUPP NewATSQuadraticNewPathUPP(ATSQuadraticNewPathProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSQuadraticNewPathUPP(ATSQuadraticNewPathUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSQuadraticNewPathUPP(void *callBackDataPtr, ATSQuadraticNewPathUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSQuadraticLineProcPtr)(const Float32Point *pt1, const Float32Point *pt2, void *callBackDataPtr);
typedef ATSQuadraticLineProcPtr ATSQuadraticLineUPP;
extern ATSQuadraticLineUPP NewATSQuadraticLineUPP(ATSQuadraticLineProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSQuadraticLineUPP(ATSQuadraticLineUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSQuadraticLineUPP(const Float32Point *pt1, const Float32Point *pt2, void *callBackDataPtr, ATSQuadraticLineUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSQuadraticCurveProcPtr)(const Float32Point *pt1, const Float32Point *controlPt, const Float32Point *pt2, void *callBackDataPtr);
typedef ATSQuadraticCurveProcPtr ATSQuadraticCurveUPP;
extern ATSQuadraticCurveUPP NewATSQuadraticCurveUPP(ATSQuadraticCurveProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSQuadraticCurveUPP(ATSQuadraticCurveUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSQuadraticCurveUPP(const Float32Point *pt1, const Float32Point *controlPt, const Float32Point *pt2, void *callBackDataPtr, ATSQuadraticCurveUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSQuadraticClosePathProcPtr)(void *callBackDataPtr);
typedef ATSQuadraticClosePathProcPtr ATSQuadraticClosePathUPP;
extern ATSQuadraticClosePathUPP NewATSQuadraticClosePathUPP(ATSQuadraticClosePathProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSQuadraticClosePathUPP(ATSQuadraticClosePathUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSQuadraticClosePathUPP(void *callBackDataPtr, ATSQuadraticClosePathUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSCubicMoveToProcPtr)(const Float32Point *pt, void *callBackDataPtr);
typedef ATSCubicMoveToProcPtr ATSCubicMoveToUPP;
extern ATSCubicMoveToUPP NewATSCubicMoveToUPP(ATSCubicMoveToProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSCubicMoveToUPP(ATSCubicMoveToUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSCubicMoveToUPP(const Float32Point *pt, void *callBackDataPtr, ATSCubicMoveToUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSCubicLineToProcPtr)(const Float32Point *pt, void *callBackDataPtr);
typedef ATSCubicLineToProcPtr ATSCubicLineToUPP;
extern ATSCubicLineToUPP NewATSCubicLineToUPP(ATSCubicLineToProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSCubicLineToUPP(ATSCubicLineToUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSCubicLineToUPP(const Float32Point *pt, void *callBackDataPtr, ATSCubicLineToUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSCubicCurveToProcPtr)(const Float32Point *pt1, const Float32Point *pt2, const Float32Point *pt3, void *callBackDataPtr);
typedef ATSCubicCurveToProcPtr ATSCubicCurveToUPP;
extern ATSCubicCurveToUPP NewATSCubicCurveToUPP(ATSCubicCurveToProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSCubicCurveToUPP(ATSCubicCurveToUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSCubicCurveToUPP(const Float32Point *pt1, const Float32Point *pt2, const Float32Point *pt3, void *callBackDataPtr, ATSCubicCurveToUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ATSCubicClosePathProcPtr)(void *callBackDataPtr);
typedef ATSCubicClosePathProcPtr ATSCubicClosePathUPP;
extern ATSCubicClosePathUPP NewATSCubicClosePathUPP(ATSCubicClosePathProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeATSCubicClosePathUPP(ATSCubicClosePathUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeATSCubicClosePathUPP(void *callBackDataPtr, ATSCubicClosePathUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSUNICODETYPES__ */
