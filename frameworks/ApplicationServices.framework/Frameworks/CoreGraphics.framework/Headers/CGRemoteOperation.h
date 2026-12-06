/*
 * CGRemoteOperation.h: screen refresh, cursor and event posting for remote control.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGREMOTEOPERATION_H_
#define CGREMOTEOPERATION_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGError.h>
#include <CoreGraphics/CGGeometry.h>
#include <mach/boolean.h>

CG_EXTERN_C_BEGIN

typedef CGError CGEventErr;
#define CGEventNoErr kCGErrorSuccess

typedef uint32_t CGRectCount;
typedef uint32_t CGButtonCount;
typedef uint32_t CGWheelCount;
typedef uint16_t CGCharCode;
typedef uint16_t CGKeyCode;

/* The function that Quartz calls when parts of the screen change. */
typedef void (*CGScreenRefreshCallback)(CGRectCount count, const CGRect *rectArray, void *userParameter);

CG_EXTERN CGError CGRegisterScreenRefreshCallback(CGScreenRefreshCallback function, void *userParameter);
CG_EXTERN void CGUnregisterScreenRefreshCallback(CGScreenRefreshCallback function, void *userParameter);
CG_EXTERN CGError CGWaitForScreenRefreshRects(CGRect **pRectArray, CGRectCount *pCount);

/* The kinds of a screen update (10.3 and later). */
enum {
	kCGScreenUpdateOperationRefresh = 0,
	kCGScreenUpdateOperationMove = (1 << 0)
};
#define kCGScreenUpdateOperationReducedDirtyRectangleCount (1u << 31)
typedef uint32_t CGScreenUpdateOperation;

/* The distance that a part of the screen moved. */
struct CGScreenUpdateMoveDelta {
	int32_t dX;
	int32_t dY;
};
typedef struct CGScreenUpdateMoveDelta CGScreenUpdateMoveDelta;

/* The function that Quartz calls when parts of the screen move. */
typedef void (*CGScreenUpdateMoveCallback)(CGScreenUpdateMoveDelta delta, size_t count, const CGRect *rectArray, void *userParameter);

CG_EXTERN CGError CGScreenRegisterMoveCallback(CGScreenUpdateMoveCallback function, void *userParameter) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGScreenUnregisterMoveCallback(CGScreenUpdateMoveCallback function, void *userParameter) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGError CGWaitForScreenUpdateRects(CGScreenUpdateOperation requestedOperations, CGScreenUpdateOperation *currentOperation, CGRect **pRectArray, size_t *pCount, CGScreenUpdateMoveDelta *pDelta) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGReleaseScreenRefreshRects(CGRect *rectArray);

/* The cursor. */
CG_EXTERN boolean_t CGCursorIsVisible(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN boolean_t CGCursorIsDrawnInFramebuffer(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGError CGWarpMouseCursorPosition(CGPoint newCursorPosition);
CG_EXTERN CGError CGAssociateMouseAndMouseCursorPosition(boolean_t connected);
CG_EXTERN CFMachPortRef CGWindowServerCFMachPort(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Post events. */
CG_EXTERN CGError CGPostMouseEvent(CGPoint mouseCursorPosition, boolean_t updateMouseCursorPosition, CGButtonCount buttonCount, boolean_t mouseButtonDown, ...);
CG_EXTERN CGError CGPostScrollWheelEvent(CGWheelCount wheelCount, int32_t wheel1, ...);
CG_EXTERN CGError CGPostKeyboardEvent(CGCharCode keyChar, CGKeyCode virtualKey, boolean_t keyDown);

/* Local events while remote events come. */
enum {
	kCGEventFilterMaskPermitLocalMouseEvents = 0x00000001,
	kCGEventFilterMaskPermitLocalKeyboardEvents = 0x00000002,
	kCGEventFilterMaskPermitSystemDefinedEvents = 0x00000004
};
typedef uint32_t CGEventFilterMask;
enum {
	kCGEventFilterMaskPermitAllEvents = (kCGEventFilterMaskPermitLocalMouseEvents |
	                                     kCGEventFilterMaskPermitLocalKeyboardEvents |
	                                     kCGEventFilterMaskPermitSystemDefinedEvents)
};

enum {
	kCGEventSuppressionStateSuppressionInterval = 0,
	kCGEventSuppressionStateRemoteMouseDrag,
	kCGNumberOfEventSuppressionStates
};
typedef uint32_t CGEventSuppressionState;

CG_EXTERN CGError CGInhibitLocalEvents(boolean_t doInhibit);
CG_EXTERN CGError CGSetLocalEventsSuppressionInterval(CFTimeInterval seconds);
CG_EXTERN CGError CGEnableEventStateCombining(boolean_t doCombineState) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN CGError CGSetLocalEventsFilterDuringSuppressionState(CGEventFilterMask filter, CGEventSuppressionState state) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The old spelling of CGSetLocalEventsFilterDuringSuppressionState. */
CG_EXTERN CGError CGSetLocalEventsFilterDuringSupressionState(CGEventFilterMask filter, CGEventSuppressionState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Return a send right to the port of the window server (10.8 and later). */
CG_EXTERN mach_port_t CGWindowServerCreateServerPort(void) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
