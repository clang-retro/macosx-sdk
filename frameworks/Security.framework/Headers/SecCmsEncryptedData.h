/*
 * SecCmsEncryptedData.h: the encrypted-data content of a CMS message.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSENCRYPTEDDATA_H_
#define _SECURITY_SECCMSENCRYPTEDDATA_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

SecCmsEncryptedDataRef SecCmsEncryptedDataCreate(SecCmsMessageRef cmsg,
	SECOidTag algorithm, int keysize);
void SecCmsEncryptedDataDestroy(SecCmsEncryptedDataRef encd);
SecCmsContentInfoRef SecCmsEncryptedDataGetContentInfo(SecCmsEncryptedDataRef encd);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSENCRYPTEDDATA_H_ */
