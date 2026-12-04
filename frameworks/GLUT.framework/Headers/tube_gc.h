/*
 * tube_gc.h: the graphics context of GLE, the tubing and extrusion library
 * that GLUT.framework includes.
 *
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLE documentation and from the names that
 * GLUT.framework exports. The members of struct gleGC are private, so
 * this header does not give them.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __GLE_GC_H__
#define __GLE_GC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* The state of GLE: the join style, the number of facets and the drawing callbacks. */
typedef struct gleGC gleGC;

/* Makes a new GLE graphics context with the default values. */
extern gleGC *gleCreateGC(void);

#ifdef __cplusplus
}
#endif

#endif /* __GLE_GC_H__ */
