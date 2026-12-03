/*
 * CIRAWFilter.h: filters that decode the RAW images of digital cameras
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <QuartzCore/CIFilter.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* Make a RAW filter for the image file at URL, or for the image data
 * DATA. The output image of the filter is the decoded image. */
@interface CIFilter (CIRAWFilter)
+ (CIFilter *)filterWithImageURL:(NSURL *)url options:(NSDictionary *)options
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (CIFilter *)filterWithImageData:(NSData *)data options:(NSDictionary *)options
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* The options and the input keys of a RAW filter. */
extern NSString *const kCIInputDecoderVersionKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCISupportedDecoderVersionsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputBoostKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputNeutralChromaticityXKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputNeutralChromaticityYKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputNeutralTemperatureKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputNeutralTintKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputNeutralLocationKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputScaleFactorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputAllowDraftModeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputIgnoreImageOrientationKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputImageOrientationKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputEnableSharpeningKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputEnableChromaticNoiseTrackingKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputBoostShadowAmountKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIInputBiasKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The output key of the native size of the image (10.6). */
extern NSString *const kCIOutputNativeSizeKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The input keys of the noise reduction amount and of a filter that
   works in linear space (10.7). */
extern NSString *const kCIInputNoiseReductionAmountKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString *const kCIInputLinearSpaceFilter AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
