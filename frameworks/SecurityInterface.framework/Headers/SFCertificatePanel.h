/*
 * SFCertificatePanel.h: a panel or sheet that shows one or more
 * certificates (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFCertificatePanel Class Reference).
 */
#import <Cocoa/Cocoa.h>
#include <AvailabilityMacros.h>
#include <Security/SecTrust.h>

@class SFCertificateView;

/*
 * The reserved words give the instance size of the class on Mac OS X
 * 10.4 and 10.5 (measured).
 */
@interface SFCertificatePanel : NSPanel {
@private
	void *_retro_SFCertificatePanel_reserved[10];
}
+ (SFCertificatePanel *)sharedCertificatePanel;
- (int)runModalForCertificates:(NSArray *)certificates showGroup:(BOOL)showGroup;
- (void)beginSheetForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate
	didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo
	certificates:(NSArray *)certificates showGroup:(BOOL)showGroup;
- (void)setShowsHelp:(BOOL)showsHelp;
- (BOOL)showsHelp;
- (void)setHelpAnchor:(NSString *)anchor;
- (NSString *)helpAnchor;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
- (int)runModalForTrust:(SecTrustRef)trust showGroup:(BOOL)showGroup;
- (void)beginSheetForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate
	didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo
	trust:(SecTrustRef)trust showGroup:(BOOL)showGroup;
- (void)setPolicies:(id)policies;
- (NSArray *)policies;
- (void)setDefaultButtonTitle:(NSString *)title;
- (void)setAlternateButtonTitle:(NSString *)title;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (SFCertificateView *)certificateView;
#endif
@end

/* The method that the delegate of a certificate panel can have. */
@interface NSObject (SFCertificatePanelDelegate)
- (BOOL)certificatePanelShowHelp:(SFCertificatePanel *)sender;
@end
