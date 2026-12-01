/*
 * NSCalendar.h: calendars and date components (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <Foundation/NSDate.h>
#include <CoreFoundation/CFCalendar.h>

@class NSDateComponents, NSLocale, NSTimeZone, NSString;

/* The units of a calendar. */
enum {
	NSEraCalendarUnit = kCFCalendarUnitEra,
	NSYearCalendarUnit = kCFCalendarUnitYear,
	NSMonthCalendarUnit = kCFCalendarUnitMonth,
	NSDayCalendarUnit = kCFCalendarUnitDay,
	NSHourCalendarUnit = kCFCalendarUnitHour,
	NSMinuteCalendarUnit = kCFCalendarUnitMinute,
	NSSecondCalendarUnit = kCFCalendarUnitSecond,
	NSWeekCalendarUnit = kCFCalendarUnitWeek,
	NSWeekdayCalendarUnit = kCFCalendarUnitWeekday,
	NSWeekdayOrdinalCalendarUnit = kCFCalendarUnitWeekdayOrdinal
};
typedef NSUInteger NSCalendarUnit;

enum {
	NSWrapCalendarComponents = kCFCalendarComponentsWrap
};

enum {
	NSUndefinedDateComponent = 0x7fffffff
};

/* A calendar: it changes dates to and from date components. */
@interface NSCalendar : NSObject <NSCopying, NSCoding>
+ (id)currentCalendar;
+ (id)autoupdatingCurrentCalendar AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initWithCalendarIdentifier:(NSString *)ident;
- (NSString *)calendarIdentifier;
- (void)setLocale:(NSLocale *)locale;
- (NSLocale *)locale;
- (void)setTimeZone:(NSTimeZone *)tz;
- (NSTimeZone *)timeZone;
- (void)setFirstWeekday:(NSUInteger)weekday;
- (NSUInteger)firstWeekday;
- (void)setMinimumDaysInFirstWeek:(NSUInteger)mdw;
- (NSUInteger)minimumDaysInFirstWeek;
- (NSRange)minimumRangeOfUnit:(NSCalendarUnit)unit;
- (NSRange)maximumRangeOfUnit:(NSCalendarUnit)unit;
- (NSRange)rangeOfUnit:(NSCalendarUnit)smaller inUnit:(NSCalendarUnit)larger forDate:(NSDate *)date;
- (NSUInteger)ordinalityOfUnit:(NSCalendarUnit)smaller inUnit:(NSCalendarUnit)larger forDate:(NSDate *)date;
- (BOOL)rangeOfUnit:(NSCalendarUnit)unit startDate:(NSDate **)datep interval:(NSTimeInterval *)tip forDate:(NSDate *)date AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDate *)dateFromComponents:(NSDateComponents *)comps;
- (NSDateComponents *)components:(NSUInteger)unitFlags fromDate:(NSDate *)date;
- (NSDate *)dateByAddingComponents:(NSDateComponents *)comps toDate:(NSDate *)date options:(NSUInteger)opts;
- (NSDateComponents *)components:(NSUInteger)unitFlags fromDate:(NSDate *)startingDate toDate:(NSDate *)resultDate options:(NSUInteger)opts;
@end

/* The parts of a date: year, month, day and the others. */
@interface NSDateComponents : NSObject <NSCopying, NSCoding>
- (NSInteger)era;
- (NSInteger)year;
- (NSInteger)month;
- (NSInteger)day;
- (NSInteger)hour;
- (NSInteger)minute;
- (NSInteger)second;
- (NSInteger)week;
- (NSInteger)weekday;
- (NSInteger)weekdayOrdinal;
- (void)setEra:(NSInteger)v;
- (void)setYear:(NSInteger)v;
- (void)setMonth:(NSInteger)v;
- (void)setDay:(NSInteger)v;
- (void)setHour:(NSInteger)v;
- (void)setMinute:(NSInteger)v;
- (void)setSecond:(NSInteger)v;
- (void)setWeek:(NSInteger)v;
- (void)setWeekday:(NSInteger)v;
- (void)setWeekdayOrdinal:(NSInteger)v;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSInteger)quarter;
- (void)setQuarter:(NSInteger)quarter;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (NSInteger)weekOfMonth;
- (NSInteger)weekOfYear;
- (NSInteger)yearForWeekOfYear;
- (NSCalendar *)calendar;
- (NSTimeZone *)timeZone;
- (void)setWeekOfMonth:(NSInteger)w;
- (void)setWeekOfYear:(NSInteger)w;
- (void)setYearForWeekOfYear:(NSInteger)yyyy;
- (void)setCalendar:(NSCalendar *)cal;
- (void)setTimeZone:(NSTimeZone *)tz;
- (NSDate *)date;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The quarter unit of a calendar. */
enum {
	NSQuarterCalendarUnit = (1UL << 11)
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The week units of a calendar, and the units for the calendar and the
 * time zone of a date components object. */
enum {
	NSWeekOfMonthCalendarUnit = (1UL << 12),
	NSWeekOfYearCalendarUnit = (1UL << 13),
	NSYearForWeekOfYearCalendarUnit = (1UL << 14),
	NSCalendarCalendarUnit = (1UL << 20),
	NSTimeZoneCalendarUnit = (1UL << 21)
};
#endif
