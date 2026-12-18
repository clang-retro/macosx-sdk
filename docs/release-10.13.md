# macOS 10.13

This file tells how the sysroot of macOS 10.13 is made. The 10.13
sysroot supports 32-bit Intel (i386) and 64-bit Intel (x86_64).

## Data of the release

The data of 10.13 is in `exports/10.13/`. The files are the same as
for 10.9. Refer to [Mac OS X 10.9](release-10.9.md).

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.13 into
`include-10.13/`. `build-sysroot.sh` copies `include-10.13/` over the
headers of 10.12 for the 10.13 sysroot. The folder has:

- The headers of `headers/darwin-10.13.manifest`, from xnu-4570.71.2,
  Libc-1244.50.9, libpthread-301.50.1, libdispatch-913.60.2, objc4-723,
  libplatform-161.50.1, CommonCrypto-60118.50.1 and other projects. The
  list has the headers of Apple's 10.13 SDK that are different from the
  headers of 10.12. For most of them, the sha256 of the installed
  header is the sha256 of the header of Apple's SDK.
- `pthread.h`, `pthread_impl.h`, `pthread_spis.h` and `sched.h` of
  libpthread, as copies (Apple's SDK has links to `pthread/`).
- `os/availability.h` of `headers/own-10.13/`, which we wrote. It gives
  the `API_AVAILABLE`, `API_DEPRECATED`,
  `API_DEPRECATED_WITH_REPLACEMENT` and `API_UNAVAILABLE` macros that
  the headers of libdispatch-913 use. The libtrace of 10.13 is not open
  source.
- The Mach interface headers of `headers/mig-10.13.list`.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for the
  releases that `availability.pl` of AvailabilityVersions-32.60.1
  gives (Mac OS X 10.0 to 10.13.4 and iOS 2.0 to 11.4).
- `Availability.h`, `AvailabilityInternal.h` and
  `AvailabilityMacros.h` of xnu-4570. The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.13.

`headers/darwin-10.13.removed` lists the headers of 10.12 that Apple's
10.13 SDK does not have (`security/mac.h` and `security/mac_policy.h`).

## Framework headers

The framework headers of 10.13 are those of 10.12, with these changes:

- The APIs that 10.13 removed are not declared
  (`tools/removed-apis.py ROOT 10.13 10.12`).
- The frameworks that are new in 10.13 get the clean-room headers of
  `frameworks-11/` (BusinessChat, CoreML, CoreSpotlight,
  MetalPerformanceShaders and Vision). Refer to
  [The frameworks of 10.9 to 10.14](frameworks-11.md).

## Tests

`tests/link-check.sh` builds the programs of 10.12 for 10.13, and
`frameworks1013.m` for x86_64. These programs are changed for 10.13:

- `accelerate.c` links with Accelerate in place of vecLib. From 10.13,
  vecLib lets only Accelerate link with it.
- `appservices.c` does not use `kCMIlluminantD50` for i386.
  ColorSyncLegacy has no i386 library in 10.13.

## Not done yet

- `os/log.h`, `os/activity.h`, `os/trace.h` and the new xpc headers.
  They are not open source.
- The headers of CoreDisplay, CoreTelephony, ExternalAccessory and
  JavaVM.
- The library headers whose versions changed in 10.13, and the headers
  of Ruby 2.0.
- 10.14: there is no Xcode 10 image, so there is no data of the 10.14
  SDK yet.

`tools/parity.py --release 10.13 --arch ARCH --missing ALL` lists the
names that are not declared yet.
