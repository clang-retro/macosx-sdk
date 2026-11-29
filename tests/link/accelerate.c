/*
 * accelerate.c: include the vecLib headers and call some of their
 * functions, so that the program links against the stubs of vecLib or
 * Accelerate. It uses only functions of Mac OS X 10.0, except in the
 * blocks that test MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <vecLib/vecLib.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	float a[4] = {1, 2, 3, 4}, b[4] = {1, 0, 0, 1}, c[4] = {0, 0, 0, 0};
	cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, 2, 2, 2, 1, a, 2, b, 2, 0, c, 2);
	if (cblas_sdot(4, a, 1, b, 1) != 5)
		return 1;
	if (cblas_isamax(4, a, 1) != 3)
		return 2;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	{
		double x[2] = {3, 4};
		if (cblas_dnrm2(2, x, 1) != 5)
			return 3;
		cblas_dscal(2, 2, x, 1);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		float x[2] = {4, 9}, y[2];
		int n = 2;
		vvsqrtf(y, x, &n);
		if (y[1] != 3)
			return 4;
	}
#endif
	return c[3] == 4 ? 0 : 5;
}
