/*
 * NSUserDefaults.h: the preferences of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSData, NSDictionary, NSMutableDictionary, NSString, NSURL;

FOUNDATION_EXPORT NSString * const NSGlobalDomain;
FOUNDATION_EXPORT NSString * const NSArgumentDomain;
FOUNDATION_EXPORT NSString * const NSRegistrationDomain;

/* Reads and writes the defaults (preferences) of the user. */
@interface NSUserDefaults : NSObject {
@private
	void *_retro_NSUserDefaults_reserved[5];
}
+ (NSUserDefaults *)standardUserDefaults;
+ (void)resetStandardUserDefaults;
- (id)init;
- (id)initWithUser:(NSString *)username;
- (id)objectForKey:(NSString *)defaultName;
- (void)setObject:(id)value forKey:(NSString *)defaultName;
- (void)removeObjectForKey:(NSString *)defaultName;
- (NSString *)stringForKey:(NSString *)defaultName;
- (NSArray *)arrayForKey:(NSString *)defaultName;
- (NSDictionary *)dictionaryForKey:(NSString *)defaultName;
- (NSData *)dataForKey:(NSString *)defaultName;
- (NSArray *)stringArrayForKey:(NSString *)defaultName;
- (int)integerForKey:(NSString *)defaultName;
- (float)floatForKey:(NSString *)defaultName;
- (double)doubleForKey:(NSString *)defaultName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)boolForKey:(NSString *)defaultName;
- (void)setInteger:(int)value forKey:(NSString *)defaultName;
- (void)setFloat:(float)value forKey:(NSString *)defaultName;
- (void)setDouble:(double)value forKey:(NSString *)defaultName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setBool:(BOOL)value forKey:(NSString *)defaultName;
- (void)registerDefaults:(NSDictionary *)registrationDictionary;
- (void)addSuiteNamed:(NSString *)suiteName;
- (void)removeSuiteNamed:(NSString *)suiteName;
- (NSDictionary *)dictionaryRepresentation;
- (NSArray *)volatileDomainNames;
- (NSDictionary *)volatileDomainForName:(NSString *)domainName;
- (void)setVolatileDomain:(NSDictionary *)domain forName:(NSString *)domainName;
- (void)removeVolatileDomainForName:(NSString *)domainName;
- (NSArray *)persistentDomainNames;
- (NSDictionary *)persistentDomainForName:(NSString *)domainName;
- (void)setPersistentDomain:(NSDictionary *)domain forName:(NSString *)domainName;
- (void)removePersistentDomainForName:(NSString *)domainName;
- (BOOL)synchronize;
- (BOOL)objectIsForcedForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (BOOL)objectIsForcedForKey:(NSString *)key inDomain:(NSString *)domain AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSURL *)URLForKey:(NSString *)key;
- (void)setURL:(NSURL *)url forKey:(NSString *)key;
#endif
@end

FOUNDATION_EXPORT NSString * const NSUserDefaultsDidChangeNotification;

/* The keys of the old date and number defaults. Use NSLocale instead. */
FOUNDATION_EXPORT NSString * const NSWeekDayNameArray;
FOUNDATION_EXPORT NSString * const NSShortWeekDayNameArray;
FOUNDATION_EXPORT NSString * const NSMonthNameArray;
FOUNDATION_EXPORT NSString * const NSShortMonthNameArray;
FOUNDATION_EXPORT NSString * const NSTimeFormatString;
FOUNDATION_EXPORT NSString * const NSDateFormatString;
FOUNDATION_EXPORT NSString * const NSTimeDateFormatString;
FOUNDATION_EXPORT NSString * const NSShortTimeDateFormatString;
FOUNDATION_EXPORT NSString * const NSCurrencySymbol;
FOUNDATION_EXPORT NSString * const NSDecimalSeparator;
FOUNDATION_EXPORT NSString * const NSThousandsSeparator;
FOUNDATION_EXPORT NSString * const NSDecimalDigits;
FOUNDATION_EXPORT NSString * const NSAMPMDesignation;
FOUNDATION_EXPORT NSString * const NSHourNameDesignations;
FOUNDATION_EXPORT NSString * const NSYearMonthWeekDesignations;
FOUNDATION_EXPORT NSString * const NSEarlierTimeDesignations;
FOUNDATION_EXPORT NSString * const NSLaterTimeDesignations;
FOUNDATION_EXPORT NSString * const NSThisDayDesignations;
FOUNDATION_EXPORT NSString * const NSNextDayDesignations;
FOUNDATION_EXPORT NSString * const NSNextNextDayDesignations;
FOUNDATION_EXPORT NSString * const NSPriorDayDesignations;
FOUNDATION_EXPORT NSString * const NSDateTimeOrdering;
FOUNDATION_EXPORT NSString * const NSInternationalCurrencyString;
FOUNDATION_EXPORT NSString * const NSShortDateFormatString;
FOUNDATION_EXPORT NSString * const NSPositiveCurrencyFormatString;
FOUNDATION_EXPORT NSString * const NSNegativeCurrencyFormatString;
