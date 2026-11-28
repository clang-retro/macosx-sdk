#!/usr/bin/env python3
"""Complete the export files where the install media do not have the data.

Usage:
  derive-exports.py fill PREV CUR NEXT
      Add to CUR (an export file) each library that PREV and NEXT have and
      CUR does not. The library gets the interface that it has in PREV.
      Use this when the install media of a release do not hold a library
      that the release has.
  derive-exports.py intersect BASE OTHER OUT
      Write OUT with the libraries of BASE that OTHER also has. Each
      library gets the versions of BASE and the symbols of OTHER that
      BASE also exports, with the processor-specific variants of OTHER
      that have a base name in BASE.
      Use this to make the Intel export file of 10.4 from the PowerPC
      file of 10.4 (BASE) and the Intel file of 10.5 (OTHER).
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exports  # noqa: E402


def fill(prev_path, cur_path, next_path):
    """Add the libraries that PREV and NEXT have and CUR does not to CUR."""
    prev, cur, nxt = exports.read(prev_path), exports.read(cur_path), exports.read(next_path)
    added = 0
    for name, lib in prev.items():
        if name in nxt and name not in cur:
            lib.note = "interface copied from the previous release"
            cur[name] = lib
            added += 1
    exports.write(cur_path, cur, ["Names and versions of the exported interface only. See docs/exports.md."])
    print("%s: added %d libraries" % (cur_path, added))


def base_name(sym):
    """Return SYM without a "$VARIANT" suffix, such as "$UNIX2003"."""
    return sym.split("$", 1)[0] if not sym.startswith("$") else sym


def intersect(base_path, other_path, out_path):
    """Write the libraries of BASE that OTHER has, with the symbols of both."""
    base, other = exports.read(base_path), exports.read(other_path)
    out = {}
    for name, b in base.items():
        o = other.get(name)
        if o is None:
            continue
        lib = exports.Library(name)
        lib.note = "derived: PowerPC interface of this release, Intel names of the next release"
        lib.current_version = b.current_version
        lib.compat_version = b.compat_version
        lib.twolevel = b.twolevel
        lib.umbrella = b.umbrella
        lib.sub_umbrellas = list(b.sub_umbrellas)
        lib.sub_libraries = list(b.sub_libraries)
        lib.clients = list(b.clients)
        lib.reexports = [r for r in b.reexports if r in other]
        lib.reexport_commands = [r for r in b.reexport_commands if r in other]
        bases = {base_name(s) for s in b.symbols}
        for s, kind in o.symbols.items():
            if s in b.symbols or ("$" in s[1:] and base_name(s) in bases and s.endswith("$UNIX2003")):
                lib.symbols[s] = kind
        out[name] = lib
    exports.write(out_path, out, ["Derived file. See docs/exports.md."])
    print("%s: %d libraries" % (out_path, len(out)))


def main():
    """Run the subcommand that the command line names."""
    if len(sys.argv) == 5 and sys.argv[1] == "fill":
        fill(*sys.argv[2:])
    elif len(sys.argv) == 5 and sys.argv[1] == "intersect":
        intersect(*sys.argv[2:])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
