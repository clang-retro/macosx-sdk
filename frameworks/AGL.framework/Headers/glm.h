/*
 * glm.h: the OpenGL memory manager of AGL. It gives the memory
 * functions that OpenGL drivers and programs use for buffers, vectors
 * and display command buffers, and lets a program replace its page
 * allocation and fill functions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AGL documentation and the exported
 * interface of AGL.
 */
#ifndef _GLM_H
#define _GLM_H

#include <OpenGL/gl.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The version of the memory manager. */
#define GLM_VERSION_2_0 1

/* The modes of glmSetMode. */
#define GLM_OVERRIDE_MODE 0x0001
#define GLM_SYSTEM_HEAP_MODE 0x0002
#define GLM_APPLICATION_HEAP_MODE 0x0003
#define GLM_MULTIPROCESSOR_MODE 0x0004

/* The function types of glmSetFunc. */
#define GLM_PAGE_ALLOCATION_FUNC_PTR 0x0001
#define GLM_PAGE_FREE_FUNC_PTR 0x0002
#define GLM_ZERO_FUNC_PTR 0x0003
#define GLM_COPY_FUNC_PTR 0x0004
#define GLM_SET_UBYTE_FUNC_PTR 0x0005
#define GLM_SET_USHORT_FUNC_PTR 0x0006
#define GLM_SET_UINT_FUNC_PTR 0x0007
#define GLM_SET_DOUBLE_FUNC_PTR 0x0008

/* The parameters of glmSetInteger and glmGetInteger. */
#define GLM_PAGE_SIZE 0x0001
#define GLM_NUMBER_PAGES 0x0002
#define GLM_CURRENT_MEMORY 0x0003
#define GLM_MAXIMUM_MEMORY 0x0004

/* The error codes of glmGetError. */
#define GLM_NO_ERROR 0
#define GLM_INVALID_ENUM 0x0001
#define GLM_INVALID_VALUE 0x0002
#define GLM_INVALID_OPERATION 0x0003
#define GLM_OUT_OF_MEMORY 0x0004

/* Allocates size bytes of pages. */
typedef GLvoid *(*GLMPageAllocFunc)(GLsizei size);
/* Frees pages that GLMPageAllocFunc allocated. */
typedef void (*GLMPageFreeFunc)(GLvoid *ptr);
/* Sets a rectangle of bytes to zero. */
typedef void (*GLMZeroFunc)(GLubyte *buffer, GLsizei width, GLsizei height, GLsizei rowbytes);
/* Copies a rectangle of bytes. */
typedef void (*GLMCopyFunc)(const GLubyte *src, GLubyte *dst, GLsizei width, GLsizei height, GLsizei src_rowbytes, GLsizei dst_rowbytes);
/* Fills a rectangle of bytes with value. */
typedef void (*GLMSetUByteFunc)(GLubyte *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLubyte value);
/* Fills a rectangle of 16-bit values with value. */
typedef void (*GLMSetUShortFunc)(GLushort *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLushort value);
/* Fills a rectangle of 32-bit values with value. */
typedef void (*GLMSetUIntFunc)(GLuint *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLuint value);
/* Fills a rectangle of doubles with value. */
typedef void (*GLMSetDoubleFunc)(GLdouble *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLdouble value);

/* One function of glmSetFunc. */
typedef union {
	GLMPageAllocFunc page_alloc_func;
	GLMPageFreeFunc page_free_func;
	GLMZeroFunc zero_func;
	GLMCopyFunc copy_func;
	GLMSetUByteFunc set_ubyte_func;
	GLMSetUShortFunc set_ushort_func;
	GLMSetUIntFunc set_uint_func;
	GLMSetDoubleFunc set_double_func;
} GLMfunctions;

/* Sets the memory mode (GLM_..._MODE). */
extern void glmSetMode(GLenum mode);
/* Replaces the function of type (GLM_..._FUNC_PTR). */
extern void glmSetFunc(GLenum type, GLMfunctions func);
/* Sets a parameter (GLM_PAGE_SIZE and the others). */
extern void glmSetInteger(GLenum param, GLint value);
/* Returns a parameter (GLM_PAGE_SIZE and the others). */
extern GLint glmGetInteger(GLenum param);
/* Frees all pages. */
extern void glmPageFreeAll(void);
/* Allocates size bytes. */
extern GLvoid *glmMalloc(GLsizei size);
/* Allocates nmemb items of size bytes, set to zero. */
extern GLvoid *glmCalloc(GLsizei nmemb, GLsizei size);
/* Changes the size of a block. */
extern GLvoid *glmRealloc(GLvoid *ptr, GLsizei size);
/* Frees a block. */
extern void glmFree(GLvoid *ptr);
/* Allocates a block that is aligned for vector (AltiVec or SSE) data. */
extern GLvoid *glmVecAlloc(GLsizei size);
/* Frees a block that glmVecAlloc allocated. */
extern void glmVecFree(GLvoid *ptr);
/* Allocates a display command buffer. */
extern GLvoid *glmDCBAlloc(GLsizei size);
/* Frees a display command buffer. */
extern void glmDCBFree(GLvoid *ptr);
/* Sets a rectangle of bytes to zero. */
extern void glmZero(GLubyte *buffer, GLsizei width, GLsizei height, GLsizei rowbytes);
/* Copies a rectangle of bytes. */
extern void glmCopy(const GLubyte *src, GLubyte *dst, GLsizei width, GLsizei height, GLsizei src_rowbytes, GLsizei dst_rowbytes);
/* Fills a rectangle of bytes. */
extern void glmSetUByte(GLubyte *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLubyte value);
/* Fills a rectangle of 16-bit values. */
extern void glmSetUShort(GLushort *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLushort value);
/* Fills a rectangle of 32-bit values. */
extern void glmSetUInt(GLuint *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLuint value);
/* Fills a rectangle of doubles. */
extern void glmSetDouble(GLdouble *buffer, GLsizei width, GLsizei height, GLsizei row_elems, GLdouble value);
/* Returns the last error (GLM_NO_ERROR when there is none) and clears it. */
extern GLenum glmGetError(void);

#ifdef __cplusplus
}
#endif

#endif /* _GLM_H */
