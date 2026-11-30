/*
 * CVHostTime.h: the host clock.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVHOSTTIME_H__
#define __COREVIDEO_CVHOSTTIME_H__

#include <QuartzCore/CVBase.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the current time of the host clock. */
CV_EXPORT uint64_t CVGetCurrentHostTime(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the frequency of the host clock, in ticks each second. */
CV_EXPORT double CVGetHostClockFrequency(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the smallest time between two different host times. */
CV_EXPORT uint32_t CVGetHostClockMinimumTimeDelta(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
