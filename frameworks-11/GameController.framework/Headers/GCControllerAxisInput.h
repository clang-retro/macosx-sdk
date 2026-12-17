/*
 * GCControllerAxisInput.h: an axis, with a value from -1 to 1.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <GameController/GCControllerElement.h>

@class GCControllerAxisInput;

/* The block that runs when the value of an axis changes. */
typedef void (^GCControllerAxisValueChangedHandler)(GCControllerAxisInput *axis, float value);

@interface GCControllerAxisInput : GCControllerElement
@property (nonatomic, copy) GCControllerAxisValueChangedHandler valueChangedHandler;
@property (nonatomic, readonly) float value;
- (void)setValue:(float)value;
@end
