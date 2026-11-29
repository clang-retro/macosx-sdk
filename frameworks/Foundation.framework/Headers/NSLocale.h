/*
 * NSLocale.h: locales (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFLocale.h>

@class NSArray, NSDictionary, NSString;

/* The language, the region and the conventions of a user. */
@interface NSLocale : NSObject <NSCopying, NSCoding>
- (id)objectForKey:(id)key;
- (NSString *)displayNameForKey:(id)key value:(id)value;
@end

@interface NSLocale (NSExtendedLocale)
- (NSString *)localeIdentifier;
@end

@interface NSLocale (NSLocaleCreation)
+ (id)systemLocale;
+ (id)currentLocale;
+ (id)autoupdatingCurrentLocale AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initWithLocaleIdentifier:(NSString *)string;
@end

@interface NSLocale (NSLocaleGeneralInfo)
+ (NSArray *)availableLocaleIdentifiers;
+ (NSArray *)ISOLanguageCodes;
+ (NSArray *)ISOCountryCodes;
+ (NSArray *)ISOCurrencyCodes;
+ (NSArray *)commonISOCurrencyCodes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSArray *)preferredLanguages AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSDictionary *)componentsFromLocaleIdentifier:(NSString *)string;
+ (NSString *)localeIdentifierFromComponents:(NSDictionary *)dict;
+ (NSString *)canonicalLocaleIdentifierFromString:(NSString *)string;
@end

FOUNDATION_EXPORT NSString * const NSCurrentLocaleDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

FOUNDATION_EXPORT NSString * const NSLocaleIdentifier;
FOUNDATION_EXPORT NSString * const NSLocaleLanguageCode;
FOUNDATION_EXPORT NSString * const NSLocaleCountryCode;
FOUNDATION_EXPORT NSString * const NSLocaleScriptCode;
FOUNDATION_EXPORT NSString * const NSLocaleVariantCode;
FOUNDATION_EXPORT NSString * const NSLocaleExemplarCharacterSet;
FOUNDATION_EXPORT NSString * const NSLocaleCalendar;
FOUNDATION_EXPORT NSString * const NSLocaleCollationIdentifier;
FOUNDATION_EXPORT NSString * const NSLocaleUsesMetricSystem;
FOUNDATION_EXPORT NSString * const NSLocaleMeasurementSystem;
FOUNDATION_EXPORT NSString * const NSLocaleDecimalSeparator;
FOUNDATION_EXPORT NSString * const NSLocaleGroupingSeparator;
FOUNDATION_EXPORT NSString * const NSLocaleCurrencySymbol;
FOUNDATION_EXPORT NSString * const NSLocaleCurrencyCode;

FOUNDATION_EXPORT NSString * const NSGregorianCalendar;
FOUNDATION_EXPORT NSString * const NSBuddhistCalendar;
FOUNDATION_EXPORT NSString * const NSChineseCalendar;
FOUNDATION_EXPORT NSString * const NSHebrewCalendar;
FOUNDATION_EXPORT NSString * const NSIslamicCalendar;
FOUNDATION_EXPORT NSString * const NSIslamicCivilCalendar;
FOUNDATION_EXPORT NSString * const NSJapaneseCalendar;
