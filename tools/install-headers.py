#!/usr/bin/env python3
"""Install the headers of the SDK from Darwin sources and our own files.

Usage: install-headers.py SRC OUT

SRC holds the Darwin source projects of headers/sources (see
tools/fetch-sources.sh). OUT is the include folder to write, normally
include/ of this repository.

The script does these steps:
  1. It installs the headers of headers/darwin.manifest from SRC, and
     the headers of the Mac OS X 10.5 libraries of
     headers/darwin-10.5.manifest (build-sysroot.sh removes these from
     the sysroots of 10.0 to 10.4).
  2. It installs the CoreFoundation headers of CF into
     OUT/../frameworks/CoreFoundation.framework/Headers.
  3. It installs the framework headers of headers/frameworks.manifest
     and headers/kernel.manifest (Kernel.framework) into
     OUT/../frameworks. It first removes the Headers folders that the
     manifests name, so that a header that leaves a manifest also
     leaves the repository.
  4. It runs MIG for the headers of headers/mig.list. MIG is
     build/migcom (tools/build-migcom.sh) or $MIGCOM.
  5. It copies the headers of this project (headers/own) into OUT, and
     the framework headers of this project (headers/own-frameworks)
     into OUT/../frameworks. A framework header of this project
     replaces a Darwin header of the same name.
  6. It applies the patches of headers/patches to OUT, and the patches of
     headers/patches/frameworks to OUT/../frameworks. Each patch adds
     a notice that tells the change and its date.
  7. It installs the BSD curses.h of Mac OS X 10.0 and 10.1 into
     OUT/../include-10.1 (headers/darwin-10.1.manifest and
     headers/patches-10.1), and the OpenSSL 0.9.6e headers of 10.2 into
     OUT/../include-10.2 (headers/darwin-10.2.manifest). It installs
     the headers of Mac OS X 10.6 into OUT/../include-10.6
     (headers/darwin-10.6.manifest, headers/mig-10.6.list,
     headers/own-10.6 and headers/patches-10.6), and the headers of
     Mac OS X 10.7 and 10.8 into OUT/../include-10.7 and
     OUT/../include-10.8 in the same way.
  8. It makes the Carbon headers of headers/carbon with
     tools/gen-carbon.py.

A changed Darwin header starts with a notice that tells the change and
its date, as the Apple Public Source License tells.

CLANG (default: clang) runs the C preprocessor for MIG.
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile

here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, here)
from unifdef import unifdef, unifdef_expr  # noqa: E402

ROOT = os.path.dirname(here)
CLANG = os.environ.get("CLANG", "clang")
MIGCOM = os.environ.get("MIGCOM", os.path.join(ROOT, "build", "migcom"))

# The macros that the xnu build removes from user headers
# (SINCFRAME_UNIFDEF in makedefs/MakeInc.def).
XNU_UNDEFINED = {
    "MACH_KERNEL_PRIVATE", "BSD_KERNEL_PRIVATE", "IOKIT_KERNEL_PRIVATE",
    "LIBKERN_KERNEL_PRIVATE", "LIBSA_KERNEL_PRIVATE", "PEXPERT_KERNEL_PRIVATE",
    "XNU_KERNEL_PRIVATE", "KERNEL_PRIVATE", "KERNEL", "PRIVATE",
}

# The macros that the xnu build removes from the Kernel.framework headers,
# and the macros that it keeps (KINCFRAME_UNIFDEF in makedefs/MakeInc.def).
XNU_KERNEL_UNDEFINED = XNU_UNDEFINED - {"KERNEL"}
XNU_KERNEL_DEFINED = {"KERNEL"}

# The version of the kernel of Mac OS X 10.4.11 (config/MasterVersion of
# xnu-792.25.20 is 8.11.1). config/newvers.pl puts these values into
# libkern/version.h.template.
XNU_VERSION = {
    "KERNEL_VERSION_MAJOR": "8", "KERNEL_VERSION_MINOR": "11",
    "KERNEL_VERSION_VARIANT": "1", "KERNEL_VERSION_REVISION": "1",
    "KERNEL_VERSION_STAGE": "VERSION_STAGE_RELEASE",
    "KERNEL_VERSION_PRERELEASE_LEVEL": "0", "KERNEL_VERSION_LONG": "8.11.1",
}


def strip_libc(text):
    """Remove the //Begin-Libc ... //End-Libc blocks, as Libc's build does."""
    return re.sub(r"(?ms)^//Begin-Libc\n.*?^//End-Libc\n", "", text)


# The date of the last change to the transforms. The Apple Public Source
# License tells us to mark each changed file with the change and its date.
CHANGE_DATE = "2026-11-28"
# The transforms that were changed later, and the date of the change.
CHANGE_DATES = {"carboncore": "2026-11-29", "carbonconfig": "2026-11-29",
                "xnukernel": "2026-11-30", "xnuversion": "2026-11-30",
                "ionetkernel": "2026-11-30", "rpcgen": "2026-11-30",
                "configure": "2026-11-30", "autoheader": "2026-11-30",
                "xnu106": "2026-11-30", "libc106": "2026-11-30",
                "xnu107": "2026-12-01", "libc107": "2026-12-01",
                "configure106": "2026-12-04", "configure107": "2026-12-04",
                "xnu108": "2026-12-05", "libc108": "2026-12-05",
                "xnu109": "2026-12-18", "libc109": "2026-12-18",
                "xnu1010": "2026-12-18", "libc1010": "2026-12-18",
                "xnu1011": "2026-12-18", "libc1011": "2026-12-18",
                "xnu1012": "2026-12-18", "libc1012": "2026-12-18",
                "xnu1013": "2026-12-18", "libc1013": "2026-12-18",
                "xnu1014": "2026-12-22", "libc1014": "2026-12-22",
                "xnu1015": "2026-12-22", "libc1015": "2026-12-22",
                "xnu11": "2026-12-22", "libc11": "2026-12-22", "copy11": "2026-12-22",
                "xnu11iokit": "2026-12-22", "user11": "2026-12-22"}

