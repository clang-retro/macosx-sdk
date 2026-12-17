/*
 * AVB17221Entity.h: an IEEE 1722.1 entity, and the object that finds
 * the entities on an interface.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Video Bridging documentation.
 */
#import <AudioVideoBridging/AVBInterface.h>

@protocol AVB17221EntityDiscoveryDelegate;

/* The capabilities of an entity. */
enum {
	AVB17221ADPEntityCapabilitiesEFUMode = 0x00000001,
	AVB17221ADPEntityCapabilitiesAddressAccessSupported = 0x00000002,
	AVB17221ADPEntityCapabilitiesGatewayEntity = 0x00000004,
	AVB17221ADPEntityCapabilitiesAEMSupported = 0x00000008,
	AVB17221ADPEntityCapabilitiesLegacyAVC = 0x00000010,
	AVB17221ADPEntityCapabilitiesAssociationIDSupported = 0x00000020,
	AVB17221ADPEntityCapabilitiesAssociationIDValid = 0x00000040,
	AVB17221ADPEntityCapabilitiesVendorUniqueSupported = 0x00000080,
	AVB17221ADPEntityCapabilitiesClassASupported = 0x00000100,
	AVB17221ADPEntityCapabilitiesClassBSupported = 0x00000200,
	AVB17221ADPEntityCapabilitiesASSupported = 0x00000400
};
typedef uint32_t AVB17221ADPEntityCapabilities;

/* One IEEE 1722.1 entity. */
@interface AVB17221Entity : NSObject
@property (getter=isLocalEntity) BOOL localEntity;
@property uint8_t timeToLive;
@property uint64_t entityID;
@property uint64_t entityModelID;
@property AVB17221ADPEntityCapabilities entityCapabilities;
@property uint16_t talkerStreamSources;
@property uint16_t listenerStreamSinks;
@property uint32_t availableIndex;
@property uint64_t gPTPGrandmasterID;
@property uint8_t gPTPDomainNumber;
@property uint16_t identifyControlIndex;
@property uint16_t interfaceIndex;
@property uint64_t associationID;
@property (copy) NSArray *macAddresses;
@property (assign) AVB17221EntityDiscovery *entityDiscovery;
@end

/* The object that finds the entities on an interface. */
@interface AVB17221EntityDiscovery : NSObject
- (instancetype)initWithInterfaceName:(NSString *)anInterfaceName;
@property (copy) NSString *interfaceName;
@property (assign) AVBInterface *interface;
@property (assign) id <AVB17221EntityDiscoveryDelegate> discoveryDelegate;
- (void)primeIterators;
- (BOOL)discoverRemoteEntity:(uint64_t)entityID;
- (BOOL)addLocalEntity:(AVB17221Entity *)anEntity error:(NSError **)error;
- (BOOL)removeLocalEntity:(uint64_t)guid error:(NSError **)error;
- (BOOL)changeEntityWithEntityID:(uint64_t)entityID toNewGPTPGrandmasterID:(uint64_t)gPTPGrandmasterID
		error:(NSError **)error;
@end

/* The methods that tell the delegate when entities come and go. */
@protocol AVB17221EntityDiscoveryDelegate <NSObject>
@optional
- (void)didAddRemoteEntity:(AVB17221Entity *)newEntity on17221EntityDiscovery:(AVB17221EntityDiscovery *)entityDiscovery;
- (void)didRemoveRemoteEntity:(AVB17221Entity *)oldEntity on17221EntityDiscovery:(AVB17221EntityDiscovery *)entityDiscovery;
- (void)didRediscoverRemoteEntity:(AVB17221Entity *)entity on17221EntityDiscovery:(AVB17221EntityDiscovery *)entityDiscovery;
- (void)didAddLocalEntity:(AVB17221Entity *)newEntity on17221EntityDiscovery:(AVB17221EntityDiscovery *)entityDiscovery;
- (void)didRemoveLocalEntity:(AVB17221Entity *)oldEntity on17221EntityDiscovery:(AVB17221EntityDiscovery *)entityDiscovery;
@end
