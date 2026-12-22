#!/usr/bin/env python3
"""Make the headers of a Mac OS X 10.6 sysroot correct for x86_64.

Usage: lp64-headers.py ROOT RELEASE

ROOT is a sysroot that build-sysroot.sh made for Mac OS X RELEASE
(10.6 or later). Its headers come from the 32-bit headers of this SDK. Mac OS X
10.6 is the first release whose frameworks have x86_64 libraries for
Carbon, Cocoa and the other frameworks. On x86_64 (LP64), the types of
these frameworks change (for example NSInteger is a long and CGFloat is
a double), and some APIs are not available.

The C library and kernel headers of the 10.6 sysroot (Libc-594 and
xnu-1456) are already correct for LP64. The script uses these LP64
changes of tools/macos11 (also used by make-macos11.py):

- darwin._pragmas: "#pragma pack(push, 2)" in place of the mac68k
  alignment in usr/include, because clang does not accept it on
  64-bit targets.
- frameworks.apply: the LP64 types of CoreFoundation, CoreGraphics,
  Foundation, AppKit, OpenGL and the other frameworks.

Then the script hides the 32-bit-only APIs on x86_64. An API is
32-bit only when the i386 export file of the release has its symbol,
but the x86_64 export file does not have it (the export files are
measured on the Mac OS X media, see docs/exports.md). The script puts
its one-line declaration (with or without "extern") in
"#if !__LP64__". The routine descriptor
functions (NewXxxUPP, DisposeXxxUPP and InvokeXxxUPP) are not in the
x86_64 libraries, because a UPP is the procedure pointer itself. On
x86_64 they become inline functions.

All changes keep the 32-bit meaning of the headers: each change is
under "#if __LP64__" or "#if !__LP64__", or uses a type that is the old
type on i386.
The script does not make the top-level framework links of macOS 11
(CoreGraphics.framework and others): on Mac OS X 10.6 these frameworks
are in ApplicationServices.framework.
"""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "macos11"))
import darwin  # noqa: E402
import frameworks  # noqa: E402

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exports  # noqa: E402

# Headers of Objective-C APIs that are not in the x86_64 libraries of
# Mac OS X 10.6 (frameworks.py has the others).
NOT_LP64_HEADERS = ("Message/NSMailDelivery.h",)
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IDENT_END = re.compile(r"(\w+)\s*$")
UPP_NAME = re.compile(r"^(New|Dispose|Invoke)\w+UPP$")
ATTR_END = re.compile(r"\s+[A-Z_0-9]+\s*$")


def symbols(path):
    """Return the set of the symbol names of all libraries in the export file PATH."""
    names = set()
    for lib in exports.read(path).values():
        names.update(lib.symbols)
    return names


def split_params(text):
    """Split the parameter list TEXT at the commas that are not in parentheses."""
    parts, depth, cur = [], 0, ""
    for ch in text:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        parts.append(cur.strip())
    return parts


def param_name(param):
    """Return the name of the parameter PARAM, or None when it has no name."""
    m = re.search(r"\(\s*\*\s*(\w+)\s*\)", param) if "(" in param else IDENT_END.search(param)
    if not m:
        return None
    name = m.group(1)
    # A parameter with only a type ("void", "long") has no name.
    rest = param[:m.start(1)].strip()
    if not rest or rest in ("const", "struct", "unsigned", "signed"):
        return None
    return name


# A one-line function prototype without "extern" at the start of a line.
PROTOTYPE = re.compile(r"(?!(?:typedef|static|return|struct|union|enum|if|while|for)\b)"
                       r"[A-Za-z_][\w ]*[\w*]\s*\**\s*\w+\s*\([^;{}]*\)[^;{}]*;\s*$")


