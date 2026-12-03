/*
 * CW8021XProfile.h: an 802.1X profile of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_8021X_PROFILE_H_
#define _CORE_WLAN_8021X_PROFILE_H_

#import <Foundation/Foundation.h>
#import <AvailabilityMacros.h>

/* The 802.1X settings of a network: its name, its SSID and the
 * credentials of the user. */
@interface CW8021XProfile : NSObject <NSCopying, NSCoding>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
{
@private
	id _retro_CW8021XProfile_reserved[1];
}
#endif
/* The name that the user gave the profile. */
@property(copy) NSString *userDefinedName;
/* The SSID of the network. */
@property(copy) NSString *ssid;
/* The user name and the password. */
@property(copy) NSString *username;
@property(copy) NSString *password;
/* Tell if the system always asks the user for the password. */
@property BOOL alwaysPromptForPassword;

/* Make an empty profile. */
+ (CW8021XProfile *)profile;
/* Give the 802.1X profiles of the user. */
+ (NSArray *)allUser8021XProfiles;
/* Initialize an empty profile. */
- (CW8021XProfile *)init;
/* Tell if the profile is equal to PROFILE. */
- (BOOL)isEqualToProfile:(CW8021XProfile *)profile;
@end

#endif /* _CORE_WLAN_8021X_PROFILE_H_ */
