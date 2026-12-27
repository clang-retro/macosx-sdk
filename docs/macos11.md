# The sysroots of macOS 11 and later

`tools/make-macos11.py` makes the sysroots of macOS 11, 12, 13, 14, 15,
26 and 27, for x86_64 and arm64. There is one sysroot for each release,
as Apple has one SDK for each release. No file in them comes from
Apple's SDKs. The stubs have the names of the libraries of each release
(`exports/11` to `exports/27`, refer to [Export files](exports.md)).

## Making the sysroot

1. Make the 10.5 and 10.8 sysroots:

       ./build-sysroot.sh 10.5 10.8

2. Make the sysroot of a release from them, for example macOS 14:

       python3 tools/make-macos11.py --release 14 sysroots/macosx10.5 sysroots/macos14 sysroots/macosx10.8

   `--release` is 11, 12, 13, 14, 15, 26 or 27. Without `--release`,
   the stubs come from the 10.x export files (the first macOS 11
   sysroot, refer to [Sources of the stubs](#sources-of-the-stubs)).

The third argument is optional. Without it, the sysroot does not have
the frameworks that are new in Mac OS X 10.6 to 10.8 (AVFoundation,
GLKit, CoreWLAN, EventKit and others).

The script needs Python 3 and git. On the first run, it gets the libc++
headers of LLVM 18.1.8 with a sparse, shallow git clone into
`build/src/llvmorg-18.1.8`. To use an LLVM tree that you have, set
`MACOS11_LLVM_SRC` to it.

## Select the oldest release

Set the oldest macOS release that the program supports with
`-mmacos-version-min` (or the target, for example
`arm64-apple-macos12`). With CMake, set `CMAKE_OSX_DEPLOYMENT_TARGET`.
Then select the sysroot:

- The newest sysroot (`macos27`). The program can use the APIs of all
  releases. clang warns when the program calls an API that is newer
  than the oldest release without a check (`@available` or
  `__builtin_available`). The linker links such an API weakly, thus the
  program starts on the oldest release.
- The sysroot of the oldest release. The program can use only the APIs
  of that release. An API of a newer release does not link.

## Using the sysroot

Use clang 18 or later and ld64.lld. Give the sysroot with `-isysroot`:

    clang++ --target=arm64-apple-macos11 -isysroot sysroots/macos11 \
      -fuse-ld=lld -std=c++17 hello.cpp -o hello-arm64
    clang++ --target=x86_64-apple-macos11 -isysroot sysroots/macos11 \
      -fuse-ld=lld -std=c++17 hello.cpp -o hello-x86_64
    llvm-lipo -create hello-arm64 hello-x86_64 -output hello

On arm64, lld signs the program ad hoc, as macOS requires.

The clang-retro toolchain has the sysroot of the newest release
(`sysroots/macos11/MacOSX.sdk`, made with `--release 27`) and three
configuration files for it:

| File | Output |
|------|--------|
| `macos11-arm64.cfg` | Programs for Apple silicon (arm64) |
| `macos11-x86_64.cfg` | Programs for 64-bit Intel (x86_64) |
| `macos11.cfg` | Universal programs (arm64 and x86_64) |

    clang --config=macos11.cfg hello.c -o hello
    clang --config=macos11-arm64.cfg -mmacos-version-min=14 hello.c -o hello

The default minimum release is macOS 11. To set a newer release, add
`-mmacos-version-min`, or set `CMAKE_OSX_DEPLOYMENT_TARGET` with CMake.
Refer to [Select the oldest release](#select-the-oldest-release).

## Steps of the script

The script does these steps in order. Each step is one module in
`tools/macos11/`.

1. It copies the headers and links of the 10.5 sysroot. It does not copy
   the stub libraries. From the 10.8 sysroot, it copies the frameworks
   and subframeworks that 10.5 does not have.
2. `darwin.py` changes `usr/include`:
   - It adds arm64 to the processor headers (`arm/`, `mach/arm/`).
   - It corrects the LP64 limits and structures.
   - It adds the symbol names of 64-bit macOS (`$INODE64` on x86_64,
     `$DARWIN_EXTSN`).
   - It adds `Availability.h`, the macOS 11 version macros and newer C
     library functions. `AvailabilityMacros.h` also gets the
     `AVAILABLE_..._BUT_DEPRECATED_IN_...` macros of 10.7 to 10.15,
     which `NS_DEPRECATED_MAC` uses.
   - It writes `sys/qos.h` (the `QOS_CLASS_` values of macOS 10.10).
   - In `objc/objc.h`, BOOL is `bool` on arm64. YES and NO are
     `__objc_yes` and `__objc_no`, thus `@YES` and `@NO` are literals.
3. It copies the libdispatch headers of Mac OS X 10.8
   (`include-10.8/dispatch/` and `include-10.8/os/`, libdispatch-228,
   Apache-2.0) to `usr/include`. Framework headers such as
   `AudioToolbox/AudioQueue.h` include `dispatch/dispatch.h`.
   `dispatch/dispatch.h` also includes `sys/qos.h`. The XPC headers
   (`include-10.7/xpc/`) also go to `usr/include`, because IOSurface
   includes them.
4. `frameworks.py` changes the framework headers for LP64:
   - NSInteger, NSUInteger and CGFloat are 64-bit types.
   - NSRect, NSPoint and NSSize are the CoreGraphics types.
   - The OpenGL types have their 64-bit sizes (`OpenGL/gltypes.h`).
   - `#pragma options align=mac68k` becomes `#pragma pack(2)`.
   - CoreGraphics, CoreText, ImageIO, ColorSync and CFNetwork are also
     top-level frameworks. In the subframeworks of ApplicationServices,
     an include of another subframework (ATS, QD and others) goes
     through the umbrella, thus `-framework CoreText` works alone.
   - NSArray and NSDictionary have the subscript methods of Mac OS X
     10.8 (`a[i]` and `d[k]`).
5. It copies the headers of `frameworks-11/` (frameworks that are new in
   10.9 or later, for example Metal). Each framework gets
   `Versions/A/Headers` and the `Versions/Current` and `Headers` links.
   It also copies the headers of `include-11/` (for example simd) into
   `usr/include`. The 10.x sysroots do not use these folders.
6. With `--release N`, it copies the Darwin headers of each release
   from 11 to N (`include-macos11/` to `include-macosN/`, oldest first)
   over `usr/include`, and removes the headers of the
   `headers/darwin-macosR.removed` file of each of these releases. Then
   it removes the frameworks that Apple's SDK of
   release N does not have (`exports/N/sdk-names.txt`). From 11, the
   libxml2 headers are in `usr/include/libxml`. See
   [Darwin headers of macOS 11 and later](#darwin-headers-of-macos-11-and-later).
7. `stubs.py` writes the text stubs (`.tbd`, TAPI v4) for x86_64 and
   arm64, and installs the libc++ headers in `usr/include/c++/v1`. With
   `--release N`, it writes one stub for each library of
   `exports/N/x86_64.exports` and `exports/N/arm64.exports`, and the
   links of `exports/N/links`. A symbol is only for the processors whose
   file has it.

## Darwin headers of macOS 11 and later

`tools/install-headers.py` makes one folder for each release:

| Folder | Darwin sources | Contents |
|--------|----------------|----------|
| `include-macos11/` | macOS 11.3 (xnu-7195.101.1, Libc-1439.100.3, objc4-818.2 and others) | The headers of the 11.3 SDK that are different from those of 10.15 |
| `include-macos12/` | macOS 12.3 (xnu-8020.101.4, Libc-1507.100.9) | The headers of the 12.3 SDK that are different from those of 11 |
| `include-macos13/` | macOS 13.3 (xnu-8796.101.5, Libc-1534.100.14) | The same for 13.3 |
| `include-macos14/` | macOS 14.5 (xnu-10063.121.3, Libc-1592.100.35) | The same for 14.5 |
| `include-macos15/` | macOS 15.5 (xnu-11417.121.6, Libc-1698.100.8) | The same for 15.5 |
| `include-macos26/` | macOS 26.5 (xnu-12377.121.6, Libc-1752.120.2) | The same for 26.5 |
| `include-macos27/` | macOS 26.5 (there are no sources of 27 yet) | The headers of 27.3 that a different transform of the 26 sources makes |

`headers/darwin-macosN.manifest` and `headers/mig-macosN.list` list the
headers of each folder. `headers/sources` gives the tags of each
release. The transforms do what the build of each project does, and
also what Apple's SDK does to the headers (`sdk11`):

- It removes the `RC_HIDE_` blocks (hardware that was not released) and
  keeps the `__APPLE_BLEACH_SDK__` blocks.
- It writes 0 for `TARGET_OS_BRIDGE` and `TARGET_OS_WIN32`, and removes
  the bridgeOS availability and the `__BRIDGEOS_` macros. An
  `API_UNAVAILABLE(bridgeos)` goes away. A `__BRIDGEOS_` macro that an
  `#if` compares stays.
- `SPI_AVAILABLE(...)` becomes `API_UNAVAILABLE(...)` of the same
  platforms.
- In the `API_` macros, `xros` becomes `visionos`.
- From 12, the build of the device headers defines `IOKIT`
  (`xnu11iokit`), and the build of libdispatch removes the Linux blocks
  (`user11`).
- In the macOS availability, 10.16 becomes 11.0.
- The xnu headers keep their ARM branches. Unlike the build of 10.15,
  `unifdef_expr` evaluates the conditions with `||` and `&&`, and a kept
  `#elif` becomes `#if` with two spaces, as unifdef(1) does. From 13,
  xnu also names the platforms `XNU_PLATFORM_<name>`; only
  `XNU_PLATFORM_MacOSX` stays.

For many headers, the sha256 of the result is that of Apple's SDK
(`exports/N/sdk-include.tsv`, without our change notice): 380 to 470 of
the headers that change in each release from 12 to 26. We found the changes by comparing the
sha256 of each line, not the text. The other headers are the nearest
Darwin source with the same transforms.

### Availability headers

- From macOS 14, the AvailabilityVersions project makes `Availability.h`,
  `AvailabilityInternal.h`, `AvailabilityInternalLegacy.h`,
  `AvailabilityMacros.h`, `AvailabilityVersions.h` and `os/availability.h`
  from its templates. `make_availability` runs its `availability` script
  as the project build does, removes the bridgeOS lines and makes the SDK
  changes. These headers know visionOS and accept up to 13 platforms in
  one macro.
- On 12 and 13, the headers of xnu also use `__SPI_AVAILABLE`. The patch
  `headers/patches-macos12/spi-available.patch` defines it (and
  `__SPI_DEPRECATED`) as empty in `Availability.h`, because it has no
  effect on macOS.
- From 14, `mach-o/dyld.h` of dyld uses `DYLD_EXCLAVEKIT_UNAVAILABLE`
  but does not define it. The patch
  `headers/patches-macos14/dyld-exclavekit.patch` (also used for 15 and
  26) defines it as empty.

## Sources of the stubs

With `--release N`, the only source is `exports/N/` (the names of the
text stubs of Apple's SDK of release N). Without `--release`:

| Source | Contents |
|--------|----------|
| `exports/10.5/i386.exports` | The names of 10.5, changed to the 64-bit names |
| `exports/10.8/x86_64.exports` | The 64-bit names and the libraries of 10.8 (the interfaces of 10.6 to 10.8) |
| `exports/10.14/x86_64.exports` | The 64-bit names and the libraries of 10.14 (the interfaces of 10.9 to 10.14) |
| `tools/macos11/stubs/*.txt` | Names that 64-bit macOS 11 has and 10.5 does not (see the README there) |
| `exports/macos11/*.exports` | libc++ and libc++abi, from the ABI lists of LLVM 18.1.8 |
| The headers of the sysroot | The `$DARWIN_EXTSN`, `$INODE64` and `$1050` names that they use |

To make `exports/macos11/*.exports` again:

    python3 tools/macos11/stubs.py --libcxx-exports LLVM_SRC

## Limits

- Without `--release`, the stubs have all the libraries of 10.5, 10.8
  and 10.14, also ones that macOS 11 does not have. A program that uses
  such a library links, but does not start. The stubs put each symbol
  in the library where 10.5, 10.8 or 10.14 had it.
- Each sysroot from macos11 to macos27 has the Darwin headers of its
  release. Headers that have no Darwin source (for example
  `TargetConditionals.h`, EndpointSecurity, AppleArchive and Spatial)
  stay as they are in the macos11 sysroot, or are not there.
- The macos27 sysroot uses the Darwin sources of 26.5.
- The headers declare only a small part of the interfaces of 10.9 and
  later: `NSURLSession` (Foundation), and the appearance, stack view, visual
  effect view, gesture recognizer, title bar and color APIs of AppKit
  (refer to [The headers](headers.md#appkit-of-109-and-later)), and a part
  of Metal and `CAMetalLayer` (see
  [The headers](headers.md#metal)), and the frameworks of
  [The frameworks of 10.9 to 10.14](frameworks-11.md). Each of these
  frameworks has headers for its main classes, but not for all of its
  interfaces. Frameworks that Apple ships without public macOS headers
  (for example CoreTelephony, CoreDisplay and CoreWiFi) have stubs, but
  no headers.
- The headers do not declare all the Objective-C methods that 10.6 to
  10.8 added to the classes of 10.5 (for example
  `+[NSColor colorWithSRGBRed:green:blue:alpha:]`).
- The QuickTime, QTKit and DVComponentGlue headers are 32-bit only. They
  do not compile for x86_64 or arm64.
- The libc++ stub has all of LLVM 18. Use the availability markup of the
  headers to keep away from parts that macOS 11 does not have.
- The sysroot has no compiler-rt builtins. Code that uses `@available`
  needs `__isPlatformVersionAtLeast`. `scripts/build-builtins-macosx.sh`
  of clang-retro/dos-sdk makes it (`ARCH=macos11`). The macos11 sysroot
  of the dos-sdk packages has the builtins, and its `macos11.cfg`,
  `macos11-arm64.cfg` and `macos11-x86_64.cfg` link them.
- The `dispatch/` headers are the libdispatch-228 API of Mac OS X 10.8,
  with the `QOS_CLASS_` values. They do not have the other interfaces
  that later releases added.
- The Objective-C runtime headers are the old (objc4-274) API.
- On x86_64, `struct stat` has 64-bit inodes. Define
  `_DARWIN_NO_64_BIT_INODE` for the old layout.
