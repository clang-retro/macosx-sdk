"""Write the text stub libraries (.tbd) and the libc++ headers of the macOS 11 sysroot.

generate(repo, root) writes one TAPI v4 text stub for x86_64 and arm64
at the path of each install name (Foo.framework/Versions/A/Foo.tbd,
/usr/lib/libSystem.B.tbd), and the symbolic links of exports/10.5/links
with .tbd names. ld64.lld reads these stubs.

The symbols come from three sources:

- exports/10.5/i386.exports. The script changes the 32-bit names to the
  64-bit names: it removes $UNIX2003, it keeps $INODE64 and $1050 only
  for x86_64 (with the plain name for both processors), and it makes
  each .objc_class_name_X an Objective-C class X.
- tools/macos11/stubs/*.txt: the symbols that 64-bit code and macOS 11
  need and that 10.5 for i386 does not have (see the README there).
- The headers of the sysroot: the names with $DARWIN_EXTSN, $INODE64
  and $1050 that they ask for (see scan_headers).
- exports/macos11/{x86_64,arm64}.exports: libc++.1 and libc++abi, made
  from the ABI lists of LLVM (run this file with --libcxx-exports).

The libc++ headers come from LLVM (llvmorg-18.1.8, Apache-2.0 WITH
LLVM-exception). The script uses the LLVM tree in $MACOS11_LLVM_SRC or
in build/src/llvmorg-18.1.8. If neither is there, it gets libcxx and
libcxxabi from https://github.com/llvm/llvm-project with git (a sparse,
shallow clone into build/src/llvmorg-18.1.8; this needs the network).

Usage to make the libc++ export files again:

    python3 tools/macos11/stubs.py --libcxx-exports LLVM_SRC
"""
import ast
import glob
import os
import re
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import exports  # noqa: E402  the export file format

ARCHES = ("x86_64", "arm64")
BOTH = frozenset(ARCHES)
X86 = frozenset(["x86_64"])

LLVM_TAG = "llvmorg-18.1.8"
LLVM_URL = "https://github.com/llvm/llvm-project"

# Libraries that macOS 11 does not have. Their symbols go into the
# library that re-exports them.
MERGE = {
    "/usr/lib/libSystem.B.dylib": ["/usr/lib/system/libmathCommon.A.dylib"],
}

# Symbol kinds in a stub and their keys in a TAPI v4 file.
KIND_KEYS = [
    ("sym", "symbols"),
    ("objc-class", "objc-classes"),
    ("objc-eh-type", "objc-eh-types"),
    ("objc-ivar", "objc-ivars"),
    ("weak", "weak-symbols"),
    ("tls", "thread-local-symbols"),
]


class Stub:
    """Hold the interface of one library for x86_64 and arm64."""

    def __init__(self, install_name):
        """Make an empty stub for the library with INSTALL_NAME."""
        self.install_name = install_name
        self.current_version = "1.0.0"
        self.compat_version = "1.0.0"
        self.twolevel = True
        self.umbrella = None
        self.clients = []
        self.reexports = []
        self.symbols = {}  # (kind, name) -> set of processors

    def add(self, kind, name, arches=BOTH):
        """Add the symbol NAME of KIND for the processors ARCHES."""
        self.symbols.setdefault((kind, name), set()).update(arches)

    def copy_symbols(self, other):
        """Add the symbols of the stub OTHER."""
        for key, arches in other.symbols.items():
            self.symbols.setdefault(key, set()).update(arches)


def translate(name):
    """Return the 64-bit (kind, name, processors) entries for the 10.5 i386 symbol NAME."""
    if name.startswith(".objc_class_name_"):
        return [("objc-class", name[len(".objc_class_name_"):], BOTH)]
    if name.startswith("."):
        return []  # categories and other markers of the old runtime
    if "$ld$" in name or "$fenv_access_off" in name or "$LDBL128" in name:
        return []
    name = name.replace("$UNIX2003", "")
    for suffix in ("$INODE64", "$1050"):
        if suffix in name:
            # Only x86_64 has the variant; both processors have the plain name.
            return [("sym", name, X86), ("sym", name.replace(suffix, ""), BOTH)]
    return [("sym", name, BOTH)]


