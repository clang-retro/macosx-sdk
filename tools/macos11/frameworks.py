"""Change the framework headers of the sysroot for LP64 (x86_64 and arm64).

The headers of the macosx10.5 sysroot are for 32-bit processors. On
64-bit macOS (LP64), Apple changed some types and some rules:

- The compiler does not accept "#pragma options align=mac68k" on these
  targets. Apple's 64-bit headers use "#pragma pack(push, 2)" and
  "#pragma pack(pop)" in its place.
- NSInteger and NSUInteger are long and unsigned long. CGFloat is
  double. NSPoint, NSSize and NSRect are CGPoint, CGSize and CGRect.
- CFIndex is a signed long, and CFTypeID, CFOptionFlags and CFHashCode
  are unsigned long.
- The Objective-C methods and functions of AppKit and Foundation that
  took an int, an unsigned or a float take an NSInteger, an NSUInteger
  or a CGFloat. The enumeration types are NSInteger or NSUInteger.
- The CoreGraphics functions take CGFloat values.
- GLint, GLuint, GLenum, GLsizei and GLbitfield are int types, and CGL
  takes GLint values where the 32-bit headers have long.
- NS_DURING and NS_HANDLER are @try and @catch.
- Some 32-bit APIs (Display PostScript, QuickTime movies) are not
  available.

apply(root) does these changes on the copied headers under
root/System/Library/Frameworks. All changes are regular expression
edits on the text, and they keep the 32-bit meaning of the headers:
each new type is the old type when __LP64__ is not set. apply() must
run one time on a new copy of the headers.
"""
import os
import re

FW = os.path.join("System", "Library", "Frameworks")


def read(path):
    """Return the text of PATH."""
    with open(path, encoding="utf-8", errors="surrogateescape") as f:
        return f.read()


def write(path, text):
    """Write TEXT to PATH."""
    with open(path, "w", encoding="utf-8", errors="surrogateescape") as f:
        f.write(text)


def header_files(root, top=FW):
    """Yield the path of each header file (not each link) under root/TOP."""
    for d, dirs, names in os.walk(os.path.join(root, top)):
        dirs[:] = [x for x in dirs if not os.path.islink(os.path.join(d, x))]
        for n in names:
            p = os.path.join(d, n)
            if n.endswith(".h") and not os.path.islink(p):
                yield p


def framework_header(root, name):
    """Return the path of the header NAME ("AppKit/NSView.h") under root.

    The function finds the framework also when it is a subframework (for
    example CarbonCore in CoreServices).
    """
    fw, rest = name.split("/", 1)
    base = os.path.join(root, FW)
    direct = os.path.join(base, fw + ".framework", "Headers", rest)
    if os.path.exists(direct):
        return direct
    for d, dirs, _ in os.walk(base):
        if fw + ".framework" in dirs:
            p = os.path.join(d, fw + ".framework", "Headers", rest)
            if os.path.exists(p):
                return p
    raise FileNotFoundError(name)


def sub(text, pattern, repl, path, count=0, flags=re.M):
    """Replace PATTERN with REPL in TEXT; stop with an error if there is no match."""
    new, n = re.subn(pattern, repl, text, count=count, flags=flags)
    if n == 0:
        raise RuntimeError("frameworks.py: no match for %r in %s" % (pattern, path))
    return new


def edit(root, name, pairs):
    """Do the (pattern, replacement) PAIRS on the framework header NAME."""
    path = framework_header(root, name)
    text = read(path)
    for pattern, repl in pairs:
        text = sub(text, pattern, repl, path)
    write(path, text)


# ---------------------------------------------------------------------------
# Alignment pragmas.

ALIGN_MAC68K = "#if __LP64__\n#pragma pack(push, 2)\n#else\n#pragma options align=mac68k\n#endif"
ALIGN_RESET = "#if __LP64__\n#pragma pack(pop)\n#else\n#pragma options align=reset\n#endif"


def fix_pragmas(text):
    """Change the mac68k and reset alignment pragmas to pack pragmas on LP64.

    The "power" pragma stays: the compiler accepts it on all targets, and
    "#pragma pack(pop)" removes it from the same stack.
    """
    text = re.sub(r"^[ \t]*#[ \t]*pragma[ \t]+options[ \t]+align[ \t]*=[ \t]*mac68k[ \t]*$",
                  ALIGN_MAC68K, text, flags=re.M)
    text = re.sub(r"^[ \t]*#[ \t]*pragma[ \t]+options[ \t]+align[ \t]*=[ \t]*reset[ \t]*$",
                  ALIGN_RESET, text, flags=re.M)
    return text


