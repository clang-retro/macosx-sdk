/*
 * os/availability.h: the API_ availability macros of macOS 10.13.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published availability documentation.
 *
 * API_AVAILABLE(macos(10.13), ios(11.0)) marks a declaration that is
 * available from the given releases. API_DEPRECATED("message",
 * macos(10.8, 10.12)) marks a declaration that is deprecated in the
 * second release. API_DEPRECATED_WITH_REPLACEMENT("name", macos(...))
 * also names the replacement. API_UNAVAILABLE(ios) marks a declaration
 * that a platform does not have. The macros use the __API_ macros of
 * Availability.h. Without them (an old compiler), the macros are empty.
 */
#ifndef __OS_AVAILABILITY__
#define __OS_AVAILABILITY__

#include <Availability.h>

#if defined(__has_feature) && defined(__has_attribute)
#if __has_attribute(availability) && defined(__API_AVAILABLE)
#define API_AVAILABLE(...) __API_AVAILABLE(__VA_ARGS__)
#define API_DEPRECATED(...) __API_DEPRECATED(__VA_ARGS__)
#define API_DEPRECATED_WITH_REPLACEMENT(...) __API_DEPRECATED_WITH_REPLACEMENT(__VA_ARGS__)
#define API_UNAVAILABLE(...) __API_UNAVAILABLE(__VA_ARGS__)
#endif
#endif

#ifndef API_AVAILABLE
#define API_AVAILABLE(...)
#endif
#ifndef API_DEPRECATED
#define API_DEPRECATED(...)
#endif
#ifndef API_DEPRECATED_WITH_REPLACEMENT
#define API_DEPRECATED_WITH_REPLACEMENT(...)
#endif
#ifndef API_UNAVAILABLE
#define API_UNAVAILABLE(...)
#endif

#endif /* __OS_AVAILABILITY__ */
