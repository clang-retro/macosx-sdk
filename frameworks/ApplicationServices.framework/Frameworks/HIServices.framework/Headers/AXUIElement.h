/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/AXUIElement*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AXUIELEMENT__
#define __AXUIELEMENT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIServices/AXErrors.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern Boolean AXAPIEnabled(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean AXIsProcessTrusted(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern AXError AXMakeProcessTrusted(CFStringRef executablePath) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef const struct __AXUIElement *AXUIElementRef;

typedef UInt32 AXCopyMultipleAttributeOptions;

enum {
    kAXCopyMultipleAttributeOptionStopOnError = 1,
};

extern CFTypeID AXUIElementGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementCopyAttributeNames(AXUIElementRef element, CFArrayRef *names) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementCopyAttributeValue(AXUIElementRef element, CFStringRef attribute, CFTypeRef *value) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementGetAttributeValueCount(AXUIElementRef element, CFStringRef attribute, CFIndex *count) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementCopyAttributeValues(AXUIElementRef element, CFStringRef attribute, CFIndex index, CFIndex maxValues, CFArrayRef *values) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementIsAttributeSettable(AXUIElementRef element, CFStringRef attribute, Boolean *settable) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementSetAttributeValue(AXUIElementRef element, CFStringRef attribute, CFTypeRef value) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementCopyMultipleAttributeValues(AXUIElementRef element, CFArrayRef attributes, AXCopyMultipleAttributeOptions options, CFArrayRef *values) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern AXError AXUIElementCopyParameterizedAttributeNames(AXUIElementRef element, CFArrayRef *names) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern AXError AXUIElementCopyParameterizedAttributeValue(AXUIElementRef element, CFStringRef parameterizedAttribute, CFTypeRef parameter, CFTypeRef *result) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern AXError AXUIElementCopyActionNames(AXUIElementRef element, CFArrayRef *names) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementCopyActionDescription(AXUIElementRef element, CFStringRef action, CFStringRef *description) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementPerformAction(AXUIElementRef element, CFStringRef action) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementCopyElementAtPosition(AXUIElementRef application, float x, float y, AXUIElementRef *element) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXUIElementRef AXUIElementCreateApplication(pid_t pid) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXUIElementRef AXUIElementCreateSystemWide(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementGetPid(AXUIElementRef element, pid_t *pid) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXUIElementSetMessagingTimeout(AXUIElementRef element, float timeoutInSeconds) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern AXError AXUIElementPostKeyboardEvent(AXUIElementRef application, CGCharCode keyChar, CGKeyCode virtualKey, Boolean keyDown) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef struct __AXObserver *AXObserverRef;

typedef void (*AXObserverCallback)(AXObserverRef observer, AXUIElementRef element, CFStringRef notification, void *refcon);

extern CFTypeID AXObserverGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXObserverCreate(pid_t application, AXObserverCallback callback, AXObserverRef *outObserver) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXObserverAddNotification(AXObserverRef observer, AXUIElementRef element, CFStringRef notification, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXError AXObserverRemoveNotification(AXObserverRef observer, AXUIElementRef element, CFStringRef notification) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFRunLoopSourceRef AXObserverGetRunLoopSource(AXObserverRef observer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AXUIELEMENT__ */
