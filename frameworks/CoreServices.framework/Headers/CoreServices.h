/*
 * CoreServices.h: the umbrella header of the Core Services framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * Core Services holds these frameworks: CarbonCore (the basic types and
 * services of the Mac OS interfaces) and CFNetwork (network streams,
 * hosts and services). Include this header, not the headers of the
 * frameworks in it: clang finds a framework in an umbrella framework
 * only from a header of the umbrella.
 */
#ifndef __CORESERVICES__
#define __CORESERVICES__

#include <CoreFoundation/CoreFoundation.h>

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <CarbonCore/Endian.h>

#include <CFNetwork/CFNetwork.h>

#endif /* __CORESERVICES__ */
