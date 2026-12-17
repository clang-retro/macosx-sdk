/*
 * SFContentBlockerManager.h: reloads the rules of a content blocker
 * and gets its state (macOS 10.12 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Safari Services documentation.
 */
#import <SafariServices/SFFoundation.h>

/* The state of a content blocker. */
@interface SFContentBlockerState : NSObject
@property (readonly, getter=isEnabled) BOOL enabled;
@end

/* The object that controls content blockers. */
@interface SFContentBlockerManager : NSObject
+ (void)reloadContentBlockerWithIdentifier:(NSString *)identifier
		completionHandler:(void (^)(NSError *error))completionHandler;
+ (void)getStateOfContentBlockerWithIdentifier:(NSString *)identifier
		completionHandler:(void (^)(SFContentBlockerState *state, NSError *error))completionHandler;
@end
