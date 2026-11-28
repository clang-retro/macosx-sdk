/* Host shim for building migcom on Linux: the byte swap macros of
 * <libkern/OSByteOrder.h> that <mach/ndr.h> uses. */
#include <byteswap.h>
#include <stdint.h>
#define OSSwapInt16 bswap_16
#define OSSwapInt32 bswap_32
#define OSSwapInt64 bswap_64
#define OSReadSwapInt16(b, o) bswap_16(*(uint16_t *)((char *)(b) + (o)))
#define OSReadSwapInt32(b, o) bswap_32(*(uint32_t *)((char *)(b) + (o)))
#define OSReadSwapInt64(b, o) bswap_64(*(uint64_t *)((char *)(b) + (o)))
