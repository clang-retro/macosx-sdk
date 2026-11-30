#!/usr/bin/env python3
"""Measure how much of the interface of each framework the headers declare.

    parity.py [--release 10.4] [--arch ppc] [--clang clang] [--update FILE]
              [--missing FRAMEWORK]

The script reads the export file of the release. For each public
framework and library it counts the exported C functions and variables
and the exported Objective-C classes. Then it preprocesses the headers of
the framework with clang and counts the names that the headers declare.

The result is a table: one row for each framework, with the number of
exported names, the number of declared names and the percentage. With
--missing, the script prints the exported names of one framework that
no header declares.

The headers come from this repository (include/ and frameworks/). The
script does not need a built sysroot or the stub libraries.
"""

import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exports  # noqa: E402

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# The headers of /usr/lib libraries: the library base name, then the
# headers that declare its interface.
USR_LIB_HEADERS = {
    "libSystem": ["stdio.h"],
    "libobjc": ["objc/objc-runtime.h", "objc/objc-class.h", "objc/objc-load.h",
                "objc/objc-exception.h", "objc/objc-sync.h", "objc/hashtable.h"],
    "libz": ["zlib.h"],
    "libbz2": ["bzlib.h"],
    "libiconv": ["iconv.h"],
    "libcharset": ["libcharset.h"],
    "libxml2": ["libxml2/libxml/*"],
    "libxslt": ["libxslt/*"],
    "libexslt": ["libexslt/*"],
    "libcrypto": ["openssl/*"],
    "libssl": ["openssl/*"],
    "libcurl": ["curl/*"],
    "libncurses": ["ncurses.h", "term.h"],
    "libform": ["form.h"],
    "libmenu": ["menu.h"],
    "libpanel": ["panel.h"],
    "libedit": ["histedit.h", "readline/readline.h", "readline/history.h"],
    "libpam": ["pam/pam_appl.h", "pam/pam_modules.h", "pam/pam_misc.h", "pam/pam_client.h"],
    "libpcap": ["pcap.h"],
    "libsqlite3": ["sqlite3.h"],
    "libsasl2": ["sasl/sasl.h"],
    "libtidy": ["tidy/tidy.h", "tidy/buffio.h"],
    "libiodbc": ["sql.h", "sqlext.h", "iodbcext.h"],
    "libiodbcinst": ["iodbcinst.h"],
    "libcups": ["cups/cups.h", "cups/ppd.h", "cups/http.h", "cups/ipp.h",
                "cups/language.h", "cups/md5.h"],
    "libcupsimage": ["cups/raster.h"],
    "libbsm": ["bsm/libbsm.h"],
    "libpcap": ["pcap.h", "pcap-namedb.h"],
    "libresolv": ["resolv.h", "arpa/nameser.h"],
    "libipsec": ["netinet6/ipsec.h"],
    "libtcl8": ["tcl.h"],
}

# Libraries of /usr/lib that Apple's SDK does not give headers for.
NO_HEADERS = {
    "libBSDPClient", "libDHCPServer", "libPrintServiceQuota", "libXplugin",
    "libalias", "libauto", "libgcc_s", "libgimpprint", "libicucore", "libmx",
    "libnetsnmp", "libnetsnmpagent", "libnetsnmphelpers", "libnetsnmpmibs",
    "libruby", "libstdc++", "libmathCommon", "libtclsqlite3",
    "libwx_macud", "libwx_macud_gizmos", "libwx_macud_gl", "libwx_macud_ogl",
    "libwx_macud_stc",
}

# Frameworks whose umbrella header has another name than FRAMEWORK.h.
# Extra compiler flags for frameworks whose headers include each other
# by short names. FW is replaced with the Frameworks folder.
FLAGS = {
    "Tcl": ["-IFW/Tcl.framework/Headers"],
    "Tk": ["-DMAC_OSX_TK", "-IFW/Tcl.framework/Headers", "-IFW/Tk.framework/Headers"],
}

# Extra compiler flags for a framework on one architecture. The vector
# interfaces of vecLib and vImage need AltiVec on PowerPC.
ARCH_FLAGS = {
    ("Accelerate", "ppc"): ["-maltivec"],
    ("vecLib", "ppc"): ["-maltivec"],
}

