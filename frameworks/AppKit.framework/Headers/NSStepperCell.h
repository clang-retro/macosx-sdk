/*
 * NSStepperCell.h: the cells of steppers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>

/* The cell of a stepper: a value that two arrows make larger or
   smaller. */
@interface NSStepperCell : NSActionCell {
@private
	void *_retro_NSStepperCell_reserved[13];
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
