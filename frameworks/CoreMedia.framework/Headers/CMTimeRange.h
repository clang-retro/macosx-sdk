/*
 * CMTimeRange.h: a range of time (a start and a duration), and the
 * mapping of one range to another.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMTIMERANGE_H
#define CMTIMERANGE_H

#include <CoreMedia/CMTime.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* A range of time: from start to start + duration. */
typedef struct {
	CMTime start;
	CMTime duration;
} CMTimeRange;

/* The empty range at time 0, and the invalid range. */
CM_EXPORT const CMTimeRange kCMTimeRangeZero CM_AVAILABLE_10_7;
CM_EXPORT const CMTimeRange kCMTimeRangeInvalid CM_AVAILABLE_10_7;

/* The tests of a range. */
#define CMTIMERANGE_IS_VALID(range) \
	((Boolean)(CMTIME_IS_VALID(range.start) && CMTIME_IS_VALID(range.duration) && \
	           (range.duration.epoch == 0) && (range.duration.value >= 0)))
#define CMTIMERANGE_IS_INVALID(range) (! CMTIMERANGE_IS_VALID(range))
#define CMTIMERANGE_IS_INDEFINITE(range) \
	((Boolean)(CMTIMERANGE_IS_VALID(range) && (CMTIME_IS_INDEFINITE(range.start) || \
	                                           CMTIME_IS_INDEFINITE(range.duration))))
#define CMTIMERANGE_IS_EMPTY(range) \
	((Boolean)(CMTIMERANGE_IS_VALID(range) && (CMTIME_COMPARE_INLINE(range.duration, ==, kCMTimeZero))))

/* Return the range from START with the length DURATION. */
CM_EXPORT CMTimeRange CMTimeRangeMake(CMTime start, CMTime duration) CM_AVAILABLE_10_7;
/* Return the smallest range that holds RANGE1 and RANGE2. */
CM_EXPORT CMTimeRange CMTimeRangeGetUnion(CMTimeRange range1, CMTimeRange range2) CM_AVAILABLE_10_7;
/* Return the range that RANGE1 and RANGE2 both hold. */
CM_EXPORT CMTimeRange CMTimeRangeGetIntersection(CMTimeRange range1, CMTimeRange range2) CM_AVAILABLE_10_7;
/* Return true when RANGE1 and RANGE2 are the same. */
CM_EXPORT Boolean CMTimeRangeEqual(CMTimeRange range1, CMTimeRange range2) CM_AVAILABLE_10_7;
/* Return true when RANGE holds TIME. */
CM_EXPORT Boolean CMTimeRangeContainsTime(CMTimeRange range, CMTime time) CM_AVAILABLE_10_7;
/* Return true when RANGE1 holds all of RANGE2. */
CM_EXPORT Boolean CMTimeRangeContainsTimeRange(CMTimeRange range1, CMTimeRange range2) CM_AVAILABLE_10_7;
/* Return the end of RANGE (start + duration). */
CM_EXPORT CMTime CMTimeRangeGetEnd(CMTimeRange range) CM_AVAILABLE_10_7;
/* Return the time of TOMAP in FROMRANGE as a time in TORANGE. */
CM_EXPORT CMTime CMTimeMapTimeFromRangeToRange(CMTime t, CMTimeRange fromRange, CMTimeRange toRange)
	CM_AVAILABLE_10_7;
/* Return TIME, moved into RANGE when it is outside. */
CM_EXPORT CMTime CMTimeClampToRange(CMTime time, CMTimeRange range) CM_AVAILABLE_10_7;
/* Return the duration DUR of FROMRANGE as a duration in TORANGE. */
CM_EXPORT CMTime CMTimeMapDurationFromRangeToRange(CMTime dur, CMTimeRange fromRange, CMTimeRange toRange)
	CM_AVAILABLE_10_7;
/* Return the range from START to END. */
CM_EXPORT CMTimeRange CMTimeRangeFromTimeToTime(CMTime start, CMTime end) CM_AVAILABLE_10_7;

/* Return RANGE as a dictionary (the keys below). */
CM_EXPORT CFDictionaryRef CMTimeRangeCopyAsDictionary(CMTimeRange range, CFAllocatorRef allocator)
	CM_AVAILABLE_10_7;
/* Return the range of a dictionary that CMTimeRangeCopyAsDictionary made. */
CM_EXPORT CMTimeRange CMTimeRangeMakeFromDictionary(CFDictionaryRef dict) CM_AVAILABLE_10_7;

/* The keys of the dictionary of a range. */
CM_EXPORT const CFStringRef kCMTimeRangeStartKey CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTimeRangeDurationKey CM_AVAILABLE_10_7;

/* Return a description of RANGE for debugging. */
CM_EXPORT CFStringRef CMTimeRangeCopyDescription(CFAllocatorRef allocator, CMTimeRange range) CM_AVAILABLE_10_7;
/* Print a description of RANGE to the standard error. */
CM_EXPORT void CMTimeRangeShow(CMTimeRange range) CM_AVAILABLE_10_7;

/* The mapping of a source range to a target range (an edit). */
typedef struct {
	CMTimeRange source;
	CMTimeRange target;
} CMTimeMapping;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMTIMERANGE_H */
