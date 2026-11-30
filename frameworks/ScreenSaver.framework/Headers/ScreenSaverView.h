/*
 * ScreenSaverView.h: the base class of the views of screen saver
 * modules, and helper functions for random values and rectangles.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Screen Saver documentation.
 */
#import <AppKit/AppKit.h>
#include <stdlib.h>
#include <limits.h>

@interface ScreenSaverView : NSView
{
@private
	NSTimer *_animationTimer;
	NSTimeInterval _timeInterval;
	BOOL _isPreview;
	void *_reserved1;
	void *_reserved2;
	void *_reserved3;
	void *_reserved4;
	void *_reserved5;
	void *_reserved6;
	void *_reserved7;
	void *_reserved8;
	void *_reserved9;
}
+ (NSBackingStoreType)backingStoreType;
+ (BOOL)performGammaFade;
- (id)initWithFrame:(NSRect)frame isPreview:(BOOL)isPreview;

/* Animation. */
- (NSTimeInterval)animationTimeInterval;
- (void)setAnimationTimeInterval:(NSTimeInterval)timeInterval;
- (void)startAnimation;
- (void)stopAnimation;
- (BOOL)isAnimating;
- (void)animateOneFrame;
- (void)drawRect:(NSRect)rect;

/* Options. */
- (BOOL)hasConfigureSheet;
- (NSWindow *)configureSheet;
- (BOOL)isPreview;
@end

/* Return a random integer from a to b, both included. */
static __inline__ int SSRandomIntBetween(int a, int b)
{
	int lo = a < b ? a : b;
	int hi = a < b ? b : a;
	unsigned long span = (unsigned long)((long)hi - (long)lo) + 1;
	return lo + (int)((unsigned long)random() % span);
}

/* Return a random number from a to b. */
static __inline__ float SSRandomFloatBetween(float a, float b)
{
	return a + (b - a) * ((float)random() / (float)LONG_MAX);
}

/* Return a random origin for a rectangle of the given size, so that the
   rectangle is in rect. */
static __inline__ NSPoint SSRandomPointForSizeWithinRect(NSSize size, NSRect rect)
{
	return NSMakePoint(SSRandomFloatBetween(rect.origin.x, rect.origin.x + rect.size.width - size.width),
	    SSRandomFloatBetween(rect.origin.y, rect.origin.y + rect.size.height - size.height));
}

/* Return innerRect moved to the center of outerRect. */
static __inline__ NSRect SSCenteredRectInRect(NSRect innerRect, NSRect outerRect)
{
	innerRect.origin.x = outerRect.origin.x + (outerRect.size.width - innerRect.size.width) / 2.0f;
	innerRect.origin.y = outerRect.origin.y + (outerRect.size.height - innerRect.size.height) / 2.0f;
	return innerRect;
}
