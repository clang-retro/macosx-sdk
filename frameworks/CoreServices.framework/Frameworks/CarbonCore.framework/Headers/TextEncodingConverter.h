/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/TextEncodingConverter*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TEXTENCODINGCONVERTER__
#define __TEXTENCODINGCONVERTER__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/TextCommon.h>
#include <CoreFoundation/CFString.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TECInfo TECInfo;
typedef struct TECConversionInfo TECConversionInfo;

struct TECInfo {
    UInt16 format;
    UInt16 tecVersion;
    UInt32 tecTextConverterFeatures;
    UInt32 tecUnicodeConverterFeatures;
    UInt32 tecTextCommonFeatures;
    Str31 tecTextEncodingsFolderName;
    Str31 tecExtensionFileName;
    UInt16 tecLowestTEFileVersion;
    UInt16 tecHighestTEFileVersion;
};

typedef TECInfo *TECInfoPtr;

typedef TECInfoPtr *TECInfoHandle;

enum {
    kTECInfoCurrentFormat = 2,
};

typedef UInt32 TECInternetNameUsageMask;

enum {
    kTECInternetNameDefaultUsageMask = 0,
    kTECInternetNameStrictUsageMask = 1,
    kTECInternetNameTolerantUsageMask = 2,
};

enum {
    kTEC_MIBEnumDontCare = -1,
};

extern OSStatus TECGetInfo(TECInfoHandle *tecInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueTECObjectRef *TECObjectRef;

extern OSStatus TECSetBasicOptions(TECObjectRef encodingConverter, OptionBits controlFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TECCopyTextEncodingInternetNameAndMIB(TextEncoding textEncoding, TECInternetNameUsageMask usage, CFStringRef *encodingNamePtr, SInt32 *mibPtr) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TECGetTextEncodingFromInternetNameOrMIB(TextEncoding *textEncodingPtr, TECInternetNameUsageMask usage, CFStringRef encodingName, SInt32 mib) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef struct OpaqueTECSnifferObjectRef *TECSnifferObjectRef;

typedef OSType TECPluginSignature;

typedef UInt32 TECPluginVersion;

struct TECConversionInfo {
    TextEncoding sourceEncoding;
    TextEncoding destinationEncoding;
    UInt16 reserved1;
    UInt16 reserved2;
};

extern OSStatus TECCountAvailableTextEncodings(ItemCount *numberEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetAvailableTextEncodings(TextEncoding *availableEncodings, ItemCount maxAvailableEncodings, ItemCount *actualAvailableEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCountDirectTextEncodingConversions(ItemCount *numberOfEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetDirectTextEncodingConversions(TECConversionInfo *availableConversions, ItemCount maxAvailableConversions, ItemCount *actualAvailableConversions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCountDestinationTextEncodings(TextEncoding inputEncoding, ItemCount *numberOfEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetDestinationTextEncodings(TextEncoding inputEncoding, TextEncoding *destinationEncodings, ItemCount maxDestinationEncodings, ItemCount *actualDestinationEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetTextEncodingInternetName(TextEncoding textEncoding, StringPtr encodingName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetTextEncodingFromInternetName(TextEncoding *textEncoding, ConstStr255Param encodingName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCreateConverter(TECObjectRef *newEncodingConverter, TextEncoding inputEncoding, TextEncoding outputEncoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCreateConverterFromPath(TECObjectRef *newEncodingConverter, const TextEncoding *inPath, ItemCount inEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECDisposeConverter(TECObjectRef newEncodingConverter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECClearConverterContextInfo(TECObjectRef encodingConverter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECConvertText(TECObjectRef encodingConverter, ConstTextPtr inputBuffer, ByteCount inputBufferLength, ByteCount *actualInputLength, TextPtr outputBuffer, ByteCount outputBufferLength, ByteCount *actualOutputLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECFlushText(TECObjectRef encodingConverter, TextPtr outputBuffer, ByteCount outputBufferLength, ByteCount *actualOutputLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCountSubTextEncodings(TextEncoding inputEncoding, ItemCount *numberOfEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetSubTextEncodings(TextEncoding inputEncoding, TextEncoding *subEncodings, ItemCount maxSubEncodings, ItemCount *actualSubEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetEncodingList(TECObjectRef encodingConverter, ItemCount *numEncodings, Handle *encodingList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCreateOneToManyConverter(TECObjectRef *newEncodingConverter, TextEncoding inputEncoding, ItemCount numOutputEncodings, const TextEncoding *outputEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECConvertTextToMultipleEncodings(TECObjectRef encodingConverter, ConstTextPtr inputBuffer, ByteCount inputBufferLength, ByteCount *actualInputLength, TextPtr outputBuffer, ByteCount outputBufferLength, ByteCount *actualOutputLength, TextEncodingRun *outEncodingsBuffer, ItemCount maxOutEncodingRuns, ItemCount *actualOutEncodingRuns) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECFlushMultipleEncodings(TECObjectRef encodingConverter, TextPtr outputBuffer, ByteCount outputBufferLength, ByteCount *actualOutputLength, TextEncodingRun *outEncodingsBuffer, ItemCount maxOutEncodingRuns, ItemCount *actualOutEncodingRuns) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCountWebTextEncodings(RegionCode locale, ItemCount *numberEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetWebTextEncodings(RegionCode locale, TextEncoding *availableEncodings, ItemCount maxAvailableEncodings, ItemCount *actualAvailableEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCountMailTextEncodings(RegionCode locale, ItemCount *numberEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetMailTextEncodings(RegionCode locale, TextEncoding *availableEncodings, ItemCount maxAvailableEncodings, ItemCount *actualAvailableEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCountAvailableSniffers(ItemCount *numberOfEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECGetAvailableSniffers(TextEncoding *availableSniffers, ItemCount maxAvailableSniffers, ItemCount *actualAvailableSniffers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECCreateSniffer(TECSnifferObjectRef *encodingSniffer, TextEncoding *testEncodings, ItemCount numTextEncodings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECSniffTextEncoding(TECSnifferObjectRef encodingSniffer, TextPtr inputBuffer, ByteCount inputBufferLength, TextEncoding *testEncodings, ItemCount numTextEncodings, ItemCount *numErrsArray, ItemCount maxErrs, ItemCount *numFeaturesArray, ItemCount maxFeatures) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECDisposeSniffer(TECSnifferObjectRef encodingSniffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TECClearSnifferContextInfo(TECSnifferObjectRef encodingSniffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TEXTENCODINGCONVERTER__ */
