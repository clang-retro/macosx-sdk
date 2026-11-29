/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/ATSUnicodeFonts*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSUNICODEFONTS__
#define __ATSUNICODEFONTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/SFNTTypes.h>
#include <QD/ATSUnicodeTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus ATSUFontCount(ItemCount *oFontCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontIDs(ATSUFontID oFontIDs[], ItemCount iArraySize, ItemCount *oFontCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUFONDtoFontID(short iFONDNumber, Style iFONDStyle, ATSUFontID *oFontID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUFontIDtoFOND(ATSUFontID iFontID, short *oFONDNumber, Style *oFONDStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUFindFontName(ATSUFontID iFontID, FontNameCode iFontNameCode, FontPlatformCode iFontNamePlatform, FontScriptCode iFontNameScript, FontLanguageCode iFontNameLanguage, ByteCount iMaximumNameLength, Ptr oName, ByteCount *oActualNameLength, ItemCount *oFontNameIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUFindFontFromName(const void *iName, ByteCount iNameLength, FontNameCode iFontNameCode, FontPlatformCode iFontNamePlatform, FontScriptCode iFontNameScript, FontLanguageCode iFontNameLanguage, ATSUFontID *oFontID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCountFontNames(ATSUFontID iFontID, ItemCount *oFontNameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetIndFontName(ATSUFontID iFontID, ItemCount iFontNameIndex, ByteCount iMaximumNameLength, Ptr oName, ByteCount *oActualNameLength, FontNameCode *oFontNameCode, FontPlatformCode *oFontNamePlatform, FontScriptCode *oFontNameScript, FontLanguageCode *oFontNameLanguage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCountFontTracking(ATSUFontID iFontID, ATSUVerticalCharacterType iCharacterOrientation, ItemCount *oTrackingCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetIndFontTracking(ATSUFontID iFontID, ATSUVerticalCharacterType iCharacterOrientation, ItemCount iTrackIndex, Fixed *oFontTrackingValue, FontNameCode *oNameCode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCountFontFeatureTypes(ATSUFontID iFont, ItemCount *oTypeCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCountFontFeatureSelectors(ATSUFontID iFont, ATSUFontFeatureType iType, ItemCount *oSelectorCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontFeatureTypes(ATSUFontID iFont, ItemCount iMaximumTypes, ATSUFontFeatureType oTypes[], ItemCount *oActualTypeCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontFeatureSelectors(ATSUFontID iFont, ATSUFontFeatureType iType, ItemCount iMaximumSelectors, ATSUFontFeatureSelector oSetSelectors[], Boolean oSelectorIsOnByDefault[], ItemCount *oActualSelectorCount, Boolean *oIsMutuallyExclusive) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontFeatureNameCode(ATSUFontID iFont, ATSUFontFeatureType iType, ATSUFontFeatureSelector iSelector, FontNameCode *oNameCode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCountFontVariations(ATSUFontID iFont, ItemCount *oVariationCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetIndFontVariation(ATSUFontID iFont, ItemCount iVariationIndex, ATSUFontVariationAxis *oATSUFontVariationAxis, ATSUFontVariationValue *oMinimumValue, ATSUFontVariationValue *oMaximumValue, ATSUFontVariationValue *oDefaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontVariationNameCode(ATSUFontID iFont, ATSUFontVariationAxis iAxis, FontNameCode *oNameCode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCountFontInstances(ATSUFontID iFont, ItemCount *oInstances) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontInstance(ATSUFontID iFont, ItemCount iFontInstanceIndex, ItemCount iMaximumVariations, ATSUFontVariationAxis oAxes[], ATSUFontVariationValue oValues[], ItemCount *oActualVariationCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontInstanceNameCode(ATSUFontID iFont, ItemCount iInstanceIndex, FontNameCode *oNameCode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSUNICODEFONTS__ */
