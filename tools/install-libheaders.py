#!/usr/bin/env python3
"""Install the headers of the /usr/lib libraries from their Darwin projects.

Usage: install-libheaders.py SRC SYSROOT OUT [LIBRARY...]

SRC holds the Darwin projects of headers/sources (tools/fetch-sources.sh).
SYSROOT is a sysroot of this SDK for Mac OS X 10.4 (build-sysroot.sh),
which the configure scripts of some libraries need. OUT is the include
folder to write, normally include/ of this repository. The recipe
openssl097b is for OUT = include-10.3/ (it is not in the default list).

For each library, the script does what the Makefile of its Darwin
project does before the build: it unpacks the source archive and applies
the patches of the project (AEP_Patches). When the library makes some
of its headers with its configure script, the script runs configure for
PowerPC Mac OS X 10.4 with clang. Then it copies the public headers into
OUT and applies the patches of this project in headers/patches/libs/LIBRARY.

The configure scripts need clang (CLANG, default: clang) and ld64 for
PowerPC (powerpc-apple-darwin8-ld on PATH).
"""

import glob
import os
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile

CLANG = os.environ.get("CLANG", "clang")
HOST = "powerpc-apple-darwin8"


def unpack(src, tag, archive, work):
    """Unpack ARCHIVE of the project TAG into WORK and return the source folder."""
    proj = os.path.join(src, tag)
    with tarfile.open(os.path.join(proj, archive)) as t:
        t.extractall(work, filter="fully_trusted")
        top = t.getnames()[0].split("/")[0]
    return os.path.join(work, top)


def aep_patches(src, tag):
    """Return the patches that the Makefile of the project TAG applies (AEP_Patches)."""
    with open(os.path.join(src, tag, "Makefile")) as f:
        text = f.read().replace("\\\n", " ")
    m = re.search(r"^AEP_Patches\s*=([^#\n]*)", text, re.M)
    return m.group(1).split() if m else []


