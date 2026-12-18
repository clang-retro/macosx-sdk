#!/usr/bin/env python3
"""Tell which header of an SDK has each exported name of a release.

Usage: tools/where-declared.py SDK RELEASE OUT.tsv

The script reads the export files of RELEASE (exports/RELEASE/*.exports),
and the text of every header of the SDK at SDK (the headers of the
frameworks and of usr/include). For each exported C name and
Objective-C class that the text of a header has, it writes one line:

    NAME<TAB>HEADER

HEADER is "Framework/Path.h" for a framework header, or the path under
usr/include. An Objective-C class has the form "@Name". The output holds
names and file names only, no text of the headers. We use it to put a
declaration in the header that Apple's SDK uses (docs/parity.md).
"""

import glob
import importlib.util
import os
import re
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(HERE, "tools"))
import exports  # noqa: E402

IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
# A name that a declaration can end with: the next token is "(", ";",
# "[", or a macro in capitals (an availability macro).
DECL = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*(?=[(;\[]|[A-Z_][A-Z0-9_]+\b)")
INTERFACE = re.compile(r"@interface\s+([A-Za-z_][A-Za-z0-9_]*)")


def load_parity():
    """Load tools/parity.py as a module and return it."""
    spec = importlib.util.spec_from_file_location("parity", os.path.join(HERE, "tools", "parity.py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def exported_names(release):
    """Return the C names and the Objective-C class names that RELEASE exports."""
    classify = load_parity().classify
    cnames, classes = set(), set()
    for path in glob.glob(os.path.join(HERE, "exports", release, "*.exports")):
        for lib in exports.read(path).values():
            c, k = classify(lib.symbols)
            cnames |= c
            classes |= k
            # The 64-bit Objective-C runtime exports a class as
            # _OBJC_CLASS_$_Name.
            classes |= {s[len("_OBJC_CLASS_$_"):] for s in lib.symbols
                        if s.startswith("_OBJC_CLASS_$_")}
    return cnames, classes


def headers(sdk):
    """Yield (label, path) for each header of the SDK at SDK."""
    fwroot = os.path.join(sdk, "System", "Library", "Frameworks")
    for dp, dirs, files in os.walk(fwroot):
        dirs.sort()
        parts = os.path.relpath(dp, fwroot).split(os.sep)
        # Only the Headers folders. os.walk does not follow the links,
        # so each folder comes once, under Versions/X (not Current).
        if "Headers" not in parts or "Current" in parts:
            continue
        fw = [p[:-len(".framework")] for p in parts if p.endswith(".framework")]
        sub = parts[parts.index("Headers") + 1:]
        for f in sorted(files):
            if f.endswith(".h"):
                yield "/".join([fw[-1]] + sub + [f]), os.path.join(dp, f)
    inc = os.path.join(sdk, "usr", "include")
    for dp, dirs, files in os.walk(inc):
        dirs.sort()
        for f in sorted(files):
            if f.endswith(".h"):
                yield os.path.relpath(os.path.join(dp, f), inc), os.path.join(dp, f)


def main():
    """Parse the arguments and write the table."""
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    sdk, release, out = sys.argv[1:]
    cnames, classes = exported_names(release)
    rows, seen = set(), {}
    for label, path in headers(sdk):
        try:
            with open(path, errors="replace") as fh:
                text = fh.read()
        except OSError:
            continue
        idents = set(IDENT.findall(text))
        decl = set(DECL.findall(text))
        for n in idents & cnames:
            seen.setdefault(n, set()).add(label)
            if n in decl:
                rows.add((n, label))
        for n in set(INTERFACE.findall(text)) & classes:
            rows.add(("@" + n, label))
    # A name with no declaration that the pattern finds: give every
    # header that has its text.
    found = {r[0] for r in rows}
    for n, labels in seen.items():
        if n not in found:
            rows |= {(n, label) for label in labels}
    with open(out, "w") as fh:
        for n, label in sorted(rows):
            fh.write("%s\t%s\n" % (n, label))
    print("%s: %d lines, %d names" % (out, len(rows), len({r[0] for r in rows})))


if __name__ == "__main__":
    main()
