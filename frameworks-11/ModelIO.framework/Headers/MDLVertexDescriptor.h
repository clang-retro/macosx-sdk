/*
 * MDLVertexDescriptor.h: the layout of the vertex data of a mesh.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>

/* The names of the usual vertex attributes. */
MDL_EXPORT NSString * const MDLVertexAttributeAnisotropy;
MDL_EXPORT NSString * const MDLVertexAttributeBinormal;
MDL_EXPORT NSString * const MDLVertexAttributeBitangent;
MDL_EXPORT NSString * const MDLVertexAttributeColor;
MDL_EXPORT NSString * const MDLVertexAttributeEdgeCrease;
MDL_EXPORT NSString * const MDLVertexAttributeJointIndices;
MDL_EXPORT NSString * const MDLVertexAttributeJointWeights;
MDL_EXPORT NSString * const MDLVertexAttributeNormal;
MDL_EXPORT NSString * const MDLVertexAttributeOcclusionValue;
MDL_EXPORT NSString * const MDLVertexAttributePosition;
MDL_EXPORT NSString * const MDLVertexAttributeShadingBasisU;
MDL_EXPORT NSString * const MDLVertexAttributeShadingBasisV;
MDL_EXPORT NSString * const MDLVertexAttributeSubdivisionStencil;
MDL_EXPORT NSString * const MDLVertexAttributeTangent;
MDL_EXPORT NSString * const MDLVertexAttributeTextureCoordinate;

/* The format of a vertex attribute: the type bits and the count of
 * elements in the low bits. */
enum {
	MDLVertexFormatInvalid = 0,
	MDLVertexFormatPackedBit = 0x1000,
	MDLVertexFormatUCharBits = 0x10000,
	MDLVertexFormatCharBits = 0x20000,
	MDLVertexFormatUCharNormalizedBits = 0x30000,
	MDLVertexFormatCharNormalizedBits = 0x40000,
	MDLVertexFormatUShortBits = 0x50000,
	MDLVertexFormatShortBits = 0x60000,
	MDLVertexFormatUShortNormalizedBits = 0x70000,
	MDLVertexFormatShortNormalizedBits = 0x80000,
	MDLVertexFormatUIntBits = 0x90000,
	MDLVertexFormatIntBits = 0xA0000,
	MDLVertexFormatHalfBits = 0xB0000,
	MDLVertexFormatFloatBits = 0xC0000,

	MDLVertexFormatUChar = 0x10001, MDLVertexFormatUChar2, MDLVertexFormatUChar3, MDLVertexFormatUChar4,
	MDLVertexFormatChar = 0x20001, MDLVertexFormatChar2, MDLVertexFormatChar3, MDLVertexFormatChar4,
	MDLVertexFormatUCharNormalized = 0x30001, MDLVertexFormatUChar2Normalized,
	MDLVertexFormatUChar3Normalized, MDLVertexFormatUChar4Normalized,
	MDLVertexFormatCharNormalized = 0x40001, MDLVertexFormatChar2Normalized,
	MDLVertexFormatChar3Normalized, MDLVertexFormatChar4Normalized,
	MDLVertexFormatUShort = 0x50001, MDLVertexFormatUShort2, MDLVertexFormatUShort3, MDLVertexFormatUShort4,
	MDLVertexFormatShort = 0x60001, MDLVertexFormatShort2, MDLVertexFormatShort3, MDLVertexFormatShort4,
	MDLVertexFormatUShortNormalized = 0x70001, MDLVertexFormatUShort2Normalized,
	MDLVertexFormatUShort3Normalized, MDLVertexFormatUShort4Normalized,
	MDLVertexFormatShortNormalized = 0x80001, MDLVertexFormatShort2Normalized,
	MDLVertexFormatShort3Normalized, MDLVertexFormatShort4Normalized,
	MDLVertexFormatUInt = 0x90001, MDLVertexFormatUInt2, MDLVertexFormatUInt3, MDLVertexFormatUInt4,
	MDLVertexFormatInt = 0xA0001, MDLVertexFormatInt2, MDLVertexFormatInt3, MDLVertexFormatInt4,
	MDLVertexFormatHalf = 0xB0001, MDLVertexFormatHalf2, MDLVertexFormatHalf3, MDLVertexFormatHalf4,
	MDLVertexFormatFloat = 0xC0001, MDLVertexFormatFloat2, MDLVertexFormatFloat3, MDLVertexFormatFloat4,
	MDLVertexFormatInt1010102Normalized = 0xA0000 | 0x1000 | 4,
	MDLVertexFormatUInt1010102Normalized = 0x90000 | 0x1000 | 4
};
typedef NSUInteger MDLVertexFormat;

/* The stride of one vertex buffer. */
@interface MDLVertexBufferLayout : NSObject <NSCopying>
- (instancetype)initWithStride:(NSUInteger)stride;
@property (nonatomic, assign) NSUInteger stride;
@end

/* The name, format, offset and buffer of one vertex attribute. */
@interface MDLVertexAttribute : NSObject <NSCopying>
- (instancetype)initWithName:(NSString *)name format:(MDLVertexFormat)format
		offset:(NSUInteger)offset bufferIndex:(NSUInteger)bufferIndex;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, assign) MDLVertexFormat format;
@property (nonatomic, assign) NSUInteger offset;
@property (nonatomic, assign) NSUInteger bufferIndex;
@property (nonatomic, assign) NSTimeInterval time;
@property (nonatomic, assign) vector_float4 initializationValue;
@end

@interface MDLVertexDescriptor : NSObject <NSCopying>
- (instancetype)initWithVertexDescriptor:(MDLVertexDescriptor *)vertexDescriptor;
- (MDLVertexAttribute *)attributeNamed:(NSString *)name;
- (void)addOrReplaceAttribute:(MDLVertexAttribute *)attribute;
- (void)removeAttributeNamed:(NSString *)name;
@property (nonatomic, retain) NSMutableArray *attributes;
@property (nonatomic, retain) NSMutableArray *layouts;
- (void)reset;
- (void)setPackedStrides;
- (void)setPackedOffsets;
@end
