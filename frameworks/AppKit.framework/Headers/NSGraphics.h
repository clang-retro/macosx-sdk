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

/* The depth of a window buffer: its color space and bits. */
typedef int NSWindowDepth;

/* The functions of the window depths. */
APPKIT_EXTERN NSWindowDepth NSBestDepth(NSString *colorSpace, int bps, int bpp, BOOL planar, BOOL *exactMatch);
APPKIT_EXTERN BOOL NSPlanarFromDepth(NSWindowDepth depth);
APPKIT_EXTERN NSString *NSColorSpaceFromDepth(NSWindowDepth depth);
APPKIT_EXTERN int NSBitsPerSampleFromDepth(NSWindowDepth depth);
APPKIT_EXTERN int NSBitsPerPixelFromDepth(NSWindowDepth depth);
APPKIT_EXTERN int NSNumberOfColorComponents(NSString *colorSpaceName);
APPKIT_EXTERN const NSWindowDepth *NSAvailableWindowDepths(void);

/* The gray levels of NSDrawTiledRects and the other functions. */
APPKIT_EXTERN const float NSWhite;
APPKIT_EXTERN const float NSLightGray;
APPKIT_EXTERN const float NSDarkGray;
APPKIT_EXTERN const float NSBlack;

/* The keys of the device description dictionaries. */
APPKIT_EXTERN NSString *NSDeviceResolution;
APPKIT_EXTERN NSString *NSDeviceColorSpaceName;
APPKIT_EXTERN NSString *NSDeviceBitsPerSample;
APPKIT_EXTERN NSString *NSDeviceIsScreen;
APPKIT_EXTERN NSString *NSDeviceIsPrinter;
APPKIT_EXTERN NSString *NSDeviceSize;

/* The styles of NSSetFocusRingStyle. */
typedef enum {
	NSFocusRingOnly = 0,
	NSFocusRingBelow = 1,
	NSFocusRingAbove = 2
} NSFocusRingPlacement;

/* The effects of NSShowAnimationEffect. */
typedef enum {
	NSAnimationEffectDisappearingItemDefault = 0,
	NSAnimationEffectPoof = 10
} NSAnimationEffect;

/* Fill, clip and frame lists of rectangles. */
APPKIT_EXTERN void NSRectFillListWithGrays(const NSRect *rects, const float *grays, int num);
APPKIT_EXTERN void NSRectFillListWithColors(const NSRect *rects, NSColor **colors, int num);
APPKIT_EXTERN void NSRectFillListUsingOperation(const NSRect *rects, int count, NSCompositingOperation op);
APPKIT_EXTERN void NSRectFillListWithColorsUsingOperation(const NSRect *rects, NSColor **colors, int num, NSCompositingOperation op);
APPKIT_EXTERN void NSRectClipList(const NSRect *rects, int count);
APPKIT_EXTERN void NSFrameRectWithWidthUsingOperation(NSRect aRect, float frameWidth, NSCompositingOperation op);

/* Draw bezels, grooves, buttons and tiled frames. */
APPKIT_EXTERN NSRect NSDrawTiledRects(NSRect boundsRect, NSRect clipRect, const NSRectEdge *sides, const float *grays, int count);
APPKIT_EXTERN NSRect NSDrawColorTiledRects(NSRect boundsRect, NSRect clipRect, const NSRectEdge *sides, NSColor **colors, int count);
APPKIT_EXTERN void NSDrawGrayBezel(NSRect aRect, NSRect clipRect);
APPKIT_EXTERN void NSDrawGroove(NSRect aRect, NSRect clipRect);
APPKIT_EXTERN void NSDrawWhiteBezel(NSRect aRect, NSRect clipRect);
APPKIT_EXTERN void NSDrawButton(NSRect aRect, NSRect clipRect);
APPKIT_EXTERN void NSDrawDarkBezel(NSRect aRect, NSRect clipRect);
APPKIT_EXTERN void NSDrawLightBezel(NSRect aRect, NSRect clipRect);
APPKIT_EXTERN void NSDottedFrameRect(NSRect aRect);
APPKIT_EXTERN void NSDrawWindowBackground(NSRect aRect);
APPKIT_EXTERN void NSHighlightRect(NSRect aRect);
APPKIT_EXTERN void NSSetFocusRingStyle(NSFocusRingPlacement placement) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Copy and read pixels. */
APPKIT_EXTERN void NSCopyBits(int srcGState, NSRect srcRect, NSPoint destPoint);
APPKIT_EXTERN NSColor *NSReadPixel(NSPoint passedPoint);
APPKIT_EXTERN void NSDrawBitmap(NSRect rect, int width, int height, int bps, int spp, int bpp, int bpr, BOOL isPlanar, BOOL hasAlpha, NSString *colorSpaceName, const unsigned char *const data[5]);

/* Stop and start the updates of the screen. */
APPKIT_EXTERN void NSDisableScreenUpdates(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN void NSEnableScreenUpdates(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Show the "poof" effect at a point of the screen. */
APPKIT_EXTERN void NSShowAnimationEffect(NSAnimationEffect animationEffect, NSPoint centerLocation, NSSize size, id animationDelegate, SEL didEndSelector, void *contextInfo) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The windows of the application. */
APPKIT_EXTERN void NSCountWindows(int *count);
APPKIT_EXTERN void NSWindowList(int size, int list[]);
APPKIT_EXTERN void NSCountWindowsForContext(int context, int *count);
APPKIT_EXTERN void NSWindowListForContext(int context, int size, int list[]);

/* Get the memory that the window server uses for a context. */
APPKIT_EXTERN int NSGetWindowServerMemory(int context, int *virtualMemory, int *windowBackingMemory, NSString **windowDumpString);
