/*
 * NSShadow.h: the shadow that the drawing operations cast (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSColor;

/* The offset, the blur radius and the color of a shadow. */
@interface NSShadow : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSShadow_reserved[6];
}
- (id)init;
- (NSSize)shadowOffset;
- (void)setShadowOffset:(NSSize)offset;
- (float)shadowBlurRadius;
- (void)setShadowBlurRadius:(float)val;
- (NSColor *)shadowColor;
- (void)setShadowColor:(NSColor *)color;
- (void)set;
@end
