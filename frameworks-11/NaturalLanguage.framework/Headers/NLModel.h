/*
 * NLModel.h: a custom text classifier or word tagger, made from a
 * Core ML model.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Natural Language documentation.
 */
#import <NaturalLanguage/NLLanguage.h>
#import <CoreML/CoreML.h>

/* The kind of a model. */
enum {
	NLModelTypeClassifier = 0,
	NLModelTypeSequence = 1
};
typedef NSInteger NLModelType;

/* The properties of a model. */
@interface NLModelConfiguration : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly) NLModelType type;
@property (nonatomic, readonly, copy) NLLanguage language;
@property (nonatomic, readonly) NSUInteger revision;
+ (NSIndexSet *)supportedRevisionsForType:(NLModelType)type;
+ (NSUInteger)currentRevisionForType:(NLModelType)type;
@end

@interface NLModel : NSObject
+ (instancetype)modelWithMLModel:(MLModel *)mlModel error:(NSError **)error;
+ (instancetype)modelWithContentsOfURL:(NSURL *)url error:(NSError **)error;
@property (nonatomic, readonly, copy) NLModelConfiguration *configuration;
- (NSString *)predictedLabelForString:(NSString *)string;
- (NSArray *)predictedLabelsForTokens:(NSArray *)tokens;
@end
