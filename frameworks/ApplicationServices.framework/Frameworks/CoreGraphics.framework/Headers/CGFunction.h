/*
 * CGFunction.h: functions that give the colors of a shading.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGFUNCTION_H_
#define CGFUNCTION_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef struct CGFunction *CGFunctionRef;

typedef void (*CGFunctionEvaluateCallback)(void *info, const float *in, float *out);
typedef void (*CGFunctionReleaseInfoCallback)(void *info);

/* The callbacks of a function. VERSION is 0. */
struct CGFunctionCallbacks {
	unsigned int version;
	CGFunctionEvaluateCallback evaluate;
	CGFunctionReleaseInfoCallback releaseInfo;
};
typedef struct CGFunctionCallbacks CGFunctionCallbacks;

CG_EXTERN CFTypeID CGFunctionGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGFunctionRef CGFunctionCreate(void *info, size_t domainDimension, const float *domain, size_t rangeDimension, const float *range, const CGFunctionCallbacks *callbacks);
CG_EXTERN CGFunctionRef CGFunctionRetain(CGFunctionRef function);
CG_EXTERN void CGFunctionRelease(CGFunctionRef function);

CG_EXTERN_C_END

#endif
