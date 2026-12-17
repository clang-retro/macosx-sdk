/*
 * MLFeatureDescription.h: the name and type of one input or output.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLFeatureType.h>

@class MLFeatureValue;

@interface MLFeatureDescription : NSObject <NSCopying>
@property (nonatomic, readonly, copy) NSString *name;
@property (nonatomic, readonly) MLFeatureType type;
@property (nonatomic, readonly, getter=isOptional) BOOL optional;
- (BOOL)isAllowedValue:(MLFeatureValue *)value;
@end
