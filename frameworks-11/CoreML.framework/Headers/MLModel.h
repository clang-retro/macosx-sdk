/*
 * MLModel.h: a compiled machine learning model, its configuration and
 * the options of a prediction.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>
#import <CoreML/MLFeatureProvider.h>

@class MLModelDescription;

/* The processing units that a model can use (10.14 and later). */
enum {
	MLComputeUnitsCPUOnly = 0,
	MLComputeUnitsCPUAndGPU = 1,
	MLComputeUnitsAll = 2
};
typedef NSInteger MLComputeUnits;

/* The settings of a model when it loads (10.14 and later). */
@interface MLModelConfiguration : NSObject <NSCopying>
@property (nonatomic) MLComputeUnits computeUnits;
@end

/* The options of one prediction. */
@interface MLPredictionOptions : NSObject
@property (nonatomic) BOOL usesCPUOnly;
@end

@interface MLModel : NSObject

@property (nonatomic, readonly) MLModelDescription *modelDescription;
@property (nonatomic, readonly) MLModelConfiguration *configuration;

+ (instancetype)modelWithContentsOfURL:(NSURL *)url error:(NSError **)error;
+ (instancetype)modelWithContentsOfURL:(NSURL *)url
		configuration:(MLModelConfiguration *)configuration error:(NSError **)error;

/* Compile a model specification (.mlmodel) to a model folder (.mlmodelc). */
+ (NSURL *)compileModelAtURL:(NSURL *)modelURL error:(NSError **)error;

- (id <MLFeatureProvider>)predictionFromFeatures:(id <MLFeatureProvider>)input
		error:(NSError **)error;
- (id <MLFeatureProvider>)predictionFromFeatures:(id <MLFeatureProvider>)input
		options:(MLPredictionOptions *)options error:(NSError **)error;
- (id <MLBatchProvider>)predictionsFromBatch:(id <MLBatchProvider>)inputBatch
		options:(MLPredictionOptions *)options error:(NSError **)error;

@end
