/*
 * SFKeychainSettingsPanel.h: a panel or sheet that edits the settings of
 * a keychain (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFKeychainSettingsPanel Class Reference).
 */
#import <Cocoa/Cocoa.h>
#include <AvailabilityMacros.h>
#include <Security/SecKeychain.h>

/*
 * The reserved words give the instance size of the class on Mac OS X
 * 10.4 and 10.5 (measured).
 */
@interface SFKeychainSettingsPanel : NSPanel {
@private
	void *_retro_SFKeychainSettingsPanel_reserved[20];
}
+ (SFKeychainSettingsPanel *)sharedKeychainSettingsPanel;
- (int)runModalForSettings:(SecKeychainSettings *)settings keychain:(SecKeychainRef)keychain;
- (void)beginSheetForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate
	didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo
	settings:(SecKeychainSettings *)settings keychain:(SecKeychainRef)keychain;
@end