def patch(src, tag, tree, names=None):
    """Apply the patches NAMES (default: AEP_Patches) of the project TAG to TREE.

    Most Makefiles of the Darwin projects do not stop when a hunk of a
    patch fails, and some patches have hunks that fail. This function
    does the same: it applies the hunks that apply.
    """
    for name in names if names is not None else aep_patches(src, tag):
        with open(os.path.join(src, tag, "patches", name)) as f:
            subprocess.run(["patch", "-s", "-f", "-p0", "--no-backup-if-mismatch", "-d", tree],
                           stdin=f, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def configure(tree, sysroot, *flags, script="./configure", out=None):
    """Run the configure script of TREE for PowerPC Mac OS X 10.4.

    The headers that the script installed before (in OUT) are on the
    include path, so that configure finds the libraries that it needs.
    """
    cc = "%s --target=%s -isysroot %s -mmacosx-version-min=10.4" % (CLANG, HOST, sysroot)
    if out:
        cc += " -I" + out
    env = dict(os.environ, CC=cc, CPP=cc + " -E", CFLAGS="-O2", LDFLAGS="")
    subprocess.run([script, "--host=" + HOST, "--build=x86_64-pc-linux-gnu",
                    "--prefix=/usr"] + list(flags), cwd=tree, env=env, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def subst(source, dest, values):
    """Write SOURCE to DEST with each @NAME@ replaced by VALUES[NAME], as configure does."""
    with open(source) as f:
        text = f.read()
    text = re.sub(r"@([A-Z_][A-Z0-9_]*)@", lambda m: values[m.group(1)], text)
    with open(dest, "w") as f:
        f.write(text)


def install(tree, out, pairs):
    """Copy each (destination, source) of PAIRS from TREE into OUT."""
    n = 0
    for dest, source in pairs:
        target = os.path.join(out, dest)
        os.makedirs(os.path.dirname(target), exist_ok=True)
        shutil.copyfile(os.path.join(tree, source), target)
        n += 1
    return n


def headers_in(tree, folder, dest, exclude=()):
    """Return (destination, source) pairs for the headers in FOLDER of TREE."""
    out = []
    for path in sorted(glob.glob(os.path.join(tree, folder, "*.h"))):
        name = os.path.basename(path)
        if name not in exclude:
            out.append((os.path.join(dest, name), os.path.join(folder, name)))
    return out


def makefile_list(tree, makefile, var):
    """Return the words of the variable VAR in the Makefile.am at TREE/MAKEFILE."""
    with open(os.path.join(tree, makefile)) as f:
        text = f.read().replace("\\\n", " ")
    m = re.search(r"^%s\s*=(.*)$" % re.escape(var), text, re.M)
    return m.group(1).split() if m else []


def own_patches(name, out):
    """Apply the patches of headers/patches/libs/NAME to the headers in OUT.

    These patches of this project add the names of later releases (for
    example Mac OS X 10.5) that the library exports. Each patch adds a
    notice that tells the change and its date.
    """
    pdir = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                        "headers", "patches", "libs", name)
    for path in sorted(glob.glob(os.path.join(pdir, "*.patch"))):
        subprocess.run(["patch", "-s", "-p1", "--no-backup-if-mismatch", "-d", out,
                        "-i", path], check=True)


# Each recipe takes (src, sysroot, work, out) and returns the number of
# headers that it installed.

def zlib(src, sysroot, work, out):
    """zlib 1.2.3: zlib.h and zconf.h (zconf.in.h after Apple's patch)."""
    tree = unpack(src, "zlib-18", "zlib-1.2.3.tar.bz2", work)
    patch(src, "zlib-18", tree, ["zconf.in.h.diff", "zlib.h.diff"])
    return install(tree, out, [("zlib.h", "zlib.h"), ("zconf.h", "zconf.in.h")])


def libxml2(src, sysroot, work, out):
    """libxml2 2.6.16: libxml2/libxml/*.h (xmlversion.h from configure)."""
    tag = "libxml2-16"
    tree = unpack(src, tag, "libxml2-2.6.16.tar.bz2", work)
    patch(src, tag, tree, [p for p in aep_patches(src, tag) if p != "xmlversion.h.diff"])
    configure(tree, sysroot, "--enable-static=no", "--with-python=no", out=out)
    names = makefile_list(tree, "include/libxml/Makefile.am", "xmlinc_HEADERS")
    names += makefile_list(tree, "include/libxml/Makefile.am", "nodist_xmlinc_HEADERS")
    names = sorted(set(names) | {"xmlversion.h"})
    n = install(tree, out, [("libxml2/libxml/" + n, "include/libxml/" + n) for n in names])
    return n + libxml2_273(src, release_out(out, "10.6"))


def libxml2_273(src, out):
    """libxml2 2.7.3 (libxml2-21.15.1, Mac OS X 10.6 and 10.7): libxml2/libxml/*.h.

    The project has the source with the changes of Apple. Its Makefile
    gives --with-iconv=no and --with-icu=yes to configure. The other
    features have the values that configure gives by default on Mac OS
    X (no memory debug, no run debug, no trio, ".so" modules). The
    function writes xmlversion.h with these values, as configure does.
    """
    tree = os.path.join(src, "libxml2-21.15.1", "libxml2")
    values = {"VERSION": "2.7.3", "LIBXML_VERSION_NUMBER": "20703",
              "LIBXML_VERSION_EXTRA": "", "MODULE_EXTENSION": ".so"}
    for name in ("C14N", "CATALOG", "DEBUG", "DOCB", "FTP", "HTML", "HTTP", "ICU",
                 "ISO8859X", "LEGACY", "MODULES", "OUTPUT", "PATTERN", "PUSH", "READER",
                 "REGEXPS", "SAX1", "SCHEMAS", "SCHEMATRON", "THREADS", "TREE", "VALID",
                 "WRITER", "XINCLUDE", "XPATH", "XPTR", "ZLIB"):
        values["WITH_" + name] = "1"
    for name in ("ICONV", "MEM_DEBUG", "RUN_DEBUG", "TRIO"):
        values["WITH_" + name] = "0"
    dest = os.path.join(out, "libxml2", "libxml")
    os.makedirs(dest, exist_ok=True)
    subst(os.path.join(tree, "include", "libxml", "xmlversion.h.in"),
          os.path.join(dest, "xmlversion.h"), values)
    names = makefile_list(tree, "include/libxml/Makefile.am", "xmlinc_HEADERS")
    return 1 + install(tree, out, [("libxml2/libxml/" + n, "include/libxml/" + n)
                                   for n in sorted(set(names)) if n != "xmlversion.h"])


def bzip2(src, sysroot, work, out):
    """bzip2: bzlib.h."""
    tag = "bzip2-16"
    tree = unpack(src, tag, "bzip2-1.0.4.tar.gz", work)
    return install(tree, out, [("bzlib.h", "bzlib.h")])


def libiconv(src, sysroot, work, out):
    """libiconv 1.9: iconv.h, libcharset.h and localcharset.h (from configure)."""
    tree = os.path.join(work, "libiconv")
    shutil.copytree(os.path.join(src, "libiconv-13.2", "libiconv"), tree, symlinks=True)
    configure(tree, sysroot, "--disable-static", "--enable-extra-encodings", out=out)
    return install(tree, out, [("iconv.h", "include/iconv.h"),
                               ("libcharset.h", "libcharset/include/libcharset.h.in"),
                               ("localcharset.h", "libcharset/include/localcharset.h.in")])


def libxslt(src, sysroot, work, out):
    """libxslt 1.1.12: libxslt/*.h and libexslt/*.h (the config headers from configure)."""
    tag = "libxslt-8.4.3"
    tree = unpack(src, tag, "libxslt-1.1.12.tar.bz2", work)
    patch(src, tag, tree)
    # The configure script needs xml2-config of an installed libxml2.
    # The config headers take only these values of it.
    values = {"VERSION": "1.1.12", "LIBXSLT_VERSION_NUMBER": "10112",
              "LIBEXSLT_VERSION_NUMBER": "810", "LIBXSLT_VERSION_EXTRA": "",
              "LIBEXSLT_VERSION_EXTRA": "", "WITH_DEBUGGER": "1", "WITH_MEM_DEBUG": "0",
              "WITH_TRIO": "0", "WITH_XSLT_DEBUG": "1", "WITH_CRYPTO": "0"}
    for name in ("libxslt/xsltconfig.h", "libexslt/exsltconfig.h"):
        subst(os.path.join(tree, name + ".in"), os.path.join(tree, name), values)
    pairs = []
    for folder, var in (("libxslt", "xsltinc_HEADERS"), ("libexslt", "exsltinc_HEADERS")):
        names = makefile_list(tree, folder + "/Makefile.am", var)
        names += makefile_list(tree, folder + "/Makefile.am", "nodist_" + var)
        for n in sorted(set(n for n in names if n.endswith(".h"))):
            pairs.append((folder + "/" + n, folder + "/" + n))
    return install(tree, out, pairs) + libxslt_1124(src, release_out(out, "10.6"))


def libxslt_1124(src, out):
    """libxslt 1.1.24 (libxslt-10.10, Mac OS X 10.6 and 10.7): libxslt/*.h and libexslt/*.h.

    The project has the source with the changes of Apple. The function
    makes the config headers with the values that configure gives on
    Mac OS X with the flags of the Makefile (--without-python): the
    debugger, the debug messages and the dlopen modules, but no
    libgcrypt.
    """
    tree = os.path.join(src, "libxslt-10.10", "libxslt")
    values = {"VERSION": "1.1.24", "LIBXSLT_VERSION_NUMBER": "10124",
              "LIBEXSLT_VERSION_NUMBER": "813", "LIBXSLT_VERSION_EXTRA": "",
              "LIBEXSLT_VERSION_EXTRA": "", "WITH_DEBUGGER": "1", "WITH_MEM_DEBUG": "0",
              "WITH_TRIO": "0", "WITH_XSLT_DEBUG": "1", "WITH_CRYPTO": "0", "WITH_MODULES": "1",
              "LIBXSLT_DEFAULT_PLUGINS_PATH": "/usr/lib/libxslt-plugins"}
    pairs = []
    for folder, var in (("libxslt", "xsltinc_HEADERS"), ("libexslt", "exsltinc_HEADERS")):
        os.makedirs(os.path.join(out, folder), exist_ok=True)
        config = folder.replace("lib", "") + "config.h"
        subst(os.path.join(tree, folder, config + ".in"), os.path.join(out, folder, config), values)
        names = makefile_list(tree, folder + "/Makefile.am", var)
        for n in sorted(set(n for n in names if n.endswith(".h") and n != config)):
            pairs.append((folder + "/" + n, folder + "/" + n))
    return install(tree, out, pairs) + 2


def openssl(src, sysroot, work, out):
    """OpenSSL 0.9.7i: openssl/*.h (opensslconf.h from Configure darwin-ppc-cc)."""
    tag = "OpenSSL-26.2"
    tree = unpack(src, tag, "openssl-0.9.7i.tar.gz", work)
    patch(src, tag, tree)
    subprocess.run(["perl", "./Configure", "darwin-ppc-cc", "no-idea", "no-asm",
                    "--prefix=/usr"], cwd=tree, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    inc = os.path.join(tree, "include", "openssl")
    pairs = []
    for name in sorted(os.listdir(inc)):
        # The files of include/openssl are links to the headers in crypto/
        # and ssl/. Apple's Makefile removes the link dh.h after the
        # unpack, and the build makes it again.
        if name.endswith(".h"):
            real = os.path.relpath(os.path.realpath(os.path.join(inc, name)), tree)
            pairs.append(("openssl/" + name, real))
    return install(tree, out, pairs)


def openssl097b(src, sysroot, work, out):
    """OpenSSL 0.9.7b of Mac OS X 10.3: openssl/*.h, for OUT = include-10.3.

    The project OpenSSL-22 has the unpacked source. Configure makes
    opensslconf.h and "make links" makes the links of include/openssl,
    with the options of the Makefile of the project (no-idea). This
    recipe is not in ORDER: build-sysroot.sh copies include-10.3/ over
    include/ for the sysroot of 10.3 only.
    """
    tree = os.path.join(work, "openssl")
    shutil.copytree(os.path.join(src, "OpenSSL-22", "openssl"), tree, symlinks=True)
    for cmd in (["perl", "./Configure", "darwin-ppc-cc", "no-idea", "no-asm", "--prefix=/usr"],
                ["make", "links"]):
        subprocess.run(cmd, cwd=tree, check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    inc = os.path.join(tree, "include", "openssl")
    pairs = []
    for name in sorted(os.listdir(inc)):
        if name.endswith(".h"):
            real = os.path.relpath(os.path.realpath(os.path.join(inc, name)), tree)
            pairs.append(("openssl/" + name, real))
    return install(tree, out, pairs)


def curl(src, sysroot, work, out):
    """curl 7.13.1: curl/*.h."""
    tag = "curl-28.0.3"
    tree = unpack(src, tag, "curl-7.13.1.tar.bz2", work)
    patch(src, tag, tree)
    names = makefile_list(tree, "include/curl/Makefile.am", "pkginclude_HEADERS")
    return install(tree, out, [("curl/" + n, "include/curl/" + n) for n in names])


def ncurses(src, sysroot, work, out):
    """ncurses 5.4 with wide characters: curses.h, term.h, form.h and the others."""
    tag = "ncurses-15"
    tree = unpack(src, tag, "ncurses-5.4.tar.gz", work)
    patch(src, tag, tree)
    configure(tree, sysroot, "--with-shared", "--without-debug", "--enable-termcap",
              "--without-cxx-binding", "--without-cxx", "--enable-widec",
              "--with-abi-version=5.4", "--without-ada", out=out)
    subprocess.run(["make", "-C", "include"], cwd=tree, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    pairs = [(n, "include/" + n) for n in
             ("curses.h", "ncurses_dll.h", "term.h", "termcap.h", "unctrl.h")]
    pairs += [("ncurses.h", "include/curses.h")]
    pairs += [("eti.h", "menu/eti.h"), ("form.h", "form/form.h"), ("menu.h", "menu/menu.h"),
              ("panel.h", "panel/panel.h")]
    n = install(tree, out, pairs)
    return n + ncurses_57(src, sysroot, work, release_out(out, "10.6"))


def ncurses_57(src, sysroot, work, out):
    """ncurses 5.7 (ncurses-27, Mac OS X 10.6 and 10.7): the same headers as ncurses 5.4.

    The function applies the patches of the Makefile (Patches), and runs
    configure with the flags of the Makefile (--disable-mixed-case and
    Configure_Flags).
    """
    tag = "ncurses-27"
    tree = unpack(src, tag, "ncurses-5.7.tar.gz", os.path.join(work, "5.7"))
    patch(src, tag, tree, ["make.diff", "hex.diff", "dynamic-no-pic.diff", "wgetbkgrnd.diff",
                           "ungetch_guard.diff", "opaque_fix.diff", "supress_usr_lib.diff"])
    configure(tree, sysroot, "--disable-dependency-tracking", "--disable-mixed-case",
              "--with-shared", "--without-normal", "--without-debug", "--enable-termcap",
              "--enable-widec", "--with-abi-version=5.4", "--without-cxx-binding",
              "--without-cxx", "--without-ada", out=out)
    subprocess.run(["make", "-C", "include"], cwd=tree, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    pairs = [(n, "include/" + n) for n in
             ("curses.h", "ncurses_dll.h", "term.h", "termcap.h", "unctrl.h")]
    pairs += [("ncurses.h", "include/curses.h")]
    pairs += [("eti.h", "menu/eti.h"), ("form.h", "form/form.h"), ("menu.h", "menu/menu.h"),
              ("panel.h", "panel/panel.h")]
    return install(tree, out, pairs)


def libedit(src, sysroot, work, out):
    """libedit 2.6.9: histedit.h and the readline/ headers."""
    tag = "libedit-5.1"
    tree = unpack(src, tag, "libedit-2.6.9.tar.gz", work)
    patch(src, tag, tree)
    return install(tree, out, [("histedit.h", "histedit.h"),
                               ("readline/readline.h", "readline/readline.h"),
                               ("readline/history.h", "readline/readline.h")]) + \
        libedit_new(src, work, out)


def libedit_new(src, work, out):
    """libedit of Mac OS X 10.6 (libedit-13) and 10.7 (libedit-28, libedit 3.0).

    The projects have the source with the patches applied. They install
    histedit.h and editline/readline.h, and make readline/readline.h and
    readline/history.h links to editline/readline.h. The SDK has copies
    in place of the links.
    """
    n = 0
    for tag, release in (("libedit-13", "10.6"), ("libedit-28", "10.7")):
        n += install(os.path.join(src, tag, "src"), release_out(out, release),
                     [("histedit.h", "histedit.h"), ("editline/readline.h", "editline/readline.h"),
                      ("readline/readline.h", "editline/readline.h"),
                      ("readline/history.h", "editline/readline.h")])
    return n


def libpcap(src, sysroot, work, out):
    """libpcap 0.9.4: pcap.h, pcap-bpf.h and pcap-namedb.h."""
    tag = "libpcap-16"
    tree = unpack(src, tag, "libpcap-0.9.4.tar.gz", work)
    return install(tree, out, [(n, n) for n in ("pcap.h", "pcap-bpf.h", "pcap-namedb.h")])


def pam(src, sysroot, work, out):
    """Linux-PAM: the pam/ headers that Apple's Makefile installs."""
    tree = os.path.join(src, "pam-14", "pam")
    names = [("_pam_aconf.h", "_pam_aconf.h"),
             ("pam_client.h", "libpamc/include/pam/pam_client.h"),
             ("pam_misc.h", "libpam_misc/include/pam/pam_misc.h")]
    names += [(n, "libpam/include/pam/" + n) for n in
              ("_pam_compat.h", "_pam_macros.h", "_pam_types.h", "pam_appl.h",
               "pam_mod_misc.h", "pam_modules.h")]
    return install(tree, out, [("pam/" + d, s) for d, s in names])


def tidy(src, sysroot, work, out):
    """HTML Tidy: tidy/*.h (HFILES of build/gmake/Makefile)."""
    tree = os.path.join(src, "tidy-14", "tidy")
    return install(tree, out, [("tidy/" + n, "include/" + n) for n in
                               ("platform.h", "tidy.h", "tidyenum.h", "buffio.h")])


def iodbc(src, sysroot, work, out):
    """iODBC: the ODBC headers (include_HEADERS of include/Makefile.am)."""
    tree = os.path.join(src, "iodbc-28", "iodbc")
    names = makefile_list(tree, "include/Makefile.am", "include_HEADERS")
    return install(tree, out, [(n, "include/" + n) for n in names])


def cups(src, sysroot, work, out):
    """CUPS 1.1, 1.4 (10.6) and 1.5 (10.7): cups/*.h (HEADERS of cups/Makefile).

    CUPS 1.1 has raster.h in filter/.

    The Makefile of filter/ also installs image.h, but that header
    includes the config.h of the build, so it is not installed here.
    """
    tree = os.path.join(src, "cups-86")
    names = makefile_list(tree, "cups/Makefile", "HEADERS")
    pairs = [("cups/" + n, "cups/" + n) for n in names]
    pairs += [("cups/raster.h", "filter/raster.h")]
    n = install(tree, out, pairs)
    # CUPS 1.4 (10.6) and 1.5 (10.7) have raster.h in cups/, and their
    # Makefiles install the HEADERS of cups/Makefile.
    for tag, release in (("cups-218.28", "10.6"), ("cups-297.11", "10.7")):
        tree = os.path.join(src, tag, "cups")
        names = makefile_list(tree, "cups/Makefile", "HEADERS")
        n += install(tree, release_out(out, release), [("cups/" + x, "cups/" + x) for x in names])
    return n


def bsm(src, sysroot, work, out):
    """BSM audit library: bsm/libbsm.h and bsm/audit_uevents.h (LIB_HDRS)."""
    tree = os.path.join(src, "bsm-2.11", "bsm", "lib")
    return install(tree, out, [("bsm/" + n, n) for n in ("libbsm.h", "audit_uevents.h")])


def release_out(out, release):
    """Return the folder for the library headers of RELEASE.

    RELEASE None is the folder OUT (include/, the headers of 10.4 and
    10.5). The headers of a library that is newer in Mac OS X 10.6 or
    10.7 go into OUT/../include-libs-10.6 or include-libs-10.7.
    build-sysroot.sh copies these folders over include/ for the sysroot
    of the release and of the later releases.
    """
    if release is None:
        return out
    return os.path.join(os.path.dirname(os.path.abspath(out)), "include-libs-" + release)


# The SQLite of each release: the tag of the sqlite.org source (in
# headers/sources) and the release (None: include/, for 10.4 and 10.5).
SQLITES = [("version-3.1.3", None), ("version-3.6.12", "10.6"), ("version-3.7.5", "10.7")]


def sqlite_header(tree):
    """Return sqlite3.h of the SQLite source TREE, made as its Makefile makes it.

    SQLite 3.6 and earlier replace --VERS-- and --VERSION-NUMBER-- in
    src/sqlite.h.in with sed. SQLite 3.7 uses tool/mksqlite3h.tcl: it
    also replaces --SOURCE-ID-- with the date and the check-in of the
    manifest, puts SQLITE_API before each declaration, and appends
    ext/rtree/sqlite3rtree.h without its include of sqlite3.h. This
    function does the same in Python.
    """
    with open(os.path.join(tree, "VERSION")) as f:
        version = f.read().strip()
    number = "%d%03d%03d" % tuple(int(x) for x in version.split(".")[:3])
    with open(os.path.join(tree, "src", "sqlite.h.in")) as f:
        text = f.read()
    if not os.path.exists(os.path.join(tree, "tool", "mksqlite3h.tcl")):
        return text.replace("--VERS--", version).replace("--VERSION-NUMBER--", number)
    with open(os.path.join(tree, "manifest.uuid")) as f:
        uuid = f.read().strip()
    with open(os.path.join(tree, "manifest")) as f:
        date = re.search(r"^D (2[-0-9T:]+)", f.read(), re.M).group(1).replace("T", " ")
    with open(os.path.join(tree, "ext", "rtree", "sqlite3rtree.h")) as f:
        text += f.read()
    varpattern = re.compile(r"^[a-zA-Z][a-zA-Z_0-9 *]+sqlite3_[_a-zA-Z0-9]+(\[|;| =)")
    declpattern = re.compile(r"^ *[a-zA-Z][a-zA-Z_0-9 ]+ \**sqlite3_[_a-zA-Z0-9]+\(")
    lines = text.split("\n")
    if lines[-1] == "":
        lines.pop()
    result = []
    i = 0
    while i < len(lines):
        line = lines[i]
        i += 1
        if re.search(r"#include.*<sqlite3\.h>", line):
            continue
        line = line.replace("--VERS--", version, 1).replace("--VERSION-NUMBER--", number, 1)
        line = line.replace("--SOURCE-ID--", "%s %s" % (date, uuid), 1)
        if "define SQLITE_EXTERN extern" in line:
            result += [line, lines[i], "", "#ifndef SQLITE_API", "# define SQLITE_API", "#endif"]
            i += 1
            line = ""
        if ((varpattern.search(line) and not re.match(r"^ *typedef", line))
                or declpattern.search(line)):
            line = "SQLITE_API " + line
        result.append(line)
    return "\n".join(result) + "\n"


def sqlite(src, sysroot, work, out):
    """SQLite 3.1.3 (10.4 and 10.5), 3.6.12 (10.6) and 3.7.5 (10.7): sqlite3.h."""
    for tag, release in SQLITES:
        dest = release_out(out, release)
        os.makedirs(dest, exist_ok=True)
        with open(os.path.join(dest, "sqlite3.h"), "w") as f:
            f.write(sqlite_header(os.path.join(src, tag)))
    return len(SQLITES)


def config_header(source, dest, values):
    """Write SOURCE to DEST with each "#undef NAME" changed as config.status does.

    A NAME in VALUES becomes "#define NAME VALUE". Another NAME becomes
    "/* #undef NAME */".
    """
    with open(source) as f:
        text = f.read()

    def one(m):
        """Return the line for the #undef line M."""
        name = m.group(2)
        if name in values:
            return "%s#define %s %s" % (m.group(1), name, values[name])
        return "%s/* #undef %s */" % (m.group(1), name)

    text = re.sub(r"^([ \t]*)#[ \t]*undef[ \t]+(\w+)[ \t]*$", one, text, flags=re.M)
    with open(dest, "w") as f:
        f.write(text)


def openldap(src, sysroot, work, out):
    """OpenLDAP 2.2.19: ldap.h, lber.h and the headers that they include.

    The config headers take the values that configure gives on Mac OS X:
    POSIX threads, no LDAPv2 referrals and no Kerberos IV bind (the
    defaults). The LDAP framework gets copies of ldap.h and lber.h, as the
    Makefile of the project does, and of ldap_schema.h and ldap_utf8.h.
    """
    tree = os.path.join(src, "OpenLDAP-69.1.2", "OpenLDAP")
    inc = os.path.join(tree, "include")
    version = {}
    with open(os.path.join(tree, "build", "version.var")) as f:
        for line in f:
            m = re.match(r"ol_(major|minor|patch|api_inc)=(\d+)", line)
            if m:
                version[m.group(1)] = m.group(2)
    config_header(os.path.join(inc, "lber_types.h.in"), os.path.join(work, "lber_types.h"),
                  {"LBER_INT_T": "int", "LBER_LEN_T": "long", "LBER_SOCKET_T": "int",
                   "LBER_TAG_T": "long"})
    config_header(os.path.join(inc, "ldap_features.h.in"), os.path.join(work, "ldap_features.h"),
                  {"LDAP_VENDOR_VERSION": version["api_inc"],
                   "LDAP_VENDOR_VERSION_MAJOR": version["major"],
                   "LDAP_VENDOR_VERSION_MINOR": version["minor"],
                   "LDAP_VENDOR_VERSION_PATCH": version["patch"],
                   "LDAP_API_FEATURE_X_OPENLDAP_THREAD_SAFE": "1"})
    n = install(work, out, [(h, h) for h in ("lber_types.h", "ldap_features.h")])
    n += install(inc, out, [(h, h) for h in ("lber.h", "ldap.h", "ldap_cdefs.h",
                                            "ldap_schema.h", "ldap_utf8.h", "slapi-plugin.h")])
    fw = os.path.join(out, os.pardir, "frameworks", "LDAP.framework", "Headers")
    # The LDAP framework of Mac OS X 10.5 exports the schema and UTF-8
    # functions, thus the framework also gets their headers.
    return n + install(inc, fw, [(h, h) for h in ("ldap.h", "lber.h", "ldap_schema.h",
                                                  "ldap_utf8.h")])


# The character values of the error table names (com_err).
ET_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"


def signed32(n):
    """Return N as a signed 32-bit number, as "use integer" of a 32-bit perl gives."""
    n &= 0xFFFFFFFF
    return n - 0x100000000 if n & 0x80000000 else n


def compile_et(path):
    """Return the header that the compile_et of KerberosErrors makes from the table PATH."""
    with open(path) as f:
        text = " " + f.read() + " "
    text = "\n" + re.sub(r"#.*?\n", "\n", text) + "\n"
    name = re.search(r"\n\s*(error_table|et)\s+(\w+)\s*\n", text).group(2)[:4]
    m = re.search(r"\n\s*(error_table_base|et_base)\s+(-?[0-9]+)\s*\n", text)
    if m:
        base = int(m.group(2))
    else:
        base = 0
        for c in name:
            base = signed32((base << 6) + ET_CHARS.index(c) + 1)
        base = signed32(base << 8)
    body = re.split(r"\n\s*(error_table|et\s+\w+)\s*\n", text)[-1]
    body = "\n" + re.split(r"\s*(end)\s*\n", body)[0] + " "
    parts = re.split(r"\n\s*(error_code|ec|index)\s+", body)
    prefix = os.path.basename(path)[:-3]
    out = ["/*\n * %s.h:\n * This file is automatically generated; please do not edit it.\n */\n\n"
           % prefix,
           "#ifndef __ERROR_TABLE_%s_H__\n#define __ERROR_TABLE_%s_H__\n\n" % (name, name),
           "#include <com_err.h>\n\n#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n",
           "extern const struct error_table et_%s_error_table;\n\n" % name,
           "#define initialize_%s_error_table()\n\n" % name]
    count = 0
    for i, word in enumerate(parts):
        args = parts[i + 1] if i + 1 < len(parts) else ""
        args = re.sub(r"\s*\n\s*", " ", args)
        if word in ("error_code", "ec"):
            m = re.match(r'^\s*(\w+)\s*,\s*"([^"]*)"\s*$', args)
            if m:
                out.append("#define %-40s (%dL)\n" % (m.group(1), base + count))
                count += 1
        elif word == "index":
            count = max(count, int(args))
    out.append("#define ERROR_TABLE_BASE_%-23s (%dL)\n\n" % (name, base))
    out.append("#ifdef __cplusplus\n}\n#endif\n\n#endif /* __ERROR_TABLE_%s_H__ */\n" % name)
    return "".join(out)


def cat_header(source, macro, sizes, tables):
    """Return the header that CatHeader of the Kerberos5 project makes.

    SOURCE is the template, MACRO the include guard, SIZES the SIZEOF
    lines (empty for no lines) and TABLES the error table headers.
    """
    out = ["/*\n * This file is auto generated.\n * Please do not edit it.\n */\n\n",
           "#ifndef %s\n#define %s\n\n/* Environment dependent macros */\n" % (macro, macro)]
    if sizes:
        out.append(sizes + "\n")
    for name, text in tables:
        out.append("\n/* Error tables from %s */\n" % name)
        for line in text.splitlines(True):
            if re.search(r"^\s*#define\s+(\w+\s+\(-?\d+L\))|(initialize_\w+_error_table\s*\(\))\s*$", line):
                out.append(line)
    out.append("\n")
    with open(source) as f:
        out.append(f.read())
    out.append("#endif /* %s */\n" % macro)
    return "".join(out)


# The includes that MakeFrameworkHeader of the Kerberos5 project changes.
KERBEROS_FRAMEWORK_INCLUDES = [
    ("<com_err.h>", "<Kerberos/com_err.h>"), ("<kerberosIV/des.h>", "<Kerberos/des.h>"),
    ("<kerberosIV/krb.h>", "<Kerberos/krb.h>"), ("<kerberosIV/krb_err.h>", "<Kerberos/krb_err.h>"),
    ("<profile.h>", "<Kerberos/profile.h>"), ("<krb5.h>", "<Kerberos/krb5.h>"),
    ("<gssapi/gssapi.h>", "<Kerberos/gssapi.h>"), ("<gssapi/gssapi_krb5.h>", "<Kerberos/gssapi_krb5.h>"),
    ("<gssapi/gssapi_generic.h>", "<Kerberos/gssapi_generic.h>")]


def kerberos(src, sysroot, work, out):
    """Kerberos for Macintosh 5.5.3: the Kerberos framework and its usr/include headers.

    The recipe does what the build phases of the KerberosFramework and
    Kerberos5 Xcode projects do. compile_et makes the error table
    headers; CatHeader puts their codes before krb5.hin, profile.hin and
    gssapi.hin; MakeFrameworkHeader changes the includes for the
    framework. gssapi.h takes the SIZEOF values of configure on Mac OS X
    (the same for ppc and i386), and gssapi_krb5.h the prologue of its
    Makefile with <stdint.h>.
    """
    fwk = os.path.join(src, "Kerberos-65.18", "KerberosFramework")
    k5 = os.path.join(fwk, "Kerberos5", "Sources")
    tables = {}
    for et in ("util/profile/prof_err.et", "lib/krb4/krb_err.et",
               "lib/krb5/error_tables/asn1_err.et", "lib/krb5/error_tables/kdb5_err.et",
               "lib/krb5/error_tables/krb5_err.et", "lib/krb5/error_tables/krb524_err.et",
               "lib/krb5/error_tables/kv5m_err.et", "lib/gssapi/generic/gssapi_err_generic.et",
               "lib/gssapi/krb5/gssapi_err_krb5.et"):
        tables[os.path.basename(et)[:-3] + ".h"] = compile_et(os.path.join(k5, et))

    def pick(*names):
        """Return the (name, text) pairs of the error table headers NAMES."""
        return [(n, tables[n]) for n in names]

    with open(os.path.join(fwk, "KerberosErrors", "Headers", "Kerberos", "com_err.h")) as f:
        com_err = f.read()
    with open(os.path.join(k5, "include", "kerberosIV", "des.h")) as f:
        des = f.read()
    with open(os.path.join(k5, "include", "kerberosIV", "krb.h")) as f:
        krb = f.read()
    with open(os.path.join(k5, "lib", "gssapi", "generic", "gssapi_generic.h")) as f:
        gss_generic = f.read()
    with open(os.path.join(k5, "lib", "gssapi", "krb5", "gssapi_krb5.hin")) as f:
        gss_krb5 = ("/* This is the gssapi_krb5.h prologue. */\n#include <stdint.h>\n"
                    "/* End of gssapi_krb5.h prologue. */\n" + f.read())
    profile = cat_header(os.path.join(k5, "util", "profile", "profile.hin"),
                         "__KERBEROSPROFILE__", "", pick("prof_err.h"))
    krb5 = cat_header(os.path.join(k5, "include", "krb5.hin"), "__KERBEROS5__", "",
                      pick("asn1_err.h", "kdb5_err.h", "krb5_err.h", "krb524_err.h", "kv5m_err.h"))
    gssapi = cat_header(os.path.join(k5, "lib", "gssapi", "generic", "gssapi.hin"), "__GSSAPI__",
                        "#define GSS_SIZEOF_INT 4\n#define GSS_SIZEOF_LONG 4\n#define GSS_SIZEOF_SHORT 2\n",
                        pick("gssapi_err_generic.h", "gssapi_err_krb5.h"))
    include = {"com_err.h": com_err, "des.h": des, "krb.h": krb, "krb5.h": krb5,
               "profile.h": profile, "kerberosIV/des.h": des, "kerberosIV/krb.h": krb,
               "kerberosIV/krb_err.h": tables["krb_err.h"], "gssapi/gssapi.h": gssapi,
               "gssapi/gssapi_generic.h": gss_generic, "gssapi/gssapi_krb5.h": gss_krb5}
    framework = {}
    for name, text in (("com_err.h", com_err), ("des.h", des), ("krb.h", krb),
                       ("krb_err.h", tables["krb_err.h"]), ("profile.h", profile),
                       ("krb5.h", krb5), ("gssapi.h", gssapi), ("gssapi_generic.h", gss_generic),
                       ("gssapi_krb5.h", gss_krb5)):
        for old, new in KERBEROS_FRAMEWORK_INCLUDES:
            text = text.replace(old, new)
        framework[name] = text
    for folder, names in (("CredentialsCache/Headers/Kerberos", ("CredentialsCache.h", "CredentialsCache2.h")),
                          ("KClient/Headers/Kerberos", ("KClient.h", "KClientCompat.h",
                                                        "KClientDeprecated.h", "KClientTypes.h")),
                          ("KerberosLogin/Headers/Kerberos", ("KerberosLogin.h", "KLLoginLogoutNotification.h",
                                                              "KLPrincipalTranslation.h")),
                          ("Common/Headers/Kerberos", ("Kerberos.h",))):
        for name in names:
            with open(os.path.join(fwk, folder, name)) as f:
                framework[name] = f.read()
    fw = os.path.join(out, os.pardir, "frameworks", "Kerberos.framework", "Headers")
    for root, files in ((out, include), (fw, framework)):
        for name, text in files.items():
            os.makedirs(os.path.dirname(os.path.join(root, name)), exist_ok=True)
            with open(os.path.join(root, name), "w") as f:
                f.write(text)
    kerberos_patches(os.path.join(out, os.pardir, "frameworks"))
    return len(include) + len(framework)


def kerberos_patches(fwroot):
    """Apply the patches of headers/patches/kerberos to the frameworks in FWROOT.

    The patches add the names of Kerberos for Macintosh 6.0 (Mac OS X
    10.5) to the framework headers, in MAC_OS_X_VERSION_MAX_ALLOWED blocks.
    """
    pdir = os.path.join(os.path.dirname(os.path.abspath(__file__)), os.pardir,
                        "headers", "patches", "kerberos")
    for name in sorted(glob.glob(os.path.join(pdir, "*.patch"))):
        subprocess.run(["patch", "-s", "-p1", "--no-backup-if-mismatch", "-d", fwroot,
                        "-i", name], check=True)



# The Python releases of Python.framework: (Darwin project, folder of the
# project, version, tarball, Mac OS X release, Darwin version). The
# headers of each version go to Python.framework/Versions/VERSION/Headers.
PYTHONS = [
    ("python-16", "", "2.3", "Python-2.3.5.tar.bz2", "10.4", "8"),
    ("python-30", "", "2.5", "Python-2.5.1.tar.bz2", "10.5", "9"),
    ("python-44", "2.6", "2.6", "Python-2.6.1.tar.bz2", "10.6", "10"),
    ("python-57", "2.7", "2.7", "Python-2.7.1.tar.bz2", "10.7", "11"),
]


def ed(script, path):
    """Run the ed SCRIPT on the file at PATH, as the Makefiles of the python project do."""
    with open(script) as f:
        subprocess.run(["ed", "-s", path], stdin=f, check=True, stdout=subprocess.DEVNULL)


def fake_tools(work, darwin):
    """Make uname and arch programs that answer as Mac OS X (Darwin DARWIN) on Intel.

    The configure script of Python reads them to select the Mac OS X
    settings. Return the folder of the programs.
    """
    bin_dir = os.path.join(work, "fakebin")
    os.makedirs(bin_dir, exist_ok=True)
    tools = {
        "uname": "#!/bin/sh\ncase \"$1\" in\n-r) echo %s.0.0 ;;\n-m|-p) echo i386 ;;\n*) echo Darwin ;;\nesac\n"
                 % darwin,
        "arch": "#!/bin/sh\necho i386\n",
    }
    for name, text in tools.items():
        path = os.path.join(bin_dir, name)
        with open(path, "w") as f:
            f.write(text)
        os.chmod(path, 0o755)
    return bin_dir


def python_config(src, sysroot, work, release, darwin):
    """Return the values of pyconfig.h on Mac OS X RELEASE (Darwin DARWIN), as a dict.

    The script runs the configure script of Python 2.7.1 (python-57) for
    Intel Mac OS X against the sysroot of the release (SYSROOT with the
    release in its name). The configure scripts of Python 2.5 and 2.6
    cannot run tests for another system; the one of 2.7 can, and it
    tests the same names.
    """
    tree = unpack(os.path.join(src, "python-57"), "2.7", "Python-2.7.1.tar.bz2",
                  os.path.join(work, "config-" + release))
    # The script reads /usr/bin/arch; the fake arch program answers.
    with open(os.path.join(tree, "configure")) as f:
        text = f.read()
    with open(os.path.join(tree, "configure"), "w") as f:
        f.write(text.replace("`/usr/bin/arch`", "`arch`"))
    root = os.path.join(os.path.dirname(sysroot), "macosx" + release)
    arch = "i386" if release in ("10.4", "10.5") else "x86_64"
    ld = shutil.which("powerpc-apple-darwin8-ld")
    cc = "%s --target=%s-apple-macosx%s -isysroot %s -fuse-ld=%s" % (CLANG, arch, release, root, ld)
    env = dict(os.environ, CC=cc, CPP=cc + " -E", CFLAGS="-O2", LDFLAGS="",
               PATH=fake_tools(work, darwin) + os.pathsep + os.environ["PATH"])
    # The answers of the tests that configure cannot run for another
    # system, as on Mac OS X.
    cache = ["ac_cv_file__dev_ptmx=yes", "ac_cv_file__dev_ptc=no",
             "ac_cv_buggy_getaddrinfo=no", "ac_cv_have_chflags=yes",
             "ac_cv_have_lchflags=yes", "ac_cv_have_long_long_format=yes",
             "ac_cv_have_size_t_format=yes", "ac_cv_tanh_preserves_zero_sign=yes",
             "ac_cv_broken_sem_getvalue=yes", "ac_cv_wchar_t_signed=yes",
             "ac_cv_rshift_extends_sign=yes", "ac_cv_broken_nice=no",
             "ac_cv_working_tzset=yes", "ac_cv_x87_double_rounding=no"]
    p = subprocess.run(["./configure", "--host=%s-apple-darwin%s" % (arch, darwin),
                        "--build=x86_64-pc-linux-gnu", "--enable-ipv6", "--with-threads",
                        "--enable-framework=/System/Library/Frameworks", "--enable-toolbox-glue",
                        "--with-system-ffi"] + cache,
                       cwd=tree, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if p.returncode:
        sys.exit("configure of Python for %s failed:\n%s" % (release, p.stdout[-2000:]))
    values = {}
    with open(os.path.join(tree, "pyconfig.h")) as f:
        for line in f:
            m = re.match(r"#define (\w+) ?(.*)$", line.rstrip("\n"))
            if m:
                values[m.group(1)] = m.group(2)
    # Names of the 2.5 and 2.6 templates that 2.7 does not test. Mac OS
    # X has strerror, isinf and isnan.
    values.update(HAVE_STRERROR="1", HAVE_ISINF="1", HAVE_ISNAN="1")
    return values


def python(src, sysroot, work, out):
    """Python 2.3, 2.5, 2.6 and 2.7: the headers of Python.framework (pyconfig.h from configure).

    For each release, the script applies the ed scripts of its python
    project to the headers and to pyconfig.h.in, writes pyconfig.h with
    the values of python_config, and applies pyconfig.ed of the project.
    pyconfig.ed makes the sizes of pyconfig.h depend on __LP64__, thus
    one pyconfig.h is good for all processors. Python 2.3 (python-16 of
    10.4) has only 32-bit processors; its pyconfig.ed selects the byte
    order with __BIG_ENDIAN__.
    """
    fwroot = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks", "Python.framework")
    n = 0
    for tag, sub, vers, tarball, release, darwin in PYTHONS:
        fix = os.path.join(src, tag, sub, "fix")
        tree = unpack(os.path.join(src, tag), sub or ".", tarball, os.path.join(work, vers))
        for script, target in (("pymactoolbox.h.ed", "Include/pymactoolbox.h"),
                               ("py_curses.h.ed", "Include/py_curses.h"),
                               ("pyconfig.h.in.ed", "pyconfig.h.in")):
            if os.path.exists(os.path.join(fix, script)):
                ed(os.path.join(fix, script), os.path.join(tree, target))
        values = python_config(src, sysroot, work, release, darwin)
        # configure.in.ed of the python project of 10.5 and 10.6 adds
        # _DARWIN_C_SOURCE; Python 2.7 has it.
        values["_DARWIN_C_SOURCE"] = "1"
        if vers == "2.3":
            # Names of the 2.3 template that 2.7 does not test. Mac OS X
            # has these headers and strptime, and 2.3 has universal
            # newlines by default.
            values.update(HAVE_LIMITS_H="1", HAVE_LOCALE_H="1", HAVE_STDARG_H="1",
                          HAVE_STDDEF_H="1", HAVE_STRPTIME="1", WITH_UNIVERSAL_NEWLINES="1")
        config = os.path.join(tree, "pyconfig.h")
        config_header(os.path.join(tree, "pyconfig.h.in"), config, values)
        ed(os.path.join(fix, "pyconfig.ed"), config)
        dest = os.path.join(fwroot, "Versions", vers, "Headers")
        if os.path.isdir(dest):
            shutil.rmtree(dest)
        os.makedirs(dest)
        n += install(tree, dest, [("pyconfig.h", "pyconfig.h")] +
                     [(name, os.path.join("Include", name))
                      for name in sorted(os.listdir(os.path.join(tree, "Include")))
                      if name.endswith(".h")])
    return n


def tcl84(src, sysroot, work, out):
    """Tcl and Tk 8.4.7 (tcl-64): the headers of Versions/8.4 of Tcl.framework and Tk.framework.

    The script applies tcl.diff and tk.diff of the project, as its
    Makefiles do, and installs the headers that they install: the public
    headers in Headers (with tclArch.h of tcl.diff), and the private
    headers in Headers/tcl-private and Headers/tk-private. tclPort.h gets
    the include path change of the Makefile. tkMacOSX.h stays our own
    file (docs/headers.md tells why); the script does not replace it.
    """
    fwroot = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks")
    proj = os.path.join(src, "tcl-64")
    trees = {}
    for name in ("tcl", "tk"):
        tree = unpack(proj, name, name + ".tar.gz", os.path.join(work, name))
        with open(os.path.join(proj, name, name + ".diff")) as f:
            subprocess.run(["patch", "-s", "-f", "-p0", "--no-backup-if-mismatch", "-d", tree],
                           stdin=f, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        trees[name] = tree
    port = os.path.join(trees["tcl"], "generic", "tclPort.h")
    with open(port) as f:
        text = f.read()
    with open(port, "w") as f:
        f.write(re.sub(r"\.\./unix/(tclUnixPort\.h)", r"\1", text))
    layout = {
        "Tcl": (trees["tcl"], [(h, "generic/" + h) for h in (
            "tcl.h", "tclDecls.h", "tclPlatDecls.h", "tclArch.h")] +
            [("tcl-private/" + h, "generic/" + h) for h in (
                "tclInt.h", "tclIntDecls.h", "tclIntPlatDecls.h", "tclMath.h", "tclPort.h",
                "tclCompile.h")] +
            [("tcl-private/tclUnixPort.h", "unix/tclUnixPort.h")]),
        "Tk": (trees["tk"], [(h, "generic/" + h) for h in (
            "tk.h", "tkDecls.h", "tkPlatDecls.h", "tkIntXlibDecls.h")] +
            [("tk-private/" + h, "generic/" + h) for h in (
                "tkInt.h", "tkIntDecls.h", "tkIntPlatDecls.h", "tkPort.h", "default.h", "tkFont.h")] +
            [("tk-private/" + h, "macosx/" + h) for h in (
                "tkMacOSXInt.h", "tkMacOSXPort.h", "tkMacOSXDefault.h")] +
            [("X11/" + os.path.basename(h), "xlib/X11/" + os.path.basename(h))
             for h in sorted(glob.glob(os.path.join(trees["tk"], "xlib", "X11", "*.h")))]),
    }
    n = 0
    for name, (tree, pairs) in layout.items():
        dest = os.path.join(fwroot, name + ".framework", "Versions", "8.4", "Headers")
        n += install(tree, dest, pairs)
    return n


def tcl(src, sysroot, work, out):
    """Tcl and Tk 8.5.9 (tcl-95): the headers of Versions/8.5 of Tcl.framework and Tk.framework.

    The headers are those that the Makefiles of the tcl project install:
    the public headers in Headers, and the private headers in
    Headers/tcl-private and Headers/tk-private. Tk also has the Xlib
    headers of xlib/X11 in Headers/X11. No header is changed.
    """
    fwroot = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks")
    tcl_src = os.path.join(src, "tcl-95", "tcl", "tcl")
    tk_src = os.path.join(src, "tcl-95", "tk", "tk")
    layout = {
        "Tcl": (tcl_src, [(h, "generic/" + h) for h in (
            "tcl.h", "tclDecls.h", "tclPlatDecls.h", "tclTomMath.h", "tclTomMathDecls.h")] +
            [("tcl-private/" + h, "generic/" + h) for h in (
                "tclInt.h", "tclIntDecls.h", "tclIntPlatDecls.h", "tclPort.h", "tclCompile.h")] +
            [("tcl-private/tclUnixPort.h", "unix/tclUnixPort.h")]),
        "Tk": (tk_src, [(h, "generic/" + h) for h in (
            "tk.h", "tkDecls.h", "tkPlatDecls.h", "tkIntXlibDecls.h")] +
            [("tkMacOSX.h", "macosx/tkMacOSX.h")] +
            [("tk-private/" + h, "generic/" + h) for h in (
                "tkInt.h", "tkIntDecls.h", "tkIntPlatDecls.h", "tkPort.h", "default.h", "tkFont.h")] +
            [("tk-private/" + h, "generic/ttk/" + h) for h in ("ttkDecls.h", "ttkTheme.h")] +
            [("tk-private/" + h, "macosx/" + h) for h in (
                "tkMacOSXInt.h", "tkMacOSXPort.h", "tkMacOSXDefault.h")] +
            [("X11/" + os.path.basename(h), "xlib/X11/" + os.path.basename(h))
             for h in sorted(glob.glob(os.path.join(tk_src, "xlib", "X11", "*.h")))]),
    }
    n = 0
    for name, (tree, pairs) in layout.items():
        dest = os.path.join(fwroot, name + ".framework", "Versions", "8.5", "Headers")
        if os.path.isdir(dest):
            shutil.rmtree(dest)
        n += install(tree, dest, pairs)
    return n

# The Ruby releases of Ruby.framework: (Darwin project, Mac OS X release,
# Darwin version). All are Ruby 1.8 (1.8.6 in 10.5, 1.8.7 in 10.6 and
# 10.7). The headers of the latest release go to
# Ruby.framework/Versions/1.8/Headers, those of an older release R to
# Versions/1.8/Headers.R (build-sysroot.sh selects them).
RUBIES = [
    ("ruby-67.6", "10.5", "9"),
    ("ruby-75.3", "10.6", "10"),
    ("ruby-79", "10.7", "11"),
]

# The answers of the configure tests of Ruby that cannot run for another
# system, as on Mac OS X (Intel and PowerPC): the stack grows down and
# the binaries are Mach-O, not ELF. The other cache values are those of
# the Makefile of the ruby project.
RUBY_CACHE = ["ac_cv_func_getcontext=no", "ac_cv_func_setcontext=no",
              "ac_cv_func_setpgrp_void=yes", "rb_cv_stack_grow_dir=-1",
              "rb_cv_binary_elf=no"]


def ruby_dlconfig():
    """Return the text of dlconfig.h that ext/dl/extconf.rb of Ruby 1.8 writes on Mac OS X.

    extconf.rb selects the stack emulation (USE_DLSTACK) and its types
    (char, short, long, double and float). It adds int and void * only
    when its preprocessor tests pass. The ruby project builds for
    several processors (several -arch options), and the preprocessor
    cannot run with several -arch options, thus the tests fail.
    """
    lines = ["#define MAX_ARG           0", "#define MAX_CALLBACK 10", "#define CALLBACK_TYPES 8",
             "#define USE_DLSTACK"]
    lines += ["#define WITH_TYPE_%s" % t for t in ("CHAR", "SHORT", "LONG", "DOUBLE", "FLOAT")]
    for name in ("HAVE_DLFCN_H", "HAVE_DLERROR"):
        lines += ["#if !defined(%s)" % name, "# define %s" % name, "#endif"]
    return "#ifndef DLCONFIG_H\n#define DLCONFIG_H\n%s\n\n#endif /* DLCONFIG_H */\n" % "\n".join(lines)


def ruby_patches(tree):
    """Apply the patches of headers/patches/ruby to the Ruby source TREE.

    These patches of this project add the names that the Ruby framework
    of Mac OS X 10.6 and 10.7 exports and declares, but that the source
    of the ruby project does not declare (the thread switch hooks of
    Ruby 1.8.6). Each patch adds a notice that tells the change and its
    date.
    """
    pdir = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                        "headers", "patches", "ruby")
    for path in sorted(glob.glob(os.path.join(pdir, "*.patch"))):
        subprocess.run(["patch", "-s", "-p1", "--no-backup-if-mismatch", "-d", tree,
                        "-i", path], check=True)


def ruby(src, sysroot, work, out):
    """Ruby 1.8.6 and 1.8.7: the headers of Ruby.framework/Versions/1.8 (config.h from configure).

    The source of each ruby project (its ruby folder) has the patches of
    the project. The patches of headers/patches/ruby add the thread
    switch hooks to the headers of 10.6 and 10.7. The headers are those that the project installs: the
    headers of the top folder, config.h, and digest.h, dl.h and
    dlconfig.h of the extensions. config.h comes from the configure
    script of the project, run against the sysroot of the release, and
    then from fix_config.ed of the project (the sizes depend on __LP64__).
    """
    fwroot = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks", "Ruby.framework")
    ld = shutil.which("powerpc-apple-darwin8-ld")
    n = 0
    for tag, release, darwin in RUBIES:
        tree = os.path.join(work, tag)
        shutil.copytree(os.path.join(src, tag, "ruby"), tree, symlinks=True)
        if release != "10.5":
            ruby_patches(tree)
        root = os.path.join(os.path.dirname(sysroot), "macosx" + release)
        arch = "i386" if release in ("10.4", "10.5") else "x86_64"
        cc = "%s --target=%s-apple-macosx%s -isysroot %s -fuse-ld=%s" % (CLANG, arch, release, root, ld)
        env = dict(os.environ, CC=cc, CPP=cc + " -E", CFLAGS="-O2", LDFLAGS="")
        host = "%s-apple-darwin%s" % (arch, darwin)
        p = subprocess.run(["./configure", "--host=" + host, "--target=%s.0" % host,
                            "--build=x86_64-pc-linux-gnu", "--enable-pthread", "--enable-shared",
                            "--prefix=/System/Library/Frameworks/Ruby.framework/Versions/1.8/usr",
                            "--with-sitedir=/Library/Ruby/Site"] + RUBY_CACHE,
                           cwd=tree, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        if p.returncode:
            sys.exit("configure of Ruby for %s failed:\n%s" % (release, p.stdout[-2000:]))
        config = os.path.join(tree, "config.h")
        ed(os.path.join(src, tag, "patches", "fix_config.ed"), config)
        with open(config) as f:
            text = f.read()
        with open(config, "w") as f:
            f.write(re.sub(r"#define alloca alloca", "", text))
        with open(os.path.join(tree, "dlconfig.h"), "w") as f:
            f.write(ruby_dlconfig())
        name = "Headers" if release == RUBIES[-1][1] else "Headers." + release
        dest = os.path.join(fwroot, "Versions", "1.8", name)
        if os.path.isdir(dest):
            shutil.rmtree(dest)
        n += install(tree, dest, [(h, h) for h in sorted(os.listdir(tree)) if h.endswith(".h")] +
                     [("digest.h", "ext/digest/digest.h"), ("dl.h", "ext/dl/dl.h")])
    return n

# The Khronos OpenCL headers: (Mac OS X release, commit of
# https://github.com/KhronosGroup/OpenCL-Headers). The commits are the
# snapshots of the OpenCL 1.0 headers (10.6) and 1.1 headers (10.7).
KHRONOS_OPENCL = "https://github.com/KhronosGroup/OpenCL-Headers"
OPENCLS = [
    ("10.6", "2694e17bbe506ad7c6d28300b9a0b033e956a85a"),
    ("10.7", "ee68f1652c096d21fdaf99e0a0b7291fedd1bf25"),
    ("10.8", "88e673412c0daf4329a4cb29a0f5f2f753a18460"),
]


def khronos_file(src, commit, name):
    """Return the text of the file NAME of the Khronos OpenCL-Headers COMMIT.

    The commit is fetched into SRC/OpenCL-Headers-COMMIT when it is not
    there.
    """
    repo = os.path.join(src, "OpenCL-Headers-" + commit[:12])
    if not os.path.isdir(repo):
        subprocess.run(["git", "init", "-q", repo], check=True)
        subprocess.run(["git", "-C", repo, "fetch", "-q", "--depth", "1", KHRONOS_OPENCL, commit],
                       check=True)
    return subprocess.run(["git", "-C", repo, "show", "%s:%s" % (commit, name)], check=True,
                          stdout=subprocess.PIPE, text=True).stdout


def opencl(src, sysroot, work, out):
    """OpenCL 1.0, 1.1 and 1.2: the Khronos headers of OpenCL.framework/Versions/A.

    The headers of 10.8 (OpenCL 1.2) go to Versions/A/Headers, those of
    10.6 (OpenCL 1.0) and 10.7 (OpenCL 1.1) to Versions/A/Headers.10.6
    and Versions/A/Headers.10.7. They are cl.h, cl_gl.h and opencl.h of
    the Khronos snapshot of the version, without change. cl_ext.h and
    cl_platform.h of 10.6 are the files of OpenCL 1.1: cl_ext.h has the
    Mac OS X extensions (cl_APPLE_SetMemObjectDestructor and
    cl_APPLE_ContextLoggingFunctions) of 10.6, and the 1.0 file does
    not. It needs the extension macros of the 1.1 cl_platform.h.
    cl_gl_ext.h (the Mac OS X extensions with OpenGL), gcl.h and
    gcl_priv.h are our own files in the same folders; the recipe does not
    change them.
    """
    vdir = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks", "OpenCL.framework",
                        "Versions", "A")
    n = 0
    for release, commit in OPENCLS:
        dest = os.path.join(vdir, "Headers" if release == OPENCLS[-1][0] else "Headers." + release)
        os.makedirs(dest, exist_ok=True)
        for name in ("cl.h", "cl_platform.h", "cl_gl.h", "opencl.h", "cl_ext.h"):
            if name in ("cl_ext.h", "cl_platform.h") and release == OPENCLS[0][0]:
                text = khronos_file(src, OPENCLS[1][1], name)
            else:
                text = khronos_file(src, commit, name)
            with open(os.path.join(dest, name), "w") as f:
                f.write(text)
            n += 1
    return n

# The OpenDirectory projects: (Mac OS X release, Darwin project).
OPENDIRECTORIES = [("10.6", "OpenDirectory-57.1"), ("10.7", "OpenDirectory-144")]

# The public headers of the projects (the Public headers of the targets
# of OpenDirectory.xcodeproj): (framework, folder of the project, names).
OPENDIRECTORY_HEADERS = {
    "10.6": [("OpenDirectory", "", ["OpenDirectory.h", "NSOpenDirectory.h"]),
             ("CFOpenDirectory", "", ["CFOpenDirectory.h", "CFOpenDirectoryConstants.h",
                                      "CFOpenDirectoryErrors.h", "CFOpenDirectoryTypes.h"])],
    "10.7": [("OpenDirectory", "Framework", ["OpenDirectory.h", "NSOpenDirectory.h", "ODSession.h",
                                             "ODNode.h", "ODRecord.h", "ODQuery.h"]),
             ("CFOpenDirectory", "Core", ["CFOpenDirectory.h", "CFODContext.h", "CFODNode.h",
                                          "CFODQuery.h", "CFODRecord.h", "CFODSession.h"])],
}

# The headers of OpenDirectory-57.1 that make CFOpenDirectoryConstants.h of 10.7.
OPENDIRECTORY_CONCAT = ["CFOpenDirectoryTypes.h", "CFOpenDirectoryErrors.h", "CFOpenDirectoryConstants.h"]

OPENDIRECTORY_NOTICE = """/*
 * clang-retro macosx-sdk made this file on 2026-12-02 from
 * CFOpenDirectoryTypes.h, CFOpenDirectoryErrors.h and
 * CFOpenDirectoryConstants.h of OpenDirectory-57.1 of the Darwin sources,
 * without change. It added the includes of <dispatch/dispatch.h> and
 * <CoreFoundation/CoreFoundation.h> (CFOpenDirectory.h of 10.6 has
 * them), and the declarations of the constants that Mac OS X 10.7 adds
 * (the names come from the exports of 10.7). The
 * OpenDirectory-144 build copies this file from another project, which
 * is not in the Darwin sources.
 */
"""


def opendirectory_107_names(src, here):
    """Return the constants of CFOpenDirectory 10.7 that the 10.6 headers do not declare.

    They are the exported kODAttributeType, kODRecordType and
    kODAuthenticationType names of 10.7 that Apple's SDK declares
    (exports/10.7/declared) and that the 10.7 headers do not declare:
    the public headers of OpenDirectory-144 and the headers of
    OPENDIRECTORY_CONCAT (the names in their comments do not count).
    """
    exported = set()
    lib = None
    with open(os.path.join(here, "exports", "10.7", "x86_64.exports")) as f:
        for line in f:
            if line.startswith("library "):
                lib = line.split()[1]
            elif lib and lib.endswith("/CFOpenDirectory") and re.match(r"[A-Z] _kOD", line):
                exported.add(line.split()[1][1:])
    with open(os.path.join(here, "exports", "10.7", "declared")) as f:
        apple = {line.strip() for line in f}
    paths = [os.path.join(src, "OpenDirectory-144", folder, h)
             for _, folder, headers in OPENDIRECTORY_HEADERS["10.7"] for h in headers]
    paths += [os.path.join(src, "OpenDirectory-57.1", h) for h in OPENDIRECTORY_CONCAT]
    known = set()
    for path in paths:
        with open(path, encoding="latin-1") as f:
            code = re.sub(r"/\*.*?\*/|//[^\n]*", "", f.read(), flags=re.S)
        known |= set(re.findall(r"\bkOD\w+", code))
    return sorted(n for n in exported & apple - known
                  if re.match(r"kOD(AttributeType|RecordType|AuthenticationType|SessionProxy)", n))


def opendirectory(src, sysroot, work, out):
    """OpenDirectory and CFOpenDirectory of 10.6 and 10.7: the public headers of the OpenDirectory projects.

    10.6 gets the headers of OpenDirectory-57.1 (Versions/A/Headers.10.6),
    10.7 those of OpenDirectory-144 (Versions/A/Headers), without change.
    The 10.7 build copies CFOpenDirectoryConstants.h from another
    project. The recipe makes it from the types, errors and constants
    headers of OpenDirectory-57.1, and adds the constants that 10.7 adds.
    """
    here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    fw = os.path.join(here, "frameworks", "OpenDirectory.framework", "Versions", "A")
    dirs = {"OpenDirectory": fw,
            "CFOpenDirectory": os.path.join(fw, "Frameworks", "CFOpenDirectory.framework", "Versions", "A")}
    n = 0
    for release, tag in OPENDIRECTORIES:
        name = "Headers" if release == OPENDIRECTORIES[-1][0] else "Headers." + release
        for framework, folder, headers in OPENDIRECTORY_HEADERS[release]:
            dest = os.path.join(dirs[framework], name)
            if os.path.isdir(dest):
                shutil.rmtree(dest)
            n += install(os.path.join(src, tag, folder), dest, [(h, h) for h in headers])
    old = os.path.join(src, "OpenDirectory-57.1")
    text = OPENDIRECTORY_NOTICE + "#include <dispatch/dispatch.h>\n#include <CoreFoundation/CoreFoundation.h>\n\n"
    for h in OPENDIRECTORY_CONCAT:
        with open(os.path.join(old, h), encoding="latin-1") as f:
            text += f.read() + "\n"
    text += "#ifndef __CFOPENDIRECTORYCONSTANTS_107_H\n#define __CFOPENDIRECTORYCONSTANTS_107_H\n\n"
    text += "/* The constants that Mac OS X 10.7 adds. */\n"
    for c in opendirectory_107_names(src, here):
        kind = re.match(r"kOD(AttributeType|RecordType|AuthenticationType|SessionProxy)", c).group(1)
        ctype = "CFStringRef" if kind == "SessionProxy" else "OD" + kind
        text += "CF_EXPORT\nconst %s %s __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);\n" % (ctype, c)
    text += "\n#endif\n"
    with open(os.path.join(dirs["CFOpenDirectory"], "Headers", "CFOpenDirectoryConstants.h"), "w") as f:
        f.write(text)
    return n + 1

# The Security.framework headers of 10.6 and 10.7: (release, Security
# project whose Security.xcodeproj names the public headers, projects
# to search for each header in order). The 10.7 transform headers come
# from libsecurity_transform of Security-55179.1 (10.8): the Darwin
# sources have no libsecurity_transform project of 10.7.
SECURITIES = [
    ("10.6", "Security-36910", [
        "libsecurity_keychain-36940", "libsecurity_codesigning-36924", "libsecurity_cssm-36064",
        "libsecurity_asn1-36064", "libsecurity_ssl-36800", "libsecurity_authorization-36329",
        "libsecurity_cms-36064", "libsecurity_smime-36873", "libsecurity_mds-36495",
        "libsecurity_utilities-36984", "libsecurity_cdsa_utilities-36658",
        "libsecurity_checkpw-36064", "libsecurity_manifest-36064", "libsecurity_sd_cspdl-35752"]),
    ("10.7", "Security-55010", [
        "libsecurity_keychain-55050.9", "libsecurity_codesigning-55037.15",
        "libsecurity_cssm-55005.5", "libsecurity_asn1-55000.2", "libsecurity_ssl-55003",
        "libsecurity_authorization-55000", "libsecurity_cms-55002.2", "libsecurity_smime-55004.3",
        "libsecurity_mds-55000", "libsecurity_utilities-55030.3", "libsecurity_cdsa_utilities-55006",
        "libsecurity_checkpw-55000", "libsecurity_manifest-55000", "libsecurity_sd_cspdl-55003",
        "Security-55179.1/libsecurity_transform"]),
    ("10.8", "Security-55179.13", ["Security-55179.13/" + p for p in (
        "libsecurity_keychain", "libsecurity_codesigning", "libsecurity_cssm", "libsecurity_asn1",
        "libsecurity_ssl", "libsecurity_authorization", "libsecurity_cms", "libsecurity_smime",
        "libsecurity_mds", "libsecurity_utilities", "libsecurity_cdsa_utilities",
        "libsecurity_checkpw", "libsecurity_manifest", "libsecurity_sd_cspdl",
        "libsecurity_transform")]),
]

# The change to the 10.8 transform headers: the deprecation of 10.8 is
# not in 10.7.
SECURITY_108_NOTICE = """/*
 * clang-retro macosx-sdk changed this file on 2026-12-02: the
 * deprecations of Mac OS X 10.8 were removed (10.7 does not have them).
 * The original file is %s of the Darwin sources.
 */
"""


# The public declarations of 10.6 that the open source headers leave out:
# (release, header, line after which they go, our declarations, what they are).
SECURITY_PATCHES = [
    ("10.6", "SecItem.h", "\textern const CFTypeRef kSecClassInternetPassword;\n",
     "\t/* The other item classes: generic passwords, certificates, keys and identities. */\n"
     "\textern const CFTypeRef kSecClassGenericPassword;\n"
     "\textern const CFTypeRef kSecClassCertificate;\n"
     "\textern const CFTypeRef kSecClassKey;\n"
     "\textern const CFTypeRef kSecClassIdentity;\n",
     "kSecClassGenericPassword, kSecClassCertificate, kSecClassKey and kSecClassIdentity"),
    ("10.6", "SecCode.h", "extern const CFStringRef kSecGuestAttributePid;\n",
     "/* The guest attribute that has the hash of the code directory of a guest. */\n"
     "extern const CFStringRef kSecGuestAttributeHash;\n",
     "kSecGuestAttributeHash"),
    ("10.6", "SecCode.h", "extern const CFStringRef kSecCodeInfoStatus;\t\t/* Dynamic */\n",
     "/* The signing information keys of the source, the unique hash and the signer flags. */\n"
     "extern const CFStringRef kSecCodeInfoSource;\n"
     "extern const CFStringRef kSecCodeInfoUnique;\n"
     "extern const CFStringRef kSecCodeSignerFlags;\n",
     "kSecCodeInfoSource, kSecCodeInfoUnique and kSecCodeSignerFlags"),
]

# The changes of 10.6 that replace text: (release, header, old text, new
# text, what changed). SecCodeHost.h of 10.6 includes a private header of
# the System framework, but uses no name of it.
SECURITY_REPLACES = [
    ("10.6", "SecCodeHost.h", "#include <System/sys/codesign.h>\n", "",
     "the include of the private header System/sys/codesign.h was removed"),
]

# The notice of a header that SECURITY_PATCHES changes.
SECURITY_PATCH_NOTICE = """/*
 * clang-retro macosx-sdk changed this file on 2026-12-02: the public
 * declarations that the open source header leaves out (%s) were added.
 * The original file is %s of the Darwin sources.
 */
"""


# The notice of a header that SECURITY_REPLACES changes.
SECURITY_REPLACE_NOTICE = """/*
 * clang-retro macosx-sdk changed this file on 2026-12-02: %s.
 * The original file is %s of the Darwin sources.
 */
"""


def security_public(src, tag):
    """Return the public headers of Security.framework that Security.xcodeproj of TAG names."""
    with open(os.path.join(src, tag, "Security.xcodeproj", "project.pbxproj")) as f:
        text = f.read()
    return sorted(set(re.findall(
        r"/\* (\w+\.h) in Headers \*/ = \{isa = PBXBuildFile; fileRef = \w+ /\* [^*]* \*/; "
        r"settings = \{ATTRIBUTES = \(Public", text)))


def security(src, sysroot, work, out):
    """Security.framework of 10.6 to 10.8: the public headers of the libsecurity projects.

    The headers of 10.8 go to Security.framework/Versions/A/Headers, those
    of 10.6 and 10.7 to Versions/A/Headers.10.6 and Headers.10.7. Versions/A/Headers.10.5 is a link
    to the Headers folder of the framework (the headers of 10.0 to 10.5).
    Each header comes from lib/ (or Security/) of the first project of
    SECURITIES that has it, without change, except the 10.8 deprecations of the transform
    headers of 10.7 (10.8 keeps them) and the changes of SECURITY_PATCHES and SECURITY_REPLACES.
    """
    vdir = os.path.join(os.path.dirname(os.path.abspath(out)), "frameworks", "Security.framework",
                        "Versions", "A")
    n = 0
    for release, tag, projects in SECURITIES:
        dest = os.path.join(vdir, "Headers" if release == SECURITIES[-1][0] else "Headers." + release)
        if os.path.isdir(dest):
            shutil.rmtree(dest)
        os.makedirs(dest)
        for h in security_public(src, tag):
            # The headers are in lib/ (libsecurity_ssl of 10.8: Security/).
            source = next((os.path.join(p, d, h) for p in projects for d in ("lib", "Security")
                           if os.path.exists(os.path.join(src, p, d, h))), None)
            if source is None:
                sys.exit("Security %s: no project has %s" % (release, h))
            with open(os.path.join(src, source), encoding="latin-1") as f:
                text = f.read()
            if release < "10.8" and "BUT_DEPRECATED_IN_MAC_OS_X_VERSION_10_8" in text:
                text = SECURITY_108_NOTICE % source + text.replace(
                    "_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_10_8", "")
            whats = []
            for r, name, anchor, decls, what in SECURITY_PATCHES:
                if (r, name) == (release, h):
                    assert anchor in text, (h, anchor)
                    text = text.replace(anchor, anchor + decls)
                    whats.append(what)
            if whats:
                text = SECURITY_PATCH_NOTICE % ("; ".join(whats), source) + text
            for r, name, old, repl, what in SECURITY_REPLACES:
                if (r, name) == (release, h):
                    assert old in text, (h, old)
                    text = (SECURITY_REPLACE_NOTICE % (what, source) +
                            text.replace(old, repl))
            with open(os.path.join(dest, h), "w", encoding="latin-1") as f:
                f.write(text)
            n += 1
    link = os.path.join(vdir, "Headers.10.5")
    if not os.path.islink(link):
        os.symlink(os.path.join("..", "..", "Headers"), link)
    return n

# CoreFoundation of 10.6, 10.7 and 10.8: (release, CF project, our own headers).
COREFOUNDATIONS = [("10.6", "CF-550.43", ["CFURLEnumerator.h"]),
                   ("10.7", "CF-635.21", ["CFURLEnumerator.h", "CFFileSecurity.h"]),
                   ("10.8", "CF-744.19", ["CFURLEnumerator.h", "CFFileSecurity.h", "CFUtilities.h"])]

# The public headers of CoreFoundation.framework that the CF project has.
CF_PUBLIC = ["CFArray.h", "CFBag.h", "CFBase.h", "CFBinaryHeap.h", "CFBitVector.h", "CFBundle.h",
             "CFByteOrder.h", "CFCalendar.h", "CFCharacterSet.h", "CFData.h", "CFDate.h",
             "CFDateFormatter.h", "CFDictionary.h", "CFError.h", "CFLocale.h", "CFMachPort.h",
             "CFMessagePort.h", "CFNumber.h", "CFNumberFormatter.h", "CFPlugIn.h", "CFPlugInCOM.h",
             "CFPreferences.h", "CFPropertyList.h", "CFRunLoop.h", "CFSet.h", "CFSocket.h",
             "CFStream.h", "CFString.h", "CFStringEncodingExt.h", "CFTimeZone.h", "CFTree.h",
             "CFURL.h", "CFURLAccess.h", "CFUUID.h", "CFUserNotification.h", "CFXMLNode.h",
             "CFXMLParser.h", "CoreFoundation.h"]

# The public headers that the CF project does not have (CF-Lite leaves
# them out). They are our own headers of headers/own-frameworks.
CF_OWN = ["CFAttributedString.h", "CFFileDescriptor.h", "CFNotificationCenter.h",
          "CFStringTokenizer.h"]

# The public declarations that the CF project leaves out:
# (header, text before which they go, our declarations, what they are).
CF_PATCHES = [
    ("CFBase.h", "#if !defined(__MACTYPES__)\n",
     "#if defined(__MACH__) && !(TARGET_OS_EMBEDDED || TARGET_OS_IPHONE)\n"
     "#include <CarbonCore/MacTypes.h>\n"
     "#endif\n\n",
     "the include of CarbonCore/MacTypes.h (ItemCount and the other Mac types)"),
    ("CFPreferences.h", "CF_EXTERN_C_END\n",
     "/* Return true when the administrator forced the value of KEY for APPLICATIONID. */\n"
     "CF_EXPORT\n"
     "Boolean CFPreferencesAppValueIsForced(CFStringRef key, CFStringRef applicationID);\n\n",
     "CFPreferencesAppValueIsForced"),
    ("CFURL.h", "CF_EXTERN_C_END\n",
     "#if TARGET_OS_MAC && !(TARGET_OS_EMBEDDED || TARGET_OS_IPHONE)\n"
     "struct FSRef;\n\n"
     "/* Make a file URL from the Carbon file reference FSREF. */\n"
     "CF_EXPORT\n"
     "CFURLRef CFURLCreateFromFSRef(CFAllocatorRef allocator, const struct FSRef *fsRef);\n\n"
     "/* Get the Carbon file reference of the file URL RELATIVEURL. */\n"
     "CF_EXPORT\n"
     "Boolean CFURLGetFSRef(CFURLRef relativeURL, struct FSRef *fsRef);\n"
     "#endif\n\n",
     "CFURLCreateFromFSRef and CFURLGetFSRef"),
]

CF_NOTICE = """/*
 * clang-retro macosx-sdk changed this file on 2026-12-02: %s
 * The original file is %s of the Darwin sources.
 */
"""


def corefoundation(src, sysroot, work, out):
    """CoreFoundation of 10.6 to 10.8: the public headers of CF-550.43, CF-635.21 and CF-744.19.

    The headers of 10.8 go to CoreFoundation.framework/Versions/A/Headers,
    those of 10.6 and 10.7 to Versions/A/Headers.10.6 and Headers.10.7. Versions/A/Headers.10.5 is
    a link to the Headers folder of the framework (10.0 to 10.5). The CF
    project is the open source build, which leaves out some public
    headers and declarations. The headers are our own (CF_OWN of
    headers/own-frameworks, and the headers of headers/own-cf), and
    CoreFoundation.h gets their includes. The declarations are CF_PATCHES.
    """
    here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    vdir = os.path.join(here, "frameworks", "CoreFoundation.framework", "Versions", "A")
    own = os.path.join(here, "headers", "own-frameworks", "CoreFoundation.framework", "Headers")
    n = 0
    for release, tag, extra in COREFOUNDATIONS:
        dest = os.path.join(vdir, "Headers" if release == COREFOUNDATIONS[-1][0] else "Headers." + release)
        if os.path.isdir(dest):
            shutil.rmtree(dest)
        n += install(os.path.join(src, tag), dest, [(h, h) for h in CF_PUBLIC])
        n += install(own, dest, [(h, h) for h in CF_OWN])
        n += install(os.path.join(here, "headers", "own-cf"), dest, [(h, h) for h in extra])
        changes = {}
        umbrella = os.path.join(dest, "CoreFoundation.h")
        with open(umbrella) as f:
            text = f.read()
        added = [h for h in CF_OWN + extra + ["CFMachPort.h"]
                 if "<CoreFoundation/%s>" % h not in text]
        block = ("#if (TARGET_OS_MAC && !(TARGET_OS_EMBEDDED || TARGET_OS_IPHONE))\n" +
                 "".join("#include <CoreFoundation/%s>\n" % h for h in added) + "#endif\n\n")
        end = "#endif /* ! __COREFOUNDATION_COREFOUNDATION__ */"
        assert end in text
        changes["CoreFoundation.h"] = (text.replace(end, block + end),
                                       "the includes of the public headers that\n"
                                       " * the open source CF build leaves out (%s) were added."
                                       % ", ".join(added))
        for name, anchor, decls, what in CF_PATCHES:
            with open(os.path.join(dest, name)) as f:
                text = f.read()
            i = text.rindex(anchor) if anchor.startswith("CF_EXTERN") else text.index(anchor)
            changes[name] = (text[:i] + decls + text[i:],
                             "the public declarations that the\n * open source CF build "
                             "leaves out (%s) were added." % what)
        for name, (text, what) in changes.items():
            with open(os.path.join(dest, name), "w") as f:
                f.write(CF_NOTICE % (what, tag + "/" + name) + text)
    link = os.path.join(vdir, "Headers.10.5")
    if not os.path.islink(link):
        os.symlink(os.path.join("..", "..", "Headers"), link)
    return n


RECIPES = {
    "bsm": bsm,
    "bzip2": bzip2,
    "corefoundation": corefoundation,
    "cups": cups,
    "iodbc": iodbc,
    "kerberos": kerberos,
    "pam": pam,
    "python": python,
    "ruby": ruby,
    "tcl": tcl,
    "tcl84": tcl84,
    "security": security,
    "sqlite": sqlite,
    "tidy": tidy,
    "curl": curl,
    "libedit": libedit,
    "libiconv": libiconv,
    "libpcap": libpcap,
    "libxml2": libxml2,
    "libxslt": libxslt,
    "ncurses": ncurses,
    "opencl": opencl,
    "opendirectory": opendirectory,
    "openldap": openldap,
    "openssl": openssl,
    "openssl097b": openssl097b,
    "zlib": zlib,
}

# The order of the recipes: a library comes after the libraries whose
# headers its configure script looks for.
ORDER = ["zlib", "bzip2", "libiconv", "libxml2", "libxslt", "openssl", "curl",
         "ncurses", "libedit", "libpcap", "pam", "tidy", "iodbc", "cups", "bsm", "sqlite",
         "openldap", "kerberos", "python", "ruby", "tcl84", "tcl", "opencl", "opendirectory", "corefoundation", "security"]


def main():
    """Run the recipes that the command line names (default: all)."""
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    src, sysroot, out = (os.path.abspath(a) for a in sys.argv[1:4])
    names = sys.argv[4:] or ORDER
    for name in names:
        with tempfile.TemporaryDirectory() as work:
            n = RECIPES[name](src, sysroot, work, out)
        own_patches(name, out)
        print("%s: %d headers" % (name, n))


if __name__ == "__main__":
    main()
