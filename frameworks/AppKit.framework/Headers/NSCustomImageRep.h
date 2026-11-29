/*
 * NSCustomImageRep.h: an image representation that a delegate draws.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>

/* An image that a method of a delegate draws. */
@interface NSCustomImageRep : NSImageRep {
@private
	void *_retro_NSCustomImageRep_reserved[3];
}
- (id)initWithDrawSelector:(SEL)aMethod delegate:(id)anObject;
- (SEL)drawSelector;
- (id)delegate;
@end
