/*
 * NSColorWell.h: controls that show a color and open the color panel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>

@class NSColor;

/* A control that shows a color. */
@interface NSColorWell : NSControl {
@private
	void *_retro_NSColorWell_reserved[4];
}
- (void)deactivate;
- (void)activate:(BOOL)exclusive;
- (BOOL)isActive;
- (void)drawWellInside:(NSRect)insideRect;
- (BOOL)isBordered;
- (void)setBordered:(BOOL)flag;
- (void)takeColorFrom:(id)sender;
- (void)setColor:(NSColor *)color;
- (NSColor *)color;
@end
