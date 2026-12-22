#!/usr/bin/env python3
"""Remove from a sysroot the declarations of the APIs that its release removed.

Usage: removed-apis.py ROOT RELEASE PREVIOUS

ROOT is a sysroot that build-sysroot.sh made for Mac OS X RELEASE. Its
framework headers are the headers of PREVIOUS (the release before
RELEASE). An API was removed in RELEASE when a library of PREVIOUS
exports its symbol (for i386 or x86_64), but no library of RELEASE
exports it. The export files are measured on the Mac OS X media (see
docs/exports.md).

The script removes the one-line declaration (with or without "extern")
of each removed API from the framework headers of ROOT, as the SDK of
RELEASE does not declare it. Examples for 10.7 are the NSL Manager and
IOSpinLock. Run the script before lp64-headers.py.
"""
import importlib.util
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "macos11"))
import frameworks  # noqa: E402

REPO = os.path.dirname(HERE)
_spec = importlib.util.spec_from_file_location("lp64_headers", os.path.join(HERE, "lp64-headers.py"))
lp64 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lp64)


def release_archs(release):
    """Return the architectures (i386, x86_64) that have an export file for RELEASE."""
    return [a for a in ("i386", "x86_64")
            if os.path.exists(os.path.join(REPO, "exports", release, a + ".exports"))]


def release_symbols(release, archs=("i386", "x86_64")):
    """Return the symbol names of all libraries of RELEASE, for the architectures ARCHS."""
    names = set()
    for arch in archs:
        path = os.path.join(REPO, "exports", release, arch + ".exports")
        if os.path.exists(path):
            names |= lp64.symbols(path)
    return names


# A line that has only the return type of the declaration on the next
# line, such as "kern_return_t" or "extern CFStringRef".
RETURN_TYPE_LINE = re.compile(r"^[ \t]*[A-Za-z_][A-Za-z0-9_ \t*]*\n?$")


def remove_declarations(root, gone):
    """Remove the one-line declarations of the symbols in GONE from the headers of ROOT.

    The function returns the number of removed declarations.
    """
    removed = 0
    for path in frameworks.header_files(root):
        lines = frameworks.read(path).splitlines(True)
        out = []
        for line in lines:
            name, _ = lp64.declared_name(line)
            # An inline definition ("static __inline__ ... { ... }") stays:
            # it needs no library.
            if name and "_" + name in gone and "{" not in line:
                removed += 1
                # A declaration can have its return type on the line before
                # ("kern_return_t" and then "IOFBAcknowledgePM(...);").
                if out and RETURN_TYPE_LINE.match(out[-1]):
                    out.pop()
                continue
            out.append(line)
        if len(out) != len(lines):
            frameworks.write(path, "".join(out))
    return removed


def main():
    """Remove the APIs that RELEASE removed from the sysroot ROOT (see the module documentation)."""
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    root, release, previous = sys.argv[1:]
    # From 10.14 there is no i386. The names that only the i386 libraries
    # of the previous release export stay: lp64-headers.py hides them on
    # LP64, where some of them are inline functions.
    archs = release_archs(release)
    gone = release_symbols(previous, archs) - release_symbols(release, archs)
    print("%s: removed %d declarations of APIs that %s does not have"
          % (release, remove_declarations(root, gone), release))


if __name__ == "__main__":
    main()
