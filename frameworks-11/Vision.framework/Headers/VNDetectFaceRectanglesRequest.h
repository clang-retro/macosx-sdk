/*
 * VNDetectFaceRectanglesRequest.h: find the faces in an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

/* The results are VNFaceObservation objects. */
@interface VNDetectFaceRectanglesRequest : VNImageBasedRequest
@end

enum {
	VNDetectFaceRectanglesRequestRevision1 = 1,
	VNDetectFaceRectanglesRequestRevision2 = 2
};
