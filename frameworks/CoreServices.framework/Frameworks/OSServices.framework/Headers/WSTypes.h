/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/WSTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __WSTYPES__
#define __WSTYPES__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct WSClientContext WSClientContext;

enum {
    errWSInternalError = -65793,
    errWSTransportError = -65794,
    errWSParseError = -65795,
    errWSTimeoutError = -65796,
};

typedef enum {
    eWSUnknownType = 0,
    eWSNullType = 1,
    eWSBooleanType = 2,
    eWSIntegerType = 3,
    eWSDoubleType = 4,
    eWSStringType = 5,
    eWSDateType = 6,
    eWSDataType = 7,
    eWSArrayType = 8,
    eWSDictionaryType = 9,
} WSTypeID;

typedef void* (*WSClientContextRetainCallBackProcPtr)(void *info);

typedef void (*WSClientContextReleaseCallBackProcPtr)(void *info);

typedef CFStringRef (*WSClientContextCopyDescriptionCallBackProcPtr)(void *info);

#pragma options align=power
struct WSClientContext {
    CFIndex version;
    void *info;
    WSClientContextRetainCallBackProcPtr retain;
    WSClientContextReleaseCallBackProcPtr release;
    WSClientContextCopyDescriptionCallBackProcPtr copyDescription;
};
#pragma options align=reset

extern const CFStringRef kWSStreamErrorMessage AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern const CFStringRef kWSStreamErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern const CFStringRef kWSStreamErrorError AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFTypeID WSGetCFTypeIDFromWSTypeID(WSTypeID typeID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern WSTypeID WSGetWSTypeIDFromCFType(CFTypeRef ref) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __WSTYPES__ */
