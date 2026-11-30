/*
 * CommonDigest.h: the message digests of libSystem (MD2, MD4, MD5,
 * SHA-1 and the SHA-2 family), in Mac OS X 10.4 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CommonCrypto documentation (CC_MD5(3cc),
 * CC_SHA(3cc)).
 *
 * Each digest has a context that the caller allocates, and the
 * functions Init, Update and Final. The Init, Update and Final functions
 * return 1. Mac OS X 10.5 adds the one-call functions (CC_MD5 and the
 * others) and SHA-224.
 */
#ifndef _CC_COMMON_DIGEST_H_
#define _CC_COMMON_DIGEST_H_

#include <stdint.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t CC_LONG;      /* 32 bits */
typedef uint64_t CC_LONG64;    /* 64 bits */

/* MD2 */
#define CC_MD2_DIGEST_LENGTH 16
#define CC_MD2_BLOCK_BYTES   64
#define CC_MD2_BLOCK_LONG    (CC_MD2_BLOCK_BYTES / sizeof(CC_LONG))

typedef struct CC_MD2state_st {
	int num;
	unsigned char data[CC_MD2_DIGEST_LENGTH];
	CC_LONG cksm[CC_MD2_BLOCK_LONG];
	CC_LONG state[CC_MD2_BLOCK_LONG];
} CC_MD2_CTX;

extern int CC_MD2_Init(CC_MD2_CTX *c);
extern int CC_MD2_Update(CC_MD2_CTX *c, const void *data, CC_LONG len);
extern int CC_MD2_Final(unsigned char *md, CC_MD2_CTX *c);

/* MD4 */
#define CC_MD4_DIGEST_LENGTH 16
#define CC_MD4_BLOCK_BYTES   64
#define CC_MD4_BLOCK_LONG    (CC_MD4_BLOCK_BYTES / sizeof(CC_LONG))

typedef struct CC_MD4state_st {
	CC_LONG A, B, C, D;
	CC_LONG Nl, Nh;
	CC_LONG data[CC_MD4_BLOCK_LONG];
	int num;
} CC_MD4_CTX;

extern int CC_MD4_Init(CC_MD4_CTX *c);
extern int CC_MD4_Update(CC_MD4_CTX *c, const void *data, CC_LONG len);
extern int CC_MD4_Final(unsigned char *md, CC_MD4_CTX *c);

/* MD5 */
#define CC_MD5_DIGEST_LENGTH 16
#define CC_MD5_BLOCK_BYTES   64
#define CC_MD5_BLOCK_LONG    (CC_MD5_BLOCK_BYTES / sizeof(CC_LONG))

typedef struct CC_MD5state_st {
	CC_LONG A, B, C, D;
	CC_LONG Nl, Nh;
	CC_LONG data[CC_MD5_BLOCK_LONG];
	int num;
} CC_MD5_CTX;

extern int CC_MD5_Init(CC_MD5_CTX *c);
extern int CC_MD5_Update(CC_MD5_CTX *c, const void *data, CC_LONG len);
extern int CC_MD5_Final(unsigned char *md, CC_MD5_CTX *c);

/* SHA-1 */
#define CC_SHA1_DIGEST_LENGTH 20
#define CC_SHA1_BLOCK_BYTES   64
#define CC_SHA1_BLOCK_LONG    (CC_SHA1_BLOCK_BYTES / sizeof(CC_LONG))

typedef struct CC_SHA1state_st {
	CC_LONG h0, h1, h2, h3, h4;
	CC_LONG Nl, Nh;
	CC_LONG data[CC_SHA1_BLOCK_LONG];
	int num;
} CC_SHA1_CTX;

extern int CC_SHA1_Init(CC_SHA1_CTX *c);
extern int CC_SHA1_Update(CC_SHA1_CTX *c, const void *data, CC_LONG len);
extern int CC_SHA1_Final(unsigned char *md, CC_SHA1_CTX *c);

/* SHA-256 (and SHA-224, which uses the same context) */
#define CC_SHA224_DIGEST_LENGTH 28
#define CC_SHA224_BLOCK_BYTES   64
#define CC_SHA256_DIGEST_LENGTH 32
#define CC_SHA256_BLOCK_BYTES   64

typedef struct CC_SHA256state_st {
	CC_LONG count[2];
	CC_LONG hash[8];
	CC_LONG wbuf[16];
} CC_SHA256_CTX;

extern int CC_SHA256_Init(CC_SHA256_CTX *c);
extern int CC_SHA256_Update(CC_SHA256_CTX *c, const void *data, CC_LONG len);
extern int CC_SHA256_Final(unsigned char *md, CC_SHA256_CTX *c);

/* SHA-512 (and SHA-384, which uses the same context) */
#define CC_SHA384_DIGEST_LENGTH 48
#define CC_SHA384_BLOCK_BYTES   128
#define CC_SHA512_DIGEST_LENGTH 64
#define CC_SHA512_BLOCK_BYTES   128

typedef struct CC_SHA512state_st {
	CC_LONG64 count[2];
	CC_LONG64 hash[8];
	CC_LONG64 wbuf[16];
} CC_SHA512_CTX;

extern int CC_SHA384_Init(CC_SHA512_CTX *c);
extern int CC_SHA384_Update(CC_SHA512_CTX *c, const void *data, CC_LONG len);
extern int CC_SHA384_Final(unsigned char *md, CC_SHA512_CTX *c);

extern int CC_SHA512_Init(CC_SHA512_CTX *c);
extern int CC_SHA512_Update(CC_SHA512_CTX *c, const void *data, CC_LONG len);
extern int CC_SHA512_Final(unsigned char *md, CC_SHA512_CTX *c);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define CC_SHA224_CTX CC_SHA256_CTX
#define CC_SHA384_CTX CC_SHA512_CTX

/*
 * The one-call functions: digest the LEN bytes at DATA into MD and
 * return MD.
 */
extern unsigned char *CC_MD2(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_MD4(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_MD5(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_SHA1(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_SHA224(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_SHA256(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_SHA384(const void *data, CC_LONG len, unsigned char *md);
extern unsigned char *CC_SHA512(const void *data, CC_LONG len, unsigned char *md);

extern int CC_SHA224_Init(CC_SHA256_CTX *c);
extern int CC_SHA224_Update(CC_SHA256_CTX *c, const void *data, CC_LONG len);
extern int CC_SHA224_Final(unsigned char *md, CC_SHA256_CTX *c);
#endif /* 10.5 */

#ifdef __cplusplus
}
#endif

#endif /* _CC_COMMON_DIGEST_H_ */
