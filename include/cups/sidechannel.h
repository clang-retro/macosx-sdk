/*
 * sidechannel.h: the side channel between a filter and its backend (CUPS 1.3), of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_SIDECHANNEL_H_
#  define _CUPS_SIDECHANNEL_H_

#  include <AvailabilityMacros.h>

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

/* The file descriptor of the side channel. */
#    define CUPS_SC_FD	4

typedef enum cups_sc_bidi_e
{
  CUPS_SC_BIDI_NOT_SUPPORTED = 0,
  CUPS_SC_BIDI_SUPPORTED = 1
} cups_sc_bidi_t;

typedef enum cups_sc_command_e
{
  CUPS_SC_CMD_NONE = 0,
  CUPS_SC_CMD_SOFT_RESET = 1,
  CUPS_SC_CMD_DRAIN_OUTPUT = 2,
  CUPS_SC_CMD_GET_BIDI = 3,
  CUPS_SC_CMD_GET_DEVICE_ID = 4,
  CUPS_SC_CMD_GET_STATE = 5,
  CUPS_SC_CMD_MAX
} cups_sc_command_t;

typedef enum cups_sc_state_e
{
  CUPS_SC_STATE_OFFLINE = 0,
  CUPS_SC_STATE_ONLINE = 1,
  CUPS_SC_STATE_BUSY = 2,
  CUPS_SC_STATE_ERROR = 4,
  CUPS_SC_STATE_MEDIA_LOW = 16,
  CUPS_SC_STATE_MEDIA_EMPTY = 32,
  CUPS_SC_STATE_MARKER_LOW = 64,
  CUPS_SC_STATE_MARKER_EMPTY = 128
} cups_sc_state_t;

typedef enum cups_sc_status_e
{
  CUPS_SC_STATUS_NONE,
  CUPS_SC_STATUS_OK,
  CUPS_SC_STATUS_IO_ERROR,
  CUPS_SC_STATUS_TIMEOUT,
  CUPS_SC_STATUS_NO_RESPONSE,
  CUPS_SC_STATUS_BAD_MESSAGE,
  CUPS_SC_STATUS_TOO_BIG,
  CUPS_SC_STATUS_NOT_IMPLEMENTED
} cups_sc_status_t;

extern cups_sc_status_t	cupsSideChannelDoRequest(cups_sc_command_t command,
			                         char *data, int *datalen,
			                         double timeout);
extern int		cupsSideChannelRead(cups_sc_command_t *command,
			                    cups_sc_status_t *status,
			                    char *data, int *datalen,
			                    double timeout);
extern int		cupsSideChannelWrite(cups_sc_command_t command,
			                     cups_sc_status_t status,
			                     const char *data, int datalen,
			                     double timeout);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_SIDECHANNEL_H_ */
