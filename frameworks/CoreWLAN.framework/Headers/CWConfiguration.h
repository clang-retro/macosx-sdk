/*
 * CWConfiguration.h: the configuration of a Wi-Fi interface: the
 * preferred networks and the settings that need an administrator.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_CONFIGURATION_H_
#define _CORE_WLAN_CONFIGURATION_H_

#import <Foundation/Foundation.h>
#import <CoreWLAN/CWGlobals.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class CWNetworkProfile;

/* The configuration of an interface. */
@interface CWConfiguration : NSObject <NSCopying, NSMutableCopying, NSCoding>
{
@private
	id _retro_CWConfiguration_reserved[1];
}
/* The preferred networks, in their order (CWNetworkProfile objects). */
@property(readonly, copy) NSOrderedSet *networkProfiles;
/* Tell if an administrator must allow a change of network, a change
 * of the power state, or an IBSS network. */
@property(readonly, assign) BOOL requireAdministratorForAssociation;
@property(readonly, assign) BOOL requireAdministratorForPower;
@property(readonly, assign) BOOL requireAdministratorForIBSSMode;
/* Tell if the system remembers the networks that the user joins. */
@property(readonly, assign) BOOL rememberJoinedNetworks;

/* Make an empty configuration. */
+ (id)configuration;
/* Initialize an empty configuration. */
- (id)init;
/* Make a configuration with the settings of CONFIGURATION. */
+ (id)configurationWithConfiguration:(CWConfiguration *)configuration;
/* Initialize a configuration with the settings of CONFIGURATION. */
- (id)initWithConfiguration:(CWConfiguration *)configuration;
/* Tell if the configuration is equal to CONFIGURATION. */
- (BOOL)isEqualToConfiguration:(CWConfiguration *)configuration;
@end

/* The properties of Core WLAN 1.0 (deprecated). */
@interface CWConfiguration (Deprecated)
#else
/* The configuration of an interface. */
@interface CWConfiguration : NSObject <NSCopying, NSCoding>
/* Make an empty configuration. */
+ (CWConfiguration *)configuration;
/* Initialize an empty configuration. */
- (CWConfiguration *)init;
/* Tell if the configuration is equal to CONFIGURATION. */
- (BOOL)isEqualToConfiguration:(CWConfiguration *)configuration;
#endif
/* The remembered networks (CWWirelessProfile objects). */
@property(copy) NSSet *rememberedNetworks;
/* The preferred networks, in their order (CWWirelessProfile objects). */
@property(copy) NSArray *preferredNetworks;
/* Tell if the system remembers the networks that the user joins. */
@property BOOL alwaysRememberNetworks;
/* Tell if the interface disconnects when the user logs out. */
@property BOOL disconnectOnLogout;
/* Tell if an administrator must allow a change of network, an IBSS
 * network, or a change of the power state. */
@property BOOL requireAdminForNetworkChange;
@property BOOL requireAdminForIBSSCreation;
@property BOOL requireAdminForPowerChange;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A configuration that can change. */
@interface CWMutableConfiguration : CWConfiguration
/* The preferred networks, in their order (CWNetworkProfile objects). */
@property(copy) NSOrderedSet *networkProfiles;
/* Tell if an administrator must allow a change of network, a change
 * of the power state, or an IBSS network. */
@property(assign) BOOL requireAdministratorForAssociation;
@property(assign) BOOL requireAdministratorForPower;
@property(assign) BOOL requireAdministratorForIBSSMode;
/* Tell if the system remembers the networks that the user joins. */
@property(assign) BOOL rememberJoinedNetworks;
@end
#endif

#endif /* _CORE_WLAN_CONFIGURATION_H_ */
