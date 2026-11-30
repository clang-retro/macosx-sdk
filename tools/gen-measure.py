#!/usr/bin/env python3
"""Write a program that compares the Objective-C classes of the headers
with the classes of a real Mac OS X system.

    gen-measure.py SYSROOT RELEASE OUT.m

The script finds the umbrella header of each framework in SYSROOT that
declares Objective-C classes. It preprocesses them for RELEASE with
clang (CLANG, default: clang on PATH) and collects each class that the
headers define. The program that it writes imports the same umbrella
headers and prints one line for each class:

    OK      NSView 80
    DIFF    NSView header 80 system 84 super NSResponder
    IVAR    NSView 4 _frame {_NSRect=...}
    ABSENT  NSGradient

For a DIFF line, the program also prints the instance variables of the
system class (offset, name and type code). The program reads only the
class structures of the Objective-C runtime. It prints numbers, names
and type codes, and nothing else of the system.

The script prints the -framework flags for the link on standard output.
"""
import os
import re
import subprocess
import sys

# These frameworks have classes, but the program does not load them:
# they are plug-in interfaces that need a host application.
SKIP = {"InstantMessage", "Message", "AppleScriptKit", "InputMethodKit"}

HEAD = """/* measure.m: made by tools/gen-measure.py. Do not edit.
 * Compares the instance sizes of the classes of the headers of this SDK
 * with the instance sizes of the classes of the running system. */
%(imports)s#include <objc/objc-runtime.h>
#include <stdio.h>
#include <string.h>

static int diffs, absent, same;

/* ivars: print the instance variables of the system class cls. */
static void ivars(struct objc_class *cls)
{
  struct objc_ivar_list *list = cls->ivars;
  int i;

  if (list == NULL)
    return;
  for (i = 0; i < list->ivar_count; i++)
    printf("IVAR    %%s %%d %%s %%s\\n", cls->name, list->ivar_list[i].ivar_offset,
           list->ivar_list[i].ivar_name, list->ivar_list[i].ivar_type);
}

/* check: print the result for one class. name is the class name and
   header is the instance size that the header gives. */
static void check(const char *name, long header)
{
  struct objc_class *cls = (struct objc_class *)objc_getClass(name);

  if (cls == NULL) {
    printf("ABSENT  %%s\\n", name);
    absent++;
    return;
  }
  if (cls->instance_size == header) {
    same++;
    return;
  }
  printf("DIFF    %%s header %%ld system %%ld super %%s\\n", name, header,
         cls->instance_size, cls->super_class ? cls->super_class->name : "-");
  ivars(cls);
  diffs++;
}

#define CHECK(cls) \\
  { struct cls##_ivars { @defs(cls); }; check(#cls, (long)sizeof(struct cls##_ivars)); }

/* main: check each class and return the number of differences. */
int main(void)
{
  id pool = [[NSAutoreleasePool alloc] init];

"""

TAIL = """  printf("%d same, %d differences, %d absent\\n", same, diffs, absent);
  [pool release];
  return diffs != 0;
}
"""


def umbrellas(sysroot):
    """Return (framework, header) pairs for the frameworks with classes."""
    root = os.path.join(sysroot, "System/Library/Frameworks")
    found = []
    for fw in sorted(os.listdir(root)):
        name = fw[:-len(".framework")]
        if not fw.endswith(".framework") or name in SKIP:
            continue
        top = os.path.join(root, fw, "Headers")
        if not os.path.isdir(top):
            continue
        has = False
        for base, _, files in os.walk(os.path.join(root, fw)):
            for f in files:
                if f.endswith(".h"):
                    with open(os.path.join(base, f), errors="replace") as h:
                        if re.search(r"^@interface\s+\w+\s*:", h.read(), re.M):
                            has = True
                            break
            if has:
                break
        if not has:
            continue
        # A framework without an umbrella header gets all its headers.
        if os.path.exists(os.path.join(top, name + ".h")):
            found.append((name, "%s/%s.h" % (name, name)))
        else:
            for f in sorted(os.listdir(top)):
                if f.endswith(".h"):
                    found.append((name, "%s/%s" % (name, f)))
    return found


def classes(sysroot, release, imports):
    """Preprocess the imports and return the classes that they define."""
    clang = os.environ.get("CLANG", "clang")
    src = "".join("#import <%s>\n" % h for _, h in imports)
    out = subprocess.run(
        [clang, "--target=powerpc-apple-macosx" + release, "-isysroot", sysroot,
         "-x", "objective-c", "-E", "-"],
        input=src, capture_output=True, text=True, check=True).stdout
    names = []
    for m in re.finditer(r"^@interface\s+(\w+)\s*:\s*\w+", out, re.M):
        if m.group(1) not in names:
            names.append(m.group(1))
    return names


def main():
    """Write the program to argv[3] and print the link flags."""
    if len(sys.argv) != 4:
        sys.exit("usage: gen-measure.py SYSROOT RELEASE OUT.m")
    sysroot, release, path = sys.argv[1:]
    imports = [("Foundation", "Foundation/Foundation.h")]
    imports += [u for u in umbrellas(sysroot) if u[0] != "Foundation"]
    names = classes(sysroot, release, imports)
    with open(path, "w") as out:
        out.write(HEAD % {"imports": "".join("#import <%s>\n" % h for _, h in imports)})
        for n in names:
            out.write("  CHECK(%s);\n" % n)
        out.write(TAIL)
    frameworks = []
    for f, _ in imports:
        if f not in frameworks:
            frameworks.append(f)
    print(" ".join("-framework " + f for f in frameworks))


if __name__ == "__main__":
    main()
