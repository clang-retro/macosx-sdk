/*
 * NSDebug.h: the debugging aids of Foundation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation. These interfaces
 * are for debugging only. Do not use them in a program that you ship.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSAutoreleasePool.h>

/* Set these variables to YES from the debugger to change the behavior. */
FOUNDATION_EXPORT BOOL NSDebugEnabled;
FOUNDATION_EXPORT BOOL NSZombieEnabled;
FOUNDATION_EXPORT BOOL NSDeallocateZombies;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
FOUNDATION_EXPORT BOOL NSHangOnUncaughtException;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
FOUNDATION_EXPORT BOOL NSHangOnMallocError;
#endif
FOUNDATION_EXPORT BOOL NSIsFreedObject(id anObject);

/* The stack of the current thread. */
FOUNDATION_EXPORT void *NSFrameAddress(NSUInteger frame);
FOUNDATION_EXPORT void *NSReturnAddress(NSUInteger frame);
FOUNDATION_EXPORT NSUInteger NSCountFrames(void);

/* The statistics of allocations. */
FOUNDATION_EXPORT BOOL NSKeepAllocationStatistics;

/* The kinds of allocation events. From 10.5 they are macros. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define NSObjectAutoreleasedEvent 3
#define NSObjectExtraRefIncrementedEvent 4
#define NSObjectExtraRefDecrementedEvent 5
#define NSObjectInternalRefIncrementedEvent 6
#define NSObjectInternalRefDecrementedEvent 7
#else
enum {
	NSObjectAutoreleasedEvent = 3,
	NSObjectExtraRefIncrementedEvent = 4,
	NSObjectExtraRefDecrementedEvent = 5,
	NSObjectInternalRefIncrementedEvent = 6,
	NSObjectInternalRefDecrementedEvent = 7
};
#endif

FOUNDATION_EXPORT void NSRecordAllocationEvent(int eventType, id object);

/* These functions are only in the Foundation of 10.5. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
/* Set a breakpoint on these functions to find the objects that are
 * autoreleased with no pool, and the objects that are freed while they
 * are in a pool. */
FOUNDATION_EXPORT void _NSAutoreleaseNoPool(void *object);
FOUNDATION_EXPORT void _NSAutoreleaseFreedObject(void *freedObject);
FOUNDATION_EXPORT void _NSAutoreleaseHighWaterLog(NSUInteger count);
#endif

/* The autorelease pools of the current thread. */
@interface NSAutoreleasePool (NSAutoreleasePoolDebugging)
+ (void)showPools;
/* Foundation of 10.7 does not have these methods. */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
+ (void)enableRelease:(BOOL)enable;
+ (void)resetTotalAutoreleasedObjects;
+ (NSUInteger)totalAutoreleasedObjects;
+ (void)enableFreedObjectCheck:(BOOL)enable;
+ (NSUInteger)autoreleasedObjectCount;
+ (NSUInteger)topAutoreleasePoolCount;
+ (NSUInteger)poolCountHighWaterMark;
+ (void)setPoolCountHighWaterMark:(NSUInteger)count;
+ (NSUInteger)poolCountHighWaterResolution;
+ (void)setPoolCountHighWaterResolution:(NSUInteger)res;
#endif
@end

/* The keys of the debugging defaults. */
FOUNDATION_EXPORT NSUInteger NSAutoreleasePoolCountForObject(id object);
FOUNDATION_EXPORT void NSPrintAutoreleasePools(void);
