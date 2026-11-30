/*
 * CalTask.h: a task (a to-do item) of a calendar.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Calendar Store documentation.
 */
#import <Foundation/Foundation.h>
#import <CalendarStore/CalCalendarItem.h>

/* The priority of a task. */
enum {
	CalPriorityNone = 0,
	CalPriorityHigh = 1,
	CalPriorityMedium = 5,
	CalPriorityLow = 9
};
typedef NSUInteger CalPriority;

@interface CalTask : CalCalendarItem
{
	void *_retro_CalTask_reserved[3];
}
+ (id)task;
- (NSDate *)dueDate;
- (void)setDueDate:(NSDate *)dueDate;
- (BOOL)isCompleted;
- (void)setIsCompleted:(BOOL)isCompleted;
- (NSDate *)completedDate;
- (void)setCompletedDate:(NSDate *)completedDate;
- (CalPriority)priority;
- (void)setPriority:(CalPriority)priority;
@end
