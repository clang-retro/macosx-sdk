/*
 * object.h: the object model of the Network framework (macOS 10.14
 * and later). The nw_ types are OS objects: Objective-C objects with
 * ARC, else reference-counted with nw_retain and nw_release.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_OBJECT_H__
#define __NW_OBJECT_H__

#include <os/object.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
#define __NW_BEGIN extern "C" {
#define __NW_END }
#else
#define __NW_BEGIN
#define __NW_END
#endif

#define NW_RETURNS_RETAINED OS_OBJECT_RETURNS_RETAINED
/* In Objective-C, an nw_ type is a protocol-qualified NSObject. In C and
 * C++, it is a pointer to an incomplete struct. The os/object.h of this
 * sysroot gives OS_OBJECT_DECL only for Objective-C. */
#if OS_OBJECT_USE_OBJC
#define NW_OBJECT_DECL(type) OS_OBJECT_DECL(type)
#else
#define NW_OBJECT_DECL(type) typedef struct type##_s *type##_t
#endif

__NW_BEGIN
/* Adds one reference to OBJ and returns OBJ. */
void *nw_retain(void *obj);
/* Removes one reference from OBJ. */
void nw_release(void *obj);
__NW_END

#endif
