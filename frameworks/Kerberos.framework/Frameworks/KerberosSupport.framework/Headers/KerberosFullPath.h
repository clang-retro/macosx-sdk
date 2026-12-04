/*
 * KerberosFullPath.h: open a file with an FSSpec as a stdio stream.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __KERBEROSFULLPATH__
#define __KERBEROSFULLPATH__

#include <stdio.h>
#include <KerberosSupport/FullPath.h>
#include <KerberosSupport/FullPOSIXPath.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opens the file that an FSSpec identifies as a stdio stream. */
extern FILE * FSp_fopen(ConstFSSpecPtr spec, const char *open_mode);

#ifdef __cplusplus
}
#endif

#endif /* __KERBEROSFULLPATH__ */
