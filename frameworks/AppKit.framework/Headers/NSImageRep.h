/*
 * NSImageRep.h: one representation of an image, such as a bitmap.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSString;

/* One representation of an image. */
@interface NSImageRep : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSImageRep_reserved[6];
}
- (BOOL)draw;
- (BOOL)drawAtPoint:(NSPoint)point;
- (BOOL)drawInRect:(NSRect)rect;
- (void)setSize:(NSSize)aSize;
- (NSSize)size;
- (void)setAlpha:(BOOL)flag;
- (BOOL)hasAlpha;
- (void)setOpaque:(BOOL)flag;
- (BOOL)isOpaque;
- (void)setColorSpaceName:(NSString *)string;
- (NSString *)colorSpaceName;
- (void)setBitsPerSample:(int)anInt;
- (int)bitsPerSample;
- (void)setPixelsWide:(int)anInt;
- (int)pixelsWide;
- (void)setPixelsHigh:(int)anInt;
- (int)pixelsHigh;
@end

/* Posted when the registry of image representation classes changes. */
APPKIT_EXTERN NSString *NSImageRepRegistryDidChangeNotification;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The keys of the hints dictionary of the drawing methods (10.6). */
APPKIT_EXTERN NSString *const NSImageHintCTM AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSImageHintInterpolation AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
