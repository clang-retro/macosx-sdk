/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ATS/SFNTLayoutTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __SFNTLAYOUTTYPES__
#define __SFNTLAYOUTTYPES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt16 JustificationFlags;

typedef UInt32 BslnBaselineClass;

typedef Fixed BslnBaselineRecord[32];

enum {
    kBSLNRomanBaseline = 0,
    kBSLNIdeographicCenterBaseline = 1,
    kBSLNIdeographicLowBaseline = 2,
    kBSLNHangingBaseline = 3,
    kBSLNMathBaseline = 4,
    kBSLNLastBaseline = 31,
    kBSLNNumBaselineClasses = 32,
    kBSLNNoBaselineOverride = 255,
};

enum {
    kAllTypographicFeaturesType = 0,
    kLigaturesType = 1,
    kCursiveConnectionType = 2,
    kLetterCaseType = 3,
    kVerticalSubstitutionType = 4,
    kLinguisticRearrangementType = 5,
    kNumberSpacingType = 6,
    kSmartSwashType = 8,
    kDiacriticsType = 9,
    kVerticalPositionType = 10,
    kFractionsType = 11,
    kOverlappingCharactersType = 13,
    kTypographicExtrasType = 14,
    kMathematicalExtrasType = 15,
    kOrnamentSetsType = 16,
    kCharacterAlternativesType = 17,
    kDesignComplexityType = 18,
    kStyleOptionsType = 19,
    kCharacterShapeType = 20,
    kNumberCaseType = 21,
    kTextSpacingType = 22,
    kTransliterationType = 23,
    kAnnotationType = 24,
    kKanaSpacingType = 25,
    kIdeographicSpacingType = 26,
    kUnicodeDecompositionType = 27,
    kRubyKanaType = 28,
    kCJKSymbolAlternativesType = 29,
    kIdeographicAlternativesType = 30,
    kCJKVerticalRomanPlacementType = 31,
    kItalicCJKRomanType = 32,
    kCJKRomanSpacingType = 103,
    kLastFeatureType = -1,
};

enum {
    kAllTypeFeaturesOnSelector = 0,
    kAllTypeFeaturesOffSelector = 1,
};

enum {
    kRequiredLigaturesOnSelector = 0,
    kRequiredLigaturesOffSelector = 1,
    kCommonLigaturesOnSelector = 2,
    kCommonLigaturesOffSelector = 3,
    kRareLigaturesOnSelector = 4,
    kRareLigaturesOffSelector = 5,
    kLogosOnSelector = 6,
    kLogosOffSelector = 7,
    kRebusPicturesOnSelector = 8,
    kRebusPicturesOffSelector = 9,
    kDiphthongLigaturesOnSelector = 10,
    kDiphthongLigaturesOffSelector = 11,
    kSquaredLigaturesOnSelector = 12,
    kSquaredLigaturesOffSelector = 13,
    kAbbrevSquaredLigaturesOnSelector = 14,
    kAbbrevSquaredLigaturesOffSelector = 15,
    kSymbolLigaturesOnSelector = 16,
    kSymbolLigaturesOffSelector = 17,
};

enum {
    kMonospacedNumbersSelector = 0,
    kProportionalNumbersSelector = 1,
    kThirdWidthNumbersSelector = 2,
    kQuarterWidthNumbersSelector = 3,
};

enum {
    kNormalPositionSelector = 0,
    kSuperiorsSelector = 1,
    kInferiorsSelector = 2,
    kOrdinalsSelector = 3,
};

enum {
    kNoFractionsSelector = 0,
    kVerticalFractionsSelector = 1,
    kDiagonalFractionsSelector = 2,
};

enum {
    kLowerCaseNumbersSelector = 0,
    kUpperCaseNumbersSelector = 1,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SFNTLAYOUTTYPES__ */
