/*
 * NSDatePickerCell.h: the cells of date pickers (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSActionCell.h>
#import <Foundation/NSDate.h>

@class NSCalendar, NSColor, NSDate, NSLocale, NSTimeZone;

/* The styles of a date picker. */
typedef enum {
	NSTextFieldAndStepperDatePickerStyle = 0,
	NSClockAndCalendarDatePickerStyle = 1,
	NSTextFieldDatePickerStyle = 2
} NSDatePickerStyle;

/* What the user can select: one date or a range (10.4 and later). */
typedef enum {
	NSSingleDateMode = 0,
	NSRangeDateMode = 1
} NSDatePickerMode;

/* The parts of a date that a date picker shows. */
typedef unsigned int NSDatePickerElementFlags;
enum {
	NSHourMinuteDatePickerElementFlag = 0x000c,
	NSHourMinuteSecondDatePickerElementFlag = 0x000e,
	NSTimeZoneDatePickerElementFlag = 0x0010,
	NSYearMonthDatePickerElementFlag = 0x00c0,
	NSYearMonthDayDatePickerElementFlag = 0x00e0,
	NSEraDatePickerElementFlag = 0x0100
};

/* The cell of a date picker. */
@interface NSDatePickerCell : NSActionCell {
@private
	void *_retro_NSDatePickerCell_reserved[17];
}
- (NSDatePickerStyle)datePickerStyle;
- (void)setDatePickerStyle:(NSDatePickerStyle)newStyle;
- (BOOL)drawsBackground;
- (void)setDrawsBackground:(BOOL)flag;
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)textColor;
- (void)setTextColor:(NSColor *)color;
- (NSDatePickerMode)datePickerMode;
- (void)setDatePickerMode:(NSDatePickerMode)newMode;
- (NSDatePickerElementFlags)datePickerElements;
- (void)setDatePickerElements:(NSDatePickerElementFlags)elementFlags;
- (NSCalendar *)calendar;
- (void)setCalendar:(NSCalendar *)newCalendar;
- (NSLocale *)locale;
- (void)setLocale:(NSLocale *)newLocale;
- (NSTimeZone *)timeZone;
- (void)setTimeZone:(NSTimeZone *)newTimeZone;
- (NSDate *)dateValue;
- (void)setDateValue:(NSDate *)newStartDate;
- (NSTimeInterval)timeInterval;
- (void)setTimeInterval:(NSTimeInterval)newTimeInterval;
- (NSDate *)minDate;
- (void)setMinDate:(NSDate *)date;
- (NSDate *)maxDate;
- (void)setMaxDate:(NSDate *)date;
- (id)delegate;
- (void)setDelegate:(id)anObject;
@end

/* The method that the delegate of a date picker cell can have. */
@interface NSObject (NSDatePickerCellDelegate)
- (void)datePickerCell:(NSDatePickerCell *)aDatePickerCell validateProposedDateValue:(NSDate **)proposedDateValue timeInterval:(NSTimeInterval *)proposedTimeInterval;
@end
