/*
 * CarbonUtils.h: the functions that a Carbon program calls to use
 * WebKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#ifndef __WEBKIT_CARBONUTILS_H__
#define __WEBKIT_CARBONUTILS_H__

#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Set up WebKit and Cocoa for a Carbon program. */
extern void WebInitForCarbon(void);

#ifdef __OBJC__
@class NSImage;
/* Make a CGImage from an NSImage. The caller releases the image. */
extern CGImageRef WebConvertNSImageToCGImageRef(NSImage *inImage);
#endif

#ifdef __cplusplus
}
#endif

#endif
