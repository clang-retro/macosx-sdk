/*
 * NSGestureRecognizer.h: objects that find gestures in the events of a
 * view (10.10 and later), and the standard recognizers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000

@class NSEvent, NSView;
@protocol NSGestureRecognizerDelegate;

/* The state of a recognizer. */
enum {
	NSGestureRecognizerStatePossible = 0,
	NSGestureRecognizerStateBegan = 1,
	NSGestureRecognizerStateChanged = 2,
	NSGestureRecognizerStateEnded = 3,
	NSGestureRecognizerStateCancelled = 4,
	NSGestureRecognizerStateFailed = 5,
	NSGestureRecognizerStateRecognized = NSGestureRecognizerStateEnded
};
typedef NSInteger NSGestureRecognizerState;

/* The base class of the recognizers. It sends its action to its target
 * when the state changes. */
@interface NSGestureRecognizer : NSObject <NSCoding>
- (id)initWithTarget:(id)target action:(SEL)action;
@property (assign) id target;
@property SEL action;
@property (readonly) NSGestureRecognizerState state;
@property (assign) id <NSGestureRecognizerDelegate> delegate;
@property (getter=isEnabled) BOOL enabled;
@property (readonly, assign) NSView *view;
@property BOOL delaysPrimaryMouseButtonEvents;
@property BOOL delaysSecondaryMouseButtonEvents;
@property BOOL delaysOtherMouseButtonEvents;
@property BOOL delaysKeyEvents;
@property BOOL delaysMagnificationEvents;
@property BOOL delaysRotationEvents;
/* The location of the gesture in the coordinates of VIEW (nil: the window). */
- (NSPoint)locationInView:(NSView *)view;
@end

/* The methods that a delegate of a recognizer can have. */
@protocol NSGestureRecognizerDelegate <NSObject>
@optional
- (BOOL)gestureRecognizer:(NSGestureRecognizer *)gestureRecognizer shouldAttemptToRecognizeWithEvent:(NSEvent *)event;
- (BOOL)gestureRecognizerShouldBegin:(NSGestureRecognizer *)gestureRecognizer;
- (BOOL)gestureRecognizer:(NSGestureRecognizer *)gestureRecognizer
    shouldRecognizeSimultaneouslyWithGestureRecognizer:(NSGestureRecognizer *)otherGestureRecognizer;
- (BOOL)gestureRecognizer:(NSGestureRecognizer *)gestureRecognizer
    shouldRequireFailureOfGestureRecognizer:(NSGestureRecognizer *)otherGestureRecognizer;
- (BOOL)gestureRecognizer:(NSGestureRecognizer *)gestureRecognizer
    shouldBeRequiredToFailByGestureRecognizer:(NSGestureRecognizer *)otherGestureRecognizer;
@end

/* Recognizes one or more clicks. */
@interface NSClickGestureRecognizer : NSGestureRecognizer
@property NSUInteger buttonMask;
@property NSInteger numberOfClicksRequired;
@end

/* Recognizes a drag with the mouse. */
@interface NSPanGestureRecognizer : NSGestureRecognizer
@property NSUInteger buttonMask;
- (NSPoint)translationInView:(NSView *)view;
- (void)setTranslation:(NSPoint)translation inView:(NSView *)view;
- (NSPoint)velocityInView:(NSView *)view;
@end

/* Recognizes a press of a mouse button that is held for a time. */
@interface NSPressGestureRecognizer : NSGestureRecognizer
@property NSUInteger buttonMask;
@property NSTimeInterval minimumPressDuration;
@property CGFloat allowableMovement;
@end

/* Recognizes a pinch on the trackpad. */
@interface NSMagnificationGestureRecognizer : NSGestureRecognizer
@property CGFloat magnification;
@end

/* Recognizes a rotation on the trackpad. */
@interface NSRotationGestureRecognizer : NSGestureRecognizer
@property CGFloat rotation;
@property CGFloat rotationInDegrees;
@end

#endif
