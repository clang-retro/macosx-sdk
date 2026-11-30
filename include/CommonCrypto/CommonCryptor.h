/*
 * CommonCryptor.h: symmetric encryption (AES, DES, triple DES, CAST and
 * RC4), in Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CommonCrypto documentation
 * (CCCryptor(3cc), CCCrypt(3cc)).
 */
#ifndef _CC_COMMON_CRYPTOR_H_
#define _CC_COMMON_CRYPTOR_H_

#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

#ifdef __cplusplus
extern "C" {
#endif

/* An encryption or decryption in progress. */
typedef struct _CCCryptor *CCCryptorRef;

/* The status codes. */
enum {
	kCCSuccess        = 0,
	kCCParamError     = -4300,
	kCCBufferTooSmall = -4301,
	kCCMemoryFailure  = -4302,
	kCCAlignmentError = -4303,
	kCCDecodeError    = -4304,
	kCCUnimplemented  = -4305
};
typedef int32_t CCCryptorStatus;

/* The operations. */
enum {
	kCCEncrypt = 0,
	kCCDecrypt
};
typedef uint32_t CCOperation;

/* The algorithms. */
enum {
	kCCAlgorithmAES128 = 0,
	kCCAlgorithmDES,
	kCCAlgorithm3DES,
	kCCAlgorithmCAST,
	kCCAlgorithmRC4
};
typedef uint32_t CCAlgorithm;

/* The options. The default is CBC mode without padding. */
enum {
	kCCOptionPKCS7Padding = 0x0001,
	kCCOptionECBMode      = 0x0002
};
typedef uint32_t CCOptions;

/* The key sizes, in bytes. */
enum {
	kCCKeySizeAES128  = 16,
	kCCKeySizeAES192  = 24,
	kCCKeySizeAES256  = 32,
	kCCKeySizeDES     = 8,
	kCCKeySize3DES    = 24,
	kCCKeySizeMinCAST = 5,
	kCCKeySizeMaxCAST = 16,
	kCCKeySizeMinRC4  = 1,
	kCCKeySizeMaxRC4  = 512
};

/* The block sizes, in bytes. */
enum {
	kCCBlockSizeAES128 = 16,
	kCCBlockSizeDES    = 8,
	kCCBlockSize3DES   = 8,
	kCCBlockSizeCAST   = 8
};

/* The minimum size of the memory for CCCryptorCreateFromData, in bytes. */
enum {
	kCCContextSizeAES128 = 404,
	kCCContextSizeDES    = 240,
	kCCContextSize3DES   = 496,
	kCCContextSizeCAST   = 240,
	kCCContextSizeRC4    = 1072
};

CCCryptorStatus CCCryptorCreate(CCOperation op, CCAlgorithm alg,
	CCOptions options, const void *key, size_t keyLength, const void *iv,
	CCCryptorRef *cryptorRef);
CCCryptorStatus CCCryptorCreateFromData(CCOperation op, CCAlgorithm alg,
	CCOptions options, const void *key, size_t keyLength, const void *iv,
	const void *data, size_t dataLength, CCCryptorRef *cryptorRef,
	size_t *dataUsed);
CCCryptorStatus CCCryptorRelease(CCCryptorRef cryptorRef);
CCCryptorStatus CCCryptorUpdate(CCCryptorRef cryptorRef, const void *dataIn,
	size_t dataInLength, void *dataOut, size_t dataOutAvailable,
	size_t *dataOutMoved);
CCCryptorStatus CCCryptorFinal(CCCryptorRef cryptorRef, void *dataOut,
	size_t dataOutAvailable, size_t *dataOutMoved);
size_t CCCryptorGetOutputLength(CCCryptorRef cryptorRef, size_t inputLength,
	bool final);
CCCryptorStatus CCCryptorReset(CCCryptorRef cryptorRef, const void *iv);
CCCryptorStatus CCCrypt(CCOperation op, CCAlgorithm alg, CCOptions options,
	const void *key, size_t keyLength, const void *iv, const void *dataIn,
	size_t dataInLength, void *dataOut, size_t dataOutAvailable,
	size_t *dataOutMoved);

#ifdef __cplusplus
}
#endif

#endif /* 10.5 */

#endif /* _CC_COMMON_CRYPTOR_H_ */
