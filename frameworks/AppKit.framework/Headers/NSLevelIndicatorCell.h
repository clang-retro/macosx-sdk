/*
 * NSLevelIndicatorCell.h: the cells of level indicators (10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>
#import <AppKit/NSSliderCell.h>

/* The styles of a level indicator. */
typedef enum {
	NSRelevancyLevelIndicatorStyle,
	NSContinuousCapacityLevelIndicatorStyle,
	NSDiscreteCapacityLevelIndicatorStyle,
	NSRatingLevelIndicatorStyle
} NSLevelIndicatorStyle;

/* The cell of a level indicator: a value, a warning value and a
   critical value. */
@interface NSLevelIndicatorCell : NSActionCell {
@private
	void *_retro_NSLevelIndicatorCell_reserved[21];
}
- (id)initWithLevelIndicatorStyle:(NSLevelIndicatorStyle)levelIndicatorStyle;
- (NSLevelIndicatorStyle)levelIndicatorStyle;
- (void)setLevelIndicatorStyle:(NSLevelIndicatorStyle)levelIndicatorStyle;
- (double)minValue;
- (void)setMinValue:(double)minValue;
- (double)maxValue;
- (void)setMaxValue:(double)maxValue;
- (double)warningValue;
- (void)setWarningValue:(double)warningValue;
- (double)criticalValue;
- (void)setCriticalValue:(double)criticalValue;
- (void)setTickMarkPosition:(NSTickMarkPosition)position;
- (NSTickMarkPosition)tickMarkPosition;
- (void)setNumberOfTickMarks:(int)count;
- (int)numberOfTickMarks;
- (void)setNumberOfMajorTickMarks:(int)count;
- (int)numberOfMajorTickMarks;
- (NSRect)rectOfTickMarkAtIndex:(int)index;
- (double)tickMarkValueAtIndex:(int)index;
- (void)setImage:(NSImage *)image;
@end
