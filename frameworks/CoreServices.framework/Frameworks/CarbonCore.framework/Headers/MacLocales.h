/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/MacLocales*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __MACLOCALES__
#define __MACLOCALES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct LocaleAndVariant LocaleAndVariant;

typedef struct OpaqueLocaleRef *LocaleRef;

typedef UInt32 LocalePartMask;

enum {
    kLocaleLanguageMask = 1 << 0,
    kLocaleLanguageVariantMask = 1 << 1,
    kLocaleScriptMask = 1 << 2,
    kLocaleScriptVariantMask = 1 << 3,
    kLocaleRegionMask = 1 << 4,
    kLocaleRegionVariantMask = 1 << 5,
    kLocaleAllPartsMask = 63,
};

typedef FourCharCode LocaleOperationClass;

typedef FourCharCode LocaleOperationVariant;

struct LocaleAndVariant {
    LocaleRef locale;
    LocaleOperationVariant opVariant;
};

typedef UInt32 LocaleNameMask;

enum {
    kLocaleNameMask = 1 << 0,
    kLocaleOperationVariantNameMask = 1 << 1,
    kLocaleAndVariantNameMask = 3,
};

extern OSStatus LocaleRefFromLangOrRegionCode(LangCode lang, RegionCode region, LocaleRef *locale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleRefFromLocaleString(const char localeString[], LocaleRef *locale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleRefGetPartString(LocaleRef locale, LocalePartMask partMask, ByteCount maxStringLen, char partString[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleStringToLangAndRegionCodes(const char localeString[], LangCode *lang, RegionCode *region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleOperationCountLocales(LocaleOperationClass opClass, ItemCount *localeCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleOperationGetLocales(LocaleOperationClass opClass, ItemCount maxLocaleCount, ItemCount *actualLocaleCount, LocaleAndVariant localeVariantList[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleGetName(LocaleRef locale, LocaleOperationVariant opVariant, LocaleNameMask nameMask, LocaleRef displayLocale, UniCharCount maxNameLen, UniCharCount *actualNameLen, UniChar displayName[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleCountNames(LocaleRef locale, LocaleOperationVariant opVariant, LocaleNameMask nameMask, ItemCount *nameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleGetIndName(LocaleRef locale, LocaleOperationVariant opVariant, LocaleNameMask nameMask, ItemCount nameIndex, UniCharCount maxNameLen, UniCharCount *actualNameLen, UniChar displayName[], LocaleRef *displayLocale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleGetRegionLanguageName(RegionCode region, Str255 languageName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleOperationGetName(LocaleOperationClass opClass, LocaleRef displayLocale, UniCharCount maxNameLen, UniCharCount *actualNameLen, UniChar displayName[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleOperationCountNames(LocaleOperationClass opClass, ItemCount *nameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LocaleOperationGetIndName(LocaleOperationClass opClass, ItemCount nameIndex, UniCharCount maxNameLen, UniCharCount *actualNameLen, UniChar displayName[], LocaleRef *displayLocale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACLOCALES__ */
