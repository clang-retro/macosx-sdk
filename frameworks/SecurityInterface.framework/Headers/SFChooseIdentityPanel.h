/*
 * SFChooseIdentityPanel.h: a panel or sheet that lets the user choose an
 * identity (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFChooseIdentityPanel Class Reference).
 */
#import <Cocoa/Cocoa.h>
#include <AvailabilityMacros.h>
#include <Security/SecIdentity.h>

/*
 * The instance size of this class is not known: do not make subclasses
 * with instance variables.
 */
@interface SFChooseIdentityPanel : NSPanel {
@private
	void *_retro_SFChooseIdentityPanel_reserved[16];
}
+ (SFChooseIdentityPanel *)sharedChooseIdentityPanel;
- (int)runModalForIdentities:(NSArray *)identities message:(NSString *)message;
- (void)beginSheetForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate
	didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo
	identities:(NSArray *)identities message:(NSString *)message;
- (SecIdentityRef)identity;
- (void)setPolicies:(id)policies;
- (NSArray *)policies;
- (void)setDefaultButtonTitle:(NSString *)title;
- (void)setAlternateButtonTitle:(NSString *)title;
- (void)setShowsHelp:(BOOL)showsHelp;
- (BOOL)showsHelp;
- (void)setHelpAnchor:(NSString *)anchor;
- (NSString *)helpAnchor;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
- (void)setInformativeText:(NSString *)informativeText;
- (NSString *)informativeText;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setDomain:(NSString *)domainString;
- (NSString *)domain;
#endif
@end

/* The method that the delegate of the panel can have. */
@interface NSObject (SFChooseIdentityPanelDelegate)
- (BOOL)chooseIdentityPanelShowHelp:(SFChooseIdentityPanel *)sender;
@end
