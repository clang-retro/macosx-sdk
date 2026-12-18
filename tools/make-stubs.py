#!/usr/bin/env python3
"""Make stub libraries from the export files of one Mac OS X release.

Usage: make-stubs.py [-j JOBS] RELEASE EXPORTS_DIR SYSROOT

RELEASE is the release, such as 10.4. EXPORTS_DIR holds <arch>.exports
and links for the release (exports/RELEASE). The script writes one stub
library for each library in the export files to SYSROOT, at the path of
its install name, and makes the symbolic links of the links file.

A stub library has the install name, the versions, the umbrella
commands and the exported symbols of the library. Its code is not the
code of the library: each function is one word of zeros. The static
linker can link programs against a stub. A program does not load a
stub: at run time it loads the library of the system.

Needs clang (CLANG, default "clang") and the Mac OS X tools of cctools
with PowerPC and Intel support (LD, default "powerpc-apple-darwin8-ld";
LIPO, default "powerpc-apple-darwin8-lipo").
"""

import argparse
import concurrent.futures
import os
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exports  # noqa: E402

CLANG = os.environ.get("CLANG", "clang")
LD = os.environ.get("LD", "powerpc-apple-darwin8-ld")
LIPO = os.environ.get("LIPO", "powerpc-apple-darwin8-lipo")

# The oldest release that this ld64 links for. Stubs of older releases
# are linked for it, then get the version of their release.
LD_MIN = {"ppc": "10.4", "i386": "10.4", "x86_64": "10.5"}

LC_VERSION_MIN_MACOSX = 0x24


def quote(sym):
    """Return SYM quoted for the assembler."""
    return '"%s"' % sym


def assembly(lib, arch):
    """Return the assembly source of the stub of the exports.Library LIB.

    ARCH selects the size of the data words (8 bytes for 64-bit).
    """
    wide = arch in ("x86_64", "ppc64")
    word = "\t.quad 0" if wide else "\t.long 0"
    out = ["\t.text", "\t.align 2", "Lstub_text:", "\t.long 0"]
    groups = {"T": [], "D": [], "A": [], "W": []}
    for sym, kind in sorted(lib.symbols.items()):
        groups[kind].append(sym)
    for sym in groups["T"]:
        out += ["\t.globl %s" % quote(sym), "%s:" % quote(sym), "\t.long 0"]
    if groups["W"]:
        out.append("\t.section __TEXT,__text,regular,pure_instructions")
        for sym in groups["W"]:
            out += ["\t.globl %s" % quote(sym), "\t.weak_definition %s" % quote(sym),
                    "%s:" % quote(sym), "\t.long 0"]
    if groups["D"]:
        out += ["\t.data", "\t.align 3" if wide else "\t.align 2"]
        for sym in groups["D"]:
            out += ["\t.globl %s" % quote(sym), "%s:" % quote(sym), word]
    for sym in groups["A"]:
        if sym.startswith(".objc_class_name_"):
            # ld64 ignores absolute .objc_class_name_ symbols in object
            # files, so give them an address in __text.
            out += ["\t.text", "\t.globl %s" % quote(sym), "%s:" % quote(sym), "\t.long 0"]
        else:
            out += ["\t.globl %s" % quote(sym), "%s = 0" % quote(sym)]
    return "\n".join(out) + "\n"


def version_number(release):
    """Return the packed Mach-O version number of RELEASE, such as "10.4"."""
    parts = [int(x) for x in release.split(".")] + [0, 0]
    return (parts[0] << 16) | (parts[1] << 8) | parts[2]


def set_version_min(path, release):
    """Set the minimum OS version in the stub at PATH to RELEASE."""
    with open(path, "r+b") as f:
        buf = bytearray(f.read())
        e = ">" if buf[:3] == b"\xfe\xed\xfa" else "<"
        ncmds = struct.unpack_from(e + "I", buf, 16)[0]
        wide = struct.unpack_from(e + "I", buf, 0)[0] == 0xFEEDFACF
        off = 32 if wide else 28
        for _ in range(ncmds):
            cmd, size = struct.unpack_from(e + "II", buf, off)
            if cmd == LC_VERSION_MIN_MACOSX:
                struct.pack_into(e + "II", buf, off + 8, version_number(release), version_number(release))
            off += size
        f.seek(0)
        f.write(buf)


