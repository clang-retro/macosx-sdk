/*
 * NSTimeZone.h: time zones.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSString, NSArray, NSDictionary, NSData, NSLocale;

/* The styles of the localized names of a time zone. 10.5 and later. */
enum {
	NSTimeZoneNameStyleStandard,
	NSTimeZoneNameStyleShortStandard,
	NSTimeZoneNameStyleDaylightSaving,
	NSTimeZoneNameStyleShortDaylightSaving
};
typedef NSInteger NSTimeZoneNameStyle;

/* A time zone: the offset from GMT and the names of a region. */
@interface NSTimeZone : NSObject <NSCopying, NSCoding>
- (NSString *)name;
- (NSData *)data;
- (NSInteger)secondsFromGMTForDate:(NSDate *)aDate;
- (NSString *)abbreviationForDate:(NSDate *)aDate;
- (BOOL)isDaylightSavingTimeForDate:(NSDate *)aDate;
- (NSTimeInterval)daylightSavingTimeOffsetForDate:(NSDate *)aDate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDate *)nextDaylightSavingTimeTransitionAfterDate:(NSDate *)aDate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

@interface NSTimeZone (NSExtendedTimeZone)
+ (NSTimeZone *)systemTimeZone;
+ (void)resetSystemTimeZone;
+ (NSTimeZone *)defaultTimeZone;
+ (void)setDefaultTimeZone:(NSTimeZone *)aTimeZone;
+ (NSTimeZone *)localTimeZone;
+ (NSArray *)knownTimeZoneNames;
+ (NSDictionary *)abbreviationDictionary;
- (NSInteger)secondsFromGMT;
- (NSString *)abbreviation;
- (BOOL)isDaylightSavingTime;
- (NSTimeInterval)daylightSavingTimeOffset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDate *)nextDaylightSavingTimeTransition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)description;
- (BOOL)isEqualToTimeZone:(NSTimeZone *)aTimeZone;
- (NSString *)localizedName:(NSTimeZoneNameStyle)style locale:(NSLocale *)locale AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

@interface NSTimeZone (NSTimeZoneCreation)
+ (id)timeZoneWithName:(NSString *)tzName;
+ (id)timeZoneWithName:(NSString *)tzName data:(NSData *)aData;
- (id)initWithName:(NSString *)tzName;
- (id)initWithName:(NSString *)tzName data:(NSData *)aData;
+ (id)timeZoneForSecondsFromGMT:(NSInteger)seconds;
+ (id)timeZoneWithAbbreviation:(NSString *)abbreviation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (void)setAbbreviationDictionary:(NSDictionary *)dict;
+ (NSString *)timeZoneDataVersion;
#endif
@end

FOUNDATION_EXPORT NSString * const NSSystemTimeZoneDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The generic names of a time zone, for example "Pacific Time". */
enum {
	NSTimeZoneNameStyleGeneric = 4,
	NSTimeZoneNameStyleShortGeneric = 5
};
#endif
