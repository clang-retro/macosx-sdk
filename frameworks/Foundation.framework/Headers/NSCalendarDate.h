/*
 * NSCalendarDate.h: dates with a calendar format and a time zone.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSDate.h>

@class NSString, NSArray, NSTimeZone;

/* A date in the Gregorian calendar, with a format and a time zone. */
@interface NSCalendarDate : NSDate {
@private
	NSUInteger _retro_refCount;
	NSTimeInterval _retro_timeIntervalSinceReferenceDate;
	void *_retro_timeZone;
	void *_retro_formatString;
	void *_retro_reserved;
}
+ (id)calendarDate;
+ (id)dateWithString:(NSString *)description calendarFormat:(NSString *)format locale:(id)locale;
+ (id)dateWithString:(NSString *)description calendarFormat:(NSString *)format;
+ (id)dateWithYear:(NSInteger)year month:(NSUInteger)month day:(NSUInteger)day hour:(NSUInteger)hour minute:(NSUInteger)minute second:(NSUInteger)second timeZone:(NSTimeZone *)aTimeZone;
- (NSCalendarDate *)dateByAddingYears:(NSInteger)year months:(NSInteger)month days:(NSInteger)day hours:(NSInteger)hour minutes:(NSInteger)minute seconds:(NSInteger)second;
- (NSInteger)dayOfCommonEra;
- (NSInteger)dayOfMonth;
- (NSInteger)dayOfWeek;
- (NSInteger)dayOfYear;
- (NSInteger)hourOfDay;
- (NSInteger)minuteOfHour;
- (NSInteger)monthOfYear;
- (NSInteger)secondOfMinute;
- (NSInteger)yearOfCommonEra;
- (NSString *)calendarFormat;
- (NSString *)descriptionWithCalendarFormat:(NSString *)format locale:(id)locale;
- (NSString *)descriptionWithCalendarFormat:(NSString *)format;
- (NSString *)descriptionWithLocale:(id)locale;
- (NSTimeZone *)timeZone;
- (id)initWithString:(NSString *)description calendarFormat:(NSString *)format locale:(id)locale;
- (id)initWithString:(NSString *)description calendarFormat:(NSString *)format;
- (id)initWithString:(NSString *)description;
- (id)initWithYear:(NSInteger)year month:(NSUInteger)month day:(NSUInteger)day hour:(NSUInteger)hour minute:(NSUInteger)minute second:(NSUInteger)second timeZone:(NSTimeZone *)aTimeZone;
- (void)setCalendarFormat:(NSString *)format;
- (void)setTimeZone:(NSTimeZone *)aTimeZone;
- (void)years:(NSInteger *)yp months:(NSInteger *)mop days:(NSInteger *)dp hours:(NSInteger *)hp minutes:(NSInteger *)mip seconds:(NSInteger *)sp sinceDate:(NSCalendarDate *)date;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)description;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
/* Dates from the words of a natural language, for example "next Tuesday". */
@interface NSDate (NSNaturalLangage)
+ (id)dateWithNaturalLanguageString:(NSString *)string locale:(id)locale;
+ (id)dateWithNaturalLanguageString:(NSString *)string;
@end
#endif

@interface NSDate (NSCalendarDateExtras)
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)dateWithNaturalLanguageString:(NSString *)string locale:(id)locale;
+ (id)dateWithNaturalLanguageString:(NSString *)string;
#endif
+ (id)dateWithString:(NSString *)aString;
- (NSCalendarDate *)dateWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone;
- (NSString *)descriptionWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone locale:(id)locale;
- (id)initWithString:(NSString *)description;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)descriptionWithLocale:(id)locale;
#endif
@end
