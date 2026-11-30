/*
 * notify.h: the text of event notifications, of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_NOTIFY_H_
#  define _CUPS_NOTIFY_H_

#  include "ipp.h"
#  include <AvailabilityMacros.h>
#  include "language.h"

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

extern char	*cupsNotifySubject(cups_lang_t *lang, ipp_t *event);
extern char	*cupsNotifyText(cups_lang_t *lang, ipp_t *event);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_NOTIFY_H_ */
