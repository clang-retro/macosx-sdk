/*
 * NSCursor.h: the images of the mouse pointer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSColor, NSEvent, NSImage;

/* A pointer image and its hot spot. */
@interface NSCursor : NSObject <NSCoding> {
@private
	void *_retro_NSCursor_reserved[4];
}
+ (NSCursor *)currentCursor;
+ (NSCursor *)arrowCursor;
+ (NSCursor *)IBeamCursor;
+ (NSCursor *)pointingHandCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)closedHandCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)openHandCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)resizeLeftCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)resizeRightCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)resizeLeftRightCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)resizeUpCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)resizeDownCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)resizeUpDownCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)crosshairCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)disappearingItemCursor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSCursor *)operationNotAllowedCursor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (void)hide;
+ (void)unhide;
+ (void)setHiddenUntilMouseMoves:(BOOL)flag;
+ (void)pop;
- (id)initWithImage:(NSImage *)newImage hotSpot:(NSPoint)aPoint;
- (id)initWithImage:(NSImage *)newImage foregroundColorHint:(NSColor *)fg backgroundColorHint:(NSColor *)bg
	    hotSpot:(NSPoint)hotSpot;
- (NSImage *)image;
- (NSPoint)hotSpot;
- (void)push;
- (void)pop;
- (void)set;
@end
