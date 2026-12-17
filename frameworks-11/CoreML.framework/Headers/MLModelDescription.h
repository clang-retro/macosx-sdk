/*
 * MLModelDescription.h: the inputs, outputs and metadata of a model.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>

@interface MLModelDescription : NSObject
@property (nonatomic, readonly) NSDictionary *inputDescriptionsByName;
@property (nonatomic, readonly) NSDictionary *outputDescriptionsByName;
@property (nonatomic, readonly, copy) NSString *predictedFeatureName;
@property (nonatomic, readonly, copy) NSString *predictedProbabilitiesName;
@property (nonatomic, readonly) NSDictionary *metadata;
@end
