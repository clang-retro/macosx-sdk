/*
 * NSSliderCell.h: the cells of sliders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>

/* Where the tick marks of a slider are. */
typedef enum _NSTickMarkPosition {
	NSTickMarkBelow = 0,
	NSTickMarkAbove = 1,
	NSTickMarkLeft = NSTickMarkAbove,
	NSTickMarkRight = NSTickMarkBelow
} NSTickMarkPosition;

/* The kinds of slider (10.3 and later). */
typedef enum {
	NSLinearSlider = 0,
	NSCircularSlider = 1
} NSSliderType;

/* The cell of a slider: a value between a minimum and a maximum. */
@interface NSSliderCell : NSActionCell {
@private
	void *_retro_NSSliderCell_reserved[17];
}
+ (BOOL)prefersTrackingUntilMouseUp;
- (double)minValue;
- (void)setMinValue:(double)aDouble;
- (double)maxValue;
- (void)setMaxValue:(double)aDouble;
- (void)setAltIncrementValue:(double)incValue;
- (double)altIncrementValue;
- (int)isVertical;
- (void)setTitleColor:(NSColor *)newColor;
- (NSColor *)titleColor;
- (void)setTitleFont:(NSFont *)fontObj;
- (NSFont *)titleFont;
- (NSString *)title;
- (void)setTitle:(NSString *)aString;
- (void)setTitleCell:(NSCell *)aCell;
- (id)titleCell;
- (void)setKnobThickness:(float)aFloat;
- (float)knobThickness;
- (NSRect)knobRectFlipped:(BOOL)flipped;
- (void)drawKnob:(NSRect)knobRect;
- (void)drawKnob;
- (void)drawBarInside:(NSRect)aRect flipped:(BOOL)flipped;
- (NSRect)trackRect;
- (void)setSliderType:(NSSliderType)sliderType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSSliderType)sliderType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setNumberOfTickMarks:(int)count;
- (int)numberOfTickMarks;
- (void)setTickMarkPosition:(NSTickMarkPosition)position;
- (NSTickMarkPosition)tickMarkPosition;
- (void)setAllowsTickMarkValuesOnly:(BOOL)yorn;
- (BOOL)allowsTickMarkValuesOnly;
- (double)tickMarkValueAtIndex:(int)index;
- (NSRect)rectOfTickMarkAtIndex:(int)index;
- (int)indexOfTickMarkAtPoint:(NSPoint)point;
- (double)closestTickMarkValueToValue:(double)value;
@end
