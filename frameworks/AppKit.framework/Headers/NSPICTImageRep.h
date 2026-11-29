/*
 * NSPICTImageRep.h: an image representation of QuickDraw PICT data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>

@class NSData;

/* An image from PICT data. */
@interface NSPICTImageRep : NSImageRep {
@private
	void *_retro_NSPICTImageRep_reserved[10];
}
+ (id)imageRepWithData:(NSData *)pictData;
- (id)initWithData:(NSData *)pictData;
- (NSData *)PICTRepresentation;
- (NSRect)boundingBox;
@end