OBJC_PREFIXES = [
    ("_OBJC_CLASS_$_", "objc-class"),
    ("_OBJC_EHTYPE_$_", "objc-eh-type"),
    ("_OBJC_IVAR_$_", "objc-ivar"),
]


def translate64(name):
    """Return the (kind, name, processors) entries for the x86_64 symbol NAME of 10.8 or later.

    The names are 64-bit names. The Objective-C 2 names become classes,
    exception types and instance variables (a class also gives its
    metaclass). $INODE64 and $1050 are only on x86_64.
    """
    if name.startswith("_OBJC_METACLASS_$_"):
        return []
    for prefix, kind in OBJC_PREFIXES:
        if name.startswith(prefix):
            return [(kind, name[len(prefix):], BOTH)]
    if "$ld$" in name:
        return []
    for suffix in ("$INODE64", "$1050"):
        if suffix in name:
            return [("sym", name, X86), ("sym", name.replace(suffix, ""), BOTH)]
    return [("sym", name, BOTH)]


# The releases with x86_64 export files that add to the 10.5 stubs, oldest first.
NEWER_RELEASES = ("10.8", "10.14")


def merge_release(repo, stubs, release):
    """Add the libraries and symbols of exports/RELEASE/x86_64.exports to STUBS.

    The x86_64 names of 10.8 and 10.14 are the 64-bit names of macOS 11.
    Thus the stubs get the interfaces of the newer releases. A library
    gets the versions of RELEASE. Return the set of install names in the
    file.
    """
    libs = exports.read(os.path.join(repo, "exports", release, "x86_64.exports"))
    for name, lib in libs.items():
        stub = stubs.get(name)
        if stub is None:
            stub = stubs[name] = Stub(name)
            stub.twolevel = lib.twolevel
            stub.umbrella = lib.umbrella
            stub.clients = list(lib.clients)
        stub.current_version = lib.current_version
        stub.compat_version = lib.compat_version
        for r in lib.reexport_commands + lib.reexports:
            if r not in stub.reexports:
                stub.reexports.append(r)
        for sym, kind in lib.symbols.items():
            for k, n, arches in translate64(sym):
                if kind == "W" and k == "sym" and ("sym", n) not in stub.symbols:
                    k = "weak"
                stub.add(k, n, arches)
    return set(libs)


def from_exports(lib):
    """Make a Stub from the 10.5 i386 record LIB (an exports.Library)."""
    stub = Stub(lib.install_name)
    stub.current_version = lib.current_version
    stub.compat_version = lib.compat_version
    stub.twolevel = lib.twolevel
    stub.umbrella = lib.umbrella
    stub.clients = list(lib.clients)
    for r in lib.reexport_commands + lib.reexports:
        if r not in stub.reexports:
            stub.reexports.append(r)
    for name, kind in lib.symbols.items():
        for k, n, arches in translate(name):
            if kind == "W" and k == "sym":
                k = "weak"
            stub.add(k, n, arches)
    return stub


def read_extras(path, stubs):
    """Apply the symbol list at PATH (format in stubs/README) to the dict STUBS."""
    stub = None
    with open(path) as f:
        for line in f:
            words = line.split("#", 1)[0].split()
            if not words:
                continue
            key = words[0]
            if key == "library":
                stub = stubs.get(words[1])
                if stub is None:
                    stub = stubs[words[1]] = Stub(words[1])
            elif key == "end":
                stub = None
            elif key == "current-version":
                stub.current_version = words[1]
            elif key == "replace":
                stub.symbols = {}
            elif key == "copy-of":
                src = stubs[words[1]]
                stub.copy_symbols(src)
                stub.current_version = src.current_version
                stub.compat_version = src.compat_version
            elif key == "reexport":
                if words[1] not in stub.reexports:
                    stub.reexports.append(words[1])
            elif key in ("weak", "tls", "objc-class", "objc-eh-type", "objc-ivar"):
                stub.add(key, words[1], frozenset(words[2:]) or BOTH)
            else:
                stub.add("sym", key, frozenset(words[1:]) or BOTH)


