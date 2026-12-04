#!/usr/bin/env python3
"""Make the Carbon headers of the SDK from the definitions in headers/carbon.

Usage: gen-carbon.py [FRAMEWORKS]

headers/carbon/<FRAMEWORK>/<HEADER>.yaml describe the types, constants,
callbacks and functions of one header of a Carbon framework. The format
is the format of the definitions of clang-retro/mac-sdk (see
docs/carbon.md). FRAMEWORKS is the frameworks folder to write (default:
frameworks/ of this repository).

For each framework the script writes:
  - one header for each definition file, in the order of the names
    that the header needs,
  - the umbrella header <FRAMEWORK>.h, which includes all the headers
    of the framework,
  - a short header for each other header name of the framework in the
    Mac OS X 10.4 SDK (FORWARD). It includes the umbrella header.

A function gets the availability macro of the first release whose
exports (exports/) have it.
"""

import collections
import os
import re
import sys

import yaml

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CARBON = os.path.join(HERE, "headers", "carbon")
RELEASES = ["10.0", "10.1", "10.2", "10.3", "10.4", "10.5"]
# The Intel-only releases whose exports give the availability of the
# names that the earlier releases do not export.
LATER_RELEASES = ["10.6", "10.7"]
# The frameworks whose structs have the natural alignment in the 64-bit
# headers of 10.6. The structs of the other frameworks have an
# alignment of 2 bytes there.
LP64_NATURAL = {"ColorSync"}
# The sizes of the structs in the 64-bit (x86_64) SDK of Mac OS X 10.6.
LP64_SIZES = os.path.join(HERE, "headers", "carbon-lp64-sizes.txt")

# The umbrella framework of each sub-framework.
UMBRELLA = {
    "CarbonCore": "CoreServices",
    "OSServices": "CoreServices",
    "AE": "ApplicationServices",
    "HIServices": "ApplicationServices",
    "LaunchServices": "ApplicationServices",
    "PrintCore": "ApplicationServices",
    "ColorSync": "ApplicationServices",
    "ATS": "ApplicationServices",
    "QD": "ApplicationServices",
    "SpeechSynthesis": "ApplicationServices",
    "LangAnalysis": "ApplicationServices",
    "FindByContent": "ApplicationServices",
    "HIToolbox": "Carbon",
    "NavigationServices": "Carbon",
    "CommonPanels": "Carbon",
    "CarbonSound": "Carbon",
    "OpenScripting": "Carbon",
    "Print": "Carbon",
    "HTMLRendering": "Carbon",
    "SpeechRecognition": "Carbon",
    "Ink": "Carbon",
    "SecurityHI": "Carbon",
    "Help": "Carbon",
    # A framework that is not in an umbrella framework.
    "QuickTime": None,
}

# The frameworks that moved from ApplicationServices to Core Services in
# Mac OS X 10.5. The headers of the other frameworks of ApplicationServices
# include them only if the release has them in ApplicationServices.
MOVED = {"AE", "LaunchServices"}

# The headers of the framework that we did not write or import yet, and
# the headers that come from the Darwin sources (headers/frameworks.manifest).
# A program can include them by name.
DARWIN = {
    "CarbonCore": ["ConditionalMacros", "MacTypes", "MacErrors", "Endian"],
}
FORWARD = {
    "CarbonCore": [
        "AIFF", "DateTimeUtils", "Debugging", "DriverSynchronization", "FixMath",
        "Folders", "HFSVolumes", "LowMem", "MacLocales", "MachineExceptions",
        "Math64", "MultiprocessingInfo", "NumberFormatting", "Patches",
        "StringCompare", "TextEncodingPlugin", "UnicodeUtilities", "UTCUtils",
    ],
    "AE": ["AE", "AEUserTermTypes"],
    "HIServices": ["InternetConfig"],
    "QD": [
        "PictUtils", "QDAvailability", "QDOffscreen", "QDPictToCGContext",
        "QuickdrawAPI", "QuickdrawText", "QuickdrawTypes",
    ],
    "ColorSync": ["CMCalibrator", "CMMComponent", "CMPRComponent"],
    "PrintCore": [
        "PMCoreDeprecated", "PMDefinitionsDeprecated", "PMErrors", "PMPrintAETypes",
        "PMPrintSettingsKeys",
    ],
    "OSServices": [
        "AppleDiskPartitions", "IconStorage", "IconsCore", "NSLCore",
        "OpenTransportProtocol", "SecurityCore", "WSMethodInvocation",
        "WSProtocolHandler", "WSTypes",
    ],
}

