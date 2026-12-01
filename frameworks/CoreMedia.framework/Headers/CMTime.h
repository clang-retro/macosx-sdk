/*
 * CMTime.h: a rational time value (value / timescale seconds).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMTIME_H
#define CMTIME_H

#include <CoreMedia/CMBase.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The numerator, the denominator and the epoch of a time. */
typedef int64_t CMTimeValue;
typedef int32_t CMTimeScale;
#define kCMTimeMaxTimescale 0x7fffffffL
typedef int64_t CMTimeEpoch;

/* The bits of the flags of a time. */
enum {
	kCMTimeFlags_Valid = 1UL << 0,
	kCMTimeFlags_HasBeenRounded = 1UL << 1,
	kCMTimeFlags_PositiveInfinity = 1UL << 2,
	kCMTimeFlags_NegativeInfinity = 1UL << 3,
	kCMTimeFlags_Indefinite = 1UL << 4,
	kCMTimeFlags_ImpliedValueFlagsMask = kCMTimeFlags_PositiveInfinity | kCMTimeFlags_NegativeInfinity |
	                                     kCMTimeFlags_Indefinite
};
typedef uint32_t CMTimeFlags;

/* A time: value / timescale seconds. */
typedef struct {
	CMTimeValue value;
	CMTimeScale timescale;
	CMTimeFlags flags;
	CMTimeEpoch epoch;
} CMTime;

/* The tests of the flags of a time. */
#define CMTIME_IS_VALID(time) ((Boolean)(((time).flags & kCMTimeFlags_Valid) != 0))
#define CMTIME_IS_INVALID(time) (! CMTIME_IS_VALID(time))
#define CMTIME_IS_POSITIVE_INFINITY(time) \
	((Boolean)(CMTIME_IS_VALID(time) && (((time).flags & kCMTimeFlags_PositiveInfinity) != 0)))
#define CMTIME_IS_NEGATIVE_INFINITY(time) \
	((Boolean)(CMTIME_IS_VALID(time) && (((time).flags & kCMTimeFlags_NegativeInfinity) != 0)))
#define CMTIME_IS_INDEFINITE(time) \
	((Boolean)(CMTIME_IS_VALID(time) && (((time).flags & kCMTimeFlags_Indefinite) != 0)))
#define CMTIME_IS_NUMERIC(time) \
	((Boolean)(((time).flags & (kCMTimeFlags_Valid | kCMTimeFlags_ImpliedValueFlagsMask)) == kCMTimeFlags_Valid))
#define CMTIME_HAS_BEEN_ROUNDED(time) \
	((Boolean)(CMTIME_IS_NUMERIC(time) && (((time).flags & kCMTimeFlags_HasBeenRounded) != 0)))

/* The special times. */
CM_EXPORT const CMTime kCMTimeInvalid CM_AVAILABLE_10_7;
CM_EXPORT const CMTime kCMTimeIndefinite CM_AVAILABLE_10_7;
CM_EXPORT const CMTime kCMTimePositiveInfinity CM_AVAILABLE_10_7;
CM_EXPORT const CMTime kCMTimeNegativeInfinity CM_AVAILABLE_10_7;
CM_EXPORT const CMTime kCMTimeZero CM_AVAILABLE_10_7;

/* Return the time VALUE / TIMESCALE. */
CM_EXPORT CMTime CMTimeMake(int64_t value, int32_t timescale) CM_AVAILABLE_10_7;
/* Return the time VALUE / TIMESCALE with the epoch EPOCH. */
CM_EXPORT CMTime CMTimeMakeWithEpoch(int64_t value, int32_t timescale, int64_t epoch) CM_AVAILABLE_10_7;
/* Return the time SECONDS in the timescale PREFERREDTIMESCALE. */
CM_EXPORT CMTime CMTimeMakeWithSeconds(Float64 seconds, int32_t preferredTimeScale) CM_AVAILABLE_10_7;
/* Return the time in seconds. */
CM_EXPORT Float64 CMTimeGetSeconds(CMTime time) CM_AVAILABLE_10_7;

