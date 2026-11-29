/*
 * NSStringDrawing.h: draw and measure strings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSString.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/NSAttributedString.h>

@class NSDictionary;

/* Draw and measure a string with attributes. */
@interface NSString (NSStringDrawing)
- (NSSize)sizeWithAttributes:(NSDictionary *)attrs;
- (void)drawAtPoint:(NSPoint)point withAttributes:(NSDictionary *)attrs;
- (void)drawInRect:(NSRect)rect withAttributes:(NSDictionary *)attrs;
@end

/* Draw and measure an attributed string. */
@interface NSAttributedString (NSStringDrawing)
- (NSSize)size;
- (void)drawAtPoint:(NSPoint)point;
- (void)drawInRect:(NSRect)rect;
@end

/* The options of the drawing methods of 10.4 and later. */
enum {
	NSStringDrawingUsesLineFragmentOrigin = (1 << 0),
	NSStringDrawingUsesFontLeading = (1 << 1),
	NSStringDrawingDisableScreenFontSubstitution = (1 << 2),
	NSStringDrawingUsesDeviceMetrics = (1 << 3),
	NSStringDrawingOneShot = (1 << 4),
	NSStringDrawingTruncatesLastVisibleLine = (1 << 5)
};
typedef int NSStringDrawingOptions;

/* Draw and measure a string in a rectangle, with options (10.4 and
   later). */
@interface NSString (NSExtendedStringDrawing)
- (void)drawWithRect:(NSRect)rect options:(NSStringDrawingOptions)options attributes:(NSDictionary *)attributes AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRect)boundingRectWithSize:(NSSize)size options:(NSStringDrawingOptions)options attributes:(NSDictionary *)attributes AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

/* Draw and measure an attributed string in a rectangle, with options
   (10.4 and later). */
@interface NSAttributedString (NSExtendedStringDrawing)
- (void)drawWithRect:(NSRect)rect options:(NSStringDrawingOptions)options AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRect)boundingRectWithSize:(NSSize)size options:(NSStringDrawingOptions)options AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