# The C types that the definitions use, and the Mac OS X types that
# Apple's headers use for them. A long * does not convert to an int *,
# so the 32-bit types must be the long types of MacTypes.h.
CTYPES = {
    "uint8_t": "UInt8", "int8_t": "SInt8", "uint16_t": "UInt16",
    "int16_t": "SInt16", "uint32_t": "UInt32", "int32_t": "SInt32",
    "uint64_t": "UInt64", "int64_t": "SInt64",
    # The Pascal names of the classic definitions.
    "INTEGER": "SInt16", "LONGINT": "SInt32", "ULONGINT": "UInt32",
}
KEYWORDS = {"char", "void", "const", "double", "float", "long", "short", "int",
            "unsigned", "signed", "struct", "union", "enum", "sizeof", "volatile"}

LICENSE = """\
/*
 * SPDX-License-Identifier: %s
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * %s. Do not change this file: change the
 * definitions and make the headers again.%s
 */
"""
MULTIVERSAL = ("\n * Parts of the definitions come from Multiversal Interfaces\n"
               " * (LICENSES/COPYING.multiversal).")


# The headers of a framework that we wrote by hand (not from definition
# files). The umbrella header includes them after the made headers.
HANDWRITTEN = {
    "ColorSync": ["ColorSyncProfile", "ColorSyncTransform", "ColorSyncCMM", "ColorSyncDevice",
                  "ColorSyncDeprecated"],
    "CarbonCore": ["DiskSpaceRecovery", "fenv"],
    "HIToolbox": ["HICocoaView"],
}


def license_text(framework, name, imported):
    """Return the license comment of a header made from definitions."""
    # An umbrella header has no name. Its source is all the files of the
    # framework. Do not write a slash and a star together: they start a
    # comment in a comment.
    if name:
        source = "headers/carbon/%s/%s*.yaml" % (framework, name)
    else:
        source = "the definition files in headers/carbon/%s" % framework
    if imported:
        return LICENSE % ("MIT AND Apache-2.0 WITH LLVM-exception", source, MULTIVERSAL)
    return LICENSE % ("Apache-2.0 WITH LLVM-exception", source, "")


def big_value(value):
    """Return VALUE as a number if it is a constant too large for an int.

    Return None if VALUE fits in an int or is not a constant expression of
    numbers only.
    """
    if value is None:
        return None
    text = re.sub(r"(?<=[0-9a-fA-F])[uUlL]+\b", "", str(value))
    # A cast to a type name, as in (LSRolesMask)0xFFFFFFFF.
    text = re.sub(r"^\s*\(\s*[A-Za-z_]\w*\s*\)", "", text)
    if not re.fullmatch(r"[\s0-9a-fA-FxX()<>|&+*~-]+", text) or not re.search(r"\d", text):
        return None
    try:
        n = eval(text, {"__builtins__": {}})
    except (SyntaxError, TypeError, ValueError):
        return None
    if not isinstance(n, int) or -0x80000000 <= n <= 0x7FFFFFFF or not 0 <= n <= 0xFFFFFFFF:
        return None
    return n


def guard(name):
    """Return the include guard of the header NAME, as Apple's headers name it."""
    return "__" + re.sub(r"\W", "_", name).upper() + "__"


def ctype(t):
    """Return the Mac OS X spelling of the C type T."""
    return re.sub(r"\b(u?int(?:8|16|32|64)_t|INTEGER|U?LONGINT)\b", lambda m: CTYPES[m.group(1)], str(t))


def decl(t, name):
    """Return the declaration of NAME with the type T ('Ptr', 'char[4]', 'const FSRef*')."""
    t = ctype(t)
    if not name or t == "...":
        return t
    m = re.match(r"(const +)?([A-Za-z0-9_]+(?: +[A-Za-z0-9_]+)*) *((?:\* *(?:const *)?)*)(.*)$", t)
    if not m:
        raise ValueError("cannot declare %r of type %r" % (name, t))
    const, base, stars, rest = m.groups()
    return "%s%s %s%s%s" % (const or "", base, stars.replace(" ", ""), name, rest)


