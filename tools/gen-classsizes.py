#!/usr/bin/env python3
"""Write a program that compares the instance sizes of the headers with
the instance sizes of the classes on a real Mac OS X system.

    gen-classsizes.py OUT.m

The script reads the SIZE(class, bytes) lines of tests/link/cocoa.m. The
program that it writes prints one line for each class:

    OK      NSView 80
    DIFF    NSView header 80 system 84 super NSResponder
    ABSENT  NSGradient

Compile the program with this SDK and run it on the release to check.
The program reads only the class structures of the Objective-C runtime.
It prints numbers and class names, and nothing else of the system.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, "..", "tests", "link", "cocoa.m")

HEAD = """/* classsizes.m: made by tools/gen-classsizes.py. Do not edit.
 * Compares the instance sizes of the headers of this SDK with the
 * instance sizes of the classes of the running system. */
#import <Cocoa/Cocoa.h>
#include <objc/objc-runtime.h>
#include <stdio.h>

static int diffs;

/* check: print the result for one class. name is the class name and
   header is the instance size that the header gives. */
static void check(const char *name, long header)
{
  struct objc_class *cls = (struct objc_class *)objc_getClass(name);
  if (cls == NULL) {
    printf("ABSENT  %s\\n", name);
    return;
  }
  if (cls->instance_size == header) {
    printf("OK      %s %ld\\n", name, header);
    return;
  }
  printf("DIFF    %s header %ld system %ld super %s\\n", name, header,
         cls->instance_size, cls->super_class ? cls->super_class->name : "-");
  diffs++;
}

#define CHECK(cls) \\
  { struct cls##_ivars { @defs(cls); }; check(#cls, (long)sizeof(struct cls##_ivars)); }

/* main: check each class and return the number of differences. */
int main(void)
{
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  printf("AppKit %g\\n", NSAppKitVersionNumber);
"""

TAIL = """  printf("%d differences\\n", diffs);
  [pool release];
  return diffs;
}
"""


def main():
    """Read the SIZE lines and write the program to the path of argv[1]."""
    if len(sys.argv) != 2:
        sys.exit("usage: gen-classsizes.py OUT.m")
    body = []
    for line in open(SOURCE):
        m = re.match(r"SIZE\((\w+), *\d+\);", line)
        if m:
            body.append("  CHECK(%s);\n" % m.group(1))
        elif re.match(r"#(if|else|endif)", line) and body:
            body.append(line)
        elif body and line.strip():
            # The SIZE lines are one block. Stop at its end.
            break
    with open(sys.argv[1], "w") as out:
        out.write(HEAD + "".join(body) + TAIL)


if __name__ == "__main__":
    main()
