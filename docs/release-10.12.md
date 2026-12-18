# macOS 10.12

This file tells how the sysroot of macOS 10.12 is made. The 10.12
sysroot supports 32-bit Intel (i386) and 64-bit Intel (x86_64).

## Data of the release

The data of 10.12 is in `exports/10.12/`. The files are the same as
for 10.9. Refer to [Mac OS X 10.9](release-10.9.md).

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.12 into
`include-10.12/`. `build-sysroot.sh` copies `include-10.12/` over the
headers of 10.11 for the 10.12 sysroot. The folder has:

- The headers of `headers/darwin-10.12.manifest`, from xnu-3789.70.16,
  Libc-1158.50.2, libpthread-218.60.3, libdispatch-703.50.37,
  objc4-709.1, libplatform-126.50.8, CommonCrypto-60092.50.5 and other
  projects. The list has the headers of Apple's 10.12 SDK that are
  different from the headers of 10.11. For most of them, the sha256 of
  the installed header is the sha256 of the header of Apple's SDK.
- `pthread.h`, `pthread_impl.h`, `pthread_spis.h` and `sched.h` of
  libpthread. Apple's SDK has links to `pthread/`. This SDK has copies
  of the same files.
- The Mach interface headers of `headers/mig-10.12.list`.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for the
  releases that `availability.pl` of AvailabilityVersions-26.50.4
  gives (Mac OS X 10.0 to 10.12.4 and iOS 2.0 to 10.3).
- `Availability.h`, `AvailabilityInternal.h` and
  `AvailabilityMacros.h` of xnu-3789. The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.12.

The transforms `xnu1012` and `libc1012` do what the xnu-3789 and
Libc-1158 builds do. From 10.9, the xnu transforms also remove the
blocks of the watchOS and tvOS platforms (`xnu_user`).

`headers/darwin-10.12.removed` lists the headers of 10.11 that Apple's
10.12 SDK does not have. `build-sysroot.sh` removes them.

## Framework headers

The framework headers of 10.12 are those of 10.11, with these changes:

- The APIs that 10.12 removed are not declared
  (`tools/removed-apis.py ROOT 10.12 10.11`).
- The frameworks that are new in 10.12 get the clean-room headers of
  `frameworks-11/` (Intents, MediaPlayer and SafariServices). Refer to
  [The frameworks of 10.9 to 10.14](frameworks-11.md).

## Tests

`tests/link-check.sh` builds the programs of 10.11 for 10.12, and
`frameworks1012.m` for x86_64. `mountainlion.c` ignores the
deprecation of `asl_log_descriptor`, which `asl.h` marks from 10.12.

## Not done yet

- `os/log.h`, `os/activity.h`, `os/trace.h`, `os/availability.h` and
  the new xpc headers. They are not open source.
- The headers of CoreDisplay, CoreTelephony and JavaVM.
- The library headers whose versions changed in 10.12, and the headers
  of Ruby 2.0.

`tools/parity.py --release 10.12 --arch ARCH --missing ALL` lists the
names that are not declared yet.