/* The rounding methods of CMTimeConvertScale. */
enum {
	kCMTimeRoundingMethod_RoundHalfAwayFromZero = 1,
	kCMTimeRoundingMethod_RoundTowardZero = 2,
	kCMTimeRoundingMethod_RoundAwayFromZero = 3,
	kCMTimeRoundingMethod_QuickTime = 4,
	kCMTimeRoundingMethod_RoundTowardPositiveInfinity = 5,
	kCMTimeRoundingMethod_RoundTowardNegativeInfinity = 6,
	kCMTimeRoundingMethod_Default = kCMTimeRoundingMethod_RoundHalfAwayFromZero
};
typedef uint32_t CMTimeRoundingMethod;

/* Return TIME in the timescale NEWTIMESCALE. */
CM_EXPORT CMTime CMTimeConvertScale(CMTime time, int32_t newTimescale, CMTimeRoundingMethod method)
	CM_AVAILABLE_10_7;
/* Return ADDEND1 + ADDEND2. */
CM_EXPORT CMTime CMTimeAdd(CMTime addend1, CMTime addend2) CM_AVAILABLE_10_7;
/* Return MINUEND - SUBTRAHEND. */
CM_EXPORT CMTime CMTimeSubtract(CMTime minuend, CMTime subtrahend) CM_AVAILABLE_10_7;
/* Return TIME * MULTIPLIER. */
CM_EXPORT CMTime CMTimeMultiply(CMTime time, int32_t multiplier) CM_AVAILABLE_10_7;
/* Return TIME * MULTIPLIER for a floating-point multiplier. */
CM_EXPORT CMTime CMTimeMultiplyByFloat64(CMTime time, Float64 multiplier) CM_AVAILABLE_10_7;
/* Return -1, 0 or 1 when TIME1 is less than, equal to or greater than TIME2. */
CM_EXPORT int32_t CMTimeCompare(CMTime time1, CMTime time2) CM_AVAILABLE_10_7;

/* Compare TIME1 and TIME2 with the operator COMP (for example <). */
#define CMTIME_COMPARE_INLINE(time1, comparator, time2) ((Boolean)(CMTimeCompare(time1, time2) comparator 0))

/* Return the smaller and the larger of TIME1 and TIME2. */
CM_EXPORT CMTime CMTimeMinimum(CMTime time1, CMTime time2) CM_AVAILABLE_10_7;
CM_EXPORT CMTime CMTimeMaximum(CMTime time1, CMTime time2) CM_AVAILABLE_10_7;
/* Return the absolute value of TIME. */
CM_EXPORT CMTime CMTimeAbsoluteValue(CMTime time) CM_AVAILABLE_10_7;

/* Return TIME as a dictionary (the keys below). */
CM_EXPORT CFDictionaryRef CMTimeCopyAsDictionary(CMTime time, CFAllocatorRef allocator) CM_AVAILABLE_10_7;
/* Return the time of a dictionary that CMTimeCopyAsDictionary made. */
CM_EXPORT CMTime CMTimeMakeFromDictionary(CFDictionaryRef dict) CM_AVAILABLE_10_7;

/* The keys of the dictionary of a time. */
CM_EXPORT const CFStringRef kCMTimeValueKey CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTimeScaleKey CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTimeEpochKey CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTimeFlagsKey CM_AVAILABLE_10_7;

/* Return a description of TIME for debugging. */
CM_EXPORT CFStringRef CMTimeCopyDescription(CFAllocatorRef allocator, CMTime time) CM_AVAILABLE_10_7;
/* Print a description of TIME to the standard error. */
CM_EXPORT void CMTimeShow(CMTime time) CM_AVAILABLE_10_7;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMTIME_H */
