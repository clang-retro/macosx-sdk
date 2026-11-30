/*
 * adminutil.h: the administration functions of the scheduler, of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_ADMINUTIL_H_
#  define _CUPS_ADMINUTIL_H_

#  include <stdio.h>
#  include <AvailabilityMacros.h>
#  include "cups.h"

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

/* The names of the server settings. */
#    define CUPS_SERVER_DEBUG_LOGGING	"_debug_logging"
#    define CUPS_SERVER_REMOTE_ADMIN	"_remote_admin"
#    define CUPS_SERVER_REMOTE_ANY	"_remote_any"
#    define CUPS_SERVER_REMOTE_PRINTERS	"_remote_printers"
#    define CUPS_SERVER_SHARE_PRINTERS	"_share_printers"
#    define CUPS_SERVER_USER_CANCEL_ANY	"_user_cancel_any"

extern char	*cupsAdminCreateWindowsPPD(http_t *http, const char *dest,
		                           char *buffer, int bufsize);
extern int	cupsAdminExportSamba(const char *dest, const char *ppd,
		                     const char *samba_server,
		                     const char *samba_user,
		                     const char *samba_password, FILE *logfile);
extern int	cupsAdminGetServerSettings(http_t *http, int *num_settings,
		                           cups_option_t **settings);
extern int	cupsAdminSetServerSettings(http_t *http, int num_settings,
		                           cups_option_t *settings);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_ADMINUTIL_H_ */
