/*
 * NSColorSpace.h: a color space of the Application Kit (10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <ApplicationServices/ApplicationServices.h>

@class NSArray, NSData, NSString;

/* The models of the color spaces. */
typedef enum {
	NSUnknownColorSpaceModel = -1,
	NSGrayColorSpaceModel,
	NSRGBColorSpaceModel,
	NSCMYKColorSpaceModel,
	NSLABColorSpaceModel,
	NSDeviceNColorSpaceModel,
	NSIndexedColorSpaceModel,
	NSPatternColorSpaceModel
} NSColorSpaceModel;

/* A color space, from an ICC profile, a ColorSync profile or a Quartz
   color space. */
@interface NSColorSpace : NSObject <NSCoding> {
@private
	void *_retro_NSColorSpace_reserved[8];
}
- (id)initWithICCProfileData:(NSData *)iccData;
- (NSData *)ICCProfileData;
- (id)initWithColorSyncProfile:(void *)prof;
- (void *)colorSyncProfile;
- (int)numberOfColorComponents;
- (NSColorSpaceModel)colorSpaceModel;
- (NSString *)localizedName;
+ (NSColorSpace *)genericRGBColorSpace;
+ (NSColorSpace *)genericGrayColorSpace;
+ (NSColorSpace *)genericCMYKColorSpace;
+ (NSColorSpace *)deviceRGBColorSpace;
+ (NSColorSpace *)deviceGrayColorSpace;
+ (NSColorSpace *)deviceCMYKColorSpace;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)initWithCGColorSpace:(CGColorSpaceRef)cgColorSpace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (CGColorSpaceRef)CGColorSpace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSColorSpace *)sRGBColorSpace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSArray *)availableColorSpacesWithModel:(NSColorSpaceModel)model AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
