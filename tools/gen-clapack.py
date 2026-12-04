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
    # The routines of LAPACK 3.1.1 that the vecLib of 10.6 keeps under a
    # _311_ name, and the dqds routines of LAPACK 3.1 that LAPACK 3.2
    # removed (DLAZQ3, DLAZQ4, SLAZQ3 and SLAZQ4). Only 10.6 exports them.
    ("clar1v_311_", "int", "integer *n, integer *b1, integer *bn, real *lambda, real *d__, real *l, real *ld, real *lld, real *pivmin, real *gaptol, complex *z__, logical *wantnc, integer *negcnt, real *ztz, real *mingma, integer *r__, integer *isuppz, real *nrminv, real *resid, real *rqcorr, real *work"),
    ("clarrv_311_", "int", "integer *n, real *vl, real *vu, real *d__, real *l, real *pivmin, integer *isplit, integer *m, integer *dol, integer *dou, real *minrgp, real *rtol1, real *rtol2, real *w, real *werr, real *wgap, integer *iblock, integer *indexw, real *gers, complex *z__, integer *ldz, integer *isuppz, real *work, integer *iwork, integer *info"),
    ("dlar1v_311_", "int", "integer *n, integer *b1, integer *bn, doublereal *lambda, doublereal *d__, doublereal *l, doublereal *ld, doublereal *lld, doublereal *pivmin, doublereal *gaptol, doublereal *z__, logical *wantnc, integer *negcnt, doublereal *ztz, doublereal *mingma, integer *r__, integer *isuppz, doublereal *nrminv, doublereal *resid, doublereal *rqcorr, doublereal *work"),
    ("dlarrb_311_", "int", "integer *n, doublereal *d__, doublereal *lld, integer *ifirst, integer *ilast, doublereal *rtol1, doublereal *rtol2, integer *offset, doublereal *w, doublereal *wgap, doublereal *werr, doublereal *work, integer *iwork, doublereal *pivmin, doublereal *spdiam, integer *twist, integer *info"),
    ("dlarre_311_", "int", "char *range, integer *n, doublereal *vl, doublereal *vu, integer *il, integer *iu, doublereal *d__, doublereal *e, doublereal *e2, doublereal *rtol1, doublereal *rtol2, doublereal *spltol, integer *nsplit, integer *isplit, integer *m, doublereal *w, doublereal *werr, doublereal *wgap, integer *iblock, integer *indexw, doublereal *gers, doublereal *pivmin, doublereal *work, integer *iwork, integer *info"),
    ("dlarrf_311_", "int", "integer *n, doublereal *d__, doublereal *l, doublereal *ld, integer *clstrt, integer *clend, doublereal *w, doublereal *wgap, doublereal *werr, doublereal *spdiam, doublereal *clgapl, doublereal *clgapr, doublereal *pivmin, doublereal *sigma, doublereal *dplus, doublereal *lplus, doublereal *work, integer *info"),
    ("dlarrv_311_", "int", "integer *n, doublereal *vl, doublereal *vu, doublereal *d__, doublereal *l, doublereal *pivmin, integer *isplit, integer *m, integer *dol, integer *dou, doublereal *minrgp, doublereal *rtol1, doublereal *rtol2, doublereal *w, doublereal *werr, doublereal *wgap, integer *iblock, integer *indexw, doublereal *gers, doublereal *z__, integer *ldz, integer *isuppz, doublereal *work, integer *iwork, integer *info"),
    ("slar1v_311_", "int", "integer *n, integer *b1, integer *bn, real *lambda, real *d__, real *l, real *ld, real *lld, real *pivmin, real *gaptol, real *z__, logical *wantnc, integer *negcnt, real *ztz, real *mingma, integer *r__, integer *isuppz, real *nrminv, real *resid, real *rqcorr, real *work"),
    ("slarrb_311_", "int", "integer *n, real *d__, real *lld, integer *ifirst, integer *ilast, real *rtol1, real *rtol2, integer *offset, real *w, real *wgap, real *werr, real *work, integer *iwork, real *pivmin, real *spdiam, integer *twist, integer *info"),
    ("slarre_311_", "int", "char *range, integer *n, real *vl, real *vu, integer *il, integer *iu, real *d__, real *e, real *e2, real *rtol1, real *rtol2, real *spltol, integer *nsplit, integer *isplit, integer *m, real *w, real *werr, real *wgap, integer *iblock, integer *indexw, real *gers, real *pivmin, real *work, integer *iwork, integer *info"),
    ("slarrf_311_", "int", "integer *n, real *d__, real *l, real *ld, integer *clstrt, integer *clend, real *w, real *wgap, real *werr, real *spdiam, real *clgapl, real *clgapr, real *pivmin, real *sigma, real *dplus, real *lplus, real *work, integer *info"),
    ("slarrv_311_", "int", "integer *n, real *vl, real *vu, real *d__, real *l, real *pivmin, integer *isplit, integer *m, integer *dol, integer *dou, real *minrgp, real *rtol1, real *rtol2, real *w, real *werr, real *wgap, integer *iblock, integer *indexw, real *gers, real *z__, integer *ldz, integer *isuppz, real *work, integer *iwork, integer *info"),
    ("zlar1v_311_", "int", "integer *n, integer *b1, integer *bn, doublereal *lambda, doublereal *d__, doublereal *l, doublereal *ld, doublereal *lld, doublereal *pivmin, doublereal *gaptol, doublecomplex *z__, logical *wantnc, integer *negcnt, doublereal *ztz, doublereal *mingma, integer *r__, integer *isuppz, doublereal *nrminv, doublereal *resid, doublereal *rqcorr, doublereal *work"),
    ("zlarrv_311_", "int", "integer *n, doublereal *vl, doublereal *vu, doublereal *d__, doublereal *l, doublereal *pivmin, integer *isplit, integer *m, integer *dol, integer *dou, doublereal *minrgp, doublereal *rtol1, doublereal *rtol2, doublereal *w, doublereal *werr, doublereal *wgap, integer *iblock, integer *indexw, doublereal *gers, doublecomplex *z__, integer *ldz, integer *isuppz, doublereal *work, integer *iwork, integer *info"),
    ("dlazq3_", "int", "integer *i0, integer *n0, doublereal *z__, integer *pp, doublereal *dmin__, doublereal *sigma, doublereal *desig, doublereal *qmax, integer *nfail, integer *iter, integer *ndiv, logical *ieee, integer *ttype, doublereal *dmin1, doublereal *dmin2, doublereal *dn, doublereal *dn1, doublereal *dn2, doublereal *tau"),
    ("dlazq4_", "int", "integer *i0, integer *n0, doublereal *z__, integer *pp, integer *n0in, doublereal *dmin__, doublereal *dmin1, doublereal *dmin2, doublereal *dn, doublereal *dn1, doublereal *dn2, doublereal *tau, integer *ttype, doublereal *g"),
    ("slazq3_", "int", "integer *i0, integer *n0, real *z__, integer *pp, real *dmin__, real *sigma, real *desig, real *qmax, integer *nfail, integer *iter, integer *ndiv, logical *ieee, integer *ttype, real *dmin1, real *dmin2, real *dn, real *dn1, real *dn2, real *tau"),
    ("slazq4_", "int", "integer *i0, integer *n0, real *z__, integer *pp, integer *n0in, real *dmin__, real *dmin1, real *dmin2, real *dn, real *dn1, real *dn2, real *tau, integer *ttype, real *g"),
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
