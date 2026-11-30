/*
 * CalAttendee.h: an attendee of an event.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>

/* The status of an attendee. */
extern NSString * const CalAttendeeStatusNeedsAction;
extern NSString * const CalAttendeeStatusAccepted;
extern NSString * const CalAttendeeStatusDeclined;
extern NSString * const CalAttendeeStatusTentative;

@interface CalAttendee : NSObject
{
@private
	id _reserved1;
	id _reserved2;
	id _reserved3;
	void *_retro_CalAttendee_reserved[2];
}
- (NSURL *)address;
- (NSString *)commonName;
- (NSString *)status;
@end