def order(libs):
    """Return the install names of LIBS with each library after its re-exports."""
    done, out = set(), []

    def visit(name, stack):
        """Add NAME after the libraries that it re-exports."""
        if name in done or name not in libs:
            return
        if name in stack:
            raise ValueError("re-export cycle at " + name)
        lib = libs[name]
        for child in lib.reexports + lib.reexport_commands:
            visit(child, stack | {name})
        done.add(name)
        out.append(name)

    for name in sorted(libs):
        visit(name, set())
    return out


def moved_into(lib, libs):
    """Return True when a library that LIB re-exports has moved symbols.

    From 10.8, CFNetwork is a framework of its own, but CoreServices
    re-exports it. The CFNetwork library has the symbols
    $ld$install_name$os10.4$<CoreServices> to $ld$install_name$os10.7$...,
    so that a program for 10.7 or earlier records CoreServices for its
    symbols. When ld64 links a stub that re-exports such a library
    (directly or through other libraries) for such a release, the
    library names one of the libraries that re-export it, and ld64 stops
    with a segmentation fault. Then build_one links the stub for its own
    release, which has no such symbol.
    """
    seen, todo = set(), list(lib.reexports + lib.reexport_commands)
    while todo:
        name = todo.pop()
        c = libs.get(name)
        if c is None or name in seen:
            continue
        seen.add(name)
        if any(sym.startswith("$ld$install_name$os") for sym in c.symbols):
            return True
        todo += c.reexports + c.reexport_commands
    return False


def build_one(lib, arch, release, archroot, tmp, ld_min=None):
    """Assemble and link the stub of LIB for ARCH into ARCHROOT.

    LD_MIN is the release that ld64 links for (default LD_MIN[ARCH]).
    """
    ld_min = ld_min or LD_MIN[arch]
    base = os.path.join(tmp, lib.install_name.strip("/").replace("/", "_"))
    with open(base + ".s", "w") as f:
        f.write(assembly(lib, arch))
    target = "%s-apple-macosx%s" % ("powerpc" if arch == "ppc" else arch, LD_MIN[arch])
    subprocess.run([CLANG, "-target", target, "-c", base + ".s", "-o", base + ".o"], check=True)
    out = archroot + file_path(lib.install_name)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    cmd = [LD, "-dylib", "-arch", arch, "-macosx_version_min", ld_min,
           "-syslibroot", archroot,
           "-install_name", lib.install_name,
           "-current_version", lib.current_version,
           "-compatibility_version", lib.compat_version,
           "-w", "-o", out, base + ".o"]
    if not lib.twolevel:
        cmd.append("-flat_namespace")
    if lib.umbrella:
        cmd += ["-umbrella", lib.umbrella]
    for n in lib.sub_umbrellas:
        cmd += ["-sub_umbrella", n]
    for n in lib.sub_libraries:
        cmd += ["-sub_library", n]
    for n in lib.clients:
        cmd += ["-allowable_client", n]
    for child in lib.reexports:
        if os.path.exists(archroot + child):
            cmd.append(archroot + child)
    for child in lib.reexport_commands:
        if os.path.exists(archroot + child):
            cmd += ["-reexport_library", archroot + child]
    subprocess.run(cmd, check=True)
    set_version_min(out, release)


def file_path(install_name):
    """Return the path in the sysroot of the library with INSTALL_NAME.

    The path is the install name, except for a framework with an
    @rpath install name (FinderSync from 10.10). Apple's SDK has such a
    framework in /System/Library/Frameworks.
    """
    if install_name.startswith("@rpath/"):
        return "/System/Library/Frameworks/" + install_name[len("@rpath/"):]
    return install_name


def leaf(install_name):
    """Return the leaf name of INSTALL_NAME as the umbrella rules use it.

    The leaf of a framework is its name. The leaf of a library is its
    file name without the version and the extension (libBLAS for
    libBLAS.dylib or libBLAS.A.dylib).
    """
    return os.path.basename(install_name).split(".")[0]


