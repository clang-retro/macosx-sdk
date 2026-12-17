/*
 * MPSCoreTypes.h: the linkage macro and the basic types of Metal
 * Performance Shaders.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal Performance Shaders documentation.
 */
#ifndef MPSCoreTypes_h
#define MPSCoreTypes_h

#import <Metal/Metal.h>
#include <CoreGraphics/CoreGraphics.h>
#include <simd/simd.h>

/* The opaque color conversion object of Core Graphics (10.12). */
typedef const struct CGColorConversionInfo *CGColorConversionInfoRef;

#ifdef __cplusplus
#define MPS_EXPORT extern "C"
#else
#define MPS_EXPORT extern
#endif

/* The options of a kernel. */
enum {
	MPSKernelOptionsNone = 0,
	MPSKernelOptionsSkipAPIValidation = 1U << 0,
	MPSKernelOptionsAllowReducedPrecision = 1U << 1,
	MPSKernelOptionsDisableInternalTiling = 1U << 2,
	MPSKernelOptionsInsertDebugGroups = 1U << 3,
	MPSKernelOptionsVerbose = 1U << 4
};
typedef NSUInteger MPSKernelOptions;

/* What a kernel does at the edge of an image. */
enum {
	MPSImageEdgeModeZero = 0,
	MPSImageEdgeModeClamp = 1
};
typedef NSUInteger MPSImageEdgeMode;

/* The data type of the channels of an image. */
enum {
	MPSImageFeatureChannelFormatNone = 0,
	MPSImageFeatureChannelFormatUnorm8 = 1,
	MPSImageFeatureChannelFormatUnorm16 = 2,
	MPSImageFeatureChannelFormatFloat16 = 3,
	MPSImageFeatureChannelFormatFloat32 = 4
};
typedef NSUInteger MPSImageFeatureChannelFormat;

/* The data types of matrices and vectors. */
enum {
	MPSDataTypeInvalid = 0,
	MPSDataTypeFloatBit = 0x10000000,
	MPSDataTypeFloat32 = MPSDataTypeFloatBit | 32,
	MPSDataTypeFloat16 = MPSDataTypeFloatBit | 16,
	MPSDataTypeSignedBit = 0x20000000,
	MPSDataTypeInt8 = MPSDataTypeSignedBit | 8,
	MPSDataTypeInt16 = MPSDataTypeSignedBit | 16,
	MPSDataTypeInt32 = MPSDataTypeSignedBit | 32,
	MPSDataTypeUInt8 = 8,
	MPSDataTypeUInt16 = 16,
	MPSDataTypeUInt32 = 32,
	MPSDataTypeNormalizedBit = 0x40000000,
	MPSDataTypeUnorm1 = MPSDataTypeNormalizedBit | 1,
	MPSDataTypeUnorm8 = MPSDataTypeNormalizedBit | 8
};
typedef uint32_t MPSDataType;

/* A point, a size and a region in three dimensions. */
typedef struct { double x, y, z; } MPSOrigin;
typedef struct { double width, height, depth; } MPSSize;
typedef struct { MPSOrigin origin; MPSSize size; } MPSRegion;

/* The offset of a kernel in pixels. */
typedef struct { NSInteger x, y, z; } MPSOffset;

/* A scale and translation transform. */
typedef struct { double scaleX, scaleY, translateX, translateY; } MPSScaleTransform;

/* The rectangle that means "no clipping". */
MPS_EXPORT const MTLRegion MPSRectNoClip;

#endif
