/*
 * KerberosDebug.h: debug messages of the Kerberos libraries.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __KERBEROSDEBUG__
#define __KERBEROSDEBUG__


#ifdef __cplusplus
extern "C" {
#endif


/* The error that an exception that is not caught gives. */
enum {
	errUncaughtException = 666
};

/* Writes a formatted debug message. */
extern void dprintf(const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif /* __KERBEROSDEBUG__ */
