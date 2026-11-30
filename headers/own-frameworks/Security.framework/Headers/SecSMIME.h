/*
 * SecSMIME.h: S/MIME helpers of the CMS functions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECSMIME_H_
#define _SECURITY_SECSMIME_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

/* Find the bulk encryption algorithm that all recipients RCERTS (an
   array that ends with NULL) can decrypt. */
OSStatus SecSMIMEFindBulkAlgForRecipients(SecCertificateRef *rcerts,
	SECOidTag *bulkalgtag, int *keysize);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECSMIME_H_ */
