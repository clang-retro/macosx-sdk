#!/usr/bin/env python3
"""Generate clapack.h, the C interface to LAPACK of vecLib.

Usage: gen-clapack.py CLAPACK_H

CLAPACK_H is clapack.h of CLAPACK 3.2.1 from netlib
(https://www.netlib.org/clapack/clapack.h). f2c made it from the
Fortran sources of LAPACK, and it is under the LAPACK license
(LICENSES/LAPACK.txt). The script reads it and the exports of
libLAPACK.dylib and libBLAS.dylib (and of vecLib in 10.2), and writes
frameworks/vecLib.framework/Headers/clapack.h with these changes:

  - It keeps only the functions that a release of Mac OS X exports, and
    gives each one the availability of the first release that exports
    it. The functions of 10.6 and 10.7 are in a block of
    MAC_OS_X_VERSION_MAX_ALLOWED.
  - It adds the functions of EXTRA. vecLib exports them, but CLAPACK
    3.2.1 does not have them, because LAPACK removed them after
    LAPACK 3.0.
  - It uses the type names of vecLib (__CLPK_integer, __CLPK_real and
    the others) in place of the f2c names (integer, real and the
    others), so that the header does not define the short f2c names.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import exports  # noqa: E402

OUT = os.path.join(ROOT, "frameworks", "vecLib.framework", "Headers", "clapack.h")
RELEASES = ["10.0", "10.1", "10.2", "10.3", "10.4", "10.5", "10.6", "10.7"]

# The releases whose functions are in a block of
# MAC_OS_X_VERSION_MAX_ALLOWED: the AvailabilityMacros.h of the earlier
# releases does not define their availability macros.
GUARDED = {"10.6": "1060", "10.7": "1070"}

# The f2c type names of CLAPACK, and the vecLib names that replace them.
TYPES = {
    "integer": "__CLPK_integer",
    "logical": "__CLPK_logical",
    "real": "__CLPK_real",
    "doublereal": "__CLPK_doublereal",
    "complex": "__CLPK_complex",
    "doublecomplex": "__CLPK_doublecomplex",
    "L_fp": "__CLPK_L_fp",
    "ftnlen": "__CLPK_ftnlen",
    "VOID": "void",
}

# Functions of LAPACK 3.0 that vecLib exports and that CLAPACK 3.2.1
# does not have: the name, the return type and the arguments, with the
# f2c type names. DLASD9 and SLASD9 find the square roots of the roots
# of the secular equation, for DLASDA and SLASDA of LAPACK 3.0.
EXTRA = [
    ("dlasd9_", "int", "integer *icompq, integer *ldu, integer *k, doublereal *d__, "
     "doublereal *z__, doublereal *vf, doublereal *vl, doublereal *difl, doublereal *difr, "
     "doublereal *dsigma, doublereal *work, integer *info"),
    ("slasd9_", "int", "integer *icompq, integer *ldu, integer *k, real *d__, "
     "real *z__, real *vf, real *vl, real *difl, real *difr, "
     "real *dsigma, real *work, integer *info"),
]

HEAD = """/*
 * clapack.h: the C interface to LAPACK of vecLib.
 * Part of clang-retro macosx-sdk. Made by tools/gen-clapack.py from
 * clapack.h of CLAPACK 3.2.1 (netlib). Do not edit.
 *
 * CLAPACK and LAPACK are under the LAPACK license (modified BSD). See
 * LICENSES/LAPACK.txt:
 *
 *   Copyright (c) 1992-2013 The University of Tennessee and The
 *   University of Tennessee Research Foundation. All rights reserved.
 *   Copyright (c) 2000-2013 The University of California Berkeley. All
 *   rights reserved.
 *   Copyright (c) 2006-2013 The University of Colorado Denver. All
 *   rights reserved.
 *
 * Each function takes its arguments by address, as Fortran does. A
 * matrix is in column-major order.
 */
#ifndef __CLAPACK_H
#define __CLAPACK_H

#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The types of the arguments. */
typedef long int __CLPK_integer;
typedef long int __CLPK_logical;
typedef float __CLPK_real;
typedef double __CLPK_doublereal;
typedef __CLPK_logical (*__CLPK_L_fp)();
typedef long int __CLPK_ftnlen;
typedef struct { __CLPK_real r, i; } __CLPK_complex;
typedef struct { __CLPK_doublereal r, i; } __CLPK_doublecomplex;
"""

TAIL = """
#ifdef __cplusplus
}
#endif

#endif
"""


def first_releases():
    """Return a map from each exported LAPACK or BLAS name to its first release."""
    first = {}
    for r in RELEASES:
        arch = "i386" if r in GUARDED else "ppc"
        path = os.path.join(ROOT, "exports", r, arch + ".exports")
        for lib in exports.read(path).values():
            name = lib.install_name
            if not (name.endswith("/libLAPACK.dylib") or name.endswith("/libBLAS.dylib")
                    or name.endswith("/vecLib.framework/Versions/A/vecLib")):
                continue
            for sym in lib.symbols:
                first.setdefault(sym[1:], r)
    return first


def declarations(text):
    """Return (name, declaration) for each function of the CLAPACK header TEXT."""
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    out = []
    for m in re.finditer(r"(\w+)\s+(\w+_)\s*\(([^;]*?)\)\s*;", text):
        ret, name, args = m.group(1), m.group(2), " ".join(m.group(3).split())
        out.append((name, ret, args))
    return out


def retype(s):
    """Replace the f2c type names in S with the vecLib type names."""
    return re.sub(r"\b(%s)\b" % "|".join(TYPES), lambda m: TYPES[m.group(1)], s)


def main():
    """Read the CLAPACK header of argv[1] and write clapack.h."""
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    first = first_releases()
    decls = declarations(open(sys.argv[1]).read())
    have = set(d[0] for d in decls)
    decls += [d for d in EXTRA if d[0] not in have]
    lines = [HEAD]
    kept = 0
    for name, ret, args in sorted(decls):
        if name not in first:
            continue
        # f2c gives a Fortran subroutine the return type int. Keep it.
        r = first[name]
        avail = "" if r == "10.0" else " AVAILABLE_MAC_OS_X_VERSION_%s_AND_LATER" % r.replace(".", "_")
        decl = "%s %s(%s)%s;" % (retype(ret), name, retype(args), avail)
        if r in GUARDED:
            decl = "#if MAC_OS_X_VERSION_MAX_ALLOWED >= %s\n%s\n#endif" % (GUARDED[r], decl)
        lines.append(decl)
        kept += 1
    lines.append(TAIL)
    with open(OUT, "w") as f:
        f.write("\n".join(lines))
    print("clapack.h: %d functions" % kept)


if __name__ == "__main__":
    main()