def declared_name(line):
    """Return the name that the one-line extern declaration LINE declares.

    A one-line function prototype without "extern" (as in vDSP.h) is a
    declaration too.

    The function returns (name, open) where OPEN is the index of the
    "(" of a function declaration, or -1 for a data declaration. It
    returns (None, -1) when LINE is not a one-line extern declaration.
    """
    if line.startswith('extern "C"'):
        return None, -1
    if not line.startswith("extern ") and not PROTOTYPE.match(line):
        return None, -1
    if not line.rstrip().endswith(";"):
        return None, -1
    k = line.find("(")
    if k >= 0:
        head = line[:k].rstrip()
        m = IDENT_END.search(head)
        if not m or head.endswith("*"):
            return None, -1
        return m.group(1), k
    body = ATTR_END.sub("", line[:line.rfind(";")])
    body = re.sub(r"\[[^\]]*\]", "", body)
    m = IDENT_END.search(body)
    return (m.group(1), -1) if m else (None, -1)


def inline_upp(line, name, k):
    """Return an inline definition for the UPP function declaration LINE.

    NAME is the function name and K is the index of the "(" of its
    parameters. The function returns None when it cannot read the
    parameters.
    """
    ret = line[len("extern "):k].rstrip()
    ret = ret[:len(ret) - len(name)].rstrip()
    depth = 0
    for end in range(k, len(line)):
        if line[end] == "(":
            depth += 1
        elif line[end] == ")":
            depth -= 1
            if depth == 0:
                break
    params = split_params(line[k + 1:end])
    if not params or params == ["void"]:
        return None
    names = [param_name(p) for p in params]
    if None in names:
        return None
    if name.startswith("New"):
        body = "return (%s)%s;" % (ret, names[0])
    elif name.startswith("Dispose"):
        body = "(void)%s;" % names[0]
    else:
        call = "(*%s)(%s)" % (names[-1], ", ".join(names[:-1]))
        body = ("%s;" if ret == "void" else "return %s;") % call
    return "static __inline__ %s %s(%s) { %s }\n" % (ret, name, ", ".join(params), body)


def gate_32bit_only(root, gone):
    """Hide the declarations of the symbols in GONE on LP64.

    GONE is the set of the symbol names that the i386 libraries export,
    but the x86_64 libraries do not export. The function changes the
    framework headers under ROOT (see the module documentation).
    """
    for path in frameworks.header_files(root):
        lines = frameworks.read(path).splitlines(True)
        out, block = [], []
        changed = False

        def flush():
            """Put the gated lines of BLOCK in "#if !__LP64__"."""
            if block:
                out.append("#if !__LP64__\n")
                out.extend(block)
                out.append("#endif\n")
                del block[:]

        for line in lines:
            name, k = declared_name(line)
            if not name or "_" + name not in gone:
                flush()
                out.append(line)
                continue
            changed = True
            inline = inline_upp(line, name, k) if k >= 0 and UPP_NAME.match(name) else None
            if inline:
                flush()
                out.extend(["#if !__LP64__\n", line, "#else\n", inline, "#endif\n"])
            else:
                block.append(line if line.endswith("\n") else line + "\n")
        flush()
        if changed:
            frameworks.write(path, "".join(out))


def main():
    """Change the headers of the sysroot ROOT for LP64 (see the module documentation)."""
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    root, release = sys.argv[1], sys.argv[2]
    darwin._pragmas(root)
    frameworks.apply(root, top_level_links=False)
    for name in NOT_LP64_HEADERS:
        frameworks.wrap_not_lp64(root, name)
    exp = os.path.join(REPO, "exports", release)
    # From 10.14 there are no i386 libraries. The names that only the i386
    # libraries of 10.13 export are hidden on LP64, as in Apple's headers.
    i386 = os.path.join(exp, "i386.exports")
    if not os.path.exists(i386):
        i386 = os.path.join(REPO, "exports", "10.13", "i386.exports")
    gate_32bit_only(root, symbols(i386) - symbols(os.path.join(exp, "x86_64.exports")))


if __name__ == "__main__":
    main()
