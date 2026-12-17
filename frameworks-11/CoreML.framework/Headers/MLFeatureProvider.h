/*
 * MLFeatureProvider.h: a set of named feature values, the input or the
 * output of a prediction.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>

@class MLFeatureValue;

@protocol MLFeatureProvider
@property (nonatomic, readonly) NSSet *featureNames;
- (MLFeatureValue *)featureValueForName:(NSString *)featureName;
@end

/* A feature provider that keeps its values in a dictionary. */
@interface MLDictionaryFeatureProvider : NSObject <MLFeatureProvider>
@property (nonatomic, readonly) NSDictionary *dictionary;
- (instancetype)initWithDictionary:(NSDictionary *)dictionary error:(NSError **)error;
- (MLFeatureValue *)objectForKeyedSubscript:(NSString *)featureName;
@end

/* A set of feature providers for a batch prediction (10.14 and later). */
@protocol MLBatchProvider
@property (nonatomic, readonly) NSInteger count;
- (id <MLFeatureProvider>)featuresAtIndex:(NSInteger)index;
@end

/* A batch provider that keeps its feature providers in an array. */
@interface MLArrayBatchProvider : NSObject <MLBatchProvider>
@property (nonatomic, readonly) NSArray *array;
- (instancetype)initWithFeatureProviderArray:(NSArray *)array;
- (instancetype)initWithDictionary:(NSDictionary *)dictionary error:(NSError **)error;
@end
