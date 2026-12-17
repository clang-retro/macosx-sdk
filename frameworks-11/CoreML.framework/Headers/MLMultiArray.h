/*
 * MLMultiArray.h: a multidimensional array of numbers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core ML documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreML/MLExport.h>

/* The type of the elements. The low bits give the size in bits. */
enum {
	MLMultiArrayDataTypeDouble = 0x10000 | 64,
	MLMultiArrayDataTypeFloat32 = 0x10000 | 32,
	MLMultiArrayDataTypeInt32 = 0x20000 | 32
};
typedef NSInteger MLMultiArrayDataType;

@interface MLMultiArray : NSObject

@property (nonatomic, readonly) void *dataPointer;
@property (nonatomic, readonly) MLMultiArrayDataType dataType;
@property (nonatomic, readonly) NSArray *shape;
@property (nonatomic, readonly) NSArray *strides;
@property (nonatomic, readonly) NSInteger count;

- (instancetype)initWithShape:(NSArray *)shape dataType:(MLMultiArrayDataType)dataType
		error:(NSError **)error;
- (instancetype)initWithDataPointer:(void *)dataPointer shape:(NSArray *)shape
		dataType:(MLMultiArrayDataType)dataType strides:(NSArray *)strides
		deallocator:(void (^)(void *bytes))deallocator error:(NSError **)error;

- (NSNumber *)objectAtIndexedSubscript:(NSInteger)idx;
- (NSNumber *)objectForKeyedSubscript:(NSArray *)key;
- (void)setObject:(NSNumber *)obj atIndexedSubscript:(NSInteger)idx;
- (void)setObject:(NSNumber *)obj forKeyedSubscript:(NSArray *)key;

@end
