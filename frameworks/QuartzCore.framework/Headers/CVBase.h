/*
 * CVBase.h: the basic types of Core Video: times, time stamps and option flags.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVBASE_H__
#define __COREVIDEO_CVBASE_H__

#include <AvailabilityMacros.h>
#include <stdint.h>
#include <stddef.h>
#include <CoreFoundation/CFBase.h>

#define COREVIDEO_SUPPORTS_OPENGL 1
#define COREVIDEO_SUPPORTS_COLORSPACE 1
#define COREVIDEO_SUPPORTS_DISPLAYLINK 1
#define CV_EXPORT extern
#define CV_INLINE static inline

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t CVOptionFlags;

/* An SMPTE time. */
struct CVSMPTETime {
	SInt16 subframes;
	SInt16 subframeDivisor;
	UInt32 counter;
	UInt32 type;
	UInt32 flags;
	SInt16 hours;
	SInt16 minutes;
	SInt16 seconds;
	SInt16 frames;
};
typedef struct CVSMPTETime CVSMPTETime;

/* The types of an SMPTE time. */
enum {
	kCVSMPTETimeType24 = 0,
	kCVSMPTETimeType25 = 1,
	kCVSMPTETimeType30Drop = 2,
	kCVSMPTETimeType30 = 3,
	kCVSMPTETimeType2997 = 4,
	kCVSMPTETimeType2997Drop = 5,
	kCVSMPTETimeType60 = 6,
	kCVSMPTETimeType5994 = 7
};

/* The flags of an SMPTE time. */
enum {
	kCVSMPTETimeValid = 1 << 0,
	kCVSMPTETimeRunning = 1 << 1
};

/* The flags of a CVTime. */
enum {
	kCVTimeIsIndefinite = 1 << 0
};

/* A time value and its time scale. */
typedef struct {
	int64_t timeValue;
	int32_t timeScale;
	int32_t flags;
} CVTime;

/* A time stamp of the video and the host clocks. */
typedef struct {
	uint32_t version;
	int32_t videoTimeScale;
	int64_t videoTime;
	uint64_t hostTime;
	double rateScalar;
	int64_t videoRefreshPeriod;
	CVSMPTETime smpteTime;
	uint64_t flags;
	uint64_t reserved;
} CVTimeStamp;

/* The flags of a time stamp. */
enum {
	kCVTimeStampVideoTimeValid = 1 << 0,
	kCVTimeStampHostTimeValid = 1 << 1,
	kCVTimeStampSMPTETimeValid = 1 << 2,
	kCVTimeStampVideoRefreshPeriodValid = 1 << 3,
	kCVTimeStampRateScalarValid = 1 << 4,
	kCVTimeStampTopField = 1 << 16,
	kCVTimeStampBottomField = 1 << 17
};
enum {
	kCVTimeStampVideoHostTimeValid = kCVTimeStampVideoTimeValid | kCVTimeStampHostTimeValid,
	kCVTimeStampIsInterlaced = kCVTimeStampTopField | kCVTimeStampBottomField
};

/* A zero time and an indefinite time. */
CV_EXPORT const CVTime kCVZeroTime AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CVTime kCVIndefiniteTime AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
