/*
 * GCControllerButtonInput.h: a button, with a value from 0 to 1.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <GameController/GCControllerElement.h>

@class GCControllerButtonInput;

/* The block that runs when the value of a button changes. */
typedef void (^GCControllerButtonValueChangedHandler)(GCControllerButtonInput *button,
	float value, BOOL pressed);

@interface GCControllerButtonInput : GCControllerElement
@property (nonatomic, copy) GCControllerButtonValueChangedHandler valueChangedHandler;
@property (nonatomic, copy) GCControllerButtonValueChangedHandler pressedChangedHandler;
@property (nonatomic, readonly) float value;
@property (nonatomic, readonly, getter=isPressed) BOOL pressed;
- (void)setValue:(float)value;
@end
