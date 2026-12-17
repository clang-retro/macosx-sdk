# The macOS 11 sysroot

`tools/make-macos11.py` makes a sysroot for 64-bit macOS 11 and later,
for x86_64 and arm64. Nothing in it comes from Apple's SDKs.

## Making the sysroot

1. Make the 10.5 and 10.8 sysroots:

       ./build-sysroot.sh 10.5 10.8

2. Make the macOS 11 sysroot from them:

       python3 tools/make-macos11.py sysroots/macosx10.5 sysroots/macos11 sysroots/macosx10.8

The third argument is optional. Without it, the sysroot does not have
the frameworks that are new in Mac OS X 10.6 to 10.8 (AVFoundation,
GLKit, CoreWLAN, EventKit and others).

The script needs Python 3 and git. On the first run, it gets the libc++
headers of LLVM 18.1.8 with a sparse, shallow git clone into
`build/src/llvmorg-18.1.8`. To use an LLVM tree that you have, set
`MACOS11_LLVM_SRC` to it.

## Using the sysroot

Use clang 18 or later and ld64.lld. Give the sysroot with `-isysroot`:

    clang++ --target=arm64-apple-macos11 -isysroot sysroots/macos11 \
      -fuse-ld=lld -std=c++17 hello.cpp -o hello-arm64
    clang++ --target=x86_64-apple-macos11 -isysroot sysroots/macos11 \
      -fuse-ld=lld -std=c++17 hello.cpp -o hello-x86_64
    llvm-lipo -create hello-arm64 hello-x86_64 -output hello

On arm64, lld signs the program ad hoc, as macOS requires.

The toolchain of clang-retro/dos-sdk has this sysroot (`sysroots/macos11`)
and three configuration files for it:

| File | Output |
|------|--------|
| `macos11-arm64.cfg` | Programs for Apple silicon (arm64) |
| `macos11-x86_64.cfg` | Programs for 64-bit Intel (x86_64) |
| `macos11.cfg` | Universal programs (arm64 and x86_64) |

    clang --config=macos11.cfg hello.c -o hello
    clang --config=macos11-arm64.cfg -mmacos-version-min=14 hello.c -o hello

The default minimum release is macOS 11. To set a newer release, add
`-mmacos-version-min`.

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
6. `stubs.py` writes the text stubs (`.tbd`, TAPI v4) for x86_64 and
   arm64, and installs the libc++ headers in `usr/include/c++/v1`.

## Sources of the stubs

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

- The stubs have all the libraries of 10.5, 10.8 and 10.14, also ones that
  macOS 11 does not have. A program that uses such a library links, but
  does not start.
- The stubs put each symbol in the library where 10.5, 10.8 or 10.14 had it.
- The stubs have the libraries and symbols of 10.14. The headers
  declare only a small part of the interfaces of 10.9 to macOS 11:
  `NSURLSession` (Foundation), and the appearance, stack view, visual
  effect view, gesture recognizer, title bar and color APIs of AppKit
  (see [The headers](headers.md#appkit-of-109-and-later)), and a part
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
