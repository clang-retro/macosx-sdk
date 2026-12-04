/*
 * CalCalendar.h: a calendar of iCal.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>

@class NSColor;

/* The types of calendars. */
extern NSString * const CalCalendarTypeBirthday;
extern NSString * const CalCalendarTypeCalDAV;
extern NSString * const CalCalendarTypeLocal;
extern NSString * const CalCalendarTypeSubscription;
extern NSString * const CalCalendarTypeIMAP;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern NSString * const CalCalendarTypeExchange;
#endif

@interface CalCalendar : NSObject <NSCopying>
{
@private
	id _reserved1;
	id _reserved2;
	id _reserved3;
	id _reserved4;
	id _reserved5;
	id _reserved6;
	BOOL _reserved7;
	void *_retro_CalCalendar_reserved[2];
}
/* Make a new local calendar. Save it with -[CalCalendarStore saveCalendar:error:]. */
+ (id)calendar;
- (NSColor *)color;
- (void)setColor:(NSColor *)color;
- (NSString *)notes;
- (void)setNotes:(NSString *)notes;
- (NSString *)title;
- (void)setTitle:(NSString *)title;
- (NSString *)type;
- (NSString *)uid;
- (BOOL)isEditable;
@end
