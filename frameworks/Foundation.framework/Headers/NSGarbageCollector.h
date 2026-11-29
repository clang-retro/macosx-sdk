/*
 * NSGarbageCollector.h: the interface of the garbage collector (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The garbage collector. +defaultCollector gives nil if the program does
   not use garbage collection. */
@interface NSGarbageCollector : NSObject
+ (id)defaultCollector;
- (BOOL)isCollecting;
- (void)disable;
- (void)enable;
- (BOOL)isEnabled;
- (void)collectIfNeeded;
- (void)collectExhaustively;
- (void)disableCollectorForPointer:(void *)ptr;
- (void)enableCollectorForPointer:(void *)ptr;
- (NSZone *)zone;
@end

#endif
