/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/TranslationServices*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __TRANSLATIONSERVICES__
#define __TRANSLATIONSERVICES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueTranslationRef *TranslationRef;

typedef OptionBits TranslationFlags;

enum {
    kTranslationDataTranslation = 1 << 0,
    kTranslationFileTranslation = 1 << 1,
};

extern CFTypeID TranslationGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationCreate(CFStringRef inSourceType, CFStringRef inDestinationType, TranslationFlags inTranslationFlags, TranslationRef *outTranslation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationCreateWithSourceArray(CFArrayRef inSourceTypes, TranslationFlags inTranslationFlags, CFArrayRef *outDestinationTypes, CFDictionaryRef *outTranslations) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationPerformForData(TranslationRef inTranslation, CFDataRef inSourceData, CFDataRef *outDestinationData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationPerformForFile(TranslationRef inTranslation, const FSRef *inSourceFile, const FSRef *inDestinationDirectory, CFStringRef inDestinationName, FSRef *outTranslatedFile) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationPerformForURL(TranslationRef inTranslation, CFURLRef inSourceURL, CFURLRef inDestinationURL, CFURLRef *outTranslatedURL) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationCopySourceType(TranslationRef inTranslation, CFStringRef *outSourceType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationCopyDestinationType(TranslationRef inTranslation, CFStringRef *outDestinationType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TranslationGetTranslationFlags(TranslationRef inTranslation, TranslationFlags *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TRANSLATIONSERVICES__ */
