# Mac OS X SDK

This SDK lets clang build programs for Mac OS X 10.0 to macOS 10.15,
and for macOS 11 to 27 on Apple silicon and Intel, without Apple's SDKs. All of its files are free to copy and change. The
files that we wrote (headers, tools, stubs and start files) are under the
Apache License 2.0 with LLVM Exceptions, the license of LLVM. The headers
from Darwin keep the Apple Public Source License or BSD license in each
file (refer to [NOTICE.md](../NOTICE.md)).

| Release | PowerPC | 32-bit Intel | 64-bit Intel |
|---------|---------|--------------|--------------|
| 10.0 to 10.3 | yes | no (there was no Intel release) | no |
| 10.4, 10.5 | yes | yes | no |
| 10.6 | no (10.6 does not run on PowerPC) | yes | yes |
| 10.7 | no | yes | yes |
| 10.8 | no | yes | yes |
| 10.9 | no | yes | yes |
| 10.10 | no | yes | yes |
| 10.11 | no | yes | yes |
| 10.12 | no | yes | yes |
| 10.13 | no | yes | yes |
| 10.14 | no | no (10.14 has no i386 libraries) | yes |
| 10.15 | no | no (10.15 has no i386 libraries) | yes |
| 11 to 27 | no | no | yes, and Apple silicon (arm64) |

The 10.9 sysroot has the Darwin headers of 10.9 and the framework
headers of 10.8 with the changes of 10.9 (see
[Mac OS X 10.9](release-10.9.md)). The 10.10 sysroot adds the Darwin
headers of 10.10 (refer to [Mac OS X 10.10](release-10.10.md)), and the
sysroots of 10.11 to 10.15 add the Darwin headers of their release. The
sysroots of macOS 11 to 27 also have the Darwin headers of their release
(refer to [The sysroots of macOS 11 and later](macos11.md)).

The 10.8 sysroot has the C library, kernel, Mach and Grand Central
Dispatch headers of 10.8 (see
[The C library and kernel headers of 10.8](headers.md#the-c-library-and-kernel-headers-of-108)).
Its framework headers are those of the 10.7 sysroot without the APIs
that 10.8 removed.
The 10.7 sysroot has the C library, kernel, Mach and Grand Central
Dispatch headers of 10.7 (see
[The C library and kernel headers of 10.7](headers.md#the-c-library-and-kernel-headers-of-107)).
Its framework headers are those of the 10.6 sysroot. The 10.6 sysroot has the C library, kernel, Mach, blocks and Grand
Central Dispatch headers of 10.6, and the framework headers of 10.5 with
the 64-bit changes of
[The 64-bit headers of 10.6](headers.md#the-64-bit-headers-of-106).

## What the SDK has

The SDK has these parts:

- stub libraries, made from lists of the names and versions of the
  interfaces of each release (`exports/`),
- start files (`crt1.o`, `crt1.10.5.o`, `crt1.10.6.o`, `dylib1.o`,
  `bundle1.o`) that we wrote,
- the C library, kernel, Mach, Objective-C and CoreFoundation headers
  from the Darwin open source projects,
- Foundation, AppKit, ApplicationServices, Carbon, OpenGL and GLUT headers that
  we wrote, and OpenGL headers made from the Khronos OpenGL registry.

## Contents

- [Installing](install.md): the install script and the Docker image
- [Building a sysroot](building.md)
- [The export files](exports.md)
- [The stub libraries](stubs.md)
- [The start files](crt.md)
- [The headers](headers.md)
- [The Carbon headers](carbon.md)
- [Tests](tests.md)
- [Parity with the 10.4u SDK](parity.md)
- [Completeness of each release](completeness.md)
- [The sysroots of macOS 11 to 27 (x86_64, arm64)](macos11.md)
- [Mac OS X 10.9](release-10.9.md)
- [Mac OS X 10.10](release-10.10.md)
- [OS X 10.11](release-10.11.md)
- [macOS 10.12](release-10.12.md)
- [macOS 10.13](release-10.13.md)
- [macOS 10.14](release-10.14.md)
- [macOS 10.15](release-10.15.md)
- [The frameworks of 10.9 to 10.14](frameworks-11.md)

## What you need

- clang from clang-retro/llvm.
- ld64 and lipo for PowerPC Mac OS X. Build them with
  `scripts/build-cctools-ppc.sh` from clang-retro/dos-sdk. The tools
  have the names `powerpc-apple-darwin8-ld` and `powerpc-apple-darwin8-lipo`.
- Python 3.
