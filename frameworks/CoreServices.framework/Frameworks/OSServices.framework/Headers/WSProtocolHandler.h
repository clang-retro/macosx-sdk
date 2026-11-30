/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/WSProtocolHandler*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __WSPROTOCOLHANDLER__
#define __WSPROTOCOLHANDLER__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <OSServices/WSTypes.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueWSProtocolHandlerRef *WSProtocolHandlerRef;

extern CFTypeID WSProtocolHandlerGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern WSProtocolHandlerRef WSProtocolHandlerCreate(CFAllocatorRef allocator, CFStringRef protocol) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFDictionaryRef WSProtocolHandlerCopyRequestDictionary(WSProtocolHandlerRef ref, CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFDictionaryRef WSProtocolHandlerCopyReplyDictionary(WSProtocolHandlerRef ref, CFStringRef methodName, CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFDataRef WSProtocolHandlerCopyReplyDocument(WSProtocolHandlerRef ref, CFDictionaryRef methodContext, CFTypeRef resultValue) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFDataRef WSProtocolHandlerCopyFaultDocument(WSProtocolHandlerRef ref, CFDictionaryRef methodContext, CFDictionaryRef faultDict) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFDataRef WSProtocolHandlerCopyRequestDocument(WSProtocolHandlerRef ref, CFStringRef methodName, CFDictionaryRef methodParams, CFArrayRef methodParamOrder, CFDictionaryRef methodExtras) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFTypeRef WSProtocolHandlerCopyProperty(WSProtocolHandlerRef ref, CFStringRef propertyName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void WSProtocolHandlerSetProperty(WSProtocolHandlerRef ref, CFStringRef propertyName, CFTypeRef propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef CFStringRef (*WSProtocolHandlerSerializationProcPtr)(WSProtocolHandlerRef protocol, CFTypeRef obj, void *info);

extern void WSProtocolHandlerSetSerializationOverride(WSProtocolHandlerRef protocol, CFTypeID objType, WSProtocolHandlerSerializationProcPtr serializationProc, WSClientContext *context) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef CFTypeRef (*WSProtocolHandlerDeserializationProcPtr)(WSProtocolHandlerRef protocol, CFXMLTreeRef msgRoot, CFXMLTreeRef deserializeRoot, void *info);

extern void WSProtocolHandlerSetDeserializationOverride(WSProtocolHandlerRef protocol, CFStringRef typeNamespace, CFStringRef typeName, WSProtocolHandlerDeserializationProcPtr deserializationProc, WSClientContext *context) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __WSPROTOCOLHANDLER__ */
