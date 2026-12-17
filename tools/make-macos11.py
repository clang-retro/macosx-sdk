#!/usr/bin/env python3
"""Make a sysroot for 64-bit macOS 11 and later (x86_64 and arm64).

Usage: make-macos11.py BASE OUT

BASE is the macosx10.5 sysroot that build-sysroot.sh makes. OUT is the
new sysroot. The script copies the headers of BASE (not its stub
libraries), changes them for the 64-bit processors (tools/macos11/*.py),
and writes text stub libraries (.tbd) for x86_64 and arm64. Give OUT to
clang with -isysroot and a target such as arm64-apple-macos11.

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


def copy_headers(base, out):
    """Copy the headers and symbolic links of BASE to OUT, without the stub libraries."""
    def ignore(d, names):
        """Leave out the files that are not headers or links."""
        skip = []
        for n in names:
            p = os.path.join(d, n)
            if os.path.islink(p) or os.path.isdir(p):
                continue
            if n.endswith((".dylib", ".o", ".a")) or "." not in n:
                skip.append(n)
        return skip
    shutil.copytree(base, out, symlinks=True, ignore=ignore)


def copy_dispatch(out):
    """Copy the libdispatch headers of Mac OS X 10.8 to usr/include of OUT.

    The 10.5 sysroot has no dispatch/ headers. Framework headers such as
    AudioToolbox/AudioQueue.h include <dispatch/dispatch.h> when the
    release is 10.6 or later. The headers come from libdispatch-228
    (Apache-2.0) in include-10.8/: dispatch/ and os/object.h.
    """
    for d in ("dispatch", "os"):
        dst = os.path.join(out, "usr", "include", d)
        if os.path.exists(dst):
            shutil.rmtree(dst)
        shutil.copytree(os.path.join(REPO, "include-10.8", d), dst)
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


def main():
    """Make the sysroot OUT from BASE (see the module documentation)."""
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    base, out = sys.argv[1], sys.argv[2]
    if os.path.exists(out):
        shutil.rmtree(out)
    copy_headers(base, out)
    darwin.apply(out)
    copy_dispatch(out)
    frameworks.apply(out)
    stubs.generate(REPO, out)
    print("built %s" % out)


if __name__ == "__main__":
    main()
