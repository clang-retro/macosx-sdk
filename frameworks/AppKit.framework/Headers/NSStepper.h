/*
 * NSStepper.h: steppers, two arrows that change a value.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <AppKit/NSStepperCell.h>

/* A stepper: a control with an NSStepperCell. */
@interface NSStepper : NSControl {
@private
	void *_retro_NSStepper_reserved[4];
}
- (double)minValue;
- (void)setMinValue:(double)minValue;
- (double)maxValue;
- (void)setMaxValue:(double)maxValue;
- (double)increment;
- (void)setIncrement:(double)increment;
- (BOOL)valueWraps;
- (void)setValueWraps:(BOOL)valueWraps;
- (BOOL)autorepeat;
- (void)setAutorepeat:(BOOL)autorepeat;
@end
