/*
 * backend.h: functions for printer backends, of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_BACKEND_H_
#  define _CUPS_BACKEND_H_

#  include <AvailabilityMacros.h>

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

/* The exit codes of a backend. */
typedef enum cups_backend_e
{
  CUPS_BACKEND_OK = 0,
  CUPS_BACKEND_FAILED = 1,
  CUPS_BACKEND_AUTH_REQUIRED = 2,
  CUPS_BACKEND_HOLD = 3,
  CUPS_BACKEND_STOP = 4,
  CUPS_BACKEND_CANCEL = 5
} cups_backend_t;

extern const char	*cupsBackendDeviceURI(char **argv);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_BACKEND_H_ */
