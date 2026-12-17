/*
 * AVBMACAddress.h: the linkage macro, the error domain and the MAC
 * address class of Audio Video Bridging.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Video Bridging documentation.
 */
#ifndef AVBMACAddress_h
#define AVBMACAddress_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define AVB_EXTERN extern "C"
#else
#define AVB_EXTERN extern
#endif

AVB_EXTERN NSString * const AVBErrorDomain;

/* An Ethernet MAC address. */
@interface AVBMACAddress : NSObject <NSCopying>
- (instancetype)initWithBytes:(const uint8_t *)bytes;
@property (copy) NSData *dataRepresentation;
@property (copy) NSString *stringRepresentation;
@property (getter=isMulticast) BOOL multicast;
@end

#endif
