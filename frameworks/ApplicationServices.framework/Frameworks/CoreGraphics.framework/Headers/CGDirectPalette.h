/*
 * CGDirectPalette.h: the palettes of indexed displays.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGDIRECTPALETTE_H_
#define CGDIRECTPALETTE_H_

#include <CoreGraphics/CGDirectDisplay.h>

CG_EXTERN_C_BEGIN

/* A color of a palette, with float components from 0 to 1. */
struct CGDeviceColor {
	float red;
	float green;
	float blue;
};
typedef struct CGDeviceColor CGDeviceColor;

/* A color of a palette, with byte components. */
struct CGDeviceByteColor {
	CGByteValue red;
	CGByteValue green;
	CGByteValue blue;
};
typedef struct CGDeviceByteColor CGDeviceByteColor;

CG_EXTERN CGDirectPaletteRef CGPaletteCreateDefaultColorPalette(void);
CG_EXTERN CGDirectPaletteRef CGPaletteCreateWithDisplay(CGDirectDisplayID display);
CG_EXTERN CGDirectPaletteRef CGPaletteCreateWithCapacity(CGTableCount capacity);
CG_EXTERN CGDirectPaletteRef CGPaletteCreateWithSamples(CGDeviceColor *sampleTable, CGTableCount sampleCount);
CG_EXTERN CGDirectPaletteRef CGPaletteCreateWithByteSamples(CGDeviceByteColor *sampleTable, CGTableCount sampleCount);
CG_EXTERN void CGPaletteRelease(CGDirectPaletteRef palette);
CG_EXTERN CGDeviceColor CGPaletteGetColorAtIndex(CGDirectPaletteRef palette, CGTableCount index);
CG_EXTERN CGTableCount CGPaletteGetIndexForColor(CGDirectPaletteRef palette, CGDeviceColor color);
CG_EXTERN CGTableCount CGPaletteGetNumberOfSamples(CGDirectPaletteRef palette);
CG_EXTERN void CGPaletteSetColorAtIndex(CGDirectPaletteRef palette, CGDeviceColor color, CGTableCount index);
CG_EXTERN CGDirectPaletteRef CGPaletteCreateCopy(CGDirectPaletteRef palette);
CG_EXTERN Boolean CGPaletteIsEqualToPalette(CGDirectPaletteRef palette1, CGDirectPaletteRef palette2);
CG_EXTERN CGDirectPaletteRef CGPaletteCreateFromPaletteBlendedWithColor(CGDirectPaletteRef palette, float fraction, CGDeviceColor color);

CG_EXTERN_C_END

#endif
