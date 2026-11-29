/*
 * NSBitmapImageRep.h: image representations that hold pixels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <AppKit/NSImageRep.h>

@class NSData, NSDictionary, NSArray, NSColor;

/* The file types of -representationUsingType:properties:. */
typedef enum _NSBitmapImageFileType {
	NSTIFFFileType,
	NSBMPFileType,
	NSGIFFileType,
	NSJPEGFileType,
	NSPNGFileType,
	NSJPEG2000FileType
} NSBitmapImageFileType;

/* The keys of the properties of -representationUsingType:properties:
   and -valueForProperty:. */
APPKIT_EXTERN NSString *NSImageCompressionMethod;
APPKIT_EXTERN NSString *NSImageCompressionFactor;
APPKIT_EXTERN NSString *NSImageDitherTransparency;
APPKIT_EXTERN NSString *NSImageRGBColorTable;
APPKIT_EXTERN NSString *NSImageInterlaced;
APPKIT_EXTERN NSString *NSImageColorSyncProfileData;
APPKIT_EXTERN NSString *NSImageFrameCount AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSImageCurrentFrame AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSImageCurrentFrameDuration AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSImageLoopCount AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSImageGamma AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSImageProgressive AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSImageEXIFData AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSImageFallbackBackgroundColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The flags of the 10.4 initializer with a bitmap format. */
typedef enum {
	NSAlphaFirstBitmapFormat = 1 << 0,
	NSAlphaNonpremultipliedBitmapFormat = 1 << 1,
	NSFloatingPointSamplesBitmapFormat = 1 << 2
} NSBitmapFormat;

/* A bitmap. */
@interface NSBitmapImageRep : NSImageRep {
@private
	void *_retro_NSBitmapImageRep_reserved[6];
}
- (id)initWithFocusedViewRect:(NSRect)rect;
- (id)initWithBitmapDataPlanes:(unsigned char **)planes pixelsWide:(int)width pixelsHigh:(int)height
		 bitsPerSample:(int)bps samplesPerPixel:(int)spp hasAlpha:(BOOL)alpha isPlanar:(BOOL)isPlanar
		colorSpaceName:(NSString *)colorSpaceName bytesPerRow:(int)rBytes bitsPerPixel:(int)pBits;
- (id)initWithBitmapDataPlanes:(unsigned char **)planes pixelsWide:(int)width pixelsHigh:(int)height
		 bitsPerSample:(int)bps samplesPerPixel:(int)spp hasAlpha:(BOOL)alpha isPlanar:(BOOL)isPlanar
		colorSpaceName:(NSString *)colorSpaceName bitmapFormat:(NSBitmapFormat)bitmapFormat
		   bytesPerRow:(int)rBytes bitsPerPixel:(int)pBits AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithData:(NSData *)data;
+ (id)imageRepWithData:(NSData *)data;
- (unsigned char *)bitmapData;
- (void)getBitmapDataPlanes:(unsigned char **)data;
- (BOOL)isPlanar;
- (int)samplesPerPixel;
- (int)bitsPerPixel;
- (int)bytesPerRow;
- (int)bytesPerPlane;
- (int)numberOfPlanes;
- (NSBitmapFormat)bitmapFormat AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSData *)TIFFRepresentation;
- (NSData *)representationUsingType:(NSBitmapImageFileType)storageType properties:(NSDictionary *)properties;
@end
