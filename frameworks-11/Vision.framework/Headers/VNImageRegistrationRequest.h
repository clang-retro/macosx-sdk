/*
 * VNImageRegistrationRequest.h: find the change that aligns two images.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNTargetedImageRequest.h>

/* The base class of the registration requests. */
@interface VNImageRegistrationRequest : VNTargetedImageRequest
@end

/* The result is a VNImageTranslationAlignmentObservation object. */
@interface VNTranslationalImageRegistrationRequest : VNImageRegistrationRequest
@end

/* The result is a VNImageHomographicAlignmentObservation object. */
@interface VNHomographicImageRegistrationRequest : VNImageRegistrationRequest
@end
