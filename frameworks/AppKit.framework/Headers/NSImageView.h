/*
 * NSImageView.h: views that show an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <AppKit/NSImageCell.h>

/* A view that shows an image. The user can drag an image into an image
   view that is editable. */
@interface NSImageView : NSControl {
@private
	void *_retro_NSImageView_reserved[3];
}
- (NSImage *)image;
- (void)setImage:(NSImage *)newImage;
- (NSImageAlignment)imageAlignment;
- (void)setImageAlignment:(NSImageAlignment)newAlign;
- (NSImageScaling)imageScaling;
- (void)setImageScaling:(NSImageScaling)newScaling;
- (NSImageFrameStyle)imageFrameStyle;
- (void)setImageFrameStyle:(NSImageFrameStyle)newStyle;
- (void)setEditable:(BOOL)yn;
- (BOOL)isEditable;
- (void)setAnimates:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)animates AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)allowsCutCopyPaste AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setAllowsCutCopyPaste:(BOOL)allow AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
