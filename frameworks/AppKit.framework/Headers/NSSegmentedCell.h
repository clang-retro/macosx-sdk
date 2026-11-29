/*
 * NSSegmentedCell.h: the cells of segmented controls (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>

@class NSImage, NSMenu;

/* How the segments of a control are selected. */
typedef enum {
	NSSegmentSwitchTrackingSelectOne = 0,
	NSSegmentSwitchTrackingSelectAny = 1,
	NSSegmentSwitchTrackingMomentary = 2
} NSSegmentSwitchTracking;

/* The cell of a segmented control: a row of segments. */
@interface NSSegmentedCell : NSActionCell {
@private
	void *_retro_NSSegmentedCell_reserved[12];
}
- (void)setSegmentCount:(int)count;
- (int)segmentCount;
- (void)setSelectedSegment:(int)selectedSegment;
- (int)selectedSegment;
- (BOOL)selectSegmentWithTag:(int)tag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)makeNextSegmentKey;
- (void)makePreviousSegmentKey;
- (void)setTrackingMode:(NSSegmentSwitchTracking)trackingMode;
- (NSSegmentSwitchTracking)trackingMode;
- (void)setWidth:(float)width forSegment:(int)segment;
- (float)widthForSegment:(int)segment;
- (void)setImage:(NSImage *)image forSegment:(int)segment;
- (NSImage *)imageForSegment:(int)segment;
- (void)setLabel:(NSString *)label forSegment:(int)segment;
- (NSString *)labelForSegment:(int)segment;
- (void)setSelected:(BOOL)selected forSegment:(int)segment;
- (BOOL)isSelectedForSegment:(int)segment;
- (void)setEnabled:(BOOL)enabled forSegment:(int)segment;
- (BOOL)isEnabledForSegment:(int)segment;
- (void)setMenu:(NSMenu *)menu forSegment:(int)segment;
- (NSMenu *)menuForSegment:(int)segment;
- (void)setToolTip:(NSString *)toolTip forSegment:(int)segment;
- (NSString *)toolTipForSegment:(int)segment;
- (void)setTag:(int)tag forSegment:(int)segment;
- (int)tagForSegment:(int)segment;
- (void)drawSegment:(int)segment inFrame:(NSRect)frame withView:(NSView *)controlView;
@end
