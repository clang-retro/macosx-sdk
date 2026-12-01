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
      A symbol that OTHER marks with "$ld$add$os10.4$" was in that
      library on 10.4 (it moved to another library in 10.5), so OUT
      also gets it when BASE has it.
      OUT also gets the Intel-only symbols of INTEL_ONLY_10_4.
      Use this to make the Intel export file of 10.4 from the PowerPC
      file of 10.4 (BASE) and the Intel file of 10.5 (OTHER).
  derive-exports.py private PREV CUR
      Add to CUR each library that a library of CUR re-exports with
      LC_REEXPORT_DYLIB, when CUR does not have it because it is a
      private framework (the extraction reads only the public
      libraries). The library gets the symbols that the re-exporting
      library marks with "$ld$add$os10.N$" (they moved out of it) and
      that the library of PREV with the same framework name exports,
      with the versions of PREV. Use this for IMCore of 10.7, which
      moved from Frameworks to PrivateFrameworks.
"""

import os
import re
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


# The symbols that only the Intel library has, and that the Intel release
# of 10.4 already exports. The PowerPC file does not have them, so the
# intersection would drop them. The Darwin source of the release shows
# them (objc4-274: runtime/Messengers.subproj/objc-msg-i386.s).
#
# libgcc_s.1.dylib of Intel 10.4 comes from GCC 4.0.1 (gcc-5250), which
# is newer than the libgcc of PowerPC 10.4. Its libgcc has the C99 complex
# multiply and divide helpers (__mulsc3 and the others), which clang calls
# for a complex multiply or divide, and the x87 long double conversions
# (the "xf" helpers), which PowerPC does not have. Programs built with
# Apple's MacOSX10.4u.sdk for i386 link these from libgcc_s.1.dylib.
INTEL_ONLY_10_4 = {
    "/usr/lib/libobjc.A.dylib": ["_objc_msgSend_fpret", "_objc_msgSendv_fpret"],
    "/usr/lib/libgcc_s.1.dylib": [
        "___mulsc3", "___muldc3", "___mulxc3", "___divsc3", "___divdc3", "___divxc3",
        "___fixunsxfdi", "___fixunsxfsi", "___fixxfdi", "___floatdixf", "___floatundixf",
    ],
}

# The libraries of 10.4 whose symbols moved to another library in 10.5
# without a "$ld$add$os10.4$" mark. Core Video was in QuartzCore on 10.4
# and is a framework of its own on 10.5. A symbol of the 10.4 library
# that the 10.5 library does not have, but that the new library has,
# stays in the 10.4 library.
MOVED_IN_10_5 = {
    "/System/Library/Frameworks/QuartzCore.framework/Versions/A/QuartzCore":
        "/System/Library/Frameworks/CoreVideo.framework/Versions/A/CoreVideo",
}

# Libraries of 10.4 whose symbols 10.5 put into another library. Mac OS
# X 10.5 has no DiscRecordingEngine and DiscRecordingContent frameworks:
# DiscRecording has their symbols.
MERGED_IN_10_5 = {
    "/System/Library/Frameworks/DiscRecording.framework/Versions/A/Frameworks/DiscRecordingEngine.framework/Versions/A/DiscRecordingEngine":
        "/System/Library/Frameworks/DiscRecording.framework/Versions/A/DiscRecording",
    "/System/Library/Frameworks/DiscRecording.framework/Versions/A/Frameworks/DiscRecordingContent.framework/Versions/A/DiscRecordingContent":
        "/System/Library/Frameworks/DiscRecording.framework/Versions/A/DiscRecording",
}

# The prefix of the 10.5 symbols that tell the linker that a symbol was in
# a library on 10.4.
ADD_10_4 = "$ld$add$os10.4$"


def base_name(sym):
    """Return SYM without a "$VARIANT" suffix, such as "$UNIX2003"."""
    return sym.split("$", 1)[0] if not sym.startswith("$") else sym


def library_key(install_name):
    """Return the name of the framework or library of INSTALL_NAME, without versions.

    "/System/Library/Frameworks/ApplicationServices.framework/Versions/A/
    Frameworks/AE.framework/Versions/A/AE" gives "AE.framework", and
    "/usr/lib/libcurl.3.dylib" gives "libcurl".
    """
    m = re.search(r"([^/]+\.framework)/(Versions/[^/]+/)?[^/]+$", install_name)
    if m:
        return m.group(1)
    return re.sub(r"(\.[0-9A-Z]+)*\.dylib$", "", os.path.basename(install_name))


def counterpart(name, other):
    """Return the library of OTHER for the library NAME of the base file.

    That is the library with the same install name. When OTHER has no such
    library, it is the library with the same framework or library name:
    a framework that moved to another umbrella (AE and LaunchServices
    moved from ApplicationServices to CoreServices in 10.5), or a
    library with a new version in its name (libcurl.3 became libcurl.4).
    """
    if name in other:
        return other[name]
    if MERGED_IN_10_5.get(name) in other:
        return other[MERGED_IN_10_5[name]]
    key = library_key(name)
    hits = [o for n, o in other.items() if library_key(n) == key]
    return hits[0] if len(hits) == 1 else None


def intersect(base_path, other_path, out_path):
    """Write the libraries of BASE that OTHER has, with the symbols of both."""
    base, other = exports.read(base_path), exports.read(other_path)
    out = {}
    kept = {name for name in base if counterpart(name, other) is not None}
    for name, b in base.items():
        o = counterpart(name, other)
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
        lib.reexports = [r for r in b.reexports if r in kept]
        lib.reexport_commands = [r for r in b.reexport_commands if r in kept]
        bases = {base_name(s) for s in b.symbols}
        for s, kind in o.symbols.items():
            if s in b.symbols or ("$" in s[1:] and base_name(s) in bases and s.endswith("$UNIX2003")):
                lib.symbols[s] = kind
            elif s.startswith(ADD_10_4) and s[len(ADD_10_4):] in b.symbols:
                moved = s[len(ADD_10_4):]
                lib.symbols[moved] = b.symbols[moved]
        moved_to = other.get(MOVED_IN_10_5.get(name))
        if moved_to is not None:
            for s, kind in moved_to.symbols.items():
                if s in b.symbols and s not in lib.symbols:
                    lib.symbols[s] = b.symbols[s]
        for s in INTEL_ONLY_10_4.get(name, []):
            if s in o.symbols:
                lib.symbols[s] = o.symbols[s]
        out[name] = lib
    exports.write(out_path, out, ["Derived file. See docs/exports.md."])
    print("%s: %d libraries" % (out_path, len(out)))


def private(prev_path, cur_path):
    """Add to CUR the private libraries that its libraries re-export (see the usage)."""
    prev, cur = exports.read(prev_path), exports.read(cur_path)
    added = 0
    for lib in list(cur.values()):
        for target in lib.reexport_commands:
            if target in cur:
                continue
            old = [o for n, o in prev.items() if library_key(n) == library_key(target)]
            if len(old) != 1:
                continue
            new = exports.Library(target)
            new.note = ("derived: the symbols that %s moved here, with the interface of the "
                        "previous release" % library_key(lib.install_name))
            new.current_version = old[0].current_version
            new.compat_version = old[0].compat_version
            new.twolevel = old[0].twolevel
            for s in lib.symbols:
                m = re.match(r"\$ld\$add\$os10\.\d+\$(.*)$", s)
                if m and m.group(1) in old[0].symbols:
                    new.symbols[m.group(1)] = old[0].symbols[m.group(1)]
            cur[target] = new
            added += 1
    exports.write(cur_path, cur, ["Names and versions of the exported interface only. See docs/exports.md."])
    print("%s: added %d libraries" % (cur_path, added))


def main():
    """Run the subcommand that the command line names."""
    if len(sys.argv) == 5 and sys.argv[1] == "fill":
        fill(*sys.argv[2:])
    elif len(sys.argv) == 5 and sys.argv[1] == "intersect":
        intersect(*sys.argv[2:])
    elif len(sys.argv) == 4 and sys.argv[1] == "private":
        private(*sys.argv[2:])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
