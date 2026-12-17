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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The tracking data and the angle of the face (10.8). */
- (BOOL)hasTrackingID;
- (int)trackingID;
- (BOOL)hasTrackingFrameCount;
- (int)trackingFrameCount;
- (BOOL)hasFaceAngle;
- (float)faceAngle;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
/* The smile and the closed eyes (10.9). */
- (BOOL)hasSmile;
- (BOOL)leftEyeClosed;
- (BOOL)rightEyeClosed;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The types of the rectangle, QR code and text features (10.10 and
 * 10.11). */
extern NSString *const CIFeatureTypeRectangle;
extern NSString *const CIFeatureTypeQRCode;
extern NSString *const CIFeatureTypeText;

/* A rectangle in an image, with its four corners. */
@interface CIRectangleFeature : CIFeature
- (CGPoint)topLeft;
- (CGPoint)topRight;
- (CGPoint)bottomLeft;
- (CGPoint)bottomRight;
@end

/* A QR code in an image, with its corners and its message. */
@interface CIQRCodeFeature : CIFeature
- (CGPoint)topLeft;
- (CGPoint)topRight;
- (CGPoint)bottomLeft;
- (CGPoint)bottomRight;
- (NSString *)messageString;
@end

/* A part of an image that has text, with its corners (10.11). */
@interface CITextFeature : CIFeature
- (CGPoint)topLeft;
- (CGPoint)topRight;
- (CGPoint)bottomLeft;
- (CGPoint)bottomRight;
- (NSArray *)subFeatures;
@end
#endif

#endif
