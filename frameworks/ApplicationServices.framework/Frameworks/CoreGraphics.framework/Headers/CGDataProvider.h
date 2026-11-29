/*
 * CGDataProvider.h: sources of data, for images, fonts and PDF documents.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGDATAPROVIDER_H_
#define CGDATAPROVIDER_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef struct CGDataProvider *CGDataProviderRef;

typedef size_t (*CGDataProviderGetBytesCallback)(void *info, void *buffer, size_t count);
typedef void (*CGDataProviderSkipBytesCallback)(void *info, size_t count);
typedef void (*CGDataProviderRewindCallback)(void *info);
typedef void (*CGDataProviderReleaseInfoCallback)(void *info);

/* The callbacks of a sequential data provider. */
struct CGDataProviderCallbacks {
	CGDataProviderGetBytesCallback getBytes;
	CGDataProviderSkipBytesCallback skipBytes;
	CGDataProviderRewindCallback rewind;
	CGDataProviderReleaseInfoCallback releaseProvider;
};
typedef struct CGDataProviderCallbacks CGDataProviderCallbacks;

typedef const void *(*CGDataProviderGetBytePointerCallback)(void *info);
typedef void (*CGDataProviderReleaseBytePointerCallback)(void *info, const void *pointer);
typedef size_t (*CGDataProviderGetBytesAtOffsetCallback)(void *info, void *buffer, size_t offset, size_t count);

/* The callbacks of a direct-access data provider. */
struct CGDataProviderDirectAccessCallbacks {
	CGDataProviderGetBytePointerCallback getBytePointer;
	CGDataProviderReleaseBytePointerCallback releaseBytePointer;
	CGDataProviderGetBytesAtOffsetCallback getBytes;
	CGDataProviderReleaseInfoCallback releaseProvider;
};
typedef struct CGDataProviderDirectAccessCallbacks CGDataProviderDirectAccessCallbacks;

typedef void (*CGDataProviderReleaseDataCallback)(void *info, const void *data, size_t size);

CG_EXTERN CFTypeID CGDataProviderGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGDataProviderRef CGDataProviderCreate(void *info, const CGDataProviderCallbacks *callbacks);
CG_EXTERN CGDataProviderRef CGDataProviderCreateDirectAccess(void *info, size_t size, const CGDataProviderDirectAccessCallbacks *callbacks);
CG_EXTERN CGDataProviderRef CGDataProviderCreateWithData(void *info, const void *data, size_t size, CGDataProviderReleaseDataCallback releaseData);
CG_EXTERN CGDataProviderRef CGDataProviderCreateWithCFData(CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGDataProviderRef CGDataProviderCreateWithURL(CFURLRef url);
CG_EXTERN CGDataProviderRef CGDataProviderCreateWithFilename(const char *filename);
CG_EXTERN CGDataProviderRef CGDataProviderRetain(CGDataProviderRef provider);
CG_EXTERN void CGDataProviderRelease(CGDataProviderRef provider);
CG_EXTERN CFDataRef CGDataProviderCopyData(CGDataProviderRef provider) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
