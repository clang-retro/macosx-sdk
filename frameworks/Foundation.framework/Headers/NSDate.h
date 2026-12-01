/*
 * NSDate.h: points in time, counted in seconds from 1 January 2001 GMT.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>

@class NSString;

/* A number of seconds. */
typedef double NSTimeInterval;

/* The seconds from 1 January 1970 to 1 January 2001. */
#define NSTimeIntervalSince1970 978307200.0

/* One point in time. */
@interface NSDate : NSObject <NSCopying, NSCoding>
- (NSTimeInterval)timeIntervalSinceReferenceDate;
@end

@interface NSDate (NSExtendedDate)
- (NSTimeInterval)timeIntervalSinceDate:(NSDate *)anotherDate;
- (NSTimeInterval)timeIntervalSinceNow;
- (NSTimeInterval)timeIntervalSince1970;
- (id)addTimeInterval:(NSTimeInterval)seconds;
- (NSDate *)earlierDate:(NSDate *)anotherDate;
- (NSDate *)laterDate:(NSDate *)anotherDate;
- (NSComparisonResult)compare:(NSDate *)other;
- (NSString *)description;
- (BOOL)isEqualToDate:(NSDate *)otherDate;
+ (NSTimeInterval)timeIntervalSinceReferenceDate;
@end

@interface NSDate (NSDateCreation)
+ (id)date;
+ (id)dateWithTimeIntervalSinceNow:(NSTimeInterval)secs;
+ (id)dateWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secs;
+ (id)dateWithTimeIntervalSince1970:(NSTimeInterval)secs;
+ (id)distantFuture;
+ (id)distantPast;
- (id)init;
- (id)initWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secsToBeAdded;
- (id)initWithTimeInterval:(NSTimeInterval)secsToBeAdded sinceDate:(NSDate *)anotherDate;
- (id)initWithTimeIntervalSinceNow:(NSTimeInterval)secsToBeAddedToNow;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)dateWithTimeInterval:(NSTimeInterval)timeInterval sinceDate:(NSDate *)date;
- (id)dateByAddingTimeInterval:(NSTimeInterval)ti;
- (id)initWithTimeIntervalSince1970:(NSTimeInterval)ti;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The system posts this notification when the clock of the system changes. */
FOUNDATION_EXPORT NSString * const NSSystemClockDidChangeNotification;
#endif
