/*
 * NSTextContainer.h: the areas in which the text system puts text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSLayoutManager, NSTextView;

/* The directions in which a line fragment is swept. */
typedef enum {
	NSLineSweepLeft = 0,
	NSLineSweepRight = 1,
	NSLineSweepDown = 2,
	NSLineSweepUp = 3
} NSLineSweepDirection;

/* The directions in which lines follow each other. */
typedef enum {
	NSLineDoesntMove = 0,
	NSLineMovesLeft = 1,
	NSLineMovesRight = 2,
	NSLineMovesDown = 3,
	NSLineMovesUp = 4
} NSLineMovementDirection;

/* A region, a rectangle by default, in which text is laid out. */
@interface NSTextContainer : NSObject <NSCoding> {
@private
	void *_retro_NSTextContainer_reserved[6];
}
- (id)initWithContainerSize:(NSSize)size;
- (NSLayoutManager *)layoutManager;
- (void)setLayoutManager:(NSLayoutManager *)layoutManager;
- (void)replaceLayoutManager:(NSLayoutManager *)newLayoutManager;
- (NSTextView *)textView;
- (void)setTextView:(NSTextView *)textView;
- (void)setWidthTracksTextView:(BOOL)flag;
- (BOOL)widthTracksTextView;
- (void)setHeightTracksTextView:(BOOL)flag;
- (BOOL)heightTracksTextView;
- (void)setContainerSize:(NSSize)size;
- (NSSize)containerSize;
- (void)setLineFragmentPadding:(float)pad;
- (float)lineFragmentPadding;
- (NSRect)lineFragmentRectForProposedRect:(NSRect)proposedRect sweepDirection:(NSLineSweepDirection)sweepDirection movementDirection:(NSLineMovementDirection)movementDirection remainingRect:(NSRectPointer)remainingRect;
- (BOOL)isSimpleRectangularTextContainer;
- (BOOL)containsPoint:(NSPoint)point;
@end
