/*
 * CGEventTypes.h: the types of Quartz Event Services (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Event Services documentation.
 */
#ifndef CGEVENTTYPES_H_
#define CGEVENTTYPES_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGRemoteOperation.h>
#include <sys/types.h>

CG_EXTERN_C_BEGIN

typedef struct __CGEvent *CGEventRef;
typedef struct __CGEventSource *CGEventSourceRef;
typedef struct __CGEventTapProxy *CGEventTapProxy;

/* The buttons of the mouse. */
enum {
	kCGMouseButtonLeft = 0,
	kCGMouseButtonRight = 1,
	kCGMouseButtonCenter = 2
};
typedef uint32_t CGMouseButton;

/* The units of a scroll wheel event (10.5 and later). */
enum {
	kCGScrollEventUnitPixel = 0,
	kCGScrollEventUnitLine = 1
};
typedef uint32_t CGScrollEventUnit;

/* The modifier flags of an event. */
#define kCGEventFlagMaskAlphaShift ((CGEventFlags)0x00010000)
#define kCGEventFlagMaskShift ((CGEventFlags)0x00020000)
#define kCGEventFlagMaskControl ((CGEventFlags)0x00040000)
#define kCGEventFlagMaskAlternate ((CGEventFlags)0x00080000)
#define kCGEventFlagMaskCommand ((CGEventFlags)0x00100000)
#define kCGEventFlagMaskNumericPad ((CGEventFlags)0x00200000)
#define kCGEventFlagMaskHelp ((CGEventFlags)0x00400000)
#define kCGEventFlagMaskSecondaryFn ((CGEventFlags)0x00800000)
#define kCGEventFlagMaskNonCoalesced ((CGEventFlags)0x00000100)
typedef uint64_t CGEventFlags;

/* The types of an event. */
enum {
	kCGEventNull = 0,
	kCGEventLeftMouseDown = 1,
	kCGEventLeftMouseUp = 2,
	kCGEventRightMouseDown = 3,
	kCGEventRightMouseUp = 4,
	kCGEventMouseMoved = 5,
	kCGEventLeftMouseDragged = 6,
	kCGEventRightMouseDragged = 7,
	kCGEventKeyDown = 10,
	kCGEventKeyUp = 11,
	kCGEventFlagsChanged = 12,
	kCGEventScrollWheel = 22,
	kCGEventTabletPointer = 23,
	kCGEventTabletProximity = 24,
	kCGEventOtherMouseDown = 25,
	kCGEventOtherMouseUp = 26,
	kCGEventOtherMouseDragged = 27
};
#define kCGEventTapDisabledByTimeout ((CGEventType)0xFFFFFFFE)
#define kCGEventTapDisabledByUserInput ((CGEventType)0xFFFFFFFF)
typedef uint32_t CGEventType;

/* Any event type, for CGEventSourceSecondsSinceLastEventType. */
#define kCGAnyInputEventType ((CGEventType)(~0))

typedef uint64_t CGEventTimestamp;

