/*
 * NSStackView.h: a view that arranges its views in a row or a column
 * (10.9 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <AppKit/NSView.h>
#import <AppKit/NSLayoutConstraint.h>
#import <AppKit/NSUserInterfaceLayout.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090

@class NSArray;
@protocol NSStackViewDelegate;

/* The area of the stack view that a view goes in. */
enum {
	NSStackViewGravityTop = 1,
	NSStackViewGravityLeading = 1,
	NSStackViewGravityCenter = 2,
	NSStackViewGravityBottom = 3,
	NSStackViewGravityTrailing = 3
};
typedef NSInteger NSStackViewGravity;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
/* How the stack view divides the space between the arranged views
 * (10.11 and later). */
enum {
	NSStackViewDistributionGravityAreas = -1,
	NSStackViewDistributionFill = 0,
	NSStackViewDistributionFillEqually = 1,
	NSStackViewDistributionFillProportionally = 2,
	NSStackViewDistributionEqualSpacing = 3,
	NSStackViewDistributionEqualCentering = 4
};
typedef NSInteger NSStackViewDistribution;
#endif

/* When the stack view can detach a view that does not fit. */
typedef float NSStackViewVisibilityPriority;
#define NSStackViewVisibilityPriorityMustHold 1000.0f
#define NSStackViewVisibilityPriorityDetachOnlyIfNecessary 900.0f
#define NSStackViewVisibilityPriorityNotVisible 0.0f

/* The spacing value that means: use the default spacing. */
#define NSStackViewSpacingUseDefault 3.40282347e+38F

/* A view that arranges its views in a row or a column with constraints. */
@interface NSStackView : NSView
+ (id)stackViewWithViews:(NSArray *)views;
@property (assign) id <NSStackViewDelegate> delegate;
@property NSUserInterfaceLayoutOrientation orientation;
@property NSLayoutAttribute alignment;
@property NSEdgeInsets edgeInsets;
@property CGFloat spacing;
@property BOOL hasEqualSpacing;

/* The views of the gravity areas (the API of 10.9). */
- (void)addView:(NSView *)view inGravity:(NSStackViewGravity)gravity;
- (void)insertView:(NSView *)view atIndex:(NSUInteger)index inGravity:(NSStackViewGravity)gravity;
- (void)removeView:(NSView *)view;
- (NSArray *)viewsInGravity:(NSStackViewGravity)gravity;
- (void)setViews:(NSArray *)views inGravity:(NSStackViewGravity)gravity;
@property (readonly, copy) NSArray *views;
@property (readonly, copy) NSArray *detachedViews;

- (void)setVisibilityPriority:(NSStackViewVisibilityPriority)priority forView:(NSView *)view;
- (NSStackViewVisibilityPriority)visibilityPriorityForView:(NSView *)view;
- (void)setCustomSpacing:(CGFloat)spacing afterView:(NSView *)view;
- (CGFloat)customSpacingAfterView:(NSView *)view;
- (NSLayoutPriority)clippingResistancePriorityForOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)setClippingResistancePriority:(NSLayoutPriority)priority forOrientation:(NSLayoutConstraintOrientation)orientation;
- (NSLayoutPriority)huggingPriorityForOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)setHuggingPriority:(NSLayoutPriority)priority forOrientation:(NSLayoutConstraintOrientation)orientation;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
/* The arranged views (10.11 and later). */
@property NSStackViewDistribution distribution;
@property BOOL detachesHiddenViews;
@property (readonly, copy) NSArray *arrangedSubviews;
- (void)addArrangedSubview:(NSView *)view;
- (void)insertArrangedSubview:(NSView *)view atIndex:(NSInteger)index;
- (void)removeArrangedSubview:(NSView *)view;
#endif
@end

/* The methods that a delegate of a stack view can have. */
@protocol NSStackViewDelegate <NSObject>
@optional
- (void)stackView:(NSStackView *)stackView willDetachViews:(NSArray *)views;
- (void)stackView:(NSStackView *)stackView didReattachViews:(NSArray *)views;
@end

#endif
