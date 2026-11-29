/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/UnicodeConverter*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __UNICODECONVERTER__
#define __UNICODECONVERTER__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/TextCommon.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct UnicodeMapping UnicodeMapping;

typedef struct OpaqueTextToUnicodeInfo *TextToUnicodeInfo;

typedef struct OpaqueUnicodeToTextInfo *UnicodeToTextInfo;

typedef struct OpaqueUnicodeToTextRunInfo *UnicodeToTextRunInfo;

typedef struct OpaqueTextToUnicodeInfo *ConstTextToUnicodeInfo;

typedef struct OpaqueUnicodeToTextInfo *ConstUnicodeToTextInfo;

typedef SInt32 UnicodeMapVersion;

enum {
    kUnicodeUseLatestMapping = -1,
    kUnicodeUseHFSPlusMapping = 4,
};

struct UnicodeMapping {
    TextEncoding unicodeEncoding;
    TextEncoding otherEncoding;
    UnicodeMapVersion mappingVersion;
};

typedef UnicodeMapping *UnicodeMappingPtr;

typedef const UnicodeMapping *ConstUnicodeMappingPtr;

enum {
    kUnicodeUseFallbacksMask = 1,
    kUnicodeKeepInfoMask = 2,
    kUnicodeDirectionalityMask = 12,
    kUnicodeVerticalFormMask = 16,
    kUnicodeLooseMappingsMask = 32,
    kUnicodeStringUnterminatedMask = 64,
    kUnicodeTextRunMask = 128,
    kUnicodeKeepSameEncodingMask = 256,
    kUnicodeForceASCIIRangeMask = 512,
    kUnicodeNoHalfwidthCharsMask = 1024,
    kUnicodeTextRunHeuristicsMask = 2048,
};

enum {
    kUnicodeFallbackDefaultOnly = 0,
    kUnicodeFallbackCustomOnly = 1,
    kUnicodeFallbackDefaultFirst = 2,
    kUnicodeFallbackCustomFirst = 3,
    kUnicodeFallbackInterruptSafeMask = 4,
};

enum {
    kUnicodeMatchUnicodeBaseMask = 1,
    kUnicodeMatchUnicodeVariantMask = 2,
    kUnicodeMatchUnicodeFormatMask = 4,
    kUnicodeMatchOtherBaseMask = 8,
    kUnicodeMatchOtherVariantMask = 16,
    kUnicodeMatchOtherFormatMask = 32,
};

