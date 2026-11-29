/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LaunchServices/UTType*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __UTTYPE__
#define __UTTYPE__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern CFStringRef UTTypeCreatePreferredIdentifierForTag(CFStringRef inTagClass, CFStringRef inTag, CFStringRef inConformingToUTI) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFArrayRef UTTypeCreateAllIdentifiersForTag(CFStringRef inTagClass, CFStringRef inTag, CFStringRef inConformingToUTI) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFStringRef UTTypeCopyPreferredTagWithClass(CFStringRef inUTI, CFStringRef inTagClass) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean UTTypeEqual(CFStringRef inUTI1, CFStringRef inUTI2) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean UTTypeConformsTo(CFStringRef inUTI, CFStringRef inConformsToUTI) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFStringRef UTTypeCopyDescription(CFStringRef inUTI) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFDictionaryRef UTTypeCopyDeclaration(CFStringRef inUTI) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFURLRef UTTypeCopyDeclaringBundleURL(CFStringRef inUTI) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFStringRef UTCreateStringForOSType(OSType inOSType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSType UTGetOSTypeFromString(CFStringRef inString) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTExportedTypeDeclarationsKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTImportedTypeDeclarationsKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeTagSpecificationKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeConformsToKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeDescriptionKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeIconFileKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeReferenceURLKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTypeVersionKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTagClassFilenameExtension AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTagClassMIMEType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTagClassNSPboardType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kUTTagClassOSType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __UTTYPE__ */
