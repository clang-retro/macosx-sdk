/*
 * NSRulerView.h: the rulers of a scroll view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>

@class NSArray, NSEvent, NSRulerMarker, NSScrollView;

/* The orientations of a ruler. */
typedef enum {
	NSHorizontalRuler,
	NSVerticalRuler
} NSRulerOrientation;

/* A ruler: hash marks, labels, markers and an accessory view. */
@interface NSRulerView : NSView {
@private
	void *_retro_NSRulerView_reserved[16];
}
+ (void)registerUnitWithName:(NSString *)unitName abbreviation:(NSString *)abbreviation unitToPointsConversionFactor:(float)conversionFactor stepUpCycle:(NSArray *)stepUpCycle stepDownCycle:(NSArray *)stepDownCycle;
- (id)initWithScrollView:(NSScrollView *)scrollView orientation:(NSRulerOrientation)orientation;
- (void)setScrollView:(NSScrollView *)scrollView;
- (NSScrollView *)scrollView;
- (void)setOrientation:(NSRulerOrientation)orientation;
- (NSRulerOrientation)orientation;
- (float)baselineLocation;
- (float)requiredThickness;
- (void)setRuleThickness:(float)thickness;
- (float)ruleThickness;
- (void)setReservedThicknessForMarkers:(float)thickness;
- (float)reservedThicknessForMarkers;
- (void)setReservedThicknessForAccessoryView:(float)thickness;
- (float)reservedThicknessForAccessoryView;
- (void)setMeasurementUnits:(NSString *)unitName;
- (NSString *)measurementUnits;
- (void)setOriginOffset:(float)offset;
- (float)originOffset;
- (void)setClientView:(NSView *)client;
- (NSView *)clientView;
- (void)setMarkers:(NSArray *)markers;
- (void)addMarker:(NSRulerMarker *)marker;
- (void)removeMarker:(NSRulerMarker *)marker;
- (NSArray *)markers;
- (BOOL)trackMarker:(NSRulerMarker *)marker withMouseEvent:(NSEvent *)event;
- (void)setAccessoryView:(NSView *)accessory;
- (NSView *)accessoryView;
- (void)moveRulerlineFromLocation:(float)oldLocation toLocation:(float)newLocation;
- (void)invalidateHashMarks;
- (void)drawHashMarksAndLabelsInRect:(NSRect)rect;
- (void)drawMarkersInRect:(NSRect)rect;
- (BOOL)isFlipped;
@end

/* The methods that the client view of a ruler can have. */
@interface NSView (NSRulerMarkerClientViewDelegation)
- (BOOL)rulerView:(NSRulerView *)ruler shouldMoveMarker:(NSRulerMarker *)marker;
- (float)rulerView:(NSRulerView *)ruler willMoveMarker:(NSRulerMarker *)marker toLocation:(float)location;
- (void)rulerView:(NSRulerView *)ruler didMoveMarker:(NSRulerMarker *)marker;
- (BOOL)rulerView:(NSRulerView *)ruler shouldRemoveMarker:(NSRulerMarker *)marker;
- (void)rulerView:(NSRulerView *)ruler didRemoveMarker:(NSRulerMarker *)marker;
- (BOOL)rulerView:(NSRulerView *)ruler shouldAddMarker:(NSRulerMarker *)marker;
- (float)rulerView:(NSRulerView *)ruler willAddMarker:(NSRulerMarker *)marker atLocation:(float)location;
- (void)rulerView:(NSRulerView *)ruler didAddMarker:(NSRulerMarker *)marker;
- (void)rulerView:(NSRulerView *)ruler handleMouseDown:(NSEvent *)event;
- (void)rulerView:(NSRulerView *)ruler willSetClientView:(NSView *)newClient;
@end
