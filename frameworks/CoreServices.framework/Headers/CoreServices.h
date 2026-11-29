/*
 * CoreServices.h: the umbrella header of the Core Services framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * Core Services holds these frameworks: CarbonCore (the basic types and
 * services of the Mac OS interfaces), OSServices (power, Open Transport
 * and other system services) and CFNetwork (network streams, hosts and
 * services). Include this header, not the headers of the
 * frameworks in it: clang finds a framework in an umbrella framework
 * only from a header of the umbrella.
 */
#ifndef __CORESERVICES__
#define __CORESERVICES__

#include <CoreFoundation/CoreFoundation.h>

#include <CarbonCore/CarbonCore.h>
#include <OSServices/OSServices.h>

/* Mac OS X 10.0 has no CFNetwork framework. */
#if !defined(__has_include) || __has_include(<CFNetwork/CFNetwork.h>)
#include <CFNetwork/CFNetwork.h>
#endif

/* AE and LaunchServices are in Core Services from Mac OS X 10.5.
   Before, they are in ApplicationServices. */
#if defined(__has_include) && __has_include(<AE/AE.h>)
#include <AE/AE.h>
#endif
#if defined(__has_include) && __has_include(<LaunchServices/LaunchServices.h>)
#include <LaunchServices/LaunchServices.h>
#endif

#endif /* __CORESERVICES__ */
