/*
 * VNDetectFaceLandmarksRequest.h: find the faces and their landmarks
 * in an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

/* The results are VNFaceObservation objects with landmarks. An input
 * face observation limits the search to that face. */
@interface VNDetectFaceLandmarksRequest : VNImageBasedRequest
@property (readwrite, nonatomic, copy) NSArray *inputFaceObservations;
@end

enum {
	VNDetectFaceLandmarksRequestRevision1 = 1,
	VNDetectFaceLandmarksRequestRevision2 = 2
};
