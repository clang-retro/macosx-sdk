#!/usr/bin/env python3
"""Write the export lists of the libraries of one Mac OS X release.

Usage: extract-exports.py ROOT OUTDIR

ROOT is a folder with the usr/lib and System/Library/Frameworks folders
of an installed system (or of the install media). The script writes one
file per architecture, OUTDIR/<arch>.exports, and one file of symbolic
links, OUTDIR/links.

The files hold only facts about the interface: library names, version
numbers, umbrella relations and the names of the exported symbols. They
do not hold code or data from the libraries.
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exports  # noqa: E402
import macho  # noqa: E402

HEADER = ["Names and versions of the exported interface only. See docs/exports.md."]


def leaf_name(install_name):
    """Return the short name that umbrella commands use for INSTALL_NAME.

    For ".../Foo.framework/Versions/A/Foo" this is "Foo". For
    "/usr/lib/libfoo.A.dylib" this is "libfoo".
    """
    base = install_name.rsplit("/", 1)[-1]
    if ".framework/" in install_name:
        return base.split("_")[0]
    return base.split(".")[0]


def text_link(path):
    """Return the target of a symbolic link that an extractor wrote as a file.

    Some HFS+ extractors write a symbolic link as a small file that holds
    the target. Return None when PATH is not such a file.
    """
    try:
        if os.path.getsize(path) > 200:
            return None
        with open(path, "rb") as f:
            data = f.read()
    except OSError:
        return None
    if not data or b"\0" in data or b"\n" in data:
        return None
    target = data.decode("latin-1")
    if os.path.exists(os.path.join(os.path.dirname(path), target)):
        return target
    return None


def link_target(path):
    """Return the target of the symbolic link at PATH, or None."""
    if os.path.islink(path):
        return os.readlink(path)
    return text_link(path)


def find_files(root):
    """Return the candidate library files and the symbolic links under ROOT.

    The result is (files, links). FILES holds paths relative to ROOT.
    LINKS holds (relative path, target) pairs.
    """
    files, links = [], []
    for top in ("usr/lib", "System/Library/Frameworks"):
        start = os.path.join(root, top)
        for d, dirs, names in os.walk(start):
            rel = os.path.relpath(d, root)
            # Headers, resources and the like hold no libraries.
            dirs[:] = [x for x in dirs if x not in ("Headers", "PrivateHeaders", "Resources")
                       and not x.endswith((".app", ".bundle", ".plugin", ".lproj"))]
            for n in dirs + names:
                p = os.path.join(d, n)
                t = link_target(p)
                if t is not None:
                    links.append((os.path.join(rel, n), t))
                elif n in names and (n.endswith(".dylib") or ".framework" in rel):
                    files.append(os.path.join(rel, n))
    return files, links


def is_reexport(parent, child):
    """Return True when PARENT re-exports the symbols of CHILD.

    This follows the rules of the Mac OS X 10.x static linker: a child
    with a sub-framework command that names the parent, a parent with a
    sub-umbrella or sub-library command that names the child, or a
    re-export command.
    """
    pname = leaf_name(parent.install_name)
    cname = leaf_name(child.install_name)
    if child.umbrella == pname:
        return True
    if cname in parent.sub_umbrellas or cname in parent.sub_libraries:
        return True
    return False


def to_library(lib, by_name):
    """Return the exports.Library record for the macho.Dylib LIB.

    BY_NAME maps install names to the Dylib records of the same
    architecture, so that the re-exported libraries can be found.
    """
    out = exports.Library(lib.install_name)
    out.current_version = lib.current_version
    out.compat_version = lib.compat_version
    out.twolevel = lib.twolevel
    out.umbrella = lib.umbrella
    out.sub_umbrellas = list(lib.sub_umbrellas)
    out.sub_libraries = list(lib.sub_libraries)
    out.clients = list(lib.clients)
    for kind, path in lib.loads:
        child = by_name.get(path)
        if kind == "reexport":
            out.reexport_commands.append(path)
        elif child is not None and is_reexport(lib, child):
            out.reexports.append(path)
    out.symbols = dict(lib.symbols)
    return out


# Libraries that programs do not link with: Java's own libraries, PHP
# and Apache modules.
SKIP = ("/usr/lib/java/", "/usr/lib/php/", "/usr/libexec/", "/JavaVM.framework/Versions/", "/usr/lib/apache")


def main():
    """Read the libraries under ROOT and write the export files to OUTDIR."""
    root, outdir = sys.argv[1], sys.argv[2]
    files, links = find_files(root)
    per_arch = {}
    for rel in files:
        for lib in macho.read_dylibs(os.path.join(root, rel)):
            if any(x in lib.install_name for x in SKIP):
                continue
            per_arch.setdefault(lib.arch, {}).setdefault(lib.install_name, lib)
    os.makedirs(outdir, exist_ok=True)
    for arch, by_name in sorted(per_arch.items()):
        libs = {n: to_library(lib, by_name) for n, lib in by_name.items()}
        exports.write(os.path.join(outdir, arch + ".exports"), libs, HEADER)
        print("%s: %d libraries" % (arch, len(by_name)))
    with open(os.path.join(outdir, "links"), "w") as out:
        for rel, target in sorted(links):
            out.write("%s -> %s\n" % (rel, target))


if __name__ == "__main__":
    main()
