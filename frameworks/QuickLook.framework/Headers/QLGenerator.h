/*
 * QLGenerator.h: the interface of Quick Look generator plug-ins, which
 * make the thumbnails and previews of the files of a type.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#ifndef __QLGENERATOR__
#define __QLGENERATOR__

#include <QuickLook/QLBase.h>
#include <CoreFoundation/CFPlugInCOM.h>

QL_EXTERN_C_BEGIN

/* The CFPlugIn type of generators, and the interface of their callbacks. */
#define kQLGeneratorTypeID CFUUIDGetConstantUUIDWithBytes(kCFAllocatorDefault, \
    0x5E, 0x2D, 0x96, 0x80, 0x50, 0x22, 0x40, 0xFA, 0xB8, 0x06, 0x43, 0x34, 0x96, 0x22, 0xE5, 0xB9)
#define kQLGeneratorCallbacksInterfaceID CFUUIDGetConstantUUIDWithBytes(kCFAllocatorDefault, \
    0x86, 0x5A, 0xF5, 0xE0, 0x6D, 0x30, 0x43, 0x45, 0x95, 0x1B, 0xD3, 0x71, 0x05, 0x75, 0x4F, 0x2D)

/* A request for a thumbnail. */
typedef struct __QLThumbnailRequest *QLThumbnailRequestRef;
/* A request for a preview. */
typedef struct __QLPreviewRequest *QLPreviewRequestRef;

/* The functions of a generator. */
typedef struct {
	IUNKNOWN_C_GUTS;
	OSStatus (*GenerateThumbnailForURL)(void *thisInterface, QLThumbnailRequestRef thumbnail,
	    CFURLRef url, CFStringRef contentTypeUTI, CFDictionaryRef options, CGSize maxSize);
	void (*CancelThumbnailGeneration)(void *thisInterface, QLThumbnailRequestRef thumbnail);
	OSStatus (*GeneratePreviewForURL)(void *thisInterface, QLPreviewRequestRef preview,
	    CFURLRef url, CFStringRef contentTypeUTI, CFDictionaryRef options);
	void (*CancelPreviewGeneration)(void *thisInterface, QLPreviewRequestRef preview);
} QLGeneratorInterfaceStruct;

/* Thumbnail requests. */
QL_EXPORT CFTypeID QLThumbnailRequestGetTypeID(void);
QL_EXPORT CFURLRef QLThumbnailRequestCopyURL(QLThumbnailRequestRef thumbnail);
QL_EXPORT CFDictionaryRef QLThumbnailRequestCopyOptions(QLThumbnailRequestRef thumbnail);
QL_EXPORT CFStringRef QLThumbnailRequestCopyContentUTI(QLThumbnailRequestRef thumbnail);
QL_EXPORT CGSize QLThumbnailRequestGetMaximumSize(QLThumbnailRequestRef thumbnail);
QL_EXPORT CFBundleRef QLThumbnailRequestGetGeneratorBundle(QLThumbnailRequestRef thumbnail);
QL_EXPORT Boolean QLThumbnailRequestIsCancelled(QLThumbnailRequestRef thumbnail);
/* Give the thumbnail as an image, as image data, or as a file. */
QL_EXPORT void QLThumbnailRequestSetImage(QLThumbnailRequestRef thumbnail, CGImageRef image,
    CFDictionaryRef properties);
QL_EXPORT void QLThumbnailRequestSetImageWithData(QLThumbnailRequestRef thumbnail, CFDataRef data,
    CFDictionaryRef properties);
QL_EXPORT void QLThumbnailRequestSetImageAtURL(QLThumbnailRequestRef thumbnail, CFURLRef url,
    CFDictionaryRef properties);
/* Draw the thumbnail into a context, then give it with FlushContext. */
QL_EXPORT CGContextRef QLThumbnailRequestCreateContext(QLThumbnailRequestRef thumbnail, CGSize size,
    Boolean isBitmap, CFDictionaryRef properties);
QL_EXPORT void QLThumbnailRequestFlushContext(QLThumbnailRequestRef thumbnail, CGContextRef context);

/* Preview requests. */
QL_EXPORT CFTypeID QLPreviewRequestGetTypeID(void);
QL_EXPORT CFURLRef QLPreviewRequestCopyURL(QLPreviewRequestRef preview);
QL_EXPORT CFDictionaryRef QLPreviewRequestCopyOptions(QLPreviewRequestRef preview);
QL_EXPORT CFStringRef QLPreviewRequestCopyContentUTI(QLPreviewRequestRef preview);
QL_EXPORT CFBundleRef QLPreviewRequestGetGeneratorBundle(QLPreviewRequestRef preview);
QL_EXPORT Boolean QLPreviewRequestIsCancelled(QLPreviewRequestRef preview);
/* Give the preview as data or as a file, of the type contentTypeUTI. */
QL_EXPORT void QLPreviewRequestSetDataRepresentation(QLPreviewRequestRef preview, CFDataRef data,
    CFStringRef contentTypeUTI, CFDictionaryRef properties);
QL_EXPORT void QLPreviewRequestSetURLRepresentation(QLPreviewRequestRef preview, CFURLRef url,
    CFStringRef contentTypeUTI, CFDictionaryRef properties);
/* Draw the preview into a bitmap or a PDF context, then give it with
   FlushContext. */
QL_EXPORT CGContextRef QLPreviewRequestCreateContext(QLPreviewRequestRef preview, CGSize size,
    Boolean isBitmap, CFDictionaryRef properties);
QL_EXPORT CGContextRef QLPreviewRequestCreatePDFContext(QLPreviewRequestRef preview,
    const CGRect *mediaBox, CFDictionaryRef auxiliaryInfo, CFDictionaryRef properties);
QL_EXPORT void QLPreviewRequestFlushContext(QLPreviewRequestRef preview, CGContextRef context);

/* The properties of a preview. */
QL_EXPORT const CFStringRef kQLPreviewPropertyDisplayNameKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyWidthKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyHeightKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyStringEncodingKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyMIMETypeKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyTextEncodingNameKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyAttachmentsKey;
QL_EXPORT const CFStringRef kQLPreviewPropertyAttachmentDataKey;
/* The URL scheme with which HTML content refers to the attachments. */
QL_EXPORT const CFStringRef kQLPreviewContentIDScheme;

QL_EXTERN_C_END

#endif /* __QLGENERATOR__ */
