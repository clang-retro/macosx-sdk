/*
 * NSLayoutConstraint.h: the constraints of the Auto Layout system,
 * and the constraint methods of views and windows (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSView.h>
#import <AppKit/NSWindow.h>
#import <ApplicationServices/ApplicationServices.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSArray, NSDictionary, NSString;

/* The priority of a constraint, from 1 to 1000. */
typedef float NSLayoutPriority;
#define NSLayoutPriorityRequired 1000
#define NSLayoutPriorityDefaultHigh 750
#define NSLayoutPriorityDragThatCanResizeWindow 510
#define NSLayoutPriorityWindowSizeStayPut 500
#define NSLayoutPriorityDragThatCannotResizeWindow 490
#define NSLayoutPriorityDefaultLow 250
#define NSLayoutPriorityFittingSizeCompression 50

/* The relation of the two sides of a constraint. */
enum {
	NSLayoutRelationLessThanOrEqual = -1,
	NSLayoutRelationEqual = 0,
	NSLayoutRelationGreaterThanOrEqual = 1
};
typedef NSInteger NSLayoutRelation;

/* The attributes of the items of a constraint. */
enum {
	NSLayoutAttributeLeft = 1,
	NSLayoutAttributeRight,
	NSLayoutAttributeTop,
	NSLayoutAttributeBottom,
	NSLayoutAttributeLeading,
	NSLayoutAttributeTrailing,
	NSLayoutAttributeWidth,
	NSLayoutAttributeHeight,
	NSLayoutAttributeCenterX,
	NSLayoutAttributeCenterY,
	NSLayoutAttributeBaseline,
	NSLayoutAttributeNotAnAttribute = 0
};
typedef NSInteger NSLayoutAttribute;

/* The options of +constraintsWithVisualFormat:options:metrics:views:. */
enum {
	NSLayoutFormatAlignAllLeft = (1 << NSLayoutAttributeLeft),
	NSLayoutFormatAlignAllRight = (1 << NSLayoutAttributeRight),
	NSLayoutFormatAlignAllTop = (1 << NSLayoutAttributeTop),
	NSLayoutFormatAlignAllBottom = (1 << NSLayoutAttributeBottom),
	NSLayoutFormatAlignAllLeading = (1 << NSLayoutAttributeLeading),
	NSLayoutFormatAlignAllTrailing = (1 << NSLayoutAttributeTrailing),
	NSLayoutFormatAlignAllCenterX = (1 << NSLayoutAttributeCenterX),
	NSLayoutFormatAlignAllCenterY = (1 << NSLayoutAttributeCenterY),
	NSLayoutFormatAlignAllBaseline = (1 << NSLayoutAttributeBaseline),
	NSLayoutFormatAlignmentMask = 0xFFFF,
	NSLayoutFormatDirectionLeadingToTrailing = 0 << 16,
	NSLayoutFormatDirectionLeftToRight = 1 << 16,
	NSLayoutFormatDirectionRightToLeft = 2 << 16,
	NSLayoutFormatDirectionMask = 0x3 << 16
};
typedef NSUInteger NSLayoutFormatOptions;

/* The orientations of the constraints that affect a view. */
enum {
	NSLayoutConstraintOrientationHorizontal = 0,
	NSLayoutConstraintOrientationVertical = 1
};
typedef NSInteger NSLayoutConstraintOrientation;

/* The value of -intrinsicContentSize when a view has no intrinsic size
   in one dimension. */
APPKIT_EXTERN const CGFloat NSViewNoInstrinsicMetric AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* One constraint: item1.attribute1 = multiplier * item2.attribute2 + constant. */
@interface NSLayoutConstraint : NSObject {
@private
	void *_retro_NSLayoutConstraint_reserved[16];
}
/* Make the constraints of the visual format string FORMAT. */
+ (NSArray *)constraintsWithVisualFormat:(NSString *)format options:(NSLayoutFormatOptions)opts metrics:(NSDictionary *)metrics views:(NSDictionary *)views;
/* Make one constraint. */
+ (id)constraintWithItem:(id)view1 attribute:(NSLayoutAttribute)attr1 relatedBy:(NSLayoutRelation)relation toItem:(id)view2 attribute:(NSLayoutAttribute)attr2 multiplier:(CGFloat)multiplier constant:(CGFloat)c;
/* Get and set the priority. */
- (NSLayoutPriority)priority;
- (void)setPriority:(NSLayoutPriority)priority;
/* Get and set whether an archive keeps the constraint. */
- (BOOL)shouldBeArchived;
- (void)setShouldBeArchived:(BOOL)flag;
/* Return the items, the attributes, the relation and the multiplier. */
- (id)firstItem;
- (NSLayoutAttribute)firstAttribute;
- (NSLayoutRelation)relation;
- (id)secondItem;
- (NSLayoutAttribute)secondAttribute;
- (CGFloat)multiplier;
/* Get and set the constant. Only the constant can change after the
   constraint is made. */
