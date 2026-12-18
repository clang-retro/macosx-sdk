# OS X 10.11

This file tells how the sysroot of OS X 10.11 is made. The 10.11
sysroot supports 32-bit Intel (i386) and 64-bit Intel (x86_64).

## Data of the release

The data of 10.11 is in `exports/10.11/`. The files are the same as
for 10.9. Refer to [Mac OS X 10.9](release-10.9.md).

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.11 into
`include-10.11/`. `build-sysroot.sh` copies `include-10.11/` over the
headers of 10.10 for the 10.11 sysroot. The folder has:

- The headers of `headers/darwin-10.11.manifest`, from xnu-3248.60.10,
  Libc-1082.50.1, libpthread-138.10.4, libdispatch-501.40.12,
  objc4-680, libplatform-126.50.8, CommonCrypto-60075.50.1 and other
  projects. The list has the headers of Apple's 10.11 SDK that are
  different from the headers of 10.10. For most of them, the sha256 of
  the installed header is the sha256 of the header of Apple's SDK.
- `pthread.h` and `pthread_spis.h` of libpthread. Apple's SDK has links
  to `pthread/`. This SDK has copies of the same files.
- The Mach interface headers of `headers/mig-10.11.list`.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for Mac OS X
  10.0 to 10.11 and iOS 2.0 to 9.0.
- `Availability.h`, `AvailabilityInternal.h` and
  `AvailabilityMacros.h` of xnu-3248. The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.11.

The transforms `xnu1011` and `libc1011` do what the xnu-3248 and
Libc-1082 builds do. They are the same as `xnu109` and `libc109`.

`headers/darwin-10.11.removed` lists the headers of 10.10 that Apple's
10.11 SDK does not have. From 10.11, the SDK has no OpenSSL headers.
The libraries of OpenSSL are still in the system. `build-sysroot.sh`
removes the headers.

## Framework headers

The framework headers of 10.11 are those of 10.10, with these changes:

- The APIs that 10.10 and 10.11 removed are not declared
  (`tools/removed-apis.py ROOT 10.10 10.9` and `ROOT 10.11 10.10`).
- The frameworks that are new in 10.11 get the clean-room headers of
  `frameworks-11/` (Contacts, ContactsUI, CoreImage, GameplayKit,
  Metal, MetalKit, ModelIO, Photos and PhotosUI). Refer to
  [The frameworks of 10.9 to 10.14](frameworks-11.md).

## Tests

`tests/link-check.sh` builds the programs of 10.10 for 10.11, and
`frameworks1011.m` for x86_64. These programs are changed for 10.11:

- `openssl098.c` is not built, because the SDK has no OpenSSL headers.
- `imagecapture.c` links with ICADevices, which exports
  `ICASendNotification` from 10.11.
- The programs do not use the APIs that 10.11 removed
  (`IOBluetoothLaunchHandsFreeAgent`,
  `WebPluginWillPresentNativeUserInterfaceNotification`), and do not
  use SceneKit and IMServicePlugIn for i386. These frameworks have no
  i386 library in 10.11.

## Not done yet

- `os/activity.h`, `os/trace.h` and the new xpc headers. They are not
  open source.
- The headers of CoreTelephony and JavaVM.
- The library headers whose versions changed in 10.11, and the headers
  of Ruby 2.0.

`tools/parity.py --release 10.11 --arch ARCH --missing ALL` lists the
names that are not declared yet.