def read_libcxx(repo, stubs):
    """Add libc++.1 and libc++abi from exports/macos11/<arch>.exports to STUBS."""
    for arch in ARCHES:
        path = os.path.join(repo, "exports", "macos11", arch + ".exports")
        for name, lib in exports.read(path).items():
            stub = stubs.get(name)
            if stub is None:
                stub = stubs[name] = Stub(name)
                stub.current_version = lib.current_version
                stub.compat_version = lib.compat_version
            for r in lib.reexport_commands:
                if r not in stub.reexports:
                    stub.reexports.append(r)
            for sym, kind in lib.symbols.items():
                stub.add("weak" if kind == "W" else "sym", sym, [arch])


SUFFIX_MACRO = re.compile(r"__DARWIN_(EXTSN|EXTSN_C|INODE64|1050INODE64|1050)\((\w+)\)")


def scan_headers(root, stub):
    """Add to STUB (libSystem) the suffixed names that the headers of ROOT ask for.

    The headers give names such as _fopen$DARWIN_EXTSN or (on x86_64)
    _stat$INODE64 to some functions with __DARWIN_EXTSN(fopen) and
    __DARWIN_INODE64(stat). libSystem has these names, and a program can
    link only if the stub has them too.
    """
    for d, _, files in os.walk(os.path.join(root, "usr", "include")):
        for n in files:
            with open(os.path.join(d, n), errors="replace") as f:
                text = f.read()
            for macro, name in SUFFIX_MACRO.findall(text):
                if name == "sym":
                    continue
                if macro.startswith("EXTSN"):
                    stub.add("sym", "_%s$DARWIN_EXTSN" % name)
                elif macro == "1050":
                    stub.add("sym", "_%s$1050" % name, X86)
                else:
                    stub.add("sym", "_%s$INODE64" % name, X86)
                stub.add("sym", "_" + name)


def build(repo):
    """Return the dict: install name -> Stub for the macOS 11 sysroot."""
    libs = exports.read(os.path.join(repo, "exports", "10.5", "i386.exports"))
    stubs = {name: from_exports(lib) for name, lib in libs.items()}
    for release in NEWER_RELEASES:
        merge_release(repo, stubs, release)
    for into, names in MERGE.items():
        for name in names:
            stubs[into].copy_symbols(stubs.pop(name))
    for stub in stubs.values():
        # Re-export only the libraries that have a stub.
        stub.reexports = [r for r in stub.reexports if r in stubs]
    here = os.path.join(os.path.dirname(os.path.abspath(__file__)), "stubs")
    for path in sorted(glob.glob(os.path.join(here, "*.txt"))):
        read_extras(path, stubs)
    read_libcxx(repo, stubs)
    return finish(stubs)


def build_release(repo, release):
    """Return the dict: install name -> Stub of the macOS RELEASE sysroot.

    RELEASE is 11 or later. The stubs come from
    exports/RELEASE/<arch>.exports, which have the 64-bit names of each
    processor. A symbol gets only the processors whose file has it.
    """
    stubs = {}
    for arch in ARCHES:
        for name, lib in exports.read(os.path.join(repo, "exports", release, arch + ".exports")).items():
            stub = stubs.get(name)
            if stub is None:
                stub = stubs[name] = Stub(name)
                stub.current_version = lib.current_version
                stub.compat_version = lib.compat_version
                stub.twolevel = lib.twolevel
                stub.umbrella = lib.umbrella
            for c in lib.clients:
                if c not in stub.clients:
                    stub.clients.append(c)
            for r in lib.reexport_commands + lib.reexports:
                if r not in stub.reexports:
                    stub.reexports.append(r)
            for sym, kind in lib.symbols.items():
                for k, n, _ in translate64(sym):
                    if kind == "W" and k == "sym":
                        k = "weak"
                    stub.add(k, n, [arch])
    for stub in stubs.values():
        stub.reexports = [r for r in stub.reexports if r in stubs]
    return finish(stubs)


