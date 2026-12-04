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
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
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

extern AXUIElementRef AXUIElementCreateWithHIObjectAndIdentifier(HIObjectRef inHIObject, UInt64 inIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIObjectRef AXUIElementGetHIObject(AXUIElementRef inUIElement) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void AXUIElementGetIdentifier(AXUIElementRef inUIElement, UInt64 *outIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void AXNotificationHIObjectNotify(CFStringRef inNotification, HIObjectRef inHIObject, UInt64 inIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFStringRef HICopyAccessibilityRoleDescription(CFStringRef inRole, CFStringRef inSubrole) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef HICopyAccessibilityActionDescription(CFStringRef inAction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIObjectOverrideAccessibilityContainment(HIObjectRef inHIObject, AXUIElementRef inDesiredParent, AXUIElementRef inDesiredWindow, AXUIElementRef inDesiredTopLevelUIElement) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef CFStringRef HIDelegatePosition;

extern const CFStringRef kHIDelegateBeforeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kHIDelegateAfterKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIObjectAddDelegate(HIObjectRef inObject, HIObjectRef inDelegate, HIDelegatePosition inPosition) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIObjectRemoveDelegate(HIObjectRef inObject, HIObjectRef inDelegate, HIDelegatePosition inPosition) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIObjectCopyDelegates(HIObjectRef inObject, HIDelegatePosition inPosition, CFArrayRef *outDelegates) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HIObjectRef HIObjectFromEventTarget(EventTargetRef inTarget) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern const CFArrayCallBacks kHIObjectCFArrayCallbacks AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern const CFDictionaryKeyCallBacks kHIObjectCFDictKeyCallbacks AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern const CFDictionaryValueCallBacks kHIObjectCFDictValueCallbacks AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kHIObjectInitParamUserName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kHIObjectInitParamDescription AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kHIObjectInitParamEventName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kHIObjectInitParamEventType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kHIObjectCustomDataDelegateGroupParametersKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern HIObjectRef HIObjectGetEventHandlerObject(EventHandlerCallRef inRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HIOBJECT__ */