NOTICES = {
    "striplibc": "the //Begin-Libc to //End-Libc blocks were removed, as the Libc build does",
    "xnu": "the kernel-only and private blocks were removed with unifdef, as the xnu build does",
    "carboncore": "the includes of the other CarbonHeaders files name the CarbonCore framework, "
                  "as in the CarbonCore framework of Mac OS X",
    "xnukernel": "the private blocks were removed and the kernel blocks were kept with unifdef, "
                 "as the xnu build does for Kernel.framework",
    "xnuversion": "the ###KERNEL_VERSION_...### values were replaced with the version 8.11.1 "
                  "and the private blocks were removed, as the xnu build does for Kernel.framework",
    "ionetkernel": "the __MBUF_TRANSITION blocks were removed with unifdef and __MBUF_PROTO "
                   "was replaced with mbuf_t, as the IONetworkingFamily build does for Kernel.framework",
    "rpcgen": "the header was made from this RPC protocol file with \"rpcgen -h -C\", "
              "as the Libinfo build does, and the prototypes of the server (_svc) "
              "functions, which the library does not have, were removed",
    "configure": "the @NAME@ names were replaced with the values of the configure script "
                 "for Mac OS X 10.5 (headers/configure/ of clang-retro macosx-sdk), "
                 "as config.status does",
    "autoheader": "the #undef lines were replaced with the values of the configure script "
                  "for Mac OS X 10.5 (headers/configure/ of clang-retro macosx-sdk), "
                  "as config.status does",
    "configure106": "the @NAME@ names were replaced with the values of the configure script "
                    "for Mac OS X 10.6 (headers/configure/ of clang-retro macosx-sdk), "
                    "as config.status does, and the ed script of the project (if any) was "
                    "applied, as its Makefile does",
    "configure107": "the @NAME@ names were replaced with the values of the configure script "
                    "for Mac OS X 10.7 (headers/configure/ of clang-retro macosx-sdk), "
                    "as config.status does, and the ed script of the project (if any) was "
                    "applied, as its Makefile does",
    "xnu106": "the kernel-only and private blocks were removed with unifdef, as the xnu build "
              "does for the user headers of Mac OS X 10.6",
    "libc106": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
               "as the Libc build does for Mac OS X 10.6",
    "xnu107": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
              "build does for the user headers of Mac OS X 10.7",
    "libc107": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
               "as the Libc build does for Mac OS X 10.7",
    "xnu108": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
              "build does for the user headers of Mac OS X 10.8",
    "libc108": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
               "as the Libc build does for Mac OS X 10.8",
    "xnu109": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
              "build does for the user headers of Mac OS X 10.9",
    "libc109": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
               "as the Libc build does for Mac OS X 10.9",
    "xnu1010": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
               "build does for the user headers of Mac OS X 10.10",
    "libc1010": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
                "as the Libc build does for Mac OS X 10.10",
    "xnu1011": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
               "build does for the user headers of Mac OS X 10.11",
    "libc1011": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
                "as the Libc build does for Mac OS X 10.11",
    "xnu1012": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
               "build does for the user headers of macOS 10.12",
    "libc1012": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
                "as the Libc build does for macOS 10.12",
    "xnu1013": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
               "build does for the user headers of macOS 10.13",
    "libc1013": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
                "as the Libc build does for macOS 10.13",
    "xnu1014": "the kernel-only, private and iOS blocks were removed with unifdef, as the xnu "
               "build does for the user headers of macOS 10.14",
    "libc1014": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
                "as the Libc build does for macOS 10.14",
    "xnu1015": "the kernel-only, private, iOS, DriverKit and ARM blocks were removed with unifdef, "
               "as the xnu build and the SDK do for the user headers of macOS 10.15",
    "libc1015": "the //Begin-Libc to //End-Libc blocks, the UNIFDEF_ blocks and the ARM blocks "
                "were removed, as the Libc build and the SDK do for macOS 10.15",
    "xnu11": "the kernel-only, private, other-platform and DriverKit blocks were removed with "
             "unifdef, as the xnu build does for the user headers of macOS 11 and later, "
             "and the header was changed as the SDK has it (see copy11)",
    "libc11": "the //Begin-Libc to //End-Libc blocks and the UNIFDEF_ blocks were removed, "
              "as the Libc build does for macOS 11 and later",
    "copy11": "the RC_HIDE_ blocks were removed, TARGET_OS_BRIDGE became 0 and 10.16 became 11.0 "
              "in the availability, as the SDK of macOS 11 and later has the header",
    "xnu11iokit": "the kernel-only, private, other-platform and DriverKit blocks were removed and "
                  "the IOKIT blocks were kept with unifdef, as the xnu build does for the user "
                  "headers of macOS 12 and later, and the header was changed as the SDK has it",
    "user11": "the kernel-only, DriverKit and Linux blocks were removed with unifdef, and the "
              "header was changed as the SDK of macOS 12 and later has it",
    "carbonconfig": "@CONFIG_EMBEDDED@, @CONFIG_IPHONE@ and @CONFIG_IPHONE_SIMULATOR@ "
                    "were replaced with 0, as the CarbonHeaders build does for Mac OS X",
}


def notice(source, transform):
    """Return the comment that tells how the file from SOURCE was changed."""
    return ("/*\n * clang-retro macosx-sdk changed this file on %s: %s.\n"
            " * The original file is %s of the Darwin sources.\n */\n"
            % (CHANGE_DATES.get(transform, CHANGE_DATE), NOTICES[transform], source))


# The UNIFDEF_ macros of the Libc-594 build for Mac OS X
# (Platforms/MacOSX/Makefile.inc and Makefile.features).
LIBC106_DEFINED = {"UNIFDEF_BLOCKS", "UNIFDEF_LEGACY_64_APIS", "UNIFDEF_LEGACY_RUNE_APIS",
                   "UNIFDEF_LEGACY_UTMP_APIS"}
LIBC106_UNDEFINED = {"UNIFDEF_MOVE_LOCALTIME"}


def libc106(text):
    """Make a Libc-594 header as its build does: strip the Libc blocks, then run unifdef."""
    text = strip_libc(text)
    if "UNIFDEF" in text:
        text = unifdef(text, LIBC106_UNDEFINED, LIBC106_DEFINED)
    return text


def carbon_config(text):
    """Replace the @CONFIG_...@ values of TargetConditionals.h with 0.

    The CarbonHeaders build gives them for each platform. On Mac OS X,
    TARGET_OS_EMBEDDED, TARGET_OS_IPHONE and TARGET_IPHONE_SIMULATOR are 0.
    Without this, "#if TARGET_OS_IPHONE" is not a valid expression.
    """
    return re.sub(r"@CONFIG_(EMBEDDED|IPHONE|IPHONE_SIMULATOR)@", "0", text)


