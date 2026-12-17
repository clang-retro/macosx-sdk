/*
 * GCControllerDirectionPad.h: a direction pad or a thumbstick, with two
 * axes and four buttons.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <GameController/GCControllerElement.h>

@class GCControllerAxisInput, GCControllerButtonInput, GCControllerDirectionPad;

/* The block that runs when the value of a direction pad changes. */
typedef void (^GCControllerDirectionPadValueChangedHandler)(GCControllerDirectionPad *dpad,
	float xValue, float yValue);

@interface GCControllerDirectionPad : GCControllerElement
@property (nonatomic, copy) GCControllerDirectionPadValueChangedHandler valueChangedHandler;
@property (nonatomic, readonly) GCControllerAxisInput *xAxis;
@property (nonatomic, readonly) GCControllerAxisInput *yAxis;
@property (nonatomic, readonly) GCControllerButtonInput *up;
@property (nonatomic, readonly) GCControllerButtonInput *down;
@property (nonatomic, readonly) GCControllerButtonInput *left;
@property (nonatomic, readonly) GCControllerButtonInput *right;
- (void)setValueForXAxis:(float)xAxis yAxis:(float)yAxis;
@end
