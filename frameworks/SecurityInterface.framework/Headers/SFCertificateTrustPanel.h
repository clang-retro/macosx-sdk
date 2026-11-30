/*
 * SFCertificateTrustPanel.h: a panel or sheet that lets the user edit
 * the trust settings of a certificate (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFCertificateTrustPanel Class Reference).
 */
#import <Cocoa/Cocoa.h>
#import <SecurityInterface/SFCertificatePanel.h>
#include <AvailabilityMacros.h>
#include <Security/SecTrust.h>

/*
 * The reserved words give the instance size of the class on Mac OS X
 * 10.4 and 10.5 (measured).
 */
@interface SFCertificateTrustPanel : SFCertificatePanel {
@private
	void *_retro_SFCertificateTrustPanel_reserved[7];
}
+ (SFCertificateTrustPanel *)sharedCertificateTrustPanel;
- (int)runModalForTrust:(SecTrustRef)trust message:(NSString *)message;
- (void)beginSheetForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate
	didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo
	trust:(SecTrustRef)trust message:(NSString *)message;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
- (void)setInformativeText:(NSString *)informativeText;
- (NSString *)informativeText;
#endif
@end
