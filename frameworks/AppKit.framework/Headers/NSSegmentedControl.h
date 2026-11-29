/*
 * NSSegmentedControl.h: a row of buttons in one control (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <AppKit/NSSegmentedCell.h>

/* The styles of a segmented control (10.5 and later). */
typedef enum {
	NSSegmentStyleAutomatic = 0,
	NSSegmentStyleRounded = 1,
	NSSegmentStyleTexturedRounded = 2,
	NSSegmentStyleRoundRect = 3,
	NSSegmentStyleTexturedSquare = 4,
	NSSegmentStyleCapsule = 5,
	NSSegmentStyleSmallSquare = 6
} NSSegmentStyle;

/* A segmented control: a control with an NSSegmentedCell. */
@interface NSSegmentedControl : NSControl {
@private
	void *_retro_NSSegmentedControl_reserved[4];
}
- (void)setSegmentCount:(int)count;
- (int)segmentCount;
- (void)setSelectedSegment:(int)selectedSegment;
- (int)selectedSegment;
- (BOOL)selectSegmentWithTag:(int)tag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setWidth:(float)width forSegment:(int)segment;
- (float)widthForSegment:(int)segment;
- (void)setImage:(NSImage *)image forSegment:(int)segment;
- (NSImage *)imageForSegment:(int)segment;
- (void)setLabel:(NSString *)label forSegment:(int)segment;
- (NSString *)labelForSegment:(int)segment;
- (void)setMenu:(NSMenu *)menu forSegment:(int)segment;
- (NSMenu *)menuForSegment:(int)segment;
- (void)setSelected:(BOOL)selected forSegment:(int)segment;
- (BOOL)isSelectedForSegment:(int)segment;
- (void)setEnabled:(BOOL)enabled forSegment:(int)segment;
- (BOOL)isEnabledForSegment:(int)segment;
- (void)setSegmentStyle:(NSSegmentStyle)segmentStyle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSSegmentStyle)segmentStyle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
