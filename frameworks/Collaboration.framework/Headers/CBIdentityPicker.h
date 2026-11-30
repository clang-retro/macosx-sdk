/*
 * CBIdentityPicker.h: a panel that lets the user select users and
 * groups.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Collaboration framework documentation.
 */
#import <AppKit/AppKit.h>

@interface CBIdentityPicker : NSObject {
	void *_retro_CBIdentityPicker_reserved[2];
}
- (NSString *)title;
- (void)setTitle:(NSString *)title;
- (BOOL)allowsMultipleSelection;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (NSInteger)runModal;
- (void)runModalForWindow:(NSWindow *)window modalDelegate:(id)delegate
           didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (NSArray *)identities;
@end
