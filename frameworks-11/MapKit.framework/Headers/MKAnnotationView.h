/*
 * MKAnnotationView.h: the views that show annotations on a map.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MapKit documentation.
 */
#import <MapKit/MKAnnotation.h>

/* The drag state of an annotation view. */
enum {
	MKAnnotationViewDragStateNone = 0,
	MKAnnotationViewDragStateStarting = 1,
	MKAnnotationViewDragStateDragging = 2,
	MKAnnotationViewDragStateCanceling = 3,
	MKAnnotationViewDragStateEnding = 4
};
typedef NSUInteger MKAnnotationViewDragState;

/* The notification that a callout changed. */
MK_EXTERN NSString * const MKAnnotationCalloutInfoDidChangeNotification;

@interface MKAnnotationView : NSView
- (instancetype)initWithAnnotation:(id <MKAnnotation>)annotation reuseIdentifier:(NSString *)reuseIdentifier;
@property (nonatomic, readonly) NSString *reuseIdentifier;
- (void)prepareForReuse;
- (void)prepareForDisplay;
@property (nonatomic, retain) id <MKAnnotation> annotation;
@property (nonatomic, retain) NSImage *image;
@property (nonatomic) CGPoint centerOffset;
@property (nonatomic) CGPoint calloutOffset;
@property (nonatomic, getter=isEnabled) BOOL enabled;
@property (nonatomic, getter=isHighlighted) BOOL highlighted;
@property (nonatomic, getter=isSelected) BOOL selected;
- (void)setSelected:(BOOL)selected animated:(BOOL)animated;
@property (nonatomic) BOOL canShowCallout;
@property (nonatomic, retain) NSView *leftCalloutAccessoryView;
@property (nonatomic, retain) NSView *rightCalloutAccessoryView;
@property (nonatomic, retain) NSView *detailCalloutAccessoryView;
@property (nonatomic, getter=isDraggable) BOOL draggable;
@property (nonatomic) MKAnnotationViewDragState dragState;
- (void)setDragState:(MKAnnotationViewDragState)newDragState animated:(BOOL)animated;
@end

/* An annotation view that shows a pin. */
@interface MKPinAnnotationView : MKAnnotationView
+ (NSColor *)redPinColor;
+ (NSColor *)greenPinColor;
+ (NSColor *)purplePinColor;
@property (nonatomic, retain) NSColor *pinTintColor;
@property (nonatomic) BOOL animatesDrop;
@end
