/*
 * CGLContext.h: the start of the structure of a CGL context.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * CGL documentation.
 */
#ifndef _CGLCONTEXT_H
#define _CGLCONTEXT_H

#include <OpenGL/CGLTypes.h>
#include <OpenGL/gliContext.h>
#include <OpenGL/gliDispatch.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A CGL context: the context of its renderer, then the dispatch table
 * of the renderer's functions. A program can call a function of the
 * renderer directly, as ctx->disp.flush(ctx->rend). The fields after the
 * dispatch table are private and not declared here. */
typedef struct _CGLContextObject {
	GLIContext rend;
	GLIFunctionDispatch disp;
} CGLContextObject;

#ifdef __cplusplus
}
#endif

#endif