def finish(stubs):
    """Remove the duplicate names of the dict STUBS and return it."""
    # On 64-bit, libobjc has NSObject and Protocol; no other library exports them.
    objc = stubs["/usr/lib/libobjc.A.dylib"]
    for stub in stubs.values():
        if stub is not objc:
            for key in [k for k in stub.symbols if k[0] == "objc-class" and k in objc.symbols]:
                del stub.symbols[key]
    for stub in stubs.values():
        # A plain symbol wins over a weak symbol of the same name.
        for (kind, name) in list(stub.symbols):
            if kind == "weak" and ("sym", name) in stub.symbols:
                stub.symbols[("sym", name)].update(stub.symbols.pop((kind, name)))
    return stubs


def tbd_path(install_name):
    """Return the stub path for INSTALL_NAME, the way ld64.lld finds it (.tbd for the extension)."""
    path = os.path.normpath(install_name)
    return os.path.splitext(path)[0] + ".tbd"


def version(text):
    """Return the version TEXT in a form that a TAPI file can hold (X.Y.Z, Y and Z < 256)."""
    parts = [int(p) for p in text.split(".")] + [0, 0]
    major, minor, patch = parts[0], parts[1], parts[2]
    if major > 65535 or minor > 255 or patch > 255:
        return "%d.0.0" % min(major, 65535)
    return "%d.%d.%d" % (major, minor, patch)


def quote(name):
    """Return NAME as a YAML string in single quotes."""
    return "'%s'" % name.replace("'", "''")


def flow(items, indent):
    """Return ITEMS as a YAML flow sequence; long ones go on more lines at INDENT."""
    lines = []
    line = ""
    for item in items:
        if line and len(line) + len(item) > 76:
            lines.append(line + ",")
            line = ""
        line = line + (", " if line else "") + item
    lines.append(line)
    return "[ " + ("\n" + " " * indent).join(lines) + " ]"


def targets(arches):
    """Return the TAPI target list for the processors ARCHES."""
    return "[ %s ]" % ", ".join("%s-macos" % a for a in ARCHES if a in arches)


def render(stub):
    """Return the TAPI v4 text of STUB."""
    out = ["--- !tapi-tbd", "tbd-version:     4",
           "targets:         %s" % targets(BOTH)]
    if not stub.twolevel:
        out.append("flags:           [ flat_namespace ]")
    out.append("install-name:    %s" % quote(stub.install_name))
    out.append("current-version: %s" % version(stub.current_version))
    out.append("compatibility-version: %s" % version(stub.compat_version))
    if stub.umbrella:
        out += ["parent-umbrella:",
                "  - targets:         %s" % targets(BOTH),
                "    umbrella:        %s" % quote(stub.umbrella)]
    if stub.clients:
        out += ["allowable-clients:",
                "  - targets:         %s" % targets(BOTH),
                "    clients:         %s" % flow([quote(c) for c in stub.clients], 23)]
    if stub.reexports:
        out += ["reexported-libraries:",
                "  - targets:         %s" % targets(BOTH),
                "    libraries:       %s" % flow([quote(r) for r in stub.reexports], 23)]
    groups = {}
    for (kind, name), arches in stub.symbols.items():
        groups.setdefault(frozenset(arches), {}).setdefault(kind, []).append(name)
    if groups:
        out.append("exports:")
        for arches in sorted(groups, key=lambda a: (-len(a), sorted(a))):
            out.append("  - targets:         %s" % targets(arches))
            for kind, key in KIND_KEYS:
                names = sorted(groups[arches].get(kind, []))
                if names:
                    pad = " " * max(1, 17 - len(key) - 1)
                    out.append("    %s:%s%s" % (key, pad, flow([quote(n) for n in names], 23)))
    out.append("...")
    return "\n".join(out) + "\n"


