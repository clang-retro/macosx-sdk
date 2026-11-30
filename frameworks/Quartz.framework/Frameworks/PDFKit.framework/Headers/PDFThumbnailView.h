/*
 * PDFThumbnailView.h: a view that shows the pages of a PDFView as small images (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFThumbnailViewPrivateVars;
@class PDFView;

/* The notifications of a thumbnail view. */
extern NSString *PDFThumbnailViewDocumentEditedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

@interface PDFThumbnailView : NSView <NSCoding>
{
@private
	PDFThumbnailViewPrivateVars *_pdfPriv;
}
- (PDFView *)PDFView;
- (void)setPDFView:(PDFView *)view;
- (NSSize)thumbnailSize;
- (void)setThumbnailSize:(NSSize)size;
- (NSUInteger)maximumNumberOfColumns;
- (void)setMaximumNumberOfColumns:(NSUInteger)maxColumns;
- (NSFont *)labelFont;
- (void)setLabelFont:(NSFont *)font;
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)color;
- (BOOL)allowsDragging;
- (void)setAllowsDragging:(BOOL)allow;
- (BOOL)allowsMultipleSelection;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (NSArray *)selectedPages;
@end
#endif
