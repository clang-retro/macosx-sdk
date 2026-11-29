/*
 * NSCIImageRep.h: an image representation of a Core Image image (10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>
#import <AppKit/NSGraphicsContext.h>

@class CIImage, CIContext;

/* An image from a CIImage. */
@interface NSCIImageRep : NSImageRep {
@private
	void *_retro_NSCIImageRep_reserved[1];
}
+ (id)imageRepWithCIImage:(CIImage *)image;
- (id)initWithCIImage:(CIImage *)image;
- (CIImage *)CIImage;
@end

/* The Core Image context of a graphics context. */
@interface NSGraphicsContext (NSQuartzCoreAdditions)
- (CIContext *)CIContext;
@end
