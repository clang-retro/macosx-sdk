/*
 * CIFeature.h: a feature that a detector finds in an image, for
 * example a face (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* A feature of an image. */
@interface CIFeature : NSObject {
@private
	void *_retro_CIFeature_reserved[1];
}
/* Return the type of the feature, for example CIFeatureTypeFace. */
- (NSString *)type;
/* Return the bounds of the feature, in image coordinates. */
- (CGRect)bounds;
@end

/* The type of a face feature. */
extern NSString *const CIFeatureTypeFace AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* A face in an image, with the positions of the eyes and of the mouth. */
@interface CIFaceFeature : CIFeature {
@private
	void *_retro_CIFaceFeature_reserved[8];
}
/* Return YES when the position is known, and return the position. */
- (BOOL)hasLeftEyePosition;
- (CGPoint)leftEyePosition;
- (BOOL)hasRightEyePosition;
- (CGPoint)rightEyePosition;
- (BOOL)hasMouthPosition;
- (CGPoint)mouthPosition;
@end

#endif