# ---------------------------------------------------------------------------
# Base types.

def fix_base_types(root):
    """Make the base types of CoreFoundation, CoreGraphics and Foundation LP64 types."""
    # The CFBase.h of CF-550 and later (Mac OS X 10.6 and later) has the
    # LP64 types already. Do not change it.
    if "typedef unsigned long CFTypeID;" not in read(framework_header(root, "CoreFoundation/CFBase.h")):
        fix_cf_base_types(root)
    fix_cg_base_types(root)


def fix_cf_base_types(root):
    """Make the base types of a CF-368 CFBase.h LP64 types."""
    edit(root, "CoreFoundation/CFBase.h", [
        (r"^#if defined\(__ppc64__\)\ntypedef UInt32 CFTypeID;\ntypedef UInt64 CFOptionFlags;\n"
         r"typedef UInt32 CFHashCode;\ntypedef SInt64 CFIndex;\n#else",
         "#if __LP64__\n"
         "/* On LP64 these types are long types, as in Apple's 64-bit headers. */\n"
         "typedef unsigned long CFTypeID;\ntypedef unsigned long CFOptionFlags;\n"
         "typedef unsigned long CFHashCode;\ntypedef signed long CFIndex;\n#else"),
    ])
    edit(root, "CoreFoundation/CFBase.h", [
        (r"^    typedef unsigned long           UInt32;\n    typedef signed long             SInt32;\n",
         "#if __LP64__\n"
         "    typedef unsigned int            UInt32;\n    typedef signed int              SInt32;\n"
         "#else\n"
         "    typedef unsigned long           UInt32;\n    typedef signed long             SInt32;\n"
         "#endif\n"),
    ])


def fix_cg_base_types(root):
    """Make CGFloat a double type on LP64."""
    edit(root, "CoreGraphics/CGBase.h", [
        (r"^typedef float CGFloat;\n#define CGFLOAT_DEFINED 1\n#define CGFLOAT_IS_DOUBLE 0\n"
         r"#define CGFLOAT_MIN FLT_MIN\n#define CGFLOAT_MAX FLT_MAX\n",
         "#if __LP64__\n"
         "/* On LP64 a coordinate is a double. */\n"
         "typedef double CGFloat;\n#define CGFLOAT_IS_DOUBLE 1\n"
         "#define CGFLOAT_MIN DBL_MIN\n#define CGFLOAT_MAX DBL_MAX\n"
         "#else\n"
         "typedef float CGFloat;\n#define CGFLOAT_IS_DOUBLE 0\n"
         "#define CGFLOAT_MIN FLT_MIN\n#define CGFLOAT_MAX FLT_MAX\n"
         "#endif\n#define CGFLOAT_DEFINED 1\n"),
    ])


# ---------------------------------------------------------------------------
# Frameworks that are top-level frameworks on macOS 11.

# On macOS 11 these frameworks are in /System/Library/Frameworks; on Mac
# OS X 10.5 they are subframeworks of ApplicationServices.
TOP_LEVEL = (("ApplicationServices", "CoreGraphics"),
             ("ApplicationServices", "CoreText"),
             ("ApplicationServices", "ImageIO"),
             ("ApplicationServices", "ColorSync"),
             ("CoreServices", "CFNetwork"))


def fix_sibling_includes(root):
    """Let the top-level links of TOP_LEVEL include the other subframeworks.

    CoreText and ColorSync, through their top-level links, include
    ATS, QD and the other subframeworks of ApplicationServices. The
    compiler finds a subframework only from its umbrella, thus these
    includes change to a path through the umbrella, as the Foundation
    headers do for CoreGraphics.
    """
    linked = {sub for _, sub in TOP_LEVEL}
    for umbrella in sorted({u for u, _ in TOP_LEVEL}):
        top = os.path.join(FW, umbrella + ".framework", "Versions", "A", "Frameworks")
        if not os.path.isdir(os.path.join(root, top)):
            continue
        subs = [n[:-len(".framework")] for n in os.listdir(os.path.join(root, top))
                if n.endswith(".framework") and n[:-len(".framework")] not in linked]
        if not subs:
            continue
        pattern = re.compile(r"^(#\s*(?:include|import)\s*<)(%s)/" % "|".join(map(re.escape, subs)),
                             re.M)
        repl = r"\1%s/../Frameworks/\2.framework/Headers/" % umbrella
        for path in header_files(root, top):
            text = read(path)
            new = pattern.sub(repl, text)
            if new != text:
                write(path, new)


