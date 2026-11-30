/*
 * dir.h: directory functions, of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_DIR_H_
#  define _CUPS_DIR_H_

#  include <AvailabilityMacros.h>
#  include <sys/types.h>
#  include <sys/stat.h>

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

/* A directory entry. */
typedef struct cups_dentry_s
{
  char		filename[260];		/* File name */
  struct stat	fileinfo;		/* File information */
} cups_dentry_t;

typedef struct _cups_dir_s cups_dir_t;

extern void		cupsDirClose(cups_dir_t *dp);
extern cups_dir_t	*cupsDirOpen(const char *directory);
extern cups_dentry_t	*cupsDirRead(cups_dir_t *dp);
extern void		cupsDirRewind(cups_dir_t *dp);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_DIR_H_ */
