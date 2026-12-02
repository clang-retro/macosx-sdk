/*
 * accelerate107.c: use the Accelerate interfaces of Mac OS X 10.6 and
 * 10.7 (LAPACK 3.2 functions, and on 10.7 vForce, the vDSP DFT and the
 * vImage planar conversions), so that the program links against the
 * stubs of Accelerate.
 */
#include <Accelerate/Accelerate.h>

/* Call a LAPACK 3.1 function and, on 10.7, the new vForce, vDSP and vImage functions. */
int main(void)
{
	__CLPK_integer major = 0, minor = 0, patch = 0;

	(void)ilaver_(&major, &minor, &patch);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		double x[4] = { 0.0, 0.25, 0.5, 1.0 }, y[4];
		float re[8] = { 0 }, im[8] = { 0 }, ore[8], oim[8];
		int n = 4;
		vDSP_DFT_Setup setup = vDSP_DFT_zop_CreateSetup(NULL, 8, vDSP_DFT_FORWARD);
		vImage_Buffer plane = { NULL, 0, 0, 0 };

		vvsinpi(y, x, &n);
		if (setup != NULL) {
			vDSP_DFT_Execute(setup, re, im, ore, oim);
			vDSP_DFT_DestroySetup(setup);
		}
		(void)vImageConvert_Planar8ToXRGB8888(255, &plane, &plane, &plane, &plane, kvImageNoFlags);
	}
#endif
	return 0;
}