def link_subframeworks(root):
    """Make top-level links to the subframeworks in TOP_LEVEL."""
    base = os.path.join(root, FW)
    for umbrella, sub_ in TOP_LEVEL:
        link = os.path.join(base, sub_ + ".framework")
        target = os.path.join(umbrella + ".framework", "Versions", "A",
                              "Frameworks", sub_ + ".framework")
        if os.path.isdir(os.path.join(base, target)) and not os.path.lexists(link):
            os.symlink(target, link)


# ---------------------------------------------------------------------------
# The int, unsigned and float types of the Objective-C frameworks.

# The frameworks whose methods and functions take NSInteger, NSUInteger and
# CGFloat on LP64 where the 32-bit headers have int, unsigned and float.
OBJC_FRAMEWORKS = ("AppKit", "Foundation", "CoreData", "ScreenSaver")

# Headers that the pass does not change: their types have a fixed size.
# Display PostScript (psops.h and dpsOpenStep.h) is only on 32-bit
# processors, thus its types do not change.
OBJC_SKIP_FILES = ("NSByteOrder.h", "psops.h", "dpsOpenStep.h")

# A name that tells that the type is the C type itself: intValue,
# setIntValue:, numberWithInt:, floatValue, setFloat:forKey: and so on.
INT_NAME = re.compile(r"(?:^|[a-z0-9_])Int(?![a-z])|^int(?![a-z])")
FLOAT_NAME = re.compile(r"(?:^|[a-z0-9_])Float(?![a-z])|^float(?![a-z])")

# Names (method keywords, functions, typedefs, fields) whose int or
# unsigned type stays the same on LP64, as in Apple's 64-bit headers.
KEEP_INT = {
    "NSApplicationMain", "argc", "NSInteger", "NSUInteger", "NSGlyph",
    "NSWindowDepth", "NSFontFamilyClass", "NSSwappedFloat",
    "processIdentifier", "terminationStatus", "fileDescriptor",
    "initWithFileDescriptor", "protocolFamily", "socketType", "protocol",
    "initWithProtocolFamily", "systemVersion", "machPort",
    "initWithMachPort", "portWithMachPort", "NSSocketNativeHandle",
    "initRemoteWithProtocolFamily", "serializeInts", "deserializeInts",
    "port", "scriptErrorNumber", "setScriptErrorNumber", "NSRecordAllocationEvent",
}

# Names that have "Int" in them, but whose types change all the same.
CHANGE_INT = {"intAttribute", "setIntAttribute", "deserializeIntAtIndex",
              "deserializeIntAtCursor"}

# Names whose float type stays float on LP64.
KEEP_FLOAT = {
    "CGFloat", "NSAnimationProgress", "pressure", "tangentialPressure",
    "rotation", "volume", "setVolume", "rate", "setRate",
    "hyphenationFactor", "setHyphenationFactor",
    "hyphenationFactorForGlyphAtIndex", "tighteningFactorForTruncation",
    "setTighteningFactorForTruncation", "factor", "frameRate",
    "setFrameRate", "currentValue", "animation", "migrationProgress",
    "setPeriodicDelay", "getPeriodicDelay", "interval",
}

# Headers of APIs that are not on LP64 (Display PostScript, QuickTime
# movies, QuickDraw views). On LP64 they declare nothing.
NOT_LP64_HEADERS = (
    "AppKit/psops.h", "AppKit/dpsOpenStep.h", "AppKit/NSMovie.h",
    "AppKit/NSMovieView.h", "AppKit/NSQuickDrawView.h",
    "AppKit/NSSimpleHorizontalTypesetter.h",
)

TYPE_TOKEN = re.compile(
    r"\b(?:(unsigned|signed|long|short)\s+)?(int)\b"
    r"|\b(unsigned)\b(?!\s+(?:char|short|long|int)\b)"
    r"|\b(float)\b")
IDENT = re.compile(r"[A-Za-z_]\w*")


