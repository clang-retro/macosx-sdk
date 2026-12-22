#!/usr/bin/env python3
"""Make a sysroot for 64-bit macOS 11 and later (x86_64 and arm64).

Usage: make-macos11.py [--release N] BASE OUT [NEWER]

BASE is the macosx10.5 sysroot that build-sysroot.sh makes. OUT is the
new sysroot. NEWER (optional, recommended) is the macosx10.8 sysroot:
the script copies from it the frameworks and subframeworks that 10.5
does not have (AVFoundation, GLKit, CoreWLAN and others). The script
copies the headers of BASE (not its stub libraries), changes them for the 64-bit processors (tools/macos11/*.py),
and writes text stub libraries (.tbd) for x86_64 and arm64. Give OUT to
clang with -isysroot and a target such as arm64-apple-macos11.

With --release N (11 or later), the stubs are those of macOS N, from
exports/N/ (the names of the libraries of that release), and not those
of the 10.x export files.

Nothing in OUT comes from Apple's SDKs: the headers are the headers of
BASE and of the Darwin open source projects, and the stubs come from the
export files of this SDK and the ABI lists of LLVM's libc++. The
libdispatch headers are those of libdispatch-228 (Apache-2.0).
"""
import os
import shutil
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "macos11"))
import darwin  # noqa: E402  usr/include for x86_64 and arm64
import frameworks  # noqa: E402  framework headers for LP64
import stubs  # noqa: E402  .tbd stub libraries

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def _ignore_binaries(d, names):
    """Leave out the files that are not headers or links (for shutil.copytree)."""
    skip = []
    for n in names:
        p = os.path.join(d, n)
        if os.path.islink(p) or os.path.isdir(p):
            continue
        if n.endswith((".dylib", ".o", ".a")) or "." not in n:
            skip.append(n)
    return skip


def copy_headers(base, out):
    """Copy the headers and symbolic links of BASE to OUT, without the stub libraries."""
    shutil.copytree(base, out, symlinks=True, ignore=_ignore_binaries)


def copy_newer_frameworks(newer, out):
    """Copy the frameworks of NEWER that OUT does not have, without their stub libraries.

    NEWER is the macosx10.8 sysroot. The frameworks that frameworks.py
    links to a subframework of 10.5 (CoreGraphics and the others in
    frameworks.TOP_LEVEL) stay links.
    """
    fw = os.path.join("System", "Library", "Frameworks")
    linked = {sub + ".framework" for _, sub in frameworks.TOP_LEVEL}
    copied = []
    src_top = os.path.join(newer, fw)
    for name in sorted(os.listdir(src_top)):
        src = os.path.join(src_top, name)
        dst = os.path.join(out, fw, name)
        if name in linked or os.path.lexists(dst):
            # A framework of both releases can have new subframeworks.
            subs = os.path.join(src, "Frameworks")
            if name in linked or not os.path.isdir(subs) or not os.path.isdir(dst):
                continue
            # Frameworks is a link to Versions/Current/Frameworks.
            rel = os.path.relpath(os.path.realpath(subs), os.path.realpath(src))
            for sub in sorted(os.listdir(subs)):
                sdst = os.path.join(dst, rel, sub)
                if os.path.lexists(sdst):
                    continue
                os.makedirs(os.path.dirname(sdst), exist_ok=True)
                shutil.copytree(os.path.join(subs, sub), sdst, symlinks=True,
                                ignore=_ignore_binaries)
                copied.append(name + "/Frameworks/" + sub)
            if not os.path.lexists(os.path.join(dst, "Frameworks")):
                os.symlink(os.path.join("Versions", "Current", "Frameworks"),
                           os.path.join(dst, "Frameworks"))
            continue
        shutil.copytree(src, dst, symlinks=True, ignore=_ignore_binaries)
        copied.append(name)
    return copied


def copy_dispatch(out):
    """Copy the libdispatch headers of Mac OS X 10.8 to usr/include of OUT.

    The 10.5 sysroot has no dispatch/ headers. Framework headers such as
    AudioToolbox/AudioQueue.h include <dispatch/dispatch.h> when the
    release is 10.6 or later. The headers come from libdispatch-228
    (Apache-2.0) in include-10.8/: dispatch/ and os/object.h. The XPC
    headers of 10.7 and 10.8 (include-10.7/xpc/) also go there: IOSurface
    includes them.
    """
    for rel, d in (("include-10.8", "dispatch"), ("include-10.8", "os"), ("include-10.7", "xpc")):
        dst = os.path.join(out, "usr", "include", d)
        if os.path.exists(dst):
            shutil.rmtree(dst)
        shutil.copytree(os.path.join(REPO, rel, d), dst)
    # macOS 10.10 and later: dispatch_get_global_queue() takes the
    # QOS_CLASS_ values of <sys/qos.h> (darwin.py writes it).
    path = os.path.join(out, "usr", "include", "dispatch", "dispatch.h")
    with open(path) as f:
        text = f.read()
    if text.count("#include <fcntl.h>\n") != 1:
        raise RuntimeError("make-macos11.py: dispatch/dispatch.h has changed")
    text = text.replace("#include <fcntl.h>\n", "#include <fcntl.h>\n#include <sys/qos.h>\n")
    with open(path, "w") as f:
        f.write(text)


