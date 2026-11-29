/*
 * NSBrowserCell.h: the cell of a column of a browser.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSCell.h>

@class NSColor, NSImage, NSView;

/* A cell that shows one item of a browser column. A branch cell shows
   an arrow. */
@interface NSBrowserCell : NSCell {
@private
	void *_retro_NSBrowserCell_reserved[2];
}
+ (NSImage *)branchImage;
+ (NSImage *)highlightedBranchImage;
- (NSColor *)highlightColorInView:(NSView *)controlView;
- (BOOL)isLeaf;
- (void)setLeaf:(BOOL)flag;
- (BOOL)isLoaded;
- (void)setLoaded:(BOOL)flag;
- (void)reset;
- (void)set;
- (void)setImage:(NSImage *)image;
- (NSImage *)image;
- (void)setAlternateImage:(NSImage *)newAltImage;
- (NSImage *)alternateImage;
@end
