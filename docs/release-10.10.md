# Mac OS X 10.10

This file tells how the sysroot of Mac OS X 10.10 is made. The 10.10
sysroot supports 32-bit Intel (i386) and 64-bit Intel (x86_64).

## Data of the release

The data of 10.10 is in `exports/10.10/`. The files are the same as
for 10.9. Refer to [Mac OS X 10.9](release-10.9.md).

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.10 into
`include-10.10/`. `build-sysroot.sh` copies `include-10.10/` over the
headers of 10.9 for the 10.10 sysroot. The folder has:

- The headers of `headers/darwin-10.10.manifest`, from xnu-2782.40.9,
  Libc-1044.40.1, libpthread-105.40.1, libdispatch-442.1.4, objc4-647,
  Libinfo-459.40.1, CommonCrypto-60061.30.1 and other projects of
  10.10.5. The list has the headers of Apple's 10.10 SDK that are
  different from the headers of 10.9. For most of them, the sha256 of
  the installed header is the sha256 of the header of Apple's SDK.
- `pthread.h`, `pthread_impl.h`, `pthread_spis.h` and `sched.h` of
  libpthread. Apple's SDK has links to `pthread/`. This SDK has copies
  of the same files.
- `bootstrap.h` and `reboot2.h` of launchd-842 (10.9). The libxpc of
  10.10 is not open source.
- `os/base.h` of libplatform-126 (10.11). The libtrace of 10.10 is not
  open source.
- The Mach interface headers of `headers/mig-10.10.list`, with the new
  `mach/mach_voucher.h` and `mach/exc.h`.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for Mac OS X
  10.0 to 10.10 and iOS 2.0 to 8.0.
- `Availability.h`, `AvailabilityInternal.h` and
  `AvailabilityMacros.h` of xnu-2782. The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.10.

The transforms `xnu1010` and `libc1010` do what the xnu-2782 and
Libc-1044 builds do. They are the same as `xnu109` and `libc109`.

`headers/darwin-10.10.removed` lists the headers of 10.9 that Apple's
10.10 SDK does not have (`sys/_types/_pthread_*.h` moved to
`sys/_pthread/`, `setjmp.h` of the processors and others).
`build-sysroot.sh` removes them. The 10.10 sysroot keeps the same
headers as the 10.9 sysroot (`architecture/i386/math.h`, `fenv.h` and
`CarbonCore/MacTypes.h`), and the simd headers of `include-11/`.

## Libraries and start files

- The start files (`crt1.o`, `crt1.10.5.o`, `crt1.10.6.o`, `dylib1.o`,
  `bundle1.o`) are for i386 and x86_64, as for 10.6 to 10.9.
- FinderSync has the install name `@rpath/FinderSync.framework/...`.
  `make-stubs.py` puts it in `/System/Library/Frameworks`, as Apple's
  SDK does.
- `vecLib.framework` at the top level has only `Versions/A/vecLib`, a
  link to the vecLib of Accelerate. `build-sysroot.sh` adds the
  `Versions/Current`, `vecLib` and `Headers` links, so that
  `<vecLib/vecLib.h>` and `-framework vecLib` work.

## Framework headers

The framework headers of 10.10 are those of 10.9, with these changes:

- The frameworks that are new in 10.10 get the clean-room headers of
  `frameworks-11/` (CloudKit, CoreBluetooth, CryptoTokenKit,
  FinderSync, Hypervisor, LocalAuthentication, MultipeerConnectivity,
  NetworkExtension, NotificationCenter and vmnet). Refer to
  [The frameworks of 10.9 to 10.14](frameworks-11.md).
- `usr/include` has the simd headers of `include-11/`.

## Tests

`tests/link-check.sh` builds the programs of 10.9 for 10.10, and
`frameworks1010.m` for x86_64. The program uses one API of each
framework that is new in 10.10.

## Not done yet

- `os/activity.h`, `os/trace.h` and the new xpc headers
  (`xpc/activity.h`, `xpc/endpoint.h`, `xpc/debug.h`). They are not
  open source.
- The library headers whose versions changed in 10.10 (OpenSSL,
  CUPS, Tcl and Tk, libxml2 and others), and the headers of Ruby 2.0.
- The new APIs of 10.10 in Accelerate, AVFoundation, CoreMedia,
  SceneKit, OpenDirectory, Security and other frameworks.

`tools/parity.py --release 10.10 --arch ARCH --missing ALL` lists the
names that are not declared yet. In this version, the headers declare
94% of the public names of 10.10 (refer to
[Completeness](completeness.md)).
