/*
 * security106.c: use the Core Foundation and Security interfaces of
 * Mac OS X 10.6 and 10.7 (CFURLEnumerator, SecItem, code signing, CMS,
 * and on 10.7 CFFileSecurity, SecTransform and SecRandom), so that the
 * program links against the stubs of CoreFoundation and Security.
 */
#include <CoreFoundation/CoreFoundation.h>
#include <Security/Security.h>
#include <Security/CodeSigning.h>
#include <Security/SecItem.h>
#include <Security/CMSEncoder.h>
#include <Security/CMSDecoder.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#include <Security/SecRandom.h>
#endif

/* Enumerate a directory, find a generic password, check the code of this process and make a CMS message. */
int main(void)
{
	CFURLRef dir = CFURLCreateWithFileSystemPath(NULL, CFSTR("/tmp"), kCFURLPOSIXPathStyle, true);
	CFURLEnumeratorRef e = CFURLEnumeratorCreateForDirectoryURL(NULL, dir, kCFURLEnumeratorDefaultBehavior, NULL);
	CFURLRef url = NULL;
	CFErrorRef error = NULL;
	const void *keys[2] = { kSecClass, kSecReturnData };
	const void *values[2] = { kSecClassGenericPassword, kCFBooleanTrue };
	CFDictionaryRef query = CFDictionaryCreate(NULL, keys, values, 2, &kCFTypeDictionaryKeyCallBacks,
	                                           &kCFTypeDictionaryValueCallBacks);
	CFTypeRef result = NULL;
	SecCodeRef self = NULL;
	CMSEncoderRef cms = NULL;
	struct FSRef *ref = NULL;

	while (CFURLEnumeratorGetNextURL(e, &url, &error) == kCFURLEnumeratorSuccess)
		(void)CFURLEnumeratorGetDescendentLevel(e);
	(void)SecItemCopyMatching(query, &result);
	if (SecCodeCopySelf(kSecCSDefaultFlags, &self) == 0)
		(void)SecCodeCheckValidity(self, kSecCSDefaultFlags, NULL);
	if (CMSEncoderCreate(&cms) == 0)
		(void)CMSEncoderSetHasDetachedContent(cms, false);
	(void)CFPreferencesAppValueIsForced(CFSTR("key"), kCFPreferencesCurrentApplication);
	(void)CFURLGetFSRef(dir, ref);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		uint8_t bytes[16];
		CFFileSecurityRef fs = CFFileSecurityCreate(NULL);
		SecTransformRef t = SecEncodeTransformCreate(kSecBase64Encoding, &error);
		(void)SecRandomCopyBytes(kSecRandomDefault, sizeof bytes, bytes);
		(void)CFFileSecurityGetTypeID();
		if (fs != NULL)
			CFRelease(fs);
		if (t != NULL)
			CFRelease(t);
	}
#endif
	CFRelease(query);
	CFRelease(e);
	CFRelease(dir);
	return 0;
}