def flatten_umbrellas(libs):
    """Let an umbrella re-export the libraries of its sub-umbrellas.

    Before 10.5 an umbrella names the libraries that it re-exports with
    LC_SUB_UMBRELLA and LC_SUB_LIBRARY. Accelerate re-exports vecLib,
    and vecLib re-exports libBLAS and the other libraries. The linker of
    this SDK does not find a symbol through two such umbrellas. Thus the
    stub of an umbrella also loads and names the libraries that are in
    the folder of each sub-framework. A program that links with the stub gets the same load
    commands as before.
    """
    changed = True
    while changed:
        changed = False
        for lib in libs.values():
            for child in list(lib.reexports):
                c = libs.get(child)
                if c is None or ".framework/Versions/A/Frameworks/" not in child:
                    continue
                for grand in c.reexports:
                    if grand in lib.reexports or grand not in libs or not grand.startswith(child.rsplit("/", 1)[0]):
                        continue
                    lib.reexports.append(grand)
                    if grand.endswith(".dylib"):
                        lib.sub_libraries.append(leaf(grand))
                    else:
                        lib.sub_umbrellas.append(leaf(grand))
                    changed = True


def build_arch(libs, arch, release, archroot, jobs):
    """Build the stubs of all LIBS for ARCH into ARCHROOT, in re-export order."""
    flatten_umbrellas(libs)
    names = order(libs)
    level = {}
    for n in names:
        lib = libs[n]
        deps = [c for c in lib.reexports + lib.reexport_commands if c in libs]
        level[n] = 1 + max([level[c] for c in deps], default=-1)
    with tempfile.TemporaryDirectory() as tmp:
        with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
            for lv in range(max(level.values(), default=-1) + 1):
                todo = [libs[n] for n in names if level[n] == lv]
                for f in [pool.submit(build_one, lib, arch, release, archroot, tmp,
                                      release if moved_into(lib, libs) else None) for lib in todo]:
                    f.result()


def make_links(links_path, sysroot):
    """Make the symbolic links listed in the file at LINKS_PATH under SYSROOT.

    A link is made only when its target exists, so that links to
    libraries without a stub are left out.

    On the system, the file of some libraries has another name than the
    install name, and the install name is a link to the file (for
    example libz.1.dylib -> libz.1.2.2.dylib, or in 10.8
    Ruby.framework/Versions/1.8/usr/lib/libruby.1.dylib -> ../../Ruby).
    The stub has the install name, so the script makes the reverse link
    (libz.1.2.2.dylib -> libz.1.dylib). Then the other links to the file
    (libz.dylib) work.
    """
    with open(links_path) as f:
        rows = [line.rstrip("\n").partition(" -> ") for line in f]
    for rel, _, target in rows:
        path = os.path.join(sysroot, rel)
        if os.path.lexists(path):
            if not os.path.islink(path):
                real = os.path.normpath(os.path.join(os.path.dirname(path), target))
                if (not os.path.lexists(real) and os.path.isdir(os.path.dirname(real))
                        and real.startswith(os.path.normpath(sysroot) + os.sep)):
                    os.symlink(os.path.relpath(path, os.path.dirname(real)), real)
            continue
        os.makedirs(os.path.dirname(path), exist_ok=True)
        os.symlink(target, path)
    # Remove links whose targets do not exist, deepest first.
    for _ in range(4):
        for d, dirs, files in os.walk(sysroot):
            for n in dirs + files:
                p = os.path.join(d, n)
                if os.path.islink(p) and not os.path.exists(p):
                    os.unlink(p)


def main():
    """Build the stubs of every architecture of RELEASE and join them."""
    ap = argparse.ArgumentParser(description="Make stub libraries from export files.")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count())
    ap.add_argument("release")
    ap.add_argument("exports_dir")
    ap.add_argument("sysroot")
    a = ap.parse_args()
    archs = sorted(f[:-8] for f in os.listdir(a.exports_dir) if f.endswith(".exports"))
    work = os.path.join(a.sysroot, ".stubs")
    per_arch = {}
    for arch in archs:
        libs = exports.read(os.path.join(a.exports_dir, arch + ".exports"))
        build_arch(libs, arch, a.release, os.path.join(work, arch), a.jobs)
        per_arch[arch] = set(libs)
    for name in sorted(set().union(*per_arch.values())):
        inputs = [os.path.join(work, arch) + file_path(name) for arch in archs if name in per_arch[arch]]
        out = a.sysroot + file_path(name)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        if len(inputs) == 1:
            shutil.copyfile(inputs[0], out)
        else:
            subprocess.run([LIPO, "-create"] + inputs + ["-output", out], check=True)
    shutil.rmtree(work)
    make_links(os.path.join(a.exports_dir, "links"), a.sysroot)
    print("%s: %d stub libraries for %s" % (a.release, len(set().union(*per_arch.values())), " ".join(archs)))


if __name__ == "__main__":
    main()
