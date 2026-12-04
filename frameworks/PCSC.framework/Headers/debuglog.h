/*
 * debuglog.h: the debug log functions of PC/SC Lite (Mac OS X 10.1).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PC/SC Lite documentation.
 *
 * Only the PCSC framework of Mac OS X 10.1 has these functions. For a
 * later release, this header declares nothing.
 */
#ifndef __debuglog_h__
#define __debuglog_h__

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020

#include <PCSC/wintypes.h>
#include <PCSC/pcsclite.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The values of DebugLogSuppress. */
#define DEBUGLOG_LOG_ENTRIES    1
#define DEBUGLOG_IGNORE_ENTRIES 2

/* Writes a debug message. */
void DebugLogA(LPCSTR message);

/* Writes a debug message and a number. */
void DebugLogB(LPCSTR message, LONG value);

/* Writes a debug message and a string. */
void DebugLogC(LPCSTR message, LPCSTR text);

/* Writes a debug message and a number, in hexadecimal. */
void DebugLogD(LPCSTR message, LONG value);

/* Starts (DEBUGLOG_LOG_ENTRIES) or stops (DEBUGLOG_IGNORE_ENTRIES) the debug log. */
void DebugLogSuppress(long mode);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1020 */

#endif /* __debuglog_h__ */
