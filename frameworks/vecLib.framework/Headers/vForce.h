/*
 * vForce.h: functions of vecLib that compute a math function for each
 * element of an array (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vecLib documentation.
 *
 * Each function reads *n elements from the input arrays and writes *n
 * elements to the output arrays. The arrays must not overlap.
 */
#ifndef __VFORCE_H
#define __VFORCE_H

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
/* A complex number: the real part, then the imaginary part. */
typedef struct { float real, imag; } __float_complex_t;
typedef struct { double real, imag; } __double_complex_t;
#else
typedef _Complex float __float_complex_t;
typedef _Complex double __double_complex_t;
#endif

#define VF_AVAIL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER


/* The float functions. y[i] = f(x[i]), except as noted. */
void vvceilf(float *y, const float *x, const int *n) VF_AVAIL;
void vvfloorf(float *y, const float *x, const int *n) VF_AVAIL;
void vvintf(float *y, const float *x, const int *n) VF_AVAIL;
void vvnintf(float *y, const float *x, const int *n) VF_AVAIL;
void vvrecf(float *y, const float *x, const int *n) VF_AVAIL;
void vvrsqrtf(float *y, const float *x, const int *n) VF_AVAIL;
void vvsqrtf(float *y, const float *x, const int *n) VF_AVAIL;
void vvexpf(float *y, const float *x, const int *n) VF_AVAIL;
void vvlogf(float *y, const float *x, const int *n) VF_AVAIL;
void vvlog10f(float *y, const float *x, const int *n) VF_AVAIL;
void vvsinf(float *y, const float *x, const int *n) VF_AVAIL;
void vvcosf(float *y, const float *x, const int *n) VF_AVAIL;
void vvtanf(float *y, const float *x, const int *n) VF_AVAIL;
void vvasinf(float *y, const float *x, const int *n) VF_AVAIL;
void vvacosf(float *y, const float *x, const int *n) VF_AVAIL;
void vvatanf(float *y, const float *x, const int *n) VF_AVAIL;
void vvsinhf(float *y, const float *x, const int *n) VF_AVAIL;
void vvcoshf(float *y, const float *x, const int *n) VF_AVAIL;
void vvtanhf(float *y, const float *x, const int *n) VF_AVAIL;
void vvasinhf(float *y, const float *x, const int *n) VF_AVAIL;
void vvacoshf(float *y, const float *x, const int *n) VF_AVAIL;
void vvatanhf(float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = y[i] / x[i]. */
void vvdivf(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = x[i] raised to the power y[i]. */
void vvpowf(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = atan2(y[i], x[i]). */
void vvatan2f(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = sin(x[i]) and y[i] = cos(x[i]). */
void vvsincosf(float *z, float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = cos(y[i]) + i sin(y[i]). */
void vvcosisinf(__float_complex_t *z, const float *y, const int *n) VF_AVAIL;

/* The double functions. y[i] = f(x[i]), except as noted. */
void vvceil(double *y, const double *x, const int *n) VF_AVAIL;
void vvfloor(double *y, const double *x, const int *n) VF_AVAIL;
void vvint(double *y, const double *x, const int *n) VF_AVAIL;
void vvnint(double *y, const double *x, const int *n) VF_AVAIL;
void vvrec(double *y, const double *x, const int *n) VF_AVAIL;
void vvrsqrt(double *y, const double *x, const int *n) VF_AVAIL;
void vvsqrt(double *y, const double *x, const int *n) VF_AVAIL;
void vvexp(double *y, const double *x, const int *n) VF_AVAIL;
void vvlog(double *y, const double *x, const int *n) VF_AVAIL;
void vvlog10(double *y, const double *x, const int *n) VF_AVAIL;
void vvsin(double *y, const double *x, const int *n) VF_AVAIL;
void vvcos(double *y, const double *x, const int *n) VF_AVAIL;
void vvtan(double *y, const double *x, const int *n) VF_AVAIL;
void vvasin(double *y, const double *x, const int *n) VF_AVAIL;
void vvacos(double *y, const double *x, const int *n) VF_AVAIL;
void vvatan(double *y, const double *x, const int *n) VF_AVAIL;
void vvsinh(double *y, const double *x, const int *n) VF_AVAIL;
void vvcosh(double *y, const double *x, const int *n) VF_AVAIL;
void vvtanh(double *y, const double *x, const int *n) VF_AVAIL;
void vvasinh(double *y, const double *x, const int *n) VF_AVAIL;
void vvacosh(double *y, const double *x, const int *n) VF_AVAIL;
void vvatanh(double *y, const double *x, const int *n) VF_AVAIL;
/* z[i] = y[i] / x[i]. */
void vvdiv(double *z, const double *y, const double *x, const int *n) VF_AVAIL;
/* z[i] = x[i] raised to the power y[i]. */
void vvpow(double *z, const double *y, const double *x, const int *n) VF_AVAIL;
/* z[i] = atan2(y[i], x[i]). */
void vvatan2(double *z, const double *y, const double *x, const int *n) VF_AVAIL;
/* z[i] = sin(x[i]) and y[i] = cos(x[i]). */
void vvsincos(double *z, double *y, const double *x, const int *n) VF_AVAIL;
/* z[i] = cos(y[i]) + i sin(y[i]). */
void vvcosisin(__double_complex_t *z, const double *y, const int *n) VF_AVAIL;

#undef VF_AVAIL

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define VF_AVAIL AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER
/* The float functions of 10.5. y[i] = f(x[i]), except as noted. */
void vvexpm1f(float *y, const float *x, const int *n) VF_AVAIL;
void vvlog1pf(float *y, const float *x, const int *n) VF_AVAIL;
void vvlogbf(float *y, const float *x, const int *n) VF_AVAIL;
/* y[i] = fabsf(x[i]). The name is vvfabf in 10.5. */
void vvfabf(float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = copysignf(y[i], x[i]). */
void vvcopysignf(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = fmodf(y[i], x[i]). */
void vvfmodf(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = remainderf(y[i], x[i]). */
void vvremainderf(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
/* z[i] = nextafterf(y[i], x[i]). */
void vvnextafterf(float *z, const float *y, const float *x, const int *n) VF_AVAIL;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* y[i] = 2 to the power x[i] (10.7 and later). */
void vvexp2(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = exp(x[i]) - 1 (10.7 and later). */
void vvexpm1(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = log(1 + x[i]) (10.7 and later). */
void vvlog1p(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = the base-2 logarithm of x[i] (10.7 and later). */
void vvlog2(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = the exponent of x[i] (10.7 and later). */
void vvlogb(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = the absolute value of x[i] (10.7 and later). */
void vvfabs(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = sin(pi * x[i]) (10.7 and later). */
void vvsinpi(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = cos(pi * x[i]) (10.7 and later). */
void vvcospi(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = tan(pi * x[i]) (10.7 and later). */
void vvtanpi(double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = 2 to the power x[i] (10.7 and later). */
void vvexp2f(float *y, const float *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = the base-2 logarithm of x[i] (10.7 and later). */
void vvlog2f(float *y, const float *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = the absolute value of x[i] (10.7 and later). */
void vvfabsf(float *y, const float *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = sin(pi * x[i]) (10.7 and later). */
void vvsinpif(float *y, const float *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = cos(pi * x[i]) (10.7 and later). */
void vvcospif(float *y, const float *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* y[i] = tan(pi * x[i]) (10.7 and later). */
void vvtanpif(float *y, const float *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* z[i] = copysign(y[i], x[i]) (10.7 and later). */
void vvcopysign(double *z, const double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* z[i] = fmod(y[i], x[i]) (10.7 and later). */
void vvfmod(double *z, const double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* z[i] = remainder(y[i], x[i]) (10.7 and later). */
void vvremainder(double *z, const double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* z[i] = nextafter(y[i], x[i]) (10.7 and later). */
void vvnextafter(double *z, const double *y, const double *x, const int *n) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
#undef VF_AVAIL
#endif

#ifdef __cplusplus
}
#endif

#endif
#endif
