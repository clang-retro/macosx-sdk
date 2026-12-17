/*
 * VNDetectHorizonRequest.h: find the angle of the horizon in an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

/* The result is a VNHorizonObservation object. */
@interface VNDetectHorizonRequest : VNImageBasedRequest
@end
