/*
 * IMService.h: the instant message services (AIM, Bonjour, Jabber) and the status of the user and of the buddies (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Instant Message documentation.
 */
#import <Foundation/Foundation.h>

@class ABPerson;

/* The notifications. Get them from [IMService notificationCenter]. */
extern NSString * const IMServiceStatusChangedNotification;
extern NSString * const IMMyStatusChangedNotification;
extern NSString * const IMPersonStatusChangedNotification;
extern NSString * const IMPersonInfoChangedNotification;
extern NSString * const IMStatusImagesChangedAppearanceNotification;

/* The keys of the information dictionary of a buddy. */
extern NSString * const IMPersonServiceNameKey;
extern NSString * const IMPersonScreenNameKey;
extern NSString * const IMPersonStatusKey;
extern NSString * const IMPersonStatusMessageKey;
extern NSString * const IMPersonIdleSinceKey;
extern NSString * const IMPersonFirstNameKey;
extern NSString * const IMPersonLastNameKey;
extern NSString * const IMPersonEmailKey;
extern NSString * const IMPersonPictureDataKey;
extern NSString * const IMPersonCapabilitiesKey;
extern NSString * const IMPersonAVBusyKey;

/* The capabilities of a buddy (values of IMPersonCapabilitiesKey). */
extern NSString * const IMCapabilityText;
extern NSString * const IMCapabilityDirectIM;
extern NSString * const IMCapabilityFileTransfer;
extern NSString * const IMCapabilityFileSharing;
extern NSString * const IMCapabilityAudioConference;
extern NSString * const IMCapabilityVideoConference;

/* The status of a service. */
typedef enum {
	IMServiceStatusLoggedOut,
	IMServiceStatusDisconnected,
	IMServiceStatusLoggingOut,
	IMServiceStatusLoggingIn,
	IMServiceStatusLoggedIn
} IMServiceStatus;

/* The status of a person. */
typedef enum {
	IMPersonStatusUnknown,
	IMPersonStatusOffline,
	IMPersonStatusIdle,
	IMPersonStatusAway,
	IMPersonStatusAvailable,
	IMPersonStatusNoStatus	/* Mac OS X 10.5 and later. */
} IMPersonStatus;

@interface IMService : NSObject
+ (NSArray *)allServices;
+ (IMService *)serviceWithName:(NSString *)name;
+ (NSNotificationCenter *)notificationCenter;
+ (IMPersonStatus)myStatus;
+ (NSString *)imageNameForStatus:(IMPersonStatus)status;
+ (NSURL *)imageURLForStatus:(IMPersonStatus)status;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (NSTimeInterval)myIdleTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (NSString *)name;
- (NSString *)localizedName;
- (NSString *)localizedShortName;
- (IMServiceStatus)status;
- (NSDictionary *)infoForScreenName:(NSString *)screenName;
- (NSArray *)infoForAllScreenNames;
- (NSArray *)peopleWithScreenName:(NSString *)screenName;
- (NSArray *)screenNamesForPerson:(ABPerson *)person;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSArray *)infoForPreferredScreenNames AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Compare the status of two people, for sorting (Mac OS X 10.5 and later). */
extern NSComparisonResult IMComparePersonStatus(IMPersonStatus person, IMPersonStatus otherPerson) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
