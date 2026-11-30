/*
 * CALayer.h: the layers of Core Animation: rectangles with contents,
 * a geometry and sublayers, that the render server composites
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CAMediaTiming.h>
#import <QuartzCore/CATransform3D.h>
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@class CAAnimation, CALayerArray, CAConstraint;
@protocol CAAction;

/* The bits of autoresizingMask. */
enum CAAutoresizingMask {
	kCALayerNotSizable = 0,
	kCALayerMinXMargin = 1U << 0,
	kCALayerWidthSizable = 1U << 1,
	kCALayerMaxXMargin = 1U << 2,
	kCALayerMinYMargin = 1U << 3,
	kCALayerHeightSizable = 1U << 4,
	kCALayerMaxYMargin = 1U << 5
};

/* The bits of edgeAntialiasingMask. */
enum CAEdgeAntialiasingMask {
	kCALayerLeftEdge = 1U << 0,
	kCALayerRightEdge = 1U << 1,
	kCALayerBottomEdge = 1U << 2,
	kCALayerTopEdge = 1U << 3
};

/* A layer. The instance variables follow the published header of 10.5;
 * their size was not measured on a real system. */
@interface CALayer : NSObject <NSCoding, CAMediaTiming> {
@private
	struct _CALayerIvars {
		int32_t refcount;
		uint32_t flags;
		uintptr_t parent;
		CALayerArray *sublayers;
		CALayer *mask;
		struct _CALayerState *state;
		struct _CALayerState *previous_state;
		struct _CALayerAnimation *animations;
		struct _CALayerTransaction *transaction;
		uintptr_t slots[3];
	} _attr;
}
+ (id)layer;
- (id)init;
- (id)initWithLayer:(id)layer;
- (id)presentationLayer;
- (id)modelLayer;
+ (id)defaultValueForKey:(NSString *)key;
- (BOOL)shouldArchiveValueForKey:(NSString *)key;

- (CGRect)bounds;
- (void)setBounds:(CGRect)b;
- (CGPoint)position;
- (void)setPosition:(CGPoint)p;
- (CGFloat)zPosition;
- (void)setZPosition:(CGFloat)z;
- (CGPoint)anchorPoint;
- (void)setAnchorPoint:(CGPoint)a;
- (CATransform3D)transform;
- (void)setTransform:(CATransform3D)t;
- (CGRect)frame;
- (void)setFrame:(CGRect)f;
- (BOOL)isHidden;
- (void)setHidden:(BOOL)h;
- (BOOL)isDoubleSided;
- (void)setDoubleSided:(BOOL)d;
- (NSArray *)sublayers;
- (void)setSublayers:(NSArray *)s;
- (CATransform3D)sublayerTransform;
- (void)setSublayerTransform:(CATransform3D)s;
- (CALayer *)mask;
- (void)setMask:(CALayer *)m;
- (BOOL)masksToBounds;
- (void)setMasksToBounds:(BOOL)m;
- (id)contents;
- (void)setContents:(id)c;
- (CGRect)contentsRect;
- (void)setContentsRect:(CGRect)c;
- (NSString *)contentsGravity;
- (void)setContentsGravity:(NSString *)c;
- (NSString *)minificationFilter;
- (void)setMinificationFilter:(NSString *)m;
- (NSString *)magnificationFilter;
- (void)setMagnificationFilter:(NSString *)m;
- (BOOL)isOpaque;
- (void)setOpaque:(BOOL)o;
- (BOOL)needsDisplayOnBoundsChange;
- (void)setNeedsDisplayOnBoundsChange:(BOOL)n;
- (unsigned int)edgeAntialiasingMask;
- (void)setEdgeAntialiasingMask:(unsigned int)e;
- (CGColorRef)backgroundColor;
- (void)setBackgroundColor:(CGColorRef)b;
- (CGFloat)cornerRadius;
- (void)setCornerRadius:(CGFloat)c;
- (CGFloat)borderWidth;
- (void)setBorderWidth:(CGFloat)b;
- (CGColorRef)borderColor;
- (void)setBorderColor:(CGColorRef)b;
- (float)opacity;
- (void)setOpacity:(float)o;
- (id)compositingFilter;
- (void)setCompositingFilter:(id)c;
- (NSArray *)filters;
- (void)setFilters:(NSArray *)f;
- (NSArray *)backgroundFilters;
- (void)setBackgroundFilters:(NSArray *)b;
- (CGColorRef)shadowColor;
- (void)setShadowColor:(CGColorRef)s;
- (float)shadowOpacity;
- (void)setShadowOpacity:(float)s;
- (CGSize)shadowOffset;
- (void)setShadowOffset:(CGSize)s;
- (CGFloat)shadowRadius;
- (void)setShadowRadius:(CGFloat)s;
- (unsigned int)autoresizingMask;
- (void)setAutoresizingMask:(unsigned int)a;
- (id)layoutManager;
- (void)setLayoutManager:(id)l;
- (NSDictionary *)actions;
- (void)setActions:(NSDictionary *)a;
- (NSDictionary *)style;
- (void)setStyle:(NSDictionary *)s;
- (NSString *)name;
- (void)setName:(NSString *)n;
- (id)delegate;
- (void)setDelegate:(id)d;
- (NSArray *)constraints;
- (void)setConstraints:(NSArray *)c;