def words(text):
    """Return the names that the C text TEXT uses."""
    t = re.sub(r"'[^']*'", "", str(text))
    t = re.sub(r'"(?:[^"\\]|\\.)*"', "", t)
    t = re.sub(r"\b(struct|union|enum)\s+\w+", "", t)
    return {w for w in re.findall(r"[A-Za-z_]\w*", t) if w not in KEYWORDS}


def exported():
    """Return the first release whose exports have each C name."""
    first = {}
    for rel in RELEASES + LATER_RELEASES:
        arch = "ppc" if rel in RELEASES else "i386"
        with open(os.path.join(HERE, "exports", rel, arch + ".exports")) as f:
            for line in f:
                p = line.split()
                if len(p) == 2 and p[0] in ("T", "D", "W") and p[1].startswith("_"):
                    first.setdefault(p[1][1:], rel)
    return first


def split_args(text):
    """Split the C parameter list TEXT at its top-level commas."""
    out, depth, cur = [], 0, ""
    for c in text:
        if c == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
            continue
        depth += {"(": 1, ")": -1}.get(c, 0)
        cur += c
    if cur.strip():
        out.append(cur.strip())
    return out


def parse_proto(text):
    """Return the return type, the name and the parameters of the C prototype TEXT."""
    m = re.match(r"^\s*(.*?)\b(\w+)\s*\((.*)\)\s*;?\s*$", text, re.S)
    if not m:
        raise ValueError("cannot read the prototype %r" % text)
    ret, name, params = m.groups()
    args = []
    for a in split_args(params):
        if a in ("void", ""):
            continue
        if a == "...":
            args.append({"type": "..."})
            continue
        am = re.match(r"^(.*?)(\w+)((?:\[[^\]]*\])*)$", a)
        if not am or not am.group(1).strip():
            raise ValueError("cannot read the parameter %r of %s" % (a, name))
        args.append({"name": am.group(2), "type": am.group(1).strip() + am.group(3)})
    return {"name": name, "return": ret.strip() or "void", "args": args}


def normalize(item):
    """Return the kind and the body of ITEM, with the short forms made long.

    The short forms are for the definitions that we write:
      proto: "OSErr F(const FSRef *ref)"          a function
      callback: "void XProcPtr(Handle h)"        a callback and its UPP type
      variable: "const CFStringRef kName"        an exported variable
      include: "CoreFoundation/CFString.h"       a header that this one needs

    A short form can have the key "if" too: {proto: "...", if: COND}.
    A callback can have the key "upp_if": the header then declares its
    UPP functions only when COND is true, and its types always.

    The long form of an include is {file: F, else: [LINES]}: the header
    includes F only if a release has it, and writes the C LINES if not.
    """
    kind, v = next(iter(item.items()))
    if kind in ("proto", "callback", "variable") and ("if" in item or "upp_if" in item):
        # A short form can have a condition: {proto: "...", if: COND}.
        # A callback can also have "upp_if": the condition of its UPP
        # functions only.
        kind2, body = normalize({kind: v})
        extra = {k: item[k] for k in ("if", "upp_if") if k in item}
        return kind2, dict(body, **extra)
    if kind == "proto":
        return "function", parse_proto(v)
    if kind == "callback":
        return "funptr", parse_proto(v)
    if kind == "variable":
        m = re.match(r"^(.*?)(\w+)$", v.strip())
        return "variable", {"name": m.group(2), "type": m.group(1).strip()}
    if kind == "include":
        return "include", v if isinstance(v, dict) else {"file": v}
    return kind, v


class Header:
    """The definitions of one header of a framework."""

    def __init__(self, framework, name, paths):
        """Read the definition files PATHS of the header NAME of FRAMEWORK."""
        self.framework = framework
        self.name = name
        self.items = []
        # The files that end in .own.yaml are ours; the others hold parts
        # of Multiversal Interfaces.
        self.imported = any(not p.endswith(".own.yaml") for p in paths)
        for path in paths:
            with open(path) as f:
                self.items += [normalize(i) for i in yaml.safe_load(f) or []]
        self.declared, self.required = set(), set()
        for kind, v in self.items:
            self.declared.add(v.get("name"))
            if kind == "enum":
                for val in v["values"]:
                    self.declared.add(val["name"])
                    self.required |= words(val.get("value", ""))
            elif kind in ("typedef", "variable"):
                self.required |= words(v["type"])
            elif kind == "define":
                self.required |= words(v.get("value", ""))
            elif kind in ("struct", "union", "common"):
                self.need_members(v.get("members") or [])
            elif kind in ("function", "funptr"):
                self.required |= words(v.get("return") or "")
                for a in v.get("args") or []:
                    self.required |= words(a["type"])
                if kind == "funptr":
                    base = re.sub(r"(ProcPtr|UPP)$", "", v["name"])
                    self.declared |= {base + "UPP", base + "ProcPtr"}
        self.declared.discard(None)
        self.required -= self.declared

    def need_members(self, members):
        """Add the names that the struct MEMBERS use to the required names."""
        for m in members:
            self.required |= (words(m.get("type", "")) | words(m.get("common", ""))
                              | words(m.get("lp64", "")))
            self.need_members(m.get("struct") or [])
            self.need_members(m.get("union") or [])

    def include(self):
        """Return the include line of this header for another header."""
        return "#include <%s/%s.h>" % (self.framework, self.name)


