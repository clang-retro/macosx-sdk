/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIArchive*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HIARCHIVE__
#define __HIARCHIVE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueHIArchiveRef *HIArchiveRef;

enum {
    kHIArchiveDecodeSuperclassForUnregisteredObjects = 1 << 0,
};

extern CFTypeID HIArchiveGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveCreateForEncoding(HIArchiveRef *outEncoder) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveEncodeBoolean(HIArchiveRef inEncoder, CFStringRef inKey, Boolean inBoolean) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveEncodeNumber(HIArchiveRef inEncoder, CFStringRef inKey, CFNumberType inNumberType, const void *inNumberValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveEncodeCFType(HIArchiveRef inEncoder, CFStringRef inKey, CFTypeRef inCFType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveCopyEncodedData(HIArchiveRef inEncoder, CFDataRef *outData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveCreateForDecoding(CFDataRef inData, OptionBits inOptions, HIArchiveRef *outDecoder) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveDecodeBoolean(HIArchiveRef inDecoder, CFStringRef inKey, Boolean *outBoolean) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveDecodeNumber(HIArchiveRef inDecoder, CFStringRef inKey, CFNumberType inNumberType, void *outNumberValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIArchiveCopyDecodedCFType(HIArchiveRef inDecoder, CFStringRef inKey, CFTypeRef *outCFType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HIARCHIVE__ */
