/*
 * MPSMatrix.h: matrices, vectors and the matrix multiplication kernel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal Performance Shaders documentation.
 */
#import <MetalPerformanceShaders/MPSKernel.h>

/* The description of a matrix. */
@interface MPSMatrixDescriptor : NSObject
@property NSUInteger rows;
@property NSUInteger columns;
@property (readonly) NSUInteger matrices;
@property MPSDataType dataType;
@property NSUInteger rowBytes;
@property (readonly) NSUInteger matrixBytes;
+ (MPSMatrixDescriptor *)matrixDescriptorWithRows:(NSUInteger)rows columns:(NSUInteger)columns
		rowBytes:(NSUInteger)rowBytes dataType:(MPSDataType)dataType;
+ (MPSMatrixDescriptor *)matrixDescriptorWithRows:(NSUInteger)rows columns:(NSUInteger)columns
		matrices:(NSUInteger)matrices rowBytes:(NSUInteger)rowBytes matrixBytes:(NSUInteger)matrixBytes
		dataType:(MPSDataType)dataType;
+ (size_t)rowBytesForColumns:(NSUInteger)columns dataType:(MPSDataType)dataType;
@end

/* The description of a vector. */
@interface MPSVectorDescriptor : NSObject
@property NSUInteger length;
@property (readonly) NSUInteger vectors;
@property MPSDataType dataType;
@property (readonly) NSUInteger vectorBytes;
+ (MPSVectorDescriptor *)vectorDescriptorWithLength:(NSUInteger)length dataType:(MPSDataType)dataType;
+ (size_t)vectorBytesForLength:(NSUInteger)length dataType:(MPSDataType)dataType;
@end

/* A matrix in a Metal buffer. */
@interface MPSMatrix : NSObject
@property (readonly, retain) id <MTLDevice> device;
@property (readonly) NSUInteger rows;
@property (readonly) NSUInteger columns;
@property (readonly) NSUInteger matrices;
@property (readonly) MPSDataType dataType;
@property (readonly) NSUInteger rowBytes;
@property (readonly) NSUInteger matrixBytes;
@property (readonly) id <MTLBuffer> data;
- (instancetype)initWithBuffer:(id <MTLBuffer>)buffer descriptor:(MPSMatrixDescriptor *)descriptor;
- (instancetype)initWithDevice:(id <MTLDevice>)device descriptor:(MPSMatrixDescriptor *)descriptor;
- (void)synchronizeOnCommandBuffer:(id <MTLCommandBuffer>)commandBuffer;
- (NSUInteger)resourceSize;
@end

/* A vector in a Metal buffer. */
@interface MPSVector : NSObject
@property (readonly, retain) id <MTLDevice> device;
@property (readonly) NSUInteger length;
@property (readonly) NSUInteger vectors;
@property (readonly) MPSDataType dataType;
@property (readonly) NSUInteger vectorBytes;
@property (readonly) id <MTLBuffer> data;
- (instancetype)initWithBuffer:(id <MTLBuffer>)buffer descriptor:(MPSVectorDescriptor *)descriptor;
- (instancetype)initWithDevice:(id <MTLDevice>)device descriptor:(MPSVectorDescriptor *)descriptor;
- (void)synchronizeOnCommandBuffer:(id <MTLCommandBuffer>)commandBuffer;
- (NSUInteger)resourceSize;
@end

/* The base class of the matrix kernels. */
@interface MPSMatrixBinaryKernel : MPSKernel
@property MTLOrigin primarySourceMatrixOrigin;
@property MTLOrigin secondarySourceMatrixOrigin;
@property MTLOrigin resultMatrixOrigin;
@property NSUInteger batchStart;
@property NSUInteger batchSize;
@end

/* C = alpha * op(A) * op(B) + beta * C. */
@interface MPSMatrixMultiplication : MPSKernel
@property MTLOrigin resultMatrixOrigin;
@property MTLOrigin leftMatrixOrigin;
@property MTLOrigin rightMatrixOrigin;
@property NSUInteger batchStart;
@property NSUInteger batchSize;
- (instancetype)initWithDevice:(id <MTLDevice>)device transposeLeft:(BOOL)transposeLeft
		transposeRight:(BOOL)transposeRight resultRows:(NSUInteger)resultRows
		resultColumns:(NSUInteger)resultColumns interiorColumns:(NSUInteger)interiorColumns
		alpha:(double)alpha beta:(double)beta;
- (instancetype)initWithDevice:(id <MTLDevice>)device resultRows:(NSUInteger)resultRows
		resultColumns:(NSUInteger)resultColumns interiorColumns:(NSUInteger)interiorColumns;
- (void)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer leftMatrix:(MPSMatrix *)leftMatrix
		rightMatrix:(MPSMatrix *)rightMatrix resultMatrix:(MPSMatrix *)resultMatrix;
@end
