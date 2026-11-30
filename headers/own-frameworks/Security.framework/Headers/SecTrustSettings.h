/*
 * SecTrustSettings.h: the user, administrator and system trust settings
 * of certificates (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation
 * (Certificate, Key, and Trust Services Reference).
 */
#ifndef _SECURITY_SECTRUSTSETTINGS_H_
#define _SECURITY_SECTRUSTSETTINGS_H_

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/SecBase.h>
#include <Security/cssmtype.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

#ifdef __cplusplus
extern "C" {
#endif

/* The keys of a usage constraints dictionary. */
#define kSecTrustSettingsPolicy		CFSTR("kSecTrustSettingsPolicy")
#define kSecTrustSettingsApplication	CFSTR("kSecTrustSettingsApplication")
#define kSecTrustSettingsPolicyString	CFSTR("kSecTrustSettingsPolicyString")
#define kSecTrustSettingsKeyUsage	CFSTR("kSecTrustSettingsKeyUsage")
#define kSecTrustSettingsAllowedError	CFSTR("kSecTrustSettingsAllowedError")
#define kSecTrustSettingsResult		CFSTR("kSecTrustSettingsResult")

/* The key usage values (kSecTrustSettingsKeyUsage). */
enum {
	kSecTrustSettingsKeyUseSignature = 0x00000001,
	kSecTrustSettingsKeyUseEnDecryptData = 0x00000002,
	kSecTrustSettingsKeyUseEnDecryptKey = 0x00000004,
	kSecTrustSettingsKeyUseSignCert = 0x00000008,
	kSecTrustSettingsKeyUseSignRevocation = 0x00000010,
	kSecTrustSettingsKeyUseKeyExchange = 0x00000020,
	kSecTrustSettingsKeyUseAny = 0xffffffff
};
typedef uint32 SecTrustSettingsKeyUsage;

/* The result values (kSecTrustSettingsResult). */
enum {
	kSecTrustSettingsResultInvalid = 0,
	kSecTrustSettingsResultTrustRoot,
	kSecTrustSettingsResultTrustAsRoot,
	kSecTrustSettingsResultDeny,
	kSecTrustSettingsResultUnspecified
};
typedef uint32 SecTrustSettingsResult;

/* The domains of the trust settings. */
enum {
	kSecTrustSettingsDomainUser = 0,
	kSecTrustSettingsDomainAdmin,
	kSecTrustSettingsDomainSystem
};
typedef uint32 SecTrustSettingsDomain;

/* Give this value as the certificate for the default root settings. */
#define kSecTrustSettingsDefaultRootCertSetting ((SecCertificateRef)-1)

OSStatus SecTrustSettingsCopyTrustSettings(SecCertificateRef certRef,
	SecTrustSettingsDomain domain, CFArrayRef *trustSettings);
OSStatus SecTrustSettingsSetTrustSettings(SecCertificateRef certRef,
	SecTrustSettingsDomain domain, CFTypeRef trustSettingsDictOrArray);
OSStatus SecTrustSettingsRemoveTrustSettings(SecCertificateRef certRef,
	SecTrustSettingsDomain domain);
OSStatus SecTrustSettingsCopyCertificates(SecTrustSettingsDomain domain,
	CFArrayRef *certArray);
OSStatus SecTrustSettingsCopyModificationDate(SecCertificateRef certRef,
	SecTrustSettingsDomain domain, CFDateRef *modificationDate);
OSStatus SecTrustSettingsCreateExternalRepresentation(SecTrustSettingsDomain domain,
	CFDataRef *trustSettings);
OSStatus SecTrustSettingsImportExternalRepresentation(SecTrustSettingsDomain domain,
	CFDataRef trustSettings);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _SECURITY_SECTRUSTSETTINGS_H_ */