def code_regions(text):
    """Return a list of (start, end) of the text that the type pass changes.

    The list leaves out comments, preprocessor lines, strings and the
    bodies of inline functions.
    """
    regions = []
    i, start, n = 0, 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith("/*", i) or text.startswith("//", i):
            regions.append((start, i))
            end = text.find("*/", i + 2) + 2 if text[i + 1] == "*" else text.find("\n", i)
            i = start = (end if end > 1 else n)
        elif c == "#" and text[text.rfind("\n", 0, i) + 1:i].strip() == "":
            regions.append((start, i))
            j = i
            while True:
                j = text.find("\n", j)
                if j < 0 or text[j - 1] != "\\":
                    break
                j += 1
            i = start = (j if j >= 0 else n)
        elif c == '"':
            regions.append((start, i))
            m = re.compile(r'"(?:[^"\\\n]|\\.)*"').match(text, i)
            i = start = (m.end() if m else i + 1)
        elif c == "{" and re.search(r"\)\s*$", text[max(0, i - 200):i]):
            # The body of a function: go to its matching brace.
            regions.append((start, i))
            depth = 0
            while i < n:
                if text[i] == "{":
                    depth += 1
                elif text[i] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                i += 1
            i = start = i + 1
        else:
            i += 1
    regions.append((start, n))
    return [r for r in regions if r[1] > r[0]]


def context_name(text, start, end):
    """Return the name that the type at START..END is for.

    For a parameter of a method it is the keyword before the colon; for
    the return type of a method it is the first keyword of the method;
    for a parameter of a function it is the function; else it is the
    next name after the type (a function, a typedef, a field or a
    variable).
    """
    depth = 0
    i = start - 1
    while i >= 0:
        c = text[i]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                break
            depth -= 1
        elif c in ";{}" or (c == "\n" and text[i + 1:i + 2] in "-+"):
            i = -1
            break
        i -= 1
    if i >= 0:
        before = text[:i].rstrip()
        if before.endswith(":"):
            m = re.search(r"(\w*)\s*:$", before)
            return m.group(1)
        if re.search(r"(?:^|\n)\s*[-+]$", before):
            close = text.find(")", end)
            m = IDENT.match(text, close + 1) or IDENT.search(text, close + 1)
            return m.group(0) if m else ""
        m = re.search(r"(\w+)$", before)
        if m:
            return m.group(1)
        return ""
    m = re.compile(r"[\s*]*(?:const\b[\s*]*)*\(?\s*\*?\s*([A-Za-z_]\w*)").match(text, end)
    return m.group(1) if m else ""


def lp64_type(text, m):
    """Return the LP64 text for the type token M in TEXT."""
    after = text[m.end():m.end() + 80]
    if re.match(r"\s*\w+\s*:\s*\d", after):
        return m.group(0)  # a bit field: it keeps its type
    name = context_name(text, m.start(), m.end())
    if m.group(4):
        if name in KEEP_FLOAT or FLOAT_NAME.search(name):
            return m.group(0)
        return "CGFloat"
    if name in KEEP_INT or (INT_NAME.search(name) and name not in CHANGE_INT):
        return m.group(0)
    if m.group(1) in ("long", "short"):
        return m.group(0)
    if m.group(1) == "unsigned" or m.group(3):
        return "NSUInteger"
    return "NSInteger"


def fix_objc_types(text):
    """Change int, unsigned and float to NSInteger, NSUInteger and CGFloat.

    Apple did this change in the headers of Mac OS X 10.5 so that the
    same methods take 64-bit values on LP64. On 32-bit processors the
    new types are the old types, so the 32-bit meaning stays.
    """
    out = []
    last = 0
    for a, b in code_regions(text):
        for m in TYPE_TOKEN.finditer(text, a, b):
            out.append(text[last:m.start()])
            out.append(lp64_type(text, m))
            last = m.end()
    out.append(text[last:])
    return "".join(out)


ENUM_TYPEDEF = re.compile(
    r"\btypedef\s+enum\s*(\w+)?\s*\{([^{}]*)\}\s*(\w+)\s*;")