- (CGFloat)constant;
- (void)setConstant:(CGFloat)constant;
@end

/* The animatable constant of a constraint. */
@interface NSLayoutConstraint (NSAnimatablePropertyContainer)
/* Return a proxy that animates the changes of the constant. */
- (id)animator;
@end

/* The constraints that a view holds. */
@interface NSView (NSConstraintBasedLayoutInstallingConstraints)
/* Return the constraints that the view holds. */
- (NSArray *)constraints;
/* Add and remove constraints. */
- (void)addConstraint:(NSLayoutConstraint *)constraint;
- (void)addConstraints:(NSArray *)constraints;
- (void)removeConstraint:(NSLayoutConstraint *)constraint;
- (void)removeConstraints:(NSArray *)constraints;
@end

/* The layout pass of a window. */
@interface NSWindow (NSConstraintBasedLayoutCoreMethods)
/* Update the constraints of the views, then lay out the views. */
- (void)updateConstraintsIfNeeded;
- (void)layoutIfNeeded;
@end

/* The layout pass of a view. */
@interface NSView (NSConstraintBasedLayoutCoreMethods)
/* Update the constraints of the view and its subviews. */
- (void)updateConstraintsForSubtreeIfNeeded;
/* Update the constraints of the view. Subclasses override it. */
- (void)updateConstraints;
/* Get and set whether the constraints must be updated. */
- (BOOL)needsUpdateConstraints;
- (void)setNeedsUpdateConstraints:(BOOL)flag;
@end

/* The conversion of the autoresizing mask to constraints. */
@interface NSView (NSConstraintBasedCompatibility)
/* Get and set whether the autoresizing mask becomes constraints. */
- (BOOL)translatesAutoresizingMaskIntoConstraints;
- (void)setTranslatesAutoresizingMaskIntoConstraints:(BOOL)flag;
/* Return YES when the class needs constraint-based layout. */
+ (BOOL)requiresConstraintBasedLayout;
@end

/* The layout of a view. */
@interface NSView (NSConstraintBasedLayoutLayering)
/* Return the rectangle of the content for the frame FRAME, and back. */
- (NSRect)alignmentRectForFrame:(NSRect)frame;
- (NSRect)frameForAlignmentRect:(NSRect)alignmentRect;
/* Return the insets of the content in the frame. */
- (NSEdgeInsets)alignmentRectInsets;
/* Return the distance from the bottom of the view to the baseline. */
- (CGFloat)baselineOffsetFromBottom;
/* Return the natural size of the content. */
- (NSSize)intrinsicContentSize;
/* Tell the layout system that the intrinsic size changed. */
- (void)invalidateIntrinsicContentSize;
/* Get and set the priorities against growth and against compression. */
- (NSLayoutPriority)contentHuggingPriorityForOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)setContentHuggingPriority:(NSLayoutPriority)priority forOrientation:(NSLayoutConstraintOrientation)orientation;
- (NSLayoutPriority)contentCompressionResistancePriorityForOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)setContentCompressionResistancePriority:(NSLayoutPriority)priority forOrientation:(NSLayoutConstraintOrientation)orientation;
@end

/* The size that satisfies the constraints. */
@interface NSView (NSConstraintBasedLayoutFittingSize)
/* Return the smallest size that satisfies the constraints. */
- (NSSize)fittingSize;
@end

/* The help to find constraint problems. */
@interface NSView (NSConstraintBasedLayoutDebugging)
/* Return the constraints that affect the layout in ORIENTATION. */
- (NSArray *)constraintsAffectingLayoutForOrientation:(NSLayoutConstraintOrientation)orientation;
/* Return YES when the constraints do not give one layout. */
- (BOOL)hasAmbiguousLayout;
/* Move the view to another layout that satisfies the constraints. */
- (void)exerciseAmbiguityInLayout;
@end

/* The help to find constraint problems in a window. */
@interface NSWindow (NSConstraintBasedLayoutDebugging)
/* Show CONSTRAINTS in the window. */
- (void)visualizeConstraints:(NSArray *)constraints;
@end
#endif
