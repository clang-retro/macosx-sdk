/*
 * NSGraphicsContext.h: the drawing destinations of AppKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSWindow, NSDictionary, NSBitmapImageRep;

/* The keys and values of the attributes of
   +graphicsContextWithAttributes:. */
APPKIT_EXTERN NSString *NSGraphicsContextDestinationAttributeName;
APPKIT_EXTERN NSString *NSGraphicsContextRepresentationFormatAttributeName;
APPKIT_EXTERN NSString *NSGraphicsContextPSFormat;
APPKIT_EXTERN NSString *NSGraphicsContextPDFFormat;

/* How images are scaled when they are drawn. */
typedef enum NSImageInterpolation {
	NSImageInterpolationDefault,
	NSImageInterpolationNone,
	NSImageInterpolationLow,
	NSImageInterpolationHigh
} NSImageInterpolation;

/* A drawing destination. -graphicsPort is its CGContextRef. NSGraphicsContext
 * has no instance variables of its own. */
@interface NSGraphicsContext : NSObject
+ (NSGraphicsContext *)currentContext;
+ (void)setCurrentContext:(NSGraphicsContext *)context;
+ (BOOL)currentContextDrawingToScreen;
+ (void)saveGraphicsState;
+ (void)restoreGraphicsState;
+ (NSGraphicsContext *)graphicsContextWithWindow:(NSWindow *)window;
+ (NSGraphicsContext *)graphicsContextWithBitmapImageRep:(NSBitmapImageRep *)bitmapRep AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSGraphicsContext *)graphicsContextWithGraphicsPort:(void *)graphicsPort flipped:(BOOL)initialFlippedState AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void *)graphicsPort;
- (BOOL)isFlipped AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)isDrawingToScreen;
- (void)saveGraphicsState;
- (void)restoreGraphicsState;
- (void)flushGraphics;
- (void)setShouldAntialias:(BOOL)antialias;
- (BOOL)shouldAntialias;
- (void)setImageInterpolation:(NSImageInterpolation)interpolation;
- (NSImageInterpolation)imageInterpolation;
@end