def unfold(root, rel):
    """Change each linked folder in the path REL under ROOT into a real folder.

    The real folder gets a link for each entry of the linked folder. Then a
    stub written there does not go into the linked folder. Example: the
    framework headers have CoreGraphics.framework -> ApplicationServices.
    framework/Versions/A/Frameworks/CoreGraphics.framework, but the top-level
    CoreGraphics needs its own stub.
    """
    parts = rel.split("/")
    for i in range(1, len(parts) + 1):
        d = os.path.join(root, *parts[:i])
        if not os.path.islink(d):
            continue
        real = os.path.realpath(d)
        os.remove(d)
        os.makedirs(d)
        if not os.path.isdir(real):
            continue
        for e in sorted(os.listdir(real)):
            src = os.path.join(real, e)
            text = os.readlink(src) if os.path.islink(src) else None
            if text and not text.startswith("/") and ".." not in text.split("/"):
                # A link inside the folder (Versions/Current -> A) stays as it is.
                os.symlink(text, os.path.join(d, e))
            else:
                os.symlink(os.path.relpath(os.path.realpath(src), d), os.path.join(d, e))


def write_stubs(stubs, root):
    """Write each stub of the dict STUBS under ROOT; return the set of written install names."""
    written = set()
    for name, stub in sorted(stubs.items()):
        rel = tbd_path(name).lstrip("/")
        unfold(root, os.path.dirname(rel))
        path = os.path.join(root, rel)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        if os.path.lexists(path):
            os.remove(path)
        with open(path, "w") as f:
            f.write(render(stub))
        written.add(os.path.normpath(name))
    return written


def resolve(path, links):
    """Follow the links of the dict LINKS (path -> target, relative to ROOT) in PATH."""
    parts = path.split("/")
    i = 0
    steps = 0
    while i < len(parts):
        prefix = "/".join(parts[:i + 1])
        if prefix in links and steps < 64:
            steps += 1
            joined = os.path.normpath("/".join(parts[:i] + [links[prefix]]))
            parts = joined.split("/") + parts[i + 1:]
            i = 0
            continue
        i += 1
    return "/".join(parts)


def make_link(root, path, target):
    """Make the symbolic link PATH -> TARGET under ROOT (replace what is there)."""
    full = os.path.join(root, path)
    os.makedirs(os.path.dirname(full), exist_ok=True)
    if os.path.lexists(full):
        if os.path.isdir(full) and not os.path.islink(full):
            return
        os.remove(full)
    os.symlink(target, full)


def write_links(repo, root, written, old_libs):
    """Make the .tbd links of exports/10.5/links and remove the old library links.

    WRITTEN is the set of install names with a stub; OLD_LIBS is the set
    of install names of 10.5.
    """
    links = {}
    with open(os.path.join(repo, "exports", "10.5", "links")) as f:
        for line in f:
            if " -> " not in line:
                continue
            path, target = line.rstrip("\n").split(" -> ", 1)
            if "/" + path in old_libs and "/" not in target:
                # The stub has the install name, so the link goes the
                # other way (as in tools/make-stubs.py): libz.1.2.3 -> libz.1.
                links[os.path.join(os.path.dirname(path), target)] = os.path.basename(path)
            else:
                links[path] = target
    for path, target in sorted(links.items()):
        real = "/" + resolve(path, links)
        if real not in old_libs and real not in written:
            continue
        full = os.path.join(root, path)
        # The copy of the headers left a link to a .dylib that is not there.
        if os.path.islink(full) and not os.path.exists(full):
            os.remove(full)
        if real in written:
            new_target = os.path.splitext(target)[0] + ".tbd"
            make_link(root, os.path.splitext(path)[0] + ".tbd", new_target)
    # Links that 10.5 does not have.
    framework_links(root, written)
    make_link(root, "usr/lib/libc++.tbd", "libc++.1.tbd")
    # Remove the links to the .dylib stubs and binaries that the sysroot does not have.
    remove_dangling(root)


