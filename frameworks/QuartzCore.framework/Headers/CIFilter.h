/*
 * CIFilter.h: the image filters of Core Image, their attributes and
 * their categories (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <QuartzCore/CIImage.h>

@class CIKernel;

/* The keys of the attributes dictionary of a filter. */
extern NSString *kCIAttributeFilterName;
extern NSString *kCIAttributeFilterDisplayName;
extern NSString *kCIAttributeFilterCategories;
extern NSString *kCIAttributeClass;
extern NSString *kCIAttributeType;
extern NSString *kCIAttributeMin;
extern NSString *kCIAttributeMax;
extern NSString *kCIAttributeSliderMin;
extern NSString *kCIAttributeSliderMax;
extern NSString *kCIAttributeDefault;
extern NSString *kCIAttributeIdentity;
extern NSString *kCIAttributeName;
extern NSString *kCIAttributeDisplayName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *kCIAttributeDescription AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIAttributeReferenceDocumentation AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIUIParameterSet AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIUISetBasic AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIUISetIntermediate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIUISetAdvanced AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIUISetDevelopment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The values of kCIAttributeType. */
extern NSString *kCIAttributeTypeTime;
extern NSString *kCIAttributeTypeScalar;
extern NSString *kCIAttributeTypeDistance;
extern NSString *kCIAttributeTypeAngle;
extern NSString *kCIAttributeTypeBoolean;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *kCIAttributeTypeInteger AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIAttributeTypeCount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
extern NSString *kCIAttributeTypePosition;
extern NSString *kCIAttributeTypeOffset;
extern NSString *kCIAttributeTypePosition3;
extern NSString *kCIAttributeTypeRectangle;
extern NSString *kCIAttributeTypeOpaqueColor;
extern NSString *kCIAttributeTypeGradient;

/* The categories of filters. */
extern NSString *kCICategoryDistortionEffect;
extern NSString *kCICategoryGeometryAdjustment;
extern NSString *kCICategoryCompositeOperation;
extern NSString *kCICategoryHalftoneEffect;
extern NSString *kCICategoryColorAdjustment;
extern NSString *kCICategoryColorEffect;
extern NSString *kCICategoryTransition;
extern NSString *kCICategoryTileEffect;
extern NSString *kCICategoryGenerator;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *kCICategoryReduction AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
extern NSString *kCICategoryGradient;
extern NSString *kCICategoryStylize;
extern NSString *kCICategorySharpen;
extern NSString *kCICategoryBlur;
extern NSString *kCICategoryVideo;
extern NSString *kCICategoryStillImage;
extern NSString *kCICategoryInterlaced;
extern NSString *kCICategoryNonSquarePixels;
extern NSString *kCICategoryHighDynamicRange;
extern NSString *kCICategoryBuiltIn;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *kCICategoryFilterGenerator AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The keys of the options of -apply:arguments:options:. */
extern NSString *kCIApplyOptionExtent;
extern NSString *kCIApplyOptionDefinition;
extern NSString *kCIApplyOptionUserInfo;
extern NSString *kCIApplyOptionColorSpace;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The usual names of the input and output keys of filters (10.5 and
 * later). */
extern NSString *kCIOutputImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputBackgroundImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputTimeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputTransformKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputScaleKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputAspectRatioKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputCenterKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputRadiusKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputAngleKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputWidthKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputSharpnessKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputRefractionKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputIntensityKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputEVKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputSaturationKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputColorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputBrightnessKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputContrastKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputGradientImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputMaskImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputShadingImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputTargetImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *kCIInputExtentKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* An image filter. Set its inputs with key-value coding, then read the
 * outputImage key. */
@interface CIFilter : NSObject <NSCopying, NSCoding> {
	void *_priv[8];
}
+ (CIFilter *)filterWithName:(NSString *)name;
+ (CIFilter *)filterWithName:(NSString *)name keysAndValues:(id)key0, ...;
- (NSArray *)inputKeys;
- (NSArray *)outputKeys;
- (void)setDefaults;
- (NSDictionary *)attributes;
- (CIImage *)apply:(CIKernel *)k arguments:(NSArray *)args options:(NSDictionary *)dict;
- (CIImage *)apply:(CIKernel *)k, ...;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* An object that makes filters of a registered name. */
@protocol CIFilterConstructor
- (CIFilter *)filterWithName:(NSString *)name;
@end

/* The registry of the filters of the system. */
@interface CIFilter (CIFilterRegistry)
+ (NSArray *)filterNamesInCategory:(NSString *)category;
+ (NSArray *)filterNamesInCategories:(NSArray *)categories;
+ (void)registerFilterName:(NSString *)name constructor:(id<CIFilterConstructor>)anObject
           classAttributes:(NSDictionary *)attributes;
+ (NSString *)localizedNameForFilterName:(NSString *)filterName;
+ (NSString *)localizedNameForCategory:(NSString *)category;
+ (NSString *)localizedDescriptionForFilterName:(NSString *)filterName;
+ (NSURL *)localizedReferenceDocumentationForFilterName:(NSString *)filterName;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The key of the filter attributes that lists the active keys (10.7). */
extern NSString *const kCIActiveKeys AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
