/*
 * MTLPixelFormat.h: the formats of the pixels of a texture
 * (macOS 10.11 and later). This file has the uncompressed formats.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLPixelFormat_h
#define MTLPixelFormat_h

#import <Metal/MTLTypes.h>

enum {
	MTLPixelFormatInvalid = 0,
	MTLPixelFormatA8Unorm = 1,
	MTLPixelFormatR8Unorm = 10,
	MTLPixelFormatR8Snorm = 12,
	MTLPixelFormatR8Uint = 13,
	MTLPixelFormatR8Sint = 14,
	MTLPixelFormatR16Unorm = 20,
	MTLPixelFormatR16Snorm = 22,
	MTLPixelFormatR16Uint = 23,
	MTLPixelFormatR16Sint = 24,
	MTLPixelFormatR16Float = 25,
	MTLPixelFormatRG8Unorm = 30,
	MTLPixelFormatRG8Snorm = 32,
	MTLPixelFormatRG8Uint = 33,
	MTLPixelFormatRG8Sint = 34,
	MTLPixelFormatR32Uint = 53,
	MTLPixelFormatR32Sint = 54,
	MTLPixelFormatR32Float = 55,
	MTLPixelFormatRG16Unorm = 60,
	MTLPixelFormatRG16Snorm = 62,
	MTLPixelFormatRG16Uint = 63,
	MTLPixelFormatRG16Sint = 64,
	MTLPixelFormatRG16Float = 65,
	MTLPixelFormatRGBA8Unorm = 70,
	MTLPixelFormatRGBA8Unorm_sRGB = 71,
	MTLPixelFormatRGBA8Snorm = 72,
	MTLPixelFormatRGBA8Uint = 73,
	MTLPixelFormatRGBA8Sint = 74,
	MTLPixelFormatBGRA8Unorm = 80,
	MTLPixelFormatBGRA8Unorm_sRGB = 81,
	MTLPixelFormatRGB10A2Unorm = 90,
	MTLPixelFormatRGB10A2Uint = 91,
	MTLPixelFormatRG11B10Float = 92,
	MTLPixelFormatRGB9E5Float = 93,
	MTLPixelFormatBGR10A2Unorm = 94,
	MTLPixelFormatRG32Uint = 103,
	MTLPixelFormatRG32Sint = 104,
	MTLPixelFormatRG32Float = 105,
	MTLPixelFormatRGBA16Unorm = 110,
	MTLPixelFormatRGBA16Snorm = 112,
	MTLPixelFormatRGBA16Uint = 113,
	MTLPixelFormatRGBA16Sint = 114,
	MTLPixelFormatRGBA16Float = 115,
	MTLPixelFormatRGBA32Uint = 123,
	MTLPixelFormatRGBA32Sint = 124,
	MTLPixelFormatRGBA32Float = 125,
	MTLPixelFormatDepth16Unorm = 250,
	MTLPixelFormatDepth32Float = 252,
	MTLPixelFormatStencil8 = 253,
	MTLPixelFormatDepth24Unorm_Stencil8 = 255,
	MTLPixelFormatDepth32Float_Stencil8 = 260,
	MTLPixelFormatX32_Stencil8 = 261,
	MTLPixelFormatX24_Stencil8 = 262
};
typedef NSUInteger MTLPixelFormat;

#endif
