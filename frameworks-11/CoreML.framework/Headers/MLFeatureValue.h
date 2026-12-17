/*
 * MLFeatureValue.h: the value of one input or output of a model.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLFeatureType.h>

@class MLMultiArray;

@interface MLFeatureValue : NSObject <NSCopying>

@property (nonatomic, readonly) MLFeatureType type;
@property (nonatomic, readonly, getter=isUndefined) BOOL undefined;
@property (nonatomic, readonly) int64_t int64Value;
@property (nonatomic, readonly) double doubleValue;
@property (nonatomic, readonly, copy) NSString *stringValue;
@property (nonatomic, readonly) MLMultiArray *multiArrayValue;
@property (nonatomic, readonly) NSDictionary *dictionaryValue;

+ (instancetype)featureValueWithInt64:(int64_t)value;
+ (instancetype)featureValueWithDouble:(double)value;
+ (instancetype)featureValueWithString:(NSString *)value;
+ (instancetype)featureValueWithMultiArray:(MLMultiArray *)value;
+ (instancetype)undefinedFeatureValueWithType:(MLFeatureType)type;
+ (instancetype)featureValueWithDictionary:(NSDictionary *)value error:(NSError **)error;

- (BOOL)isEqualToFeatureValue:(MLFeatureValue *)value;

@end