def copy_macos11_frameworks(out):
    """Copy the clean-room headers of frameworks-11/ into OUT.

    These frameworks (for example Metal) are new in macOS 10.9 or later,
    so the 10.x sysroots do not have them. Each one gets the layout of a
    framework: Versions/A/Headers, Versions/Current -> A and
    Headers -> Versions/Current/Headers. The stubs come later.
    """
    src_root = os.path.join(REPO, "frameworks-11")
    for name in sorted(os.listdir(src_root)):
        src = os.path.join(src_root, name, "Headers")
        if not name.endswith(".framework") or not os.path.isdir(src):
            continue
        fw = os.path.join(out, "System", "Library", "Frameworks", name)
        dst = os.path.join(fw, "Versions", "A", "Headers")
        if os.path.lexists(dst):
            shutil.rmtree(dst)
        shutil.copytree(src, dst)
        for path, target in (("Versions/Current", "A"), ("Headers", "Versions/Current/Headers")):
            link = os.path.join(fw, path)
            if not os.path.lexists(link):
                os.symlink(target, link)


def copy_macos11_includes(out):
    """Copy the clean-room headers of include-11/ into OUT/usr/include.

    These headers (for example simd) are new in macOS 10.9 or later and
    the headers of frameworks-11/ include them.
    """
    src_root = os.path.join(REPO, "include-11")
    dst_root = os.path.join(out, "usr", "include")
    for name in sorted(os.listdir(src_root)):
        dst = os.path.join(dst_root, name)
        if os.path.lexists(dst):
            shutil.rmtree(dst)
        shutil.copytree(os.path.join(src_root, name), dst)


# The releases of macOS 11 and later with a sysroot, oldest first.
RELEASES = ["11", "12", "13", "14", "15", "26", "27"]


def copy_release_includes(out, release):
    """Copy the Darwin headers of macOS 11 to RELEASE into OUT/usr/include.

    For each release from 11 to RELEASE, oldest first, the script copies
    include-macosR/ (made by tools/install-headers.py from
    headers/darwin-macosR.manifest), which has the headers that are
    different in release R, and removes the headers of
    headers/darwin-macosR.removed. A release without the folder adds
    nothing.
    """
    dst = os.path.join(out, "usr", "include")
    for r in RELEASES[:RELEASES.index(release) + 1]:
        src = os.path.join(REPO, "include-macos" + r)
        if not os.path.isdir(src):
            continue
        shutil.copytree(src, dst, symlinks=True, dirs_exist_ok=True)
        with open(os.path.join(REPO, "headers", "darwin-macos%s.removed" % r)) as f:
            for name in (line.strip() for line in f):
                path = os.path.join(dst, name)
                if not name or name.startswith("#") or not os.path.lexists(path):
                    continue
                if os.path.isdir(path) and not os.path.islink(path):
                    shutil.rmtree(path)
                else:
                    os.remove(path)
    # The libxml2 headers are in usr/include/libxml, and
    # usr/include/libxml2/libxml is a link to it, as in Apple's SDK.
    old = os.path.join(dst, "libxml2", "libxml")
    if os.path.isdir(old) and not os.path.islink(old):
        shutil.rmtree(os.path.join(dst, "libxml"), ignore_errors=True)
        shutil.move(old, os.path.join(dst, "libxml"))
        os.symlink("../libxml", old)


def remove_other_frameworks(out, release):
    """Remove the frameworks of OUT that Apple's SDK of macOS RELEASE does not have.

    exports/RELEASE/sdk-names.txt lists the frameworks of the SDK. The
    headers of the 10.5 and 10.8 sysroots have some that later releases
    removed (for example AppleTalk).
    """
    with open(os.path.join(REPO, "exports", release, "sdk-names.txt")) as f:
        names = {line.strip() for line in f if line.strip().endswith(".framework")}
    fw_dir = os.path.join(out, "System", "Library", "Frameworks")
    for name in os.listdir(fw_dir):
        if name.endswith(".framework") and name not in names:
            shutil.rmtree(os.path.join(fw_dir, name))


def main():
    """Make the sysroot OUT from BASE (see the module documentation)."""
    args = sys.argv[1:]
    release = None
    if args[:1] == ["--release"] and len(args) > 1:
        release, args = args[1], args[2:]
    if len(args) not in (2, 3):
        sys.exit(__doc__)
    base, out = args[0], args[1]
    newer = args[2] if len(args) == 3 else None
    if os.path.exists(out):
        shutil.rmtree(out)
    copy_headers(base, out)
    if newer:
        copy_newer_frameworks(newer, out)
    darwin.apply(out)
    copy_dispatch(out)
    if release:
        copy_release_includes(out, release)
    frameworks.apply(out)
    copy_macos11_frameworks(out)
    copy_macos11_includes(out)
    if release:
        remove_other_frameworks(out, release)
    stubs.generate(REPO, out, release)
    print("built %s" % out)


if __name__ == "__main__":
    main()
