/*
 * secnew.c: include the Security headers of Mac OS X 10.5 (CMSDecoder.h,
 * CMSEncoder.h, SecTrustSettings.h and SecureDownload.h) and call some
 * of their functions and of the SSL and object identifier names of 10.5,
 * so that the program links against the stubs of Security. The calls are
 * only made for 10.5.
 */
#include <Security/Security.h>
#include <Security/CMSDecoder.h>
#include <Security/CMSEncoder.h>
#include <Security/SecTrustSettings.h>
#include <Security/SecureDownload.h>
#include <Security/certExtensionTemplates.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	int fails = 0;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	CMSDecoderRef decoder;
	CMSEncoderRef encoder;
	CFArrayRef certs;
	SSLContextRef ssl;

	if (CMSDecoderCreate(&decoder) == noErr)
		CFRelease(decoder);
	else
		fails++;
	if (CMSEncoderCreate(&encoder) == noErr) {
		(void)CMSEncoderSetCertificateChainMode(encoder, kCMSCertificateSignerOnly);
		(void)CMSEncoderAddSignedAttributes(encoder, kCMSAttrSigningTime);
		CFRelease(encoder);
	} else
		fails++;
	if (CMSDecoderGetTypeID() == CMSEncoderGetTypeID())
		fails++;
	if (SecTrustSettingsCopyCertificates(kSecTrustSettingsDomainSystem, &certs) == noErr)
		CFRelease(certs);
	(void)SecureDownloadCopyTicketLocation(NULL, NULL);
	if (SSLNewContext(false, &ssl) == noErr) {
		if (SSLCopyTrustedRoots(ssl, &certs) == noErr)
			CFRelease(certs);
		SSLDisposeContext(ssl);
	}
	if (CSSMOID_APPLE_TP_CODE_SIGNING.Length == 0 || CSSMOID_PDA_GENDER.Length == 0 ||
	    CSSMOID_QC_Statements.Length == 0 || kSecAsn1QC_StatementsTemplate[0].kind == 0)
		fails++;
#endif
	return fails;
}
