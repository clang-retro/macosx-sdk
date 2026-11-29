# The stub libraries

`tools/make-stubs.py RELEASE exports/RELEASE SYSROOT` makes one stub
library for each block of the export files.

A stub library has the same install name, versions, umbrella commands
and exported symbols as the library of the system. Each exported
function is one word of zeros, and each exported variable is one word
of zeros. The static linker (ld64) links a program against the stub.
At run time, dyld loads the library of the system, not the stub.

## How the script makes a stub

1. It writes an assembly file with one label for each symbol.
2. clang assembles the file.
3. ld64 links the object into a dynamic library with the install name,
   the versions and the umbrella commands of the export file. It links
   the stubs that the library re-exports, so that ld64 writes the same
   load commands as in the library of the system.
4. The script sets the minimum OS version of the stub to the release.
   (ld64 cannot link a dynamic library for PowerPC before 10.4.)
5. When the release has two processors, lipo joins the two stubs.

The script makes the stubs that a library re-exports before that
library. Then it makes the symbolic links of the `links` file whose
targets exist. Sometimes the export file names a library by its short
name and the `links` file gives the full name as a link to it (for
example `libz.1.dylib` and `libz.1.2.2.dylib`). Then the script makes
the link in the other direction, so that `libz.dylib` finds its target.

## Namespaces

The libraries of 10.0 use a flat namespace. Their stubs also use a
flat namespace. The libraries of 10.1 and later use the two-level
namespace.
