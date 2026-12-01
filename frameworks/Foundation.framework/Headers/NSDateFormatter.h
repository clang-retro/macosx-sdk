/*
 * NSDateFormatter.h: change dates to and from strings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSFormatter.h>
#include <CoreFoundation/CFDateFormatter.h>

@class NSLocale, NSDate, NSCalendar, NSTimeZone, NSError, NSArray, NSMutableDictionary;

/* The styles of a date formatter of 10.4 behavior. */
enum {
	NSDateFormatterNoStyle = kCFDateFormatterNoStyle,
	NSDateFormatterShortStyle = kCFDateFormatterShortStyle,
	NSDateFormatterMediumStyle = kCFDateFormatterMediumStyle,
	NSDateFormatterLongStyle = kCFDateFormatterLongStyle,
	NSDateFormatterFullStyle = kCFDateFormatterFullStyle
};
typedef NSUInteger NSDateFormatterStyle;

/* The behavior of a date formatter. 10.4 and later. */
enum {
	NSDateFormatterBehaviorDefault = 0,
	NSDateFormatterBehavior10_0 = 1000,
	NSDateFormatterBehavior10_4 = 1040
};
typedef NSUInteger NSDateFormatterBehavior;

/* Changes dates to strings and strings to dates. */
@interface NSDateFormatter : NSFormatter {
@private
	void *_retro_reserved[3];
}
- (BOOL)getObjectValue:(id *)obj forString:(NSString *)string range:(NSRange *)rangep error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)stringFromDate:(NSDate *)date AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDate *)dateFromString:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)dateFormat;
- (NSDateFormatterStyle)dateStyle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDateStyle:(NSDateFormatterStyle)style AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDateFormatterStyle)timeStyle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTimeStyle:(NSDateFormatterStyle)style AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSLocale *)locale AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setLocale:(NSLocale *)locale AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)generatesCalendarDates AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setGeneratesCalendarDates:(BOOL)b AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDateFormatterBehavior)formatterBehavior AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setFormatterBehavior:(NSDateFormatterBehavior)behavior AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSDateFormatterBehavior)defaultFormatterBehavior AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (void)setDefaultFormatterBehavior:(NSDateFormatterBehavior)behavior AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDateFormat:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSTimeZone *)timeZone AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTimeZone:(NSTimeZone *)tz AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSCalendar *)calendar AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setCalendar:(NSCalendar *)calendar AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)isLenient AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setLenient:(BOOL)b AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDate *)twoDigitStartDate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTwoDigitStartDate:(NSDate *)date AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDate *)defaultDate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDefaultDate:(NSDate *)date AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)eraSymbols AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setEraSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)monthSymbols AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setMonthSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)shortMonthSymbols AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setShortMonthSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)weekdaySymbols AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setWeekdaySymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)shortWeekdaySymbols AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setShortWeekdaySymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)AMSymbol AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setAMSymbol:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)PMSymbol AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setPMSymbol:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)longEraSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setLongEraSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)veryShortMonthSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVeryShortMonthSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)standaloneMonthSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setStandaloneMonthSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)shortStandaloneMonthSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setShortStandaloneMonthSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)veryShortStandaloneMonthSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVeryShortStandaloneMonthSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)veryShortWeekdaySymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVeryShortWeekdaySymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)standaloneWeekdaySymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setStandaloneWeekdaySymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)shortStandaloneWeekdaySymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setShortStandaloneWeekdaySymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)veryShortStandaloneWeekdaySymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVeryShortStandaloneWeekdaySymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)quarterSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setQuarterSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)shortQuarterSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setShortQuarterSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)standaloneQuarterSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setStandaloneQuarterSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)shortStandaloneQuarterSymbols AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setShortStandaloneQuarterSymbols:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDate *)gregorianStartDate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setGregorianStartDate:(NSDate *)date AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* The methods of the 10.0 behavior. */
@interface NSDateFormatter (NSDateFormatterCompatibility)
- (id)initWithDateFormat:(NSString *)format allowNaturalLanguage:(BOOL)flag;
- (BOOL)allowsNaturalLanguage;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)init;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSString *)dateFormatFromTemplate:(NSString *)tmplate options:(NSUInteger)opts locale:(NSLocale *)locale;
+ (NSString *)localizedStringFromDate:(NSDate *)date dateStyle:(NSDateFormatterStyle)dateStyle timeStyle:(NSDateFormatterStyle)timeStyle;
- (BOOL)doesRelativeDateFormatting;
- (void)setDoesRelativeDateFormatting:(BOOL)flag;
#endif
@end
