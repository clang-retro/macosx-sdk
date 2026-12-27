# macOS 10.15

This file tells how the sysroot of macOS 10.15 is made. The 10.15
sysroot supports only 64-bit Intel (x86_64).

## Data of the release

- `exports/10.15/x86_64.exports` and `links` come from the install
  image of 10.15.7 (the Core package of `InstallESD.dmg` of the Catalina
  installer, refer to [Export files](exports.md)). The private libraries
  that public frameworks re-export were added from the same package:
  AddressBookCore, ContactsPersistence, UIFoundation, AudioToolboxCore,
  GameCenterFoundation, GameCenterUI, GameCenterUICore, URLFormatting,
  SignpostMetrics and ktrace.
- SafariServices is not in the Core package. Its block comes from the
  text stub (`.tbd`) of Apple's 10.15.6 SDK, which has only the names.
  In 10.15, `SafariServices.framework` is a link to
  `/Library/Apple/System/Library/Frameworks`. `links` has the links of
  10.14 for it, so that the sysroot has the framework at its install
  name.
- `declared`, `where`, `sdk-include.tsv` and `sdk-names.txt` come from
  Apple's 10.15.6 SDK (Xcode 11.7). The files are the same as for 10.9.
  Refer to [Mac OS X 10.9](release-10.9.md).

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.15 into
`include-10.15/`. `build-sysroot.sh` copies `include-10.15/` over the
headers of 10.14 for the 10.15 sysroot. The folder has:

- The headers of `headers/darwin-10.15.manifest`, from xnu-6153.141.1,
  Libc-1353.100.2, libpthread-416.100.3, libdispatch-1173.100.2,
  objc4-787.1, libplatform-220.100.1, CommonCrypto-60165.120.1,
  architecture-279, cctools-949.0.1, curl-118.120.2, libffi-26,
  libpcap-89.120.1 and other projects.
- `pthread.h`, `pthread_impl.h`, `pthread_spis.h` and `sched.h` of
  libpthread, as copies (Apple's SDK has links to `pthread/`).
- The Mach interface headers of `headers/mig-10.15.list`. 10.15 adds
  `mach/memory_entry.h`.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for the
  releases that `availability.pl` of AvailabilityVersions-45.11 gives.

The transforms `xnu1015` and `libc1015` do what the xnu-6153 and
Libc-1353 builds do. They also remove the DriverKit blocks
(`DRIVERKIT`, `UNIFDEF_DRIVERKIT`) and the ARM branches (`__arm__`,
`__arm64__`), because Apple's SDK does not have them. To remove the ARM
branches, `tools/unifdef.py` has `unifdef_expr`, which evaluates `||`,
`&&` and `!`. The transforms of the older releases do not change.

Apple's SDK has versions of `dispatch/workloop.h`, `os/base.h`,
`os/proc.h`, `spawn.h` and `objc/NSObjCRuntime.h` that are not public.
The sysroot has the nearest public versions.

From 10.15, the libxml2 headers are in `usr/include/libxml`, and
`usr/include/libxml2/libxml` is a link to that folder, as in Apple's SDK.
`headers/darwin-10.15.removed` lists the headers of 10.14 that Apple's
10.15 SDK does not have (the PowerPC headers of libffi and cctools).

## Framework headers

The framework headers of 10.15 are those of 10.14. The APIs that 10.15
removed from the libraries are not declared
(`tools/removed-apis.py ROOT 10.15 10.14`), for example URL Access.

## Tests

`tests/link-check.sh` builds the programs of 10.14 for 10.15, with
these changes:

- `carbonui.c` does not call URL Access, which 10.15 does not have.
- `libsystem.c` ignores the deprecation of the `CC_MD5` functions.

## Not done yet

- The headers of EndpointSecurity, DriverKit and its families,
  CoreHaptics, IOUSBHost and the other frameworks that are new in 10.15.
- `xcselect.h`, `os/log.h`, `os/signpost.h`, `os/activity.h`,
  `os/trace.h` and the xpc headers. They are not open source.
- The headers of CoreTelephony, ExternalAccessory and JavaVM, the newer
  library headers, and Ruby.

`tools/parity.py --release 10.15 --arch x86_64 --missing ALL` lists the
names that are not declared yet.
