/*
 * IKImageBrowserView.h: a view that shows a grid of many images, and
 * the informal protocols of its data source, items and delegate.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>

/* The representation types of an item (-imageRepresentationType). */
extern NSString * const IKImageBrowserPathRepresentationType;
extern NSString * const IKImageBrowserNSURLRepresentationType;
extern NSString * const IKImageBrowserNSImageRepresentationType;
extern NSString * const IKImageBrowserCGImageRepresentationType;
extern NSString * const IKImageBrowserCGImageSourceRepresentationType;
extern NSString * const IKImageBrowserNSDataRepresentationType;
extern NSString * const IKImageBrowserNSBitmapImageRepresentationType;
extern NSString * const IKImageBrowserQTMovieRepresentationType;
extern NSString * const IKImageBrowserQTMoviePathRepresentationType;
extern NSString * const IKImageBrowserQCCompositionRepresentationType;
extern NSString * const IKImageBrowserQCCompositionPathRepresentationType;
extern NSString * const IKImageBrowserQuickLookPathRepresentationType;
extern NSString * const IKImageBrowserIconRefRepresentationType;
extern NSString * const IKImageBrowserIconRefPathRepresentationType;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern NSString * const IKImageBrowserPDFPageRepresentationType;
#endif

/* The keys of -setValue:forKey: for the colors and text attributes. */
extern NSString * const IKImageBrowserBackgroundColorKey;
extern NSString * const IKImageBrowserSelectionColorKey;
extern NSString * const IKImageBrowserCellsOutlineColorKey;
extern NSString * const IKImageBrowserCellsTitleAttributesKey;
extern NSString * const IKImageBrowserCellsHighlightedTitleAttributesKey;
extern NSString * const IKImageBrowserCellsSubtitleAttributesKey;

/* The keys of a group dictionary (-imageBrowser:groupAtIndex:). */
extern NSString * const IKImageBrowserGroupRangeKey;
extern NSString * const IKImageBrowserGroupBackgroundColorKey;
extern NSString * const IKImageBrowserGroupTitleKey;
extern NSString * const IKImageBrowserGroupStyleKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern NSString * const IKImageBrowserGroupHeaderLayer;
extern NSString * const IKImageBrowserGroupFooterLayer;
#endif

/* The styles of the cells. */
enum {
	IKCellsStyleNone = 0,
	IKCellsStyleShadowed = 1,
	IKCellsStyleOutlined = 2,
	IKCellsStyleTitled = 4,
	IKCellsStyleSubtitled = 8
};

/* The styles of groups. */
enum {
	IKGroupBezelStyle,
	IKGroupDisclosureStyle
};

/* The drop operations. */
typedef enum {
	IKImageBrowserDropOn = 0,
	IKImageBrowserDropBefore = 1
} IKImageBrowserDropOperation;

@interface IKImageBrowserView : NSView
{
	void *_retro_IKImageBrowserView_reserved[6];
}
- (id)initWithFrame:(NSRect)frame;

/* The data source. */
- (void)setDataSource:(id)source;
- (id)dataSource;
- (void)reloadData;
- (void)setDelegate:(id)delegate;
- (id)delegate;

/* Appearance. */
- (void)setCellsStyleMask:(NSUInteger)mask;
- (NSUInteger)cellsStyleMask;
- (void)setConstrainsToOriginalSize:(BOOL)flag;
- (BOOL)constrainsToOriginalSize;
- (void)setCellSize:(NSSize)size;
- (NSSize)cellSize;
- (void)setIntercellSpacing:(NSSize)aSize;
- (NSSize)intercellSpacing;
- (void)setZoomValue:(float)aValue;
- (float)zoomValue;
- (void)setContentResizingMask:(NSUInteger)mask;
- (NSUInteger)contentResizingMask;
- (void)setAnimates:(BOOL)flag;
- (BOOL)animates;

/* Items. */
- (NSInteger)indexOfItemAtPoint:(NSPoint)point;
- (NSRect)itemFrameAtIndex:(NSInteger)index;
- (void)scrollIndexToVisible:(NSInteger)index;

/* Selection. */
- (void)setSelectionIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extendSelection;
- (NSIndexSet *)selectionIndexes;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (BOOL)allowsMultipleSelection;
- (void)setAllowsEmptySelection:(BOOL)flag;
- (BOOL)allowsEmptySelection;

/* Reorder, drag and drop. */
- (void)setAllowsReordering:(BOOL)flag;
- (BOOL)allowsReordering;
- (void)setDraggingDestinationDelegate:(id)delegate;
- (id)draggingDestinationDelegate;
- (NSUInteger)indexAtLocationOfDroppedItem;
- (IKImageBrowserDropOperation)dropOperation;
- (void)setAllowsDroppingOnItems:(BOOL)flag;
- (BOOL)allowsDroppingOnItems;
- (void)setDropIndex:(NSInteger)index dropOperation:(IKImageBrowserDropOperation)operation;

/* Groups. */
- (void)expandGroupAtIndex:(NSUInteger)index;
- (void)collapseGroupAtIndex:(NSUInteger)index;
- (BOOL)isGroupExpandedAtIndex:(NSUInteger)index;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class IKImageBrowserCell;

/* The cells of the view (Mac OS X 10.6 and later). */
@interface IKImageBrowserView (IKImageBrowserViewCells)
- (IKImageBrowserCell *)newCellForRepresentedItem:(id)anItem;
- (IKImageBrowserCell *)cellForItemAtIndex:(NSUInteger)index;
@end
#endif

/* The methods of the data source. */
@interface NSObject (IKImageBrowserDataSource)
- (NSUInteger)numberOfItemsInImageBrowser:(IKImageBrowserView *)aBrowser;
- (id)imageBrowser:(IKImageBrowserView *)aBrowser itemAtIndex:(NSUInteger)index;
- (void)imageBrowser:(IKImageBrowserView *)aBrowser removeItemsAtIndexes:(NSIndexSet *)indexes;
- (BOOL)imageBrowser:(IKImageBrowserView *)aBrowser moveItemsAtIndexes:(NSIndexSet *)indexes
    toIndex:(NSUInteger)destinationIndex;
- (NSUInteger)imageBrowser:(IKImageBrowserView *)aBrowser writeItemsAtIndexes:(NSIndexSet *)itemIndexes
    toPasteboard:(NSPasteboard *)pasteboard;
- (NSUInteger)numberOfGroupsInImageBrowser:(IKImageBrowserView *)aBrowser;
- (NSDictionary *)imageBrowser:(IKImageBrowserView *)aBrowser groupAtIndex:(NSUInteger)index;
@end

/* The methods of the items that the data source gives. */
@interface NSObject (IKImageBrowserItem)
- (NSString *)imageUID;
- (NSString *)imageRepresentationType;
- (id)imageRepresentation;
- (NSUInteger)imageVersion;
- (NSString *)imageTitle;
- (NSString *)imageSubtitle;
- (BOOL)isSelectable;
@end

/* The methods of the delegate. */
@interface NSObject (IKImageBrowserDelegate)
- (void)imageBrowserSelectionDidChange:(IKImageBrowserView *)aBrowser;
- (void)imageBrowser:(IKImageBrowserView *)aBrowser cellWasDoubleClickedAtIndex:(NSUInteger)index;
- (void)imageBrowser:(IKImageBrowserView *)aBrowser cellWasRightClickedAtIndex:(NSUInteger)index
    withEvent:(NSEvent *)event;
- (void)imageBrowser:(IKImageBrowserView *)aBrowser backgroundWasRightClickedWithEvent:(NSEvent *)event;
@end
