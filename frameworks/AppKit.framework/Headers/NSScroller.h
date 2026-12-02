/*
 * NSScroller.h: the scroll bars of a scroll view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <AppKit/NSCell.h>

/* Where the arrows of a scroller are. */
typedef enum _NSScrollArrowPosition {
	NSScrollerArrowsMaxEnd = 0,
	NSScrollerArrowsMinEnd = 1,
	NSScrollerArrowsDefaultSetting = 0,
	NSScrollerArrowsNone = 2
} NSScrollArrowPosition;

/* Which parts of a scroller can be used. */
typedef enum _NSUsableScrollerParts {
	NSNoScrollerParts = 0,
	NSOnlyScrollerArrows = 1,
	NSAllScrollerParts = 2
} NSUsableScrollerParts;

/* The parts of a scroller. */
typedef enum _NSScrollerPart {
	NSScrollerNoPart = 0,
	NSScrollerDecrementPage = 1,
	NSScrollerKnob = 2,
	NSScrollerIncrementPage = 3,
	NSScrollerDecrementLine = 4,
	NSScrollerIncrementLine = 5,
	NSScrollerKnobSlot = 6
} NSScrollerPart;

/* The arrows of a scroller. */
typedef enum _NSScrollerArrow {
	NSScrollerIncrementArrow = 0,
	NSScrollerDecrementArrow = 1
} NSScrollerArrow;

/* A scroll bar: a knob in a slot and two arrows. */
@interface NSScroller : NSControl {
@private
	void *_retro_NSScroller_reserved[7];
}
+ (float)scrollerWidth;
+ (float)scrollerWidthForControlSize:(NSControlSize)controlSize;
- (void)drawParts;
- (NSRect)rectForPart:(NSScrollerPart)partCode;
- (void)checkSpaceForParts;
- (NSUsableScrollerParts)usableParts;
- (void)setArrowsPosition:(NSScrollArrowPosition)where;
- (NSScrollArrowPosition)arrowsPosition;
- (void)setControlTint:(NSControlTint)controlTint;
- (NSControlTint)controlTint;
- (void)setControlSize:(NSControlSize)controlSize;
- (NSControlSize)controlSize;
- (void)drawArrow:(NSScrollerArrow)whichArrow highlight:(BOOL)flag;
- (void)drawKnob;
- (void)drawKnobSlotInRect:(NSRect)slotRect highlight:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)highlight:(BOOL)flag;
- (NSScrollerPart)testPart:(NSPoint)thePoint;
- (void)trackKnob:(NSEvent *)theEvent;
- (void)trackScrollButtons:(NSEvent *)theEvent;
- (NSScrollerPart)hitPart;
- (float)knobProportion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setKnobProportion:(float)proportion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setFloatValue:(float)aFloat knobProportion:(float)proportion;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Posted when the preferred scroller style changes (10.7). */
APPKIT_EXTERN NSString *const NSPreferredScrollerStyleDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
