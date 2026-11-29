/*
 * NSValueTransformer.h: change a value into another value (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSString;

FOUNDATION_EXPORT NSString * const NSNegateBooleanTransformerName;
FOUNDATION_EXPORT NSString * const NSIsNilTransformerName;
FOUNDATION_EXPORT NSString * const NSIsNotNilTransformerName;
FOUNDATION_EXPORT NSString * const NSUnarchiveFromDataTransformerName;
FOUNDATION_EXPORT NSString * const NSKeyedUnarchiveFromDataTransformerName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Changes values in one direction, and in the reverse direction if it can. */
@interface NSValueTransformer : NSObject
+ (void)setValueTransformer:(NSValueTransformer *)transformer forName:(NSString *)name;
+ (NSValueTransformer *)valueTransformerForName:(NSString *)name;
+ (NSArray *)valueTransformerNames;
+ (Class)transformedValueClass;
+ (BOOL)allowsReverseTransformation;
- (id)transformedValue:(id)value;
- (id)reverseTransformedValue:(id)value;
@end
