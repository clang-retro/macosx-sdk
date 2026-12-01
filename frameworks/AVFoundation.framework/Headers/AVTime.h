/*
 * AVTime.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@interface NSCoder (AVTimeCoding)


/* Decode CM time for key. */
- (CMTime)decodeCMTimeForKey:(NSString *)key;

/* Decode CM time mapping for key. */
- (CMTimeMapping)decodeCMTimeMappingForKey:(NSString *)key;

/* Decode CM time range for key. */
- (CMTimeRange)decodeCMTimeRangeForKey:(NSString *)key;

/* Encode CM time for key. */
- (void)encodeCMTime:(CMTime)encodeCMTime forKey:(NSString *)forKey;

/* Encode CM time mapping for key. */
- (void)encodeCMTimeMapping:(CMTimeMapping)encodeCMTimeMapping forKey:(NSString *)forKey;

/* Encode CM time range for key. */
- (void)encodeCMTimeRange:(CMTimeRange)encodeCMTimeRange forKey:(NSString *)forKey;

@end

@interface NSValue (NSValueAVFoundationExtensions)


/* Make a new value with CM time. */
+ (NSValue *)valueWithCMTime:(CMTime)cMTime;

/* Make a new value with CM time mapping. */
+ (NSValue *)valueWithCMTimeMapping:(CMTimeMapping)cMTimeMapping;

/* Make a new value with CM time range. */
+ (NSValue *)valueWithCMTimeRange:(CMTimeRange)cMTimeRange;

/* CM time mapping value. */
- (CMTimeMapping)CMTimeMappingValue;

/* CM time range value. */
- (CMTimeRange)CMTimeRangeValue;

/* CM time value. */
- (CMTime)CMTimeValue;

@end
