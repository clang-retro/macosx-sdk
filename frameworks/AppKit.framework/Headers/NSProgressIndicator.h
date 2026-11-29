/*
 * NSProgressIndicator.h: progress bars and spinning wheels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>
#import <AppKit/NSCell.h>
#import <Foundation/NSDate.h>

/* The thickness values of 10.0 to 10.2. */
typedef enum _NSProgressIndicatorThickness {
	NSProgressIndicatorPreferredThickness = 14,
	NSProgressIndicatorPreferredSmallThickness = 10,
	NSProgressIndicatorPreferredLargeThickness = 18,
	NSProgressIndicatorPreferredAquaThickness = 12
} NSProgressIndicatorThickness;

/* The styles of a progress indicator (10.2 and later). */
typedef enum _NSProgressIndicatorStyle {
	NSProgressIndicatorBarStyle = 0,
	NSProgressIndicatorSpinningStyle = 1
} NSProgressIndicatorStyle;

/* A view that shows the progress of a task. */
@interface NSProgressIndicator : NSView {
@private
	void *_retro_NSProgressIndicator_reserved[16];
}
- (BOOL)isIndeterminate;
- (void)setIndeterminate:(BOOL)flag;
- (BOOL)isBezeled;
- (void)setBezeled:(BOOL)flag;
- (NSControlTint)controlTint;
- (void)setControlTint:(NSControlTint)tint;
- (NSControlSize)controlSize;
- (void)setControlSize:(NSControlSize)size;
- (double)doubleValue;
- (void)setDoubleValue:(double)doubleValue;
- (void)incrementBy:(double)delta;
- (double)minValue;
- (double)maxValue;
- (void)setMinValue:(double)newMinimum;
- (void)setMaxValue:(double)newMaximum;
- (NSTimeInterval)animationDelay;
- (void)setAnimationDelay:(NSTimeInterval)delay;
- (BOOL)usesThreadedAnimation;
- (void)setUsesThreadedAnimation:(BOOL)threadedAnimation;
- (void)startAnimation:(id)sender;
- (void)stopAnimation:(id)sender;
- (void)animate:(id)sender;
- (void)setStyle:(NSProgressIndicatorStyle)style AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSProgressIndicatorStyle)style AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)sizeToFit AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (BOOL)isDisplayedWhenStopped AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setDisplayedWhenStopped:(BOOL)isDisplayed AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
@end