def lp64_enum(m):
    """Return the text for the enumeration typedef M.

    On LP64 the type of the enumeration is NSInteger or NSUInteger, as in
    Apple's headers, so that it has the size of the method arguments.
    NSInteger is for an enumeration with a negative value.
    """
    tag, body, name = m.group(1), m.group(2), m.group(3)
    values = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    signed = re.search(r"=\s*-|\(\s*-", values) is not None
    lp64 = "NSInteger" if signed else "NSUInteger"
    if tag and tag != name:
        return ("enum %s {%s};\n#if __LP64__\ntypedef %s %s;\n#else\n"
                "typedef enum %s %s;\n#endif" % (tag, body, lp64, name, tag, name))
    return ("#if __LP64__\nenum {%s};\ntypedef %s %s;\n#else\n"
            "typedef enum {%s} %s;\n#endif" % (body, lp64, name, body, name))


def fix_objc_enums(text):
    """Make the enumeration typedefs NSInteger or NSUInteger types on LP64."""
    out = []
    last = 0
    for a, b in code_regions(text):
        for m in ENUM_TYPEDEF.finditer(text, a, b):
            out.append(text[last:m.start()])
            out.append(lp64_enum(m))
            last = m.end()
    out.append(text[last:])
    return "".join(out)


def fix_all_bits_masks(root):
    """Make the masks with all bits set NSUIntegerMax, as in Apple's 64-bit headers."""
    edit(root, "AppKit/NSEvent.h", [
        (r"\bNSAnyEventMask = 0xffffffffU\b", "NSAnyEventMask = NSUIntegerMax")])
    edit(root, "AppKit/NSDragging.h", [
        (r"\bNSDragOperationEvery = 0xffffffffU\b",
         "NSDragOperationEvery = NSUIntegerMax")])


def wrap_not_lp64(root, name):
    """Put all of the header NAME in "#if !__LP64__"."""
    path = framework_header(root, name)
    text = read(path)
    write(path, "/* clang-retro macosx-sdk: this API is not on LP64. */\n"
                "#if !__LP64__\n" + text + "\n#endif /* !__LP64__ */\n")


def fix_foundation(root):
    """Make the base types and constants of Foundation LP64 types."""
    edit(root, "Foundation/NSObjCRuntime.h", [
        (r"^typedef int NSInteger;\ntypedef unsigned int NSUInteger;\n"
         r"#define NSINTEGER_DEFINED 1\n#define NSIntegerMax INT_MAX\n"
         r"#define NSIntegerMin INT_MIN\n#define NSUIntegerMax UINT_MAX\n",
         "#if __LP64__ || NS_BUILD_32_LIKE_64\n"
         "typedef long NSInteger;\ntypedef unsigned long NSUInteger;\n"
         "#define NSIntegerMax LONG_MAX\n#define NSIntegerMin LONG_MIN\n"
         "#define NSUIntegerMax ULONG_MAX\n"
         "#else\n"
         "typedef int NSInteger;\ntypedef unsigned int NSUInteger;\n"
         "#define NSIntegerMax INT_MAX\n#define NSIntegerMin INT_MIN\n"
         "#define NSUIntegerMax UINT_MAX\n"
         "#endif\n#define NSINTEGER_DEFINED 1\n"),
    ])
    # A long has 64 bits on LP64: the "Long" swaps swap 8 bytes, and a
    # swapped float has the 32 bits of an unsigned int.
    edit(root, "Foundation/NSByteOrder.h", [
        (r"(unsigned long (NSSwap\w*Long\w*)\(unsigned long (\w+)\) \{ return )"
         r"CFSwapInt32(\w*)\(\3\); \}",
         r"\1sizeof(unsigned long) == 8 ? CFSwapInt64\4(\3) : CFSwapInt32\4(\3); }"),
        (r"^typedef struct \{ unsigned long v; \} NSSwappedFloat;",
         "#if __LP64__\ntypedef struct { unsigned int v; } NSSwappedFloat;\n"
         "#else\n\\g<0>\n#endif"),
        (r"x\.v = NSSwapLong\(x\.v\)",
         "x.v = (__typeof__(x.v))NSSwapInt((unsigned int)x.v)"),
    ])
    # The Objective-C 2 runtime has no handler records: NS_DURING and
    # NS_HANDLER are @try and @catch, as in Apple's 64-bit headers.
    edit(root, "Foundation/NSException.h", [
        (r"^/\* The handler record that NS_DURING puts on the stack\. \*/\n",
         "#if __OBJC2__\n"
         "#define NS_DURING @try {\n"
         "#define NS_HANDLER } @catch (NSException *localException) {\n"
         "#define NS_ENDHANDLER }\n"
         "#define NS_VALUERETURN(v, t) return (v)\n"
         "#define NS_VOIDRETURN return\n"
         "#else\n\\g<0>"),
        (r"^(#define NS_VOIDRETURN \\\n[^\n]*\n)", "\\1#endif /* __OBJC2__ */\n"),
    ])
    edit(root, "Foundation/NSCalendar.h", [
        (r"NSUndefinedDateComponent = 0x7fffffff",
         "NSUndefinedDateComponent = NSIntegerMax"),
    ])
    # CoreGraphics is a subframework of ApplicationServices on Mac OS X
    # 10.6, thus the include goes through ApplicationServices, as in
    # Apple's headers. This path is also correct on macOS 11.
    edit(root, "Foundation/NSGeometry.h", [
        (r"^#import <Foundation/NSValue.h>\n",
         "#import <Foundation/NSValue.h>\n"
         "#include <ApplicationServices/../Frameworks/CoreGraphics.framework/Headers/CGBase.h>\n"
         "#include <ApplicationServices/../Frameworks/CoreGraphics.framework/Headers/CGGeometry.h>\n"),
        (r"^typedef struct _NS(Point|Size|Rect) \{[^{}]*\} NS\1;\n",
         "#if __LP64__ || NS_BUILD_32_LIKE_64\n"
         "/* On LP64 the Foundation type is the CoreGraphics type. */\n"
         r"typedef CG\1 NS\1;\n#else\n\g<0>#endif\n"),
        (r"^(typedef NSRect \*NSRectArray;\n)",
         r"\1\n#if __LP64__ || NS_BUILD_32_LIKE_64\n"
         "#define NSGEOMETRY_TYPES_SAME_AS_CGGEOMETRY_TYPES 1\n#endif\n"),
    ])


