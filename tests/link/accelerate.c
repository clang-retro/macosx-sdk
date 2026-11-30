/*
 * accelerate.c: include the vecLib headers and call some of their
 * functions, so that the program links against the stubs of vecLib or
 * Accelerate. It uses only functions of Mac OS X 10.0, except in the
 * blocks that test MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <stddef.h>
#include <vecLib/vecLib.h>

/* The BLAS calls this function when an argument is not correct. */
static void param_error(const char *func, const char *param, const int *pos, const int *value)
{
	(void)func; (void)param; (void)pos; (void)value;
}

/* Return 0 when every call gives the expected result. */
int main(void)
{
	float a[4] = {1, 2, 3, 4}, b[4] = {1, 0, 0, 1}, c[4] = {0, 0, 0, 0};
	SetBLASParamErrorProc(param_error);
	cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, 2, 2, 2, 1, a, 2, b, 2, 0, c, 2);
	if (cblas_sdot(4, a, 1, b, 1) != 5)
		return 1;
	if (cblas_isamax(4, a, 1) != 3)
		return 2;
	{
		/* vDSP with the names of 10.0. The x86_64 libraries of Mac OS X
		 * 10.6 have only the names with the vDSP_ prefix. */
#if __LP64__
#define create_fftsetup vDSP_create_fftsetup
#define fft_zip vDSP_fft_zip
#define destroy_fftsetup vDSP_destroy_fftsetup
#define vadd vDSP_vadd
#endif
		float re[8] = {1, 0, 0, 0, 0, 0, 0, 0}, im[8] = {0}, sum[4];
		COMPLEX_SPLIT sig;
		FFTSetup setup = create_fftsetup(3, FFT_RADIX2);
		sig.realp = re;
		sig.imagp = im;
		if (setup != NULL) {
			fft_zip(setup, &sig, 1, 3, FFT_FORWARD);
			destroy_fftsetup(setup);
		}
		vadd(a, 1, b, 1, sum, 1, 4);
		if (sum[3] != 5)
			return 6;
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	{
		double x[2] = {3, 4};
		if (cblas_dnrm2(2, x, 1) != 5)
			return 3;
		cblas_dscal(2, 2, x, 1);
	}
	{
		/* LAPACK: solve 2x = 6. */
		__CLPK_doublereal m[1] = {2}, r[1] = {6};
		__CLPK_integer n = 1, nrhs = 1, ipiv[1], info;
		dgesv_(&n, &nrhs, m, &n, ipiv, r, &n, &info);
		if (info != 0 || r[0] != 3)
			return 7;
	}
	{
		/* vectorOps on float matrices. */
		float m4[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
		float v4[4] = {1, 2, 3, 4}, w4[4];
		sMultMatVec_4x4(m4, v4, w4);
		if (w4[3] != 4)
			return 8;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		float x[2] = {4, 9}, y[2];
		int n = 2;
		vvsqrtf(y, x, &n);
		vDSP_vsmul(x, 1, &x[0], y, 1, 2);
		vDSP_meanv(x, 1, &y[0], 2);
		if (y[1] != 3)
			return 4;
		/* The ATLAS extensions and the signed sum of squares. */
		catlas_sset(2, 3, x, 1);
		vDSP_svs(x, 1, &y[0], 2);
		if (y[0] != 18)
			return 9;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		/* The DFT setups and the vForce functions of 10.5. */
		float ir[16] = {1}, ii[16] = {0}, or_[16], oi[16], y[2], x[2] = {-1, 2};
		int n = 2;
		vDSP_DFT_Setup dft = vDSP_DFT_CreateSetup(NULL, 16);
		if (dft != NULL) {
			vDSP_DFT_zop(dft, ir, ii, 1, or_, oi, 1, vDSP_DFT_FORWARD);
			vDSP_DFT_DestroySetup(dft);
		}
		vvcopysignf(y, x, x, &n);
		vvfmodf(y, x, x, &n);
	}
#endif
#if defined(__VEC__) || defined(__SSE2__)
	{
		/* vMathLib, vBasicOps and vBigNum. */
		vFloat f = vsqrtf(vfabf(vsinf(*(const vFloat *)a)));
		vUInt32 q = vU64Add(*(const vUInt32 *)a, *(const vUInt32 *)b);
		vU256 x, y, z;
		x.v[0] = y.v[0] = x.v[1] = y.v[1] = q;
		vU256Add(&x, &y, &z);
		(void)f;
	}
#endif
	return c[3] == 4 ? 0 : 5;
}
