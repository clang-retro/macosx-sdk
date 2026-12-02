/*
 * xpc/base.h: the base macros of the XPC interface of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published XPC Services documentation.
 */
#ifndef __XPC_BASE_H__
#define __XPC_BASE_H__

#include <sys/cdefs.h>
#include <Availability.h>

__BEGIN_DECLS

/* The version of the XPC interface. */
#define XPC_API_VERSION 20110201

/* The declarations of the XPC interface. */
#define XPC_EXPORT extern __attribute__((visibility("default")))
#define XPC_NOEXPORT __attribute__((visibility("hidden")))
#define XPC_INLINE static __inline__ __attribute__((__always_inline__))
#define XPC_NORETURN __attribute__((__noreturn__))
#define XPC_NOTHROW __attribute__((__nothrow__))
#define XPC_NONNULL1 __attribute__((__nonnull__(1)))
#define XPC_NONNULL2 __attribute__((__nonnull__(2)))
#define XPC_NONNULL3 __attribute__((__nonnull__(3)))
#define XPC_NONNULL4 __attribute__((__nonnull__(4)))
#define XPC_NONNULL5 __attribute__((__nonnull__(5)))
#define XPC_NONNULL6 __attribute__((__nonnull__(6)))
#define XPC_NONNULL7 __attribute__((__nonnull__(7)))
#define XPC_NONNULL_ALL __attribute__((__nonnull__))
#define XPC_SENTINEL __attribute__((__sentinel__))
#define XPC_PURE __attribute__((__pure__))
#define XPC_WARN_RESULT __attribute__((__warn_unused_result__))
#define XPC_MALLOC __attribute__((__malloc__))
#define XPC_UNUSED __attribute__((__unused__))
#define XPC_USED __attribute__((__used__))
#define XPC_PACKED __attribute__((__packed__))
#define XPC_PRINTF(m, n) __attribute__((format(printf, m, n)))
#define XPC_WEAKIMPORT extern __attribute__((weak_import))
#define XPC_DEBUGGER_EXCL XPC_NOEXPORT XPC_USED

/* A function of the XPC interface returns an object that the caller
 * must release (xpc_release). */
#define XPC_RETURNS_RETAINED

/* XPC_DECL(name) declares the type name_t of an XPC object. */
#define XPC_DECL(name) typedef struct _##name##_s * name##_t

/* The address of a global XPC object. */
#define XPC_GLOBAL_OBJECT(object) ((xpc_object_t)&(object))

__END_DECLS

#endif /* __XPC_BASE_H__ */
