/*
 * NSTableCellView.h: a view for one cell of a view-based table view,
 * with a text field and an image view (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSView.h>
#import <AppKit/NSCell.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSArray, NSImageView, NSTextField;

/* The view of one cell. */
@interface NSTableCellView : NSView {
@private
	void *_retro_NSTableCellView_reserved[8];
}
/* Get and set the object that the cell shows. */
- (id)objectValue;
- (void)setObjectValue:(id)objectValue;
/* Get and set the text field. */
- (NSTextField *)textField;
- (void)setTextField:(NSTextField *)textField;
/* Get and set the image view. */
- (NSImageView *)imageView;
- (void)setImageView:(NSImageView *)imageView;
/* Get and set the style of the background. */
- (NSBackgroundStyle)backgroundStyle;
- (void)setBackgroundStyle:(NSBackgroundStyle)backgroundStyle;
/* Get and set the size of the row: an NSTableViewRowSizeStyle. */
- (NSInteger)rowSizeStyle;
- (void)setRowSizeStyle:(NSInteger)rowSizeStyle;
/* Return the views that the dragging image shows. */
- (NSArray *)draggingImageComponents;
@end
#endif
