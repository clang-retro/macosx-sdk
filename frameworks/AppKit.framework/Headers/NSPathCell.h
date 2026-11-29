/*
 * NSPathCell.h: the cell of a path control (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>
#import <AppKit/NSPathComponentCell.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray, NSAttributedString, NSColor, NSEvent, NSMenu,
	NSOpenPanel, NSPopUpButton, NSString, NSURL, NSView;

/* The styles of a path control. */
enum {
	NSPathStyleStandard,
	NSPathStyleNavigationBar,
	NSPathStylePopUp
};
typedef NSInteger NSPathStyle;

/* A cell that shows a path as components. */
@interface NSPathCell : NSActionCell {
@private
	void *_retro_NSPathCell_reserved[17];
}
- (NSPathStyle)pathStyle;
- (void)setPathStyle:(NSPathStyle)style;
- (NSURL *)URL;
- (void)setURL:(NSURL *)url;
- (void)setObjectValue:(id <NSCopying>)obj;
- (NSArray *)allowedTypes;
- (void)setAllowedTypes:(NSArray *)allowedTypes;
- (id)delegate;
- (void)setDelegate:(id)value;
+ (Class)pathComponentCellClass;
- (NSArray *)pathComponentCells;
- (void)setPathComponentCells:(NSArray *)cells;
- (NSRect)rectOfPathComponentCell:(NSPathComponentCell *)cell withFrame:(NSRect)frame inView:(NSView *)view;
- (NSPathComponentCell *)pathComponentCellAtPoint:(NSPoint)point withFrame:(NSRect)frame inView:(NSView *)view;
- (NSPathComponentCell *)clickedPathComponentCell;
- (void)mouseEntered:(NSEvent *)event withFrame:(NSRect)frame inView:(NSView *)view;
- (void)mouseExited:(NSEvent *)event withFrame:(NSRect)frame inView:(NSView *)view;
- (SEL)doubleAction;
- (void)setDoubleAction:(SEL)action;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setPlaceholderString:(NSString *)string;
- (NSString *)placeholderString;
- (void)setPlaceholderAttributedString:(NSAttributedString *)string;
- (NSAttributedString *)placeholderAttributedString;
@end

/* The methods that a delegate of a path cell can have. */
@interface NSObject (NSPathCellDelegate)
- (void)pathCell:(NSPathCell *)pathCell willDisplayOpenPanel:(NSOpenPanel *)openPanel;
- (void)pathCell:(NSPathCell *)pathCell willPopUpMenu:(NSMenu *)menu;
@end
#endif
