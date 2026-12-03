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

#endif
