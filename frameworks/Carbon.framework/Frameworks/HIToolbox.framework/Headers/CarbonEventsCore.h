/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/CarbonEventsCore*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CARBONEVENTSCORE__
#define __CARBONEVENTSCORE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct EventTypeSpec EventTypeSpec;
typedef struct EventHotKeyID EventHotKeyID;

typedef double EventTime;

typedef EventTime EventTimeout;

typedef EventTime EventTimerInterval;

#define kEventDurationSecond ((EventTime)1.0)

#define kEventDurationMillisecond ((EventTime)(kEventDurationSecond / 1000))

#define kEventDurationMicrosecond ((EventTime)(kEventDurationSecond / 1000000))

#define kEventDurationNanosecond ((EventTime)(kEventDurationSecond / 1000000000))

#define kEventDurationMinute ((EventTime)(kEventDurationSecond * 60))

#define kEventDurationHour ((EventTime)(kEventDurationMinute * 60))

#define kEventDurationDay ((EventTime)(kEventDurationHour * 24))

#define kEventDurationNoWait ((EventTime)0.0)

#define kEventDurationForever ((EventTime)(-1.0))

#define TicksToEventTime(t) ((EventTime)((t) / 60.0))

#define EventTimeToTicks(t) ((UInt32)(((t) * 60) + 0.5))

typedef OSType EventParamName;

typedef OSType EventParamType;

typedef struct OpaqueEventLoopRef *EventLoopRef;

typedef struct OpaqueEventQueueRef *EventQueueRef;

typedef struct OpaqueEventRef *EventRef;

typedef struct __EventLoopTimer *EventLoopTimerRef;

typedef struct OpaqueEventHandlerRef *EventHandlerRef;

typedef struct OpaqueEventHandlerCallRef *EventHandlerCallRef;

typedef struct OpaqueEventTargetRef *EventTargetRef;

typedef struct OpaqueEventHotKeyRef *EventHotKeyRef;

typedef UInt32 EventAttributes;

enum {
    kEventAttributeNone = 0,
    kEventAttributeUserEvent = 1 << 0,
    kEventAttributeMonitored = 1 << 3,
};

typedef SInt16 EventPriority;

enum {
    kEventPriorityLow = 0,
    kEventPriorityStandard = 1,
    kEventPriorityHigh = 2,
};

enum {
    kEventLeaveInQueue = false,
    kEventRemoveFromQueue = true,
};

struct EventTypeSpec {
    UInt32 eventClass;
    UInt32 eventKind;
};

struct EventHotKeyID {
    OSType signature;
    UInt32 id;
};

