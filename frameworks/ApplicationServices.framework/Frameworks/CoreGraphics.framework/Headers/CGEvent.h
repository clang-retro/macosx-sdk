/*
 * CGEvent.h: create, change and post events (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Event Services documentation.
 */
#ifndef CGEVENT_H_
#define CGEVENT_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGEventTypes.h>
#include <CoreGraphics/CGDirectDisplay.h>

CG_EXTERN_C_BEGIN

CG_EXTERN CFTypeID CGEventGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventRef CGEventCreate(CGEventSourceRef source) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDataRef CGEventCreateData(CFAllocatorRef allocator, CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventRef CGEventCreateFromData(CFAllocatorRef allocator, CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventRef CGEventCreateMouseEvent(CGEventSourceRef source, CGEventType mouseType, CGPoint mouseCursorPosition, CGMouseButton mouseButton) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventRef CGEventCreateKeyboardEvent(CGEventSourceRef source, CGKeyCode virtualKey, bool keyDown) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventRef CGEventCreateScrollWheelEvent(CGEventSourceRef source, CGScrollEventUnit units, uint32_t wheelCount, int32_t wheel1, ...) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGEventRef CGEventCreateCopy(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventSourceRef CGEventCreateSourceFromEvent(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventSetSource(CGEventRef event, CGEventSourceRef source) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Get the event source of an event (Mac OS X 10.4). */
CG_EXTERN CGEventSourceRef CGEventGetSource(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventType CGEventGetType(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventSetType(CGEventRef event, CGEventType type) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventTimestamp CGEventGetTimestamp(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventSetTimestamp(CGEventRef event, CGEventTimestamp timestamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPoint CGEventGetLocation(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPoint CGEventGetUnflippedLocation(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGEventSetLocation(CGEventRef event, CGPoint location) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGEventFlags CGEventGetFlags(CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventSetFlags(CGEventRef event, CGEventFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventKeyboardGetUnicodeString(CGEventRef event, UniCharCount maxStringLength, UniCharCount *actualStringLength, UniChar unicodeString[]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventKeyboardSetUnicodeString(CGEventRef event, UniCharCount stringLength, const UniChar unicodeString[]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN int64_t CGEventGetIntegerValueField(CGEventRef event, CGEventField field) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventSetIntegerValueField(CGEventRef event, CGEventField field, int64_t value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN double CGEventGetDoubleValueField(CGEventRef event, CGEventField field) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventSetDoubleValueField(CGEventRef event, CGEventField field, double value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Event taps. */
CG_EXTERN CFMachPortRef CGEventTapCreate(CGEventTapLocation tap, CGEventTapPlacement place, CGEventTapOptions options, CGEventMask eventsOfInterest, CGEventTapCallBack callback, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFMachPortRef CGEventTapCreateForPSN(void *processSerialNumber, CGEventTapPlacement place, CGEventTapOptions options, CGEventMask eventsOfInterest, CGEventTapCallBack callback, void *refcon) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventTapEnable(CFMachPortRef tap, bool enable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGEventTapIsEnabled(CFMachPortRef tap) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventTapPostEvent(CGEventTapProxy proxy, CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventPost(CGEventTapLocation tap, CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGEventPostToPSN(void *processSerialNumber, CGEventRef event) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGError CGGetEventTapList(CGTableCount maxNumberOfTaps, CGEventTapInformation tapList[], CGTableCount *eventTapCount) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
