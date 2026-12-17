/*
 * MLModelError.h: the errors of Core ML.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>

/* The error domain of Core ML. */
ML_EXPORT NSString * const MLModelErrorDomain;

/* The error codes. */
enum {
	MLModelErrorGeneric = 0,
	MLModelErrorFeatureType = 1,
	MLModelErrorIO = 3,
	MLModelErrorCustomLayer = 4,
	MLModelErrorCustomModel = 5
};
typedef NSInteger MLModelError;
