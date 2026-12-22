# Tests

## Link tests

`tests/link-check.sh` compiles and links the programs of `tests/link`
against the sysroot of each release, for PowerPC (10.0 to 10.5), 32-bit
Intel (10.4 to 10.13) and 64-bit Intel (10.6 to 10.15). It does not run them. CI
runs it on each change.

For 10.9 and later, the programs do not use the APIs that 10.9 removed (NetInfo,
AppleTalk, ServerNotification, the Message framework, the Bluetooth
headset classes, and some QuickDraw region functions for x86_64).
`ruby.c` is not built for 10.9 and later, because this SDK does not have the
headers of Ruby 2.0 yet. For 10.10 and later, `frameworks1010.m` uses
the frameworks that are new in 10.10 (x86_64 only), and
`frameworks1011.m`, `frameworks1012.m` and `frameworks1013.m` do the
same for 10.11 to 10.13. For 10.11 and later, `openssl098.c` is not built, because the
SDK has no OpenSSL headers.

Some programs use only APIs that are not in the x86_64 libraries of
10.6 (Display PostScript, the QuickTime C API and `NSMailDelivery`).
On x86_64, `carbonsizes.c` checks the sizes of the 64-bit SDK of 10.6
(`headers/carbon-lp64-sizes.txt`). `dispatch.c`
uses blocks and Grand Central Dispatch, and is only built for 10.6 and
later. `lion.c` uses the C library and dispatch functions that are new
in 10.7, and is built for 10.7 and later. `coremedia.c` uses the Core Media
functions of 10.7 (time, block buffer, format description, sample
buffer and queues), and is built for 10.7 and later. `foundation105.m` uses the Foundation APIs of 10.5 (a `for ... in` loop, `NSRectFromCGRect`, the properties of `NSPointerFunctions` and the new `NSString` methods), and is built for 10.5 and later. `foundation106.m` uses the Foundation APIs of 10.6 (blocks, `NSCache`, the resource keys of `NSURL` and the delegate protocols), and is built for 10.6 and later. `foundation107.m` uses the Foundation APIs of 10.7 (`NSOrderedSet`, `NSRegularExpression`, `NSJSONSerialization`, the file coordination classes and the delegate protocols), and is built for 10.7 and later. `mountainlion.c` uses the C library and user lookup functions of 10.8 (`mkpath_np`, `sync_volume_np`, `regncomp`, `asl_log_descriptor`, `getpwuuid` and `getgruuid`), and is built for 10.8 and later. `frameworks108.m` uses the Foundation and AppKit classes of 10.8 (`NSUUID`, `NSByteCountFormatter`, `NSUserNotification`, `NSSharingService`), GameKit, SceneKit, Video Toolbox, the Core Media clocks and the Image I/O metadata, and is built for 10.8 and later. `frameworks108x.m` uses Accounts, Social, EventKit and GLKit, which have only an x86_64 library, and is built for x86_64 on 10.8 and later. `libsystem107.c` uses the libSystem APIs of 10.7 (XPC, the key derivation of CommonCrypto, libcache, libunwind, `libproc.h` and `notify_register_dispatch`), and is built for 10.7 and later. `python.c` embeds the Python interpreter of `Python.framework`, and is built for 10.5 and later. `ruby.c` embeds the Ruby interpreter of `Ruby.framework`, and is built for 10.5 and later. `openssl098.c` uses the APIs of OpenSSL 0.9.8 (SHA-256, DTLS and elliptic curves), and is built for 10.6 and later. `opencl.c` uses OpenCL with the OpenGL sharing of Mac OS X, IOSurface and, on 10.7, the `gcl.h` interface, and is built for 10.6 and later. `opendirectory.m` uses the Objective-C and the C interfaces of OpenDirectory, and is built for 10.6 and later. `frameworks107.m` uses the
other frameworks of 10.7 (AVFoundation, StoreKit, IMServicePlugIn, GSS,
VideoDecodeAcceleration and CoreMediaIO), and is built for 10.7 and later. `instantmessage.m` uses IMService,
which InstantMessage re-exports from IMCore from 10.6, and is only
built for 10.6 and later. `scripting.m` (OSAKit, Automator,
InstantMessage, XgridFoundation and SyncServices) is built for 10.4 and
later. Mac OS X 10.8 does not have XgridFoundation, so the program
does not use it for 10.8. The script does not
build them for x86_64 (`X86_64_SKIP`). The other programs put the calls
of 32-bit-only APIs in `#if !__LP64__`.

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
- `tests/measure/probes105.c` (10.5 only) makes the system give each
  value. It talks to fake SOCKS, HTTP and FTP servers on the loopback
  interface, registers Bonjour services, and calls functions with bad
  data. It also finds the fields of `struct utmpx` and
  `struct lastlogx` by their values. It runs as root, because it
  writes a login record. Link it with `-framework CoreFoundation
  -framework CoreServices -framework QuickLook -framework Security`.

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
| 10.5 | All 686 classes have the size of the system. | All agree, except `struct statfs` (see below). |

The `struct statfs` probe finds 255 bytes for a 272-byte structure: the
system does not write the reserved words at the end.

`probes105.c` found that the 10.5 `struct utmpx` (628 bytes) and
`struct lastlogx` (296 bytes) were wrong. The headers now have the
measured layouts. It confirmed these values:

- The CFNetwork error codes 110 to 113, 120, 122 to 124, 200, 302,
  304, -72001, -72003, -72004 and -72007, and the SOCKS sub-domains
  and their codes.
- `kCFStreamErrorHTTPAuthenticationTypeUnsupported` (-1000) and
  `errSecureDownloadInvalidTicket` (-20052).
- The CFBundle architecture constants, `CFFileDescriptorContext`, the
  Quick Look generator UUIDs, and the copyfile and removefile flags.

The system did not give the other CFNetwork codes in these tests. They
continue the same sequences. The system ignores `COPYFILE_MOVE`. Its
value comes from the Darwin `copyfile.h`.

## macOS 11 link tests

`tests/macos11-check.sh` compiles and links the programs of
`tests/macos11` (C, C++ with libc++, libdispatch with Audio Toolbox,
Cocoa with OpenGL, the Foundation APIs of 10.6 to 10.8 and of NSURLSession, and the AppKit
APIs of 10.9 to 10.14, Metal with `CAMetalLayer`, and the frameworks of
[The frameworks of 10.9 to 10.14](frameworks-11.md)) for x86_64 and arm64, against the sysroot of
`tools/make-macos11.py`. It uses clang-18 and ld64.lld. It does not run the programs.
The programs are for macOS 11, thus with a newer sysroot (for example
`macos27`) they also check that a program for macOS 11 links against
the stubs of a newer release. CI checks macOS 11 and 27 for a pull
request, and all releases for a push to main.

    SYSROOT=sysroots/macos14 tests/macos11-check.sh
