/*
 * NSCachedImageRep.h: an image representation that is kept in an
 * off-screen window.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>
#import <AppKit/NSGraphics.h>

@class NSWindow;

/* An image that is drawn in an off-screen window. */
@interface NSCachedImageRep : NSImageRep {
@private
	void *_retro_NSCachedImageRep_reserved[7];
}
- (id)initWithWindow:(NSWindow *)win rect:(NSRect)rect;
- (id)initWithSize:(NSSize)size depth:(NSWindowDepth)depth separate:(BOOL)flag alpha:(BOOL)alpha;
- (NSWindow *)window;
- (NSRect)rect;
@end
