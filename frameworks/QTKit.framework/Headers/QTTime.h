/*
 * QTTime.h: the times of QTKit: a value in units of a time scale.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QuickTime/QuickTime.h>
#import <QTKit/QTKitDefines.h>

/* The bits of the flags of a QTTime. */
enum {
	kQTTimeIsIndefinite = 1 << 0
};

/* A time: timeValue / timeScale seconds. */
typedef struct {
	long long timeValue;
	long timeScale;
	long flags;
} QTTime;

/* The time 0 and the indefinite time. */
QTKIT_EXTERN const QTTime QTZeroTime;
QTKIT_EXTERN const QTTime QTIndefiniteTime;

QTKIT_EXTERN QTTime QTMakeTimeWithTimeRecord(TimeRecord timeRecord);
QTKIT_EXTERN QTTime QTMakeTimeWithTimeInterval(NSTimeInterval timeInterval);
QTKIT_EXTERN QTTime QTMakeTime(long long timeValue, long timeScale);
/* Return TIME in the time scale NEWTIMESCALE. */
QTKIT_EXTERN QTTime QTMakeTimeScaled(QTTime time, long newTimeScale);
QTKIT_EXTERN BOOL QTGetTimeRecord(QTTime time, TimeRecord *timeRecord);
QTKIT_EXTERN BOOL QTGetTimeInterval(QTTime time, NSTimeInterval *timeInterval);
QTKIT_EXTERN NSComparisonResult QTTimeCompare(QTTime time, QTTime otherTime);
QTKIT_EXTERN QTTime QTTimeIncrement(QTTime time, QTTime increment);
QTKIT_EXTERN QTTime QTTimeDecrement(QTTime time, QTTime decrement);
/* The text form of a time is "days:hours:minutes:seconds.value/scale". */
QTKIT_EXTERN NSString *QTStringFromTime(QTTime time);
QTKIT_EXTERN QTTime QTTimeFromString(NSString *string);
QTKIT_EXTERN BOOL QTTimeIsIndefinite(QTTime time);

/* Times in NSValue objects. */
@interface NSValue (NSValueQTTimeExtensions)
+ (NSValue *)valueWithQTTime:(QTTime)time;
- (QTTime)QTTimeValue;
@end

/* Times in archives. */
@interface NSCoder (NSQTTimeCoding)
- (void)encodeQTTime:(QTTime)time;
- (QTTime)decodeQTTime;
- (void)encodeQTTime:(QTTime)time forKey:(NSString *)key;
- (QTTime)decodeQTTimeForKey:(NSString *)key;
@end
