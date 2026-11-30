/*
 * CIFilterShape.h: the area of the plane that a filter reads or writes
 * (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

/* A shape: a set of rectangles of the plane. */
@interface CIFilterShape : NSObject <NSCopying> {
	uint32_t pad;
	void *_priv;
}
+ (id)shapeWithRect:(CGRect)r;
- (id)initWithRect:(CGRect)r;
- (CIFilterShape *)transformBy:(CGAffineTransform)m interior:(BOOL)flag;
- (CIFilterShape *)insetByX:(int)dx Y:(int)dy;
- (CIFilterShape *)unionWith:(CIFilterShape *)s2;
- (CIFilterShape *)unionWithRect:(CGRect)r;
- (CIFilterShape *)intersectWith:(CIFilterShape *)s2;
- (CIFilterShape *)intersectWithRect:(CGRect)r;
- (CGRect)extent;
@end
