/*
 * NSTrackingArea.h: a region of a view that gets mouse-tracking events
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSDictionary;

/* The options of a tracking area. */
enum {
	NSTrackingMouseEnteredAndExited = 0x01,
	NSTrackingMouseMoved = 0x02,
	NSTrackingCursorUpdate = 0x04,
	NSTrackingActiveWhenFirstResponder = 0x10,
	NSTrackingActiveInKeyWindow = 0x20,
	NSTrackingActiveInActiveApp = 0x40,
	NSTrackingActiveAlways = 0x80,
	NSTrackingAssumeInside = 0x100,
	NSTrackingInVisibleRect = 0x200,
	NSTrackingEnabledDuringMouseDrag = 0x400
};
typedef unsigned int NSTrackingAreaOptions;

/* A rectangle of a view, an owner and the events that it gets. */
@interface NSTrackingArea : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSTrackingArea_reserved[9];
}
- (id)initWithRect:(NSRect)rect options:(NSTrackingAreaOptions)options owner:(id)owner userInfo:(NSDictionary *)userInfo;
- (NSRect)rect;
- (NSTrackingAreaOptions)options;
- (id)owner;
- (NSDictionary *)userInfo;
@end
#endif
