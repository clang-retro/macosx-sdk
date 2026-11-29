/*
 * NSAnimationContext.h: the context of the implicit animations of the
 * view animator proxies (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* A group of animations with one duration. */
@interface NSAnimationContext : NSObject {
@private
	void *_retro_NSAnimationContext_reserved[7];
}
+ (void)beginGrouping;
+ (void)endGrouping;
+ (NSAnimationContext *)currentContext;
- (void)setDuration:(NSTimeInterval)duration;
- (NSTimeInterval)duration;
@end
#endif