def xnu_kernel(text):
    """Remove the private blocks of an xnu header and keep its kernel blocks."""
    return unifdef(text, XNU_KERNEL_UNDEFINED, XNU_KERNEL_DEFINED)


def xnu_version(text):
    """Put the kernel version into libkern/version.h.template, as newvers.pl does."""
    text = re.sub(r"###(KERNEL_VERSION_\w+)###", lambda m: XNU_VERSION[m.group(1)], text)
    return xnu_kernel(text)


def ionet_kernel(text):
    """Make a Kernel.framework header of IONetworkingFamily.

    The build runs "unifdef -D__MBUF_TRANSITION_STRIP" and then replaces
    __MBUF_PROTO with mbuf_t.
    """
    return unifdef(text, (), {"__MBUF_TRANSITION_STRIP"}).replace("__MBUF_PROTO", "mbuf_t")


def rpcgen_header(path):
    """Return the C header that rpcgen makes from the RPC protocol file at PATH.

    The Libinfo build installs the NetInfo headers in this way. The
    server (_svc) prototypes are removed, because the library has only
    the client functions. rpcgen does not keep the comments of the
    file, thus the license comment at the top of the file is put back.
    """
    with open(path, encoding="latin-1") as f:
        lead = re.match(r"\s*(/\*.*?\*/\n)", f.read(), re.S)
    with tempfile.TemporaryDirectory() as tmp:
        name = os.path.basename(path)
        shutil.copyfile(path, os.path.join(tmp, name))
        out = name[:-2] + ".h"
        subprocess.run(["rpcgen", "-h", "-C", "-o", out, name], check=True, cwd=tmp)
        with open(os.path.join(tmp, out), encoding="latin-1") as f:
            text = f.read()
    text = re.sub(r"(?m)^extern .*_svc\(.*\n", "", text)
    return (lead.group(1) if lead else "") + text


def read_values(name):
    """Return the configure values of the file NAME in headers/configure.

    Each line gives a name and its value, which is the rest of the line
    (it can be empty). A line that starts with "#" is a comment.
    """
    values = {}
    with open(os.path.join(ROOT, "headers", "configure", name)) as f:
        for line in f:
            line = line.rstrip("\n")
            if line.strip() and not line.startswith("#"):
                key, _, value = line.partition(" ")
                values[key] = value
    return values


def configure_subst(text, values):
    """Put VALUES in place of the @NAME@ names of TEXT, as config.status does.

    A name that VALUES does not give is an error, so that a value is not
    forgotten. A name of VALUES that TEXT does not use is also an error.
    """
    names = set(re.findall(r"@([A-Za-z_][A-Za-z0-9_]*)@", text))
    missing = names - set(values)
    unused = set(values) - names
    if missing or unused:
        raise SystemExit("configure values: missing %s, unused %s"
                         % (sorted(missing), sorted(unused)))
    return re.sub(r"@([A-Za-z_][A-Za-z0-9_]*)@", lambda m: values[m.group(1)], text)


def ed_script(text, script):
    """Apply the ed SCRIPT to TEXT and return the result.

    The script can have only the commands that the Makefiles of the
    Darwin projects use: "/RE/c" and "Ni" (each followed by lines and a
    line with "."), "/RE/d" and "w". As in ed, the first line is the
    current line at the start, and a search starts at the line after
    the current line and continues from the first line. A search that
    finds no line is an error.
    """
    lines = text.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    cur = len(lines) - 1
    cmds = script.split("\n")
    i = 0
    while i < len(cmds):
        cmd = cmds[i]
        i += 1
        if cmd in ("", "w", "q", "wq"):
            continue
        m = re.match(r"^(?:/(.*)/|(\d+))([cid])$", cmd)
        if not m:
            raise SystemExit("ed: unknown command %r" % cmd)
        if m.group(2) is not None:
            line = int(m.group(2)) - 1
        else:
            pattern = re.compile(m.group(1))
            order = list(range(cur + 1, len(lines))) + list(range(0, cur + 1))
            found = [n for n in order if pattern.search(lines[n])]
            if not found:
                raise SystemExit("ed: no line matches %r" % m.group(1))
            line = found[0]
        new = []
        if m.group(3) in "ci":
            while cmds[i] != ".":
                new.append(cmds[i])
                i += 1
            i += 1
        if m.group(3) == "i":
            lines[line:line] = new
            cur = line + len(new) - 1
        else:
            lines[line:line + 1] = new
            cur = max(line + len(new) - 1, 0)
    return "\n".join(lines) + "\n"


def autoheader_subst(text, values):
    """Change the "#undef NAME" lines of TEXT as config.status does.

    A NAME that VALUES gives becomes "#define NAME VALUE". The other
    lines become "/* #undef NAME */". A name of VALUES that TEXT does not
    have is an error.
    """
    names = set(re.findall(r"(?m)^#undef ([A-Za-z_][A-Za-z0-9_]*)\s*$", text))
    unused = set(values) - names
    if unused:
        raise SystemExit("autoheader values: unused %s" % sorted(unused))

    def line(m):
        """Return the line that config.status writes for one #undef line."""
        name = m.group(1)
        if name in values:
            return "#define %s %s" % (name, values[name])
        return "/* #undef %s */" % name
    return re.sub(r"(?m)^#undef ([A-Za-z_][A-Za-z0-9_]*)\s*$", line, text)


# The platforms of the xnu builds other than Mac OS X (xnu-3248 and later
# name the watchOS and tvOS platforms too).
OTHER_PLATFORMS = {"PLATFORM_" + x for x in (
    "iPhoneOS", "iPhoneSimulator", "iPhoneOSNano", "iPhoneNanoSimulator", "tvOS", "AppleTVOS",
    "tvSimulator", "AppleTVSimulator", "WatchOS", "WatchSimulator")}


# The architectures that the SDK of macOS 10.15 removes from the headers.
OTHER_ARCHS = {"__arm__", "__arm64__"}


def xnu1015(text):
    """Return TEXT as the SDK of macOS 10.15 has an xnu user header.

    The xnu-6153 build also removes the DRIVERKIT blocks, and the SDK
    does not have the ARM branches.
    """
    text = unifdef(text, XNU_UNDEFINED | OTHER_PLATFORMS | {"DRIVERKIT"},
                   {"_OPEN_SOURCE_", "__OPEN_SOURCE__", "PLATFORM_MacOSX"})
    return unifdef_expr(text, OTHER_ARCHS)


