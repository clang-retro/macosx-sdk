/*
 * CIDetector.h: find features, for example faces, in an image (10.7
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class CIContext, CIImage;

/* A detector of one type of feature. */
@interface CIDetector : NSObject {
@private
	void *_retro_CIDetector_reserved[1];
}
/* Return a detector of TYPE that uses CONTEXT. OPTIONS can give
   CIDetectorAccuracy. */
+ (CIDetector *)detectorOfType:(NSString *)type context:(CIContext *)context options:(NSDictionary *)options;
/* Return the features (CIFeature) in IMAGE. */
- (NSArray *)featuresInImage:(CIImage *)image;
@end

/* The type of a face detector. */
extern NSString *const CIDetectorTypeFace AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The option of the accuracy and its values. */
extern NSString *const CIDetectorAccuracy AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString *const CIDetectorAccuracyLow AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString *const CIDetectorAccuracyHigh AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@interface CIDetector (RetroNewerDetector)
/* Return the features in IMAGE. OPTIONS can give the orientation of
   the image and the face options (10.8). */
- (NSArray *)featuresInImage:(CIImage *)image options:(NSDictionary *)options;
@end

/* The orientation option of featuresInImage:options: (10.8). */
extern NSString *const CIDetectorImageOrientation;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
/* The options that find closed eyes and smiles (10.9). */
extern NSString *const CIDetectorEyeBlink;
extern NSString *const CIDetectorSmile;
/* The options of a face or rectangle detector (10.9 and 10.10). */
extern NSString *const CIDetectorTracking;
extern NSString *const CIDetectorMinFeatureSize;
extern NSString *const CIDetectorFocalLength;
extern NSString *const CIDetectorAspectRatio;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The types of the rectangle, QR code and text detectors (10.10 and
   10.11). */
extern NSString *const CIDetectorTypeRectangle;
extern NSString *const CIDetectorTypeQRCode;
extern NSString *const CIDetectorTypeText;
/* The options of 10.11 and 10.12. */
extern NSString *const CIDetectorReturnSubFeatures;
extern NSString *const CIDetectorMaxFeatureCount;
extern NSString *const CIDetectorNumberOfAngles;
#endif

#endif
