"""Change the Darwin headers of usr/include for 64-bit macOS 11.

The headers in BASE are those of Mac OS X 10.4 and 10.5 (xnu-792,
Libc-391 and others). They know i386, x86_64, ppc and ppc64. This module
changes the copy in OUT so that C, C++ and Objective-C code compiles for
x86_64-apple-macos11 and arm64-apple-macos11, with the ABI of macOS 11:

- sys/cdefs.h knows arm64. On arm64, long double is double. The inode
  type is 64 bits wide on the two processors. On x86_64 the functions
  that use struct stat, struct statfs or struct dirent get the
  "$INODE64" symbol names, as in macOS 11. On arm64 they have the plain
  names. Define _DARWIN_NO_64_BIT_INODE to get the old 32-bit inode
  interface on x86_64.
- The machine headers (machine/, mach/machine/, libkern/, fenv.h,
  math.h) know arm64. Most of them use the i386 headers, which are
  also correct for LP64. arm64 has its own setjmp.h, signal.h,
  ucontext.h, vmparam.h, fenv.h and Mach thread state headers.
- TargetConditionals.h, AvailabilityMacros.h, Availability.h and
  AvailabilityInternal.h know macOS 10.6 to 11.0. sys/cdefs.h includes
  Availability.h, as the C library headers of later systems do.
- Other 64-bit ABI corrections: the size of the opaque pthread
  structure, speed_t, 4-byte alignment of the control messages
  (CMSG_*), 4-byte packing of the System V IPC structures, and
  "#pragma pack(2)" for the mac68k alignment that clang does not know on
  64-bit targets. realpath(), fopen(), fdopen() and popen() get the
  "$DARWIN_EXTSN" symbol names, as in macOS 10.6 and later.
- mach/machine.h and mach-o/loader.h get the arm64 processor types and
  the load commands of later systems. The C library headers declare the
  common interfaces that macOS 10.6 to 11 added (clock_gettime(), the
  *at() functions, getline(), posix_memalign() and others).

Nothing here comes from Apple's SDKs. The new header text is our own
writing. The values in it (structure layouts, constants and symbol
names) agree with the open source of xnu-7195.141.2 and Libc-1439.141.1
(Apple Public Source License 2.0).
"""
import os
import re

INC = os.path.join("usr", "include")

NOTE = ("clang-retro macosx-sdk changed this file for macOS 11 "
        "(x86_64 and arm64): ")


def _path(root, rel):
    """Return the full path of the header REL under usr/include of ROOT."""
    return os.path.join(root, INC, rel)


def _read(root, rel):
    """Return the text of the header REL."""
    with open(_path(root, rel), encoding="latin-1") as f:
        return f.read()


