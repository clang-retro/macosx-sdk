/*
 * CommonHMAC.h: keyed-hash message authentication codes (HMAC), in
 * Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CommonCrypto documentation (CCHmac(3cc)).
 */
#ifndef _CC_COMMON_HMAC_H_
#define _CC_COMMON_HMAC_H_

#include <CommonCrypto/CommonDigest.h>
#include <sys/types.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

#ifdef __cplusplus
extern "C" {
#endif

/* The digest of the HMAC. */
enum {
	kCCHmacAlgSHA1,
	kCCHmacAlgMD5,
	kCCHmacAlgSHA256,
	kCCHmacAlgSHA384,
	kCCHmacAlgSHA512,
	kCCHmacAlgSHA224
};
typedef uint32_t CCHmacAlgorithm;

/* The context of an HMAC, which the caller allocates. */
#define CC_HMAC_CONTEXT_SIZE 96
typedef struct {
	uint32_t ctx[CC_HMAC_CONTEXT_SIZE];
} CCHmacContext;

void CCHmacInit(CCHmacContext *ctx, CCHmacAlgorithm algorithm,
                const void *key, size_t keyLength);
void CCHmacUpdate(CCHmacContext *ctx, const void *data, size_t dataLength);
void CCHmacFinal(CCHmacContext *ctx, void *macOut);
void CCHmac(CCHmacAlgorithm algorithm, const void *key, size_t keyLength,
            const void *data, size_t dataLength, void *macOut);

#ifdef __cplusplus
}
#endif

#endif /* 10.5 */

#endif /* _CC_COMMON_HMAC_H_ */
