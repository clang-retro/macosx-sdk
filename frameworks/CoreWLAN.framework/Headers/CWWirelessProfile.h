/*
 * CWWirelessProfile.h: the settings of a remembered network (Core
 * WLAN 1.0, deprecated in Mac OS X 10.7).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_WIRELESS_PROFILE_H_
#define _CORE_WLAN_WIRELESS_PROFILE_H_

#import <Foundation/Foundation.h>
#import <CoreWLAN/CWGlobals.h>

@class CW8021XProfile;

/* The settings of a remembered network. */
@interface CWWirelessProfile : NSObject <NSCopying, NSCoding>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
{
@private
	id _retro_CWWirelessProfile_reserved[1];
}
#endif
/* The SSID of the network. */
@property(copy) NSString *ssid;
/* The security mode (a CWSecurityMode value). */
@property(retain) NSNumber *securityMode;
/* The passphrase of the network. */
@property(copy) NSString *passphrase;
/* The 802.1X profile of the network. */
@property(retain) CW8021XProfile *user8021XProfile;

/* Make an empty profile. */
+ (CWWirelessProfile *)profile;
/* Initialize an empty profile. */
- (CWWirelessProfile *)init;
/* Tell if the profile is equal to PROFILE. */
- (BOOL)isEqualToProfile:(CWWirelessProfile *)profile;
@end

#endif /* _CORE_WLAN_WIRELESS_PROFILE_H_ */