def _write(root, rel, text):
    """Write TEXT to the header REL, and make its directory if necessary."""
    p = _path(root, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if os.path.islink(p):
        os.unlink(p)
    with open(p, "w", encoding="latin-1") as f:
        f.write(text)


def _edit(root, rel, *changes):
    """Apply the (pattern, replacement[, count]) CHANGES to the header REL.

    Each pattern is a regular expression. It must match at least one
    time (or COUNT times, when it is given), or the function raises an
    error, so that a change of the base headers does not go unseen.
    """
    text = _read(root, rel)
    for change in changes:
        pattern, repl = change[0], change[1]
        count = change[2] if len(change) > 2 else None
        text, n = re.subn(pattern, repl, text, flags=re.M | re.S)
        if n == 0 or (count is not None and n != count):
            raise RuntimeError("darwin.py: %s: pattern %r matched %d times"
                               % (rel, pattern, n))
    _write(root, rel, text)


def _new(rel, body):
    """Return the text of a new header REL with a guard and a note."""
    guard = "_MACOSX_SDK_" + re.sub(r"[^A-Za-z0-9]", "_", rel).upper() + "_"
    return ("/*\n * %s\n *\n * Written for the clang-retro macosx-sdk for macOS 11.\n"
            " * The values agree with the Darwin open source (xnu-7195.141.2,\n"
            " * Libc-1439.141.1).\n */\n#ifndef %s\n#define %s\n%s\n#endif /* %s */\n"
            % (rel, guard, guard, body.strip("\n"), guard))


# ---------------------------------------------------------------------------
# sys/cdefs.h

CDEFS_TAIL = r"""
/*
 * %(note)s
 * symbol names and modern helper macros.
 *
 * The inode type is 64 bits wide on arm64 (always) and on x86_64 (when
 * the deployment target is 10.6 or later and _DARWIN_NO_64_BIT_INODE is
 * not defined). On x86_64 the functions that use the 64-bit structures
 * have the "$INODE64" symbol names.
 */
#if !defined(__DARWIN_ONLY_64_BIT_INO_T)
#  if defined(__arm64__)
#    define __DARWIN_ONLY_64_BIT_INO_T	1
#  else
#    define __DARWIN_ONLY_64_BIT_INO_T	0
#  endif
#endif
#if !defined(__DARWIN_ONLY_UNIX_CONFORMANCE)
#  if defined(__LP64__)
#    define __DARWIN_ONLY_UNIX_CONFORMANCE	1
#  else
#    define __DARWIN_ONLY_UNIX_CONFORMANCE	0
#  endif
#endif
#if !defined(__DARWIN_ONLY_VERS_1050)
#  if defined(__arm64__)
#    define __DARWIN_ONLY_VERS_1050	1
#  else
#    define __DARWIN_ONLY_VERS_1050	0
#  endif
#endif

#if !defined(__DARWIN_64_BIT_INO_T)
#  if defined(KERNEL)
#    define __DARWIN_64_BIT_INO_T	0
#  elif defined(_DARWIN_USE_64_BIT_INODE)
#    if defined(_DARWIN_NO_64_BIT_INODE)
#      error "Can't define both _DARWIN_USE_64_BIT_INODE and _DARWIN_NO_64_BIT_INODE."
#    endif
#    define __DARWIN_64_BIT_INO_T	1
#  elif defined(_DARWIN_NO_64_BIT_INODE)
#    if __DARWIN_ONLY_64_BIT_INO_T
#      error "Can't define _DARWIN_NO_64_BIT_INODE when only 64-bit inodes are available."
#    endif
#    define __DARWIN_64_BIT_INO_T	0
#  elif __DARWIN_ONLY_64_BIT_INO_T
#    define __DARWIN_64_BIT_INO_T	1
#  elif defined(__x86_64__) && defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__) && \
	((__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ - 0) >= 1060)
#    define __DARWIN_64_BIT_INO_T	1
#  else
#    define __DARWIN_64_BIT_INO_T	0
#  endif
#endif

#if !defined(__DARWIN_VERS_1050)
#  if __DARWIN_ONLY_VERS_1050
#    define __DARWIN_VERS_1050	1
#  else
#    define __DARWIN_VERS_1050	0
#  endif
#endif

#if __DARWIN_64_BIT_INO_T && !__DARWIN_ONLY_64_BIT_INO_T
#  define __DARWIN_SUF_64_BIT_INO_T	"$INODE64"
#else
#  define __DARWIN_SUF_64_BIT_INO_T	/* nothing */
#endif
#if __DARWIN_UNIX03 && !defined(__LP64__)
#  define __DARWIN_SUF_UNIX03	"$UNIX2003"
#else
#  define __DARWIN_SUF_UNIX03	/* nothing */
#endif
#define __DARWIN_SUF_EXTSN	"$DARWIN_EXTSN"

#if __DARWIN_64_BIT_INO_T && !__DARWIN_ONLY_64_BIT_INO_T
#  define __DARWIN_INODE64(sym)	__asm("_" __STRING(sym) __DARWIN_SUF_64_BIT_INO_T)
#  define __DARWIN_ALIAS_I(sym)	__asm("_" __STRING(sym) __DARWIN_SUF_64_BIT_INO_T __DARWIN_SUF_UNIX03)
#else
#  define __DARWIN_INODE64(sym)	/* nothing */
#  define __DARWIN_ALIAS_I(sym)	__DARWIN_ALIAS(sym)
#endif
#ifndef __DARWIN_ALIAS_C
#  define __DARWIN_ALIAS_C(sym)	__DARWIN_ALIAS(sym)
#endif
#ifndef __DARWIN_NOCANCEL
#  define __DARWIN_NOCANCEL(sym)	/* nothing */
#endif
#ifndef __DARWIN_1050
#  define __DARWIN_1050(sym)	/* nothing */
#  define __DARWIN_1050ALIAS(sym)	__DARWIN_ALIAS(sym)
#  define __DARWIN_1050ALIAS_C(sym)	__DARWIN_ALIAS_C(sym)
#  define __DARWIN_1050ALIAS_I(sym)	__DARWIN_ALIAS_I(sym)
#  define __DARWIN_1050INODE64(sym)	__DARWIN_INODE64(sym)
#endif
#define __DARWIN_EXTSN(sym)	__asm("_" __STRING(sym) __DARWIN_SUF_EXTSN)
#define __DARWIN_EXTSN_C(sym)	__asm("_" __STRING(sym) __DARWIN_SUF_EXTSN)

/* Levels of the C environment, as in later versions of this file. */
#define __DARWIN_C_ANSI		010000L
#define __DARWIN_C_FULL		900000L
#if defined(_ANSI_SOURCE)
#define __DARWIN_C_LEVEL	__DARWIN_C_ANSI
#elif defined(_POSIX_C_SOURCE) && !defined(_DARWIN_C_SOURCE) && !defined(_NONSTD_SOURCE)
#define __DARWIN_C_LEVEL	_POSIX_C_SOURCE
#else
#define __DARWIN_C_LEVEL	__DARWIN_C_FULL
#endif

/*
 * The headers of this SDK hide the Apple extensions when _POSIX_C_SOURCE
 * is defined. Later headers show them when _DARWIN_C_SOURCE is also
 * defined. Do the same here: remove _POSIX_C_SOURCE in that case.
 */
#if defined(_DARWIN_C_SOURCE) && defined(_POSIX_C_SOURCE) && !defined(_ANSI_SOURCE)
#undef _POSIX_C_SOURCE
#endif

#ifndef __used
#define __used		__attribute__((__used__))
#endif
#ifndef __deprecated
#define __deprecated	__attribute__((__deprecated__))
#endif
#ifndef __deprecated_msg
#define __deprecated_msg(_msg)	__attribute__((__deprecated__(_msg)))
#endif
#ifndef __unavailable
#define __unavailable	__attribute__((__unavailable__))
#endif
#ifndef __cold
#define __cold		__attribute__((__cold__))
#endif
#ifndef __exported
#define __exported	__attribute__((__visibility__("default")))
#endif
#ifndef __restrict_arr
#define __restrict_arr	__restrict
#endif
#ifndef __header_inline
#  if defined(__cplusplus)
#    define __header_inline	inline
#  elif defined(__GNUC__) && defined(__GNUC_STDC_INLINE__)
#    define __header_inline	extern __inline __attribute__((__gnu_inline__))
#  elif defined(__GNUC__)
#    define __header_inline	extern __inline
#  else
#    define __header_inline	inline
#  endif
#endif
#ifndef __header_always_inline
#define __header_always_inline	__header_inline __attribute__((__always_inline__))
#endif
#ifndef __DARWIN_OS_INLINE
#  if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#    define __DARWIN_OS_INLINE	static inline
#  elif defined(__MWERKS__) || defined(__cplusplus)
#    define __DARWIN_OS_INLINE	static inline
#  else
#    define __DARWIN_OS_INLINE	static __inline__
#  endif
#endif
#ifndef __CAST_AWAY_QUALIFIER
#define __CAST_AWAY_QUALIFIER(variable, qualifier, type)	(type) (long)(variable)
#endif
#ifndef __XNU_PRIVATE_EXTERN
#define __XNU_PRIVATE_EXTERN	__attribute__((__visibility__("hidden")))
#endif
#ifndef __has_include
#define __has_include(x)	0
#endif
#ifndef __has_feature
#define __has_feature(x)	0
#endif
#ifndef __has_attribute
#define __has_attribute(x)	0
#endif
#ifndef __has_builtin
#define __has_builtin(x)	0
#endif
#ifndef __DARWIN_ALIGNBYTES
#define __DARWIN_ALIGNBYTES	(sizeof(__darwin_size_t) - 1)
#define __DARWIN_ALIGN(p)	((__darwin_size_t)((char *)(__darwin_size_t)(p) + __DARWIN_ALIGNBYTES) &~ __DARWIN_ALIGNBYTES)
#define __DARWIN_ALIGNBYTES32	(sizeof(__uint32_t) - 1)
#define __DARWIN_ALIGN32(p)	((__darwin_size_t)((char *)(__darwin_size_t)(p) + __DARWIN_ALIGNBYTES32) &~ __DARWIN_ALIGNBYTES32)
#endif

/*
 * The C library headers of later systems include <Availability.h>, and
 * programs expect its macros after they include them.
 */
#include <Availability.h>
"""


def _cdefs(root):
    """Teach sys/cdefs.h about arm64 and add the 64-bit inode macros."""
    _edit(root, "sys/cdefs.h",
          (r"^#elif defined\(__i386__\) \|\| defined\(__ppc64__\) \|\| defined\(__x86_64__\)\n",
           "#elif defined(__arm64__)\n"
           "/* " + NOTE + "on arm64, long double is double. */\n"
           "#  define\t__DARWIN_LDBL_COMPAT(x)\t/* nothing */\n"
           "#  define\t__DARWIN_LDBL_COMPAT2(x) /* nothing */\n"
           "#  define\t__DARWIN_LONG_DOUBLE_IS_DOUBLE\t1\n"
           r"\g<0>", 1),
          (r"\n#endif /\* !_CDEFS_H_ \*/\s*$",
           lambda m: "\n" + CDEFS_TAIL % {"note": NOTE + "64-bit inode"} + m.group(0), 1))


# ---------------------------------------------------------------------------
# Dispatch headers of machine/, mach/machine/ and others

# Headers whose i386 version is also correct for arm64 (LP64, little-endian).
REUSE_I386 = [
    "machine/_limits.h", "machine/_types.h", "machine/endian.h",
    "machine/limits.h", "machine/param.h", "machine/profile.h",
    "machine/types.h",
    "mach/machine/boolean.h", "mach/machine/kern_return.h",
    "mach/machine/ndr_def.h", "mach/machine/processor_info.h",
    "mach/machine/rpc.h", "mach/machine/vm_types.h",
    "mach/machine/machine_types.defs",
    "math.h",
]

# Headers that include an arm64 header of their own: {dispatcher: arm64 header}.
OWN_ARM64 = {
    "machine/setjmp.h": "arm/setjmp.h",
    "machine/signal.h": "arm/signal.h",
    "machine/ucontext.h": "arm/ucontext.h",
    "machine/vmparam.h": "arm/vmparam.h",
    "mach/machine/asm.h": "mach/arm/asm.h",
    "mach/machine/exception.h": "mach/arm/exception.h",
    "mach/machine/thread_state.h": "mach/arm/thread_state.h",
    "mach/machine/thread_status.h": "mach/arm/thread_status.h",
    "mach/machine/vm_param.h": "mach/arm/vm_param.h",
    "fenv.h": "architecture/arm/fenv.h",
}

# The i386 condition of the dispatch headers, in its different spellings.
I386_COND = (r"^#elif \(?\s*defined\s*\(?\s*__i386__\s*\)?\s*\|\|\s*"
             r"defined\s*\(\s*__x86_64__\s*\)\s*\)?[ \t]*\n")


def _dispatch(root):
    """Add arm64 to the headers that select a header for each processor."""
    for rel in REUSE_I386:
        _edit(root, rel, (I386_COND,
                          lambda m: m.group(0).rstrip("\n").rstrip() +
                          " || defined(__arm64__)\n", 1))
    for rel, arm in OWN_ARM64.items():
        _edit(root, rel, (I386_COND + r"(#include [^\n]*\n)",
                          lambda m, arm=arm: m.group(0) +
                          "#elif defined(__arm64__)\n#include <%s>\n" % arm, 1))
    # The MIG headers of task and thread_act are the same for all processors.
    for rel in ("mach/task.h", "mach/thread_act.h"):
        _edit(root, rel, (r"^#elif defined\(__x86_64__\)\n#include <mach/x86_64/(\w+\.h)>\n",
                          r"#elif defined(__x86_64__) || defined(__arm64__)\n"
                          r"#include <mach/i386/\1>\n", 1))
    # Kernel and driver headers: use the i386 versions so they do not stop
    # the compilation.
    for rel in ("dev/machine/EventShmemLock.h", "dev/machine/event.h",
                "dev/machine/evio.h", "dev/machine/evsio.h",
                "pexpert/machine/boot.h", "pexpert/machine/protos.h"):
        if os.path.exists(_path(root, rel)):
            text = _read(root, rel)
            text2 = re.sub(r"(defined\s*\(\s*__i386__\s*\))", r"\1 || defined(__arm64__)",
                           text, count=1)
            if text2 != text:
                _write(root, rel, text2)
    _edit(root, "complex.h",
          (r"^#elif defined\(__i386__\) \|\| defined\( __x86_64__ \)\n",
           "#elif defined(__i386__) || defined( __x86_64__ ) || defined(__arm64__)\n", 1))
    _edit(root, "libkern/OSAtomic.h",
          (r"defined\(__ppc64__\) \|\| defined\(__i386__\) \|\| defined\(__x86_64__\)",
           "defined(__ppc64__) || defined(__i386__) || defined(__x86_64__) || defined(__arm64__)",
           4),
          # "inline" is not a keyword in C89; "__inline" is.
          (r"^inline static\n", "__inline static\n"))
    _edit(root, "libkern/OSByteOrder.h",
          (r"^#elif \(defined\(__i386__\) \|\| defined\(__x86_64__\)\)\n"
           r"#include <libkern/i386/OSByteOrder.h>\n",
           lambda m: m.group(0) + "#elif defined(__arm64__)\n"
           "/* " + NOTE + "arm64 uses the generic C code. */\n"
           "#include <libkern/machine/OSByteOrder.h>\n", 1))


# ---------------------------------------------------------------------------
# LP64 corrections of the i386 headers (they are used for x86_64 and arm64)

LIMITS_LP64 = r"""
/* %s */
#if defined(__LP64__)
#undef ULONG_MAX
#undef LONG_MAX
#undef LONG_MIN
#define	ULONG_MAX	0xffffffffffffffffUL	/* max unsigned long */
#define	LONG_MAX	0x7fffffffffffffffL	/* max signed long */
#define	LONG_MIN	(-0x7fffffffffffffffL-1) /* min signed long */
#if !defined(_ANSI_SOURCE)
#undef SSIZE_MAX
#define	SSIZE_MAX	LONG_MAX	/* max value for a ssize_t */
#if !defined(_POSIX_SOURCE) && !defined(_XOPEN_SOURCE)
#undef SIZE_T_MAX
#define	SIZE_T_MAX	ULONG_MAX	/* max value for a size_t */
#endif
#endif
#if (!defined(_ANSI_SOURCE)&&!defined(_POSIX_SOURCE)) || defined(_XOPEN_SOURCE)
#undef LONG_BIT
#define	LONG_BIT	64
#endif
#endif /* __LP64__ */
"""

MATH_LP64 = r"""#if defined(__LP64__) && defined(__GNUC__)
/*
 * %s
 * the classification macros use the compiler built-in functions, which
 * are correct for all three types (on arm64, long double is double).
 */
#define fpclassify(x)	__builtin_fpclassify(FP_NAN, FP_INFINITE, FP_NORMAL, FP_SUBNORMAL, FP_ZERO, (x))
#define isnormal(x)	__builtin_isnormal(x)
#define isfinite(x)	__builtin_isfinite(x)
#define isinf(x)	__builtin_isinf(x)
#define isnan(x)	__builtin_isnan(x)
#define signbit(x)	__builtin_signbit(x)
extern int __fpclassifyf(float);
extern int __fpclassifyd(double);
extern int __fpclassifyl(long double);
#else /* !__LP64__ */
"""


def _lp64(root):
    """Correct the i386 headers where they are wrong for LP64."""
    _edit(root, "i386/limits.h",
          (r"\n#endif /\* _PPC_LIMITS_H_ \*/",
           lambda m: LIMITS_LP64 % (NOTE + "values for LP64.") + m.group(0), 1))
    # Classification macros of math.h: use the built-in functions.
    _edit(root, "architecture/i386/math.h",
          (r"^#define fpclassify\(x\)\t\\\n.*?extern int __signbitl   \(long double\);\n\n#endif\n",
           lambda m: MATH_LP64 % (NOTE + "for LP64") + m.group(0) +
           "#endif /* __LP64__ */\n", 1))
    # EXC_TYPES_COUNT is 14 in macOS 11.
    _edit(root, "mach/i386/exception.h",
          (r"^#define\tEXC_TYPES_COUNT\t10\t/\* incl. illegal exception 0 \*/\n",
           "#if defined(__LP64__)\n"
           "#define\tEXC_TYPES_COUNT\t14\t/* incl. illegal exception 0 */\n"
           "#else\n\\g<0>#endif\n", 1))


# ---------------------------------------------------------------------------
# New arm64 headers

ARM_SETJMP = r"""
#include <sys/cdefs.h>

/*
 * jmp_buf holds x19-x28, fp, lr, sp, the signal mask and d8-d15:
 * (14 + 8 + 2) 64-bit words.
 */
#define _JBLEN		((14 + 8 + 2) * 2)
#define _JBLEN_MAX	_JBLEN

typedef int jmp_buf[_JBLEN];
typedef int sigjmp_buf[_JBLEN + 1];

__BEGIN_DECLS
extern int setjmp(jmp_buf env);
extern void longjmp(jmp_buf env, int val) __dead2;
#ifndef _ANSI_SOURCE
int	_setjmp(jmp_buf env);
void	_longjmp(jmp_buf, int val) __dead2;
int	sigsetjmp(sigjmp_buf env, int val);
void	siglongjmp(sigjmp_buf env, int val) __dead2;
#endif /* _ANSI_SOURCE */
#if !defined(_ANSI_SOURCE) && !defined(_POSIX_C_SOURCE)
void	longjmperror(void);
#endif
__END_DECLS
"""

ARM_SIGNAL = r"""
#ifndef _ANSI_SOURCE
typedef int sig_atomic_t;
#endif
"""

ARM_UCONTEXT = r"""
#include <sys/appleapiopts.h>
#include <mach/arm/_structs.h>

/* The machine context of a signal on arm64. */
#define _STRUCT_MCONTEXT64	struct __darwin_mcontext64
#define _STRUCT_MCONTEXT	_STRUCT_MCONTEXT64
_STRUCT_MCONTEXT64
{
	_STRUCT_ARM_EXCEPTION_STATE64	__es;
	_STRUCT_ARM_THREAD_STATE64	__ss;
	_STRUCT_ARM_NEON_STATE64	__ns;
};

#ifndef _MCONTEXT_T
#define _MCONTEXT_T
typedef __darwin_mcontext_t	mcontext_t;
#endif
"""

ARM_VMPARAM = r"""
#include <sys/resource.h>

#define	USRSTACK	(0x27E00000)
#define	USRSTACK64	(0x000000016FE00000ULL)

#ifndef DFLDSIZ
#define	DFLDSIZ		(RLIM_INFINITY)		/* initial data size limit */
#endif
#ifndef MAXDSIZ
#define	MAXDSIZ		(RLIM_INFINITY)		/* max data size */
#endif
#ifndef	DFLSSIZ
#define	DFLSSIZ		(8*1024*1024 - 16*1024)	/* initial stack size limit */
#endif
#ifndef	MAXSSIZ
#define	MAXSSIZ		(64*1024*1024)		/* max stack size */
#endif
#ifndef	DFLCSIZ
#define DFLCSIZ		(0)			/* initial core size limit */
#endif
#ifndef	MAXCSIZ
#define MAXCSIZ		(RLIM_INFINITY)		/* max core size */
#endif
"""

MACH_ARM_ASM = r"""
/* There are no assembler macros for arm64 in this SDK. */
"""

MACH_ARM_EXCEPTION = r"""
#define EXC_TYPES_COUNT		14	/* incl. illegal exception 0 */
#define EXCEPTION_CODE_MAX	2	/* code and subcode */

/* EXC_BAD_INSTRUCTION */
#define EXC_ARM_UNDEFINED	1	/* Undefined */

/* EXC_ARITHMETIC */
#define EXC_ARM_FP_UNDEFINED	0	/* Undefined Floating Point Exception */
#define EXC_ARM_FP_IO		1	/* Invalid Floating Point Operation */
#define EXC_ARM_FP_DZ		2	/* Floating Point Divide by Zero */
#define EXC_ARM_FP_OF		3	/* Floating Point Overflow */
#define EXC_ARM_FP_UF		4	/* Floating Point Underflow */
#define EXC_ARM_FP_IX		5	/* Inexact Floating Point Result */
#define EXC_ARM_FP_ID		6	/* Floating Point Denormal Input */

/* EXC_BAD_ACCESS (the code is a kern_return_t, or one of these) */
#define EXC_ARM_DA_ALIGN	0x101	/* Alignment Fault */
#define EXC_ARM_DA_DEBUG	0x102	/* Debug (watch/break) Fault */
#define EXC_ARM_SP_ALIGN	0x103	/* SP Alignment Fault */
#define EXC_ARM_SWP		0x104	/* SWP instruction */
#define EXC_ARM_PAC_FAIL	0x105	/* PAC authentication failure */

/* EXC_BREAKPOINT */
#define EXC_ARM_BREAKPOINT	1	/* breakpoint trap */

#define EXC_MASK_MACHINE	0
"""

MACH_ARM_THREAD_STATE = r"""
#define ARM_THREAD_STATE_MAX	(1296)	/* Size of biggest state possible */
#define THREAD_STATE_MAX	ARM_THREAD_STATE_MAX
"""

MACH_ARM_STRUCTS = r"""
#include <sys/cdefs.h>
#include <machine/types.h>

#define _STRUCT_ARM_EXCEPTION_STATE64	struct __darwin_arm_exception_state64
_STRUCT_ARM_EXCEPTION_STATE64
{
	__uint64_t	__far;		/* Virtual Fault Address */
	__uint32_t	__esr;		/* Exception syndrome */
	__uint32_t	__exception;	/* number of arm exception taken */
};

#define __DARWIN_OPAQUE_ARM_THREAD_STATE64	0
#define _STRUCT_ARM_THREAD_STATE64	struct __darwin_arm_thread_state64
_STRUCT_ARM_THREAD_STATE64
{
	__uint64_t	__x[29];	/* General purpose registers x0-x28 */
	__uint64_t	__fp;		/* Frame pointer x29 */
	__uint64_t	__lr;		/* Link register x30 */
	__uint64_t	__sp;		/* Stack pointer x31 */
	__uint64_t	__pc;		/* Program counter */
	__uint32_t	__cpsr;		/* Current program status register */
	__uint32_t	__pad;		/* Same size for 32-bit or 64-bit clients */
};

/* Accessors, as in the SDKs without pointer authentication. */
#define __darwin_arm_thread_state64_get_pc(ts)		((ts).__pc)
#define __darwin_arm_thread_state64_get_pc_fptr(ts)	((void *)(uintptr_t)((ts).__pc))
#define __darwin_arm_thread_state64_set_pc_fptr(ts, fptr) \
	((ts).__pc = (uintptr_t)(fptr))
#define __darwin_arm_thread_state64_get_lr(ts)		((ts).__lr)
#define __darwin_arm_thread_state64_get_lr_fptr(ts)	((void *)(uintptr_t)((ts).__lr))
#define __darwin_arm_thread_state64_set_lr_fptr(ts, fptr) \
	((ts).__lr = (uintptr_t)(fptr))
#define __darwin_arm_thread_state64_get_sp(ts)		((ts).__sp)
#define __darwin_arm_thread_state64_set_sp(ts, ptr) \
	((ts).__sp = (uintptr_t)(ptr))
#define __darwin_arm_thread_state64_get_fp(ts)		((ts).__fp)
#define __darwin_arm_thread_state64_set_fp(ts, ptr) \
	((ts).__fp = (uintptr_t)(ptr))
#define __darwin_arm_thread_state64_ptrauth_strip(ts)	(void)(ts)

#define _STRUCT_ARM_NEON_STATE64	struct __darwin_arm_neon_state64
_STRUCT_ARM_NEON_STATE64
{
	__uint128_t	__v[32];
	__uint32_t	__fpsr;
	__uint32_t	__fpcr;
};

#define _STRUCT_ARM_DEBUG_STATE64	struct __darwin_arm_debug_state64
_STRUCT_ARM_DEBUG_STATE64
{
	__uint64_t	__bvr[16];
	__uint64_t	__bcr[16];
	__uint64_t	__wvr[16];
	__uint64_t	__wcr[16];
	__uint64_t	__mdscr_el1;	/* Bit 0 is SS (Hardware Single Step) */
};

#define _STRUCT_ARM_CPMU_STATE64	struct __darwin_arm_cpmu_state64
_STRUCT_ARM_CPMU_STATE64
{
	__uint64_t	__ctrs[16];
};

#define _STRUCT_ARM_PAGEIN_STATE	struct __darwin_arm_pagein_state
_STRUCT_ARM_PAGEIN_STATE
{
	int		__pagein_error;
};
"""

MACH_ARM_THREAD_STATUS = r"""
#include <mach/machine/thread_state.h>
#include <mach/message.h>
#include <mach/arm/_structs.h>

/* Flavors of thread state for arm64. */
#define ARM_THREAD_STATE		1
#define ARM_UNIFIED_THREAD_STATE	ARM_THREAD_STATE
#define ARM_VFP_STATE			2
#define ARM_EXCEPTION_STATE		3
#define ARM_DEBUG_STATE			4
#define THREAD_STATE_NONE		5
#define ARM_THREAD_STATE64		6
#define ARM_EXCEPTION_STATE64		7
#define ARM_THREAD_STATE32		9
#define ARM_DEBUG_STATE32		14
#define ARM_DEBUG_STATE64		15
#define ARM_NEON_STATE			16
#define ARM_NEON_STATE64		17
#define ARM_CPMU_STATE64		18
#define ARM_PAGEIN_STATE		27

#define VALID_THREAD_STATE_FLAVOR(x) \
	((x == ARM_THREAD_STATE) || (x == ARM_VFP_STATE) || \
	 (x == ARM_EXCEPTION_STATE) || (x == ARM_DEBUG_STATE) || \
	 (x == THREAD_STATE_NONE) || (x == ARM_THREAD_STATE32) || \
	 (x == ARM_THREAD_STATE64) || (x == ARM_EXCEPTION_STATE64) || \
	 (x == ARM_NEON_STATE) || (x == ARM_NEON_STATE64) || \
	 (x == ARM_DEBUG_STATE32) || (x == ARM_DEBUG_STATE64) || \
	 (x == ARM_PAGEIN_STATE))

typedef _STRUCT_ARM_THREAD_STATE64	arm_thread_state64_t;
typedef _STRUCT_ARM_EXCEPTION_STATE64	arm_exception_state64_t;
typedef _STRUCT_ARM_NEON_STATE64	arm_neon_state64_t;
typedef _STRUCT_ARM_DEBUG_STATE64	arm_debug_state64_t;
typedef _STRUCT_ARM_CPMU_STATE64	arm_cpmu_state64_t;
typedef _STRUCT_ARM_PAGEIN_STATE	arm_pagein_state_t;

#define ARM_THREAD_STATE64_COUNT ((mach_msg_type_number_t) \
	(sizeof (arm_thread_state64_t)/sizeof(__uint32_t)))
#define ARM_EXCEPTION_STATE64_COUNT ((mach_msg_type_number_t) \
	(sizeof (arm_exception_state64_t)/sizeof(__uint32_t)))
#define ARM_NEON_STATE64_COUNT ((mach_msg_type_number_t) \
	(sizeof (arm_neon_state64_t)/sizeof(__uint32_t)))
#define ARM_DEBUG_STATE64_COUNT ((mach_msg_type_number_t) \
	(sizeof (arm_debug_state64_t)/sizeof(__uint32_t)))
#define ARM_CPMU_STATE64_COUNT ((mach_msg_type_number_t) \
	(sizeof (arm_cpmu_state64_t)/sizeof(__uint32_t)))
#define ARM_PAGEIN_STATE_COUNT ((mach_msg_type_number_t) \
	(sizeof (arm_pagein_state_t)/sizeof(__uint32_t)))

#define MACHINE_THREAD_STATE		ARM_THREAD_STATE64
#define MACHINE_THREAD_STATE_COUNT	ARM_THREAD_STATE64_COUNT
"""

MACH_ARM_VM_PARAM = r"""
#if !defined(KERNEL) && !defined(__ASSEMBLER__)
#include <mach/vm_page_size.h>
#endif

#define BYTE_SIZE		8	/* byte size in bits */

/*
 * The page size of arm64 macOS is 16 KB, but programs must read it at
 * run time: PAGE_SIZE is the variable vm_page_size, as in macOS 11.
 */
#define PAGE_SHIFT		vm_page_shift
#define PAGE_SIZE		vm_page_size
#define PAGE_MASK		vm_page_mask
#define VM_PAGE_SIZE		vm_page_size
#define machine_ptob(x)		((x) << PAGE_SHIFT)

#define PAGE_MAX_SHIFT		14
#define PAGE_MAX_SIZE		(1 << PAGE_MAX_SHIFT)
#define PAGE_MAX_MASK		(PAGE_MAX_SIZE-1)
#define PAGE_MIN_SHIFT		12
#define PAGE_MIN_SIZE		(1 << PAGE_MIN_SHIFT)
#define PAGE_MIN_MASK		(PAGE_MIN_SIZE-1)

#define VM_MIN_ADDRESS		((vm_address_t) 0x0000000000000000ULL)
#define VM_MAX_ADDRESS		((vm_address_t) 0x0000000080000000ULL)
#define MACH_VM_MIN_ADDRESS_RAW	0x0ULL
#define MACH_VM_MAX_ADDRESS_RAW	0x00007FFFFE000000ULL
#define MACH_VM_MIN_ADDRESS	((mach_vm_offset_t) MACH_VM_MIN_ADDRESS_RAW)
#define MACH_VM_MAX_ADDRESS	((mach_vm_offset_t) MACH_VM_MAX_ADDRESS_RAW)
#define VM_MAX_PAGE_ADDRESS	MACH_VM_MAX_ADDRESS
#define VM_MAP_MIN_ADDRESS	VM_MIN_ADDRESS
#define VM_MAP_MAX_ADDRESS	VM_MAX_ADDRESS
"""

MACH_VM_PAGE_SIZE = r"""
#include <sys/cdefs.h>
#include <mach/machine/vm_types.h>

__BEGIN_DECLS

/* The page size of the processor and of the kernel, set at run time. */
extern vm_size_t	vm_page_size;
extern vm_size_t	vm_page_mask;
extern int		vm_page_shift;

extern vm_size_t	vm_kernel_page_size;
extern vm_size_t	vm_kernel_page_mask;
extern int		vm_kernel_page_shift;

__END_DECLS
"""

ARM_FENV = r"""
#include <stdint.h>
#include <sys/cdefs.h>

#if defined(__GNUC__) && (__GNUC__ >= 4)
#pragma GCC fenv
#endif

__BEGIN_DECLS

/*
 * The floating-point environment of arm64: copies of the FPSR and FPCR
 * registers.
 */
typedef struct {
	unsigned long long	__fpsr;
	unsigned long long	__fpcr;
} fenv_t;

typedef unsigned short	fexcept_t;

#define FE_INEXACT	0x0010
#define FE_UNDERFLOW	0x0008
#define FE_OVERFLOW	0x0004
#define FE_DIVBYZERO	0x0002
#define FE_INVALID	0x0001
/* Flush to zero; it is not a C99 exception flag. */
#define FE_FLUSHTOZERO	0x0080
#define FE_ALL_EXCEPT	0x009f

#define FE_TONEAREST	0x00000000
#define FE_UPWARD	0x00400000
#define FE_DOWNWARD	0x00800000
#define FE_TOWARDZERO	0x00C00000

/* Bits of FPCR and FPSR. */
#define __fpcr_trap_invalid	0x00000100
#define __fpcr_trap_divbyzero	0x00000200
#define __fpcr_trap_overflow	0x00000400
#define __fpcr_trap_underflow	0x00000800
#define __fpcr_trap_inexact	0x00001000
#define __fpcr_trap_denormal	0x00008000
#define __fpcr_flush_to_zero	0x01000000
#define __fpsr_saturation	0x08000000

extern const fenv_t _FE_DFL_ENV;
#define FE_DFL_ENV	(&_FE_DFL_ENV)

extern int feclearexcept(int);
extern int fegetexceptflag(fexcept_t *, int);
extern int feraiseexcept(int);
extern int fesetexceptflag(const fexcept_t *, int);
extern int fetestexcept(int);
extern int fegetround(void);
extern int fesetround(int);
extern int fegetenv(fenv_t *);
extern int feholdexcept(fenv_t *);
extern int fesetenv(const fenv_t *);
extern int feupdateenv(const fenv_t *);

__END_DECLS
"""


def _arm_headers(root):
    """Write the headers that arm64 needs and the i386 versions cannot give."""
    for rel, body in (("arm/setjmp.h", ARM_SETJMP),
                      ("arm/signal.h", ARM_SIGNAL),
                      ("arm/ucontext.h", ARM_UCONTEXT),
                      ("arm/vmparam.h", ARM_VMPARAM),
                      ("mach/arm/asm.h", MACH_ARM_ASM),
                      ("mach/arm/exception.h", MACH_ARM_EXCEPTION),
                      ("mach/arm/thread_state.h", MACH_ARM_THREAD_STATE),
                      ("mach/arm/_structs.h", MACH_ARM_STRUCTS),
                      ("mach/arm/thread_status.h", MACH_ARM_THREAD_STATUS),
                      ("mach/arm/vm_param.h", MACH_ARM_VM_PARAM),
                      ("mach/vm_page_size.h", MACH_VM_PAGE_SIZE),
                      ("architecture/arm/fenv.h", ARM_FENV)):
        _write(root, rel, _new(rel, body))
    # On arm64 the machine context has the names of later headers.
    _edit(root, "sys/_types.h",
          (r"^#ifndef _POSIX_C_SOURCE\ntypedef struct mcontext \*__darwin_mcontext_t;",
           "#if defined(__arm64__)\n"
           "/* " + NOTE + "arm64 machine context. */\n"
           "struct __darwin_mcontext64;\n"
           "typedef struct __darwin_mcontext64 *__darwin_mcontext_t;\n"
           "typedef struct __darwin_mcontext64 *__darwin_mcontext64_t;\n"
           "#elif !defined(_POSIX_C_SOURCE)\ntypedef struct mcontext *__darwin_mcontext_t;", 1))


# ---------------------------------------------------------------------------
# 64-bit inodes: sys/_types.h, sys/stat.h, sys/dirent.h, dirent.h, sys/mount.h

STAT64_BODY = r"""
	dev_t		st_dev;		/* [XSI] ID of device containing file */
	mode_t		st_mode;	/* [XSI] Mode of file (see below) */
	nlink_t		st_nlink;	/* [XSI] Number of hard links */
	__darwin_ino64_t st_ino;	/* [XSI] File serial number */
	uid_t		st_uid;		/* [XSI] User ID of the file */
	gid_t		st_gid;		/* [XSI] Group ID of the file */
	dev_t		st_rdev;	/* [XSI] Device ID */
#ifndef _POSIX_C_SOURCE
	struct	timespec st_atimespec;	/* time of last access */
	struct	timespec st_mtimespec;	/* time of last data modification */
	struct	timespec st_ctimespec;	/* time of last status change */
	struct	timespec st_birthtimespec; /* time of file creation(birth) */
#else
	time_t		st_atime;	/* [XSI] Time of last access */
	long		st_atimensec;	/* nsec of last access */
	time_t		st_mtime;	/* [XSI] Last data modification time */
	long		st_mtimensec;	/* last data modification nsec */
	time_t		st_ctime;	/* [XSI] Time of last status change */
	long		st_ctimensec;	/* nsec of last status change */
	time_t		st_birthtime;	/*  File creation time(birth)  */
	long		st_birthtimensec; /* nsec of File creation time */
#endif
	off_t		st_size;	/* [XSI] file size, in bytes */
	blkcnt_t	st_blocks;	/* [XSI] blocks allocated for file */
	blksize_t	st_blksize;	/* [XSI] optimal blocksize for I/O */
	__uint32_t	st_flags;	/* user defined flags for file */
	__uint32_t	st_gen;		/* file generation number */
	__int32_t	st_lspare;	/* RESERVED: DO NOT USE! */
	__int64_t	st_qspare[2];	/* RESERVED: DO NOT USE! */
"""

DIRENT64 = r"""#if __DARWIN_64_BIT_INO_T
/* %s */
#define __DARWIN_MAXPATHLEN	1024
struct dirent {
	__uint64_t  d_ino;      /* file number of entry */
	__uint64_t  d_seekoff;  /* seek offset (optional, used by servers) */
	__uint16_t  d_reclen;   /* length of this record */
	__uint16_t  d_namlen;   /* length of string in d_name */
	__uint8_t   d_type;     /* file type, see below */
	char      d_name[__DARWIN_MAXPATHLEN]; /* entry name (up to MAXPATHLEN bytes) */
};
#else /* !__DARWIN_64_BIT_INO_T */
"""

STATFS64 = r"""#if __DARWIN_64_BIT_INO_T
/* %s */
#ifndef MFSTYPENAMELEN
#define	MFSTYPENAMELEN	16	/* length of fs type name including null */
#endif
#define	__DARWIN_STATFS_MAXPATHLEN	1024
struct statfs {
	uint32_t	f_bsize;	/* fundamental file system block size */
	int32_t		f_iosize;	/* optimal transfer block size */
	uint64_t	f_blocks;	/* total data blocks in file system */
	uint64_t	f_bfree;	/* free blocks in fs */
	uint64_t	f_bavail;	/* free blocks avail to non-superuser */
	uint64_t	f_files;	/* total file nodes in file system */
	uint64_t	f_ffree;	/* free file nodes in fs */
	fsid_t		f_fsid;		/* file system id */
	uid_t		f_owner;	/* user that mounted the filesystem */
	uint32_t	f_type;		/* type of filesystem */
	uint32_t	f_flags;	/* copy of mount exported flags */
	uint32_t	f_fssubtype;	/* fs sub-type (flavor) */
	char		f_fstypename[MFSTYPENAMELEN];	/* fs type name */
	char		f_mntonname[__DARWIN_STATFS_MAXPATHLEN];	/* directory on which mounted */
	char		f_mntfromname[__DARWIN_STATFS_MAXPATHLEN];	/* mounted filesystem */
	uint32_t	f_reserved[8];	/* For future use */
};
#else /* !__DARWIN_64_BIT_INO_T */
"""


def _inode64(root):
    """Give struct stat, struct statfs and struct dirent the 64-bit inode layout."""
    _edit(root, "sys/_types.h",
          (r"^typedef __uint32_t\t__darwin_ino_t;[^\n]*\n",
           "/* " + NOTE + "64-bit inodes. */\n"
           "typedef __uint64_t\t__darwin_ino64_t;\t/* [???] Used for 64 bit inodes */\n"
           "#if __DARWIN_64_BIT_INO_T\n"
           "typedef __darwin_ino64_t\t__darwin_ino_t;\t/* [???] Used for inodes */\n"
           "#else\n\\g<0>#endif\n", 1))

    # sys/stat.h: the layout of struct stat64 for struct stat.
    _edit(root, "sys/stat.h",
          (r"^struct stat \{\n.*?\n\};\n",
           lambda m: "#if __DARWIN_64_BIT_INO_T\n/* " + NOTE +
           "64-bit inodes. */\nstruct stat {" + STAT64_BODY + "};\n"
           "#else /* !__DARWIN_64_BIT_INO_T */\n" + m.group(0) +
           "#endif /* __DARWIN_64_BIT_INO_T */\n", 1),
          (r"^#define st_ctime st_ctimespec.tv_sec\n",
           "\\g<0>#if __DARWIN_64_BIT_INO_T\n"
           "#define st_birthtime st_birthtimespec.tv_sec\n#endif\n", 1),
          (r"^int\tfstat\(int, struct stat \*\);",
           "int\tfstat(int, struct stat *) __DARWIN_INODE64(fstat);", 1),
          (r"^int\tlstat\(const char \*, struct stat \*\);",
           "int\tlstat(const char *, struct stat *) __DARWIN_INODE64(lstat);", 1),
          (r"^int\tstat\(const char \*, struct stat \*\);",
           "int\tstat(const char *, struct stat *) __DARWIN_INODE64(stat);", 1),
          (r"^int\t(fstatx_np|lstatx_np|statx_np)\(([^;\n]*)\);",
           r"int\t\1(\2) __DARWIN_INODE64(\1);", 3),
          # stat64() and its relatives do not exist on arm64.
          (r"^#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050\n(#ifndef _POSIX_C_SOURCE\n/\*\n"
           r" \* The stat structure with 64-bit inode numbers)",
           r"#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && !__DARWIN_ONLY_64_BIT_INO_T\n\1", 1))

    _edit(root, "sys/dirent.h",
          (r"^#pragma pack\(4\)\n\nstruct dirent \{\n.*?\n\};\n\n#pragma pack\(\)\n",
           lambda m: DIRENT64 % (NOTE + "64-bit inodes.") + m.group(0) +
           "#endif /* __DARWIN_64_BIT_INO_T */\n", 1))

    _edit(root, "dirent.h",
          (r"^int alphasort\(const void \*, const void \*\);",
           "int alphasort(const void *, const void *) __DARWIN_INODE64(alphasort);", 1),
          (r"^int getdirentries\(int, char \*, int, long \*\);",
           "int getdirentries(int, char *, int, long *)\n"
           "#if __DARWIN_64_BIT_INO_T\n"
           "\t__asm(\"_getdirentries_is_not_available_when_64_bit_inodes_are_in_effect\")\n"
           "#endif\n\t;", 1),
          (r"^DIR \*opendir\(const char \*\) __DARWIN_ALIAS\(opendir\);",
           "DIR *opendir(const char *) __DARWIN_ALIAS_I(opendir);", 1),
          (r"^DIR \*__opendir2\(const char \*, int\) __DARWIN_ALIAS\(__opendir2\);",
           "DIR *__opendir2(const char *, int) __DARWIN_ALIAS_I(__opendir2);", 1),
          (r"^struct dirent \*readdir\(DIR \*\);",
           "struct dirent *readdir(DIR *) __DARWIN_INODE64(readdir);", 1),
          (r"^int readdir_r\(DIR \*, struct dirent \*, struct dirent \*\*\);",
           "int readdir_r(DIR *, struct dirent *, struct dirent **) __DARWIN_INODE64(readdir_r);", 1),
          (r"^void rewinddir\(DIR \*\) __DARWIN_ALIAS\(rewinddir\);",
           "void rewinddir(DIR *) __DARWIN_ALIAS_I(rewinddir);", 1),
          (r"(int \(\*\)\(struct dirent \*\), int \(\*\)\(const void \*, const void \*\)\));",
           r"\1 __DARWIN_INODE64(scandir);", 1),
          (r"^void seekdir\(DIR \*, long\) __DARWIN_ALIAS\(seekdir\);",
           "void seekdir(DIR *, long) __DARWIN_ALIAS_I(seekdir);", 1),
          (r"^long telldir\(DIR \*\) __DARWIN_ALIAS\(telldir\);",
           "long telldir(DIR *) __DARWIN_ALIAS_I(telldir);", 1))

    _edit(root, "sys/mount.h",
          (r"^struct statfs \{\n.*?\n\};\n",
           lambda m: STATFS64 % (NOTE + "64-bit inodes.") + m.group(0) +
           "#endif /* __DARWIN_64_BIT_INO_T */\n", 1),
          (r"^int\tfstatfs\(int, struct statfs \*\);",
           "int\tfstatfs(int, struct statfs *) __DARWIN_INODE64(fstatfs);", 1),
          (r"^int\tgetfsstat\(struct statfs \*, int, int\);",
           "int\tgetfsstat(struct statfs *, int, int) __DARWIN_INODE64(getfsstat);", 1),
          (r"^int\tgetmntinfo\(struct statfs \*\*, int\);",
           "int\tgetmntinfo(struct statfs **, int) __DARWIN_INODE64(getmntinfo);", 1),
          (r"^int\tstatfs\(const char \*, struct statfs \*\);",
           "int\tstatfs(const char *, struct statfs *) __DARWIN_INODE64(statfs);", 1),
          # The 64-bit functions of 10.5 do not exist on arm64.
          (r"^#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050\n#define\tMFSTYPENAMELEN",
           "#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && !__DARWIN_ONLY_64_BIT_INO_T\n"
           "#ifndef MFSTYPENAMELEN\n#define\tMFSTYPENAMELEN", 1),
          (r"(#define\tMFSTYPENAMELEN\t16\t/\* length of fs type name including null \*/\n)"
           r"(\nstruct statfs64)",
           r"\1#endif\n\2", 1))

    # Other interfaces that use struct stat or struct dirent.
    for rel, names in (("fts.h", ("fts_children", "fts_close", "fts_open",
                                  "fts_read", "fts_set")),
                       ("glob.h", ("glob",)),
                       ("ftw.h", ("ftw", "nftw"))):
        if not os.path.exists(_path(root, rel)):
            continue
        text = _read(root, rel)
        for name in names:
            macro = "__DARWIN_ALIAS_I" if rel == "ftw.h" else "__DARWIN_INODE64"
            # The declaration starts with the name and ends at the next ";".
            pat = r"(\b%s\s*\((?:[^;()]|\([^;()]*\)|\((?:[^;()]|\([^;()]*\))*\))*\))" \
                  r"(\s*(?:__DARWIN_ALIAS\(%s\))?)\s*;" % (name, name)
            text, n = re.subn(pat, r"\1 %s(%s);" % (macro, name), text, count=1)
            if n != 1:
                raise RuntimeError("darwin.py: %s: no declaration of %s" % (rel, name))
        _write(root, rel, text)


# ---------------------------------------------------------------------------
# Other differences of the 64-bit ABI and symbol names

def _abi(root):
    """Correct types and symbol names that differ in the 64-bit ABI of macOS 11."""
    # The opaque pthread structure of macOS 11 has 8176 bytes after the
    # header. pthread_t is a pointer to it.
    _edit(root, "sys/_types.h",
          (r"^#define __PTHREAD_SIZE__           1168\n",
           "#define __PTHREAD_SIZE__           8176\n", 1))
    _edit(root, "sys/termios.h",
          (r"^typedef long\t\tspeed_t;[^\n]*\n",
           "typedef unsigned long\tspeed_t;\t/* baud rate */\n", 1))
    # These functions have the "$DARWIN_EXTSN" names on macOS 10.6 and
    # later: realpath() allocates the result when its second argument is
    # NULL, and fopen() knows the "x" mode.
    _edit(root, "stdlib.h",
          (r"^char\t\*realpath\(const char \*, char \*resolved_path\);",
           "char\t*realpath(const char * __restrict, char * __restrict) __DARWIN_EXTSN(realpath);", 1))
    _edit(root, "stdio.h",
          (r"^(FILE\t\*fopen\(const char \* __restrict, const char \* __restrict\));",
           r"\1 __DARWIN_EXTSN(fopen);", 1),
          (r"^(FILE\t\*fdopen\(int, const char \*\));", r"\1 __DARWIN_EXTSN(fdopen);", 1),
          (r"^(FILE\t\*popen\(const char \*, const char \*\));", r"\1 __DARWIN_EXTSN(popen);", 1))


CMSG = r"""/*
 * %s
 * the control message data has 4-byte alignment, as the kernel uses.
 */
/* given pointer to struct cmsghdr, return pointer to data */
#define	CMSG_DATA(cmsg)		((unsigned char *)(cmsg) + \
				 __DARWIN_ALIGN32(sizeof(struct cmsghdr)))

/* NULL if the kernel returns an empty list (RFC 2292) */
#define	CMSG_FIRSTHDR(mhdr) \
	((mhdr)->msg_controllen >= sizeof(struct cmsghdr) ? \
	    (struct cmsghdr *)(mhdr)->msg_control : \
	    (struct cmsghdr *)0L)

/* given pointer to struct cmsghdr, return pointer to next cmsghdr */
#define	CMSG_NXTHDR(mhdr, cmsg) \
	((char *)(cmsg) == (char *)0L ? CMSG_FIRSTHDR(mhdr) : \
	    ((((unsigned char *)(cmsg) + \
	    __DARWIN_ALIGN32((__uint32_t)(cmsg)->cmsg_len) + \
	    __DARWIN_ALIGN32(sizeof(struct cmsghdr))) > \
	    ((unsigned char *)(mhdr)->msg_control + \
	    (mhdr)->msg_controllen)) ? \
	        (struct cmsghdr *)0L /* NULL */ : \
	        (struct cmsghdr *)(void *)((unsigned char *)(cmsg) + \
	            __DARWIN_ALIGN32((__uint32_t)(cmsg)->cmsg_len))))

#ifndef _POSIX_C_SOURCE
/* RFC 2292 additions */
#define	CMSG_SPACE(l)		(__DARWIN_ALIGN32(sizeof(struct cmsghdr)) + __DARWIN_ALIGN32(l))
#define	CMSG_LEN(l)		(__DARWIN_ALIGN32(sizeof(struct cmsghdr)) + (l))
"""


def _sockets_ipc(root):
    """Use the 64-bit kernel layouts for control messages and System V IPC."""
    _edit(root, "sys/socket.h",
          (r"^/\* given pointer to struct cmsghdr, return pointer to data \*/\n.*?"
           r"^#define\tCMSG_LEN\(l\)[^\n]*\n",
           lambda m: CMSG % (NOTE + "on LP64"), 1))
    # The kernel packs these structures to 4 bytes, so that 32-bit and
    # 64-bit programs see the same layout.
    for rel, name in (("sys/ipc.h", "__ipc_perm_new"), ("sys/shm.h", "__shmid_ds_new"),
                      ("sys/sem.h", "__semid_ds_new"), ("sys/msg.h", "__msqid_ds_new")):
        _edit(root, rel, (r"^struct %s \{\n.*?\n\};\n" % name,
                          lambda m: "#pragma pack(4)\n" + m.group(0) + "#pragma pack()\n", 1))


MACHINE_TAIL = r"""
/*
 * %s
 * the processor types and subtypes of later systems.
 */
#ifndef CPU_ARCH_ABI64_32
#define CPU_ARCH_ABI64_32	0x02000000	/* ABI for 64-bit hardware with 32-bit types; LP32 */
#endif
#ifndef CPU_TYPE_ARM
#define CPU_TYPE_ARM		((cpu_type_t) 12)
#endif
#ifndef CPU_TYPE_ARM64
#define CPU_TYPE_ARM64		(CPU_TYPE_ARM | CPU_ARCH_ABI64)
#define CPU_TYPE_ARM64_32	(CPU_TYPE_ARM | CPU_ARCH_ABI64_32)
#endif
#ifndef CPU_SUBTYPE_MASK
#define CPU_SUBTYPE_MASK	0xff000000	/* mask for feature flags */
#define CPU_SUBTYPE_LIB64	0x80000000	/* 64 bit libraries */
#endif
#ifndef CPU_SUBTYPE_PTRAUTH_ABI
#define CPU_SUBTYPE_PTRAUTH_ABI	0x80000000	/* pointer authentication with versioned ABI */
#endif
#ifndef CPU_SUBTYPE_X86_64_H
#define CPU_SUBTYPE_X86_64_H	((cpu_subtype_t)8)	/* Haswell feature subset */
#endif
#ifndef CPU_SUBTYPE_ARM_ALL
#define CPU_SUBTYPE_ARM_ALL		((cpu_subtype_t) 0)
#define CPU_SUBTYPE_ARM_V4T		((cpu_subtype_t) 5)
#define CPU_SUBTYPE_ARM_V6		((cpu_subtype_t) 6)
#define CPU_SUBTYPE_ARM_V5TEJ		((cpu_subtype_t) 7)
#define CPU_SUBTYPE_ARM_XSCALE		((cpu_subtype_t) 8)
#define CPU_SUBTYPE_ARM_V7		((cpu_subtype_t) 9)
#define CPU_SUBTYPE_ARM_V7F		((cpu_subtype_t) 10)
#define CPU_SUBTYPE_ARM_V7S		((cpu_subtype_t) 11)
#define CPU_SUBTYPE_ARM_V7K		((cpu_subtype_t) 12)
#define CPU_SUBTYPE_ARM_V8		((cpu_subtype_t) 13)
#define CPU_SUBTYPE_ARM_V6M		((cpu_subtype_t) 14)
#define CPU_SUBTYPE_ARM_V7M		((cpu_subtype_t) 15)
#define CPU_SUBTYPE_ARM_V7EM		((cpu_subtype_t) 16)
#define CPU_SUBTYPE_ARM_V8M		((cpu_subtype_t) 17)
#endif
#ifndef CPU_SUBTYPE_ARM64_ALL
#define CPU_SUBTYPE_ARM64_ALL		((cpu_subtype_t) 0)
#define CPU_SUBTYPE_ARM64_V8		((cpu_subtype_t) 1)
#define CPU_SUBTYPE_ARM64E		((cpu_subtype_t) 2)
#define CPU_SUBTYPE_ARM64_PTR_AUTH_MASK	0x0f000000
#define CPU_SUBTYPE_ARM64_PTR_AUTH_VERSION(x)	(((x) & CPU_SUBTYPE_ARM64_PTR_AUTH_MASK) >> 24)
#define CPU_SUBTYPE_ARM64_32_ALL	((cpu_subtype_t) 0)
#define CPU_SUBTYPE_ARM64_32_V8		((cpu_subtype_t) 1)
#endif
"""

LOADER_TAIL = r"""
/*
 * %s
 * the file types, flags, load commands and structures of later systems.
 */
#define	MH_KEXT_BUNDLE	0xb		/* x86_64 kexts */
#define	MH_FILESET	0xc		/* set of Mach-Os */

#define MH_ROOT_SAFE			0x40000
#define MH_SETUID_SAFE			0x80000
#define MH_NO_REEXPORTED_DYLIBS		0x100000
#define	MH_PIE				0x200000
#define	MH_DEAD_STRIPPABLE_DYLIB	0x400000
#define MH_HAS_TLV_DESCRIPTORS		0x800000
#define MH_NO_HEAP_EXECUTION		0x1000000
#define MH_APP_EXTENSION_SAFE		0x02000000
#define	MH_NLIST_OUTOFSYNC_WITH_DYLDINFO 0x04000000
#define	MH_SIM_SUPPORT			0x08000000
#define MH_DYLIB_IN_CACHE		0x80000000

#define LC_RPATH		(0x1c | LC_REQ_DYLD)	/* runpath additions */
#define LC_SEGMENT_SPLIT_INFO	0x1e	/* local of info to split segments */
#define LC_REEXPORT_DYLIB	(0x1f | LC_REQ_DYLD) /* load and re-export dylib */
#define	LC_LAZY_LOAD_DYLIB	0x20	/* delay load of dylib until first use */
#define	LC_ENCRYPTION_INFO	0x21	/* encrypted segment information */
#define	LC_DYLD_INFO		0x22	/* compressed dyld information */
#define	LC_DYLD_INFO_ONLY	(0x22|LC_REQ_DYLD)	/* compressed dyld information only */
#define	LC_LOAD_UPWARD_DYLIB	(0x23 | LC_REQ_DYLD) /* load upward dylib */
#define LC_VERSION_MIN_MACOSX	0x24	/* build for MacOSX min OS version */
#define LC_VERSION_MIN_IPHONEOS	0x25	/* build for iPhoneOS min OS version */
#define LC_FUNCTION_STARTS	0x26	/* compressed table of function start addresses */
#define LC_DYLD_ENVIRONMENT	0x27	/* string for dyld to treat like environment variable */
#define LC_MAIN			(0x28|LC_REQ_DYLD) /* replacement for LC_UNIXTHREAD */
#define LC_DATA_IN_CODE		0x29	/* table of non-instructions in __text */
#define LC_SOURCE_VERSION	0x2A	/* source version used to build binary */
#define LC_DYLIB_CODE_SIGN_DRS	0x2B	/* Code signing DRs copied from linked dylibs */
#define	LC_ENCRYPTION_INFO_64	0x2C	/* 64-bit encrypted segment information */
#define LC_LINKER_OPTION	0x2D	/* linker options in MH_OBJECT files */
#define LC_LINKER_OPTIMIZATION_HINT 0x2E /* optimization hints in MH_OBJECT files */
#define LC_VERSION_MIN_TVOS	0x2F	/* build for AppleTV min OS version */
#define LC_VERSION_MIN_WATCHOS	0x30	/* build for Watch min OS version */
#define LC_NOTE			0x31	/* arbitrary data included within a Mach-O file */
#define LC_BUILD_VERSION	0x32	/* build for platform min OS version */
#define LC_DYLD_EXPORTS_TRIE	(0x33 | LC_REQ_DYLD) /* used with linkedit_data_command, payload is trie */
#define LC_DYLD_CHAINED_FIXUPS	(0x34 | LC_REQ_DYLD) /* used with linkedit_data_command */
#define LC_FILESET_ENTRY	(0x35 | LC_REQ_DYLD) /* used with fileset_entry_command */

#define SG_READ_ONLY		0x10	/* segment is made read-only after fixups */

#define	S_DTRACE_DOF			0xf
#define	S_LAZY_DYLIB_SYMBOL_POINTERS	0x10
#define S_THREAD_LOCAL_REGULAR			0x11
#define S_THREAD_LOCAL_ZEROFILL			0x12
#define S_THREAD_LOCAL_VARIABLES		0x13
#define S_THREAD_LOCAL_VARIABLE_POINTERS	0x14
#define S_THREAD_LOCAL_INIT_FUNCTION_POINTERS	0x15
#define S_INIT_FUNC_OFFSETS			0x16

struct rpath_command {
	uint32_t	cmd;		/* LC_RPATH */
	uint32_t	cmdsize;	/* includes string */
	union lc_str	path;		/* path to add to run path */
};

struct linkedit_data_command {
	uint32_t	cmd;		/* LC_CODE_SIGNATURE, LC_SEGMENT_SPLIT_INFO,
					   LC_FUNCTION_STARTS, LC_DATA_IN_CODE,
					   LC_DYLIB_CODE_SIGN_DRS,
					   LC_LINKER_OPTIMIZATION_HINT,
					   LC_DYLD_EXPORTS_TRIE, or
					   LC_DYLD_CHAINED_FIXUPS. */
	uint32_t	cmdsize;	/* sizeof(struct linkedit_data_command) */
	uint32_t	dataoff;	/* file offset of data in __LINKEDIT segment */
	uint32_t	datasize;	/* file size of data in __LINKEDIT segment */
};

struct fileset_entry_command {
	uint32_t	cmd;		/* LC_FILESET_ENTRY */
	uint32_t	cmdsize;	/* includes entry_id string */
	uint64_t	vmaddr;		/* memory address of the entry */
	uint64_t	fileoff;	/* file offset of the entry */
	union lc_str	entry_id;	/* contained entry id */
	uint32_t	reserved;	/* reserved */
};

struct encryption_info_command {
	uint32_t	cmd;		/* LC_ENCRYPTION_INFO */
	uint32_t	cmdsize;	/* sizeof(struct encryption_info_command) */
	uint32_t	cryptoff;	/* file offset of encrypted range */
	uint32_t	cryptsize;	/* file size of encrypted range */
	uint32_t	cryptid;	/* which enryption system, 0 means not-encrypted yet */
};

struct encryption_info_command_64 {
	uint32_t	cmd;		/* LC_ENCRYPTION_INFO_64 */
	uint32_t	cmdsize;	/* sizeof(struct encryption_info_command_64) */
	uint32_t	cryptoff;	/* file offset of encrypted range */
	uint32_t	cryptsize;	/* file size of encrypted range */
	uint32_t	cryptid;	/* which enryption system, 0 means not-encrypted yet */
	uint32_t	pad;		/* padding to make this struct's size a multiple of 8 bytes */
};

struct version_min_command {
	uint32_t	cmd;		/* LC_VERSION_MIN_MACOSX or LC_VERSION_MIN_IPHONEOS
					   or LC_VERSION_MIN_WATCHOS or LC_VERSION_MIN_TVOS */
	uint32_t	cmdsize;	/* sizeof(struct min_version_command) */
	uint32_t	version;	/* X.Y.Z is encoded in nibbles xxxx.yy.zz */
	uint32_t	sdk;		/* X.Y.Z is encoded in nibbles xxxx.yy.zz */
};

struct build_version_command {
	uint32_t	cmd;		/* LC_BUILD_VERSION */
	uint32_t	cmdsize;	/* sizeof(struct build_version_command) plus
					   ntools * sizeof(struct build_tool_version) */
	uint32_t	platform;	/* platform */
	uint32_t	minos;		/* X.Y.Z is encoded in nibbles xxxx.yy.zz */
	uint32_t	sdk;		/* X.Y.Z is encoded in nibbles xxxx.yy.zz */
	uint32_t	ntools;		/* number of tool entries following this */
};

struct build_tool_version {
	uint32_t	tool;		/* enum for the tool */
	uint32_t	version;	/* version number of the tool */
};

/* Known values for the platform field above. */
#define PLATFORM_MACOS			1
#define PLATFORM_IOS			2
#define PLATFORM_TVOS			3
#define PLATFORM_WATCHOS		4
#define PLATFORM_BRIDGEOS		5
#define PLATFORM_MACCATALYST		6
#define PLATFORM_IOSSIMULATOR		7
#define PLATFORM_TVOSSIMULATOR		8
#define PLATFORM_WATCHOSSIMULATOR	9
#define PLATFORM_DRIVERKIT		10

/* Known values for the tool field above. */
#define TOOL_CLANG	1
#define TOOL_SWIFT	2
#define TOOL_LD		3

struct dyld_info_command {
	uint32_t	cmd;		/* LC_DYLD_INFO or LC_DYLD_INFO_ONLY */
	uint32_t	cmdsize;	/* sizeof(struct dyld_info_command) */
	uint32_t	rebase_off;	/* file offset to rebase info */
	uint32_t	rebase_size;	/* size of rebase info */
	uint32_t	bind_off;	/* file offset to binding info */
	uint32_t	bind_size;	/* size of binding info */
	uint32_t	weak_bind_off;	/* file offset to weak binding info */
	uint32_t	weak_bind_size;	/* size of weak binding info */
	uint32_t	lazy_bind_off;	/* file offset to lazy binding info */
	uint32_t	lazy_bind_size;	/* size of lazy binding infs */
	uint32_t	export_off;	/* file offset to lazy binding info */
	uint32_t	export_size;	/* size of lazy binding infs */
};

#define REBASE_TYPE_POINTER				1
#define REBASE_TYPE_TEXT_ABSOLUTE32			2
#define REBASE_TYPE_TEXT_PCREL32			3
#define REBASE_OPCODE_MASK				0xF0
#define REBASE_IMMEDIATE_MASK				0x0F
#define REBASE_OPCODE_DONE				0x00
#define REBASE_OPCODE_SET_TYPE_IMM			0x10
#define REBASE_OPCODE_SET_SEGMENT_AND_OFFSET_ULEB	0x20
#define REBASE_OPCODE_ADD_ADDR_ULEB			0x30
#define REBASE_OPCODE_ADD_ADDR_IMM_SCALED		0x40
#define REBASE_OPCODE_DO_REBASE_IMM_TIMES		0x50
#define REBASE_OPCODE_DO_REBASE_ULEB_TIMES		0x60
#define REBASE_OPCODE_DO_REBASE_ADD_ADDR_ULEB		0x70
#define REBASE_OPCODE_DO_REBASE_ULEB_TIMES_SKIPPING_ULEB 0x80

#define BIND_TYPE_POINTER				1
#define BIND_TYPE_TEXT_ABSOLUTE32			2
#define BIND_TYPE_TEXT_PCREL32				3
#define BIND_SPECIAL_DYLIB_SELF				 0
#define BIND_SPECIAL_DYLIB_MAIN_EXECUTABLE		-1
#define BIND_SPECIAL_DYLIB_FLAT_LOOKUP			-2
#define BIND_SPECIAL_DYLIB_WEAK_LOOKUP			-3
#define BIND_SYMBOL_FLAGS_WEAK_IMPORT			0x1
#define BIND_SYMBOL_FLAGS_NON_WEAK_DEFINITION		0x8
#define BIND_OPCODE_MASK				0xF0
#define BIND_IMMEDIATE_MASK				0x0F
#define BIND_OPCODE_DONE				0x00
#define BIND_OPCODE_SET_DYLIB_ORDINAL_IMM		0x10
#define BIND_OPCODE_SET_DYLIB_ORDINAL_ULEB		0x20
#define BIND_OPCODE_SET_DYLIB_SPECIAL_IMM		0x30
#define BIND_OPCODE_SET_SYMBOL_TRAILING_FLAGS_IMM	0x40
#define BIND_OPCODE_SET_TYPE_IMM			0x50
#define BIND_OPCODE_SET_ADDEND_SLEB			0x60
#define BIND_OPCODE_SET_SEGMENT_AND_OFFSET_ULEB		0x70
#define BIND_OPCODE_ADD_ADDR_ULEB			0x80
#define BIND_OPCODE_DO_BIND				0x90
#define BIND_OPCODE_DO_BIND_ADD_ADDR_ULEB		0xA0
#define BIND_OPCODE_DO_BIND_ADD_ADDR_IMM_SCALED		0xB0
#define BIND_OPCODE_DO_BIND_ULEB_TIMES_SKIPPING_ULEB	0xC0
#define BIND_OPCODE_THREADED				0xD0
#define BIND_SUBOPCODE_THREADED_SET_BIND_ORDINAL_TABLE_SIZE_ULEB 0x00
#define BIND_SUBOPCODE_THREADED_APPLY			0x01

#define EXPORT_SYMBOL_FLAGS_KIND_MASK			0x03
#define EXPORT_SYMBOL_FLAGS_KIND_REGULAR		0x00
#define EXPORT_SYMBOL_FLAGS_KIND_THREAD_LOCAL		0x01
#define EXPORT_SYMBOL_FLAGS_KIND_ABSOLUTE		0x02
#define EXPORT_SYMBOL_FLAGS_WEAK_DEFINITION		0x04
#define EXPORT_SYMBOL_FLAGS_REEXPORT			0x08
#define EXPORT_SYMBOL_FLAGS_STUB_AND_RESOLVER		0x10

struct linker_option_command {
	uint32_t	cmd;		/* LC_LINKER_OPTION only used in MH_OBJECT filetypes */
	uint32_t	cmdsize;
	uint32_t	count;		/* number of strings */
	/* concatenation of zero terminated UTF8 strings. Zero filled at end to align */
};

struct entry_point_command {
	uint32_t	cmd;		/* LC_MAIN only used in MH_EXECUTE filetypes */
	uint32_t	cmdsize;	/* 24 */
	uint64_t	entryoff;	/* file (__TEXT) offset of main() */
	uint64_t	stacksize;	/* if not zero, initial stack size */
};

struct source_version_command {
	uint32_t	cmd;		/* LC_SOURCE_VERSION */
	uint32_t	cmdsize;	/* 16 */
	uint64_t	version;	/* A.B.C.D.E packed as a24.b10.c10.d10.e10 */
};

struct data_in_code_entry {
	uint32_t	offset;		/* from mach_header to start of data range */
	uint16_t	length;		/* number of bytes in data range */
	uint16_t	kind;		/* a DICE_KIND_* value */
};
#define DICE_KIND_DATA			0x0001
#define DICE_KIND_JUMP_TABLE8		0x0002
#define DICE_KIND_JUMP_TABLE16		0x0003
#define DICE_KIND_JUMP_TABLE32		0x0004
#define DICE_KIND_ABS_JUMP_TABLE32	0x0005

struct tlv_descriptor {
	void		*(*thunk)(struct tlv_descriptor *);
	unsigned long	key;
	unsigned long	offset;
};

struct note_command {
	uint32_t	cmd;		/* LC_NOTE */
	uint32_t	cmdsize;	/* sizeof(struct note_command) */
	char		data_owner[16];	/* owner name for this LC_NOTE */
	uint64_t	offset;		/* file offset of this data */
	uint64_t	size;		/* length of data region */
};
"""


def _macho(root):
    """Add the processor types and the load commands of later systems."""
    _edit(root, "mach/machine.h",
          (r"\n#endif\t/\* _MACH_MACHINE_H_ \*/",
           lambda m: MACHINE_TAIL % (NOTE + "arm64 and") + m.group(0), 1))
    _edit(root, "mach-o/loader.h",
          (r"\n#endif /\* _MACHO_LOADER_H_ \*/",
           lambda m: LOADER_TAIL % (NOTE + "64-bit Mach-O:") + m.group(0), 1))


# Interfaces that macOS 10.6 to 11 added. The symbols are in the
# libraries of macOS 11 with these names.
POSIX2008 = "#if !defined(_ANSI_SOURCE) && (!defined(_POSIX_C_SOURCE) || _POSIX_C_SOURCE >= 200809L)"
DARWIN_ONLY = "#if !defined(_ANSI_SOURCE) && !defined(_POSIX_C_SOURCE)"

NEW_APIS = {
    "stdio.h": POSIX2008 + r"""
#ifndef _SSIZE_T
#define _SSIZE_T
typedef __darwin_ssize_t	ssize_t;
#endif
__BEGIN_DECLS
int	dprintf(int, const char * __restrict, ...) __printflike(2, 3);
int	vdprintf(int, const char * __restrict, va_list) __printflike(2, 0);
ssize_t	getdelim(char ** __restrict, size_t * __restrict, int, FILE * __restrict);
ssize_t	getline(char ** __restrict, size_t * __restrict, FILE * __restrict);
FILE	*fmemopen(void * __restrict, size_t, const char * __restrict);
FILE	*open_memstream(char **, size_t *);
int	renameat(int, const char *, int, const char *);
__END_DECLS
#endif
""",
    "stdlib.h": r"""#if !defined(_ANSI_SOURCE)
__BEGIN_DECLS
int	posix_memalign(void **, size_t, size_t);
__END_DECLS
#endif
#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L) || \
    (defined(__cplusplus) && __cplusplus >= 201703L) || \
    (!defined(_ANSI_SOURCE) && !defined(_POSIX_C_SOURCE))
__BEGIN_DECLS
void	*aligned_alloc(size_t, size_t);
__END_DECLS
#endif
""" + DARWIN_ONLY + r"""
__BEGIN_DECLS
void	arc4random_buf(void *, size_t);
__uint32_t arc4random_uniform(__uint32_t);
int	mkostemp(char *, int);
int	mkostemps(char *, int, int);
__END_DECLS
#endif
""",
    "string.h": POSIX2008 + r"""
__BEGIN_DECLS
char	*stpncpy(char * __restrict, const char * __restrict, size_t);
char	*strndup(const char *, size_t);
size_t	strnlen(const char *, size_t);
__END_DECLS
#endif
""" + DARWIN_ONLY + r"""
__BEGIN_DECLS
void	*memmem(const void *, size_t, const void *, size_t);
int	timingsafe_bcmp(const void *, const void *, size_t);
__END_DECLS
#endif
""",
    "wchar.h": POSIX2008 + r"""
__BEGIN_DECLS
wchar_t	*wcsdup(const wchar_t *);
size_t	wcsnlen(const wchar_t *, size_t);
int	wcscasecmp(const wchar_t *, const wchar_t *);
int	wcsncasecmp(const wchar_t *, const wchar_t *, size_t n);
__END_DECLS
#endif
""",
    "time.h": r"""#if !defined(_ANSI_SOURCE)
#ifndef _CLOCKID_T
#define _CLOCKID_T
typedef enum {
	_CLOCK_REALTIME = 0,
	_CLOCK_MONOTONIC = 6,
	_CLOCK_MONOTONIC_RAW = 4,
	_CLOCK_MONOTONIC_RAW_APPROX = 5,
	_CLOCK_UPTIME_RAW = 8,
	_CLOCK_UPTIME_RAW_APPROX = 9,
	_CLOCK_PROCESS_CPUTIME_ID = 12,
	_CLOCK_THREAD_CPUTIME_ID = 16
} clockid_t;
#define CLOCK_REALTIME _CLOCK_REALTIME
#define CLOCK_MONOTONIC _CLOCK_MONOTONIC
#define CLOCK_PROCESS_CPUTIME_ID _CLOCK_PROCESS_CPUTIME_ID
#define CLOCK_THREAD_CPUTIME_ID _CLOCK_THREAD_CPUTIME_ID
#ifndef _POSIX_C_SOURCE
#define CLOCK_MONOTONIC_RAW _CLOCK_MONOTONIC_RAW
#define CLOCK_MONOTONIC_RAW_APPROX _CLOCK_MONOTONIC_RAW_APPROX
#define CLOCK_UPTIME_RAW _CLOCK_UPTIME_RAW
#define CLOCK_UPTIME_RAW_APPROX _CLOCK_UPTIME_RAW_APPROX
#endif
#endif /* _CLOCKID_T */
__BEGIN_DECLS
int	clock_getres(clockid_t, struct timespec *);
int	clock_gettime(clockid_t, struct timespec *);
int	clock_settime(clockid_t, const struct timespec *);
#ifndef _POSIX_C_SOURCE
__uint64_t clock_gettime_nsec_np(clockid_t);
#endif
__END_DECLS
#endif
#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L) || \
    (defined(__cplusplus) && __cplusplus >= 201703L) || \
    (!defined(_ANSI_SOURCE) && !defined(_POSIX_C_SOURCE))
#define TIME_UTC	1	/* time elapsed since epoch */
__BEGIN_DECLS
int	timespec_get(struct timespec *, int);
__END_DECLS
#endif
""",
    "sys/fcntl.h": r"""#ifndef O_CLOEXEC
#define	O_CLOEXEC	0x01000000	/* implicitly set FD_CLOEXEC */
#endif
#ifndef F_DUPFD_CLOEXEC
#define	F_DUPFD_CLOEXEC	67	/* mark the dup with FD_CLOEXEC */
#endif
#ifndef _POSIX_C_SOURCE
#define	O_NOFOLLOW_ANY	0x20000000	/* no symlinks allowed in path */
#define	F_SETNOSIGPIPE	73	/* No SIGPIPE generated on EPIPE */
#define	F_GETNOSIGPIPE	74	/* Status of SIGPIPE for this fd */
#define	F_BARRIERFSYNC	85	/* fsync + issue barrier to drive */
#endif
#ifndef AT_FDCWD
#define	AT_FDCWD		-2
#define	AT_EACCESS		0x0010	/* Use effective ids in access check */
#define	AT_SYMLINK_NOFOLLOW	0x0020	/* Act on the symlink itself not the target */
#define	AT_SYMLINK_FOLLOW	0x0040	/* Act on target of symlink */
#define	AT_REMOVEDIR		0x0080	/* Path refers to directory */
#ifndef _POSIX_C_SOURCE
#define	AT_REALDEV		0x0200	/* Return real device inodes resides on for fstatat(2) */
#define	AT_FDONLY		0x0400	/* Use only the fd and Ignore the path for fstatat(2) */
#endif
#endif
__BEGIN_DECLS
int	openat(int, const char *, int, ...);
__END_DECLS
""",
    "sys/stat.h": r"""#if !defined(_ANSI_SOURCE)
#ifndef UTIME_NOW
#define	UTIME_NOW	-1
#define	UTIME_OMIT	-2
#endif
__BEGIN_DECLS
int	fchmodat(int, const char *, mode_t, int);
int	fstatat(int, const char *, struct stat *, int) __DARWIN_INODE64(fstatat);
int	mkdirat(int, const char *, mode_t);
int	futimens(int, const struct timespec[2]);
int	utimensat(int, const char *, const struct timespec[2], int);
__END_DECLS
#endif
""",
    "unistd.h": r"""#if !defined(_ANSI_SOURCE) && (!defined(_POSIX_C_SOURCE) || defined(_DARWIN_C_SOURCE))
#ifndef _SC_NPROCESSORS_CONF
#define	_SC_NPROCESSORS_CONF		57
#define	_SC_NPROCESSORS_ONLN		58
#endif
#ifndef _SC_PHYS_PAGES
#define	_SC_PHYS_PAGES			200
#endif
#endif
#if !defined(_ANSI_SOURCE)
__BEGIN_DECLS
int	faccessat(int, const char *, int, int);
int	fchownat(int, const char *, uid_t, gid_t, int);
int	linkat(int, const char *, int, const char *, int);
ssize_t	readlinkat(int, const char *, char *, size_t);
int	symlinkat(const char *, int, const char *);
int	unlinkat(int, const char *, int);
__END_DECLS
#endif
""",
    "mach-o/getsect.h": r"""#ifndef KERNEL
#include <stdint.h>
__BEGIN_DECLS
#ifndef __LP64__
uint8_t *getsectiondata(const struct mach_header *, const char *, const char *, unsigned long *);
uint8_t *getsegmentdata(const struct mach_header *, const char *, unsigned long *);
#else
uint8_t *getsectiondata(const struct mach_header_64 *, const char *, const char *, unsigned long *);
uint8_t *getsegmentdata(const struct mach_header_64 *, const char *, unsigned long *);
#endif
__END_DECLS
#endif
""",
    "sys/random.h": r"""#ifndef KERNEL
#include <sys/_types.h>
__BEGIN_DECLS
int	getentropy(void *, __darwin_size_t);
__END_DECLS
#endif
""",
    "dirent.h": r"""#ifndef KERNEL
__BEGIN_DECLS
DIR	*fdopendir(int) __DARWIN_ALIAS_I(fdopendir);
__END_DECLS
#endif
""",
    "pthread.h": DARWIN_ONLY + r"""
__BEGIN_DECLS
int	pthread_setname_np(const char *);
int	pthread_getname_np(pthread_t, char *, size_t);
int	pthread_threadid_np(pthread_t, __uint64_t *);
int	pthread_jit_write_protect_supported_np(void);
void	pthread_jit_write_protect_np(int);
__END_DECLS
#endif
""",
    "sys/mman.h": r"""#ifndef _POSIX_C_SOURCE
#ifndef MAP_ANONYMOUS
#define	MAP_ANONYMOUS	MAP_ANON
#endif
#define	MAP_JIT			0x0800	/* Allocate a region that will be used for JIT purposes */
#define	MAP_RESILIENT_CODESIGN	0x2000	/* no code-signing failures */
#define	MAP_RESILIENT_MEDIA	0x4000	/* no backing-store failures */
#if defined(__x86_64__)
#define	MAP_32BIT		0x8000	/* Return virtual addresses <4G only */
#endif
#define	MAP_TRANSLATED_ALLOW_EXECUTE 0x20000 /* allow execute in translated processes */
#define	MAP_UNIX03		0x40000	/* UNIX03 compliance */
#endif
""",
}


def _new_apis(root):
    """Declare the common interfaces that macOS 10.6 to 11 added to the C library."""
    # read_random() is a kernel interface; its u_int type is not known here.
    _edit(root, "sys/random.h",
          (r"^#ifdef __APPLE_API_UNSTABLE\n", "#if defined(KERNEL) && defined(__APPLE_API_UNSTABLE)\n", 1))
    for rel, text in NEW_APIS.items():
        _edit(root, rel, (r"\n#endif[^\n]*\s*\Z",
                          lambda m, text=text: "\n/* " + NOTE + "interfaces of "
                          "macOS 10.6 to 11. */\n" + text + m.group(0), 1))


QOS_H = """
#include <sys/cdefs.h>

/*
 * The quality-of-service classes of macOS 10.10 and later. A
 * dispatch_get_global_queue() identifier can also be one of these
 * classes.
 */
#define __QOS_ENUM(name, type, ...) enum { __VA_ARGS__ }; typedef type name##_t
__QOS_ENUM(qos_class, unsigned int,
	QOS_CLASS_USER_INTERACTIVE = 0x21,
	QOS_CLASS_USER_INITIATED = 0x19,
	QOS_CLASS_DEFAULT = 0x15,
	QOS_CLASS_UTILITY = 0x11,
	QOS_CLASS_BACKGROUND = 0x09,
	QOS_CLASS_UNSPECIFIED = 0x00,
);
#undef __QOS_ENUM

#define QOS_MIN_RELATIVE_PRIORITY (-15)
"""


def _qos(root):
    """Write sys/qos.h, which <dispatch/dispatch.h> includes."""
    if os.path.exists(_path(root, "sys/qos.h")):
        raise RuntimeError("darwin.py: the base already has sys/qos.h")
    _write(root, "sys/qos.h", _new("sys/qos.h", QOS_H))


def _pragmas(root):
    """Change "#pragma options align=mac68k" to "#pragma pack(push, 2)".

    Clang does not know the mac68k alignment for 64-bit targets. The
    64-bit headers of Apple use pack(2), which gives the same layout.
    """
    inc = os.path.join(root, INC)
    for d, _, files in os.walk(inc):
        for n in files:
            if not n.endswith(".h"):
                continue
            p = os.path.join(d, n)
            if os.path.islink(p):
                continue
            rel = os.path.relpath(p, inc)
            text = _read(root, rel)
            if "align=mac68k" not in text:
                continue
            opened = len(re.findall(r"^\s*#\s*pragma\s+options\s+align\s*=\s*mac68k", text, re.M))
            closed = len(re.findall(r"^\s*#\s*pragma\s+options\s+align\s*=\s*reset", text, re.M))
            if opened != closed:
                raise RuntimeError("darwin.py: %s: %d mac68k and %d reset pragmas"
                                   % (rel, opened, closed))
            text = re.sub(r"^(\s*#\s*pragma\s+)options\s+align\s*=\s*mac68k",
                          r"\1pack(push, 2)", text, flags=re.M)
            text = re.sub(r"^(\s*#\s*pragma\s+)options\s+align\s*=\s*reset",
                          r"\1pack(pop)", text, flags=re.M)
            _write(root, rel, text)


# ---------------------------------------------------------------------------
# TargetConditionals.h

TC_ARM64 = r"""     #elif defined(__arm64__)
        /* %s */
        #define TARGET_CPU_PPC          0
        #define TARGET_CPU_PPC64        0
        #define TARGET_CPU_68K          0
        #define TARGET_CPU_X86          0
        #define TARGET_CPU_X86_64       0
        #define TARGET_CPU_ARM          0
        #define TARGET_CPU_ARM64        1
        #define TARGET_CPU_MIPS         0
        #define TARGET_CPU_SPARC        0
        #define TARGET_CPU_ALPHA        0
        #define TARGET_RT_MAC_CFM       0
        #define TARGET_RT_MAC_MACHO     1
        #define TARGET_RT_LITTLE_ENDIAN 1
        #define TARGET_RT_BIG_ENDIAN    0
        #define TARGET_RT_64_BIT        1
"""

TC_TAIL = r"""
/*
 * %s
 * the names of later versions of this file. This SDK is for macOS only.
 */
#ifndef TARGET_CPU_ARM64
#define TARGET_CPU_ARM64            0
#endif
#ifndef TARGET_OS_OSX
#define TARGET_OS_OSX               1
#endif
#ifndef TARGET_OS_IOS
#define TARGET_OS_IOS               0
#endif
#ifndef TARGET_OS_TV
#define TARGET_OS_TV                0
#endif
#ifndef TARGET_OS_WATCH
#define TARGET_OS_WATCH             0
#endif
#ifndef TARGET_OS_BRIDGE
#define TARGET_OS_BRIDGE            0
#endif
#ifndef TARGET_OS_MACCATALYST
#define TARGET_OS_MACCATALYST       0
#endif
#ifndef TARGET_OS_UIKITFORMAC
#define TARGET_OS_UIKITFORMAC       0
#endif
#ifndef TARGET_OS_DRIVERKIT
#define TARGET_OS_DRIVERKIT         0
#endif
#ifndef TARGET_OS_SIMULATOR
#define TARGET_OS_SIMULATOR         0
#endif
#ifndef TARGET_OS_NANO
#define TARGET_OS_NANO              0
#endif
#ifndef TARGET_OS_LINUX
#define TARGET_OS_LINUX             0
#endif
#ifndef TARGET_OS_WINDOWS
#define TARGET_OS_WINDOWS           0
#endif
#ifndef TARGET_ABI_USES_IOS_VALUES
#if TARGET_CPU_ARM64
#define TARGET_ABI_USES_IOS_VALUES  1
#else
#define TARGET_ABI_USES_IOS_VALUES  0
#endif
#endif
"""


def _target_conditionals(root):
    """Add arm64 and the TARGET_OS_ names of later systems to TargetConditionals.h."""
    _edit(root, "TargetConditionals.h",
          (r"^     #elif defined\(__arm__\) \n",
           lambda m: TC_ARM64 % (NOTE + "arm64.") + m.group(0), 1),
          (r"\n#endif  /\* __TARGETCONDITIONALS__ \*/",
           lambda m: TC_TAIL % (NOTE + "arm64 and") + m.group(0), 1))


# ---------------------------------------------------------------------------
# AvailabilityMacros.h, Availability.h and AvailabilityInternal.h

# (name suffix, value) of the macOS versions after 10.6.
MAC_VERSIONS = [
    ("10_7", 1070), ("10_8", 1080), ("10_9", 1090), ("10_10", 101000),
    ("10_10_2", 101002), ("10_10_3", 101003), ("10_11", 101100),
    ("10_11_2", 101102), ("10_11_3", 101103), ("10_11_4", 101104),
    ("10_12", 101200), ("10_12_1", 101201), ("10_12_2", 101202),
    ("10_12_4", 101204), ("10_13", 101300), ("10_13_1", 101301),
    ("10_13_2", 101302), ("10_13_4", 101304), ("10_14", 101400),
    ("10_14_1", 101401), ("10_14_4", 101404), ("10_14_5", 101405),
    ("10_14_6", 101406), ("10_15", 101500), ("10_15_1", 101501),
    ("10_15_4", 101504), ("10_16", 101600),
]

# The major versions after 10.6 for the AVAILABLE_... macros.
MAJOR_VERSIONS = ["10_7", "10_8", "10_9", "10_10", "10_11", "10_12",
                  "10_13", "10_14", "10_15"]


def _availability_macros_tail():
    """Return the AVAILABLE_ and DEPRECATED_ macros for macOS 10.7 to 11.0."""
    out = ["", "/*", " * " + NOTE + "macros for", " * Mac OS X 10.7 to macOS 11.0.", " */"]
    names = [("MAC_OS_X_VERSION_" + v, v) for v in MAJOR_VERSIONS]
    names.append(("MAC_OS_VERSION_11_0", "11_0"))
    for const, v in names:
        avail = "AVAILABLE_MAC_OS_X_VERSION_%s_AND_LATER" % v
        if v == "11_0":
            avail = "AVAILABLE_MAC_OS_VERSION_11_0_AND_LATER"
        out += ["#if MAC_OS_X_VERSION_MAX_ALLOWED < %s" % const,
                "    #define %s     UNAVAILABLE_ATTRIBUTE" % avail,
                "#elif MAC_OS_X_VERSION_MIN_REQUIRED < %s" % const,
                "    #define %s     WEAK_IMPORT_ATTRIBUTE" % avail,
                "#else",
                "    #define %s" % avail,
                "#endif"]
        dep = ("DEPRECATED_IN_MAC_OS_X_VERSION_%s_AND_LATER" % v if v != "11_0"
               else "DEPRECATED_IN_MAC_OS_VERSION_11_0_AND_LATER")
        out += ["#if MAC_OS_X_VERSION_MIN_REQUIRED >= %s" % const,
                "    #define %s    DEPRECATED_ATTRIBUTE" % dep,
                "#else",
                "    #define %s" % dep,
                "#endif",
                "#define %s_BUT_DEPRECATED    DEPRECATED_ATTRIBUTE" % avail]
    # AVAILABLE_..._A_AND_LATER_BUT_DEPRECATED_IN_..._B for B from 10.7, as
    # NS_DEPRECATED_MAC(A, B) of Foundation and AppKit asks for them.
    olds = ["10_0", "10_1", "10_2", "10_3", "10_4", "10_5", "10_6"]
    for i, dep in enumerate(MAJOR_VERSIONS):
        for intro in olds + MAJOR_VERSIONS[:i]:
            name = ("AVAILABLE_MAC_OS_X_VERSION_%s_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_%s"
                    % (intro, dep))
            out += ["#ifndef " + name,
                    "#if MAC_OS_X_VERSION_MIN_REQUIRED >= MAC_OS_X_VERSION_%s" % dep,
                    "    #define %s    DEPRECATED_ATTRIBUTE" % name,
                    "#else",
                    "    #define %s    AVAILABLE_MAC_OS_X_VERSION_%s_AND_LATER" % (name, intro),
                    "#endif",
                    "#endif"]
    out += ["#ifndef DEPRECATED_MSG_ATTRIBUTE",
            "    #define DEPRECATED_MSG_ATTRIBUTE(s) __attribute__((deprecated(s)))",
            "#endif",
            "#ifndef UNAVAILABLE_ATTRIBUTE",
            "    #define UNAVAILABLE_ATTRIBUTE __attribute__((unavailable))",
            "#endif",
            "#include <Availability.h>", ""]
    return "\n".join(out)


def _availability_macros(root):
    """Add the macOS versions 10.7 to 11.0 to AvailabilityMacros.h."""
    consts = "".join("#define MAC_OS_X_VERSION_%s %d\n" % (v, n) for v, n in MAC_VERSIONS)
    consts += "#define MAC_OS_VERSION_11_0 110000\n"
    _edit(root, "AvailabilityMacros.h",
          (r"^#define MAC_OS_X_VERSION_10_6 1060\n",
           lambda m: m.group(0) + "/* " + NOTE + "later versions. */\n" + consts, 1),
          (r"^        #elif __arm__\n",
           "        #elif __arm64__\n"
           "            #define MAC_OS_X_VERSION_MIN_REQUIRED MAC_OS_VERSION_11_0\n"
           r"\g<0>", 1),
          (r"\n#endif  /\* __AVAILABILITYMACROS__ \*/",
           lambda m: _availability_macros_tail() + m.group(0), 1))


IPHONE_VERSIONS = ["2_0", "2_1", "2_2", "3_0", "3_1", "3_2", "4_0", "4_1",
                   "4_2", "4_3", "5_0", "5_1", "6_0", "6_1", "7_0", "7_1",
                   "8_0", "8_1", "8_2", "8_3", "8_4", "9_0", "9_1", "9_2",
                   "9_3", "10_0", "10_1", "10_2", "10_3", "11_0", "11_1",
                   "11_2", "11_3", "11_4", "12_0", "12_1", "12_2", "12_3",
                   "12_4", "13_0", "13_1", "13_2", "13_3", "13_4", "13_5",
                   "13_6", "13_7", "14_0", "14_1", "14_2", "14_3", "14_5"]


def _version_value(v, major_digits):
    """Return the Apple number of the version V ("10_15_4"), as in __MAC_10_15_4."""
    parts = [int(x) for x in v.split("_")] + [0, 0]
    major, minor, patch = parts[0], parts[1], parts[2]
    if major_digits == "mac" and major == 10 and minor < 10:
        return major * 100 + minor * 10 + patch
    return major * 10000 + minor * 100 + patch


def _availability_h():
    """Return the text of Availability.h."""
    lines = []
    macs = ["10_%d" % i for i in range(0, 7)] + [v for v, _ in MAC_VERSIONS]
    macs += ["11_0", "11_1", "11_3"]
    for v in macs:
        lines.append("#define __MAC_%s %d" % (v, _version_value(v, "mac")))
    for v in IPHONE_VERSIONS:
        lines.append("#define __IPHONE_%s %d" % (v, _version_value(v, "ios")))
    for prefix, versions in (("__TVOS_", ["9_0", "9_1", "9_2", "10_0", "10_1", "10_2",
                                          "11_0", "11_1", "11_2", "11_3", "11_4",
                                          "12_0", "12_1", "12_2", "12_3", "12_4",
                                          "13_0", "13_2", "13_3", "13_4", "14_0",
                                          "14_1", "14_2", "14_3", "14_5"]),
                             ("__WATCHOS_", ["1_0", "2_0", "2_1", "2_2", "3_0", "3_1",
                                             "3_1_1", "3_2", "4_0", "4_1", "4_2", "4_3",
                                             "5_0", "5_1", "5_2", "5_3", "6_0", "6_1",
                                             "6_2", "7_0", "7_1", "7_2", "7_3", "7_4"])):
        for v in versions:
            lines.append("#define %s%s %d" % (prefix, v, _version_value(v, "ios")))
    consts = "\n".join(lines)
    return _new("Availability.h", r"""
/*
 * The version numbers of the Apple systems, and macros that tell on which
 * versions an interface is available. This SDK is for macOS: the macros
 * for the other systems have no effect.
 */

%s

#define __DRIVERKIT_19_0 190000
#define __DRIVERKIT_20_0 200000

#define __API_TO_BE_DEPRECATED 100000

#include <AvailabilityInternal.h>
""" % consts)


AVAILABILITY_INTERNAL = r"""
/*
 * The deployment target. The compiler gives it from -mmacosx-version-min
 * or from the target (for example arm64-apple-macos11).
 */
#ifndef __MAC_OS_X_VERSION_MIN_REQUIRED
    #ifdef __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__
        #define __MAC_OS_X_VERSION_MIN_REQUIRED __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__
    #elif defined(__arm64__)
        #define __MAC_OS_X_VERSION_MIN_REQUIRED __MAC_11_0
    #elif defined(__x86_64__)
        #define __MAC_OS_X_VERSION_MIN_REQUIRED __MAC_10_6
    #else
        #define __MAC_OS_X_VERSION_MIN_REQUIRED __MAC_10_4
    #endif
#endif

/* This SDK has the interfaces of macOS 11.0. */
#ifndef __MAC_OS_X_VERSION_MAX_ALLOWED
    #if __MAC_OS_X_VERSION_MIN_REQUIRED > __MAC_11_0
        #define __MAC_OS_X_VERSION_MAX_ALLOWED __MAC_OS_X_VERSION_MIN_REQUIRED
    #else
        #define __MAC_OS_X_VERSION_MAX_ALLOWED __MAC_11_0
    #endif
#endif

#ifndef __OS_AVAILABILITY_MSG
#define __AVAILABILITY_INTERNAL_DEPRECATED		__attribute__((deprecated))
#define __AVAILABILITY_INTERNAL_DEPRECATED_MSG(_msg)	__attribute__((deprecated(_msg)))
#define __AVAILABILITY_INTERNAL_UNAVAILABLE		__attribute__((unavailable))
#define __AVAILABILITY_INTERNAL_WEAK_IMPORT		__attribute__((weak_import))
#define __AVAILABILITY_INTERNAL_REGULAR
#endif

/*
 * The macros of the C library and of the frameworks. In this SDK they have
 * no effect: the stub libraries have all the symbols of macOS 11.
 */
#define __OSX_AVAILABLE_STARTING(_osx, _ios)
#define __OSX_AVAILABLE_BUT_DEPRECATED(_osxIntro, _osxDep, _iosIntro, _iosDep)
#define __OSX_AVAILABLE_BUT_DEPRECATED_MSG(_osxIntro, _osxDep, _iosIntro, _iosDep, _msg)
#define __OSX_AVAILABLE(_vers)
#define __OSX_DEPRECATED(_start, _dep, _msg)
#define __OSX_UNAVAILABLE
#define __OSX_EXTENSION_UNAVAILABLE(_msg)
#define __IOS_AVAILABLE(_vers)
#define __IOS_DEPRECATED(_start, _dep, _msg)
#define __IOS_UNAVAILABLE
#define __IOS_PROHIBITED
#define __IOS_EXTENSION_UNAVAILABLE(_msg)
#define __TVOS_AVAILABLE(_vers)
#define __TVOS_DEPRECATED(_start, _dep, _msg)
#define __TVOS_UNAVAILABLE
#define __TVOS_PROHIBITED
#define __WATCHOS_AVAILABLE(_vers)
#define __WATCHOS_DEPRECATED(_start, _dep, _msg)
#define __WATCHOS_UNAVAILABLE
#define __WATCHOS_PROHIBITED
#define __SWIFT_UNAVAILABLE
#define __SWIFT_UNAVAILABLE_MSG(_msg)
#define __API_AVAILABLE(...)
#define __API_AVAILABLE_BEGIN(...)
#define __API_AVAILABLE_END
#define __API_DEPRECATED(...)
#define __API_DEPRECATED_WITH_REPLACEMENT(...)
#define __API_DEPRECATED_BEGIN(...)
#define __API_DEPRECATED_END
#define __API_DEPRECATED_WITH_REPLACEMENT_BEGIN(...)
#define __API_DEPRECATED_WITH_REPLACEMENT_END
#define __API_UNAVAILABLE(...)
#define __API_UNAVAILABLE_BEGIN(...)
#define __API_UNAVAILABLE_END
#define __SPI_AVAILABLE(...)
#define __SPI_DEPRECATED(...)
#define __SPI_DEPRECATED_WITH_REPLACEMENT(...)
#define __SPI_AVAILABLE_BEGIN(...)
#define __SPI_AVAILABLE_END

#ifndef API_AVAILABLE
#define API_AVAILABLE(...)
#define API_AVAILABLE_BEGIN(...)
#define API_AVAILABLE_END
#define API_DEPRECATED(...)
#define API_DEPRECATED_WITH_REPLACEMENT(...)
#define API_DEPRECATED_BEGIN(...)
#define API_DEPRECATED_END
#define API_DEPRECATED_WITH_REPLACEMENT_BEGIN(...)
#define API_DEPRECATED_WITH_REPLACEMENT_END
#define API_UNAVAILABLE(...)
#define API_UNAVAILABLE_BEGIN(...)
#define API_UNAVAILABLE_END
#define SPI_AVAILABLE(...)
#define SPI_DEPRECATED(...)
#define SPI_DEPRECATED_WITH_REPLACEMENT(...)
#endif
"""


def _availability(root):
    """Write Availability.h and AvailabilityInternal.h, and change AvailabilityMacros.h."""
    for rel in ("Availability.h", "AvailabilityInternal.h"):
        if os.path.exists(_path(root, rel)):
            raise RuntimeError("darwin.py: the base already has %s" % rel)
    _write(root, "Availability.h", _availability_h())
    _write(root, "AvailabilityInternal.h",
           _new("AvailabilityInternal.h", AVAILABILITY_INTERNAL))
    _availability_macros(root)


# ---------------------------------------------------------------------------
# Objective-C

def _objc(root):
    """Change objc/objc.h for the 64-bit compilers.

    BOOL is a bool on arm64, as the compiler tells with __OBJC_BOOL_IS_BOOL.
    YES and NO are the keywords __objc_yes and __objc_no when the compiler
    has them, so that @YES and @NO are boxed literals.
    """
    _edit(root, "objc/objc.h",
          (r"^typedef signed char\t\tBOOL; \n",
           "/* " + NOTE + "BOOL is bool on arm64. */\n"
           "#if defined(__OBJC_BOOL_IS_BOOL) && __OBJC_BOOL_IS_BOOL\n"
           "#define OBJC_BOOL_IS_BOOL 1\n"
           "#ifdef __cplusplus\ntypedef bool BOOL;\n#else\ntypedef _Bool BOOL;\n#endif\n"
           "#else\n#define OBJC_BOOL_IS_BOOL 0\n\\g<0>#endif\n", 1),
          (r"^#define YES +\(BOOL\)1\n#define NO +\(BOOL\)0\n",
           "/* " + NOTE + "@YES and @NO need the keywords. */\n"
           "#if __has_feature(objc_bool)\n"
           "#define YES __objc_yes\n#define NO  __objc_no\n"
           "#else\n#define YES ((BOOL)1)\n#define NO  ((BOOL)0)\n#endif\n", 1))


# ---------------------------------------------------------------------------

def apply(root):
    """Change the Darwin headers of ROOT/usr/include for x86_64 and arm64 macOS 11."""
    _cdefs(root)
    _dispatch(root)
    _lp64(root)
    _arm_headers(root)
    _inode64(root)
    _abi(root)
    _sockets_ipc(root)
    _macho(root)
    _new_apis(root)
    _pragmas(root)
    _target_conditionals(root)
    _availability(root)
    _objc(root)
    _qos(root)
