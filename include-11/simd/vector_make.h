/*
 * vector_make.h: the functions that make vectors from scalars.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef SIMD_VECTOR_MAKE
#define SIMD_VECTOR_MAKE

#include <simd/vector_types.h>

/* Make vectors of char. */
SIMD_CFUNC simd_char2 simd_make_char2(char x, char y) { simd_char2 v = { x, y }; return v; }
SIMD_CFUNC simd_char3 simd_make_char3(char x, char y, char z) { simd_char3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_char4 simd_make_char4(char x, char y, char z, char w) { simd_char4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_char3 simd_make_char3(simd_char2 xy, char z) { simd_char3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_char4 simd_make_char4(simd_char3 xyz, char w) { simd_char4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of unsigned char. */
SIMD_CFUNC simd_uchar2 simd_make_uchar2(unsigned char x, unsigned char y) { simd_uchar2 v = { x, y }; return v; }
SIMD_CFUNC simd_uchar3 simd_make_uchar3(unsigned char x, unsigned char y, unsigned char z) { simd_uchar3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_uchar4 simd_make_uchar4(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { simd_uchar4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_uchar3 simd_make_uchar3(simd_uchar2 xy, unsigned char z) { simd_uchar3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_uchar4 simd_make_uchar4(simd_uchar3 xyz, unsigned char w) { simd_uchar4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of short. */
SIMD_CFUNC simd_short2 simd_make_short2(short x, short y) { simd_short2 v = { x, y }; return v; }
SIMD_CFUNC simd_short3 simd_make_short3(short x, short y, short z) { simd_short3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_short4 simd_make_short4(short x, short y, short z, short w) { simd_short4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_short3 simd_make_short3(simd_short2 xy, short z) { simd_short3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_short4 simd_make_short4(simd_short3 xyz, short w) { simd_short4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of unsigned short. */
SIMD_CFUNC simd_ushort2 simd_make_ushort2(unsigned short x, unsigned short y) { simd_ushort2 v = { x, y }; return v; }
SIMD_CFUNC simd_ushort3 simd_make_ushort3(unsigned short x, unsigned short y, unsigned short z) { simd_ushort3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_ushort4 simd_make_ushort4(unsigned short x, unsigned short y, unsigned short z, unsigned short w) { simd_ushort4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_ushort3 simd_make_ushort3(simd_ushort2 xy, unsigned short z) { simd_ushort3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_ushort4 simd_make_ushort4(simd_ushort3 xyz, unsigned short w) { simd_ushort4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of int. */
SIMD_CFUNC simd_int2 simd_make_int2(int x, int y) { simd_int2 v = { x, y }; return v; }
SIMD_CFUNC simd_int3 simd_make_int3(int x, int y, int z) { simd_int3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_int4 simd_make_int4(int x, int y, int z, int w) { simd_int4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_int3 simd_make_int3(simd_int2 xy, int z) { simd_int3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_int4 simd_make_int4(simd_int3 xyz, int w) { simd_int4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of unsigned int. */
SIMD_CFUNC simd_uint2 simd_make_uint2(unsigned int x, unsigned int y) { simd_uint2 v = { x, y }; return v; }
SIMD_CFUNC simd_uint3 simd_make_uint3(unsigned int x, unsigned int y, unsigned int z) { simd_uint3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_uint4 simd_make_uint4(unsigned int x, unsigned int y, unsigned int z, unsigned int w) { simd_uint4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_uint3 simd_make_uint3(simd_uint2 xy, unsigned int z) { simd_uint3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_uint4 simd_make_uint4(simd_uint3 xyz, unsigned int w) { simd_uint4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of float. */
SIMD_CFUNC simd_float2 simd_make_float2(float x, float y) { simd_float2 v = { x, y }; return v; }
SIMD_CFUNC simd_float3 simd_make_float3(float x, float y, float z) { simd_float3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_float4 simd_make_float4(float x, float y, float z, float w) { simd_float4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_float3 simd_make_float3(simd_float2 xy, float z) { simd_float3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_float4 simd_make_float4(simd_float3 xyz, float w) { simd_float4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of long. */
SIMD_CFUNC simd_long2 simd_make_long2(long x, long y) { simd_long2 v = { x, y }; return v; }
SIMD_CFUNC simd_long3 simd_make_long3(long x, long y, long z) { simd_long3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_long4 simd_make_long4(long x, long y, long z, long w) { simd_long4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_long3 simd_make_long3(simd_long2 xy, long z) { simd_long3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_long4 simd_make_long4(simd_long3 xyz, long w) { simd_long4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of unsigned long. */
SIMD_CFUNC simd_ulong2 simd_make_ulong2(unsigned long x, unsigned long y) { simd_ulong2 v = { x, y }; return v; }
SIMD_CFUNC simd_ulong3 simd_make_ulong3(unsigned long x, unsigned long y, unsigned long z) { simd_ulong3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_ulong4 simd_make_ulong4(unsigned long x, unsigned long y, unsigned long z, unsigned long w) { simd_ulong4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_ulong3 simd_make_ulong3(simd_ulong2 xy, unsigned long z) { simd_ulong3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_ulong4 simd_make_ulong4(simd_ulong3 xyz, unsigned long w) { simd_ulong4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

/* Make vectors of double. */
SIMD_CFUNC simd_double2 simd_make_double2(double x, double y) { simd_double2 v = { x, y }; return v; }
SIMD_CFUNC simd_double3 simd_make_double3(double x, double y, double z) { simd_double3 v = { x, y, z }; return v; }
SIMD_CFUNC simd_double4 simd_make_double4(double x, double y, double z, double w) { simd_double4 v = { x, y, z, w }; return v; }
SIMD_CFUNC simd_double3 simd_make_double3(simd_double2 xy, double z) { simd_double3 v = { xy.x, xy.y, z }; return v; }
SIMD_CFUNC simd_double4 simd_make_double4(simd_double3 xyz, double w) { simd_double4 v = { xyz.x, xyz.y, xyz.z, w }; return v; }

#endif
