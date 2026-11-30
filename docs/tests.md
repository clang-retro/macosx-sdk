# Tests

## Link tests

`tests/link-check.sh` compiles and links the programs of `tests/link`
against the sysroot of each release, for PowerPC and (10.4 and 10.5)
Intel. It does not run them. CI runs it on each change.

    SYSROOTS=sysroots tests/link-check.sh

## Kernel extension test

`tests/kext-check.sh` compiles the kernel extension of `tests/kext`
against the Kernel.framework headers of the 10.4 sysroot, for PowerPC
and Intel, and links its objects with `ld -r`. The extension has a C
start routine, an `IOService` subclass and a file that includes the
headers of the IOKit families. The script does not load the extension.

    SYSROOTS=sysroots tests/kext-check.sh

## Tests in QEMU

`tests/qemu-run.sh RELEASE IMAGE DIR` runs `DIR/run.sh` on Mac OS X for
PowerPC in QEMU and prints its output. IMAGE is a guest disk image with
the test runner of clang-retro/dos-sdk (see `macosx/README.md` there).

These results were found with the sysroots of this SDK:

| Release | Result |
|---------|--------|
| 10.0 | All 84 tests of dos-sdk pass. |
| 10.4 | All 84 tests of dos-sdk pass. |
| 10.5 | All 84 tests of dos-sdk pass. They are built for 10.4. |

The tests of dos-sdk are in `tests/run-macosx-tests.sh` there. They
cover C, C99, C++ with libc++ (built against this SDK), Objective-C
with Foundation, and the compiler builtins, at three optimization
levels, two relocation models and two processors (G3 and G4). For 10.0,
the C99 and C++ tests also link libc99 of dos-sdk.

There is no QEMU guest for Intel Mac OS X. The Intel files are only
checked with links.

## Measurements on a real system

Some values of the headers come from documentation, not from a source
file. These programs compare them with a real system. Run them in QEMU
with `tests/qemu-run.sh`.

- `tools/gen-measure.py SYSROOT RELEASE OUT.m` writes a program that
  compares the instance size of each Objective-C class of the headers
  with the class of the running system. For a class that differs, it
  also prints the offsets and type codes of the instance variables of
  the system class. The script prints the link flags.
- `tests/measure/probes.c` compares some struct sizes and constants.
  It calls system functions on a buffer with marker bytes, and finds
  the number of bytes that each call writes.

Make and run them for 10.4 (do the same for 10.5):

    flags=$(python3 tools/gen-measure.py sysroots/macosx10.4 10.4 measure.m)
    clang --target=powerpc-apple-macosx10.4 -isysroot sysroots/macosx10.4 \
        measure.m $flags -lobjc -o run/measure-ppc
    clang --target=powerpc-apple-macosx10.4 -isysroot sysroots/macosx10.4 \
        tests/measure/probes.c -framework CoreFoundation -o run/probes-ppc
    printf '#!/bin/sh\n./probes-ppc\n./measure-ppc\n' > run/run.sh
    tests/qemu-run.sh 10.4 tiger.qcow2 run

The programs print only numbers, names and type codes.

Results on 2026-11-30, in QEMU, after the fixes:

| Release | Classes | Probes |
|---------|---------|--------|
| 10.4 | All 553 classes have the size of the system. | All agree, except `struct statfs` (see below). |
| 10.5 | All 686 classes have the size of the system. | All agree, except `struct statfs` and `struct lastlogx` (see below). |

The `struct statfs` probe finds 255 bytes for a 272-byte structure: the
system does not write the reserved words at the end. `getlastlogx` gave
no record on the runner, so the size of `struct lastlogx` is not
checked.

## macOS 11 link tests

`tests/macos11-check.sh` compiles and links the programs of
`tests/macos11` (C, C++ with libc++, and Cocoa with OpenGL) for x86_64
and arm64, against the sysroot of `tools/make-macos11.py`. It uses
clang-18 and ld64.lld. It does not run the programs.

    SYSROOT=sysroots/macos11 tests/macos11-check.sh