typedef OSStatus (*EventHandlerProcPtr)(EventHandlerCallRef inHandlerCallRef, EventRef inEvent, void *inUserData);
typedef EventHandlerProcPtr EventHandlerUPP;
extern EventHandlerUPP NewEventHandlerUPP(EventHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeEventHandlerUPP(EventHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeEventHandlerUPP(EventHandlerCallRef inHandlerCallRef, EventRef inEvent, void *inUserData, EventHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*EventLoopTimerProcPtr)(EventLoopTimerRef inTimer, void *inUserData);
typedef EventLoopTimerProcPtr EventLoopTimerUPP;
extern EventLoopTimerUPP NewEventLoopTimerUPP(EventLoopTimerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeEventLoopTimerUPP(EventLoopTimerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeEventLoopTimerUPP(EventLoopTimerRef inTimer, void *inUserData, EventLoopTimerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt16 EventLoopIdleTimerMessage;

enum {
    kEventLoopIdleTimerStarted = 1,
    kEventLoopIdleTimerIdling = 2,
    kEventLoopIdleTimerStopped = 3,
};

typedef void (*EventLoopIdleTimerProcPtr)(EventLoopTimerRef inTimer, EventLoopIdleTimerMessage inState, void *inUserData);
typedef EventLoopIdleTimerProcPtr EventLoopIdleTimerUPP;
extern EventLoopIdleTimerUPP NewEventLoopIdleTimerUPP(EventLoopIdleTimerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeEventLoopIdleTimerUPP(EventLoopIdleTimerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeEventLoopIdleTimerUPP(EventLoopTimerRef inTimer, EventLoopIdleTimerMessage inState, void *inUserData, EventLoopIdleTimerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef Boolean (*EventComparatorProcPtr)(EventRef inEvent, void *inCompareData);
typedef EventComparatorProcPtr EventComparatorUPP;
extern EventComparatorUPP NewEventComparatorUPP(EventComparatorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeEventComparatorUPP(EventComparatorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeEventComparatorUPP(EventRef inEvent, void *inCompareData, EventComparatorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventLoopRef GetCurrentEventLoop(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventLoopRef GetMainEventLoop(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RunCurrentEventLoop(EventTimeout inTimeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QuitEventLoop(EventLoopRef inEventLoop) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CFTypeRef GetCFRunLoopFromEventLoop(EventLoopRef inEventLoop) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ReceiveNextEvent(ItemCount inNumTypes, const EventTypeSpec *inList, EventTimeout inTimeout, Boolean inPullEvent, EventRef *outEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateEvent(CFAllocatorRef inAllocator, UInt32 inClassID, UInt32 inKind, EventTime inWhen, EventAttributes inAttributes, EventRef *outEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventRef CopyEvent(EventRef inOther) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventRef CopyEventAs(CFAllocatorRef inAllocator, EventRef inOther, UInt32 inEventClass, UInt32 inEventKind) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern EventRef RetainEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount GetEventRetainCount(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ReleaseEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetEventParameter(EventRef inEvent, EventParamName inName, EventParamType inType, UInt32 inSize, const void *inDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetEventParameter(EventRef inEvent, EventParamName inName, EventParamType inDesiredType, EventParamType *outActualType, UInt32 inBufferSize, UInt32 *outActualSize, void *outData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetEventClass(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetEventKind(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTime GetEventTime(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetEventTime(EventRef inEvent, EventTime inTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventQueueRef GetCurrentEventQueue(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventQueueRef GetMainEventQueue(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PostEventToQueue(EventQueueRef inQueue, EventRef inEvent, EventPriority inPriority) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FlushEventsMatchingListFromQueue(EventQueueRef inQueue, ItemCount inNumTypes, const EventTypeSpec *inList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FlushSpecificEventsFromQueue(EventQueueRef inQueue, EventComparatorUPP inComparator, void *inCompareData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FlushEventQueue(EventQueueRef inQueue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventRef FindSpecificEventInQueue(EventQueueRef inQueue, EventComparatorUPP inComparator, void *inCompareData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount GetNumEventsInQueue(EventQueueRef inQueue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveEventFromQueue(EventQueueRef inQueue, EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsEventInQueue(EventQueueRef inQueue, EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventRef AcquireFirstMatchingEventInQueue(EventQueueRef inQueue, ItemCount inNumTypes, const EventTypeSpec *inList, OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern EventRef GetCurrentEvent(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern UInt32 GetCurrentEventButtonState(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern UInt32 GetCurrentEventKeyModifiers(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern UInt32 GetCurrentButtonState(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern UInt32 GetCurrentKeyModifiers(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTime GetCurrentEventTime(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InstallEventLoopTimer(EventLoopRef inEventLoop, EventTimerInterval inFireDelay, EventTimerInterval inInterval, EventLoopTimerUPP inTimerProc, void *inTimerData, EventLoopTimerRef *outTimer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InstallEventLoopIdleTimer(EventLoopRef inEventLoop, EventTimerInterval inDelay, EventTimerInterval inInterval, EventLoopIdleTimerUPP inTimerProc, void *inTimerData, EventLoopTimerRef *outTimer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus RemoveEventLoopTimer(EventLoopTimerRef inTimer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetEventLoopTimerNextFireTime(EventLoopTimerRef inTimer, EventTimerInterval inNextFire) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InstallEventHandler(EventTargetRef inTarget, EventHandlerUPP inHandler, ItemCount inNumTypes, const EventTypeSpec *inList, void *inUserData, EventHandlerRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InstallStandardEventHandler(EventTargetRef inTarget) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveEventHandler(EventHandlerRef inHandlerRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AddEventTypesToHandler(EventHandlerRef inHandlerRef, ItemCount inNumTypes, const EventTypeSpec *inList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveEventTypesFromHandler(EventHandlerRef inHandlerRef, ItemCount inNumTypes, const EventTypeSpec *inList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CallNextEventHandler(EventHandlerCallRef inCallRef, EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SendEventToEventTarget(EventRef inEvent, EventTargetRef inTarget) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SendEventToEventTargetWithOptions(EventRef inEvent, EventTargetRef inTarget, OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

enum {
    kEventTargetDontPropagate = 1 << 0,
    kEventTargetSendToAllHandlers = 1 << 1,
};

extern OSStatus RegisterEventHotKey(UInt32 inHotKeyCode, UInt32 inHotKeyModifiers, EventHotKeyID inHotKeyID, EventTargetRef inTarget, OptionBits inOptions, EventHotKeyRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UnregisterEventHotKey(EventHotKeyRef inHotKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveEventParameter(EventRef inEvent, EventParamName inName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern CGEventRef CopyEventCGEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus CreateEventWithCGEvent(CFAllocatorRef inAllocator, CGEventRef inEvent, EventAttributes inAttributes, EventRef *outEvent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern OSStatus InstallIdleTimer(EventLoopRef inEventLoop, EventTimerInterval inDelay, EventTimerInterval inInterval, EventLoopTimerUPP inTimerProc, void *inTimerData, EventLoopTimerRef *outTimer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus RemoveStandardEventHandler(EventTargetRef inTarget) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CARBONEVENTSCORE__ */