def objc_header_files(root):
    """Yield the headers of OBJC_FRAMEWORKS under ROOT."""
    for fw in OBJC_FRAMEWORKS:
        for path in header_files(root, os.path.join(FW, fw + ".framework")):
            if os.path.basename(path) not in OBJC_SKIP_FILES:
                yield path


def replace_in_code(text, pattern, repl):
    """Replace PATTERN with REPL in TEXT, but not in comments and preprocessor lines."""
    rx = re.compile(pattern)
    out = []
    last = 0
    for a, b in code_regions(text):
        for m in rx.finditer(text, a, b):
            out.append(text[last:m.start()])
            out.append(m.expand(repl))
            last = m.end()
    out.append(text[last:])
    return "".join(out)


def edit_in_code(root, name, pattern, repl):
    """Replace PATTERN with REPL in the code of the framework header NAME."""
    path = framework_header(root, name)
    write(path, replace_in_code(read(path), pattern, repl))


# ---------------------------------------------------------------------------
# CoreGraphics and the other parts of ApplicationServices.

# The CoreGraphics headers whose float values stay float on LP64: gamma
# values, palette colors, fade values and event latencies.
CG_KEEP_FLOAT = ("CGBase.h", "CGDirectDisplay.h", "CGDirectPalette.h",
                 "CGDisplayFade.h", "CGEventTypes.h")


def fix_coregraphics(root):
    """Change float to CGFloat in the CoreGraphics functions and types.

    On LP64 the coordinates, the color components and the other values
    of CoreGraphics are CGFloat (double) values.
    """
    cg = os.path.dirname(framework_header(root, "CoreGraphics/CGBase.h"))
    for n in sorted(os.listdir(cg)):
        if n.endswith(".h") and n not in CG_KEEP_FLOAT:
            p = os.path.join(cg, n)
            write(p, replace_in_code(read(p), r"\bfloat\b", "CGFloat"))
    edit_in_code(root, "HIServices/HIShape.h",
                 r"\bfloat (inD[XY])\b", r"CGFloat \1")


# ---------------------------------------------------------------------------
# OpenGL.

GLTYPES_HEAD = """/*
 * gltypes.h: the base types of OpenGL.
 * Part of clang-retro macosx-sdk. tools/macos11/frameworks.py made this
 * file from the types of gl.h.
 *
 * On Mac OS X 10.4 and 10.5 for 32-bit processors, some of these types
 * are long types. On LP64 they are int types (32 bits), as the OpenGL
 * specification and Apple's 64-bit headers give. GLintptr and
 * GLsizeiptr have the size of a pointer.
 */
#ifndef __gltypes_h_
#define __gltypes_h_

"""


