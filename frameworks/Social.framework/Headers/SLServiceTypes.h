/*
 * SLServiceTypes.h: the identifiers of the social networking services.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Social documentation.
 */
#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define SOCIAL_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define SOCIAL_EXTERN extern __attribute__((visibility("default")))
#endif

SOCIAL_EXTERN NSString *const SLServiceTypeTwitter;
SOCIAL_EXTERN NSString *const SLServiceTypeFacebook;
SOCIAL_EXTERN NSString *const SLServiceTypeSinaWeibo;