def libc1015(text):
    """Return TEXT as the SDK of macOS 10.15 has a Libc-1353 header.

    The Libc build also removes the UNIFDEF_DRIVERKIT and
    UNIFDEF_POSIX_ILP32_ALLOW blocks, and the SDK does not have the ARM
    branches.
    """
    text = strip_libc(text)
    if "UNIFDEF" in text:
        text = unifdef(text, LIBC106_UNDEFINED | {"UNIFDEF_DRIVERKIT", "UNIFDEF_POSIX_ILP32_ALLOW"},
                       LIBC106_DEFINED)
    return unifdef_expr(text, OTHER_ARCHS)


# The platforms of SUPPORTED_PLATFORMS of xnu-7195 and later that are not macOS.
OTHER_PLATFORMS_11 = OTHER_PLATFORMS | {"PLATFORM_BridgeOS", "PLATFORM_DriverKit"}

# From macOS 13, xnu names the platforms XNU_PLATFORM_<name>, and later
# releases add XROS and XRSimulator.
XNU_OTHER_PLATFORMS = {"XNU_" + x for x in OTHER_PLATFORMS_11 | {"PLATFORM_XROS", "PLATFORM_XRSimulator"}}


def _paren_end(text, start):
    """Return the index after the ")" that closes the "(" at START of TEXT."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i + 1
    return len(text)


def _edit_calls(text, name_re, edit):
    """Replace each call NAME(...) of TEXT whose name matches NAME_RE with EDIT(name, args)."""
    out, pos = [], 0
    for m in re.finditer(r"\b(%s)\(" % name_re, text):
        if m.start() < pos:
            continue
        end = _paren_end(text, m.end() - 1)
        out.append(text[pos:m.start()])
        out.append(edit(m.group(1), text[m.end():end - 1]))
        pos = end
    out.append(text[pos:])
    return "".join(out)


def sdk11(text, spi=True):
    """Return TEXT as the SDK of macOS 11 and later changes an installed header.

    The SDK of macOS 11 and later does not name bridgeOS and the releases
    that were not shipped. It removes the RC_HIDE_ blocks (hardware that
    was not released) and the __DISPATCH_BUILDING_DISPATCH__ blocks, keeps
    the __APPLE_BLEACH_SDK__ blocks, writes 0 for TARGET_OS_BRIDGE and
    TARGET_OS_WIN32, removes the bridgeOS availability (also an
    API_UNAVAILABLE that names only bridgeOS), makes
    SPI_AVAILABLE an API_UNAVAILABLE of the same platforms, writes
    visionos for xros in the API_ macros, and writes 11.0 for 10.16 in
    the macOS availability.
    """
    undefined = set(re.findall(r"\bRC_HIDE_\w+", text)) | {"__DISPATCH_BUILDING_DISPATCH__"}
    text = unifdef_expr(text, undefined, {"__APPLE_BLEACH_SDK__"})
    text = re.sub(r"\bTARGET_OS_(BRIDGE|WIN32)\b", "0", text)
    # Remove the definitions of the __BRIDGEOS_ macros (with their #ifndef
    # guards), then the uses of the macros.
    text = re.sub(r"^[ \t]*#[ \t]*ifndef[ \t]+__BRIDGEOS_\w+[ \t]*\n[^\n]*\n[ \t]*#[ \t]*endif[^\n]*\n",
                  "", text, flags=re.M)
    text = re.sub(r"^[ \t]*#[ \t]*define[ \t]+__BRIDGEOS_\w+.*\n", "", text, flags=re.M)
    text = _edit_calls(text, r"__BRIDGEOS_\w+", lambda name, args: "")
    # A __BRIDGEOS_ macro that an #if compares stays, as in the SDK.
    text = re.sub(r"([<>=]\s*)?\b__BRIDGEOS_\w+", lambda m: m.group(0) if m.group(1) else "", text)
    text = re.sub(r",\s*bridgeos\b(\([^()]*\))?", "", text)
    # An API_UNAVAILABLE that names only bridgeOS goes away. The space
    # around it stays, as in the SDK.
    text = re.sub(r"\b_*API_UNAVAILABLE\(\s*bridgeos\s*\)", "", text)
    if spi:
        text = _edit_calls(text, "SPI_AVAILABLE", lambda name, args: "API_UNAVAILABLE(%s)" % ", ".join(
            re.findall(r"(\w+)\([^()]*\)", args)))
    # The availability macros name visionOS, never its other name xrOS.
    text = _edit_calls(text, r"_*API_[A-Z_]+", lambda name, args: "%s(%s)" % (
        name, re.sub(r"\bxros\b", "visionos", args)))
    return _edit_calls(text, r"macos|macosx|macOS|__OSX_[A-Z_]+|OBJC_AVAILABLE|OBJC_DEPRECATED",
                       lambda name, args: "%s(%s)" % (name, re.sub(r"\b10\.16\b", "11.0", args)))


def xnu11(text):
    """Return TEXT as the SDK of macOS 11 and later has an xnu user header.

    The xnu build removes the kernel-only, private, other-platform and
    DriverKit blocks. Its unifdef also decides the conditions with "||"
    and "&&". The ARM branches stay, because macOS 11 runs on arm64.
    Then the SDK changes the header (sdk11).
    """
    return sdk11(unifdef_expr(text, XNU_UNDEFINED | OTHER_PLATFORMS_11 | XNU_OTHER_PLATFORMS | {"DRIVERKIT"},
                              {"_OPEN_SOURCE_", "__OPEN_SOURCE__", "PLATFORM_MacOSX", "XNU_PLATFORM_MacOSX"}))


def xnu11iokit(text):
    """Return TEXT as the SDK of macOS 12 and later has an xnu IOKit user header.

    The same as xnu11, but the build defines IOKIT: the IOKIT blocks of
    the device headers stay, without their #if lines.
    """
    return sdk11(unifdef_expr(text, XNU_UNDEFINED | OTHER_PLATFORMS_11 | XNU_OTHER_PLATFORMS | {"DRIVERKIT"},
                              {"_OPEN_SOURCE_", "__OPEN_SOURCE__", "PLATFORM_MacOSX", "XNU_PLATFORM_MacOSX",
                               "IOKIT"}))


def user11(text):
    """Return TEXT as the SDK of macOS 12 and later has a user header of a project.

    The project build removes the kernel, DriverKit and Linux blocks
    (libdispatch, for example). Then the SDK changes the header (sdk11).
    """
    return sdk11(unifdef_expr(text, XNU_UNDEFINED | {"__linux__", "DRIVERKIT"}))


def libc11(text):
    """Return TEXT as the SDK of macOS 11 and later has a Libc header (see libc1015, with ARM)."""
    text = strip_libc(text)
    if "UNIFDEF" in text:
        text = unifdef_expr(text, LIBC106_UNDEFINED | {"UNIFDEF_DRIVERKIT", "UNIFDEF_POSIX_ILP32_ALLOW"},
                            LIBC106_DEFINED)
    return sdk11(text)


def xnu_user(text):
    """Return TEXT as the xnu build of 10.9 and later installs a user header.

    SINCFRAME_UNIFDEF of xnu-2422 to xnu-4570 removes the kernel-only,
    private and other-platform blocks, and keeps the Mac OS X blocks and
    the _OPEN_SOURCE_ and __OPEN_SOURCE__ blocks.
    """
    return unifdef(text, XNU_UNDEFINED | OTHER_PLATFORMS,
                   {"_OPEN_SOURCE_", "__OPEN_SOURCE__", "PLATFORM_MacOSX"})

TRANSFORMS = {
    "copy": lambda t: t,
    "striplibc": strip_libc,
    "xnu": lambda t: unifdef(t, XNU_UNDEFINED),
    # SINCFRAME_UNIFDEF of xnu-1456 also defines _OPEN_SOURCE_.
    "xnu106": lambda t: unifdef(t, XNU_UNDEFINED, {"_OPEN_SOURCE_"}),
    "libc106": libc106,
    # SINCFRAME_UNIFDEF of xnu-1699 also keeps the Mac OS X blocks of
    # PLATFORM_UNIFDEF and removes the iOS blocks.
    "xnu107": lambda t: unifdef(t, XNU_UNDEFINED | {"PLATFORM_iPhoneOS", "PLATFORM_iPhoneSimulator"},
                                {"_OPEN_SOURCE_", "PLATFORM_MacOSX"}),
    # The Mac OS X features of Libc-763 are those of Libc-594.
    "libc107": libc106,
    # SINCFRAME_UNIFDEF of xnu-2050 is that of xnu-1699.
    "xnu108": lambda t: unifdef(t, XNU_UNDEFINED | {"PLATFORM_iPhoneOS", "PLATFORM_iPhoneSimulator"},
                                {"_OPEN_SOURCE_", "PLATFORM_MacOSX"}),
    # The Mac OS X features of Libc-825 are those of Libc-594.
    "libc108": libc106,
    # SINCFRAME_UNIFDEF of xnu-2422 also defines __OPEN_SOURCE__.
    "xnu109": xnu_user,
    # The Mac OS X features of Libc-997 are those of Libc-594.
    "libc109": libc106,
    # SINCFRAME_UNIFDEF of xnu-2782 is that of xnu-2422.
    "xnu1010": xnu_user,
    # The Mac OS X features of Libc-1044 are those of Libc-594.
    "libc1010": libc106,
    # SINCFRAME_UNIFDEF of xnu-3248 is that of xnu-2422.
    "xnu1011": xnu_user,
    # The Mac OS X features of Libc-1082 are those of Libc-594.
    "libc1011": libc106,
    # SINCFRAME_UNIFDEF of xnu-3789 is that of xnu-2422.
    "xnu1012": xnu_user,
    # The Mac OS X features of Libc-1158 are those of Libc-594.
    "libc1012": libc106,
    # SINCFRAME_UNIFDEF of xnu-4570 is that of xnu-2422.
    "xnu1013": xnu_user,
    # The Mac OS X features of Libc-1244 are those of Libc-594.
    "libc1013": libc106,
    # SINCFRAME_UNIFDEF of xnu-4903 is that of xnu-2422.
    "xnu1014": xnu_user,
    # The Mac OS X features of Libc-1272 are those of Libc-594.
    "libc1014": libc106,
    # SINCFRAME_UNIFDEF of xnu-6153 is that of xnu-2422.
    "xnu1015": xnu1015,
    "xnu11": xnu11,
    "copy11": sdk11,
    "xnu11iokit": xnu11iokit,
    "user11": user11,
    "libc11": libc11,
    # The Mac OS X features of Libc-1353 are those of Libc-594.
    "libc1015": libc1015,
    "xnukernel": xnu_kernel,
    "xnuversion": xnu_version,
    "ionetkernel": ionet_kernel,
    "carboncore": lambda t: re.sub(r"#include <(ConditionalMacros|MacTypes|MacErrors|Endian)\.h>",
                                   r"#include <CarbonCore/\1.h>", t),
    "carbonconfig": carbon_config,
}


def read_table(path):
    """Return the rows of the tab-separated table at PATH, without comments."""
    rows = []
    with open(path) as f:
        for line in f:
            if line.strip() and not line.startswith("#"):
                rows.append(line.rstrip("\n").split("\t"))
    return rows


def write(path, text):
    """Write TEXT to PATH, making its folder first."""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="latin-1") as f:
        f.write(text)


def install_manifest(src, out, name="darwin.manifest"):
    """Install the headers of the manifest NAME (in headers/) from SRC into OUT.

    The configure and autoheader transforms take a fourth column: the
    file of headers/configure that gives the values.
    """
    rows = read_table(os.path.join(ROOT, "headers", name))
    for row in rows:
        dest, source, transform = row[:3]
        with open(os.path.join(src, source), encoding="latin-1") as f:
            text = f.read()
        if transform == "rpcgen":
            changed = rpcgen_header(os.path.join(src, source))
        elif transform == "configure":
            changed = configure_subst(text, read_values(row[3]))
        elif transform in ("configure106", "configure107"):
            changed = configure_subst(text, read_values(row[3]))
            if len(row) > 4:
                with open(os.path.join(src, row[4]), encoding="latin-1") as f:
                    changed = ed_script(changed, f.read())
        elif transform == "autoheader":
            changed = autoheader_subst(text, read_values(row[3]))
        else:
            changed = TRANSFORMS[transform](text)
        if changed != text:
            changed = notice(source, transform) + changed
        write(os.path.join(out, dest), changed)
    return len(rows)


def run_mig(src, out, name="mig.list", xnu_tag="xnu-792.25.20"):
    """Make the Mach interface headers of headers/NAME into OUT.

    XNU_TAG is the xnu project whose osfmk folder has the included .defs
    files.
    A destination that starts with "../frameworks/" is a framework header.
    An optional fourth column gives more C preprocessor flags ("-" for
    none). The flag -sheader makes the server header in place of the user
    header; it goes to MIG, not to the preprocessor. An optional fifth
    column gives a transform (see TRANSFORMS) for the header that MIG
    makes.
    """
    rows = read_table(os.path.join(ROOT, "headers", name))
    xnu = os.path.join(src, xnu_tag, "osfmk")
    with tempfile.TemporaryDirectory() as tmp:
        for row in rows:
            dest, defs, arch = row[:3]
            flags = row[3].split() if len(row) > 3 and row[3] != "-" else []
            transform = row[4] if len(row) > 4 else "copy"
            kind = "-header"
            if "-sheader" in flags:
                flags.remove("-sheader")
                kind = "-sheader"
            defs_path = os.path.join(src, defs)
            # A header for all processors is made for PowerPC, or for
            # i386 when the xnu project has no PowerPC files (xnu-1699).
            any_arch = "powerpc" if os.path.isdir(os.path.join(xnu, "mach", "ppc")) else "i386"
            target = {"ppc": "powerpc", "i386": "i386", "x86_64": "x86_64",
                      "-": any_arch}[arch]
            cpp = subprocess.run(
                [CLANG, "--target=%s-apple-darwin8" % target, "-E", "-x", "c",
                 "-D__MACH30__"] + flags + ["-I", os.path.dirname(defs_path), "-I", xnu,
                 defs_path], check=True, capture_output=True).stdout
            header = os.path.join(tmp, "out.h")
            other = ["-header", "/dev/null"] if kind == "-sheader" else []
            subprocess.run([MIGCOM, kind, header] + other + ["-user", "/dev/null",
                            "-server", "/dev/null"], input=cpp, check=True,
                           cwd=tmp)
            with open(header, encoding="latin-1") as f:
                made = f.read()
            text = TRANSFORMS[transform](made)
            # The interface definitions are under the Apple Public Source
            # License, and this header is made from them.
            change = ""
            if text != made:
                change = " * Then %s.\n" % NOTICES[transform]
            write(os.path.join(out, dest),
                  "/*\n * Made by MIG from %s of the Darwin sources, which is under\n"
                  " * the Apple Public Source License (see LICENSES/).\n%s */\n%s"
                  % (defs, change, text))
    return len(rows)


def install_cf(src, out):
    """Install the public CoreFoundation headers of CF next to OUT."""
    cf = os.path.join(src, "CF-368.28")
    dest = os.path.join(os.path.dirname(out), "frameworks",
                        "CoreFoundation.framework", "Headers")
    if os.path.isdir(dest):
        shutil.rmtree(dest)
    n = 0
    for d, _, files in os.walk(cf):
        if "/." in d:
            continue
        for name in files:
            # Public CF headers are CF*.h without "Private" or "Internal".
            if (name.startswith("CF") or name == "CoreFoundation.h") and name.endswith(".h") \
                    and "Private" not in name and "Internal" not in name and name != "CFRuntime.h":
                shutil.copyfile(os.path.join(d, name), os.path.join(_mk(dest), name))
                n += 1
    return n


def install_frameworks(src, out):
    """Install the headers of the framework manifests into the frameworks folder.

    The manifests are headers/frameworks.manifest and
    headers/kernel.manifest (the Kernel.framework headers).
    """
    rows = []
    for name in ("frameworks.manifest", "kernel.manifest"):
        rows += read_table(os.path.join(ROOT, "headers", name))
    fwroot = os.path.join(os.path.dirname(out), "frameworks")
    for hdir in sorted({row[0].split("/Headers/")[0] for row in rows}):
        path = os.path.join(fwroot, hdir, "Headers")
        if os.path.isdir(path):
            shutil.rmtree(path)
    for dest, source, transform in rows:
        with open(os.path.join(src, source), encoding="latin-1") as f:
            text = f.read()
        changed = TRANSFORMS[transform](text)
        if changed != text:
            changed = notice(source, transform) + changed
        write(os.path.join(fwroot, dest), changed)
    return len(rows)


def install_own(out):
    """Copy the headers of this project (headers/own) into OUT."""
    own = os.path.join(here, "..", "headers", "own")
    n = 0
    for d, _, files in os.walk(own):
        for name in files:
            rel = os.path.relpath(os.path.join(d, name), own)
            with open(os.path.join(d, name)) as f:
                write(os.path.join(out, rel), f.read())
            n += 1
    return n


def install_own_frameworks(out):
    """Copy the framework headers of this project (headers/own-frameworks) next to OUT."""
    own = os.path.join(ROOT, "headers", "own-frameworks")
    fwroot = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks")
    n = 0
    for d, _, files in os.walk(own):
        for name in files:
            rel = os.path.relpath(os.path.join(d, name), own)
            with open(os.path.join(d, name)) as f:
                write(os.path.join(fwroot, rel), f.read())
            n += 1
    return n


def copy_tree(src_dir, out):
    """Copy the files of SRC_DIR into OUT and return their number."""
    n = 0
    for d, _, files in os.walk(src_dir):
        for name in files:
            rel = os.path.relpath(os.path.join(d, name), src_dir)
            with open(os.path.join(d, name)) as f:
                write(os.path.join(out, rel), f.read())
            n += 1
    return n


def install_release(src, out, release, xnu_tag):
    """Install the headers of Mac OS X RELEASE into OUT/../include-RELEASE.

    The folder holds only the headers that are different on the release:
    the headers of headers/darwin-RELEASE.manifest, the MIG headers of
    headers/mig-RELEASE.list (from the .defs files of XNU_TAG) and our
    own headers of headers/own-RELEASE. Then the patches of
    headers/patches-RELEASE are applied. build-sysroot.sh copies the
    folder over include/ for the sysroot of the release and of the
    later releases. The function returns the number of headers.
    """
    dest = os.path.join(os.path.dirname(os.path.abspath(out)), "include-" + release)
    if os.path.isdir(dest):
        shutil.rmtree(dest)
    n = install_manifest(src, dest, "darwin-%s.manifest" % release)
    n += run_mig(src, dest, "mig-%s.list" % release, xnu_tag)
    n += copy_tree(os.path.join(ROOT, "headers", "own-" + release), dest)
    if release in SYMBOL_VERSIONS:
        versions = SYMBOL_VERSIONS[release]
        if isinstance(versions, str):
            versions = availability_versions(src, versions)
        n += make_sys_headers(src, dest, xnu_tag, *versions)
        if isinstance(SYMBOL_VERSIONS[release], str):
            n += make_availability(src, dest, SYMBOL_VERSIONS[release])
        # The patches of 10.7 and 10.8 add their macros to AvailabilityMacros.h.
        # From 10.9, the manifest gives the AvailabilityMacros.h of xnu.
        if not os.path.exists(os.path.join(dest, "AvailabilityMacros.h")):
            shutil.copy(os.path.join(out, "AvailabilityMacros.h"), dest)
            n += 1
    pdir = os.path.join(ROOT, "headers", "patches-" + release)
    for name in sorted(x for x in os.listdir(pdir) if x.endswith(".patch")) if os.path.isdir(pdir) else []:
        subprocess.run(["patch", "-s", "-p1", "--no-backup-if-mismatch", "-d", dest,
                        "-i", os.path.join(pdir, name)], check=True)
    return n


def install_old(src, out, release):
    """Install the headers of an old Mac OS X RELEASE into OUT/../include-RELEASE.

    The folder holds the headers of headers/darwin-RELEASE.manifest, with
    the patches of headers/patches-RELEASE (if the folder is there).
    build-sysroot.sh copies include-10.2 (OpenSSL 0.9.6e) over include/
    for the sysroots of 10.0 to 10.2, and include-10.1 (the BSD curses.h
    of Libcurses-24) for the sysroots of 10.0 and 10.1. The function
    returns the number of headers.
    """
    dest = os.path.join(os.path.dirname(os.path.abspath(out)), "include-" + release)
    if os.path.isdir(dest):
        shutil.rmtree(dest)
    n = install_manifest(src, dest, "darwin-%s.manifest" % release)
    pdir = os.path.join(ROOT, "headers", "patches-" + release)
    if os.path.isdir(pdir):
        for name in sorted(x for x in os.listdir(pdir) if x.endswith(".patch")):
            subprocess.run(["patch", "-s", "-p1", "--no-backup-if-mismatch", "-d", dest,
                            "-i", os.path.join(pdir, name)], check=True)
    return n


# The releases that the generated headers of each release name, as in
# Availability.h of headers/own-RELEASE: Mac OS X 10.0 to 10.7 and iOS
# 2.0 to 5.0 for xnu-1699 (10.7), and Mac OS X 10.0 to 10.8 and iOS 2.0
# to 6.0 for xnu-2050 (10.8), and Mac OS X 10.0 to 10.9 and iOS 2.0 to
# 7.0 for xnu-2422 (10.9), and Mac OS X 10.0 to 10.10 and iOS 2.0 to 8.0
# for xnu-2782 (10.10), and Mac OS X 10.0 to 10.11 and iOS 2.0 to 9.0 for
# xnu-3248 (10.11) with 10.10.2 and 10.10.3, as Availability.h of xnu-3248
# names them. From 10.12, the releases come from AvailabilityVersions.
IOS_VERSIONS = ["2.0", "2.1", "2.2", "3.0", "3.1", "3.2", "4.0", "4.1", "4.2", "4.3", "5.0"]
SYMBOL_VERSIONS = {
    "10.7": (["10.%d" % i for i in range(8)], IOS_VERSIONS),
    "10.8": (["10.%d" % i for i in range(9)], IOS_VERSIONS + ["5.1", "6.0"]),
    "10.9": (["10.%d" % i for i in range(10)], IOS_VERSIONS + ["5.1", "6.0", "6.1", "7.0"]),
    "10.10": (["10.%d" % i for i in range(11)], IOS_VERSIONS + ["5.1", "6.0", "6.1", "7.0", "7.1", "8.0"]),
    "10.11": (["10.%d" % i for i in range(11)] + ["10.10.2", "10.10.3", "10.11"],
              IOS_VERSIONS + ["5.1", "6.0", "6.1", "7.0", "7.1", "8.0", "8.1", "8.2", "8.3", "8.4", "9.0"]),
    # From 10.12, availability.pl of AvailabilityVersions gives the releases.
    "10.12": "AvailabilityVersions-26.50.4",
    "10.13": "AvailabilityVersions-32.60.1",
    "10.14": "AvailabilityVersions-33.200.3",
    "10.15": "AvailabilityVersions-45.11",
    "macos11": "AvailabilityVersions-80.1",
    "macos12": "AvailabilityVersions-106.1",
    "macos13": "AvailabilityVersions-115.4",
    "macos14": "AvailabilityVersions-141",
    "macos15": "AvailabilityVersions-151",
    "macos26": "AvailabilityVersions-157.2",
    "macos27": "AvailabilityVersions-157.2",
}

# The releases of macOS 11 and later with Darwin headers, and their xnu.
# macOS 27 has no public sources yet; its headers are those of 26.
MACOS_RELEASES = [("11", "xnu-7195.101.1"), ("12", "xnu-8020.101.4"), ("13", "xnu-8796.101.5"),
                  ("14", "xnu-10063.121.3"), ("15", "xnu-11417.121.6"), ("26", "xnu-12377.121.6"),
                  ("27", "xnu-12377.121.6")]


def availability_versions(src, tag):
    """Return the Mac OS X and iOS releases that availability.pl of TAG prints.

    TAG is a tag of the AvailabilityVersions project. The function
    returns two lists, as SYMBOL_VERSIONS gives them.
    """
    # From AvailabilityVersions-141, the Python script "availability" has
    # the releases, and availability.pl is an old copy.
    tool = os.path.join(src, tag, "availability")
    cmd = [sys.executable, "-I", tool] if os.path.isfile(tool) else ["perl", tool + ".pl"]
    return tuple(subprocess.run(cmd + [opt], check=True, capture_output=True,
                                text=True).stdout.split() for opt in ("--macosx", "--ios"))


# The availability headers that AvailabilityVersions-141 and later make
# from their templates, and where the SDK has them.
AVAILABILITY_TEMPLATES = {"Availability.h": "Availability.h",
                          "AvailabilityInternal.h": "AvailabilityInternal.h",
                          "AvailabilityInternalLegacy.h": "AvailabilityInternalLegacy.h",
                          "AvailabilityMacros.h": "AvailabilityMacros.h",
                          "AvailabilityVersions.h": "AvailabilityVersions.h",
                          "os_availability.h": "os/availability.h"}


def make_availability(src, out, tag):
    """Make the availability headers of AvailabilityVersions TAG into OUT.

    From AvailabilityVersions-141, the project makes Availability.h and
    the related headers from templates/ with its script "availability".
    The function runs the script as the project build does, then makes
    the SDK changes of sdk11. For an older TAG (no templates/) the
    function does nothing. The function returns the number of headers.
    """
    base = os.path.join(src, tag)
    if not os.path.isdir(os.path.join(base, "templates")):
        return 0
    with tempfile.TemporaryDirectory() as tmp:
        # The build first puts the version data into a copy of the script.
        tool = os.path.join(tmp, "availability")
        run = lambda script, *args: subprocess.run([sys.executable, "-I", script] + list(args), check=True)
        run(os.path.join(base, "availability"), "--preprocess", os.path.join(base, "availability"), tool)
        for name, dest in AVAILABILITY_TEMPLATES.items():
            made = os.path.join(tmp, name)
            run(tool, "--preprocess", os.path.join(base, "templates", name), made)
            with open(made, encoding="latin-1") as f:
                # The SDK has no bridgeOS releases: remove their lines.
                text = re.sub(r"^.*__BRIDGEOS_\w+.*\n", "", f.read(), flags=re.M)
            write(os.path.join(out, dest),
                  "/*\n * Made by %s/availability from templates/%s of the Darwin\n"
                  " * sources, which are under the Apple Public Source License (see\n"
                  " * LICENSES/), with the SDK changes of tools/install-headers.py (sdk11).\n */\n%s"
                  % (tag, name, sdk11(text, spi=False)))
    return len(AVAILABILITY_TEMPLATES)


def make_sys_headers(src, out, xnu_tag, macosx_versions, ios_versions):
    """Make sys/_symbol_aliasing.h and sys/_posix_availability.h of XNU_TAG into OUT.

    The xnu build makes these headers with scripts of bsd/sys. The
    script of _symbol_aliasing.h gets the releases from availability.pl
    of the SDK. This function gives the script a replacement that prints
    MACOSX_VERSIONS and IOS_VERSIONS. The function returns the number of
    headers.
    """
    sysdir = os.path.join(src, xnu_tag, "bsd", "sys")
    with tempfile.TemporaryDirectory() as tmp:
        libexec = os.path.join(tmp, "usr", "local", "libexec")
        os.makedirs(libexec)
        tool = os.path.join(libexec, "availability.pl")
        with open(tool, "w") as f:
            f.write('#!/bin/sh\ncase $1 in\n--ios) echo %s ;;\n*) echo %s ;;\nesac\n'
                    % (" ".join(ios_versions), " ".join(macosx_versions)))
        os.chmod(tool, 0o755)
        for name in ("_symbol_aliasing.h", "_posix_availability.h"):
            script = "make%s.sh" % name[:-2]
            made = os.path.join(tmp, name)
            path = os.path.join(sysdir, script)
            # From xnu-2050 the scripts take the SDK as their first argument.
            with open(path) as f:
                args = [tmp, made] if 'SDKROOT="$1"' in f.read() else [made]
            subprocess.run(["bash", path] + args, check=True, env=dict(os.environ, SDKROOT=tmp))
            with open(made) as f:
                text = f.read()
            write(os.path.join(out, "sys", name),
                  "/*\n * Made by %s/bsd/sys/%s of the Darwin sources, which is under\n"
                  " * the Apple Public Source License (see LICENSES/), for Mac OS X %s\n"
                  " * and iOS %s.\n */\n%s"
                  % (xnu_tag, script, " ".join(macosx_versions), " ".join(ios_versions), text))
    return 2


def apply_patches(out):
    """Apply the patches of headers/patches to the headers in OUT."""
    pdir = os.path.join(ROOT, "headers", "patches")
    n = 0
    # The patches of headers/patches/frameworks change the framework
    # headers in OUT/../frameworks.
    for sub, dest in (("", out), ("frameworks", os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks"))):
        d = os.path.join(pdir, sub)
        for name in sorted(x for x in os.listdir(d) if x.endswith(".patch")):
            subprocess.run(["patch", "-s", "-p1", "--no-backup-if-mismatch", "-d", dest,
                            "-i", os.path.join(d, name)], check=True)
            n += 1
    return n


def _mk(path):
    """Make the folder PATH if it is not there, and return it."""
    os.makedirs(path, exist_ok=True)
    return path


def main():
    """Install all headers into the include folder that the command line names."""
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    src, out = sys.argv[1], sys.argv[2]
    n = install_manifest(src, out) + install_manifest(src, out, "darwin-10.5.manifest")
    c = install_cf(src, out)
    f = install_frameworks(src, out)
    # After install_frameworks, which removes the framework Headers folders.
    m = run_mig(src, out)
    o = install_own(out) + install_own_frameworks(out)
    p = apply_patches(out)
    install_old(src, out, "10.1")
    install_old(src, out, "10.2")
    s = install_release(src, out, "10.6", "xnu-1456.1.26")
    s7 = install_release(src, out, "10.7", "xnu-1699.22.73")
    s8 = install_release(src, out, "10.8", "xnu-2050.48.11")
    s9 = install_release(src, out, "10.9", "xnu-2422.115.4")
    s10 = install_release(src, out, "10.10", "xnu-2782.40.9")
    s11 = install_release(src, out, "10.11", "xnu-3248.60.10")
    s12 = install_release(src, out, "10.12", "xnu-3789.70.16")
    s13 = install_release(src, out, "10.13", "xnu-4570.71.2")
    s14 = install_release(src, out, "10.14", "xnu-4903.221.2")
    s15 = install_release(src, out, "10.15", "xnu-6153.141.1")
    s110 = sum(install_release(src, out, "macos" + r, xnu) for r, xnu in MACOS_RELEASES)
    print("installed %d Darwin headers, %d MIG headers, %d CoreFoundation headers,"
          " %d framework headers, %d own headers; applied %d patches; %d headers of 10.6;"
          " %d headers of 10.7, %d headers of 10.8, %d headers of 10.9, %d headers of 10.10,"
          " %d headers of 10.11, %d headers of 10.12, %d headers of 10.13,"
          " %d headers of 10.14, %d headers of 10.15, %d headers of macOS 11 and later"
          % (n, m, c, f, o, p, s, s7, s8, s9, s10, s11, s12, s13, s14, s15, s110))
    subprocess.run([sys.executable, os.path.join(here, "gen-carbon.py"),
                    os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks")], check=True)


if __name__ == "__main__":
    main()