def fix_opengl(root):
    """Make the OpenGL, CGL and AGL types 32-bit int types on LP64.

    The function moves the base types of gl.h to a new header
    OpenGL/gltypes.h (as on macOS 11), where GLenum, GLbitfield, GLint,
    GLsizei and GLuint are int types on LP64. The long values of CGL and
    AGL become GLint and GLuint values.
    """
    gl = framework_header(root, "OpenGL/gl.h")
    text = read(gl)
    m = re.search(r"^typedef unsigned long GLenum;\n(?:typedef [^\n]*\n)*", text, re.M)
    if not m:
        raise RuntimeError("frameworks.py: no types in %s" % gl)
    block = m.group(0)
    lp64 = re.sub(r"^(typedef (?:unsigned )?)long (GL(?!intptr|sizeiptr)\w+;)",
                  r"\1int \2", block, flags=re.M)
    write(os.path.join(os.path.dirname(gl), "gltypes.h"),
          GLTYPES_HEAD + "#if __LP64__\n" + lp64 + "#else\n" + block
          + "#endif\n\n#endif\n")
    write(gl, text[:m.start()] + "#include <OpenGL/gltypes.h>\n" + text[m.end():])
    edit(root, "OpenGL/OpenGL.h", [
        (r"^#include <OpenGL/CGLTypes.h>\n",
         "#include <OpenGL/CGLTypes.h>\n#include <OpenGL/gltypes.h>\n"),
    ])
    for name in ("OpenGL/OpenGL.h", "AGL/agl.h"):
        edit_in_code(root, name, r"\bunsigned long\b", "GLuint")
        edit_in_code(root, name, r"\blong\b", "GLint")


SUBSCRIPTING = {
    "Foundation/NSArray.h": (
        "NSMutableArray (NSMutableArrayCreation)",
        "@interface NSArray (NSSubscripting)\n"
        "- (id)objectAtIndexedSubscript:(NSUInteger)idx;\n"
        "@end\n\n"
        "@interface NSMutableArray (NSSubscripting)\n"
        "- (void)setObject:(id)obj atIndexedSubscript:(NSUInteger)idx;\n"
        "@end\n"),
    "Foundation/NSDictionary.h": (
        "NSMutableDictionary (NSMutableDictionaryCreation)",
        "@interface NSDictionary (NSSubscripting)\n"
        "- (id)objectForKeyedSubscript:(id)key;\n"
        "@end\n\n"
        "@interface NSMutableDictionary (NSSubscripting)\n"
        "- (void)setObject:(id)obj forKeyedSubscript:(id <NSCopying>)key;\n"
        "@end\n"),
}


def fix_subscripting(root):
    """Declare the subscript methods of NSArray and NSDictionary.

    Mac OS X 10.8 added them, and the compiler calls them for a[i] and
    d[k]. The declarations go after the last category of each header.
    """
    for name, (last, decls) in SUBSCRIPTING.items():
        edit(root, name, [
            (r"(^@interface %s\n[\s\S]*?^@end\n)" % re.escape(last),
             "\\1\n/* clang-retro macosx-sdk: the subscript methods of Mac OS X 10.8. */\n"
             + decls.replace("\\", "\\\\")),
        ])


def apply(root, top_level_links=True):
    """Change the framework headers under ROOT for LP64 (see the module documentation).

    When TOP_LEVEL_LINKS is true, the function also makes the top-level
    links of macOS 11 to the subframeworks in TOP_LEVEL.
    """
    for path in header_files(root):
        text = read(path)
        new = fix_pragmas(text)
        if new != text:
            write(path, new)
    fix_base_types(root)
    if top_level_links:
        link_subframeworks(root)
        fix_sibling_includes(root)
    for name in NOT_LP64_HEADERS:
        wrap_not_lp64(root, name)
    for path in objc_header_files(root):
        text = read(path)
        new = fix_objc_enums(fix_objc_types(text))
        if new != text:
            write(path, new)
    fix_foundation(root)
    fix_subscripting(root)
    fix_all_bits_masks(root)
    fix_coregraphics(root)
    fix_opengl(root)
