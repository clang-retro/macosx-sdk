/*
 * QTTimeRange.h: the time ranges of QTKit: a start time and a duration.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTTime.h>

/* A time range. */
typedef struct {
	QTTime time;
	QTTime duration;
} QTTimeRange;

QTKIT_EXTERN QTTimeRange QTMakeTimeRange(QTTime time, QTTime duration);
QTKIT_EXTERN BOOL QTTimeInTimeRange(QTTime time, QTTimeRange range);
QTKIT_EXTERN BOOL QTEqualTimeRanges(QTTimeRange range, QTTimeRange range2);
/* Return the end of RANGE: time + duration. */
QTKIT_EXTERN QTTime QTTimeRangeEnd(QTTimeRange range);
QTKIT_EXTERN QTTimeRange QTUnionTimeRange(QTTimeRange r1, QTTimeRange r2);
QTKIT_EXTERN QTTimeRange QTIntersectionTimeRange(QTTimeRange r1, QTTimeRange r2);
QTKIT_EXTERN NSString *QTStringFromTimeRange(QTTimeRange range);
QTKIT_EXTERN QTTimeRange QTTimeRangeFromString(NSString *string);

/* Time ranges in NSValue objects. */
@interface NSValue (NSValueQTTimeRangeExtensions)
+ (NSValue *)valueWithQTTimeRange:(QTTimeRange)range;
- (QTTimeRange)QTTimeRangeValue;
@end

/* Time ranges in archives. */
@interface NSCoder (NSQTTimeRangeCoding)
- (void)encodeQTTimeRange:(QTTimeRange)range;
- (QTTimeRange)decodeQTTimeRange;
- (void)encodeQTTimeRange:(QTTimeRange)range forKey:(NSString *)key;
- (QTTimeRange)decodeQTTimeRangeForKey:(NSString *)key;
@end