UMBRELLAS = {
    "AppKit": ["AppKit.h", "psops.h"],
    "OpenGL": ["OpenGL.h", "gl.h", "glext.h", "glu.h"],
    "GLUT": ["glut.h"],
    "AGL": ["agl.h", "aglRenderers.h"],
    "Kerberos": ["Kerberos.h", "gssapi.h", "gssapi_krb5.h", "krb.h", "KClient.h"],
    "Python": ["Python.h"],
    "Tcl": ["tcl.h"],
    "Tk": ["tk.h"],
    "OpenAL": ["al.h", "alc.h", "alut.h"],
    "LDAP": ["ldap.h", "lber.h"],
    "PCSC": ["winscard.h", "wintypes.h", "musclecard.h"],
    "IOKit": ["IOKitLib.h", "IOCFPlugIn.h", "IOCFBundle.h", "IOCFURLAccess.h",
              "IODataQueueClient.h", "hid/IOHIDLib.h", "usb/IOUSBLib.h",
              "pwr_mgt/IOPMLib.h", "ps/IOPowerSources.h", "ps/IOPSKeys.h",
              "graphics/IOGraphicsLib.h", "kext/KextManager.h",
              "network/IONetworkLib.h", "firewire/IOFireWireLib.h",
              "scsi/SCSITaskLib.h", "audio/IOAudioLib.h", "hidsystem/IOHIDLib.h",
              "hidsystem/event_status_driver.h", "IOCFSerialize.h", "IOCFUnserialize.h",
              "iokitmig.h", "i2c/IOI2CInterface.h"],
    "DirectoryService": ["DirectoryService.h"],
    "Security": ["Security.h", "AuthSession.h", "AuthorizationPlugin.h", "SecAsn1Coder.h",
                 "asn1Templates.h", "X509Templates.h", "certExtensionTemplates.h",
                 "csrTemplates.h", "keyTemplates.h", "nameTemplates.h", "ocspTemplates.h",
                 "osKeyTemplates.h"],
    "JavaVM": ["jni.h"],
    "WebKit": ["WebKit.h", "CarbonUtils.h", "HIWebView.h"],
}


def lib_includes(name):
    """Return the headers of the /usr/lib library NAME that exist in include/.

    An entry "DIR/*" stands for every header in include/DIR. libxml2's
    headers are in include/libxml2/libxml and are included as <libxml/...>.
    """
    inc = os.path.join(HERE, "include")
    out = []
    for h in USR_LIB_HEADERS.get(name, []):
        if h.endswith("/*"):
            folder = h[:-2]
            for f in sorted(glob.glob(os.path.join(inc, folder, "*.h"))):
                rel = os.path.relpath(f, inc)
                out.append(rel[len("libxml2/"):] if rel.startswith("libxml2/") else rel)
        elif os.path.exists(os.path.join(inc, h)):
            out.append(h)
    return out


def framework_of(install_name):
    """Return the top-level public framework of INSTALL_NAME, or None."""
    m = re.match(r"/System/Library/Frameworks/([^/]+)\.framework/", install_name)
    return m.group(1) if m else None


def lib_base(install_name):
    """Return the base name of a /usr/lib library ("libz" for libz.1.dylib)."""
    base = os.path.basename(install_name)
    base = re.sub(r"\.dylib$", "", base)
    base = re.sub(r"(\.[0-9A-Z]+)+$", "", base)
    base = re.sub(r"-[0-9.]+$", "", base)
    return base


def classify(symbols):
    """Split exported SYMBOLS into C names and Objective-C class names."""
    cnames, classes = set(), set()
    for name in symbols:
        if name.startswith(".objc_class_name_"):
            classes.add(name[len(".objc_class_name_"):])
            continue
        if not name.startswith("_") or name.startswith("__Z"):
            continue
        c = name[1:]
        if "$" in c or "." in c or c.startswith("_") or c.startswith("OBJC_"):
            continue
        cnames.add(c)
    return cnames, classes


def make_tree(root):
    """Lay out the headers of the repository as a sysroot in ROOT."""
    os.makedirs(os.path.join(root, "usr"))
    os.symlink(os.path.join(HERE, "include"), os.path.join(root, "usr", "include"))
    fwroot = os.path.join(root, "System", "Library", "Frameworks")
    os.makedirs(fwroot)
    src = os.path.join(HERE, "frameworks")
    for fw in sorted(os.listdir(src)):
        os.symlink(os.path.join(src, fw), os.path.join(fwroot, fw))
    return fwroot


def headers_of(fwdir, name):
    """Return the headers to include for framework NAME in FWDIR."""
    hdir = os.path.join(fwdir, "Headers")
    if not os.path.isdir(hdir):
        return []
    want = UMBRELLAS.get(name, [name + ".h"])
    if want is not None:
        got = [h for h in want if os.path.exists(os.path.join(hdir, h))]
        if got:
            return ["%s/%s" % (name, h) for h in got]
    out = []
    for dp, _, files in os.walk(hdir):
        for f in sorted(files):
            if f.endswith(".h"):
                rel = os.path.relpath(os.path.join(dp, f), hdir)
                out.append("%s/%s" % (name, rel))
    return sorted(out)


