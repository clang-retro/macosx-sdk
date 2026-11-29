/*
 * vimage.c: include the Accelerate headers and call some vImage
 * functions, so that the program links against the stubs of
 * Accelerate. It uses only functions of Mac OS X 10.3, except in the
 * blocks that test MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <Accelerate/Accelerate.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	Pixel_8 in[4] = {1, 2, 3, 4}, out[4] = {0, 0, 0, 0};
	vImage_Buffer src = {in, 2, 2, 2}, dest = {out, 2, 2, 2};
	vImage_Error err;
	vImagePixelCount hist[256];

	err = vImageHorizontalReflect_Planar8(&src, &dest, kvImageNoFlags);
	if (err != kvImageNoError || out[0] != 2)
		return 1;
	err = vImageHistogramCalculation_Planar8(&src, hist, kvImageNoFlags);
	if (err != kvImageNoError || hist[3] != 1)
		return 2;
	err = vImageRotate90_Planar8(&src, &dest, kRotate180DegreesClockwise, 0, kvImageNoFlags);
	if (err != kvImageNoError || out[0] != 4)
		return 3;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		Pixel_8 table[256];
		int i;
		for (i = 0; i < 256; i++)
			table[i] = (Pixel_8)(255 - i);
		err = vImageTableLookUp_Planar8(&src, &dest, table, kvImageNoFlags);
		if (err != kvImageNoError || out[0] != 254)
			return 4;
	}
#endif
	return 0;
}
