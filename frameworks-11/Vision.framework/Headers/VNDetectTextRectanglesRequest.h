/*
 * VNDetectTextRectanglesRequest.h: find the parts of an image that
 * have text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

/* The results are VNTextObservation objects. */
@interface VNDetectTextRectanglesRequest : VNImageBasedRequest
@property (readwrite, nonatomic, assign) BOOL reportCharacterBoxes;
@end
