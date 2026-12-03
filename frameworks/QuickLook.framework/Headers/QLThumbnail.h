/*
 * QLThumbnail.h: thumbnail objects, which make the thumbnail of a file
 * and can be cancelled (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#ifndef __QLTHUMBNAIL__
#define __QLTHUMBNAIL__

#include <QuickLook/QLBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if !defined(__has_include) || __has_include(<dispatch/dispatch.h>)
#include <dispatch/dispatch.h>
#endif

QL_EXTERN_C_BEGIN

/* The opaque reference to a thumbnail. */
typedef struct __QLThumbnail *QLThumbnailRef;

/* Return the Core Foundation type identifier of QLThumbnailRef. */
QL_EXPORT CFTypeID QLThumbnailGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Make a thumbnail object for the file at URL, at most MAXTHUMBNAILSIZE. */
QL_EXPORT QLThumbnailRef QLThumbnailCreate(CFAllocatorRef allocator, CFURLRef url,
    CGSize maxThumbnailSize, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the URL of the file, the maximum size and the options. */
QL_EXPORT CFURLRef QLThumbnailCopyDocumentURL(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QL_EXPORT CGSize QLThumbnailGetMaximumSize(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QL_EXPORT CFDictionaryRef QLThumbnailCopyOptions(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#if defined(DISPATCH_API_VERSION) && defined(__BLOCKS__)
/* Make the thumbnail in the background, then run COMPLETION on QUEUE. */
QL_EXPORT void QLThumbnailDispatchAsync(QLThumbnailRef thumbnail, dispatch_queue_t queue,
    dispatch_block_t completion) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

/* Make the thumbnail now and return its image, or NULL. */
QL_EXPORT CGImageRef QLThumbnailCopyImage(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the rectangle of the content in the image. */
QL_EXPORT CGRect QLThumbnailGetContentRect(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Stop the thumbnail, and tell if it was stopped. */
QL_EXPORT void QLThumbnailCancel(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QL_EXPORT Boolean QLThumbnailIsCancelled(QLThumbnailRef thumbnail) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

QL_EXTERN_C_END
#endif

#endif /* __QLTHUMBNAIL__ */
