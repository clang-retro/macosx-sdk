/*
 * NSEvent.h: the events of the window server: keys, mouse and more.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSGraphicsContext, NSWindow, NSString;

/* The kinds of events. */
typedef enum _NSEventType {
	NSLeftMouseDown = 1,
	NSLeftMouseUp = 2,
	NSRightMouseDown = 3,
	NSRightMouseUp = 4,
	NSMouseMoved = 5,
	NSLeftMouseDragged = 6,
	NSRightMouseDragged = 7,
	NSMouseEntered = 8,
	NSMouseExited = 9,
	NSKeyDown = 10,
	NSKeyUp = 11,
	NSFlagsChanged = 12,
	NSAppKitDefined = 13,
	NSSystemDefined = 14,
	NSApplicationDefined = 15,
	NSPeriodic = 16,
	NSCursorUpdate = 17,
	NSScrollWheel = 22,
	NSTabletPoint = 23,
	NSTabletProximity = 24,
	NSOtherMouseDown = 25,
	NSOtherMouseUp = 26,
	NSOtherMouseDragged = 27
} NSEventType;

/* The masks of the event kinds, for nextEventMatchingMask:. */
enum {
	NSLeftMouseDownMask = 1 << NSLeftMouseDown,
	NSLeftMouseUpMask = 1 << NSLeftMouseUp,
	NSRightMouseDownMask = 1 << NSRightMouseDown,
	NSRightMouseUpMask = 1 << NSRightMouseUp,
	NSMouseMovedMask = 1 << NSMouseMoved,
	NSLeftMouseDraggedMask = 1 << NSLeftMouseDragged,
	NSRightMouseDraggedMask = 1 << NSRightMouseDragged,
	NSMouseEnteredMask = 1 << NSMouseEntered,
	NSMouseExitedMask = 1 << NSMouseExited,
	NSKeyDownMask = 1 << NSKeyDown,
	NSKeyUpMask = 1 << NSKeyUp,
	NSFlagsChangedMask = 1 << NSFlagsChanged,
	NSAppKitDefinedMask = 1 << NSAppKitDefined,
	NSSystemDefinedMask = 1 << NSSystemDefined,
	NSApplicationDefinedMask = 1 << NSApplicationDefined,
	NSPeriodicMask = 1 << NSPeriodic,
	NSCursorUpdateMask = 1 << NSCursorUpdate,
	NSScrollWheelMask = 1 << NSScrollWheel,
	NSTabletPointMask = 1 << NSTabletPoint,
	NSTabletProximityMask = 1 << NSTabletProximity,
	NSOtherMouseDownMask = 1 << NSOtherMouseDown,
	NSOtherMouseUpMask = 1 << NSOtherMouseUp,
	NSOtherMouseDraggedMask = 1 << NSOtherMouseDragged,
	NSAnyEventMask = 0xffffffffU
};

/* The modifier flags of -modifierFlags. */
enum {
	NSAlphaShiftKeyMask = 1 << 16,
	NSShiftKeyMask = 1 << 17,
	NSControlKeyMask = 1 << 18,
	NSAlternateKeyMask = 1 << 19,
	NSCommandKeyMask = 1 << 20,
	NSNumericPadKeyMask = 1 << 21,
	NSHelpKeyMask = 1 << 22,
	NSFunctionKeyMask = 1 << 23,
	NSDeviceIndependentModifierFlagsMask = 0xffff0000U
};

/* One event. */
@interface NSEvent : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSEvent_reserved[14];
}
- (NSEventType)type;
- (unsigned int)modifierFlags;
- (NSTimeInterval)timestamp;
- (NSWindow *)window;
- (int)windowNumber;
- (NSGraphicsContext *)context;
- (int)clickCount;
- (int)buttonNumber;
- (int)eventNumber;
- (float)pressure;
- (NSPoint)locationInWindow;
- (float)deltaX;
- (float)deltaY;
- (float)deltaZ;
- (NSString *)characters;
- (NSString *)charactersIgnoringModifiers;
- (BOOL)isARepeat;
- (unsigned short)keyCode;
- (int)trackingNumber;
- (void *)userData;
- (short)subtype;
- (int)data1;
- (int)data2;
+ (void)startPeriodicEventsAfterDelay:(NSTimeInterval)delay withPeriod:(NSTimeInterval)period;
+ (void)stopPeriodicEvents;
+ (NSEvent *)mouseEventWithType:(NSEventType)type location:(NSPoint)location modifierFlags:(unsigned int)flags
		      timestamp:(NSTimeInterval)time windowNumber:(int)wNum context:(NSGraphicsContext *)context
		    eventNumber:(int)eNum clickCount:(int)cNum pressure:(float)pressure;
+ (NSEvent *)keyEventWithType:(NSEventType)type location:(NSPoint)location modifierFlags:(unsigned int)flags
		    timestamp:(NSTimeInterval)time windowNumber:(int)wNum context:(NSGraphicsContext *)context
		   characters:(NSString *)keys charactersIgnoringModifiers:(NSString *)ukeys isARepeat:(BOOL)flag
		      keyCode:(unsigned short)code;
+ (NSEvent *)otherEventWithType:(NSEventType)type location:(NSPoint)location modifierFlags:(unsigned int)flags
		      timestamp:(NSTimeInterval)time windowNumber:(int)wNum context:(NSGraphicsContext *)context
			subtype:(short)subtype data1:(int)d1 data2:(int)d2;
+ (NSPoint)mouseLocation;
@end

/* The characters of the function keys, in the Unicode private area. */
enum {
	NSUpArrowFunctionKey = 0xF700,
	NSDownArrowFunctionKey = 0xF701,
	NSLeftArrowFunctionKey = 0xF702,
	NSRightArrowFunctionKey = 0xF703,
	NSF1FunctionKey = 0xF704,
	NSDeleteFunctionKey = 0xF728,
	NSHomeFunctionKey = 0xF729,
	NSEndFunctionKey = 0xF72B,
	NSPageUpFunctionKey = 0xF72C,
	NSPageDownFunctionKey = 0xF72D
};
