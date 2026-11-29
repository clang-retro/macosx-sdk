/*
 * NSEPSImageRep.h: an image representation of Encapsulated PostScript
 * data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>

@class NSData;

/* An image from EPS data. */
@interface NSEPSImageRep : NSImageRep {
@private
	void *_retro_NSEPSImageRep_reserved[6];
}
+ (id)imageRepWithData:(NSData *)epsData;
- (id)initWithData:(NSData *)epsData;
- (void)prepareGState;
- (NSData *)EPSRepresentation;
- (NSRect)boundingBox;
@end
