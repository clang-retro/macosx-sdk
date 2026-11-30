/*
 * SFKeychainSavePanel.h: a save panel that makes a new keychain
 * (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFKeychainSavePanel Class Reference).
 */
#import <Cocoa/Cocoa.h>
#include <AvailabilityMacros.h>
#include <Security/SecKeychain.h>

/*
 * The reserved words give the instance size of the class on Mac OS X
 * 10.4 and 10.5 (measured).
 */
@interface SFKeychainSavePanel : NSSavePanel {
@private
	void *_retro_SFKeychainSavePanel_reserved[13];
}
+ (SFKeychainSavePanel *)sharedKeychainSavePanel;
- (int)runModalForDirectory:(NSString *)path file:(NSString *)name;
- (OSStatus)setPassword:(NSString *)password;
- (SecKeychainRef)keychain;
- (NSError *)error;
- (void)beginSheetForDirectory:(NSString *)path file:(NSString *)name
	modalForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate
	didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
@end
