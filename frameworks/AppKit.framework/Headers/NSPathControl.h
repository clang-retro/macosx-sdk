/*
 * NSPathControl.h: a control that shows a file system path (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <AppKit/NSPathCell.h>
#import <AppKit/NSDragging.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray, NSColor, NSMenu, NSOpenPanel, NSPasteboard, NSURL;

/* A control that shows a path, as a bar of components or a pop-up. */
@interface NSPathControl : NSControl {
@private
	void *_retro_NSPathControl_reserved[5];
}
- (NSURL *)URL;
- (void)setURL:(NSURL *)url;
- (SEL)doubleAction;
- (void)setDoubleAction:(SEL)action;
- (NSPathStyle)pathStyle;
- (void)setPathStyle:(NSPathStyle)style;
- (NSPathComponentCell *)clickedPathComponentCell;
- (NSArray *)pathComponentCells;
- (void)setPathComponentCells:(NSArray *)cells;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (void)setDraggingSourceOperationMask:(NSDragOperation)mask forLocal:(BOOL)isLocal;
@end

/* The methods that a delegate of a path control can have. */
@interface NSObject (NSPathControlDelegate)
- (BOOL)pathControl:(NSPathControl *)pathControl shouldDragPathComponentCell:(NSPathComponentCell *)pathComponentCell withPasteboard:(NSPasteboard *)pasteboard;
- (NSDragOperation)pathControl:(NSPathControl *)pathControl validateDrop:(id <NSDraggingInfo>)info;
- (BOOL)pathControl:(NSPathControl *)pathControl acceptDrop:(id <NSDraggingInfo>)info;
- (void)pathControl:(NSPathControl *)pathControl willDisplayOpenPanel:(NSOpenPanel *)openPanel;
- (void)pathControl:(NSPathControl *)pathControl willPopUpMenu:(NSMenu *)menu;
@end
#endif
