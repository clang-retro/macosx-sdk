/*
 * AVBInterface.h: a network interface that can do Audio Video Bridging.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Video Bridging documentation.
 */
#import <AudioVideoBridging/AVBMACAddress.h>

@class AVB17221EntityDiscovery;

/* The base class of an AVB capable interface. */
@interface AVBInterface : NSObject
+ (NSString *)macAddressForInterfaceNamed:(NSString *)anInterfaceName;
+ (NSArray *)supportedInterfaces;
+ (BOOL)isAVBEnabledOnInterfaceNamed:(NSString *)anInterfaceName;
+ (BOOL)isAVBCapableInterfaceNamed:(NSString *)anInterfaceName;
- (instancetype)initWithInterfaceName:(NSString *)anInterfaceName;
@property (readonly, copy) NSString *interfaceName;
@property (readonly) AVB17221EntityDiscovery *entityDiscovery;
+ (uint64_t)myEntityID;
@end

/* An AVB capable Ethernet interface. */
@interface AVBEthernetInterface : AVBInterface
@end
