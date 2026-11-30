/*
 * SecCmsBase.h: the types of the Cryptographic Message Syntax (CMS) functions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSBASE_H_
#define _SECURITY_SECCMSBASE_H_

#include <Security/SecBase.h>
#include <Security/SecTrust.h>
#include <Security/cssmtype.h>
#include <Security/x509defs.h>
#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

/* A pool of memory that the CMS objects use. */
typedef struct SecArenaPool *SecArenaPoolRef;

/* The keys of the CMS functions. */
typedef SecKeyRef SecSymmetricKeyRef;
typedef SecKeyRef SecPublicKeyRef;
typedef SecKeyRef SecPrivateKeyRef;

/* An algorithm and its parameters. */
typedef CSSM_X509_ALGORITHM_IDENTIFIER SECAlgorithmID;

/* The CMS objects. */
typedef struct SecCmsMessageStr *SecCmsMessageRef;
typedef struct SecCmsContentInfoStr *SecCmsContentInfoRef;
typedef struct SecCmsSignedDataStr *SecCmsSignedDataRef;
typedef struct SecCmsSignerInfoStr *SecCmsSignerInfoRef;
typedef struct SecCmsEnvelopedDataStr *SecCmsEnvelopedDataRef;
typedef struct SecCmsRecipientInfoStr *SecCmsRecipientInfoRef;
typedef struct SecCmsDigestedDataStr *SecCmsDigestedDataRef;
typedef struct SecCmsEncryptedDataStr *SecCmsEncryptedDataRef;
typedef struct SecCmsDecoderStr *SecCmsDecoderRef;
typedef struct SecCmsEncoderStr *SecCmsEncoderRef;
typedef struct SecCmsDigestContextStr *SecCmsDigestContextRef;

/* The callbacks of the encoder and the decoder. Give NULL for the
   password function. */
typedef void *(*PK11PasswordFunc)(void *info, Boolean retry, void *arg);
typedef SecSymmetricKeyRef (*SecCmsGetDecryptKeyCallback)(void *arg, SECAlgorithmID *algid);
typedef void (*SecCmsContentCallback)(void *arg, const char *buf, size_t len);

/* The object identifiers that the CMS functions know (the first part of
   the list). */
typedef enum {
	SEC_OID_UNKNOWN = 0,
	SEC_OID_MD2 = 1,
	SEC_OID_MD4 = 2,
	SEC_OID_MD5 = 3,
	SEC_OID_SHA1 = 4,
	SEC_OID_RC2_CBC = 5,
	SEC_OID_RC4 = 6,
	SEC_OID_DES_EDE3_CBC = 7,
	SEC_OID_RC5_CBC_PAD = 8,
	SEC_OID_DES_ECB = 9,
	SEC_OID_DES_CBC = 10,
	SEC_OID_DES_OFB = 11,
	SEC_OID_DES_CFB = 12,
	SEC_OID_DES_MAC = 13,
	SEC_OID_DES_EDE = 14,
	SEC_OID_ISO_SHA_WITH_RSA_SIGNATURE = 15,
	SEC_OID_PKCS1_RSA_ENCRYPTION = 16,
	SEC_OID_PKCS1_MD2_WITH_RSA_ENCRYPTION = 17,
	SEC_OID_PKCS1_MD4_WITH_RSA_ENCRYPTION = 18,
	SEC_OID_PKCS1_MD5_WITH_RSA_ENCRYPTION = 19,
	SEC_OID_PKCS1_SHA1_WITH_RSA_ENCRYPTION = 20,
	SEC_OID_PKCS5_PBE_WITH_MD2_AND_DES_CBC = 21,
	SEC_OID_PKCS5_PBE_WITH_MD5_AND_DES_CBC = 22,
	SEC_OID_PKCS5_PBE_WITH_SHA1_AND_DES_CBC = 23,
	SEC_OID_PKCS7 = 24,
	SEC_OID_PKCS7_DATA = 25,
	SEC_OID_PKCS7_SIGNED_DATA = 26,
	SEC_OID_PKCS7_ENVELOPED_DATA = 27,
	SEC_OID_PKCS7_SIGNED_ENVELOPED_DATA = 28,
	SEC_OID_PKCS7_DIGESTED_DATA = 29,
	SEC_OID_PKCS7_ENCRYPTED_DATA = 30
} SECOidTag;

/* The uses of a certificate. */
typedef enum {
	certUsageSSLClient = 0,
	certUsageSSLServer = 1,
	certUsageSSLServerWithStepUp = 2,
	certUsageSSLCA = 3,
	certUsageEmailSigner = 4,
	certUsageEmailRecipient = 5,
	certUsageObjectSigner = 6,
	certUsageUserCertImport = 7,
	certUsageVerifyCA = 8,
	certUsageProtectedObjectSigner = 9,
	certUsageStatusResponder = 10,
	certUsageAnyCA = 11
} SECCertUsage;

/* The certificates that a signer puts into the message. */
typedef enum {
	SecCmsCMNone = 0,
	SecCmsCMCertOnly = 1,
	SecCmsCMCertChain = 2,
	SecCmsCMCertChainWithRoot = 3
} SecCmsCertChainMode;

/* The result of the verification of a signature. */
typedef enum {
	SecCmsVSUnverified = 0,
	SecCmsVSGoodSignature = 1,
	SecCmsVSBadSignature = 2,
	SecCmsVSDigestMismatch = 3,
	SecCmsVSSigningCertNotFound = 4,
	SecCmsVSSigningCertNotTrusted = 5,
	SecCmsVSSignatureAlgorithmUnknown = 6,
	SecCmsVSSignatureAlgorithmUnsupported = 7,
	SecCmsVSMalformedSignature = 8,
	SecCmsVSProcessingError = 9
} SecCmsVerificationStatus;

/* Make a pool. CHUNKSIZE is the size of each block of the pool. */
OSStatus SecArenaPoolCreate(size_t chunksize, SecArenaPoolRef *outArena);
/* Free a pool and all its memory. With ZERO, the memory is first set to 0. */
void SecArenaPoolFree(SecArenaPoolRef arena, Boolean zero);

/* Return a string that names a verification status. */
const char *SecCmsUtilVerificationStatusToString(SecCmsVerificationStatus vs);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSBASE_H_ */
