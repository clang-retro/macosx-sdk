/*
 * SecCmsMessage.h: a CMS message: the top object of the CMS functions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSMESSAGE_H_
#define _SECURITY_SECCMSMESSAGE_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

SecCmsMessageRef SecCmsMessageCreate(SecArenaPoolRef poolp);
void SecCmsMessageDestroy(SecCmsMessageRef cmsg);
SecCmsMessageRef SecCmsMessageCopy(SecCmsMessageRef cmsg);
SecArenaPoolRef SecCmsMessageGetArena(SecCmsMessageRef cmsg);
SecCmsContentInfoRef SecCmsMessageGetContentInfo(SecCmsMessageRef cmsg);
CSSM_DATA_PTR SecCmsMessageGetContent(SecCmsMessageRef cmsg);
int SecCmsMessageContentLevelCount(SecCmsMessageRef cmsg);
SecCmsContentInfoRef SecCmsMessageContentLevel(SecCmsMessageRef cmsg, int n);
Boolean SecCmsMessageContainsCertsOrCrls(SecCmsMessageRef cmsg);
Boolean SecCmsMessageIsEncrypted(SecCmsMessageRef cmsg);
Boolean SecCmsMessageIsSigned(SecCmsMessageRef cmsg);
Boolean SecCmsMessageIsContentEmpty(SecCmsMessageRef cmsg, unsigned int minLen);

/* Encode CMSG with the content INPUT into OUTPUTP, in memory of ARENA. */
OSStatus SecCmsMessageEncode(SecCmsMessageRef cmsg, const CSSM_DATA *input,
	SecArenaPoolRef arena, CSSM_DATA_PTR outputp);

/* Decode a whole message in one call. */
OSStatus SecCmsMessageDecode(const CSSM_DATA *encodedMessage,
	SecCmsContentCallback cb, void *cb_arg,
	PK11PasswordFunc pwfn, void *pwfn_arg,
	SecCmsGetDecryptKeyCallback decrypt_key_cb, void *decrypt_key_cb_arg,
	SecCmsMessageRef *outMessage);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSMESSAGE_H_ */