typedef OSStatus (*UnicodeToTextFallbackProcPtr)(UniChar *iSrcUniStr, ByteCount iSrcUniStrLen, ByteCount *oSrcConvLen, TextPtr oDestStr, ByteCount iDestStrLen, ByteCount *oDestConvLen, LogicalAddress iInfoPtr, ConstUnicodeMappingPtr iUnicodeMappingPtr);
typedef UnicodeToTextFallbackProcPtr UnicodeToTextFallbackUPP;
extern UnicodeToTextFallbackUPP NewUnicodeToTextFallbackUPP(UnicodeToTextFallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeUnicodeToTextFallbackUPP(UnicodeToTextFallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeUnicodeToTextFallbackUPP(UniChar *iSrcUniStr, ByteCount iSrcUniStrLen, ByteCount *oSrcConvLen, TextPtr oDestStr, ByteCount iDestStrLen, ByteCount *oDestConvLen, LogicalAddress iInfoPtr, ConstUnicodeMappingPtr iUnicodeMappingPtr, UnicodeToTextFallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateTextToUnicodeInfo(ConstUnicodeMappingPtr iUnicodeMapping, TextToUnicodeInfo *oTextToUnicodeInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateTextToUnicodeInfoByEncoding(TextEncoding iEncoding, TextToUnicodeInfo *oTextToUnicodeInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateUnicodeToTextInfo(ConstUnicodeMappingPtr iUnicodeMapping, UnicodeToTextInfo *oUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateUnicodeToTextInfoByEncoding(TextEncoding iEncoding, UnicodeToTextInfo *oUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateUnicodeToTextRunInfo(ItemCount iNumberOfMappings, const UnicodeMapping *iUnicodeMappings, UnicodeToTextRunInfo *oUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateUnicodeToTextRunInfoByEncoding(ItemCount iNumberOfEncodings, const TextEncoding *iEncodings, UnicodeToTextRunInfo *oUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateUnicodeToTextRunInfoByScriptCode(ItemCount iNumberOfScriptCodes, const ScriptCode *iScripts, UnicodeToTextRunInfo *oUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeTextToUnicodeInfo(TextToUnicodeInfo ioTextToUnicodeInfo, ConstUnicodeMappingPtr iUnicodeMapping) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeUnicodeToTextInfo(UnicodeToTextInfo ioUnicodeToTextInfo, ConstUnicodeMappingPtr iUnicodeMapping) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisposeTextToUnicodeInfo(TextToUnicodeInfo *ioTextToUnicodeInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisposeUnicodeToTextInfo(UnicodeToTextInfo *ioUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisposeUnicodeToTextRunInfo(UnicodeToTextRunInfo *ioUnicodeToTextRunInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertFromTextToUnicode(TextToUnicodeInfo iTextToUnicodeInfo, ByteCount iSourceLen, ConstLogicalAddress iSourceStr, OptionBits iControlFlags, ItemCount iOffsetCount, ByteOffset *iOffsetArray, ItemCount *oOffsetCount, ByteOffset *oOffsetArray, ByteCount iOutputBufLen, ByteCount *oSourceRead, ByteCount *oUnicodeLen, UniChar *oUnicodeStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertFromUnicodeToText(UnicodeToTextInfo iUnicodeToTextInfo, ByteCount iUnicodeLen, const UniChar *iUnicodeStr, OptionBits iControlFlags, ItemCount iOffsetCount, ByteOffset *iOffsetArray, ItemCount *oOffsetCount, ByteOffset *oOffsetArray, ByteCount iOutputBufLen, ByteCount *oInputRead, ByteCount *oOutputLen, LogicalAddress oOutputStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertFromUnicodeToTextRun(UnicodeToTextRunInfo iUnicodeToTextInfo, ByteCount iUnicodeLen, const UniChar *iUnicodeStr, OptionBits iControlFlags, ItemCount iOffsetCount, ByteOffset *iOffsetArray, ItemCount *oOffsetCount, ByteOffset *oOffsetArray, ByteCount iOutputBufLen, ByteCount *oInputRead, ByteCount *oOutputLen, LogicalAddress oOutputStr, ItemCount iEncodingRunBufLen, ItemCount *oEncodingRunOutLen, TextEncodingRun *oEncodingRuns) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertFromUnicodeToScriptCodeRun(UnicodeToTextRunInfo iUnicodeToTextInfo, ByteCount iUnicodeLen, const UniChar *iUnicodeStr, OptionBits iFlags, ItemCount iOffsetCount, ByteOffset *iOffsetArray, ItemCount *oOffsetCount, ByteOffset *oOffsetArray, ByteCount iOutputBufLen, ByteCount *oInputRead, ByteCount *oOutputLen, LogicalAddress oOutputStr, ItemCount iScriptRunBufLen, ItemCount *oScriptRunOutLen, ScriptCodeRun *oScriptCodeRuns) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TruncateForTextToUnicode(ConstTextToUnicodeInfo iTextToUnicodeInfo, ByteCount iSourceLen, ConstLogicalAddress iSourceStr, ByteCount iMaxLen, ByteCount *oTruncatedLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TruncateForUnicodeToText(ConstUnicodeToTextInfo iUnicodeToTextInfo, ByteCount iSourceLen, const UniChar *iSourceStr, OptionBits iControlFlags, ByteCount iMaxLen, ByteCount *oTruncatedLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertFromPStringToUnicode(TextToUnicodeInfo iTextToUnicodeInfo, ConstStr255Param iPascalStr, ByteCount iOutputBufLen, ByteCount *oUnicodeLen, UniChar *oUnicodeStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertFromUnicodeToPString(UnicodeToTextInfo iUnicodeToTextInfo, ByteCount iUnicodeLen, const UniChar *iUnicodeStr, StringPtr oPascalStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CountUnicodeMappings(OptionBits iFilter, ConstUnicodeMappingPtr iFindMapping, ItemCount *oActualCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QueryUnicodeMappings(OptionBits iFilter, ConstUnicodeMappingPtr iFindMapping, ItemCount iMaxCount, ItemCount *oActualCount, UnicodeMapping *oReturnedMappings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetFallbackUnicodeToText(UnicodeToTextInfo iUnicodeToTextInfo, UnicodeToTextFallbackUPP iFallback, OptionBits iControlFlags, LogicalAddress iInfoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetFallbackUnicodeToTextRun(UnicodeToTextRunInfo iUnicodeToTextRunInfo, UnicodeToTextFallbackUPP iFallback, OptionBits iControlFlags, LogicalAddress iInfoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ResetTextToUnicodeInfo(TextToUnicodeInfo ioTextToUnicodeInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ResetUnicodeToTextInfo(UnicodeToTextInfo ioUnicodeToTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ResetUnicodeToTextRunInfo(UnicodeToTextRunInfo ioUnicodeToTextRunInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __UNICODECONVERTER__ */
