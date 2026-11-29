/*
 * gliContext.h: the context of an OpenGL renderer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * CGL documentation.
 */
#ifndef _GLICONTEXT_H
#define _GLICONTEXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* The context of the renderer of a CGL context: the first argument of
 * each function of its dispatch table. */
typedef struct __GLIContextRec *GLIContext;

#ifdef __cplusplus
}
#endif

#endif