- (CGAffineTransform)affineTransform;
- (void)setAffineTransform:(CGAffineTransform)m;
- (CALayer *)superlayer;
- (void)removeFromSuperlayer;
- (void)addSublayer:(CALayer *)layer;
- (void)insertSublayer:(CALayer *)layer atIndex:(unsigned)idx;
- (void)insertSublayer:(CALayer *)layer below:(CALayer *)sibling;
- (void)insertSublayer:(CALayer *)layer above:(CALayer *)sibling;
- (void)replaceSublayer:(CALayer *)layer with:(CALayer *)layer2;
- (CGPoint)convertPoint:(CGPoint)p fromLayer:(CALayer *)l;
- (CGPoint)convertPoint:(CGPoint)p toLayer:(CALayer *)l;
- (CGRect)convertRect:(CGRect)r fromLayer:(CALayer *)l;
- (CGRect)convertRect:(CGRect)r toLayer:(CALayer *)l;
- (CFTimeInterval)convertTime:(CFTimeInterval)t fromLayer:(CALayer *)l;
- (CFTimeInterval)convertTime:(CFTimeInterval)t toLayer:(CALayer *)l;
- (CALayer *)hitTest:(CGPoint)p;
- (BOOL)containsPoint:(CGPoint)p;
- (void)display;
- (void)setNeedsDisplay;
- (void)setNeedsDisplayInRect:(CGRect)r;
- (BOOL)needsDisplay;
- (void)displayIfNeeded;
- (void)drawInContext:(CGContextRef)ctx;
- (void)renderInContext:(CGContextRef)ctx;
- (CGSize)preferredFrameSize;
- (void)setNeedsLayout;
- (BOOL)needsLayout;
- (void)layoutIfNeeded;
- (void)layoutSublayers;
- (void)resizeSublayersWithOldSize:(CGSize)size;
- (void)resizeWithOldSuperlayerSize:(CGSize)size;
+ (id<CAAction>)defaultActionForKey:(NSString *)event;
- (id<CAAction>)actionForKey:(NSString *)event;
- (void)addAnimation:(CAAnimation *)anim forKey:(NSString *)key;
- (void)removeAllAnimations;
- (void)removeAnimationForKey:(NSString *)key;
- (CAAnimation *)animationForKey:(NSString *)key;
- (void)scrollPoint:(CGPoint)p;
- (void)scrollRectToVisible:(CGRect)r;
- (CGRect)visibleRect;
- (void)addConstraint:(CAConstraint *)c;
@end

/* The methods of a layout manager of a layer. */
@interface NSObject (CALayoutManager)
- (CGSize)preferredSizeOfLayer:(CALayer *)layer;
- (void)invalidateLayoutOfLayer:(CALayer *)layer;
- (void)layoutSublayersOfLayer:(CALayer *)layer;
@end

/* An action of a layer: usually an animation that starts when a
 * property changes. */
@protocol CAAction
- (void)runActionForKey:(NSString *)event object:(id)anObject arguments:(NSDictionary *)dict;
@end

/* NSNull as an action: no action. */
@interface NSNull (CAActionAdditions) <CAAction>
@end

/* The methods of the delegate of a layer. */
@interface NSObject (CALayerDelegate)
- (void)displayLayer:(CALayer *)layer;
- (void)drawLayer:(CALayer *)layer inContext:(CGContextRef)ctx;
- (id<CAAction>)actionForLayer:(CALayer *)layer forKey:(NSString *)event;
@end

/* The values of contentsGravity. */
CA_EXTERN NSString *const kCAGravityCenter AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityTop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityBottom AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityRight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityTopLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityTopRight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityBottomLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityBottomRight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityResize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityResizeAspect AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAGravityResizeAspectFill AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The values of minificationFilter and magnificationFilter. */
CA_EXTERN NSString *const kCAFilterLinear AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAFilterNearest AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the actions for the change of the superlayer and for a
 * transition. */
CA_EXTERN NSString *const kCAOnOrderIn AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAOnOrderOut AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif
