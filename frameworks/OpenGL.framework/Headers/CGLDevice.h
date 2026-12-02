/*
 * CGLDevice.h: the share groups of CGL contexts, which OpenCL uses to
 * share objects with OpenGL.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * CGL documentation.
 */
#ifndef _CGLDEVICE_H
#define _CGLDEVICE_H

#include <OpenGL/CGLTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The opaque reference to the share group of a set of CGL contexts. */
typedef struct CGLShareGroupRec *CGLShareGroupObj;

/* Return the share group of the context CTX. */
extern CGLShareGroupObj CGLGetShareGroup(CGLContextObj ctx) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
