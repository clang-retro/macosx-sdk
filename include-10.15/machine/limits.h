/*
 * clang-retro macosx-sdk changed this file on 2026-12-22: the kernel-only, private, iOS, DriverKit and ARM blocks were removed with unifdef, as the xnu build and the SDK do for the user headers of macOS 10.15.
 * The original file is xnu-6153.141.1/bsd/machine/limits.h of the Darwin sources.
 */
/* This is the `system' limits.h, independent of any particular
 *  compiler.  GCC provides its own limits.h which can be found in
 *  /usr/lib/gcc, although it is not very informative.
 *  This file is public domain.  */
#if defined (__i386__) || defined(__x86_64__)
#include <i386/limits.h>
#else
#error architecture not supported
#endif
