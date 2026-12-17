/*
 * MTLVertexDescriptor.h: the layout of the vertex data that a render
 * pipeline reads from its vertex buffers (10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLVertexDescriptor_h
#define MTLVertexDescriptor_h

#import <Metal/MTLTypes.h>

/* The format of one vertex attribute. */
enum {
	MTLVertexFormatInvalid = 0,
	MTLVertexFormatUChar2 = 1,
	MTLVertexFormatUChar3 = 2,
	MTLVertexFormatUChar4 = 3,
	MTLVertexFormatChar2 = 4,
	MTLVertexFormatChar3 = 5,
	MTLVertexFormatChar4 = 6,
	MTLVertexFormatUChar2Normalized = 7,
	MTLVertexFormatUChar3Normalized = 8,
	MTLVertexFormatUChar4Normalized = 9,
	MTLVertexFormatChar2Normalized = 10,
	MTLVertexFormatChar3Normalized = 11,
	MTLVertexFormatChar4Normalized = 12,
	MTLVertexFormatUShort2 = 13,
	MTLVertexFormatUShort3 = 14,
	MTLVertexFormatUShort4 = 15,
	MTLVertexFormatShort2 = 16,
	MTLVertexFormatShort3 = 17,
	MTLVertexFormatShort4 = 18,
	MTLVertexFormatUShort2Normalized = 19,
	MTLVertexFormatUShort3Normalized = 20,
	MTLVertexFormatUShort4Normalized = 21,
	MTLVertexFormatShort2Normalized = 22,
	MTLVertexFormatShort3Normalized = 23,
	MTLVertexFormatShort4Normalized = 24,
	MTLVertexFormatHalf2 = 25,
	MTLVertexFormatHalf3 = 26,
	MTLVertexFormatHalf4 = 27,
	MTLVertexFormatFloat = 28,
	MTLVertexFormatFloat2 = 29,
	MTLVertexFormatFloat3 = 30,
	MTLVertexFormatFloat4 = 31,
	MTLVertexFormatInt = 32,
	MTLVertexFormatInt2 = 33,
	MTLVertexFormatInt3 = 34,
	MTLVertexFormatInt4 = 35,
	MTLVertexFormatUInt = 36,
	MTLVertexFormatUInt2 = 37,
	MTLVertexFormatUInt3 = 38,
	MTLVertexFormatUInt4 = 39,
	MTLVertexFormatInt1010102Normalized = 40,
	MTLVertexFormatUInt1010102Normalized = 41,
	MTLVertexFormatUChar4Normalized_BGRA = 42,
	MTLVertexFormatUChar = 45,
	MTLVertexFormatChar = 46,
	MTLVertexFormatUCharNormalized = 47,
	MTLVertexFormatCharNormalized = 48,
	MTLVertexFormatUShort = 49,
	MTLVertexFormatShort = 50,
	MTLVertexFormatUShortNormalized = 51,
	MTLVertexFormatShortNormalized = 52,
	MTLVertexFormatHalf = 53
};
typedef NSUInteger MTLVertexFormat;

/* How often the pipeline reads a new value from a vertex buffer. */
enum {
	MTLVertexStepFunctionConstant = 0,
	MTLVertexStepFunctionPerVertex = 1,
	MTLVertexStepFunctionPerInstance = 2,
	MTLVertexStepFunctionPerPatch = 3,
	MTLVertexStepFunctionPerPatchControlPoint = 4
};
typedef NSUInteger MTLVertexStepFunction;

/* The stride and step of one vertex buffer. */
@interface MTLVertexBufferLayoutDescriptor : NSObject <NSCopying>
@property NSUInteger stride;
@property MTLVertexStepFunction stepFunction;
@property NSUInteger stepRate;
@end

@interface MTLVertexBufferLayoutDescriptorArray : NSObject
- (MTLVertexBufferLayoutDescriptor *)objectAtIndexedSubscript:(NSUInteger)index;
- (void)setObject:(MTLVertexBufferLayoutDescriptor *)bufferDesc atIndexedSubscript:(NSUInteger)index;
@end

/* The format, offset and buffer of one vertex attribute. */
@interface MTLVertexAttributeDescriptor : NSObject <NSCopying>
@property MTLVertexFormat format;
@property NSUInteger offset;
@property NSUInteger bufferIndex;
@end

@interface MTLVertexAttributeDescriptorArray : NSObject
- (MTLVertexAttributeDescriptor *)objectAtIndexedSubscript:(NSUInteger)index;
- (void)setObject:(MTLVertexAttributeDescriptor *)attributeDesc atIndexedSubscript:(NSUInteger)index;
@end

@interface MTLVertexDescriptor : NSObject <NSCopying>
+ (MTLVertexDescriptor *)vertexDescriptor;
@property (readonly) MTLVertexBufferLayoutDescriptorArray *layouts;
@property (readonly) MTLVertexAttributeDescriptorArray *attributes;
- (void)reset;
@end

#endif
