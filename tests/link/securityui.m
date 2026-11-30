/*
 * securityui.m: include the SecurityFoundation and SecurityInterface
 * headers (Mac OS X 10.3 and later) and use their classes, so that the
 * program links against the stubs of the two frameworks. The class of
 * 10.5 is only used for 10.5.
 */
#import <SecurityFoundation/SFAuthorization.h>
#import <SecurityInterface/SFAuthorizationView.h>
#import <SecurityInterface/SFCertificatePanel.h>
#import <SecurityInterface/SFCertificateTrustPanel.h>
#import <SecurityInterface/SFCertificateView.h>
#import <SecurityInterface/SFChooseIdentityPanel.h>
#import <SecurityInterface/SFKeychainSavePanel.h>
#import <SecurityInterface/SFKeychainSettingsPanel.h>
#import <SecurityInterface/SFAuthorizationPluginView.h>

/* Return 0 when every class is there. */
int main(void)
{
	int fails = 0;
	SFAuthorization *auth = [SFAuthorization authorization];

	if (auth != nil && [auth authorizationRef] == NULL)
		fails++;
	if ([SFAuthorizationView class] == nil || [SFCertificateView class] == nil)
		fails++;
	if ([SFCertificatePanel class] == nil || [SFCertificateTrustPanel class] == nil)
		fails++;
	if ([SFChooseIdentityPanel class] == nil || [SFKeychainSavePanel class] == nil ||
	    [SFKeychainSettingsPanel class] == nil)
		fails++;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	if ([SFAuthorizationPluginView class] == nil || SFAuthorizationPluginViewUserNameKey == nil)
		fails++;
#endif
	return fails;
}
