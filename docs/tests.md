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

## macOS 11 link tests

`tests/macos11-check.sh` compiles and links the programs of
`tests/macos11` (C, C++ with libc++, and Cocoa with OpenGL) for x86_64
and arm64, against the sysroot of `tools/make-macos11.py`. It uses
clang-18 and ld64.lld. It does not run the programs.

    SYSROOT=sysroots/macos11 tests/macos11-check.sh
