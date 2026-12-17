/*
 * MLFeatureType.h: the types of the inputs and outputs of a model.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>

enum {
	MLFeatureTypeInvalid = 0,
	MLFeatureTypeInt64 = 1,
	MLFeatureTypeDouble = 2,
	MLFeatureTypeString = 3,
	MLFeatureTypeImage = 4,
	MLFeatureTypeMultiArray = 5,
	MLFeatureTypeDictionary = 6,
	MLFeatureTypeSequence = 7
};
typedef NSInteger MLFeatureType;
