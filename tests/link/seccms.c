/*
 * seccms.c: include the CMS headers of the Security framework (Mac OS X
 * 10.4 and later) and call some of their functions, so that the program
 * links against the stubs of Security. The calls of 10.5 are only made
 * for 10.5.
 */
#include <Security/Security.h>
#include <Security/SecCmsBase.h>
#include <Security/SecCmsContentInfo.h>
#include <Security/SecCmsDecoder.h>
#include <Security/SecCmsDigestContext.h>
#include <Security/SecCmsDigestedData.h>
#include <Security/SecCmsEncoder.h>
#include <Security/SecCmsEncryptedData.h>
#include <Security/SecCmsEnvelopedData.h>
#include <Security/SecCmsMessage.h>
#include <Security/SecCmsRecipientInfo.h>
#include <Security/SecCmsSignedData.h>
#include <Security/SecCmsSignerInfo.h>
#include <Security/SecSMIME.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	SecArenaPoolRef pool;
	SecCmsMessageRef cmsg;
	SecCmsDecoderRef decoder;
	SecCmsSignedDataRef sigd;
	int fails = 0;

	if (SecArenaPoolCreate(1024, &pool) != noErr)
		return 1;
	cmsg = SecCmsMessageCreate(pool);
	if (cmsg != NULL) {
		sigd = SecCmsSignedDataCreate(cmsg);
		if (sigd != NULL)
			SecCmsContentInfoSetContentSignedData(cmsg,
				SecCmsMessageGetContentInfo(cmsg), sigd);
		if (SecCmsMessageIsSigned(cmsg))
			fails++;
		SecCmsMessageDestroy(cmsg);
	}
	if (SecCmsDecoderCreate(pool, NULL, NULL, NULL, NULL, NULL, NULL, &decoder) == noErr)
		SecCmsDecoderDestroy(decoder);
	if (SecCmsUtilVerificationStatusToString(SecCmsVSGoodSignature) == NULL)
		fails++;
	SecArenaPoolFree(pool, false);

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		CFStringRef msg = SecCopyErrorMessageString(errSecItemNotFound, NULL);
		if (msg != NULL)
			CFRelease(msg);
		else
			fails++;
		SecCertificateCopyPublicKey(NULL, NULL);
		SecTrustSetPolicies(NULL, NULL);
	}
#endif
	return fails;
}
