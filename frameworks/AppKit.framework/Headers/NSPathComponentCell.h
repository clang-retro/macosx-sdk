/*
 * NSPathComponentCell.h: the cell of one component of a path control
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextFieldCell.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSImage, NSURL;

/* One component of a path: a title, an icon and a URL. */
@interface NSPathComponentCell : NSTextFieldCell {
@private
	void *_retro_NSPathComponentCell_reserved[7];
}
- (NSImage *)image;
- (void)setImage:(NSImage *)value;
- (NSURL *)URL;
- (void)setURL:(NSURL *)url;
@end
#endif
