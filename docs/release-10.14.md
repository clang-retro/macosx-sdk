# macOS 10.14

This file tells how the sysroot of macOS 10.14 is made. The 10.14
sysroot supports only 64-bit Intel (x86_64). macOS 10.14 has no i386
libraries.

## Data of the release

- `exports/10.14/x86_64.exports` and `links` come from the install
  image of 10.14 (the Core package of `InstallESD.dmg`, see
  [Export files](exports.md)). The private libraries that public
  frameworks re-export were added from the same package: AddressBookCore,
  ContactsPersistence, UIFoundation, GameCenter (with
  GameCenterFoundation and GameCenterUI) and ktrace.
- `declared`, `where`, `sdk-include.tsv` and `sdk-names.txt` come from
  Apple's 10.14.0 SDK (Xcode 10.0). The files are the same as for 10.9.
  Refer to [Mac OS X 10.9](release-10.9.md).

`declared` has no Objective-C class names, because `parity.py` gets
them from the i386 libraries. `where` lists the classes.

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.14 into
`include-10.14/`. `build-sysroot.sh` copies `include-10.14/` over the
headers of 10.13 for the 10.14 sysroot. The folder has:

- The headers of `headers/darwin-10.14.manifest`, from xnu-4903.221.2,
  Libc-1272.200.26, libpthread-330.201.1, libdispatch-1008.200.78,
  objc4-750, libplatform-177.200.16, CommonCrypto-60118.200.6 and other
  projects. The xnu of 10.14.0 is not public. xnu-4903.221.2 is the xnu
  of 10.14.1.
- `pthread.h`, `pthread_impl.h`, `pthread_spis.h` and `sched.h` of
  libpthread, as copies (Apple's SDK has links to `pthread/`).
- The Mach interface headers of `headers/mig-10.14.list`.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for the
  releases that `availability.pl` of AvailabilityVersions-33.200.3
  gives.
- `Availability.h`, `AvailabilityInternal.h` and
  `AvailabilityMacros.h` of xnu-4903. The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.14.

`headers/darwin-10.14.removed` lists the headers of 10.13 that Apple's
10.14 SDK does not have.

## Framework headers

The framework headers of 10.14 are those of 10.13, with these changes:

- The APIs that 10.14 removed from the x86_64 libraries are not
  declared (`tools/removed-apis.py ROOT 10.14 10.13`). The names that
  only the i386 libraries of 10.13 export are hidden on LP64
  (`tools/lp64-headers.py`), as in the other sysroots. Some of them are
  inline functions on LP64 (for example `DisposeSpeechDoneUPP`).
- `removed-apis.py` also removes the return type on the line before a
  removed declaration, and keeps inline definitions.
- `Carbon.h` includes a framework of Carbon only when the sysroot has
  its headers. In 10.14, CarbonSound, NavigationServices and other
  frameworks of Carbon have no x86_64 library.
- 10.14 has no QuickTime framework. From 10.12, the QTKit headers
  declare only `QTMovieModernizer` (`frameworks-11/QTKit.framework`).

## Tests

`tests/link-check.sh` builds the programs of 10.13 for x86_64 for 10.14,
with these changes:

- `carbonsizes.c` and `release105.c` are not built, because 10.14 has
  no QuickTime framework.
- `hardware.c` does not use DrawSprocket (`-DNO_DRAWSPROCKET`).
- From 10.12, `qtkit1012.m` uses `QTMovieModernizer` in place of
  `qtkit107.m`.

## Not done yet

- The 10.14.6 SDK. The data is of the 10.14.0 SDK, because the folder
  has Xcode 10.0. Xcode 10.3 has the 10.14.6 SDK.
- `os/log.h`, `os/signpost.h`, `os/activity.h`, `os/trace.h` and the xpc
  headers. They are not open source.
- The headers of CoreDisplay, CoreTelephony, ExternalAccessory and
  JavaVM, the newer library headers, and Ruby 2.0.

`tools/parity.py --release 10.14 --arch x86_64 --missing ALL` lists the
names that are not declared yet.
