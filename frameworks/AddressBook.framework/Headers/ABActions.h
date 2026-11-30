/*
 * ABActions.h: the action plug-ins of the Address Book application
 * (Mac OS X 10.3 and later). The principal class of a plug-in bundle
 * implements these methods.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>

@class ABPerson;

@interface NSObject (ABActionDelegate)
/* The property that the action applies to, for example kABPhoneProperty. */
- (NSString *)actionProperty;
/* The title of the menu item of the action. */
- (NSString *)titleForPerson:(ABPerson *)person identifier:(NSString *)identifier;
- (void)performActionForPerson:(ABPerson *)person identifier:(NSString *)identifier;
- (BOOL)shouldEnableActionForPerson:(ABPerson *)person identifier:(NSString *)identifier;
@end
