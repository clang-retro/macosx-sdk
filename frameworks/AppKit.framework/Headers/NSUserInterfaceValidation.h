/*
 * NSUserInterfaceValidation.h: the protocols that enable and disable menu
 * items, toolbar items and other user interface items.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>

/* An item that a validator can enable or disable. */
@protocol NSValidatedUserInterfaceItem
- (SEL)action;
- (int)tag;
@end

/* An object that tells if a user interface item is enabled. */
@protocol NSUserInterfaceValidations
- (BOOL)validateUserInterfaceItem:(id <NSValidatedUserInterfaceItem>)anItem;
@end
