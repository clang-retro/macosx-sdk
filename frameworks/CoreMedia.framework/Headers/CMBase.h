/*
 * CMBase.h: the base types and macros of Core Media.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation. Core Media is
 * new in Mac OS X 10.7.
 */
#ifndef CMBASE_H
#define CMBASE_H

#include <TargetConditionals.h>
#include <Availability.h>
#include <AvailabilityMacros.h>
#include <stdint.h>
#include <stddef.h>
#include <CoreFoundation/CoreFoundation.h>

/* The attribute of the declarations of Mac OS X 10.7. */
#define CM_AVAILABLE_10_7 __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_4_0)
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The attribute of the declarations of Mac OS X 10.8. */
#define CM_AVAILABLE_10_8 __OSX_AVAILABLE_STARTING(__MAC_10_8, __IPHONE_6_0)
#endif

#if defined(__cplusplus)
#define CM_EXPORT extern "C"
#else
#define CM_EXPORT extern
#endif

#define CM_INLINE static inline

/* The export macros of the frameworks that use Core Media. */
#define VT_EXPORT extern
#define MT_EXPORT extern


/* A count of items, and the index of an item. */
typedef signed long CMItemCount;
typedef signed long CMItemIndex;

/* The track ID that stays the same when a movie is edited. */
typedef int32_t CMPersistentTrackID;
enum {
	kCMPersistentTrackID_Invalid = 0
};

#endif /* CMBASE_H */
