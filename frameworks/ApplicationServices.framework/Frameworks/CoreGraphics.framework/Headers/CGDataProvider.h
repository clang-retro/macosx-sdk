/*
 * CGDataProvider.h: sources of data for images of Quartz 2D.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGDATAPROVIDER_H_
#define CGDATAPROVIDER_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef struct CGDataProvider *CGDataProviderRef;

/* Called when the provider no longer uses DATA. */
typedef void (*CGDataProviderReleaseDataCallback)(void *info, const void *data, size_t size);

CG_EXTERN CGDataProviderRef CGDataProviderCreateWithData(void *info, const void *data, size_t size,
							 CGDataProviderReleaseDataCallback releaseData);
CG_EXTERN CGDataProviderRef CGDataProviderRetain(CGDataProviderRef provider);
CG_EXTERN void CGDataProviderRelease(CGDataProviderRef provider);

CG_EXTERN_C_END

#endif
