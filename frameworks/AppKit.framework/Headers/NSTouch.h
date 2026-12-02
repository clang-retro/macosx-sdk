/*
 * NSTouch.h: one touch of a finger on a trackpad (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class NSView;

/* The phases of a touch, as masks. */
enum {
	NSTouchPhaseBegan = 1U << 0,
	NSTouchPhaseMoved = 1U << 1,
	NSTouchPhaseStationary = 1U << 2,
	NSTouchPhaseEnded = 1U << 3,
	NSTouchPhaseCancelled = 1U << 4,
	NSTouchPhaseTouching = NSTouchPhaseBegan | NSTouchPhaseMoved | NSTouchPhaseStationary,
	NSTouchPhaseAny = NSUIntegerMax
};
typedef NSUInteger NSTouchPhase;

/* One touch. */
@interface NSTouch : NSObject <NSCopying> {
@private
	void *_retro_NSTouch_reserved[10];
}
/* Return an object that identifies the touch during its life. */
- (id <NSObject, NSCopying>)identity;
/* Return the phase of the touch. */
- (NSTouchPhase)phase;
/* Return the position on the device, from 0,0 (lower left) to 1,1. */
- (NSPoint)normalizedPosition;
/* Return YES when the touch is resting on the device. */
- (BOOL)isResting;
/* Return the device of the touch. */
- (id)device;
/* Return the size of the device, in points. */
- (NSSize)deviceSize;
@end
#endif
