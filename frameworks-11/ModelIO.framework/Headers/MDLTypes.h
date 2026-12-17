/*
 * MDLTypes.h: the common types and the linkage macro of Model I/O.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#ifndef MDLTypes_h
#define MDLTypes_h

#import <Foundation/Foundation.h>
#include <simd/simd.h>

#ifdef __cplusplus
#define MDL_EXPORT extern "C"
#else
#define MDL_EXPORT extern
#endif

/* The size in bits of one index of a submesh. */
enum {
	MDLIndexBitDepthInvalid = 0,
	MDLIndexBitDepthUInt8 = 8,
	MDLIndexBitDepthUint8 = 8,
	MDLIndexBitDepthUInt16 = 16,
	MDLIndexBitDepthUint16 = 16,
	MDLIndexBitDepthUInt32 = 32,
	MDLIndexBitDepthUint32 = 32
};
typedef NSUInteger MDLIndexBitDepth;

/* The kind of primitive that the indices of a submesh make. */
enum {
	MDLGeometryTypePoints = 0,
	MDLGeometryTypeLines = 1,
	MDLGeometryTypeTriangles = 2,
	MDLGeometryTypeTriangleStrips = 3,
	MDLGeometryTypeQuads = 4,
	MDLGeometryTypeVariableTopology = 5
};
typedef NSInteger MDLGeometryType;

/* The precision of the data that an asset loads. */
enum {
	MDLDataPrecisionUndefined = 0,
	MDLDataPrecisionFloat = 1,
	MDLDataPrecisionDouble = 2
};
typedef NSUInteger MDLDataPrecision;

/* A box that is aligned with the axes. */
typedef struct {
	vector_float3 maxBounds;
	vector_float3 minBounds;
} MDLAxisAlignedBoundingBox;

/* An object that has a name. */
@protocol MDLNamed
@property (nonatomic, copy) NSString *name;
@end

/* A part of an object (for example its transform). */
@protocol MDLComponent <NSObject>
@end

/* An object that contains other objects. */
@protocol MDLObjectContainerComponent <MDLComponent, NSFastEnumeration>
- (void)addObject:(id)object;
- (void)removeObject:(id)object;
@property (nonatomic, readonly, retain) NSArray *objects;
@end

#endif
