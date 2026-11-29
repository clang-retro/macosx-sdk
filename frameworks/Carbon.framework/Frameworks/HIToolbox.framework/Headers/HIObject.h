/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIObject*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HIOBJECT__
#define __HIOBJECT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/CarbonEventsCore.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueHIObjectClassRef *HIObjectClassRef;

typedef struct OpaqueHIObjectRef *HIObjectRef;

#define kHIObjectClassID CFSTR("com.apple.hiobject")

enum {
    kEventClassHIObject = 'hiob',
    kEventHIObjectConstruct = 1,
    kEventHIObjectInitialize = 2,
    kEventHIObjectDestruct = 3,
    kEventHIObjectIsEqual = 4,
    kEventHIObjectPrintDebugInfo = 5,
    kEventHIObjectEncode = 6,
    kEventParamHIObjectInstance = 'hioi',
};

extern OSStatus HIObjectRegisterSubclass(CFStringRef inClassID, CFStringRef inBaseClassID, OptionBits inOptions, EventHandlerUPP inConstructProc, UInt32 inNumEvents, const EventTypeSpec *inEventList, void *inConstructData, HIObjectClassRef *outClassRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIObjectUnregisterClass(HIObjectClassRef inClassRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIObjectCreate(CFStringRef inClassID, EventRef inConstructData, HIObjectRef *outObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern EventTargetRef HIObjectGetEventTarget(HIObjectRef inObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void HIObjectPrintDebugInfo(HIObjectRef inObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFStringRef HIObjectCopyClassID(HIObjectRef inObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIObjectIsOfClass(HIObjectRef inObject, CFStringRef inObjectClassID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void * HIObjectDynamicCast(HIObjectRef inObject, CFStringRef inClassID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIObjectCreateFromBundle(CFBundleRef inBundle, HIObjectRef *outObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIObjectIsAccessibilityIgnored(HIObjectRef inObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIObjectSetAccessibilityIgnored(HIObjectRef inObject, Boolean inIgnored) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIObjectSetAuxiliaryAccessibilityAttribute(HIObjectRef inHIObject, UInt64 inIdentifier, CFStringRef inAttributeName, CFTypeRef inAttributeData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIObjectIsArchivingIgnored(HIObjectRef inObject) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIObjectSetArchivingIgnored(HIObjectRef inObject, Boolean inIgnored) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIObjectCopyCustomArchiveData(HIObjectRef inObject, CFDictionaryRef *outCustomData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIObjectSetCustomArchiveData(HIObjectRef inObject, CFDictionaryRef inCustomData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kHIObjectCustomDataParameterNamesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kHIObjectCustomDataParameterTypesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kHIObjectCustomDataParameterValuesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kHIObjectCustomDataSuperClassIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kHIObjectCustomDataCDEFProcIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kHIObjectCustomDataClassIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HIOBJECT__ */
