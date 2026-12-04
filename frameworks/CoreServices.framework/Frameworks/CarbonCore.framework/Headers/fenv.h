/*
 * fenv.h: the floating-point environment of CarbonCore (Mac OS X 10.0 and
 * 10.1). Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published documentation of the floating-point
 * environment of the PowerPC numerics.
 *
 * In Mac OS X 10.0 and 10.1, CarbonCore declares the functions of the
 * floating-point environment. The bits of the exception flags are the
 * bits of the PowerPC FPSCR. For Mac OS X 10.2 and later, this header
 * declares nothing: use <fenv.h> of the C library.
 *
 * This header and <fenv.h> of the C library use the same include guard.
 * Thus a program gets the declarations of the header that it includes
 * first.
 */
#ifndef __CARBONCORE_FENV__
#define __CARBONCORE_FENV__

#include <CarbonCore/ConditionalMacros.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020 && !defined(__FENV_H__)
#define __FENV_H__

#ifdef __cplusplus
extern "C" {
#endif

/* The floating-point environment: the contents of the FPSCR. */
typedef long fenv_t;

/* The exception flags. */
typedef long fexcept_t;

/* The exception flags (the bits of the FPSCR). */
enum {
	FE_INEXACT = 0x02000000,
	FE_DIVBYZERO = 0x04000000,
	FE_UNDERFLOW = 0x08000000,
	FE_OVERFLOW = 0x10000000,
	FE_INVALID = 0x20000000
};

/* The rounding directions. */
enum {
	FE_TONEAREST = 0,
	FE_TOWARDZERO = 1,
	FE_UPWARD = 2,
	FE_DOWNWARD = 3
};

/* All the exception flags. */
#define FE_ALL_EXCEPT (FE_INEXACT | FE_DIVBYZERO | FE_UNDERFLOW | FE_OVERFLOW | FE_INVALID)

/* The default environment. */
extern fenv_t _FE_DFL_ENV;
#define FE_DFL_ENV (&_FE_DFL_ENV)

/* Clears the exception flags EXCEPTS. */
extern void feclearexcept(int excepts);

/* Stores the state of the exception flags EXCEPTS in *FLAGP. */
extern void fegetexcept(fexcept_t *flagp, int excepts);

/* Raises the exceptions EXCEPTS. */
extern void feraiseexcept(int excepts);

/* Sets the exception flags EXCEPTS to the state in *FLAGP. */
extern void fesetexcept(const fexcept_t *flagp, int excepts);

/* Returns the exception flags of EXCEPTS that are set. */
extern int fetestexcept(int excepts);

/* Returns the rounding direction. */
extern int fegetround(void);

/* Sets the rounding direction ROUND. Returns a nonzero value if ROUND is not correct. */
extern int fesetround(int round);

/* Stores the environment in *ENVP. */
extern void fegetenv(fenv_t *envp);

/* Stores the environment in *ENVP, clears the exception flags and returns a nonzero value. */
extern int feholdexcept(fenv_t *envp);

/* Sets the environment to *ENVP. */
extern void fesetenv(const fenv_t *envp);

/* Stores the exceptions that are set, sets the environment to *ENVP and raises the stored exceptions. */
extern void feupdateenv(const fenv_t *envp);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1020 && !defined(__FENV_H__) */

#endif /* __CARBONCORE_FENV__ */
