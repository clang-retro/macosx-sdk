/*
 * VNFaceLandmarks.h: the landmarks of a face (eyes, nose, lips and
 * contour) as point regions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNTypes.h>
#import <ApplicationServices/ApplicationServices.h>
#include <simd/simd.h>

/* The base class of a landmark region. */
@interface VNFaceLandmarkRegion : NSObject <NSCopying, NSSecureCoding>
@property (readonly) NSUInteger pointCount;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* A landmark region in two dimensions. */
@interface VNFaceLandmarkRegion2D : VNFaceLandmarkRegion
/* The points, normalized to the bounding box of the face. */
@property (readonly) const CGPoint *normalizedPoints;
/* Return the points in image coordinates. */
- (const CGPoint *)pointsInImageOfSize:(CGSize)imageSize;
@end

/* The base class of a set of landmarks. */
@interface VNFaceLandmarks : NSObject <NSCopying, NSSecureCoding>
@property (readonly) VNConfidence confidence;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* The landmarks of a face in two dimensions. */
@interface VNFaceLandmarks2D : VNFaceLandmarks
@property (readonly) VNFaceLandmarkRegion2D *allPoints;
@property (readonly) VNFaceLandmarkRegion2D *faceContour;
@property (readonly) VNFaceLandmarkRegion2D *leftEye;
@property (readonly) VNFaceLandmarkRegion2D *rightEye;
@property (readonly) VNFaceLandmarkRegion2D *leftEyebrow;
@property (readonly) VNFaceLandmarkRegion2D *rightEyebrow;
@property (readonly) VNFaceLandmarkRegion2D *nose;
@property (readonly) VNFaceLandmarkRegion2D *noseCrest;
@property (readonly) VNFaceLandmarkRegion2D *medianLine;
@property (readonly) VNFaceLandmarkRegion2D *outerLips;
@property (readonly) VNFaceLandmarkRegion2D *innerLips;
@property (readonly) VNFaceLandmarkRegion2D *leftPupil;
@property (readonly) VNFaceLandmarkRegion2D *rightPupil;
@end
