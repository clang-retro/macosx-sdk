/*
 * QuartzFilters.h: the umbrella header of Quartz Filters (Mac OS X 10.5
 * and later). Quartz Filters is in the Quartz umbrella framework:
 * include <Quartz/Quartz.h>.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#import <QuartzFilters/QuartzFilter.h>
#import <QuartzFilters/QuartzFilterManager.h>
#endif
