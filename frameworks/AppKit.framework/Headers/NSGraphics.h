/*
 * NSGraphics.h: the drawing functions, the color space names and the
 * backing store types of AppKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSColor, NSView, NSString;

/* The names of the color spaces. */
APPKIT_EXTERN NSString *NSCalibratedWhiteColorSpace;
APPKIT_EXTERN NSString *NSCalibratedBlackColorSpace;
APPKIT_EXTERN NSString *NSCalibratedRGBColorSpace;
APPKIT_EXTERN NSString *NSDeviceWhiteColorSpace;
APPKIT_EXTERN NSString *NSDeviceBlackColorSpace;
APPKIT_EXTERN NSString *NSDeviceRGBColorSpace;
APPKIT_EXTERN NSString *NSDeviceCMYKColorSpace;
APPKIT_EXTERN NSString *NSNamedColorSpace;
APPKIT_EXTERN NSString *NSPatternColorSpace;
APPKIT_EXTERN NSString *NSCustomColorSpace;

/* How a window keeps its pixels. */
typedef enum _NSBackingStoreType {
	NSBackingStoreRetained = 0,
	NSBackingStoreNonretained = 1,
	NSBackingStoreBuffered = 2
} NSBackingStoreType;

/* How NSRectFillUsingOperation and the compositing methods combine a
 * source with the destination. */
typedef enum _NSCompositingOperation {
	NSCompositeClear = 0,
	NSCompositeCopy = 1,
	NSCompositeSourceOver = 2,
	NSCompositeSourceIn = 3,
	NSCompositeSourceOut = 4,
	NSCompositeSourceAtop = 5,
	NSCompositeDestinationOver = 6,
	NSCompositeDestinationIn = 7,
	NSCompositeDestinationOut = 8,
	NSCompositeDestinationAtop = 9,
	NSCompositeXOR = 10,
	NSCompositePlusDarker = 11,
	NSCompositeHighlight = 12,
	NSCompositePlusLighter = 13
} NSCompositingOperation;

/* The order of a window in its level. */
typedef enum _NSWindowOrderingMode {
	NSWindowAbove = 1,
	NSWindowBelow = -1,
	NSWindowOut = 0
} NSWindowOrderingMode;

APPKIT_EXTERN void NSRectFill(NSRect aRect);
APPKIT_EXTERN void NSRectFillList(const NSRect *rects, int count);
APPKIT_EXTERN void NSRectFillUsingOperation(NSRect aRect, NSCompositingOperation op);
APPKIT_EXTERN void NSRectClip(NSRect aRect);
APPKIT_EXTERN void NSFrameRect(NSRect aRect);
APPKIT_EXTERN void NSFrameRectWithWidth(NSRect aRect, float frameWidth);
APPKIT_EXTERN void NSEraseRect(NSRect aRect);
APPKIT_EXTERN void NSBeep(void);
