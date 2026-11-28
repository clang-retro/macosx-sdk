/*
 * NSAutoreleasePool.h: the pool that keeps autoreleased objects until
 * the pool is released.
 * Part of clang-retro macosx-sdk (GNU AGPL 3.0).
 */
#import <Foundation/NSObject.h>

/* A pool of objects that get a release message when the pool goes away. */
@interface NSAutoreleasePool : NSObject {
@private
	void *_token;
	void *_reserved3;
	void *_reserved2;
	void *_reserved;
}
+ (void)addObject:(id)anObject;
- (void)addObject:(id)anObject;
- (void)drain AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