def declared(clang, root, includes, release, arch, flags=()):
    """Preprocess INCLUDES with the extra FLAGS and return (identifiers, classes, ok)."""
    if not includes:
        return set(), set(), False
    triple = "%s-apple-macosx%s" % ("powerpc" if arch == "ppc" else arch, release)
    text = "".join("#import <%s>\n" % h for h in includes)
    p = subprocess.run([clang, "--target=" + triple, "-isysroot", root,
                        "-isystem", os.path.join(root, "usr", "include", "libxml2")] + list(flags) + ["-E", "-P",
                        "-x", "objective-c", "-w", "-ferror-limit=0", "-"],
                       input=text, capture_output=True, text=True)
    out = p.stdout
    idents = set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", out))
    classes = set(re.findall(r"@interface\s+([A-Za-z_][A-Za-z0-9_]*)", out))
    return idents, classes, p.returncode == 0


def raw_idents(top):
    """Return the identifiers in the text of every header under TOP."""
    out = set()
    for dp, _, files in os.walk(top):
        for f in files:
            if f.endswith(".h"):
                with open(os.path.join(dp, f), errors="replace") as fh:
                    out |= set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", fh.read()))
    return out


def main():
    """Parse the arguments, measure each framework and print the table."""
    ap = argparse.ArgumentParser()
    ap.add_argument("--release", default="10.4")
    ap.add_argument("--arch", default="ppc")
    ap.add_argument("--clang", default=os.environ.get("CLANG", "clang"))
    ap.add_argument("--update", metavar="FILE",
                    help="replace the table between the parity markers of FILE")
    ap.add_argument("--missing")
    args = ap.parse_args()

    libs = exports.read(os.path.join(HERE, "exports", args.release, args.arch + ".exports"))
    groups = {}
    for name, lib in libs.items():
        fw = framework_of(name)
        if fw:
            key = ("framework", fw)
        elif name.startswith("/usr/lib/"):
            base = lib_base(name)
            if base in NO_HEADERS:
                continue
            key = ("lib", base)
        else:
            continue
        groups.setdefault(key, set()).update(lib.symbols)

    tmp = tempfile.mkdtemp(prefix="parity-")
    rows = []
    try:
        fwroot = make_tree(tmp)
        for (kind, name) in sorted(groups, key=lambda k: (k[0] != "framework", k[1].lower())):
            if args.missing and name != args.missing:
                continue
            cnames, classes = classify(groups[(kind, name)])
            if kind == "framework":
                includes = headers_of(os.path.join(fwroot, name + ".framework"), name)
            else:
                includes = lib_includes(name)
            flags = [f.replace("FW", fwroot) for f in FLAGS.get(name, [])] if kind == "framework" else []
            if kind == "framework":
                flags += ARCH_FLAGS.get((name, args.arch), [])
            idents, iclasses, ok = declared(args.clang, tmp, includes, args.release, args.arch, flags)
            if kind == "lib" and name == "libSystem":
                # The C library has no umbrella header: read every header.
                idents |= raw_idents(os.path.join(HERE, "include"))
                ok = True
            have_c = cnames & idents
            have_cls = classes & iclasses
            total = len(cnames) + len(classes)
            have = len(have_c) + len(have_cls)
            rows.append((kind, name, bool(includes), ok, total, have))
            if args.missing:
                for n in sorted(cnames - idents):
                    print(n)
                for n in sorted(classes - iclasses):
                    print("@" + n)
    finally:
        shutil.rmtree(tmp)
    if args.missing:
        return

    lines = ["| %s | Headers | Exported | Declared | Parity |" % "Framework or library",
             "| --- | --- | ---: | ---: | ---: |"]
    tot = tot_have = 0
    for kind, name, has, ok, total, have in rows:
        label = name + (".framework" if kind == "framework" else "")
        state = "yes" if has and ok else ("errors" if has else "no")
        pct = "%d%%" % (100 * have // total) if total else "-"
        lines.append("| %s | %s | %d | %d | %s |" % (label, state, total, have, pct))
        tot += total
        tot_have += have
    lines.append("| **All** | | %d | %d | %d%% |" % (tot, tot_have, 100 * tot_have // max(tot, 1)))
    text = "\n".join(lines) + "\n"
    if args.update:
        with open(args.update) as f:
            doc = f.read()
        start, end = "<!-- parity table start -->\n", "<!-- parity table end -->"
        a, b = doc.index(start) + len(start), doc.index(end)
        with open(args.update, "w") as f:
            f.write(doc[:a] + text + doc[b:])
    sys.stdout.write(text)


if __name__ == "__main__":
    main()
