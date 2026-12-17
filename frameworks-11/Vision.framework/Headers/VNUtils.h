/*
 * VNUtils.h: convert between normalized coordinates (0 to 1) and image
 * coordinates (pixels).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNDefines.h>
#import <ApplicationServices/ApplicationServices.h>
#include <simd/simd.h>

/* The rectangle (0, 0, 1, 1). */
VN_EXPORT const CGRect VNNormalizedIdentityRect;

/* Tell if RECT is VNNormalizedIdentityRect. */
VN_EXPORT BOOL VNNormalizedRectIsIdentityRect(CGRect normalizedRect);

VN_EXPORT CGPoint VNImagePointForNormalizedPoint(CGPoint normalizedPoint,
	size_t imageWidth, size_t imageHeight);
VN_EXPORT CGRect VNImageRectForNormalizedRect(CGRect normalizedRect,
	size_t imageWidth, size_t imageHeight);
VN_EXPORT CGRect VNNormalizedRectForImageRect(CGRect imageRect,
	size_t imageWidth, size_t imageHeight);
VN_EXPORT CGPoint VNNormalizedFaceBoundingBoxPointForLandmarkPoint(vector_float2 faceLandmarkPoint,
	CGRect faceBoundingBox, size_t imageWidth, size_t imageHeight);
VN_EXPORT CGPoint VNImagePointForFaceLandmarkPoint(vector_float2 faceLandmarkPoint,
	CGRect faceBoundingBox, size_t imageWidth, size_t imageHeight);
