/*
 * NSTabView.h: views with tabs, each tab with a view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>
#import <AppKit/NSCell.h>
#import <AppKit/NSTabViewItem.h>

@class NSArray, NSFont;

#define NSAppKitVersionNumberWithDirectionalTabs 631.0

/* Where the tabs are and how the view is drawn. */
typedef enum _NSTabViewType {
	NSTopTabsBezelBorder = 0,
	NSLeftTabsBezelBorder = 1,
	NSBottomTabsBezelBorder = 2,
	NSRightTabsBezelBorder = 3,
	NSNoTabsBezelBorder = 4,
	NSNoTabsLineBorder = 5,
	NSNoTabsNoBorder = 6
} NSTabViewType;

/* A view that shows one view of a set, with tabs to select it. */
@interface NSTabView : NSView {
@private
	void *_retro_NSTabView_reserved[17];
}
- (void)selectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)selectTabViewItemAtIndex:(int)index;
- (void)selectTabViewItemWithIdentifier:(id)identifier;
- (void)takeSelectedTabViewItemFromSender:(id)sender;
- (void)selectFirstTabViewItem:(id)sender;
- (void)selectLastTabViewItem:(id)sender;
- (void)selectNextTabViewItem:(id)sender;
- (void)selectPreviousTabViewItem:(id)sender;
- (NSTabViewItem *)selectedTabViewItem;
- (NSFont *)font;
- (NSTabViewType)tabViewType;
- (NSArray *)tabViewItems;
- (BOOL)allowsTruncatedLabels;
- (NSSize)minimumSize;
- (BOOL)drawsBackground;
- (NSControlTint)controlTint;
- (NSControlSize)controlSize;
- (void)setFont:(NSFont *)font;
- (void)setTabViewType:(NSTabViewType)tabViewType;
- (void)setAllowsTruncatedLabels:(BOOL)allowTruncatedLabels;
- (void)setDrawsBackground:(BOOL)flag;
- (void)setControlTint:(NSControlTint)controlTint;
- (void)setControlSize:(NSControlSize)controlSize;
- (void)addTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)insertTabViewItem:(NSTabViewItem *)tabViewItem atIndex:(int)index;
- (void)removeTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (NSTabViewItem *)tabViewItemAtPoint:(NSPoint)point;
- (NSRect)contentRect;
- (int)numberOfTabViewItems;
- (int)indexOfTabViewItem:(NSTabViewItem *)tabViewItem;
- (NSTabViewItem *)tabViewItemAtIndex:(int)index;
- (int)indexOfTabViewItemWithIdentifier:(id)identifier;
@end

/* The methods that the delegate of a tab view can have. */
@interface NSObject (NSTabViewDelegate)
- (BOOL)tabView:(NSTabView *)tabView shouldSelectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)tabView:(NSTabView *)tabView willSelectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)tabView:(NSTabView *)tabView didSelectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)tabViewDidChangeNumberOfTabViewItems:(NSTabView *)TabView;
@end