/* The fields of an event. */
enum {
	kCGMouseEventNumber = 0,
	kCGMouseEventClickState = 1,
	kCGMouseEventPressure = 2,
	kCGMouseEventButtonNumber = 3,
	kCGMouseEventDeltaX = 4,
	kCGMouseEventDeltaY = 5,
	kCGMouseEventInstantMouser = 6,
	kCGMouseEventSubtype = 7,
	kCGKeyboardEventAutorepeat = 8,
	kCGKeyboardEventKeycode = 9,
	kCGKeyboardEventKeyboardType = 10,
	kCGScrollWheelEventDeltaAxis1 = 11,
	kCGScrollWheelEventDeltaAxis2 = 12,
	kCGScrollWheelEventDeltaAxis3 = 13,
	kCGScrollWheelEventFixedPtDeltaAxis1 = 93,
	kCGScrollWheelEventFixedPtDeltaAxis2 = 94,
	kCGScrollWheelEventFixedPtDeltaAxis3 = 95,
	kCGScrollWheelEventPointDeltaAxis1 = 96,
	kCGScrollWheelEventPointDeltaAxis2 = 97,
	kCGScrollWheelEventPointDeltaAxis3 = 98,
	kCGScrollWheelEventInstantMouser = 14,
	kCGTabletEventPointX = 15,
	kCGTabletEventPointY = 16,
	kCGTabletEventPointZ = 17,
	kCGTabletEventPointButtons = 18,
	kCGTabletEventPointPressure = 19,
	kCGTabletEventTiltX = 20,
	kCGTabletEventTiltY = 21,
	kCGTabletEventRotation = 22,
	kCGTabletEventTangentialPressure = 23,
	kCGTabletEventDeviceID = 24,
	kCGTabletEventVendor1 = 25,
	kCGTabletEventVendor2 = 26,
	kCGTabletEventVendor3 = 27,
	kCGTabletProximityEventVendorID = 28,
	kCGTabletProximityEventTabletID = 29,
	kCGTabletProximityEventPointerID = 30,
	kCGTabletProximityEventDeviceID = 31,
	kCGTabletProximityEventSystemTabletID = 32,
	kCGTabletProximityEventVendorPointerType = 33,
	kCGTabletProximityEventVendorPointerSerialNumber = 34,
	kCGTabletProximityEventVendorUniqueID = 35,
	kCGTabletProximityEventCapabilityMask = 36,
	kCGTabletProximityEventPointerType = 37,
	kCGTabletProximityEventEnterProximity = 38,
	kCGEventTargetProcessSerialNumber = 39,
	kCGEventTargetUnixProcessID = 40,
	kCGEventSourceUnixProcessID = 41,
	kCGEventSourceUserData = 42,
	kCGEventSourceUserID = 43,
	kCGEventSourceGroupID = 44,
	kCGEventSourceStateID = 45,
	kCGScrollWheelEventIsContinuous = 88
};
typedef uint32_t CGEventField;

/* The subtypes of a mouse event. */
enum {
	kCGEventMouseSubtypeDefault = 0,
	kCGEventMouseSubtypeTabletPoint = 1,
	kCGEventMouseSubtypeTabletProximity = 2
};
typedef uint32_t CGEventMouseSubtype;

/* Where an event tap is. */
enum {
	kCGHIDEventTap = 0,
	kCGSessionEventTap,
	kCGAnnotatedSessionEventTap
};
typedef uint32_t CGEventTapLocation;

/* Where a new tap goes in the list of taps. */
enum {
	kCGHeadInsertEventTap = 0,
	kCGTailAppendEventTap
};
typedef uint32_t CGEventTapPlacement;

/* The options of an event tap. */
enum {
	kCGEventTapOptionDefault = 0x00000000,
	kCGEventTapOptionListenOnly = 0x00000001
};
typedef uint32_t CGEventTapOptions;

/* A mask of event types. */
typedef uint64_t CGEventMask;
#define CGEventMaskBit(eventType) ((CGEventMask)1 << (eventType))
#define kCGEventMaskForAllEvents (~(CGEventMask)0)

/* The function that an event tap calls for each event. */
typedef CGEventRef (*CGEventTapCallBack)(CGEventTapProxy proxy, CGEventType type, CGEventRef event, void *refcon);

/* The information about an event tap, from CGGetEventTapList. */
struct __CGEventTapInformation {
	uint32_t eventTapID;
	CGEventTapLocation tapPoint;
	CGEventTapOptions options;
	CGEventMask eventsOfInterest;
	pid_t tappingProcess;
	pid_t processBeingTapped;
	bool enabled;
	float minUsecLatency;
	float avgUsecLatency;
	float maxUsecLatency;
};
typedef struct __CGEventTapInformation CGEventTapInformation;

/* The notifications of notify(3) when an event tap is added or removed. */
#define kCGNotifyEventTapAdded "com.apple.coregraphics.eventTapAdded"
#define kCGNotifyEventTapRemoved "com.apple.coregraphics.eventTapRemoved"

/* The states that an event source can use. */
enum {
	kCGEventSourceStatePrivate = -1,
	kCGEventSourceStateCombinedSessionState = 0,
	kCGEventSourceStateHIDSystemState = 1
};
typedef uint32_t CGEventSourceStateID;

typedef uint32_t CGEventSourceKeyboardType;

CG_EXTERN_C_END

#endif
