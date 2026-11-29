/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/ATSUnicodeObjects*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSUNICODEOBJECTS__
#define __ATSUNICODEOBJECTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <QD/ATSUnicodeTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus ATSUCreateStyle(ATSUStyle *oStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCreateAndCopyStyle(ATSUStyle iStyle, ATSUStyle *oStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUDisposeStyle(ATSUStyle iStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetStyleRefCon(ATSUStyle iStyle, UInt32 iRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetStyleRefCon(ATSUStyle iStyle, UInt32 *oRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCompareStyles(ATSUStyle iFirstStyle, ATSUStyle iSecondStyle, ATSUStyleComparison *oComparison) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCopyAttributes(ATSUStyle iSourceStyle, ATSUStyle iDestinationStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUOverwriteAttributes(ATSUStyle iSourceStyle, ATSUStyle iDestinationStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUUnderwriteAttributes(ATSUStyle iSourceStyle, ATSUStyle iDestinationStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearStyle(ATSUStyle iStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUStyleIsEmpty(ATSUStyle iStyle, Boolean *oIsClear) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetAttributes(ATSUStyle iStyle, ItemCount iAttributeCount, const ATSUAttributeTag iTag[], const ByteCount iValueSize[], const ATSUAttributeValuePtr iValue[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetAttribute(ATSUStyle iStyle, ATSUAttributeTag iTag, ByteCount iExpectedValueSize, ATSUAttributeValuePtr oValue, ByteCount *oActualValueSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetAllAttributes(ATSUStyle iStyle, ATSUAttributeInfo oAttributeInfoArray[], ItemCount iTagValuePairArraySize, ItemCount *oTagValuePairCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearAttributes(ATSUStyle iStyle, ItemCount iTagCount, const ATSUAttributeTag iTag[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetFontFeatures(ATSUStyle iStyle, ItemCount iFeatureCount, const ATSUFontFeatureType iType[], const ATSUFontFeatureSelector iSelector[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontFeature(ATSUStyle iStyle, ItemCount iFeatureIndex, ATSUFontFeatureType *oFeatureType, ATSUFontFeatureSelector *oFeatureSelector) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetAllFontFeatures(ATSUStyle iStyle, ItemCount iMaximumFeatureCount, ATSUFontFeatureType oFeatureType[], ATSUFontFeatureSelector oFeatureSelector[], ItemCount *oActualFeatureCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearFontFeatures(ATSUStyle iStyle, ItemCount iFeatureCount, const ATSUFontFeatureType iType[], const ATSUFontFeatureSelector iSelector[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetVariations(ATSUStyle iStyle, ItemCount iVariationCount, const ATSUFontVariationAxis iAxes[], const ATSUFontVariationValue iValue[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontVariationValue(ATSUStyle iStyle, ATSUFontVariationAxis iFontVariationAxis, ATSUFontVariationValue *oFontVariationValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetAllFontVariations(ATSUStyle iStyle, ItemCount iVariationCount, ATSUFontVariationAxis oVariationAxes[], ATSUFontVariationValue oFontVariationValues[], ItemCount *oActualVariationCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearFontVariations(ATSUStyle iStyle, ItemCount iAxisCount, const ATSUFontVariationAxis iAxis[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCreateTextLayout(ATSUTextLayout *oTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCreateAndCopyTextLayout(ATSUTextLayout iTextLayout, ATSUTextLayout *oTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCreateTextLayoutWithTextPtr(ConstUniCharArrayPtr iText, UniCharArrayOffset iTextOffset, UniCharCount iTextLength, UniCharCount iTextTotalLength, ItemCount iNumberOfRuns, const UniCharCount iRunLengths[], ATSUStyle iStyles[], ATSUTextLayout *oTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCreateTextLayoutWithTextHandle(UniCharArrayHandle iText, UniCharArrayOffset iTextOffset, UniCharCount iTextLength, UniCharCount iTextTotalLength, ItemCount iNumberOfRuns, const UniCharCount iRunLengths[], ATSUStyle iStyles[], ATSUTextLayout *oTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearLayoutCache(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineStart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUDisposeTextLayout(ATSUTextLayout iTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetTextLayoutRefCon(ATSUTextLayout iTextLayout, UInt32 iRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetTextLayoutRefCon(ATSUTextLayout iTextLayout, UInt32 *oRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetTextPointerLocation(ATSUTextLayout iTextLayout, ConstUniCharArrayPtr iText, UniCharArrayOffset iTextOffset, UniCharCount iTextLength, UniCharCount iTextTotalLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetTextHandleLocation(ATSUTextLayout iTextLayout, UniCharArrayHandle iText, UniCharArrayOffset iTextOffset, UniCharCount iTextLength, UniCharCount iTextTotalLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetTextLocation(ATSUTextLayout iTextLayout, void **oText, Boolean *oTextIsStoredInHandle, UniCharArrayOffset *oOffset, UniCharCount *oTextLength, UniCharCount *oTextTotalLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUTextDeleted(ATSUTextLayout iTextLayout, UniCharArrayOffset iDeletedRangeStart, UniCharCount iDeletedRangeLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUTextInserted(ATSUTextLayout iTextLayout, UniCharArrayOffset iInsertionLocation, UniCharCount iInsertionLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUTextMoved(ATSUTextLayout iTextLayout, ConstUniCharArrayPtr iNewLocation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCopyLayoutControls(ATSUTextLayout iSourceTextLayout, ATSUTextLayout iDestTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetLayoutControls(ATSUTextLayout iTextLayout, ItemCount iAttributeCount, const ATSUAttributeTag iTag[], const ByteCount iValueSize[], const ATSUAttributeValuePtr iValue[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetLayoutControl(ATSUTextLayout iTextLayout, ATSUAttributeTag iTag, ByteCount iExpectedValueSize, ATSUAttributeValuePtr oValue, ByteCount *oActualValueSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetAllLayoutControls(ATSUTextLayout iTextLayout, ATSUAttributeInfo oAttributeInfoArray[], ItemCount iTagValuePairArraySize, ItemCount *oTagValuePairCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearLayoutControls(ATSUTextLayout iTextLayout, ItemCount iTagCount, const ATSUAttributeTag iTag[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCopyLineControls(ATSUTextLayout iSourceTextLayout, UniCharArrayOffset iSourceLineStart, ATSUTextLayout iDestTextLayout, UniCharArrayOffset iDestLineStart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetLineControls(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineStart, ItemCount iAttributeCount, const ATSUAttributeTag iTag[], const ByteCount iValueSize[], const ATSUAttributeValuePtr iValue[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetLineControl(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineStart, ATSUAttributeTag iTag, ByteCount iExpectedValueSize, ATSUAttributeValuePtr oValue, ByteCount *oActualValueSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetAllLineControls(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineStart, ATSUAttributeInfo oAttributeInfoArray[], ItemCount iTagValuePairArraySize, ItemCount *oTagValuePairCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUClearLineControls(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineStart, ItemCount iTagCount, const ATSUAttributeTag iTag[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetRunStyle(ATSUTextLayout iTextLayout, ATSUStyle iStyle, UniCharArrayOffset iRunStart, UniCharCount iRunLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetRunStyle(ATSUTextLayout iTextLayout, UniCharArrayOffset iOffset, ATSUStyle *oStyle, UniCharArrayOffset *oRunStart, UniCharCount *oRunLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetContinuousAttributes(ATSUTextLayout iTextLayout, UniCharArrayOffset iOffset, UniCharCount iLength, ATSUStyle oStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetTabArray(ATSUTextLayout iTextLayout, const ATSUTab iTabs[], ItemCount iTabCount) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSUGetTabArray(ATSUTextLayout iTextLayout, ItemCount iMaxTabCount, ATSUTab oTabs[], ItemCount *oTabCount) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSUCreateFontFallbacks(ATSUFontFallbacks *oFontFallback) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ATSUDisposeFontFallbacks(ATSUFontFallbacks iFontFallbacks) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ATSUSetObjFontFallbacks(ATSUFontFallbacks iFontFallbacks, ItemCount iFontFallbacksCount, const ATSUFontID iFonts[], ATSUFontFallbackMethod iFontFallbackMethod) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ATSUGetObjFontFallbacks(ATSUFontFallbacks iFontFallbacks, ItemCount iMaxFontFallbacksCount, ATSUFontID oFonts[], ATSUFontFallbackMethod *oFontFallbackMethod, ItemCount *oActualFallbacksCount) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ATSUMatchFontsToText(ATSUTextLayout iTextLayout, UniCharArrayOffset iTextStart, UniCharCount iTextLength, ATSUFontID *oFontID, UniCharArrayOffset *oChangedOffset, UniCharCount *oChangedLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetTransientFontMatching(ATSUTextLayout iTextLayout, Boolean iTransientFontMatching) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetTransientFontMatching(ATSUTextLayout iTextLayout, Boolean *oTransientFontMatching) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUSetFontFallbacks(ItemCount iFontFallbacksCount, const ATSUFontID iFontIDs[], ATSUFontFallbackMethod iFontFallbackMethod) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUGetFontFallbacks(ItemCount iMaxFontFallbacksCount, ATSUFontID oFontIDs[], ATSUFontFallbackMethod *oFontFallbackMethod, ItemCount *oActualFallbacksCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUCopyToHandle(ATSUStyle iStyle, Handle oStyleHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUPasteFromHandle(ATSUStyle iStyle, Handle iStyleHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSUIdle(ATSUTextLayout iTextLayout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSUNICODEOBJECTS__ */
