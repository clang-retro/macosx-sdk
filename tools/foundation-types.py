#!/usr/bin/env python3
"""Give the Foundation headers of a sysroot the type names of Apple's 10.5 headers.

Usage: foundation-types.py ROOT

ROOT is a sysroot that build-sysroot.sh made for Mac OS X 10.5 or later.
The Foundation headers of this SDK use the type names of Mac OS X 10.4:
int, unsigned and float, and "typedef enum { ... } Name;". In Mac OS X
10.5, Apple changed the Foundation headers:

- The methods and functions that took an int, an unsigned or a float
  take an NSInteger, an NSUInteger or a CGFloat.
- Each enumeration type is an NSInteger or an NSUInteger: the header
  has "enum { ... };" and then "typedef NSUInteger Name;".

On 32-bit processors (ppc and i386) the new names are the old types,
thus the change does not change the 32-bit meaning of the headers. The
script uses the type pass of tools/macos11/frameworks.py. It runs
before lp64-headers.py, which then finds no "typedef enum" to change in
Foundation.
"""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "macos11"))
import frameworks  # noqa: E402

# Enumeration types that stay enumeration types in Apple's headers.
KEEP_ENUMS = {"NSRectEdge"}

# Enumeration types that are NSInteger, but have no negative value.
SIGNED_ENUMS = {"NSXMLParserError"}


def apple_enum(m):
    """Return the text of the enumeration typedef M in the style of Apple's 10.5 headers.

    The type is NSInteger when a value is negative, else NSUInteger.
    """
    tag, body, name = m.group(1), m.group(2), m.group(3)
    if name in KEEP_ENUMS:
        return m.group(0)
    values = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    signed = re.search(r"=\s*-|\(\s*-", values) is not None or name in SIGNED_ENUMS
    base = "NSInteger" if signed else "NSUInteger"
    head = "enum %s {" % tag if tag and tag != name else "enum {"
    return "%s%s};\ntypedef %s %s;" % (head, body, base, name)


def fix_enums(text):
    """Change each "typedef enum" of TEXT to an enum and an NSInteger or NSUInteger typedef."""
    regions = frameworks.code_regions(text)
    out = []
    last = 0
    # An enumeration can have preprocessor lines in its body, thus the
    # search is on all of the text, and only its start must be code.
    for m in frameworks.ENUM_TYPEDEF.finditer(text):
        if not any(a <= m.start() < b for a, b in regions):
            continue
        out.append(text[last:m.start()])
        out.append(apple_enum(m))
        last = m.end()
    out.append(text[last:])
    return "".join(out)


def main():
    """Change the Foundation headers under the sysroot of the command line."""
    root = sys.argv[1]
    top = os.path.join(frameworks.FW, "Foundation.framework")
    for path in frameworks.header_files(root, top):
        if os.path.basename(path) in frameworks.OBJC_SKIP_FILES:
            continue
        text = frameworks.read(path)
        new = fix_enums(frameworks.fix_objc_types(text))
        if new != text:
            frameworks.write(path, new)
    # CGFloat comes from CoreGraphics, as in Apple's 10.5 NSGeometry.h.
    frameworks.edit(root, "Foundation/NSGeometry.h", [
        (r"^#import <Foundation/NSValue.h>\n",
         "#import <Foundation/NSValue.h>\n"
         "#include <ApplicationServices/../Frameworks/CoreGraphics.framework/Headers/CGBase.h>\n"),
    ])


if __name__ == "__main__":
    main()
