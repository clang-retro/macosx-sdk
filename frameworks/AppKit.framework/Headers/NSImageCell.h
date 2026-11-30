/*
 * NSImageCell.h: the cells that show an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSCell.h>

/* Where an image is in its cell. */
typedef enum {
	NSImageAlignCenter = 0,
	NSImageAlignTop,
	NSImageAlignTopLeft,
	NSImageAlignTopRight,
	NSImageAlignLeft,
	NSImageAlignBottom,
	NSImageAlignBottomLeft,
	NSImageAlignBottomRight,
	NSImageAlignRight
} NSImageAlignment;

/* The frames of an image cell. */
typedef enum {
	NSImageFrameNone = 0,
	NSImageFramePhoto,
	NSImageFrameGrayBezel,
	NSImageFrameGroove,
	NSImageFrameButton
} NSImageFrameStyle;

/* How an image changes size to fit its cell. */
typedef enum {
	NSScaleProportionally = 0,
	NSScaleToFit,
	NSScaleNone
} NSImageScaling;

/* A cell that shows an image. */
@interface NSImageCell : NSCell <NSCopying, NSCoding> {
@private
	void *_retro_NSImageCell_reserved[4];
}
- (NSImageAlignment)imageAlignment;
- (void)setImageAlignment:(NSImageAlignment)newAlign;
- (NSImageScaling)imageScaling;
- (void)setImageScaling:(NSImageScaling)newScaling;
- (NSImageFrameStyle)imageFrameStyle;
- (void)setImageFrameStyle:(NSImageFrameStyle)newStyle;
@end
