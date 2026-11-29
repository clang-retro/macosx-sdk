/*
 * NSCollectionView.h: a view that shows a grid of item views (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray, NSCollectionView, NSColor, NSIndexSet;

/* The controller of the view of one item of a collection view. */
@interface NSCollectionViewItem : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSCollectionViewItem_reserved[16];
}
- (NSCollectionView *)collectionView;
- (void)setRepresentedObject:(id)object;
- (id)representedObject;
- (void)setView:(NSView *)view;
- (NSView *)view;
- (void)setSelected:(BOOL)flag;
- (BOOL)isSelected;
@end

/* A grid of views, one for each object of its content. */
@interface NSCollectionView : NSView {
@private
	void *_retro_NSCollectionView_reserved[48];
}
- (BOOL)isFirstResponder;
- (void)setContent:(NSArray *)content;
- (NSArray *)content;
- (void)setSelectable:(BOOL)flag;
- (BOOL)isSelectable;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (BOOL)allowsMultipleSelection;
- (void)setSelectionIndexes:(NSIndexSet *)indexes;
- (NSIndexSet *)selectionIndexes;
- (NSCollectionViewItem *)newItemForRepresentedObject:(id)object;
- (void)setItemPrototype:(NSCollectionViewItem *)prototype;
- (NSCollectionViewItem *)itemPrototype;
- (void)setMaxNumberOfRows:(NSUInteger)number;
- (NSUInteger)maxNumberOfRows;
- (void)setMaxNumberOfColumns:(NSUInteger)number;
- (NSUInteger)maxNumberOfColumns;
- (void)setMinItemSize:(NSSize)size;
- (NSSize)minItemSize;
- (void)setMaxItemSize:(NSSize)size;
- (NSSize)maxItemSize;
- (void)setBackgroundColors:(NSArray *)colors;
- (NSArray *)backgroundColors;
@end
#endif
