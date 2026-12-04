/*
 * IKImageBrowserCell.h: a cell of an image browser view (Mac OS X 10.6
 * and later). Make a subclass of it to change the look of the cells.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class IKImageBrowserView;

/* The states of a cell. */
enum {
	IKImageStateNoImage = 0,
	IKImageStateInvalid = 1,
	IKImageStateReady = 2
};
typedef NSInteger IKImageBrowserCellState;

/* The layer types for -layerForType:. */
extern NSString * const IKImageBrowserCellBackgroundLayer;
extern NSString * const IKImageBrowserCellForegroundLayer;
extern NSString * const IKImageBrowserCellSelectionLayer;
extern NSString * const IKImageBrowserCellPlaceHolderLayer;

/* The image browser cell. Do not add instance variables to a subclass
   of it on i386. */
@interface IKImageBrowserCell : NSObject {
	void *_retro_IKImageBrowserCell_reserved[4];
}
- (IKImageBrowserView *)imageBrowserView;
- (id)representedItem;
- (NSUInteger)indexOfRepresentedItem;
- (NSRect)frame;
- (NSRect)imageContainerFrame;
- (NSRect)imageFrame;
- (NSRect)selectionFrame;
- (NSRect)titleFrame;
- (NSRect)subtitleFrame;
- (NSImageAlignment)imageAlignment;
- (BOOL)isSelected;
- (IKImageBrowserCellState)cellState;
- (CGFloat)opacity;
- (CALayer *)layerForType:(NSString *)type;
@end
#endif