def llvm_source(repo):
    """Return the LLVM tree with libcxx and libcxxabi; get it with git if it is not there."""
    src = os.environ.get("MACOS11_LLVM_SRC") or os.path.join(repo, "build", "src", LLVM_TAG)
    if os.path.isdir(os.path.join(src, "libcxx", "include")):
        return src
    if os.path.exists(src):
        shutil.rmtree(src)
    os.makedirs(os.path.dirname(src), exist_ok=True)
    subprocess.check_call(["git", "-c", "advice.detachedHead=false", "clone", "-q",
                           "--depth", "1", "--filter=blob:none", "--sparse",
                           "-b", LLVM_TAG, LLVM_URL, src])
    subprocess.check_call(["git", "-C", src, "sparse-checkout", "set", "libcxx", "libcxxabi"])
    return src


CONFIG_SITE = """\
// Made by tools/macos11/stubs.py for the system libc++ of macOS 11.
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#ifndef _LIBCPP___CONFIG_SITE
#define _LIBCPP___CONFIG_SITE

#define _LIBCPP_ABI_VERSION 1
#define _LIBCPP_ABI_NAMESPACE __1
#define _LIBCPP_HAS_THREAD_API_PTHREAD
/* The system libc++ is older than these headers: the availability
   markup keeps programs off the newer parts of the library. */
/* #undef _LIBCPP_HAS_NO_VENDOR_AVAILABILITY_ANNOTATIONS */
#define _LIBCPP_PSTL_CPU_BACKEND_SERIAL
#define _LIBCPP_HARDENING_MODE_DEFAULT 2

#endif // _LIBCPP___CONFIG_SITE
"""


def install_libcxx_headers(repo, root):
    """Copy the libc++ and libc++abi headers to ROOT/usr/include/c++/v1 and write __config_site."""
    src = llvm_source(repo)
    dest = os.path.join(root, "usr", "include", "c++", "v1")
    if os.path.lexists(dest):
        shutil.rmtree(dest)
    skip = shutil.ignore_patterns("CMakeLists.txt", "libcxx.imp", "*.in")
    shutil.copytree(os.path.join(src, "libcxx", "include"), dest, ignore=skip)
    shutil.copy(os.path.join(src, "libcxx", "include", "module.modulemap.in"),
                os.path.join(dest, "module.modulemap"))
    shutil.copy(os.path.join(src, "libcxx", "vendor", "llvm", "default_assertion_handler.in"),
                os.path.join(dest, "__assertion_handler"))
    for h in ("cxxabi.h", "__cxxabi_config.h"):
        shutil.copy(os.path.join(src, "libcxxabi", "include", h), dest)
    shutil.copy(os.path.join(src, "libcxx", "LICENSE.TXT"), os.path.join(dest, "LICENSE.TXT"))
    with open(os.path.join(dest, "__config_site"), "w") as f:
        f.write(CONFIG_SITE)


def framework_links(root, written):
    """Give each framework stub of WRITTEN its Versions/Current and Foo.tbd links under ROOT.

    WRITTEN is the set of install names with a stub. A link that is
    already there stays.
    """
    for name in written:
        parts = name.strip("/").split("/")
        # A framework at Foo.framework/Versions/V/Foo gets Versions/Current and Foo.tbd.
        if len(parts) >= 4 and parts[-3] == "Versions" and parts[-4] == parts[-1] + ".framework":
            fw = "/".join(parts[:-3])
            if not os.path.lexists(os.path.join(root, fw, "Versions", "Current")):
                make_link(root, fw + "/Versions/Current", parts[-2])
            if not os.path.lexists(os.path.join(root, fw, parts[-1] + ".tbd")):
                make_link(root, fw + "/" + parts[-1] + ".tbd",
                          "Versions/Current/%s.tbd" % parts[-1])


