/*
 * NSScrollView.h: views that scroll a document view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>
#import <AppKit/NSScroller.h>

@class NSClipView, NSColor, NSCursor, NSRulerView;

/* A view with a clip view, scrollers and rulers. */
@interface NSScrollView : NSView {
@private
	void *_retro_NSScrollView_reserved[10];
}
+ (NSSize)frameSizeForContentSize:(NSSize)cSize hasHorizontalScroller:(BOOL)hFlag hasVerticalScroller:(BOOL)vFlag borderType:(NSBorderType)aType;
+ (NSSize)contentSizeForFrameSize:(NSSize)fSize hasHorizontalScroller:(BOOL)hFlag hasVerticalScroller:(BOOL)vFlag borderType:(NSBorderType)aType;
- (NSRect)documentVisibleRect;
- (NSSize)contentSize;
- (void)setDocumentView:(NSView *)aView;
- (id)documentView;
- (void)setContentView:(NSClipView *)contentView;
- (NSClipView *)contentView;
- (void)setDocumentCursor:(NSCursor *)anObj;
- (NSCursor *)documentCursor;
- (void)setBorderType:(NSBorderType)aType;
- (NSBorderType)borderType;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setDrawsBackground:(BOOL)flag;
- (BOOL)drawsBackground;
- (void)setHasVerticalScroller:(BOOL)flag;
- (BOOL)hasVerticalScroller;
- (void)setHasHorizontalScroller:(BOOL)flag;
- (BOOL)hasHorizontalScroller;
- (void)setVerticalScroller:(NSScroller *)anObject;
- (NSScroller *)verticalScroller;
- (void)setHorizontalScroller:(NSScroller *)anObject;
- (NSScroller *)horizontalScroller;
- (BOOL)autohidesScrollers;
- (void)setAutohidesScrollers:(BOOL)flag;
- (void)setHorizontalLineScroll:(float)value;
- (void)setVerticalLineScroll:(float)value;
- (void)setLineScroll:(float)value;
- (float)horizontalLineScroll;
- (float)verticalLineScroll;
- (float)lineScroll;
- (void)setHorizontalPageScroll:(float)value;
- (void)setVerticalPageScroll:(float)value;
- (void)setPageScroll:(float)value;
- (float)horizontalPageScroll;
- (float)verticalPageScroll;
- (float)pageScroll;
- (void)setScrollsDynamically:(BOOL)flag;
- (BOOL)scrollsDynamically;
- (void)tile;
- (void)reflectScrolledClipView:(NSClipView *)cView;
- (void)scrollWheel:(NSEvent *)theEvent;
@end

/* The rulers of a scroll view. */
@interface NSScrollView (NSRulerSupport)
+ (void)setRulerViewClass:(Class)rulerViewClass;
+ (Class)rulerViewClass;
- (void)setRulersVisible:(BOOL)flag;
- (BOOL)rulersVisible;
- (void)setHasHorizontalRuler:(BOOL)flag;
- (BOOL)hasHorizontalRuler;
- (void)setHasVerticalRuler:(BOOL)flag;
- (BOOL)hasVerticalRuler;
- (void)setHorizontalRulerView:(NSRulerView *)ruler;
- (NSRulerView *)horizontalRulerView;
- (void)setVerticalRulerView:(NSRulerView *)ruler;
- (NSRulerView *)verticalRulerView;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@interface NSScrollView (NSMagnification)
@property BOOL allowsMagnification;
@property CGFloat magnification;
@property CGFloat maxMagnification;
@property CGFloat minMagnification;
/* Magnify the content so that RECT fills the view. */
- (void)magnifyToFitRect:(NSRect)rect;
/* Magnify the content and keep POINT at the same location. */
- (void)setMagnification:(CGFloat)magnification centeredAtPoint:(NSPoint)point;
@end

/* Posted at the start and the end of a magnify gesture (10.8 and later). */
APPKIT_EXTERN NSString *const NSScrollViewWillStartLiveMagnifyNotification AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSScrollViewDidEndLiveMagnifyNotification AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif
