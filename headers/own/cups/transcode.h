/*
 * transcode.h: conversion between UTF-8, UTF-32 and the legacy character sets, of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_TRANSCODE_H_
#  define _CUPS_TRANSCODE_H_

#  include <AvailabilityMacros.h>
#  include "language.h"

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

#    define CUPS_MAX_USTRING	8192

typedef unsigned char  cups_utf8_t;	/* UTF-8 Unicode/ISO-10646 unit */
typedef unsigned long  cups_utf32_t;	/* UTF-32 Unicode/ISO-10646 unit */
typedef unsigned short cups_ucs2_t;	/* UCS-2 Unicode/ISO-10646 unit */
typedef unsigned long  cups_ucs4_t;	/* UCS-4 Unicode/ISO-10646 unit */
typedef unsigned char  cups_sbcs_t;	/* SBCS Legacy 8-bit unit */
typedef unsigned short cups_dbcs_t;	/* DBCS Legacy 16-bit unit */
typedef unsigned long  cups_vbcs_t;	/* VBCS Legacy 32-bit unit */

extern int	cupsCharsetToUTF8(cups_utf8_t *dest, const char *src,
		                  const int maxout,
		                  const cups_encoding_t encoding);
extern int	cupsUTF8ToCharset(char *dest, const cups_utf8_t *src,
		                  const int maxout,
		                  const cups_encoding_t encoding);
extern int	cupsUTF8ToUTF32(cups_utf32_t *dest, const cups_utf8_t *src,
		                const int maxout);
extern int	cupsUTF32ToUTF8(cups_utf8_t *dest, const cups_utf32_t *src,
		                const int maxout);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_TRANSCODE_H_ */
