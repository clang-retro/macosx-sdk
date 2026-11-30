/*
 * CAConstraintLayoutManager.h: a layout manager that places sublayers
 * by constraints between their edges (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* An edge, a center or a size of a layer. */
typedef int CAConstraintAttribute;
enum {
	kCAConstraintMinX,
	kCAConstraintMidX,
	kCAConstraintMaxX,
	kCAConstraintWidth,
	kCAConstraintMinY,
	kCAConstraintMidY,
	kCAConstraintMaxY,
	kCAConstraintHeight
};

/* The layout manager. Give it to -[CALayer setLayoutManager:]. */
@interface CAConstraintLayoutManager : NSObject
+ (id)layoutManager;
@end

/* A constraint: attribute = source attribute * scale + offset. The
 * source is the sibling or the superlayer ("superlayer") with the name. */
@interface CAConstraint : NSObject <NSCoding> {
@private
	NSString *_srcId;
	CAConstraintAttribute _srcAttr;
	CAConstraintAttribute _attr;
	CGFloat _scale, _offset;
}
+ (id)constraintWithAttribute:(CAConstraintAttribute)attr relativeTo:(NSString *)srcId
                    attribute:(CAConstraintAttribute)srcAttr scale:(CGFloat)scale offset:(CGFloat)offset;
+ (id)constraintWithAttribute:(CAConstraintAttribute)attr relativeTo:(NSString *)srcId
                    attribute:(CAConstraintAttribute)srcAttr offset:(CGFloat)offset;
+ (id)constraintWithAttribute:(CAConstraintAttribute)attr relativeTo:(NSString *)srcId
                    attribute:(CAConstraintAttribute)srcAttr;
- (id)initWithAttribute:(CAConstraintAttribute)attr relativeTo:(NSString *)srcId
              attribute:(CAConstraintAttribute)srcAttr scale:(CGFloat)scale offset:(CGFloat)offset;
- (CAConstraintAttribute)attribute;
- (NSString *)sourceName;
- (CAConstraintAttribute)sourceAttribute;
- (CGFloat)scale;
- (CGFloat)offset;
@end

#endif
