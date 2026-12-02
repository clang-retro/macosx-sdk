/*
 * IOSurfaceBase.h: the base declarations of the IOSurface framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the public IOSurface documentation.
 */
#ifndef _IOSURFACEBASE_H
#define _IOSURFACEBASE_H

#include <sys/cdefs.h>
#include <Availability.h>
#include <AvailabilityMacros.h>

/* The functions of the framework are available from Mac OS X 10.6. */
#define IOSFC_AVAILABLE_STARTING(_mac, _iphone) __OSX_AVAILABLE_STARTING(_mac, _iphone)

#endif