def write_release_links(repo, root, release):
    """Make the links of exports/RELEASE/links (macOS 11 and later) under ROOT.

    The links of these releases already have .tbd names. A link whose
    target is not in the sysroot is removed again by remove_dangling().
    """
    with open(os.path.join(repo, "exports", release, "links")) as f:
        for line in f:
            if " -> " in line and not line.startswith("#"):
                path, target = line.rstrip("\n").split(" -> ", 1)
                make_link(root, path, target)


def remove_dangling(root):
    """Remove the links under ROOT whose targets are not there (links to links too)."""
    for _ in range(4):
        for d, dirs, files in os.walk(root):
            for n in dirs + files:
                p = os.path.join(d, n)
                if os.path.islink(p) and not os.path.exists(p):
                    os.remove(p)


def generate(repo, root, release=None):
    """Write the .tbd stubs, their links and the libc++ headers into the sysroot ROOT.

    Without RELEASE, the stubs are those of the macOS 11 sysroot, made
    from the 10.x export files. With RELEASE (11 or later), they come
    from exports/RELEASE/.
    """
    if release:
        written = write_stubs(build_release(repo, release), root)
        write_release_links(repo, root, release)
        # From 13, the SDK has some frameworks in System/Cryptexes/OS and
        # links to them. Here they are at their install names.
        framework_links(root, written)
        remove_dangling(root)
    else:
        old = {os.path.normpath(n) for n in
               exports.read(os.path.join(repo, "exports", "10.5", "i386.exports"))}
        stubs = build(repo)
        scan_headers(root, stubs["/usr/lib/libSystem.B.dylib"])
        written = write_stubs(stubs, root)
        write_links(repo, root, written, old)
    install_libcxx_headers(repo, root)
    return written


def libcxx_exports(src, repo):
    """Write exports/macos11/<arch>.exports for libc++.1 and libc++abi from the LLVM tree SRC."""
    abi = []
    for exp in ("itanium-base", "new-delete", "exceptions", "personality-v0"):
        with open(os.path.join(src, "libcxxabi", "lib", exp + ".exp")) as f:
            abi += [w.strip() for w in f if w.strip() and not w.startswith("#")]
    with open(os.path.join(src, "libcxx", "lib", "weak.exp")) as f:
        weak = {w.strip() for w in f if w.strip() and not w.startswith("#")}
    for arch in ARCHES:
        path = os.path.join(src, "libcxx", "lib", "abi",
                            "%s-apple-darwin.libcxxabi.v1.stable.exceptions.nonew.abilist" % arch)
        cxx = exports.Library("/usr/lib/libc++.1.dylib")
        cxx.current_version = "905.6.0"
        cxxabi = exports.Library("/usr/lib/libc++abi.dylib")
        cxxabi.current_version = "905.6.0"
        with open(path) as f:
            for line in f:
                entry = ast.literal_eval(line)
                # "U" is a symbol that libc++ uses but does not export.
                if entry["type"] == "U":
                    continue
                # "I" is a symbol that libc++ re-exports from libc++abi.
                kind = "W" if entry["name"] in weak else ("D" if entry["type"] == "OBJECT" else "T")
                cxx.symbols[entry["name"]] = kind
        for name in abi:
            cxxabi.symbols[name] = "W" if name in weak else "T"
        out = os.path.join(repo, "exports", "macos11", arch + ".exports")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        exports.write(out, {cxx.install_name: cxx, cxxabi.install_name: cxxabi}, header=[
            "libc++ and libc++abi of macOS for %s. Made by tools/macos11/stubs.py" % arch,
            "from the ABI lists of LLVM %s (libcxx/lib/abi, libcxxabi/lib/*.exp)." % LLVM_TAG,
            "Names of the exported interface only.",
        ])


def main():
    """Run the command line (see the module documentation)."""
    if len(sys.argv) == 3 and sys.argv[1] == "--libcxx-exports":
        repo = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
        libcxx_exports(sys.argv[2], repo)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
