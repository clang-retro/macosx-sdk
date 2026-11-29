/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/AE/AEHelpers*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AEHELPERS__
#define __AEHELPERS__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <AE/AppleEvents.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct AEBuildError AEBuildError;

typedef UInt32 AEBuildErrorCode;

enum {
    aeBuildSyntaxNoErr = 0,
    aeBuildSyntaxBadToken = 1,
    aeBuildSyntaxBadEOF = 2,
    aeBuildSyntaxNoEOF = 3,
    aeBuildSyntaxBadNegative = 4,
    aeBuildSyntaxMissingQuote = 5,
    aeBuildSyntaxBadHex = 6,
    aeBuildSyntaxOddHex = 7,
    aeBuildSyntaxNoCloseHex = 8,
    aeBuildSyntaxUncoercedHex = 9,
    aeBuildSyntaxNoCloseString = 10,
    aeBuildSyntaxBadDesc = 11,
    aeBuildSyntaxBadData = 12,
    aeBuildSyntaxNoCloseParen = 13,
    aeBuildSyntaxNoCloseBracket = 14,
    aeBuildSyntaxNoCloseBrace = 15,
    aeBuildSyntaxNoKey = 16,
    aeBuildSyntaxNoColon = 17,
    aeBuildSyntaxCoercedList = 18,
    aeBuildSyntaxUncoercedDoubleAt = 19,
};

struct AEBuildError {
    AEBuildErrorCode fError;
    UInt32 fErrorPos;
};

extern OSStatus AEBuildDesc(AEDesc *dst, AEBuildError *error, const char *src, ...) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus vAEBuildDesc(AEDesc *dst, AEBuildError *error, const char *src, va_list args) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEBuildParameters(AppleEvent *event, AEBuildError *error, const char *format, ...) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus vAEBuildParameters(AppleEvent *event, AEBuildError *error, const char *format, va_list args) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEBuildAppleEvent(AEEventClass theClass, AEEventID theID, DescType addressType, const void *addressData, Size addressLength, SInt16 returnID, SInt32 transactionID, AppleEvent *result, AEBuildError *error, const char *paramsFmt, ...) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus vAEBuildAppleEvent(AEEventClass theClass, AEEventID theID, DescType addressType, const void *addressData, Size addressLength, SInt16 returnID, SInt32 transactionID, AppleEvent *resultEvt, AEBuildError *error, const char *paramsFmt, va_list args) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEPrintDescToHandle(const AEDesc *desc, Handle *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueAEStreamRef *AEStreamRef;

extern AEStreamRef AEStreamOpen(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamClose(AEStreamRef ref, AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamOpenDesc(AEStreamRef ref, DescType newType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamWriteData(AEStreamRef ref, const void *data, Size length) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamCloseDesc(AEStreamRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamWriteDesc(AEStreamRef ref, DescType newType, const void *data, Size length) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamWriteAEDesc(AEStreamRef ref, const AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamOpenList(AEStreamRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamCloseList(AEStreamRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamOpenRecord(AEStreamRef ref, DescType newType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamSetRecordType(AEStreamRef ref, DescType newType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamCloseRecord(AEStreamRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamWriteKeyDesc(AEStreamRef ref, AEKeyword key, DescType newType, const void *data, Size length) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamOpenKeyDesc(AEStreamRef ref, AEKeyword key, DescType newType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamWriteKey(AEStreamRef ref, AEKeyword key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AEStreamRef AEStreamCreateEvent(AEEventClass clazz, AEEventID id, DescType targetType, const void *targetData, Size targetLength, SInt16 returnID, SInt32 transactionID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AEStreamRef AEStreamOpenEvent(AppleEvent *event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEStreamOptionalParam(AEStreamRef ref, AEKeyword key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AEHELPERS__ */
