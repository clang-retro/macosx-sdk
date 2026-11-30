/*
 * CalAlarm.h: an alarm of an event or a task.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>

/* The actions of an alarm. */
extern NSString * const CalAlarmActionDisplay;
extern NSString * const CalAlarmActionEmail;
extern NSString * const CalAlarmActionProcedure;
extern NSString * const CalAlarmActionSound;

@interface CalAlarm : NSObject <NSCopying>
{
@private
	id _reserved[8];
	void *_retro_CalAlarm_reserved[1];
}
+ (id)alarm;
- (NSString *)action;
- (void)setAction:(NSString *)action;
- (NSString *)sound;
- (void)setSound:(NSString *)sound;
- (NSString *)emailAddress;
- (void)setEmailAddress:(NSString *)emailAddress;
- (NSURL *)url;
- (void)setUrl:(NSURL *)url;
/* The time of the alarm relative to the start (events) or the due date (tasks). */
- (NSTimeInterval)relativeTrigger;
- (void)setRelativeTrigger:(NSTimeInterval)relativeTrigger;
- (NSDate *)absoluteTrigger;
- (void)setAbsoluteTrigger:(NSDate *)absoluteTrigger;
@end
