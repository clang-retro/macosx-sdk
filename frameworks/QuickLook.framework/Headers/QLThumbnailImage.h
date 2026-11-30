/*
 * QLThumbnailImage.h: make the thumbnail image of a file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#ifndef __QLTHUMBNAILIMAGE__
#define __QLTHUMBNAILIMAGE__

#include <QuickLook/QLBase.h>

QL_EXTERN_C_BEGIN

/* Make a thumbnail of the file at url, at most maxThumbnailSize. The
   result is NULL when no generator can make one. */
QL_EXPORT CGImageRef QLThumbnailImageCreate(CFAllocatorRef allocator, CFURLRef url,
    CGSize maxThumbnailSize, CFDictionaryRef options);

/* The options. */
/* A CFBoolean: when true, the thumbnail looks like an icon. */
QL_EXPORT const CFStringRef kQLThumbnailOptionIconModeKey;
/* A CFNumber: the scale factor of the thumbnail (1.0 by default). */
QL_EXPORT const CFStringRef kQLThumbnailOptionScaleFactorKey;

QL_EXTERN_C_END

#endif /* __QLTHUMBNAILIMAGE__ */