class Generator:
    """Write the headers of the frameworks in headers/carbon."""

    def __init__(self):
        """Read all definition files."""
        self.headers = []
        for fw in sorted(os.listdir(CARBON)):
            files = collections.defaultdict(list)
            for name in sorted(os.listdir(os.path.join(CARBON, fw))):
                if name.endswith(".yaml"):
                    files[name.split(".")[0]].append(os.path.join(CARBON, fw, name))
            for name, paths in sorted(files.items()):
                self.headers.append(Header(fw, name, paths))
        self.owner = {}
        for h in self.headers:
            for n in h.declared:
                self.owner.setdefault(n, h)
        self.first = exported()
        # The functions and variables that no release exports.
        self.unexported = []
        # The names of the struct and union types.
        self.tags = {v["name"] for h in self.headers for kind, v in h.items
                     if kind in ("struct", "union")}
        # Groups of struct members that several structs share.
        self.commons = {v["name"]: v["members"] for h in self.headers
                        for kind, v in h.items if kind == "common"}
        # The framework of the header that header() writes.
        self.framework = None
        # The size of each struct in the 64-bit SDK of 10.6, or "-" if
        # that SDK does not have the struct.
        self.lp64 = {}
        with open(LP64_SIZES) as f:
            for line in f:
                p = line.split("#")[0].split()
                if len(p) == 2:
                    self.lp64[p[0]] = p[1]
        self.keep_lp64_parts()

    def keep_lp64_parts(self):
        """Keep the members of the structs that a 64-bit struct holds.

        The 64-bit SDK can give a part of a struct with no type name (an
        anonymous union, for example). Then our named type of that part
        must keep its members in the 64-bit headers.
        """
        structs = {v["name"]: v for h in self.headers for kind, v in h.items
                   if kind in ("struct", "union") and v.get("members")}
        typedefs = {v["name"]: v["type"] for h in self.headers for kind, v in h.items
                    if kind == "typedef"}

        def held(t, seen=()):
            """Return the type names that the type T holds by value, through typedefs."""
            if "*" in t:
                return set()
            out = set()
            for w in words(t):
                out.add(w)
                if w in typedefs and w not in seen:
                    out |= held(typedefs[w], seen + (w,))
            return out

        def parts(members):
            """Return the names of the types that MEMBERS hold by value."""
            out = set()
            for m in members:
                if m.get("common"):
                    out |= parts(self.commons[m["common"]])
                out |= parts(m.get("struct") or []) | parts(m.get("union") or [])
                for t in (m.get("type", ""), m.get("lp64", "")):
                    out |= held(t)
            return out

        # C does not permit an array type of an incomplete struct.
        for t in typedefs.values():
            if "[" in t:
                for n in held(t):
                    if self.lp64.get(n) == "-":
                        self.lp64[n] = "?"
        changed = True
        while changed:
            changed = False
            for name, v in structs.items():
                if self.lp64.get(name, "-") == "-":
                    continue
                for n in parts(v["members"]):
                    if self.lp64.get(n) == "-":
                        self.lp64[n] = "?"
                        changed = True

    def deps(self, h):
        """Return the other headers that the header H needs, sorted by name."""
        return sorted({self.owner[n] for n in h.required if n in self.owner} - {h},
                      key=lambda x: (x.framework, x.name))

    # -- items ---------------------------------------------------------

    def members(self, members, out, indent="    "):
        """Write the struct MEMBERS to OUT.

        A member with the key "lp64" has that type in the 64-bit
        headers. A member with the key "if" is in the struct only if
        that C condition is true.
        """
        for m in members:
            sub = m.get("struct") or m.get("union")
            if m.get("if"):
                out.append("#if %s" % m["if"])
                self.members([{k: v for k, v in m.items() if k != "if"}], out, indent)
                out.append("#endif")
            elif m.get("lp64"):
                out.append("#if __LP64__")
                out.append("%s%s;" % (indent, decl(m["lp64"], m["name"])))
                out.append("#else")
                self.members([{k: v for k, v in m.items() if k != "lp64"}], out, indent)
                out.append("#endif")
            elif m.get("common"):
                self.members(self.commons[m["common"]], out, indent)
            elif sub:
                out.append("%s%s {" % (indent, "struct" if m.get("struct") else "union"))
                self.members(sub, out, indent + "    ")
                out.append("%s} %s;" % (indent, m["name"]))
            else:
                out.append("%s%s;" % (indent, decl(m["type"], m["name"])))

    def availability(self, name):
        """Return the availability macro of the function NAME."""
        rel = self.first.get(name)
        if rel is None:
            return ""
        return " AVAILABLE_MAC_OS_X_VERSION_%s_AND_LATER" % rel.replace(".", "_")

    def proto(self, ret, name, args, out):
        """Write the prototype of the function NAME to OUT."""
        params = ", ".join(decl(a["type"], a.get("name")) for a in args) or "void"
        out.append("extern %s %s(%s)%s;" % (ctype(ret or "void"), name, params,
                                            self.availability(name)))

    def item(self, kind, v, out):
        """Write the definition V of the kind KIND to OUT.

        If V has the key "if", write the definition between "#if" with
        that C condition and "#endif".
        """
        cond = v.get("if") if isinstance(v, dict) else None
        if not cond:
            self.item_text(kind, v, out)
            return
        out.append("#if %s" % cond)
        self.item_text(kind, v, out)
        while out and out[-1] == "":
            out.pop()
        out += ["#endif", ""]

    def item_text(self, kind, v, out):
        """Write the definition V of the kind KIND to OUT, without its condition."""
        if kind == "common":
            return
        if kind in ("function", "variable") and v["name"] not in self.first:
            self.unexported.append(v["name"])
        if kind == "enum":
            # ISO C permits only int values in an enum. Write a larger
            # value as a macro after the enum.
            small = [val for val in v["values"] if big_value(val.get("value")) is None]
            if small or v.get("name"):
                out.append("typedef enum {" if v.get("name") else "enum {")
                for val in small:
                    line = "    " + val["name"]
                    if val.get("value") is not None:
                        line += " = " + str(val["value"])
                    out.append(line + ",")
                out.append("} %s;" % v["name"] if v.get("name") else "};")
            for val in v["values"]:
                n = big_value(val.get("value"))
                if n is not None:
                    out.append("#define %s 0x%08XU" % (val["name"], n))
            for val in v["values"]:
                for old in val.get("old_name") or []:
                    out += ["#if OLDROUTINENAMES", "#define %s %s" % (old, val["name"]), "#endif"]
        elif kind == "typedef":
            out.append("typedef %s;" % decl(v["type"], v["name"]))
        elif kind == "define":
            out.append("#define %s %s" % (v["name"], v["value"]))
        elif kind in ("struct", "union"):
            if v.get("members") is None:
                return
            power = v.get("align") == "power"
            # The 64-bit headers of 10.6 do not have all structs ("-"),
            # and some of their structs have the natural alignment.
            lp64 = self.lp64.get(v["name"])
            natural = (v.get("lp64_align") == "natural"
                       or self.framework in LP64_NATURAL)
            if lp64 == "-":
                out.append("#if !__LP64__")
            if power:
                out.append("#pragma options align=power")
            if natural:
                out += ["#if __LP64__", "#pragma pack(push)", "#pragma pack()", "#endif"]
            out.append("%s %s {" % (kind, v["name"]))
            self.members(v["members"], out)
            out.append("};")
            if natural:
                out += ["#if __LP64__", "#pragma pack(pop)", "#endif"]
            if power:
                out.append("#pragma options align=reset")
            if lp64 == "-":
                out.append("#endif")
        elif kind == "funptr":
            self.funptr(v, out)
        elif kind == "function":
            self.proto(v.get("return"), v["name"], v.get("args") or [], out)
        elif kind == "variable":
            out.append("extern %s%s;" % (decl(v["type"], v["name"]), self.availability(v["name"])))
        elif kind == "include":
            return
        out.append("")

    def funptr(self, v, out):
        """Write the callback type V, its UPP type and the exported UPP functions."""
        args = v.get("args") or []
        ret = ctype(v.get("return") or "void")
        params = ", ".join(decl(a["type"], a.get("name")) for a in args) or "void"
        m = re.match(r"^(\w+?)(ProcPtr|UPP)$", v["name"])
        if v.get("callconv") == "C" or not m:
            out.append("typedef %s (*%s)(%s);" % (ret, v["name"], params))
            return
        base = m.group(1)
        out.append("typedef %s (*%sProcPtr)(%s);" % (ret, base, params))
        out.append("typedef %sProcPtr %sUPP;" % (base, base))
        if v.get("upp_if"):
            out.append("#if %s" % v["upp_if"])
        if ("New%sUPP" % base) in self.first:
            self.proto("%sUPP" % base, "New%sUPP" % base,
                       [{"type": "%sProcPtr" % base, "name": "userRoutine"}], out)
        if ("Dispose%sUPP" % base) in self.first:
            self.proto("void", "Dispose%sUPP" % base,
                       [{"type": "%sUPP" % base, "name": "userUPP"}], out)
        if ("Invoke%sUPP" % base) in self.first:
            self.proto(ret, "Invoke%sUPP" % base,
                       args + [{"type": "%sUPP" % base, "name": "userUPP"}], out)
        if v.get("upp_if"):
            out.append("#endif")

    # -- files ---------------------------------------------------------

    def header(self, h):
        """Return the text of the header H."""
        # item() writes the structs of this framework.
        self.framework = h.framework
        out = [license_text(h.framework, h.name, h.imported), "#ifndef %s" % guard(h.name),
               "#define %s" % guard(h.name), ""]
        if h.framework == "CarbonCore":
            out += ["#include <CarbonCore/%s.h>" % b for b in DARWIN["CarbonCore"][:3]]
        elif UMBRELLA[h.framework] == "CoreServices":
            out.append("#include <CarbonCore/CarbonCore.h>")
        elif UMBRELLA[h.framework] is None:
            # QuickTime uses the types of Carbon.
            out += ["#include <CoreServices/CoreServices.h>",
                    "#include <ApplicationServices/ApplicationServices.h>"]
        elif h.framework in MOVED:
            # A framework that moved to Core Services in 10.5 (AE,
            # LaunchServices) includes CarbonCore.h when it is a sibling
            # framework. From 10.5, CoreServices.h includes the moved
            # framework, and the cycle would hide the definitions of a
            # sibling header. CoreServices.h tests for the moved framework
            # in the same way.
            out += ["#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)",
                    "#include <CarbonCore/CarbonCore.h>",
                    "#else",
                    "#include <CoreServices/CoreServices.h>",
                    "#endif"]
        else:
            out.append("#include <CoreServices/CoreServices.h>")
        out.append("#include <AvailabilityMacros.h>")
        guarded = set()
        for d in self.deps(h):
            if (UMBRELLA[d.framework] == UMBRELLA[h.framework]
                    and (UMBRELLA[d.framework] or d.framework == h.framework)
                    and (d.framework in MOVED) == (h.framework in MOVED)):
                out.append(d.include())
            elif UMBRELLA[h.framework] is None and UMBRELLA[d.framework] in (
                    "CoreServices", "ApplicationServices"):
                # The header already includes these umbrella headers.
                continue
            elif UMBRELLA[h.framework] is None:
                umb = UMBRELLA[d.framework] or d.framework
                if umb not in guarded:
                    guarded.add(umb)
                    out.append("#include <%s/%s.h>" % (umb, umb))
            elif (d.framework == "CarbonCore" if h.framework in MOVED else
                  UMBRELLA[d.framework] == "CoreServices" and d.framework not in MOVED):
                # The header already includes the umbrella header of Core
                # Services, or CarbonCore.h for a framework that moved.
                continue
            elif d.framework not in guarded:
                guarded.add(d.framework)
                # The other framework can be in another umbrella framework
                # in another release, and a header finds a framework only
                # in its own umbrella. Then the umbrella header of Core
                # Services has it.
                out += ["#if !defined(__has_include) || __has_include(<%s/%s.h>)"
                        % (d.framework, d.framework),
                        "#include <%s/%s.h>" % (d.framework, d.framework)]
                if UMBRELLA[h.framework] == "Carbon":
                    # In 10.0 and 10.1, HIToolbox has the HIServices
                    # headers (see build-sysroot.sh). In the other
                    # releases, the umbrella header of ApplicationServices
                    # has the framework.
                    if d.framework == "HIServices":
                        out += ["#elif __has_include(<HIToolbox/HIServices.h>)",
                                "#include <HIToolbox/HIServices.h>"]
                    out += ["#else", "#include <ApplicationServices/ApplicationServices.h>",
                            "#endif"]
                else:
                    out += ["#else", "#include <CoreServices/CoreServices.h>", "#endif"]
        for kind, v in h.items:
            if kind == "include" and "else" in v:
                out += ["#if !defined(__has_include) || __has_include(<%s>)" % v["file"],
                        "#include <%s>" % v["file"], "#else"] + v["else"] + ["#endif"]
            elif kind == "include":
                out.append("#include <%s>" % v["file"])
        out += ["", "#ifdef __cplusplus", 'extern "C" {', "#endif", "",
                "#pragma options align=mac68k", ""]
        # The struct types first, so that the callbacks and the functions
        # can use them before the structs are complete.
        tags = {v["name"]: kind for kind, v in h.items if kind in ("struct", "union")}
        for name, kind in tags.items():
            out.append("typedef %s %s %s;" % (kind, name, name))
        out.append("")
        for kind, v in self.order(h):
            self.item(kind, v, out)
        out += ["#pragma options align=reset", "", "#ifdef __cplusplus", "}", "#endif", "",
                "#endif /* %s */" % guard(h.name), ""]
        return "\n".join(out)

    def order(self, h):
        """Return the items of the header H, each after the items that it needs."""
        local = {}
        for i, (kind, v) in enumerate(h.items):
            for n in self.names_of(kind, v):
                local.setdefault(n, i)
        done, out = set(), []

        def visit(i, stack):
            """Add item I to OUT after the items of this header that it needs."""
            if i in done or i in stack:
                return
            kind, v = h.items[i]
            stack.add(i)
            for n in sorted(self.needs_of(kind, v)):
                if n in local and local[n] != i:
                    visit(local[n], stack)
            stack.discard(i)
            done.add(i)
            out.append(h.items[i])

        for i in range(len(h.items)):
            visit(i, set())
        return out

    def names_of(self, kind, v):
        """Return the names that the item V declares."""
        names = {v.get("name")}
        if kind == "enum":
            names |= {x["name"] for x in v["values"]}
        if kind == "funptr":
            base = re.sub(r"(ProcPtr|UPP)$", "", v["name"])
            names |= {base + "UPP", base + "ProcPtr"}
        return names - {None}

    def needs_of(self, kind, v):
        """Return the names that the item V needs before it."""
        if kind == "enum":
            return set().union(*[words(x.get("value", "")) for x in v["values"]])
        if kind in ("typedef", "variable"):
            return words(v["type"]) - self.tags
        if kind == "include":
            return set()
        if kind == "define":
            return words(v.get("value", ""))
        if kind in ("struct", "union"):
            out = set()

            def walk(ms):
                """Add the names that the members MS need to OUT."""
                for m in ms:
                    t = m.get("type", "") + " " + m.get("lp64", "")
                    # A pointer to a struct needs only its typedef, which
                    # is first; the full type is for members by value.
                    if "*" in t:
                        out.update(words(t) - self.tags)
                    else:
                        out.update(words(t) | words(m.get("common", "")))
                    walk(m.get("struct") or [])
                    walk(m.get("union") or [])
            walk(v.get("members") or [])
            return out
        # A function that returns a struct by value comes after the struct:
        # C++ warns about a C function that returns an incomplete type.
        ret = v.get("return") or ""
        out = set()
        for a in v.get("args") or []:
            out |= words(a["type"])
        out -= self.tags
        return out | (words(ret) if "*" not in ret else words(ret) - self.tags)

    def umbrella(self, fw, names):
        """Return the text of the umbrella header of the framework FW."""
        out = [license_text(fw, "", any(h.imported for h in self.headers if h.framework == fw)),
               "#ifndef %s" % guard(fw), "#define %s" % guard(fw), ""]
        for n in DARWIN.get(fw, []) + names + HANDWRITTEN.get(fw, []):
            out.append("#include <%s/%s.h>" % (fw, n))
        out += ["", "#endif /* %s */" % guard(fw), ""]
        return "\n".join(out)

    def forward(self, fw, name):
        """Return the text of the header NAME, which includes the umbrella header.

        If a header of another framework has the same name (IconsCore.h
        moved from OSServices to LaunchServices in 10.5), the guard gets
        the name of the framework, so that the guard does not hide that
        header.
        """
        g = guard(name)
        if any(h.name == name and h.framework != fw for h in self.headers):
            g = guard(fw + "_" + name)
        return ("/*\n * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception\n *\n"
                " * Made by tools/gen-carbon.py of clang-retro/macosx-sdk. The\n"
                " * declarations of %s.h are in the other headers of %s.\n */\n"
                "#ifndef %s\n#define %s\n#include <%s/%s.h>\n#endif\n"
                % (name, fw, g, g, fw, fw))

    def write(self, root):
        """Write all headers into the frameworks folder ROOT."""
        byfw = collections.defaultdict(list)
        for h in self.headers:
            byfw[h.framework].append(h)
        n = 0
        for fw, hs in byfw.items():
            if UMBRELLA[fw] is None:
                hdir = os.path.join(root, "%s.framework" % fw, "Headers")
            else:
                hdir = os.path.join(root, "%s.framework" % UMBRELLA[fw], "Frameworks",
                                    "%s.framework" % fw, "Headers")
            os.makedirs(hdir, exist_ok=True)
            # Remove the headers of an earlier run, so that a header that
            # left the definitions also leaves the folder.
            for name in os.listdir(hdir):
                with open(os.path.join(hdir, name), encoding="latin-1") as f:
                    if "Made by tools/gen-carbon.py" in f.read(400):
                        os.remove(os.path.join(hdir, name))
            files = {h.name + ".h": self.header(h) for h in hs}
            # A framework with a header of its own name (SpeechSynthesis.h)
            # has no other umbrella header.
            files.setdefault(fw + ".h", self.umbrella(fw, [h.name for h in hs]))
            for name in FORWARD.get(fw, []):
                files.setdefault(name + ".h", self.forward(fw, name))
            for name, text in files.items():
                with open(os.path.join(hdir, name), "w") as f:
                    f.write(text)
                n += 1
        return n


    def size_test(self):
        """Return a C file that checks the size of each struct whose definition gives one."""
        out = ["/*", " * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception", " *",
               " * Made by tools/gen-carbon.py. It checks that the structs of the Carbon",
               " * headers have the size that the definitions give, which is the size",
               " * of the classic Mac OS structs (mac68k alignment). In 64-bit code it",
               " * checks the sizes of the 64-bit SDK of Mac OS X 10.6",
               " * (headers/carbon-lp64-sizes.txt).", " */",
               "#include <Carbon/Carbon.h>", "#include <QuickTime/QuickTime.h>", "",
               "#define CHECK(type, size) \\",
               "    typedef char check_##type[sizeof(type) == (size) ? 1 : -1]", ""]
        for h in self.headers:
            structs = [v for kind, v in h.items if kind in ("struct", "union") and v.get("members")]
            checks = ["CHECK(%s, %d);" % (v["name"], v["size"]) for v in structs if v.get("size")]
            checks64 = ["CHECK(%s, %s);" % (v["name"], self.lp64[v["name"]]) for v in structs
                        if self.lp64.get(v["name"], "-") not in ("-", "?")]
            # A release that does not have the framework does not include
            # the header. Then the test does not check its structs.
            if checks or checks64:
                out += ["#ifdef %s" % guard(h.name), "#if __LP64__"] + checks64
                out += ["#else"] + checks + ["#endif", "#endif"]
        out += ["", "int main(void) { return 0; }", ""]
        return "\n".join(out)


def main():
    """Make the headers into the folder that the command line names."""
    root = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "frameworks")
    gen = Generator()
    print("made %d Carbon headers" % gen.write(root))
    with open(os.path.join(HERE, "tests", "link", "carbonsizes.c"), "w") as f:
        f.write(gen.size_test())
    if gen.unexported:
        sys.exit("no release exports these names: " + " ".join(sorted(gen.unexported)))


if __name__ == "__main__":
    main()
