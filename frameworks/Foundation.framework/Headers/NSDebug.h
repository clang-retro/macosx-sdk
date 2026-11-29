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
FOUNDATION_EXPORT BOOL NSHangOnUncaughtException;
FOUNDATION_EXPORT BOOL NSIsFreedObject(id anObject);

/* The stack of the current thread. */
FOUNDATION_EXPORT void *NSFrameAddress(NSUInteger frame);
FOUNDATION_EXPORT void *NSReturnAddress(NSUInteger frame);
FOUNDATION_EXPORT NSUInteger NSCountFrames(void);

/* The statistics of allocations. */
FOUNDATION_EXPORT BOOL NSKeepAllocationStatistics;

enum {
	NSObjectAutoreleasedEvent = 3,
	NSObjectExtraRefIncrementedEvent = 4,
	NSObjectExtraRefDecrementedEvent = 5,
	NSObjectInternalRefIncrementedEvent = 6,
	NSObjectInternalRefDecrementedEvent = 7
};

FOUNDATION_EXPORT void NSRecordAllocationEvent(int eventType, id object);

/* The autorelease pools of the current thread. */
@interface NSAutoreleasePool (NSAutoreleasePoolDebugging)
+ (void)enableRelease:(BOOL)enable;
+ (void)showPools;
+ (void)resetTotalAutoreleasedObjects;
+ (NSUInteger)totalAutoreleasedObjects;
+ (void)enableFreedObjectCheck:(BOOL)enable;
+ (NSUInteger)autoreleasedObjectCount;
+ (NSUInteger)topAutoreleasePoolCount;
+ (NSUInteger)poolCountHighWaterMark;
+ (void)setPoolCountHighWaterMark:(NSUInteger)count;
+ (NSUInteger)poolCountHighWaterResolution;
+ (void)setPoolCountHighWaterResolution:(NSUInteger)res;
@end

/* The keys of the debugging defaults. */
FOUNDATION_EXPORT NSUInteger NSAutoreleasePoolCountForObject(id object);
FOUNDATION_EXPORT void NSPrintAutoreleasePools(void);
