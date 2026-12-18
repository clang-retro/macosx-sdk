# Mac OS X 10.9

This file tells how the sysroot of Mac OS X 10.9 is made. The 10.9
sysroot supports 32-bit Intel (i386) and 64-bit Intel (x86_64).

## Data of the release

The data comes from the install media of 10.9 and from Apple's 10.9
SDK. We kept only names, version numbers, file names and sha256 values.

| File | Content |
|------|---------|
| `exports/10.9/i386.exports`, `x86_64.exports`, `links` | The interface of the libraries of 10.9.5 (13F34), with the private frameworks that public frameworks re-export (IMCore). |
| `exports/10.9/declared` | The exported names that the headers of Apple's 10.9 SDK declare (`parity.py --sdk --declared`). |
| `exports/10.9/where` | For each exported name, the headers of Apple's SDK that declare it (`tools/where-declared.py`). |
| `exports/10.9/sdk-include.tsv` | The files of `usr/include` of Apple's SDK: path, type and sha256. |
| `exports/10.9/sdk-names.txt` | The frameworks and the libraries of Apple's SDK (names only). |

The same files are there for 10.10 to 10.13. Refer to
[Export files](exports.md) and [Parity](parity.md).

## The C library and kernel headers

`install-headers.py` installs the Darwin headers of 10.9 into
`include-10.9/`. `build-sysroot.sh` copies `include-10.9/` over the
headers of 10.8 for the 10.9 sysroot. The folder has:

- The headers of `headers/darwin-10.9.manifest`, from xnu-2422.115.4,
  Libc-997.90.3, libdispatch-339.92.1, objc4-551.1, Libinfo-449.1.3,
  launchd-842.92.1, CommonCrypto-60049 and other projects of 10.9.5.
  The list has the headers of Apple's 10.9 SDK that are different from
  the headers of 10.8. For most of them, the sha256 of the installed
  header is the sha256 of the header of Apple's SDK.
- The Mach interface headers of `headers/mig-10.9.list`. In 10.9,
  `mach/task.h` and `mach/thread_act.h` are the same for all
  processors.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h` for Mac OS X
  10.0 to 10.9 and iOS 2.0 to 7.0.
- `Availability.h`, `AvailabilityInternal.h` and
  `AvailabilityMacros.h` of xnu-2422. The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.9.

The transforms `xnu109` and `libc109` do what the xnu-2422 and Libc-997
builds do: they remove the kernel-only, private and iOS blocks with
unifdef.

`headers/darwin-10.9.removed` lists the headers of the older releases
that Apple's 10.9 SDK does not have (NetInfo, AppleTalk, iODBC, PAM 0.x,
neon and others). `build-sysroot.sh` removes them. The 10.9 sysroot
keeps these headers:

- `architecture/i386/math.h` and `fenv.h`, because `math.h` and
  `fenv.h` of Libm-2026 include them. The Libm of 10.9 is not open
  source.
- `CarbonCore/MacTypes.h`, because `CFBase.h` of this SDK includes it.

## Framework headers

The framework headers of 10.9 are those of 10.8, with these changes:

- The APIs that 10.9 removed are not declared
  (`tools/removed-apis.py ROOT 10.9 10.8`), for example `HandleToRgn`
  for x86_64 and `IOBluetoothHeadsetDevice`.
- From 10.9, Core Graphics, Core Text and Image I/O are also at the top
  level of `/System/Library/Frameworks`, and ApplicationServices links
  to them. `vecLib.framework` links to the vecLib of Accelerate. The
  headers go to the target of the link.
- The frameworks that are new in 10.9 get the clean-room headers of
  `frameworks-11/` (AVKit, GameController, MapKit, MediaAccessibility,
  MediaLibrary, MediaToolbox and SpriteKit). Refer to
  [The frameworks of 10.9 to 10.14](frameworks-11.md).
- Foundation uses the root class of `objc/NSObject.h` (objc4), as
  Apple's SDK does.
- `CTFont.h` declares `ATSFontRef` when Core Text comes without
  ApplicationServices.
- `gl3.h` has the core profile of OpenGL 4.1, and the new `gl3ext.h`
  has the ARB extensions of the core profile
  (`tools/gen-gl.py`).

## Not done yet

- The headers of Ruby 2.0 (`Ruby.framework/Versions/2.0`). The link
  check does not build `ruby.c` for 10.9.
- The library headers whose versions changed in 10.9 (CUPS 1.7, Tcl
  and Tk 8.5, OpenSSL 0.9.8y, libxml2 2.9, SQLite 3.7.13 and others).
- The new APIs of 10.9 in Accelerate (vImage and vDSP), AVFoundation,
  Security and other frameworks.

`tools/parity.py --release 10.9 --arch ARCH --missing ALL` lists the
names that are not declared yet.
