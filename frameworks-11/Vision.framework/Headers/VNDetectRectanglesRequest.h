/*
 * VNDetectRectanglesRequest.h: find four-sided shapes in an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

/* The results are VNRectangleObservation objects. */
@interface VNDetectRectanglesRequest : VNImageBasedRequest
@property (readwrite, nonatomic, assign) VNAspectRatio minimumAspectRatio;
@property (readwrite, nonatomic, assign) VNAspectRatio maximumAspectRatio;
@property (readwrite, nonatomic, assign) VNDegrees quadratureTolerance;
@property (readwrite, nonatomic, assign) float minimumSize;
@property (readwrite, nonatomic, assign) VNConfidence minimumConfidence;
@property (readwrite, nonatomic, assign) NSUInteger maximumObservations;
@end
