/*
 * NSLocale.h: locales (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFLocale.h>

@class NSArray, NSDictionary, NSString;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The directions in which the characters and the lines of a language go. */
enum {
	NSLocaleLanguageDirectionUnknown = 0,
	NSLocaleLanguageDirectionLeftToRight = 1,
	NSLocaleLanguageDirectionRightToLeft = 2,
	NSLocaleLanguageDirectionTopToBottom = 3,
	NSLocaleLanguageDirectionBottomToTop = 4
};
typedef NSUInteger NSLocaleLanguageDirection;
#endif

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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSString *)canonicalLanguageIdentifierFromString:(NSString *)string;
+ (NSString *)localeIdentifierFromWindowsLocaleCode:(uint32_t)windowsLocaleCode;
+ (uint32_t)windowsLocaleCodeFromLocaleIdentifier:(NSString *)string;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSLocaleLanguageDirection)characterDirectionForLanguage:(NSString *)language;
+ (NSLocaleLanguageDirection)lineDirectionForLanguage:(NSString *)language;
#endif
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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

FOUNDATION_EXPORT NSString * const NSLocaleCollatorIdentifier;
FOUNDATION_EXPORT NSString * const NSLocaleQuotationBeginDelimiterKey;
FOUNDATION_EXPORT NSString * const NSLocaleQuotationEndDelimiterKey;
FOUNDATION_EXPORT NSString * const NSLocaleAlternateQuotationBeginDelimiterKey;
FOUNDATION_EXPORT NSString * const NSLocaleAlternateQuotationEndDelimiterKey;
FOUNDATION_EXPORT NSString * const NSRepublicOfChinaCalendar;
FOUNDATION_EXPORT NSString * const NSPersianCalendar;
FOUNDATION_EXPORT NSString * const NSIndianCalendar;
FOUNDATION_EXPORT NSString * const NSISO8601Calendar;
#endif
