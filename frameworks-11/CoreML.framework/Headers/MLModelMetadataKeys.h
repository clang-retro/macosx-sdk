/*
 * MLModelMetadataKeys.h: the keys of the metadata of a model.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>

typedef NSString *MLModelMetadataKey;
ML_EXPORT MLModelMetadataKey const MLModelDescriptionKey;
ML_EXPORT MLModelMetadataKey const MLModelVersionStringKey;
ML_EXPORT MLModelMetadataKey const MLModelAuthorKey;
ML_EXPORT MLModelMetadataKey const MLModelLicenseKey;
ML_EXPORT MLModelMetadataKey const MLModelCreatorDefinedKey;
